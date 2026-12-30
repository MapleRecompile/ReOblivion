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
__attribute__((noinline)) void fn_0095d0ac(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4u));  /* 0095d0ac MOV dword ptr [ESP + 0x10],0x4 */
    c->eip = 0x95d0b4u; recomp_jump(c, 0x95d0d0u); return;  /* 0095d0b4 JMP 0x95d0d0 */
}
__attribute__((noinline)) void fn_0095d0b6(X86 *RECOMP_CTX c) {
    {   /* 0095d0b6 PUSH 0x1bd */
        uint32_t v_ = 0x1bdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d0bb PUSH 0xa607c8 */
        uint32_t v_ = 0xa607c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d0c0 CALL 0x955fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d0c5u);
        recomp_call(c, 0x955fd0u);
    }
    c->eip = 0x95d0c0u; recomp_jump(c, 0x95d0c5u); return;
}
__attribute__((noinline)) void fn_0095d0c5(X86 *RECOMP_CTX c) {
    {   /* 0095d0c5 ADD ESP,0x8 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 0095d0c8 MOV dword ptr [ESP + 0x10],0x1 */
    c->eip = 0x95d0c8u; recomp_jump(c, 0x95d0d0u); return;
}
__attribute__((noinline)) void fn_0095d0d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0095d0d0 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[7] + 0x40u));  /* 0095d0d4 MOV EAX,dword ptr [EDI + 0x40] */
    {   /* 0095d0d7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0095d0d9 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0095d0dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d0de PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d0df PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d0e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d0e1 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x95d0e4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95d0e1u; recomp_jump(c, 0x95d0e4u); return;
}
__attribute__((noinline)) void fn_0095d0e4(X86 *RECOMP_CTX c) {
    {   /* 0095d0e4 ADD ESP,0x14 */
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
    {   /* 0095d0e7 CMP ESI,EAX */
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
    {   /* 0095d0e9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0095d0ea SETE AL */
    {   /* 0095d0ed POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095d0ee RET 0xc */
}
__attribute__((noinline)) void fn_0095d100(X86 *RECOMP_CTX c) {
    {   /* 0095d100 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095d101 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0095d103 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 0095d106 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d108u; recomp_jump(c, 0x95d16bu); return; }  /* 0095d108 JE 0x95d16b */
    c->eip = 0x95d108u; recomp_jump(c, 0x95d10au); return;
}
__attribute__((noinline)) void fn_0095d10a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0095d10a MOV ECX,dword ptr [ESP + 0xc] */
    c->r[1] = imul2_32_f(c, c->r[1], rd32((c->r[4] + 0x10u)));  /* 0095d10e IMUL ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0095d113 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 0095d117 MOV EAX,dword ptr [ESI] */
    {   /* 0095d119 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d11a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d11c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095d11d MOV ECX,ESI */
    {   /* 0095d11f CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x95d122u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95d11fu; recomp_jump(c, 0x95d122u); return;
}
__attribute__((noinline)) void fn_0095d122(X86 *RECOMP_CTX c) {
    {   /* 0095d122 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95d124u; recomp_jump(c, 0x95d171u); return; }  /* 0095d124 JNE 0x95d171 */
    c->eip = 0x95d124u; recomp_jump(c, 0x95d126u); return;
}
__attribute__((noinline)) void fn_0095d126(X86 *RECOMP_CTX c) {
    {   /* 0095d126 SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095d129 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 0095d12b MOV dword ptr [ESP + 0x28],ESP */
    {   /* 0095d12f PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095d131 MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(0x0u));  /* 0095d138 MOV dword ptr [ECX + 0x14],0x0 */
    wr8((c->r[1] + 0x4u), (uint8_t)((uint8_t)c->r[0]));  /* 0095d13f MOV byte ptr [ECX + 0x4],AL */
    {   /* 0095d142 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x4u);  /* 0095d144 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0095d147 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d148 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d14du);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d148u; recomp_jump(c, 0x95d14du); return;
}
__attribute__((noinline)) void fn_0095d14d(X86 *RECOMP_CTX c) {
    {   /* 0095d14d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d14f CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d154u);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95d14fu; recomp_jump(c, 0x95d154u); return;
}
__attribute__((noinline)) void fn_0095d154(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0095d154 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 0095d157 ADD ESP,0x20 */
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
    {   /* 0095d15a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d15cu; recomp_jump(c, 0x95d164u); return; }  /* 0095d15c JE 0x95d164 */
    c->eip = 0x95d15cu; recomp_jump(c, 0x95d15eu); return;
}
__attribute__((noinline)) void fn_0095d15e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0095d15e MOV EDX,dword ptr [ECX] */
    {   /* 0095d160 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d162 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x95d164u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95d162u; recomp_jump(c, 0x95d164u); return;
}
__attribute__((noinline)) void fn_0095d164(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x40u), (uint32_t)(0x0u));  /* 0095d164 MOV dword ptr [ESI + 0x40],0x0 */
    c->eip = 0x95d164u; recomp_jump(c, 0x95d16bu); return;
}
__attribute__((noinline)) void fn_0095d16b(X86 *RECOMP_CTX c) {
    {   /* 0095d16b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d16d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095d16e RET 0xc */
}
__attribute__((noinline)) void fn_0095d171(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0095d171 MOV AL,0x1 */
    {   /* 0095d173 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095d174 RET 0xc */
}
__attribute__((noinline)) void fn_0095d180(X86 *RECOMP_CTX c) {
    {   /* 0095d180 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d182 PUSH 0x997ffe */
        uint32_t v_ = 0x997ffeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095d187 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095d18d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095d18e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095d195 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d196 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d197 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095d198 MOV ESI,ECX */
    {   /* 0095d19a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0095d19b MOV dword ptr [ESP + 0xc],ESI */
    {   /* 0095d19f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa6073cu));  /* 0095d1a1 MOV dword ptr [ESI],0xa6073c */
    c->r[0] = 0xfu;  /* 0095d1a7 MOV EAX,0xf */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0095d1ac MOV dword ptr [ESI + 0x1c],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[3]));  /* 0095d1af MOV dword ptr [ESI + 0x18],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0095d1b2 MOV dword ptr [ESP + 0x18],EBX */
    wr8((c->r[6] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 0095d1b6 MOV byte ptr [ESI + 0x8],BL */
    c->r[7] = (c->r[6] + 0x20u);  /* 0095d1b9 LEA EDI,dword ptr [ESI + 0x20] */
    wr32((c->r[7] + 0x18u), (uint32_t)(c->r[0]));  /* 0095d1bc MOV dword ptr [EDI + 0x18],EAX */
    wr32((c->r[7] + 0x14u), (uint32_t)(c->r[3]));  /* 0095d1bf MOV dword ptr [EDI + 0x14],EBX */
    wr8((c->r[7] + 0x4u), (uint8_t)((uint8_t)c->r[3]));  /* 0095d1c2 MOV byte ptr [EDI + 0x4],BL */
    {   /* 0095d1c5 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d1c7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0095d1c8 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0095d1cc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095d1cd MOV ECX,EDI */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x2u));  /* 0095d1cf MOV byte ptr [ESP + 0x24],0x2 */
    {   /* 0095d1d4 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d1d9u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d1d4u; recomp_jump(c, 0x95d1d9u); return;
}
__attribute__((noinline)) void fn_0095d1d9(X86 *RECOMP_CTX c) {
    {   /* 0095d1d9 CMP dword ptr [ESI + 0x34],0x8 */
        uint32_t ad_ = (c->r[6] + 0x34u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d1ddu; recomp_jump(c, 0x95d1eeu); return; }  /* 0095d1dd JE 0x95d1ee */
    c->eip = 0x95d1ddu; recomp_jump(c, 0x95d1dfu); return;
}
__attribute__((noinline)) void fn_0095d1df(X86 *RECOMP_CTX c) {
    {   /* 0095d1df PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d1e1 PUSH 0xa607c8 */
        uint32_t v_ = 0xa607c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d1e6 CALL 0x955fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d1ebu);
        recomp_call(c, 0x955fd0u);
    }
    c->eip = 0x95d1e6u; recomp_jump(c, 0x95d1ebu); return;
}
__attribute__((noinline)) void fn_0095d1eb(X86 *RECOMP_CTX c) {
    {   /* 0095d1eb ADD ESP,0x8 */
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
    c->eip = 0x95d1ebu; recomp_jump(c, 0x95d1eeu); return;
}
__attribute__((noinline)) void fn_0095d1ee(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[3]));  /* 0095d1ee MOV dword ptr [ESI + 0x3c],EBX */
    c->r[1] = rd32((c->r[7] + 0x18u));  /* 0095d1f1 MOV ECX,dword ptr [EDI + 0x18] */
    c->r[0] = 0x10u;  /* 0095d1f4 MOV EAX,0x10 */
    {   /* 0095d1f9 CMP ECX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x95d1fbu; recomp_jump(c, 0x95d202u); return; }  /* 0095d1fb JB 0x95d202 */
    c->eip = 0x95d1fbu; recomp_jump(c, 0x95d1fdu); return;
}
__attribute__((noinline)) void fn_0095d1fd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0095d1fd MOV EDI,dword ptr [EDI + 0x4] */
    c->eip = 0x95d200u; recomp_jump(c, 0x95d205u); return;  /* 0095d200 JMP 0x95d205 */
}
__attribute__((noinline)) void fn_0095d202(X86 *RECOMP_CTX c) {
    {   /* 0095d202 ADD EDI,0x4 */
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
    c->eip = 0x95d202u; recomp_jump(c, 0x95d205u); return;
}
__attribute__((noinline)) void fn_0095d205(X86 *RECOMP_CTX c) {
    {   /* 0095d205 CMP dword ptr [ESP + 0x38],EAX */
        uint32_t ad_ = (c->r[4] + 0x38u);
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
    wr8((c->r[7] + 0x5u), (uint8_t)(0x30u));  /* 0095d209 MOV byte ptr [EDI + 0x5],0x30 */
    if (c->eflags_cf) { c->eip = 0x95d20du; recomp_jump(c, 0x95d21cu); return; }  /* 0095d20d JB 0x95d21c */
    c->eip = 0x95d20du; recomp_jump(c, 0x95d20fu); return;
}
__attribute__((noinline)) void fn_0095d20f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0095d20f MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0095d213 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d214 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d219u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d214u; recomp_jump(c, 0x95d219u); return;
}
__attribute__((noinline)) void fn_0095d219(X86 *RECOMP_CTX c) {
    {   /* 0095d219 ADD ESP,0x4 */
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
    c->eip = 0x95d219u; recomp_jump(c, 0x95d21cu); return;
}
__attribute__((noinline)) void fn_0095d21c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0095d21c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0095d220 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0095d221 MOV EAX,ESI */
    {   /* 0095d223 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095d224 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d225 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d22c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095d22f RET 0x1c */
}
__attribute__((noinline)) void fn_0095d240(X86 *RECOMP_CTX c) {
    {   /* 0095d240 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095d241 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095d243 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095d246 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d248u; recomp_jump(c, 0x95d253u); return; }  /* 0095d248 JE 0x95d253 */
    c->eip = 0x95d248u; recomp_jump(c, 0x95d24au); return;
}
__attribute__((noinline)) void fn_0095d24a(X86 *RECOMP_CTX c) {
    {   /* 0095d24a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d24b CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d250u);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x95d24bu; recomp_jump(c, 0x95d250u); return;
}
__attribute__((noinline)) void fn_0095d250(X86 *RECOMP_CTX c) {
    {   /* 0095d250 ADD ESP,0x4 */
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
    c->eip = 0x95d250u; recomp_jump(c, 0x95d253u); return;
}
__attribute__((noinline)) void fn_0095d253(X86 *RECOMP_CTX c) {
    {   /* 0095d253 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d255 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0095d25a LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0095d25d CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d262u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x95d25du; recomp_jump(c, 0x95d262u); return;
}
__attribute__((noinline)) void fn_0095d262(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x0u));  /* 0095d262 MOV dword ptr [ESI + 0x3c],0x0 */
    {   /* 0095d269 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095d26a RET */
}
__attribute__((noinline)) void fn_0095d270(X86 *RECOMP_CTX c) {
    {   /* 0095d270 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095d271 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095d273 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095d276 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d278 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x95d279u; recomp_jump(c, 0x95d2eeu); return; }  /* 0095d279 JE 0x95d2ee */
    c->eip = 0x95d279u; recomp_jump(c, 0x95d27bu); return;
}
__attribute__((noinline)) void fn_0095d27b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0095d27b MOV EDI,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0095d27f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0095d283 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0095d284 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0095d288 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d289 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d28a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d28b CALL 0x964738 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d290u);
        recomp_call(c, 0x964738u);
    }
    c->eip = 0x95d28bu; recomp_jump(c, 0x95d290u); return;
}
__attribute__((noinline)) void fn_0095d290(X86 *RECOMP_CTX c) {
    {   /* 0095d290 ADD ESP,0x10 */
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
    {   /* 0095d293 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x95d295u; recomp_jump(c, 0x95d2f5u); return; }  /* 0095d295 JE 0x95d2f5 */
    c->eip = 0x95d295u; recomp_jump(c, 0x95d297u); return;
}
__attribute__((noinline)) void fn_0095d297(X86 *RECOMP_CTX c) {
    {   /* 0095d297 SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095d29a MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 0095d29c MOV dword ptr [ESP + 0x30],ESP */
    {   /* 0095d2a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d2a2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x4u);  /* 0095d2a4 LEA EDI,dword ptr [ESI + 0x4] */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095d2a7 MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(0x0u));  /* 0095d2ae MOV dword ptr [ECX + 0x14],0x0 */
    {   /* 0095d2b5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x4u), (uint8_t)(0x0u));  /* 0095d2b6 MOV byte ptr [ECX + 0x4],0x0 */
    {   /* 0095d2ba CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d2bfu);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d2bau; recomp_jump(c, 0x95d2bfu); return;
}
__attribute__((noinline)) void fn_0095d2bf(X86 *RECOMP_CTX c) {
    {   /* 0095d2bf PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d2c1 CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d2c6u);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95d2c1u; recomp_jump(c, 0x95d2c6u); return;
}
__attribute__((noinline)) void fn_0095d2c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095d2c6 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095d2c9 ADD ESP,0x20 */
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
    {   /* 0095d2cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d2ceu; recomp_jump(c, 0x95d2d9u); return; }  /* 0095d2ce JE 0x95d2d9 */
    c->eip = 0x95d2ceu; recomp_jump(c, 0x95d2d0u); return;
}
__attribute__((noinline)) void fn_0095d2d0(X86 *RECOMP_CTX c) {
    {   /* 0095d2d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d2d1 CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d2d6u);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x95d2d1u; recomp_jump(c, 0x95d2d6u); return;
}
__attribute__((noinline)) void fn_0095d2d6(X86 *RECOMP_CTX c) {
    {   /* 0095d2d6 ADD ESP,0x4 */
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
    c->eip = 0x95d2d6u; recomp_jump(c, 0x95d2d9u); return;
}
__attribute__((noinline)) void fn_0095d2d9(X86 *RECOMP_CTX c) {
    {   /* 0095d2d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d2db PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095d2e0 MOV ECX,EDI */
    {   /* 0095d2e2 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d2e7u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x95d2e2u; recomp_jump(c, 0x95d2e7u); return;
}
__attribute__((noinline)) void fn_0095d2e7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x0u));  /* 0095d2e7 MOV dword ptr [ESI + 0x3c],0x0 */
    c->eip = 0x95d2e7u; recomp_jump(c, 0x95d2eeu); return;
}
__attribute__((noinline)) void fn_0095d2ee(X86 *RECOMP_CTX c) {
    {   /* 0095d2ee XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d2f0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095d2f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095d2f2 RET 0xc */
}
__attribute__((noinline)) void fn_0095d2f5(X86 *RECOMP_CTX c) {
    {   /* 0095d2f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0095d2f6 MOV AL,0x1 */
    {   /* 0095d2f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095d2f9 RET 0xc */
}
__attribute__((noinline)) void fn_0095d300(X86 *RECOMP_CTX c) {
    {   /* 0095d300 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095d301 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095d303 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095d306 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d308 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x95d309u; recomp_jump(c, 0x95d37eu); return; }  /* 0095d309 JE 0x95d37e */
    c->eip = 0x95d309u; recomp_jump(c, 0x95d30bu); return;
}
__attribute__((noinline)) void fn_0095d30b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0095d30b MOV EDI,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0095d30f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0095d313 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0095d314 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0095d318 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d319 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d31a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d31b CALL 0x96486d */
        c->r[4] -= 4; wr32(c->r[4], 0x95d320u);
        recomp_call(c, 0x96486du);
    }
    c->eip = 0x95d31bu; recomp_jump(c, 0x95d320u); return;
}
__attribute__((noinline)) void fn_0095d320(X86 *RECOMP_CTX c) {
    {   /* 0095d320 ADD ESP,0x10 */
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
    {   /* 0095d323 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x95d325u; recomp_jump(c, 0x95d385u); return; }  /* 0095d325 JE 0x95d385 */
    c->eip = 0x95d325u; recomp_jump(c, 0x95d327u); return;
}
__attribute__((noinline)) void fn_0095d327(X86 *RECOMP_CTX c) {
    {   /* 0095d327 SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095d32a MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 0095d32c MOV dword ptr [ESP + 0x30],ESP */
    {   /* 0095d330 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d332 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x4u);  /* 0095d334 LEA EDI,dword ptr [ESI + 0x4] */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095d337 MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(0x0u));  /* 0095d33e MOV dword ptr [ECX + 0x14],0x0 */
    {   /* 0095d345 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x4u), (uint8_t)(0x0u));  /* 0095d346 MOV byte ptr [ECX + 0x4],0x0 */
    {   /* 0095d34a CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d34fu);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d34au; recomp_jump(c, 0x95d34fu); return;
}
__attribute__((noinline)) void fn_0095d34f(X86 *RECOMP_CTX c) {
    {   /* 0095d34f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d351 CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d356u);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95d351u; recomp_jump(c, 0x95d356u); return;
}
__attribute__((noinline)) void fn_0095d356(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095d356 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095d359 ADD ESP,0x20 */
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
    {   /* 0095d35c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d35eu; recomp_jump(c, 0x95d369u); return; }  /* 0095d35e JE 0x95d369 */
    c->eip = 0x95d35eu; recomp_jump(c, 0x95d360u); return;
}
__attribute__((noinline)) void fn_0095d360(X86 *RECOMP_CTX c) {
    {   /* 0095d360 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d361 CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d366u);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x95d361u; recomp_jump(c, 0x95d366u); return;
}
__attribute__((noinline)) void fn_0095d366(X86 *RECOMP_CTX c) {
    {   /* 0095d366 ADD ESP,0x4 */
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
    c->eip = 0x95d366u; recomp_jump(c, 0x95d369u); return;
}
__attribute__((noinline)) void fn_0095d369(X86 *RECOMP_CTX c) {
    {   /* 0095d369 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d36b PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095d370 MOV ECX,EDI */
    {   /* 0095d372 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d377u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x95d372u; recomp_jump(c, 0x95d377u); return;
}
__attribute__((noinline)) void fn_0095d377(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x0u));  /* 0095d377 MOV dword ptr [ESI + 0x3c],0x0 */
    c->eip = 0x95d377u; recomp_jump(c, 0x95d37eu); return;
}
__attribute__((noinline)) void fn_0095d37e(X86 *RECOMP_CTX c) {
    {   /* 0095d37e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d380 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095d381 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095d382 RET 0xc */
}
__attribute__((noinline)) void fn_0095d385(X86 *RECOMP_CTX c) {
    {   /* 0095d385 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0095d386 MOV AL,0x1 */
    {   /* 0095d388 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095d389 RET 0xc */
}
__attribute__((noinline)) void fn_0095d390(X86 *RECOMP_CTX c) {
    c->eip = 0x95d390u; recomp_jump(c, 0x95d270u); return;  /* 0095d390 JMP 0x95d270 */
}
__attribute__((noinline)) void fn_0095d3a0(X86 *RECOMP_CTX c) {
    c->eip = 0x95d3a0u; recomp_jump(c, 0x95d300u); return;  /* 0095d3a0 JMP 0x95d300 */
}
__attribute__((noinline)) void fn_0095d3b0(X86 *RECOMP_CTX c) {
    {   /* 0095d3b0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d3b2 PUSH 0x998028 */
        uint32_t v_ = 0x998028u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095d3b7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095d3bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095d3be MOV dword ptr FS:[0x0],ESP */
    {   /* 0095d3c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d3c6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d3c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095d3c8 MOV ESI,ECX */
    {   /* 0095d3ca SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095d3cd MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 0095d3cf MOV dword ptr [ESP + 0x24],ESP */
    {   /* 0095d3d3 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d3d5 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d3d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x40u);  /* 0095d3d8 LEA EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095d3dc MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[3]));  /* 0095d3e3 MOV dword ptr [ECX + 0x14],EBX */
    {   /* 0095d3e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 0095d3e7 MOV dword ptr [ESP + 0x3c],EBX */
    wr8((c->r[1] + 0x4u), (uint8_t)((uint8_t)c->r[3]));  /* 0095d3eb MOV byte ptr [ECX + 0x4],BL */
    {   /* 0095d3ee CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d3f3u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d3eeu; recomp_jump(c, 0x95d3f3u); return;
}
__attribute__((noinline)) void fn_0095d3f3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095d3f3 MOV ECX,ESI */
    {   /* 0095d3f5 CALL 0x95d180 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d3fau);
        recomp_call(c, 0x95d180u);
    }
    c->eip = 0x95d3f5u; recomp_jump(c, 0x95d3fau); return;
}
__attribute__((noinline)) void fn_0095d3fa(X86 *RECOMP_CTX c) {
    {   /* 0095d3fa CMP dword ptr [ESP + 0x34],0x10 */
        uint32_t ad_ = (c->r[4] + 0x34u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa60750u));  /* 0095d3ff MOV dword ptr [ESI],0xa60750 */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[3]));  /* 0095d405 MOV dword ptr [ESI + 0x40],EBX */
    if (c->eflags_cf) { c->eip = 0x95d408u; recomp_jump(c, 0x95d417u); return; }  /* 0095d408 JB 0x95d417 */
    c->eip = 0x95d408u; recomp_jump(c, 0x95d40au); return;
}
__attribute__((noinline)) void fn_0095d40a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0095d40a MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0095d40e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d40f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d414u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d40fu; recomp_jump(c, 0x95d414u); return;
}
__attribute__((noinline)) void fn_0095d414(X86 *RECOMP_CTX c) {
    {   /* 0095d414 ADD ESP,0x4 */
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
    c->eip = 0x95d414u; recomp_jump(c, 0x95d417u); return;
}
__attribute__((noinline)) void fn_0095d417(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0095d417 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[6];  /* 0095d41b MOV EAX,ESI */
    {   /* 0095d41d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d41e MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d425 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095d426 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095d429 RET 0x1c */
}
__attribute__((noinline)) void fn_0095d430(X86 *RECOMP_CTX c) {
    {   /* 0095d430 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0095d431 MOV EBP,ESP */
    {   /* 0095d433 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d435 PUSH 0x998010 */
        uint32_t v_ = 0x998010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095d43a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095d440 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095d441 MOV dword ptr FS:[0x0],ESP */
    {   /* 0095d448 SUB ESP,0x8 */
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
    {   /* 0095d44b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0095d44c MOV EBX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0095d44f MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0095d452 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095d453 MOV ESI,ECX */
    {   /* 0095d455 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d457 CMP EAX,ECX */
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
    {   /* 0095d459 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0095d45a MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0095d45d MOV dword ptr [EBP + -0x14],ESI */
    if (!c->eflags_zf) { c->eip = 0x95d460u; recomp_jump(c, 0x95d466u); return; }  /* 0095d460 JNE 0x95d466 */
    c->eip = 0x95d460u; recomp_jump(c, 0x95d462u); return;
}
__attribute__((noinline)) void fn_0095d462(X86 *RECOMP_CTX c) {
    {   /* 0095d462 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95d464u; recomp_jump(c, 0x95d46bu); return;  /* 0095d464 JMP 0x95d46b */
}
__attribute__((noinline)) void fn_0095d466(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0095d466 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0095d469 SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    c->eip = 0x95d469u; recomp_jump(c, 0x95d46bu); return;
}
__attribute__((noinline)) void fn_0095d46b(X86 *RECOMP_CTX c) {
    {   /* 0095d46b CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0095d46d MOV dword ptr [ESI + 0x4],ECX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0095d470 MOV dword ptr [ESI + 0x8],ECX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0095d473 MOV dword ptr [ESI + 0xc],ECX */
    if (c->eflags_zf) { c->eip = 0x95d476u; recomp_jump(c, 0x95d4b6u); return; }  /* 0095d476 JE 0x95d4b6 */
    c->eip = 0x95d476u; recomp_jump(c, 0x95d478u); return;
}
__attribute__((noinline)) void fn_0095d478(X86 *RECOMP_CTX c) {
    {   /* 0095d478 CMP EDI,-0x1 */
        uint32_t a_ = c->r[7], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x95d47bu; recomp_jump(c, 0x95d484u); return; }  /* 0095d47b JBE 0x95d484 */
    c->eip = 0x95d47bu; recomp_jump(c, 0x95d47du); return;
}
__attribute__((noinline)) void fn_0095d47d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095d47d MOV ECX,ESI */
    {   /* 0095d47f CALL 0x959420 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d484u);
        recomp_call(c, 0x959420u);
    }
    c->eip = 0x95d47fu; recomp_jump(c, 0x95d484u); return;
}
__attribute__((noinline)) void fn_0095d484(X86 *RECOMP_CTX c) {
    {   /* 0095d484 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d485 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d48au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95d485u; recomp_jump(c, 0x95d48au); return;
}
__attribute__((noinline)) void fn_0095d48a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0095d48a MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0095d48d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + c->r[7]);  /* 0095d48e LEA ECX,dword ptr [EAX + EDI*0x1] */
    {   /* 0095d491 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0095d492 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0095d495 MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0095d498 MOV dword ptr [ESI + 0xc],ECX */
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0095d49b MOV ECX,dword ptr [EBX + 0x8] */
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0095d49e MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0095d4a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d4a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d4a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0095d4a4 MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0095d4ab CALL 0x54bb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d4b0u);
        recomp_call(c, 0x54bb80u);
    }
    c->eip = 0x95d4abu; recomp_jump(c, 0x95d4b0u); return;
}
__attribute__((noinline)) void fn_0095d4b0(X86 *RECOMP_CTX c) {
    {   /* 0095d4b0 ADD ESP,0x18 */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0095d4b3 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x95d4b3u; recomp_jump(c, 0x95d4b6u); return;
}
__attribute__((noinline)) void fn_0095d4b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0095d4b6 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0095d4b9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0095d4ba MOV EAX,ESI */
    {   /* 0095d4bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d4bd MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d4c4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0095d4c5 MOV ESP,EBP */
    {   /* 0095d4c7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095d4c8 RET 0x4 */
}
__attribute__((noinline)) void fn_0095d4e0(X86 *RECOMP_CTX c) {
    {   /* 0095d4e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d4e2 PUSH 0x998028 */
        uint32_t v_ = 0x998028u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095d4e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095d4ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095d4ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0095d4f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d4f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d4f7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d4f8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d4f9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095d4fa MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095d4fc MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095d4ff XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d501 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0095d503 MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x95d507u; recomp_jump(c, 0x95d512u); return; }  /* 0095d507 JE 0x95d512 */
    c->eip = 0x95d507u; recomp_jump(c, 0x95d509u); return;
}
__attribute__((noinline)) void fn_0095d509(X86 *RECOMP_CTX c) {
    {   /* 0095d509 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d50a CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d50fu);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x95d50au; recomp_jump(c, 0x95d50fu); return;
}
__attribute__((noinline)) void fn_0095d50f(X86 *RECOMP_CTX c) {
    {   /* 0095d50f ADD ESP,0x4 */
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
    c->eip = 0x95d50fu; recomp_jump(c, 0x95d512u); return;
}
__attribute__((noinline)) void fn_0095d512(X86 *RECOMP_CTX c) {
    {   /* 0095d512 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x4u);  /* 0095d513 LEA EDI,dword ptr [ESI + 0x4] */
    {   /* 0095d516 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095d51b MOV ECX,EDI */
    {   /* 0095d51d CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d522u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x95d51du; recomp_jump(c, 0x95d522u); return;
}
__attribute__((noinline)) void fn_0095d522(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0095d522 MOV EAX,dword ptr [ESP + 0x3c] */
    c->r[5] = 0x10u;  /* 0095d526 MOV EBP,0x10 */
    {   /* 0095d52b CMP EAX,EBP */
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
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0095d52d MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[3]));  /* 0095d531 MOV dword ptr [ESI + 0x3c],EBX */
    if (!c->eflags_cf) { c->eip = 0x95d534u; recomp_jump(c, 0x95d53au); return; }  /* 0095d534 JAE 0x95d53a */
    c->eip = 0x95d534u; recomp_jump(c, 0x95d536u); return;
}
__attribute__((noinline)) void fn_0095d536(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x28u);  /* 0095d536 LEA EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x95d536u; recomp_jump(c, 0x95d53au); return;
}
__attribute__((noinline)) void fn_0095d53a(X86 *RECOMP_CTX c) {
    {   /* 0095d53a PUSH 0x9f21ac */
        uint32_t v_ = 0x9f21acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d53f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d540 CALL 0x960e6c */
        c->r[4] -= 4; wr32(c->r[4], 0x95d545u);
        recomp_call(c, 0x960e6cu);
    }
    c->eip = 0x95d540u; recomp_jump(c, 0x95d545u); return;
}
__attribute__((noinline)) void fn_0095d545(X86 *RECOMP_CTX c) {
    {   /* 0095d545 ADD ESP,0x8 */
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
    {   /* 0095d548 CMP EAX,EBX */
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
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0095d54a MOV dword ptr [ESI + 0x3c],EAX */
    if (!c->eflags_zf) { c->eip = 0x95d54du; recomp_jump(c, 0x95d5acu); return; }  /* 0095d54d JNE 0x95d5ac */
    c->eip = 0x95d54du; recomp_jump(c, 0x95d54fu); return;
}
__attribute__((noinline)) void fn_0095d54f(X86 *RECOMP_CTX c) {
    {   /* 0095d54f SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095d552 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 0095d554 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 0095d558 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d55a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x48u);  /* 0095d55b LEA EAX,dword ptr [ESP + 0x48] */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095d55f MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[3]));  /* 0095d566 MOV dword ptr [ECX + 0x14],EBX */
    {   /* 0095d569 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x4u), (uint8_t)((uint8_t)c->r[3]));  /* 0095d56a MOV byte ptr [ECX + 0x4],BL */
    {   /* 0095d56d CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d572u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d56du; recomp_jump(c, 0x95d572u); return;
}
__attribute__((noinline)) void fn_0095d572(X86 *RECOMP_CTX c) {
    {   /* 0095d572 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d574 CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d579u);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95d574u; recomp_jump(c, 0x95d579u); return;
}
__attribute__((noinline)) void fn_0095d579(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x5cu));  /* 0095d579 MOV EAX,dword ptr [ESP + 0x5c] */
    {   /* 0095d57d ADD ESP,0x20 */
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
    {   /* 0095d580 CMP EAX,EBP */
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
    if (c->eflags_cf) { c->eip = 0x95d582u; recomp_jump(c, 0x95d62bu); return; }  /* 0095d582 JB 0x95d62b */
    c->eip = 0x95d582u; recomp_jump(c, 0x95d588u); return;
}
__attribute__((noinline)) void fn_0095d588(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0095d588 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0095d58c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d58d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d592u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d58du; recomp_jump(c, 0x95d592u); return;
}
__attribute__((noinline)) void fn_0095d592(X86 *RECOMP_CTX c) {
    {   /* 0095d592 ADD ESP,0x4 */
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
    {   /* 0095d595 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0095d597 MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d59b MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d5a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095d5a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095d5a4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095d5a5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095d5a6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095d5a9 RET 0x1c */
}
__attribute__((noinline)) void fn_0095d5ac(X86 *RECOMP_CTX c) {
    {   /* 0095d5ac CMP dword ptr [ESI + 0x38],EBP */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0095d5af MOV ECX,dword ptr [ESI + 0x34] */
    if (c->eflags_cf) { c->eip = 0x95d5b2u; recomp_jump(c, 0x95d5b9u); return; }  /* 0095d5b2 JB 0x95d5b9 */
    c->eip = 0x95d5b2u; recomp_jump(c, 0x95d5b4u); return;
}
__attribute__((noinline)) void fn_0095d5b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0095d5b4 MOV EAX,dword ptr [ESI + 0x24] */
    c->eip = 0x95d5b7u; recomp_jump(c, 0x95d5bcu); return;  /* 0095d5b7 JMP 0x95d5bc */
}
__attribute__((noinline)) void fn_0095d5b9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x24u);  /* 0095d5b9 LEA EAX,dword ptr [ESI + 0x24] */
    c->eip = 0x95d5b9u; recomp_jump(c, 0x95d5bcu); return;
}
__attribute__((noinline)) void fn_0095d5bc(X86 *RECOMP_CTX c) {
    {   /* 0095d5bc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d5be PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d5bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095d5c0 MOV ECX,ESI */
    {   /* 0095d5c2 CALL 0x95d270 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d5c7u);
        recomp_call(c, 0x95d270u);
    }
    c->eip = 0x95d5c2u; recomp_jump(c, 0x95d5c7u); return;
}
__attribute__((noinline)) void fn_0095d5c7(X86 *RECOMP_CTX c) {
    {   /* 0095d5c7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95d5c9u; recomp_jump(c, 0x95d642u); return; }  /* 0095d5c9 JNE 0x95d642 */
    c->eip = 0x95d5c9u; recomp_jump(c, 0x95d5cbu); return;
}
__attribute__((noinline)) void fn_0095d5cb(X86 *RECOMP_CTX c) {
    {   /* 0095d5cb SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095d5ce MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 0095d5d0 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 0095d5d4 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d5d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x48u);  /* 0095d5d7 LEA EDX,dword ptr [ESP + 0x48] */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095d5db MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[3]));  /* 0095d5e2 MOV dword ptr [ECX + 0x14],EBX */
    {   /* 0095d5e5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x4u), (uint8_t)((uint8_t)c->r[3]));  /* 0095d5e6 MOV byte ptr [ECX + 0x4],BL */
    {   /* 0095d5e9 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d5eeu);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d5e9u; recomp_jump(c, 0x95d5eeu); return;
}
__attribute__((noinline)) void fn_0095d5ee(X86 *RECOMP_CTX c) {
    {   /* 0095d5ee PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d5f0 CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d5f5u);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95d5f0u; recomp_jump(c, 0x95d5f5u); return;
}
__attribute__((noinline)) void fn_0095d5f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095d5f5 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095d5f8 ADD ESP,0x20 */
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
    {   /* 0095d5fb CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x95d5fdu; recomp_jump(c, 0x95d608u); return; }  /* 0095d5fd JE 0x95d608 */
    c->eip = 0x95d5fdu; recomp_jump(c, 0x95d5ffu); return;
}
__attribute__((noinline)) void fn_0095d5ff(X86 *RECOMP_CTX c) {
    {   /* 0095d5ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d600 CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d605u);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x95d600u; recomp_jump(c, 0x95d605u); return;
}
__attribute__((noinline)) void fn_0095d605(X86 *RECOMP_CTX c) {
    {   /* 0095d605 ADD ESP,0x4 */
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
    c->eip = 0x95d605u; recomp_jump(c, 0x95d608u); return;
}
__attribute__((noinline)) void fn_0095d608(X86 *RECOMP_CTX c) {
    {   /* 0095d608 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d609 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095d60e MOV ECX,EDI */
    {   /* 0095d610 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d615u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x95d610u; recomp_jump(c, 0x95d615u); return;
}
__attribute__((noinline)) void fn_0095d615(X86 *RECOMP_CTX c) {
    {   /* 0095d615 CMP dword ptr [ESP + 0x3c],EBP */
        uint32_t ad_ = (c->r[4] + 0x3cu);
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
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[3]));  /* 0095d619 MOV dword ptr [ESI + 0x3c],EBX */
    if (c->eflags_cf) { c->eip = 0x95d61cu; recomp_jump(c, 0x95d62bu); return; }  /* 0095d61c JB 0x95d62b */
    c->eip = 0x95d61cu; recomp_jump(c, 0x95d61eu); return;
}
__attribute__((noinline)) void fn_0095d61e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0095d61e MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0095d622 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d623 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d628u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d623u; recomp_jump(c, 0x95d628u); return;
}
__attribute__((noinline)) void fn_0095d628(X86 *RECOMP_CTX c) {
    {   /* 0095d628 ADD ESP,0x4 */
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
    c->eip = 0x95d628u; recomp_jump(c, 0x95d62bu); return;
}
__attribute__((noinline)) void fn_0095d62b(X86 *RECOMP_CTX c) {
    {   /* 0095d62b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0095d62d MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d631 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d638 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095d639 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095d63a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095d63b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095d63c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095d63f RET 0x1c */
}
__attribute__((noinline)) void fn_0095d642(X86 *RECOMP_CTX c) {
    {   /* 0095d642 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d644 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0095d645 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0095d649 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095d64a MOV ECX,EDI */
    {   /* 0095d64c CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d651u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d64cu; recomp_jump(c, 0x95d651u); return;
}
__attribute__((noinline)) void fn_0095d651(X86 *RECOMP_CTX c) {
    {   /* 0095d651 CMP dword ptr [ESP + 0x3c],EBP */
        uint32_t ad_ = (c->r[4] + 0x3cu);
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
    if (c->eflags_cf) { c->eip = 0x95d655u; recomp_jump(c, 0x95d664u); return; }  /* 0095d655 JB 0x95d664 */
    c->eip = 0x95d655u; recomp_jump(c, 0x95d657u); return;
}
__attribute__((noinline)) void fn_0095d657(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0095d657 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0095d65b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d65c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d661u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d65cu; recomp_jump(c, 0x95d661u); return;
}
__attribute__((noinline)) void fn_0095d661(X86 *RECOMP_CTX c) {
    {   /* 0095d661 ADD ESP,0x4 */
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
    c->eip = 0x95d661u; recomp_jump(c, 0x95d664u); return;
}
__attribute__((noinline)) void fn_0095d664(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0095d664 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0095d668 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095d669 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095d66a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0095d66b MOV AL,0x1 */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d66d MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d674 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095d675 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095d678 RET 0x1c */
}
__attribute__((noinline)) void fn_0095d680(X86 *RECOMP_CTX c) {
    {   /* 0095d680 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d682 PUSH 0x998058 */
        uint32_t v_ = 0x998058u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095d687 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095d68d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095d68e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095d695 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    {   /* 0095d698 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d699 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d69a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d69b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095d69c MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095d69e MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095d6a1 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d6a3 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 0095d6a5 MOV dword ptr [ESP + 0x40],EDI */
    if (c->eflags_zf) { c->eip = 0x95d6a9u; recomp_jump(c, 0x95d6b4u); return; }  /* 0095d6a9 JE 0x95d6b4 */
    c->eip = 0x95d6a9u; recomp_jump(c, 0x95d6abu); return;
}
__attribute__((noinline)) void fn_0095d6ab(X86 *RECOMP_CTX c) {
    {   /* 0095d6ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d6ac CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d6b1u);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x95d6acu; recomp_jump(c, 0x95d6b1u); return;
}
__attribute__((noinline)) void fn_0095d6b1(X86 *RECOMP_CTX c) {
    {   /* 0095d6b1 ADD ESP,0x4 */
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
    c->eip = 0x95d6b1u; recomp_jump(c, 0x95d6b4u); return;
}
__attribute__((noinline)) void fn_0095d6b4(X86 *RECOMP_CTX c) {
    {   /* 0095d6b4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0095d6b5 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0095d6b8 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0095d6bd MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 0095d6c1 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d6c6u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x95d6c1u; recomp_jump(c, 0x95d6c6u); return;
}
__attribute__((noinline)) void fn_0095d6c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 0095d6c6 MOV EAX,dword ptr [ESP + 0x60] */
    c->r[5] = 0x10u;  /* 0095d6ca MOV EBP,0x10 */
    {   /* 0095d6cf CMP EAX,EBP */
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
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0095d6d1 MOV EAX,dword ptr [ESP + 0x4c] */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[7]));  /* 0095d6d5 MOV dword ptr [ESI + 0x3c],EDI */
    if (!c->eflags_cf) { c->eip = 0x95d6d8u; recomp_jump(c, 0x95d6deu); return; }  /* 0095d6d8 JAE 0x95d6de */
    c->eip = 0x95d6d8u; recomp_jump(c, 0x95d6dau); return;
}
__attribute__((noinline)) void fn_0095d6da(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x4cu);  /* 0095d6da LEA EAX,dword ptr [ESP + 0x4c] */
    c->eip = 0x95d6dau; recomp_jump(c, 0x95d6deu); return;
}
__attribute__((noinline)) void fn_0095d6de(X86 *RECOMP_CTX c) {
    {   /* 0095d6de PUSH 0x9f21bc */
        uint32_t v_ = 0x9f21bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d6e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d6e4 CALL 0x960e6c */
        c->r[4] -= 4; wr32(c->r[4], 0x95d6e9u);
        recomp_call(c, 0x960e6cu);
    }
    c->eip = 0x95d6e4u; recomp_jump(c, 0x95d6e9u); return;
}
__attribute__((noinline)) void fn_0095d6e9(X86 *RECOMP_CTX c) {
    {   /* 0095d6e9 ADD ESP,0x8 */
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
    {   /* 0095d6ec CMP EAX,EDI */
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
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0095d6ee MOV dword ptr [ESI + 0x3c],EAX */
    if (!c->eflags_zf) { c->eip = 0x95d6f1u; recomp_jump(c, 0x95d754u); return; }  /* 0095d6f1 JNE 0x95d754 */
    c->eip = 0x95d6f1u; recomp_jump(c, 0x95d6f3u); return;
}
__attribute__((noinline)) void fn_0095d6f3(X86 *RECOMP_CTX c) {
    {   /* 0095d6f3 SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095d6f6 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 0095d6f8 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 0095d6fc PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d6fe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x6cu);  /* 0095d6ff LEA EAX,dword ptr [ESP + 0x6c] */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095d703 MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[7]));  /* 0095d70a MOV dword ptr [ECX + 0x14],EDI */
    {   /* 0095d70d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x4u), (uint8_t)(0x0u));  /* 0095d70e MOV byte ptr [ECX + 0x4],0x0 */
    {   /* 0095d712 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d717u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d712u; recomp_jump(c, 0x95d717u); return;
}
__attribute__((noinline)) void fn_0095d717(X86 *RECOMP_CTX c) {
    {   /* 0095d717 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d719 CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d71eu);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95d719u; recomp_jump(c, 0x95d71eu); return;
}
__attribute__((noinline)) void fn_0095d71e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x80u));  /* 0095d71e MOV EAX,dword ptr [ESP + 0x80] */
    {   /* 0095d725 ADD ESP,0x20 */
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
    {   /* 0095d728 CMP EAX,EBP */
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
    if (c->eflags_cf) { c->eip = 0x95d72au; recomp_jump(c, 0x95d859u); return; }  /* 0095d72a JB 0x95d859 */
    c->eip = 0x95d72au; recomp_jump(c, 0x95d730u); return;
}
__attribute__((noinline)) void fn_0095d730(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0095d730 MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 0095d734 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d735 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d73au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d735u; recomp_jump(c, 0x95d73au); return;
}
__attribute__((noinline)) void fn_0095d73a(X86 *RECOMP_CTX c) {
    {   /* 0095d73a ADD ESP,0x4 */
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
    {   /* 0095d73d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0095d73f MOV ECX,dword ptr [ESP + 0x38] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d743 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d74a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095d74b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095d74c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095d74d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095d74e ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095d751 RET 0x1c */
}
__attribute__((noinline)) void fn_0095d754(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 0095d754 MOV EAX,dword ptr [ESI + 0x34] */
    c->r[2] = (c->r[4] + 0x13u);  /* 0095d757 LEA EDX,dword ptr [ESP + 0x13] */
    {   /* 0095d75b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d75c INC EAX */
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
    {   /* 0095d75d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0095d75e LEA ECX,dword ptr [ESP + 0x20] */
    wr8((c->r[4] + 0x1bu), (uint8_t)(0x0u));  /* 0095d762 MOV byte ptr [ESP + 0x1b],0x0 */
    {   /* 0095d767 CALL 0x95a9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d76cu);
        recomp_call(c, 0x95a9f0u);
    }
    c->eip = 0x95d767u; recomp_jump(c, 0x95d76cu); return;
}
__attribute__((noinline)) void fn_0095d76c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 0095d76c MOV EAX,dword ptr [ESI + 0x34] */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0095d76f MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 0095d773 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d775 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d776 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095d777 MOV ECX,ESI */
    wr8((c->r[4] + 0x4cu), (uint8_t)(0x1u));  /* 0095d779 MOV byte ptr [ESP + 0x4c],0x1 */
    {   /* 0095d77e CALL 0x95d300 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d783u);
        recomp_call(c, 0x95d300u);
    }
    c->eip = 0x95d77eu; recomp_jump(c, 0x95d783u); return;
}
__attribute__((noinline)) void fn_0095d783(X86 *RECOMP_CTX c) {
    {   /* 0095d783 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95d785u; recomp_jump(c, 0x95d79du); return; }  /* 0095d785 JNE 0x95d79d */
    c->eip = 0x95d785u; recomp_jump(c, 0x95d787u); return;
}
__attribute__((noinline)) void fn_0095d787(X86 *RECOMP_CTX c) {
    {   /* 0095d787 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d789u; recomp_jump(c, 0x95d794u); return; }  /* 0095d789 JE 0x95d794 */
    c->eip = 0x95d789u; recomp_jump(c, 0x95d78bu); return;
}
__attribute__((noinline)) void fn_0095d78b(X86 *RECOMP_CTX c) {
    {   /* 0095d78b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d78c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d791u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d78cu; recomp_jump(c, 0x95d791u); return;
}
__attribute__((noinline)) void fn_0095d791(X86 *RECOMP_CTX c) {
    {   /* 0095d791 ADD ESP,0x4 */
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
    c->eip = 0x95d791u; recomp_jump(c, 0x95d794u); return;
}
__attribute__((noinline)) void fn_0095d794(X86 *RECOMP_CTX c) {
    {   /* 0095d794 CMP dword ptr [ESP + 0x60],EBP */
        uint32_t ad_ = (c->r[4] + 0x60u);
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
    c->eip = 0x95d798u; recomp_jump(c, 0x95d84au); return;  /* 0095d798 JMP 0x95d84a */
}
__attribute__((noinline)) void fn_0095d79d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0095d79d LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0095d7a1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0095d7a2 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0095d7a6 CALL 0x95d430 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d7abu);
        recomp_call(c, 0x95d430u);
    }
    c->eip = 0x95d7a6u; recomp_jump(c, 0x95d7abu); return;
}
__attribute__((noinline)) void fn_0095d7ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0095d7ab MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 0095d7ae CMP EAX,EBP */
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
    c->r[7] = (c->r[6] + 0x20u);  /* 0095d7b0 LEA EDI,dword ptr [ESI + 0x20] */
    wr8((c->r[4] + 0x40u), (uint8_t)(0x2u));  /* 0095d7b3 MOV byte ptr [ESP + 0x40],0x2 */
    if (c->eflags_cf) { c->eip = 0x95d7b8u; recomp_jump(c, 0x95d7bfu); return; }  /* 0095d7b8 JB 0x95d7bf */
    c->eip = 0x95d7b8u; recomp_jump(c, 0x95d7bau); return;
}
__attribute__((noinline)) void fn_0095d7ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0095d7ba MOV EAX,dword ptr [EDI + 0x4] */
    c->eip = 0x95d7bdu; recomp_jump(c, 0x95d7c2u); return;  /* 0095d7bd JMP 0x95d7c2 */
}
__attribute__((noinline)) void fn_0095d7bf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0095d7bf LEA EAX,dword ptr [EDI + 0x4] */
    c->eip = 0x95d7bfu; recomp_jump(c, 0x95d7c2u); return;
}
__attribute__((noinline)) void fn_0095d7c2(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 0095d7c2 MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x5u))) & 0xffu);  /* 0095d7c6 MOV DL,byte ptr [EAX + 0x5] */
    c->r[0] = c->r[5];  /* 0095d7c9 MOV EAX,EBP */
    wr8((c->r[5] + 0x5u), (uint8_t)((uint8_t)c->r[2]));  /* 0095d7cb MOV byte ptr [EBP + 0x5],DL */
    c->r[2] = (c->r[0] + 0x1u);  /* 0095d7ce LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x95d7ceu; recomp_jump(c, 0x95d7d1u); return;
}
__attribute__((noinline)) void fn_0095d7d1(X86 *RECOMP_CTX c) {
L_0095d7d1: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0095d7d1 MOV CL,byte ptr [EAX] */
    {   /* 0095d7d3 INC EAX */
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
    {   /* 0095d7d4 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0095d7d1u); }  /* 0095d7d6 JNE 0x95d7d1 */
    c->eip = 0x95d7d6u; recomp_jump(c, 0x95d7d8u); return;
}
__attribute__((noinline)) void fn_0095d7d8(X86 *RECOMP_CTX c) {
    {   /* 0095d7d8 SUB EAX,EDX */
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
    {   /* 0095d7da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 0095d7db MOV EAX,dword ptr [EDI + 0x14] */
    {   /* 0095d7de PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d7df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d7e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095d7e2 MOV ECX,EDI */
    {   /* 0095d7e4 CALL 0x84f6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d7e9u);
        recomp_call(c, 0x84f6e0u);
    }
    c->eip = 0x95d7e4u; recomp_jump(c, 0x95d7e9u); return;
}
__attribute__((noinline)) void fn_0095d7e9(X86 *RECOMP_CTX c) {
    {   /* 0095d7e9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d7ebu; recomp_jump(c, 0x95d870u); return; }  /* 0095d7eb JE 0x95d870 */
    c->eip = 0x95d7ebu; recomp_jump(c, 0x95d7f1u); return;
}
__attribute__((noinline)) void fn_0095d7f1(X86 *RECOMP_CTX c) {
    {   /* 0095d7f1 SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095d7f4 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 0095d7f6 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 0095d7fa PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d7fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x6cu);  /* 0095d7fe LEA EDX,dword ptr [ESP + 0x6c] */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095d802 MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(0x0u));  /* 0095d809 MOV dword ptr [ECX + 0x14],0x0 */
    {   /* 0095d810 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x4u), (uint8_t)(0x0u));  /* 0095d811 MOV byte ptr [ECX + 0x4],0x0 */
    {   /* 0095d815 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d81au);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d815u; recomp_jump(c, 0x95d81au); return;
}
__attribute__((noinline)) void fn_0095d81a(X86 *RECOMP_CTX c) {
    {   /* 0095d81a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d81c CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d821u);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95d81cu; recomp_jump(c, 0x95d821u); return;
}
__attribute__((noinline)) void fn_0095d821(X86 *RECOMP_CTX c) {
    {   /* 0095d821 ADD ESP,0x20 */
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
    c->r[1] = c->r[6];  /* 0095d824 MOV ECX,ESI */
    {   /* 0095d826 CALL 0x95d240 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d82bu);
        recomp_call(c, 0x95d240u);
    }
    c->eip = 0x95d826u; recomp_jump(c, 0x95d82bu); return;
}
__attribute__((noinline)) void fn_0095d82b(X86 *RECOMP_CTX c) {
    {   /* 0095d82b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d82du; recomp_jump(c, 0x95d838u); return; }  /* 0095d82d JE 0x95d838 */
    c->eip = 0x95d82du; recomp_jump(c, 0x95d82fu); return;
}
__attribute__((noinline)) void fn_0095d82f(X86 *RECOMP_CTX c) {
    {   /* 0095d82f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d830 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d835u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d830u; recomp_jump(c, 0x95d835u); return;
}
__attribute__((noinline)) void fn_0095d835(X86 *RECOMP_CTX c) {
    {   /* 0095d835 ADD ESP,0x4 */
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
    c->eip = 0x95d835u; recomp_jump(c, 0x95d838u); return;
}
__attribute__((noinline)) void fn_0095d838(X86 *RECOMP_CTX c) {
    {   /* 0095d838 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d83au; recomp_jump(c, 0x95d845u); return; }  /* 0095d83a JE 0x95d845 */
    c->eip = 0x95d83au; recomp_jump(c, 0x95d83cu); return;
}
__attribute__((noinline)) void fn_0095d83c(X86 *RECOMP_CTX c) {
    {   /* 0095d83c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d83d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d842u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d83du; recomp_jump(c, 0x95d842u); return;
}
__attribute__((noinline)) void fn_0095d842(X86 *RECOMP_CTX c) {
    {   /* 0095d842 ADD ESP,0x4 */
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
    c->eip = 0x95d842u; recomp_jump(c, 0x95d845u); return;
}
__attribute__((noinline)) void fn_0095d845(X86 *RECOMP_CTX c) {
    {   /* 0095d845 CMP dword ptr [ESP + 0x60],0x10 */
        uint32_t ad_ = (c->r[4] + 0x60u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95d845u; recomp_jump(c, 0x95d84au); return;
}
__attribute__((noinline)) void fn_0095d84a(X86 *RECOMP_CTX c) {
    if (c->eflags_cf) { c->eip = 0x95d84au; recomp_jump(c, 0x95d859u); return; }  /* 0095d84a JB 0x95d859 */
    c->eip = 0x95d84au; recomp_jump(c, 0x95d84cu); return;
}
__attribute__((noinline)) void fn_0095d84c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0095d84c MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 0095d850 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d851 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d856u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95d851u; recomp_jump(c, 0x95d856u); return;
}
__attribute__((noinline)) void fn_0095d856(X86 *RECOMP_CTX c) {
    {   /* 0095d856 ADD ESP,0x4 */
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
    c->eip = 0x95d856u; recomp_jump(c, 0x95d859u); return;
}
__attribute__((noinline)) void fn_0095d859(X86 *RECOMP_CTX c) {
    {   /* 0095d859 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0095d85b MOV ECX,dword ptr [ESP + 0x38] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d85f MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d866 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095d867 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095d868 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095d869 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095d86a ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095d86d RET 0x1c */
}
__attribute__((noinline)) void fn_0095d870(X86 *RECOMP_CTX c) {
    {   /* 0095d870 CMP byte ptr [EBX + 0x5],0x30 */
        uint32_t ad_ = (c->r[3] + 0x5u);
        uint32_t a_ = rd8(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95d874u; recomp_jump(c, 0x95d8e2u); return; }  /* 0095d874 JLE 0x95d8e2 */
    c->eip = 0x95d874u; recomp_jump(c, 0x95d876u); return;
}
__attribute__((noinline)) void fn_0095d876(X86 *RECOMP_CTX c) {
    {   /* 0095d876 CMP dword ptr [EDI + 0x18],0x10 */
        uint32_t ad_ = (c->r[7] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95d87au; recomp_jump(c, 0x95d881u); return; }  /* 0095d87a JB 0x95d881 */
    c->eip = 0x95d87au; recomp_jump(c, 0x95d87cu); return;
}
__attribute__((noinline)) void fn_0095d87c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0095d87c MOV EAX,dword ptr [EDI + 0x4] */
    c->eip = 0x95d87fu; recomp_jump(c, 0x95d884u); return;  /* 0095d87f JMP 0x95d884 */
}
__attribute__((noinline)) void fn_0095d881(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0095d881 LEA EAX,dword ptr [EDI + 0x4] */
    c->eip = 0x95d881u; recomp_jump(c, 0x95d884u); return;
}
__attribute__((noinline)) void fn_0095d884(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x5u))) & 0xffu);  /* 0095d884 MOV CL,byte ptr [EAX + 0x5] */
    {   /* 0095d887 CMP CL,byte ptr [EBX + 0x5] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8((c->r[3] + 0x5u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95d88au; recomp_jump(c, 0x95d8e2u); return; }  /* 0095d88a JE 0x95d8e2 */
    c->eip = 0x95d88au; recomp_jump(c, 0x95d88cu); return;
}
__attribute__((noinline)) void fn_0095d88c(X86 *RECOMP_CTX c) {
    {   /* 0095d88c SUB ESP,0x1c */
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
    c->r[2] = (c->r[4] + 0x64u);  /* 0095d88f LEA EDX,dword ptr [ESP + 0x64] */
    c->r[1] = c->r[4];  /* 0095d893 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 0095d895 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 0095d899 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d89a CALL 0x413f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d89fu);
        recomp_call(c, 0x413f70u);
    }
    c->eip = 0x95d89au; recomp_jump(c, 0x95d89fu); return;
}
__attribute__((noinline)) void fn_0095d89f(X86 *RECOMP_CTX c) {
    {   /* 0095d89f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d8a1 CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d8a6u);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95d8a1u; recomp_jump(c, 0x95d8a6u); return;
}
__attribute__((noinline)) void fn_0095d8a6(X86 *RECOMP_CTX c) {
    {   /* 0095d8a6 ADD ESP,0x20 */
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
    c->r[1] = c->r[6];  /* 0095d8a9 MOV ECX,ESI */
    {   /* 0095d8ab CALL 0x95d240 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d8b0u);
        recomp_call(c, 0x95d240u);
    }
    c->eip = 0x95d8abu; recomp_jump(c, 0x95d8b0u); return;
}
__attribute__((noinline)) void fn_0095d8b0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x28u);  /* 0095d8b0 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0095d8b4 CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d8b9u);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x95d8b4u; recomp_jump(c, 0x95d8b9u); return;
}
__attribute__((noinline)) void fn_0095d8b9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0095d8b9 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0095d8bd CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d8c2u);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x95d8bdu; recomp_jump(c, 0x95d8c2u); return;
}
__attribute__((noinline)) void fn_0095d8c2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x48u);  /* 0095d8c2 LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 0095d8c6 CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d8cbu);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95d8c6u; recomp_jump(c, 0x95d8cbu); return;
}
__attribute__((noinline)) void fn_0095d8cb(X86 *RECOMP_CTX c) {
    {   /* 0095d8cb XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0095d8cd MOV ECX,dword ptr [ESP + 0x38] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d8d1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d8d8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095d8d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095d8da POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095d8db POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095d8dc ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095d8df RET 0x1c */
}
__attribute__((noinline)) void fn_0095d8e2(X86 *RECOMP_CTX c) {
    {   /* 0095d8e2 CMP dword ptr [EDI + 0x18],0x10 */
        uint32_t ad_ = (c->r[7] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95d8e6u; recomp_jump(c, 0x95d8edu); return; }  /* 0095d8e6 JB 0x95d8ed */
    c->eip = 0x95d8e6u; recomp_jump(c, 0x95d8e8u); return;
}
__attribute__((noinline)) void fn_0095d8e8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0095d8e8 MOV EDI,dword ptr [EDI + 0x4] */
    c->eip = 0x95d8ebu; recomp_jump(c, 0x95d8f0u); return;  /* 0095d8eb JMP 0x95d8f0 */
}
__attribute__((noinline)) void fn_0095d8ed(X86 *RECOMP_CTX c) {
    {   /* 0095d8ed ADD EDI,0x4 */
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
    c->eip = 0x95d8edu; recomp_jump(c, 0x95d8f0u); return;
}
__attribute__((noinline)) void fn_0095d8f0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x5u))) & 0xffu);  /* 0095d8f0 MOV AL,byte ptr [EBX + 0x5] */
    {   /* 0095d8f3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d8f5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x50u);  /* 0095d8f7 LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0095d8fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0095d8fc MOV ECX,dword ptr [ESP + 0x20] */
    wr8((c->r[7] + 0x5u), (uint8_t)((uint8_t)c->r[0]));  /* 0095d900 MOV byte ptr [EDI + 0x5],AL */
    {   /* 0095d903 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d908u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d903u; recomp_jump(c, 0x95d908u); return;
}
__attribute__((noinline)) void fn_0095d908(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x28u);  /* 0095d908 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0095d90c CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d911u);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x95d90cu; recomp_jump(c, 0x95d911u); return;
}
__attribute__((noinline)) void fn_0095d911(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0095d911 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0095d915 CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d91au);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x95d915u; recomp_jump(c, 0x95d91au); return;
}
__attribute__((noinline)) void fn_0095d91a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x48u);  /* 0095d91a LEA ECX,dword ptr [ESP + 0x48] */
    {   /* 0095d91e CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d923u);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95d91eu; recomp_jump(c, 0x95d923u); return;
}
__attribute__((noinline)) void fn_0095d923(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0095d923 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 0095d927 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095d928 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095d929 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0095d92a MOV AL,0x1 */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095d92c MOV dword ptr FS:[0x0],ECX */
    {   /* 0095d933 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095d934 ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095d937 RET 0x1c */
}
__attribute__((noinline)) void fn_0095d940(X86 *RECOMP_CTX c) {
    {   /* 0095d940 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d942 PUSH 0x998058 */
        uint32_t v_ = 0x998058u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095d947 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095d94d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095d94e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095d955 SUB ESP,0x20 */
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
    {   /* 0095d958 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d959 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d95a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d95b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0095d95c MOV EDI,ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x5cu))) & 0xffu);  /* 0095d95e MOV CL,byte ptr [ESP + 0x5c] */
    {   /* 0095d962 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095d964 CMP CL,BL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 0095d966 MOV dword ptr [ESP + 0x38],EBX */
    c->r[0] = 0x1u;  /* 0095d96a MOV EAX,0x1 */
    if (c->eflags_zf) { c->eip = 0x95d96fu; recomp_jump(c, 0x95d976u); return; }  /* 0095d96f JE 0x95d976 */
    c->eip = 0x95d96fu; recomp_jump(c, 0x95d971u); return;
}
__attribute__((noinline)) void fn_0095d971(X86 *RECOMP_CTX c) {
    c->r[0] = 0x100u;  /* 0095d971 MOV EAX,0x100 */
    c->eip = 0x95d971u; recomp_jump(c, 0x95d976u); return;
}
__attribute__((noinline)) void fn_0095d976(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 0095d976 MOV ECX,dword ptr [ESP + 0x58] */
    c->r[5] = 0x10u;  /* 0095d97a MOV EBP,0x10 */
    {   /* 0095d97f CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0095d981 MOV ECX,dword ptr [ESP + 0x44] */
    if (!c->eflags_cf) { c->eip = 0x95d985u; recomp_jump(c, 0x95d98bu); return; }  /* 0095d985 JAE 0x95d98b */
    c->eip = 0x95d985u; recomp_jump(c, 0x95d987u); return;
}
__attribute__((noinline)) void fn_0095d987(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x44u);  /* 0095d987 LEA ECX,dword ptr [ESP + 0x44] */
    c->eip = 0x95d987u; recomp_jump(c, 0x95d98bu); return;
}
__attribute__((noinline)) void fn_0095d98b(X86 *RECOMP_CTX c) {
    {   /* 0095d98b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d98c PUSH 0x2800 */
        uint32_t v_ = 0x2800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d991 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d992 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d993 CALL 0x431360 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d998u);
        recomp_call(c, 0x431360u);
    }
    c->eip = 0x95d993u; recomp_jump(c, 0x95d998u); return;
}
__attribute__((noinline)) void fn_0095d998(X86 *RECOMP_CTX c) {
    {   /* 0095d998 ADD ESP,0x10 */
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
    {   /* 0095d99b CMP EAX,EBX */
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
    wr32((c->r[7] + 0x40u), (uint32_t)(c->r[0]));  /* 0095d99d MOV dword ptr [EDI + 0x40],EAX */
    if (!c->eflags_zf) { c->eip = 0x95d9a0u; recomp_jump(c, 0x95d9dau); return; }  /* 0095d9a0 JNE 0x95d9da */
    c->eip = 0x95d9a0u; recomp_jump(c, 0x95d9a2u); return;
}
__attribute__((noinline)) void fn_0095d9a2(X86 *RECOMP_CTX c) {
    {   /* 0095d9a2 SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095d9a5 MOV ECX,ESP */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[4]));  /* 0095d9a7 MOV dword ptr [ESP + 0x78],ESP */
    {   /* 0095d9ab PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d9ad PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x64u);  /* 0095d9ae LEA EAX,dword ptr [ESP + 0x64] */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095d9b2 MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[3]));  /* 0095d9b9 MOV dword ptr [ECX + 0x14],EBX */
    {   /* 0095d9bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x4u), (uint8_t)((uint8_t)c->r[3]));  /* 0095d9bd MOV byte ptr [ECX + 0x4],BL */
    {   /* 0095d9c0 CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d9c5u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95d9c0u; recomp_jump(c, 0x95d9c5u); return;
}
__attribute__((noinline)) void fn_0095d9c5(X86 *RECOMP_CTX c) {
    {   /* 0095d9c5 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d9c7 CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d9ccu);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95d9c7u; recomp_jump(c, 0x95d9ccu); return;
}
__attribute__((noinline)) void fn_0095d9cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x78u));  /* 0095d9cc MOV EAX,dword ptr [ESP + 0x78] */
    {   /* 0095d9d0 ADD ESP,0x20 */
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
    {   /* 0095d9d3 CMP EAX,EBP */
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
    c->eip = 0x95d9d5u; recomp_jump(c, 0x95daffu); return;  /* 0095d9d5 JMP 0x95daff */
}
__attribute__((noinline)) void fn_0095d9da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x34u));  /* 0095d9da MOV EAX,dword ptr [EDI + 0x34] */
    c->r[2] = (c->r[4] + 0x5cu);  /* 0095d9dd LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 0095d9e1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d9e2 INC EAX */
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
    {   /* 0095d9e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0095d9e4 LEA ECX,dword ptr [ESP + 0x18] */
    wr8((c->r[4] + 0x64u), (uint8_t)((uint8_t)c->r[3]));  /* 0095d9e8 MOV byte ptr [ESP + 0x64],BL */
    {   /* 0095d9ec CALL 0x95a9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95d9f1u);
        recomp_call(c, 0x95a9f0u);
    }
    c->eip = 0x95d9ecu; recomp_jump(c, 0x95d9f1u); return;
}
__attribute__((noinline)) void fn_0095d9f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x34u));  /* 0095d9f1 MOV EAX,dword ptr [EDI + 0x34] */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0095d9f4 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0095d9f8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d9fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095d9fb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095d9fc MOV ECX,EDI */
    wr8((c->r[4] + 0x44u), (uint8_t)(0x1u));  /* 0095d9fe MOV byte ptr [ESP + 0x44],0x1 */
    {   /* 0095da03 CALL 0x95d100 */
        c->r[4] -= 4; wr32(c->r[4], 0x95da08u);
        recomp_call(c, 0x95d100u);
    }
    c->eip = 0x95da03u; recomp_jump(c, 0x95da08u); return;
}
__attribute__((noinline)) void fn_0095da08(X86 *RECOMP_CTX c) {
    {   /* 0095da08 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95da0au; recomp_jump(c, 0x95da47u); return; }  /* 0095da0a JNE 0x95da47 */
    c->eip = 0x95da0au; recomp_jump(c, 0x95da0cu); return;
}
__attribute__((noinline)) void fn_0095da0c(X86 *RECOMP_CTX c) {
    {   /* 0095da0c CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x95da0eu; recomp_jump(c, 0x95da19u); return; }  /* 0095da0e JE 0x95da19 */
    c->eip = 0x95da0eu; recomp_jump(c, 0x95da10u); return;
}
__attribute__((noinline)) void fn_0095da10(X86 *RECOMP_CTX c) {
    {   /* 0095da10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095da11 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95da16u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95da11u; recomp_jump(c, 0x95da16u); return;
}
__attribute__((noinline)) void fn_0095da16(X86 *RECOMP_CTX c) {
    {   /* 0095da16 ADD ESP,0x4 */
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
    c->eip = 0x95da16u; recomp_jump(c, 0x95da19u); return;
}
__attribute__((noinline)) void fn_0095da19(X86 *RECOMP_CTX c) {
    {   /* 0095da19 CMP dword ptr [ESP + 0x58],EBP */
        uint32_t ad_ = (c->r[4] + 0x58u);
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
    if (c->eflags_cf) { c->eip = 0x95da1du; recomp_jump(c, 0x95db0eu); return; }  /* 0095da1d JB 0x95db0e */
    c->eip = 0x95da1du; recomp_jump(c, 0x95da23u); return;
}
__attribute__((noinline)) void fn_0095da23(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 0095da23 MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 0095da27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095da28 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95da2du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95da28u; recomp_jump(c, 0x95da2du); return;
}
__attribute__((noinline)) void fn_0095da2d(X86 *RECOMP_CTX c) {
    {   /* 0095da2d ADD ESP,0x4 */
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
    {   /* 0095da30 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0095da32 MOV ECX,dword ptr [ESP + 0x30] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095da36 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095da3d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095da3e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095da3f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095da40 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095da41 ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0095da44 RET 0x20 */
}
__attribute__((noinline)) void fn_0095da47(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0095da47 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0095da4b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0095da4c LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0095da50 CALL 0x95d430 */
        c->r[4] -= 4; wr32(c->r[4], 0x95da55u);
        recomp_call(c, 0x95d430u);
    }
    c->eip = 0x95da50u; recomp_jump(c, 0x95da55u); return;
}
__attribute__((noinline)) void fn_0095da55(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 0095da55 MOV EAX,dword ptr [EDI + 0x38] */
    {   /* 0095da58 CMP EAX,EBP */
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
    c->r[6] = (c->r[7] + 0x20u);  /* 0095da5a LEA ESI,dword ptr [EDI + 0x20] */
    wr8((c->r[4] + 0x38u), (uint8_t)(0x2u));  /* 0095da5d MOV byte ptr [ESP + 0x38],0x2 */
    if (c->eflags_cf) { c->eip = 0x95da62u; recomp_jump(c, 0x95da69u); return; }  /* 0095da62 JB 0x95da69 */
    c->eip = 0x95da62u; recomp_jump(c, 0x95da64u); return;
}
__attribute__((noinline)) void fn_0095da64(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095da64 MOV EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x95da67u; recomp_jump(c, 0x95da6cu); return;  /* 0095da67 JMP 0x95da6c */
}
__attribute__((noinline)) void fn_0095da69(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0095da69 LEA EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x95da69u; recomp_jump(c, 0x95da6cu); return;
}
__attribute__((noinline)) void fn_0095da6c(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0095da6c MOV EBP,dword ptr [ESP + 0x24] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x5u))) & 0xffu);  /* 0095da70 MOV DL,byte ptr [EAX + 0x5] */
    c->r[0] = c->r[5];  /* 0095da73 MOV EAX,EBP */
    wr8((c->r[5] + 0x5u), (uint8_t)((uint8_t)c->r[2]));  /* 0095da75 MOV byte ptr [EBP + 0x5],DL */
    c->r[2] = (c->r[0] + 0x1u);  /* 0095da78 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x95da7bu; recomp_jump(c, 0x95da80u); return;  /* 0095da7b JMP 0x95da80 */
}
__attribute__((noinline)) void fn_0095da80(X86 *RECOMP_CTX c) {
L_0095da80: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0095da80 MOV CL,byte ptr [EAX] */
    {   /* 0095da82 INC EAX */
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
    {   /* 0095da83 CMP CL,BL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0095da80u); }  /* 0095da85 JNE 0x95da80 */
    c->eip = 0x95da85u; recomp_jump(c, 0x95da87u); return;
}
__attribute__((noinline)) void fn_0095da87(X86 *RECOMP_CTX c) {
    {   /* 0095da87 SUB EAX,EDX */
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
    {   /* 0095da89 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0095da8a MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0095da8d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095da8e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095da8f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095da90 MOV ECX,ESI */
    {   /* 0095da92 CALL 0x84f6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95da97u);
        recomp_call(c, 0x84f6e0u);
    }
    c->eip = 0x95da92u; recomp_jump(c, 0x95da97u); return;
}
__attribute__((noinline)) void fn_0095da97(X86 *RECOMP_CTX c) {
    {   /* 0095da97 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95da99u; recomp_jump(c, 0x95db25u); return; }  /* 0095da99 JE 0x95db25 */
    c->eip = 0x95da99u; recomp_jump(c, 0x95da9fu); return;
}
__attribute__((noinline)) void fn_0095da9f(X86 *RECOMP_CTX c) {
    {   /* 0095da9f SUB ESP,0x1c */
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
    c->r[1] = c->r[4];  /* 0095daa2 MOV ECX,ESP */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[4]));  /* 0095daa4 MOV dword ptr [ESP + 0x78],ESP */
    {   /* 0095daa8 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095daaa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x64u);  /* 0095daab LEA EDX,dword ptr [ESP + 0x64] */
    wr32((c->r[1] + 0x18u), (uint32_t)(0xfu));  /* 0095daaf MOV dword ptr [ECX + 0x18],0xf */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[3]));  /* 0095dab6 MOV dword ptr [ECX + 0x14],EBX */
    {   /* 0095dab9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x4u), (uint8_t)((uint8_t)c->r[3]));  /* 0095daba MOV byte ptr [ECX + 0x4],BL */
    {   /* 0095dabd CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dac2u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95dabdu; recomp_jump(c, 0x95dac2u); return;
}
__attribute__((noinline)) void fn_0095dac2(X86 *RECOMP_CTX c) {
    {   /* 0095dac2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dac4 CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dac9u);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95dac4u; recomp_jump(c, 0x95dac9u); return;
}
__attribute__((noinline)) void fn_0095dac9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x40u));  /* 0095dac9 MOV ECX,dword ptr [EDI + 0x40] */
    {   /* 0095dacc ADD ESP,0x20 */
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
    {   /* 0095dacf CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x95dad1u; recomp_jump(c, 0x95dad9u); return; }  /* 0095dad1 JE 0x95dad9 */
    c->eip = 0x95dad1u; recomp_jump(c, 0x95dad3u); return;
}
__attribute__((noinline)) void fn_0095dad3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0095dad3 MOV EAX,dword ptr [ECX] */
    {   /* 0095dad5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dad7 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x95dad9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95dad7u; recomp_jump(c, 0x95dad9u); return;
}
__attribute__((noinline)) void fn_0095dad9(X86 *RECOMP_CTX c) {
    {   /* 0095dad9 CMP EBP,EBX */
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
    wr32((c->r[7] + 0x40u), (uint32_t)(c->r[3]));  /* 0095dadb MOV dword ptr [EDI + 0x40],EBX */
    if (c->eflags_zf) { c->eip = 0x95dadeu; recomp_jump(c, 0x95dae9u); return; }  /* 0095dade JE 0x95dae9 */
    c->eip = 0x95dadeu; recomp_jump(c, 0x95dae0u); return;
}
__attribute__((noinline)) void fn_0095dae0(X86 *RECOMP_CTX c) {
    {   /* 0095dae0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dae1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dae6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95dae1u; recomp_jump(c, 0x95dae6u); return;
}
__attribute__((noinline)) void fn_0095dae6(X86 *RECOMP_CTX c) {
    {   /* 0095dae6 ADD ESP,0x4 */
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
    c->eip = 0x95dae6u; recomp_jump(c, 0x95dae9u); return;
}
__attribute__((noinline)) void fn_0095dae9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0095dae9 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0095daed CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x95daefu; recomp_jump(c, 0x95dafau); return; }  /* 0095daef JE 0x95dafa */
    c->eip = 0x95daefu; recomp_jump(c, 0x95daf1u); return;
}
__attribute__((noinline)) void fn_0095daf1(X86 *RECOMP_CTX c) {
    {   /* 0095daf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095daf2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95daf7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95daf2u; recomp_jump(c, 0x95daf7u); return;
}
__attribute__((noinline)) void fn_0095daf7(X86 *RECOMP_CTX c) {
    {   /* 0095daf7 ADD ESP,0x4 */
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
    c->eip = 0x95daf7u; recomp_jump(c, 0x95dafau); return;
}
__attribute__((noinline)) void fn_0095dafa(X86 *RECOMP_CTX c) {
    {   /* 0095dafa CMP dword ptr [ESP + 0x58],0x10 */
        uint32_t ad_ = (c->r[4] + 0x58u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95dafau; recomp_jump(c, 0x95daffu); return;
}
__attribute__((noinline)) void fn_0095daff(X86 *RECOMP_CTX c) {
    if (c->eflags_cf) { c->eip = 0x95daffu; recomp_jump(c, 0x95db0eu); return; }  /* 0095daff JB 0x95db0e */
    c->eip = 0x95daffu; recomp_jump(c, 0x95db01u); return;
}
__attribute__((noinline)) void fn_0095db01(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0095db01 MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 0095db05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095db06 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95db0bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95db06u; recomp_jump(c, 0x95db0bu); return;
}
__attribute__((noinline)) void fn_0095db0b(X86 *RECOMP_CTX c) {
    {   /* 0095db0b ADD ESP,0x4 */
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
    c->eip = 0x95db0bu; recomp_jump(c, 0x95db0eu); return;
}
__attribute__((noinline)) void fn_0095db0e(X86 *RECOMP_CTX c) {
    {   /* 0095db0e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0095db10 MOV ECX,dword ptr [ESP + 0x30] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095db14 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095db1b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095db1c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095db1d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095db1e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095db1f ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0095db22 RET 0x20 */
}
__attribute__((noinline)) void fn_0095db25(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0095db25 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0095db29 CMP byte ptr [ECX + 0x5],0x30 */
        uint32_t ad_ = (c->r[1] + 0x5u);
        uint32_t a_ = rd8(ad_), b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95db2du; recomp_jump(c, 0x95db9bu); return; }  /* 0095db2d JLE 0x95db9b */
    c->eip = 0x95db2du; recomp_jump(c, 0x95db2fu); return;
}
__attribute__((noinline)) void fn_0095db2f(X86 *RECOMP_CTX c) {
    {   /* 0095db2f CMP dword ptr [ESI + 0x18],0x10 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95db33u; recomp_jump(c, 0x95db3au); return; }  /* 0095db33 JB 0x95db3a */
    c->eip = 0x95db33u; recomp_jump(c, 0x95db35u); return;
}
__attribute__((noinline)) void fn_0095db35(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095db35 MOV EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x95db38u; recomp_jump(c, 0x95db3du); return;  /* 0095db38 JMP 0x95db3d */
}
__attribute__((noinline)) void fn_0095db3a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0095db3a LEA EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x95db3au; recomp_jump(c, 0x95db3du); return;
}
__attribute__((noinline)) void fn_0095db3d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x5u))) & 0xffu);  /* 0095db3d MOV DL,byte ptr [EAX + 0x5] */
    {   /* 0095db40 CMP DL,byte ptr [ECX + 0x5] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8((c->r[1] + 0x5u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95db43u; recomp_jump(c, 0x95db9bu); return; }  /* 0095db43 JE 0x95db9b */
    c->eip = 0x95db43u; recomp_jump(c, 0x95db45u); return;
}
__attribute__((noinline)) void fn_0095db45(X86 *RECOMP_CTX c) {
    {   /* 0095db45 SUB ESP,0x1c */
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
    c->r[0] = (c->r[4] + 0x5cu);  /* 0095db48 LEA EAX,dword ptr [ESP + 0x5c] */
    c->r[1] = c->r[4];  /* 0095db4c MOV ECX,ESP */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[4]));  /* 0095db4e MOV dword ptr [ESP + 0x78],ESP */
    {   /* 0095db52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095db53 CALL 0x413f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x95db58u);
        recomp_call(c, 0x413f70u);
    }
    c->eip = 0x95db53u; recomp_jump(c, 0x95db58u); return;
}
__attribute__((noinline)) void fn_0095db58(X86 *RECOMP_CTX c) {
    {   /* 0095db58 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095db5a CALL 0x95dcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95db5fu);
        recomp_call(c, 0x95dcf0u);
    }
    c->eip = 0x95db5au; recomp_jump(c, 0x95db5fu); return;
}
__attribute__((noinline)) void fn_0095db5f(X86 *RECOMP_CTX c) {
    {   /* 0095db5f ADD ESP,0x20 */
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
    c->r[1] = c->r[7];  /* 0095db62 MOV ECX,EDI */
    {   /* 0095db64 CALL 0x955ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95db69u);
        recomp_call(c, 0x955ff0u);
    }
    c->eip = 0x95db64u; recomp_jump(c, 0x95db69u); return;
}
__attribute__((noinline)) void fn_0095db69(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0095db69 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0095db6d CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95db72u);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x95db6du; recomp_jump(c, 0x95db72u); return;
}
__attribute__((noinline)) void fn_0095db72(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0095db72 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0095db76 CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95db7bu);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x95db76u; recomp_jump(c, 0x95db7bu); return;
}
__attribute__((noinline)) void fn_0095db7b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x40u);  /* 0095db7b LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 0095db7f CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95db84u);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95db7fu; recomp_jump(c, 0x95db84u); return;
}
__attribute__((noinline)) void fn_0095db84(X86 *RECOMP_CTX c) {
    {   /* 0095db84 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0095db86 MOV ECX,dword ptr [ESP + 0x30] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095db8a MOV dword ptr FS:[0x0],ECX */
    {   /* 0095db91 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095db92 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095db93 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095db94 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095db95 ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0095db98 RET 0x20 */
}
__attribute__((noinline)) void fn_0095db9b(X86 *RECOMP_CTX c) {
    {   /* 0095db9b CMP dword ptr [ESI + 0x18],0x10 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95db9fu; recomp_jump(c, 0x95dba6u); return; }  /* 0095db9f JB 0x95dba6 */
    c->eip = 0x95db9fu; recomp_jump(c, 0x95dba1u); return;
}
__attribute__((noinline)) void fn_0095dba1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0095dba1 MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x95dba4u; recomp_jump(c, 0x95dba9u); return;  /* 0095dba4 JMP 0x95dba9 */
}
__attribute__((noinline)) void fn_0095dba6(X86 *RECOMP_CTX c) {
    {   /* 0095dba6 ADD ESI,0x4 */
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
    c->eip = 0x95dba6u; recomp_jump(c, 0x95dba9u); return;
}
__attribute__((noinline)) void fn_0095dba9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[1] + 0x5u))) & 0xffu);  /* 0095dba9 MOV CL,byte ptr [ECX + 0x5] */
    {   /* 0095dbac PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dbae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x48u);  /* 0095dbaf LEA EDX,dword ptr [ESP + 0x48] */
    wr8((c->r[6] + 0x5u), (uint8_t)((uint8_t)c->r[1]));  /* 0095dbb3 MOV byte ptr [ESI + 0x5],CL */
    {   /* 0095dbb6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x4u);  /* 0095dbb7 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0095dbba CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dbbfu);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x95dbbau; recomp_jump(c, 0x95dbbfu); return;
}
__attribute__((noinline)) void fn_0095dbbf(X86 *RECOMP_CTX c) {
    {   /* 0095dbbf CMP dword ptr [EDI + 0x40],EBX */
        uint32_t ad_ = (c->r[7] + 0x40u);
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
    c->r[1] = (c->r[4] + 0x20u);  /* 0095dbc2 LEA ECX,dword ptr [ESP + 0x20] */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0095dbc6 SETNE BL */
    {   /* 0095dbc9 CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dbceu);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x95dbc9u; recomp_jump(c, 0x95dbceu); return;
}
__attribute__((noinline)) void fn_0095dbce(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0095dbce LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0095dbd2 CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dbd7u);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x95dbd2u; recomp_jump(c, 0x95dbd7u); return;
}
__attribute__((noinline)) void fn_0095dbd7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x40u);  /* 0095dbd7 LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 0095dbdb CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dbe0u);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95dbdbu; recomp_jump(c, 0x95dbe0u); return;
}
__attribute__((noinline)) void fn_0095dbe0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0095dbe0 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0095dbe4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095dbe5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095dbe6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0095dbe7 MOV AL,BL */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095dbe9 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095dbf0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095dbf1 ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0095dbf4 RET 0x20 */
}
__attribute__((noinline)) void fn_0095dc00(X86 *RECOMP_CTX c) {
    {   /* 0095dc00 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0095dc01 MOV EBP,ESP */
    {   /* 0095dc03 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095dc06 SUB ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb54110u)) & 0xffu);  /* 0095dc09 MOV AL,byte ptr [0xb54110] */
    {   /* 0095dc0e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095dc10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x95dc11u; recomp_jump(c, 0x95dc2au); return; }  /* 0095dc11 JNE 0x95dc2a */
    c->eip = 0x95dc11u; recomp_jump(c, 0x95dc13u); return;
}
__attribute__((noinline)) void fn_0095dc13(X86 *RECOMP_CTX c) {
    {   /* 0095dc13 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dc15 CALL 0x96331b */
        c->r[4] -= 4; wr32(c->r[4], 0x95dc1au);
        recomp_call(c, 0x96331bu);
    }
    c->eip = 0x95dc15u; recomp_jump(c, 0x95dc1au); return;
}
__attribute__((noinline)) void fn_0095dc1a(X86 *RECOMP_CTX c) {
    {   /* 0095dc1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dc1b CALL 0x963354 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dc20u);
        recomp_call(c, 0x963354u);
    }
    c->eip = 0x95dc1bu; recomp_jump(c, 0x95dc20u); return;
}
__attribute__((noinline)) void fn_0095dc20(X86 *RECOMP_CTX c) {
    {   /* 0095dc20 ADD ESP,0x8 */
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
    wr8(0xb54110u, (uint8_t)(0x1u));  /* 0095dc23 MOV byte ptr [0xb54110],0x1 */
    c->eip = 0x95dc23u; recomp_jump(c, 0x95dc2au); return;
}
__attribute__((noinline)) void fn_0095dc2a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 0095dc2a FLD double ptr [0x9fb158] */
    c->r[6] = 0x4u;  /* 0095dc30 MOV ESI,0x4 */
    {   /* 0095dc35 FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    c->r[4] = c->r[4];  /* 0095dc39 LEA ESP,dword ptr [ESP] */
    c->eip = 0x95dc39u; recomp_jump(c, 0x95dc40u); return;
}
__attribute__((noinline)) void fn_0095dc40(X86 *RECOMP_CTX c) {
    {   /* 0095dc40 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dc45u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x95dc40u; recomp_jump(c, 0x95dc45u); return;
}
__attribute__((noinline)) void fn_0095dc45(X86 *RECOMP_CTX c) {
    {   /* 0095dc45 DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0095dc46 MOV dword ptr [ESP + 0x4],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4u)));  /* 0095dc4a FILD dword ptr [ESP + 0x4] */
    fpush(c, rdf64((c->r[4] + 0x8u)));  /* 0095dc4e FLD double ptr [ESP + 0x8] */
    {   /* 0095dc52 FMUL double ptr [0xa60800] */
        double v_ = rdf64(0xa60800u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0095dc58 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0095dc5a FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    if (!c->eflags_zf) { c->eip = 0x95dc5eu; recomp_jump(c, 0x95dc40u); return; }  /* 0095dc5e JNE 0x95dc40 */
    c->eip = 0x95dc5eu; recomp_jump(c, 0x95dc60u); return;
}
__attribute__((noinline)) void fn_0095dc60(X86 *RECOMP_CTX c) {
    fpush(c, rdf64((c->r[4] + 0x8u)));  /* 0095dc60 FLD double ptr [ESP + 0x8] */
    {   /* 0095dc64 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095dc65 FMUL double ptr [0xa607f8] */
        double v_ = rdf64(0xa607f8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[4] = c->r[5];  /* 0095dc6b MOV ESP,EBP */
    {   /* 0095dc6d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095dc6e RET */
}
__attribute__((noinline)) void fn_0095dc70(X86 *RECOMP_CTX c) {
    {   /* 0095dc70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0095dc71 MOV EBP,ESP */
    {   /* 0095dc73 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095dc76 SUB ESP,0x8 */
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
    c->eip = 0x95dc79u; recomp_jump(c, 0x95dc80u); return;  /* 0095dc79 JMP 0x95dc80 */
}
__attribute__((noinline)) void fn_0095dc7b(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0095dc7b FSTP ST0 */
    fdrop(c);  /* 0095dc7d FSTP ST0 */
    ;  /* 0095dc7f NOP */
    c->eip = 0x95dc7fu; recomp_jump(c, 0x95dc80u); return;
}
__attribute__((noinline)) void fn_0095dc80(X86 *RECOMP_CTX c) {
    {   /* 0095dc80 CALL 0x95dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dc85u);
        recomp_call(c, 0x95dc00u);
    }
    c->eip = 0x95dc80u; recomp_jump(c, 0x95dc85u); return;
}
__attribute__((noinline)) void fn_0095dc85(X86 *RECOMP_CTX c) {
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0095dc85 FADD ST0,ST0 */
    {   /* 0095dc87 FSUB double ptr [0x9ebfb8] */
        double v_ = rdf64(0x9ebfb8u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0095dc8d FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0095dc90 CALL 0x95dc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dc95u);
        recomp_call(c, 0x95dc00u);
    }
    c->eip = 0x95dc90u; recomp_jump(c, 0x95dc95u); return;
}
__attribute__((noinline)) void fn_0095dc95(X86 *RECOMP_CTX c) {
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0095dc95 FADD ST0,ST0 */
    {   /* 0095dc97 FSUB double ptr [0x9ebfb8] */
        double v_ = rdf64(0x9ebfb8u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0095dc9d FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0095dc9f FMUL ST1 */
    fpush(c, rdf64(c->r[4]));  /* 0095dca1 FLD double ptr [ESP] */
    {   /* 0095dca4 FMUL double ptr [ESP] */
        double v_ = rdf64(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0095dca7 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), rdf64(0x9ebfb8u));  /* 0095dca9 FCOM double ptr [0x9ebfb8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0095dcaf FNSTSW AX */
    {   /* 0095dcb1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95dcb4u; recomp_jump(c, 0x95dc7bu); return; }  /* 0095dcb4 JE 0x95dc7b */
    c->eip = 0x95dcb4u; recomp_jump(c, 0x95dcb6u); return;
}
__attribute__((noinline)) void fn_0095dcb6(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 0095dcb6 FLD double ptr [0x9fb158] */
    fpush_st(c, 1);  /* 0095dcbc FLD ST1 */
    {   /* 0095dcbe FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0095dcc0 FNSTSW AX */
    {   /* 0095dcc2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x95dcc5u; recomp_jump(c, 0x95dc7bu); return; }  /* 0095dcc5 JNP 0x95dc7b */
    c->eip = 0x95dcc5u; recomp_jump(c, 0x95dcc7u); return;
}
__attribute__((noinline)) void fn_0095dcc7(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 0095dcc7 FLD ST0 */
    fpush(c, 0.69314718055994530942);  /* 0095dcc9 FLDLN2 */
    fxch(c, 1);  /* 0095dccb FXCH ST0,ST1 */
    {   /* 0095dccd FYL2X */
        fset(c, 1, fx87_exact(c, ST(c, 1) * log2(ST(c, 0))));
        fdrop(c);
    }
    fset(c, 0, fx87(c, fdivz(c, ST(c, 0), ST(c, 1))));  /* 0095dccf FDIV ST1 */
    {   /* 0095dcd1 FMUL double ptr [0xa60808] */
        double v_ = rdf64(0xa60808u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0095dcd7 FSQRT */
    {   /* 0095dcd9 FMULP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) * ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0095dcdb FSTP ST0 */
    c->r[4] = c->r[5];  /* 0095dcdd MOV ESP,EBP */
    {   /* 0095dcdf POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095dce0 RET */
}
__attribute__((noinline)) void fn_0095dcf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0095dcf0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095dcf6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dcf8 PUSH 0x998078 */
        uint32_t v_ = 0x998078u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dcfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095dcfe MOV dword ptr FS:[0x0],ESP */
    {   /* 0095dd05 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dd06 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dd07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xb54120u);  /* 0095dd08 MOV EAX,dword ptr [0xb54120] */
    {   /* 0095dd0d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 0095dd0f MOV EBP,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0095dd13 MOV dword ptr [ESP + 0x14],0x0 */
    if (!c->eflags_zf) { c->eip = 0x95dd1bu; recomp_jump(c, 0x95dd6fu); return; }  /* 0095dd1b JNE 0x95dd6f */
    c->eip = 0x95dd1bu; recomp_jump(c, 0x95dd1du); return;
}
__attribute__((noinline)) void fn_0095dd1d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0095dd1d MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0095dd21 CMP EAX,0x100 */
        uint32_t a_ = c->r[0], b_ = 0x100u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0095dd26 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32(0xb54120u, (uint32_t)(c->r[1]));  /* 0095dd2a MOV dword ptr [0xb54120],ECX */
    if (c->eflags_cf) { c->eip = 0x95dd30u; recomp_jump(c, 0x95dd46u); return; }  /* 0095dd30 JB 0x95dd46 */
    c->eip = 0x95dd30u; recomp_jump(c, 0x95dd32u); return;
}
__attribute__((noinline)) void fn_0095dd32(X86 *RECOMP_CTX c) {
    {   /* 0095dd32 PUSH 0x41 */
        uint32_t v_ = 0x41u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dd34 PUSH 0xa60818 */
        uint32_t v_ = 0xa60818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dd39 CALL 0x955fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dd3eu);
        recomp_call(c, 0x955fd0u);
    }
    c->eip = 0x95dd39u; recomp_jump(c, 0x95dd3eu); return;
}
__attribute__((noinline)) void fn_0095dd3e(X86 *RECOMP_CTX c) {
    {   /* 0095dd3e ADD ESP,0x8 */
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
    c->r[0] = 0xffu;  /* 0095dd41 MOV EAX,0xff */
    c->eip = 0x95dd41u; recomp_jump(c, 0x95dd46u); return;
}
__attribute__((noinline)) void fn_0095dd46(X86 *RECOMP_CTX c) {
    {   /* 0095dd46 CMP EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0095dd49 MOV ESI,dword ptr [ESP + 0x24] */
    if (!c->eflags_cf) { c->eip = 0x95dd4du; recomp_jump(c, 0x95dd53u); return; }  /* 0095dd4d JAE 0x95dd53 */
    c->eip = 0x95dd4du; recomp_jump(c, 0x95dd4fu); return;
}
__attribute__((noinline)) void fn_0095dd4f(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[4] + 0x24u);  /* 0095dd4f LEA ESI,dword ptr [ESP + 0x24] */
    c->eip = 0x95dd4fu; recomp_jump(c, 0x95dd53u); return;
}
__attribute__((noinline)) void fn_0095dd53(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0095dd53 MOV ECX,EAX */
    c->r[2] = c->r[1];  /* 0095dd55 MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0095dd57 SHR ECX,0x2 */
    c->r[7] = 0xb54124u;  /* 0095dd5a MOV EDI,0xb54124 */
    rep_movsd(c);  /* 0095dd5f MOVSD.REP */
    c->r[1] = c->r[2];  /* 0095dd61 MOV ECX,EDX */
    {   /* 0095dd63 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0095dd66 MOVSB.REP */
    wr8((c->r[0] + 0xb54124u), (uint8_t)(0x0u));  /* 0095dd68 MOV byte ptr [EAX + 0xb54124],0x0 */
    c->eip = 0x95dd68u; recomp_jump(c, 0x95dd6fu); return;
}
__attribute__((noinline)) void fn_0095dd6f(X86 *RECOMP_CTX c) {
    {   /* 0095dd6f CMP EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95dd72u; recomp_jump(c, 0x95dd81u); return; }  /* 0095dd72 JB 0x95dd81 */
    c->eip = 0x95dd72u; recomp_jump(c, 0x95dd74u); return;
}
__attribute__((noinline)) void fn_0095dd74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0095dd74 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0095dd78 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dd79 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dd7eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95dd79u; recomp_jump(c, 0x95dd7eu); return;
}
__attribute__((noinline)) void fn_0095dd7e(X86 *RECOMP_CTX c) {
    {   /* 0095dd7e ADD ESP,0x4 */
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
    c->eip = 0x95dd7eu; recomp_jump(c, 0x95dd81u); return;
}
__attribute__((noinline)) void fn_0095dd81(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0095dd81 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0095dd85 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095dd86 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095dd87 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095dd8e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095dd8f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095dd92 RET */
}
__attribute__((noinline)) void fn_0095ddf0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[1] + 0x18u);  /* 0095ddf0 LEA EDX,dword ptr [ECX + 0x18] */
    wr32((c->r[1] + 0x20u), (uint32_t)(c->r[2]));  /* 0095ddf3 MOV dword ptr [ECX + 0x20],EDX */
    c->r[2] = (c->r[1] + 0x1cu);  /* 0095ddf6 LEA EDX,dword ptr [ECX + 0x1c] */
    wr32((c->r[1] + 0x24u), (uint32_t)(c->r[2]));  /* 0095ddf9 MOV dword ptr [ECX + 0x24],EDX */
    c->r[0] = (c->r[1] + 0x8u);  /* 0095ddfc LEA EAX,dword ptr [ECX + 0x8] */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[0]));  /* 0095ddff MOV dword ptr [ECX + 0x10],EAX */
    c->r[2] = (c->r[1] + 0x28u);  /* 0095de02 LEA EDX,dword ptr [ECX + 0x28] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[2]));  /* 0095de05 MOV dword ptr [ECX + 0x30],EDX */
    c->r[0] = (c->r[1] + 0xcu);  /* 0095de08 LEA EAX,dword ptr [ECX + 0xc] */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[0]));  /* 0095de0b MOV dword ptr [ECX + 0x14],EAX */
    c->r[2] = (c->r[1] + 0x2cu);  /* 0095de0e LEA EDX,dword ptr [ECX + 0x2c] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[2]));  /* 0095de11 MOV dword ptr [ECX + 0x34],EDX */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0095de14 MOV dword ptr [EAX],0x0 */
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 0095de1a MOV EAX,dword ptr [ECX + 0x24] */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0095de1d MOV dword ptr [EAX],0x0 */
    c->r[2] = rd32((c->r[1] + 0x34u));  /* 0095de23 MOV EDX,dword ptr [ECX + 0x34] */
    wr32(c->r[2], (uint32_t)(0x0u));  /* 0095de26 MOV dword ptr [EDX],0x0 */
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 0095de2c MOV EAX,dword ptr [ECX + 0x10] */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0095de2f MOV dword ptr [EAX],0x0 */
    c->r[2] = rd32((c->r[1] + 0x20u));  /* 0095de35 MOV EDX,dword ptr [ECX + 0x20] */
    wr32(c->r[2], (uint32_t)(0x0u));  /* 0095de38 MOV dword ptr [EDX],0x0 */
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 0095de3e MOV EAX,dword ptr [ECX + 0x30] */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0095de41 MOV dword ptr [EAX],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095de47 RET */
}
__attribute__((noinline)) void fn_0095de50(X86 *RECOMP_CTX c) {
    {   /* 0095de50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095de52 PUSH 0x99809b */
        uint32_t v_ = 0x99809bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095de57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095de5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095de5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095de65 SUB ESP,0x88 */
        uint32_t a_ = c->r[4], b_ = 0x88u;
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
    c->r[0] = rd32((c->r[4] + 0xa0u));  /* 0095de6b MOV EAX,dword ptr [ESP + 0xa0] */
    {   /* 0095de72 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095de73 MOV ESI,ECX */
    {   /* 0095de75 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0095de76 MOV dword ptr [ESP + 0x8],ESI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0095de7a MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0095de7d PUSH 0xa1de04 */
        uint32_t v_ = 0xa1de04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0095de82 LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x9cu), (uint32_t)(0x0u));  /* 0095de86 MOV dword ptr [ESP + 0x9c],0x0 */
    wr32(c->r[6], (uint32_t)(0xa60900u));  /* 0095de91 MOV dword ptr [ESI],0xa60900 */
    {   /* 0095de97 CALL 0x95f7c2 */
        c->r[4] -= 4; wr32(c->r[4], 0x95de9cu);
        recomp_call(c, 0x95f7c2u);
    }
    c->eip = 0x95de97u; recomp_jump(c, 0x95de9cu); return;
}
__attribute__((noinline)) void fn_0095de9c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 0095de9c LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0095dea0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dea1 CALL 0x95fc91 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dea6u);
        recomp_call(c, 0x95fc91u);
    }
    c->eip = 0x95dea1u; recomp_jump(c, 0x95dea6u); return;
}
__attribute__((noinline)) void fn_0095dea6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0095dea6 MOV ECX,dword ptr [EAX] */
    c->r[2] = (c->r[6] + 0x8u);  /* 0095dea8 LEA EDX,dword ptr [ESI + 0x8] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0095deab MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0095dead MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0095deb0 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0095deb3 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0095deb6 MOV dword ptr [EDX + 0x8],ECX */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0095deb9 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0095debc ADD ESP,0x4 */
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
    c->r[1] = (c->r[4] + 0x1cu);  /* 0095debf LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 0095dec3 MOV dword ptr [EDX + 0xc],EAX */
    {   /* 0095dec6 CALL 0x95f6ff */
        c->r[4] -= 4; wr32(c->r[4], 0x95decbu);
        recomp_call(c, 0x95f6ffu);
    }
    c->eip = 0x95dec6u; recomp_jump(c, 0x95decbu); return;
}
__attribute__((noinline)) void fn_0095decb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xa0u));  /* 0095decb MOV EDI,dword ptr [ESP + 0xa0] */
    {   /* 0095ded2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95ded4u; recomp_jump(c, 0x95df07u); return; }  /* 0095ded4 JE 0x95df07 */
    c->eip = 0x95ded4u; recomp_jump(c, 0x95ded6u); return;
}
__attribute__((noinline)) void fn_0095ded6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0095ded6 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0095ded9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95dedbu; recomp_jump(c, 0x95dee8u); return; }  /* 0095dedb JLE 0x95dee8 */
    c->eip = 0x95dedbu; recomp_jump(c, 0x95deddu); return;
}
__attribute__((noinline)) void fn_0095dedd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0095dedd MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 0095dee0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dee1 CALL 0x9600b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dee6u);
        recomp_call(c, 0x9600b9u);
    }
    c->eip = 0x95dee1u; recomp_jump(c, 0x95dee6u); return;
}
__attribute__((noinline)) void fn_0095dee6(X86 *RECOMP_CTX c) {
    c->eip = 0x95dee6u; recomp_jump(c, 0x95def3u); return;  /* 0095dee6 JMP 0x95def3 */
}
__attribute__((noinline)) void fn_0095dee8(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x95dee8u; recomp_jump(c, 0x95def6u); return; }  /* 0095dee8 JGE 0x95def6 */
    c->eip = 0x95dee8u; recomp_jump(c, 0x95deeau); return;
}
__attribute__((noinline)) void fn_0095deea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0095deea MOV EDX,dword ptr [ESI + 0x10] */
    {   /* 0095deed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095deee CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95def3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95deeeu; recomp_jump(c, 0x95def3u); return;
}
__attribute__((noinline)) void fn_0095def3(X86 *RECOMP_CTX c) {
    {   /* 0095def3 ADD ESP,0x4 */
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
    c->eip = 0x95def3u; recomp_jump(c, 0x95def6u); return;
}
__attribute__((noinline)) void fn_0095def6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xa4u))) & 0xffu);  /* 0095def6 MOV AL,byte ptr [ESP + 0xa4] */
    {   /* 0095defd NEG AL */
        uint32_t b_ = (uint8_t)c->r[0], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[7]));  /* 0095deff MOV dword ptr [ESI + 0x10],EDI */
    {   /* 0095df02 SBB EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0095df04 MOV dword ptr [ESI + 0x14],EAX */
    c->eip = 0x95df04u; recomp_jump(c, 0x95df07u); return;
}
__attribute__((noinline)) void fn_0095df07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x90u));  /* 0095df07 MOV ECX,dword ptr [ESP + 0x90] */
    {   /* 0095df0e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0095df0f MOV EAX,ESI */
    {   /* 0095df11 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095df12 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095df19 ADD ESP,0x94 */
        uint32_t a_ = c->r[4], b_ = 0x94u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095df1f RET 0xc */
}
__attribute__((noinline)) void fn_0095df30(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[4] + 0x4u)));  /* 0095df30 MOVZX EAX,byte ptr [ESP + 0x4] */
    {   /* 0095df35 ADD ECX,0x8 */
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
    {   /* 0095df38 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095df39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095df3a CALL 0x95fd5c */
        c->r[4] -= 4; wr32(c->r[4], 0x95df3fu);
        recomp_call(c, 0x95fd5cu);
    }
    c->eip = 0x95df3au; recomp_jump(c, 0x95df3fu); return;
}
__attribute__((noinline)) void fn_0095df3f(X86 *RECOMP_CTX c) {
    {   /* 0095df3f ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095df42 RET 0x4 */
}
__attribute__((noinline)) void fn_0095df50(X86 *RECOMP_CTX c) {
    {   /* 0095df50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0095df51 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0095df55 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0095df56 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0095df5a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x95df5cu; recomp_jump(c, 0x95df77u); return; }  /* 0095df5c JE 0x95df77 */
    c->eip = 0x95df5cu; recomp_jump(c, 0x95df5eu); return;
}
__attribute__((noinline)) void fn_0095df5e(X86 *RECOMP_CTX c) {
    {   /* 0095df5e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[1] + 0x8u);  /* 0095df5f LEA EDI,dword ptr [ECX + 0x8] */
    c->eip = 0x95df5fu; recomp_jump(c, 0x95df62u); return;
}
__attribute__((noinline)) void fn_0095df62(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[6]));  /* 0095df62 MOVZX EAX,byte ptr [ESI] */
    {   /* 0095df65 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095df66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095df67 CALL 0x95fd5c */
        c->r[4] -= 4; wr32(c->r[4], 0x95df6cu);
        recomp_call(c, 0x95fd5cu);
    }
    c->eip = 0x95df67u; recomp_jump(c, 0x95df6cu); return;
}
__attribute__((noinline)) void fn_0095df6c(X86 *RECOMP_CTX c) {
    {   /* 0095df6c ADD ESP,0x8 */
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
    wr8(c->r[6], (uint8_t)((uint8_t)c->r[0]));  /* 0095df6f MOV byte ptr [ESI],AL */
    {   /* 0095df71 INC ESI */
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
    {   /* 0095df72 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x95df74u; recomp_jump(c, 0x95df62u); return; }  /* 0095df74 JNE 0x95df62 */
    c->eip = 0x95df74u; recomp_jump(c, 0x95df76u); return;
}
__attribute__((noinline)) void fn_0095df76(X86 *RECOMP_CTX c) {
    {   /* 0095df76 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x95df76u; recomp_jump(c, 0x95df77u); return;
}
__attribute__((noinline)) void fn_0095df77(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095df77 MOV EAX,ESI */
    {   /* 0095df79 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095df7a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095df7b RET 0x8 */
}
__attribute__((noinline)) void fn_0095df80(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[4] + 0x4u)));  /* 0095df80 MOVZX EAX,byte ptr [ESP + 0x4] */
    {   /* 0095df85 ADD ECX,0x8 */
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
    {   /* 0095df88 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095df89 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095df8a CALL 0x95fee8 */
        c->r[4] -= 4; wr32(c->r[4], 0x95df8fu);
        recomp_call(c, 0x95fee8u);
    }
    c->eip = 0x95df8au; recomp_jump(c, 0x95df8fu); return;
}
__attribute__((noinline)) void fn_0095df8f(X86 *RECOMP_CTX c) {
    {   /* 0095df8f ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095df92 RET 0x4 */
}
__attribute__((noinline)) void fn_0095dfa0(X86 *RECOMP_CTX c) {
    {   /* 0095dfa0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0095dfa1 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0095dfa5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0095dfa6 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0095dfaa CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x95dfacu; recomp_jump(c, 0x95dfc7u); return; }  /* 0095dfac JE 0x95dfc7 */
    c->eip = 0x95dfacu; recomp_jump(c, 0x95dfaeu); return;
}
__attribute__((noinline)) void fn_0095dfae(X86 *RECOMP_CTX c) {
    {   /* 0095dfae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[1] + 0x8u);  /* 0095dfaf LEA EDI,dword ptr [ECX + 0x8] */
    c->eip = 0x95dfafu; recomp_jump(c, 0x95dfb2u); return;
}
__attribute__((noinline)) void fn_0095dfb2(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[6]));  /* 0095dfb2 MOVZX EAX,byte ptr [ESI] */
    {   /* 0095dfb5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dfb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095dfb7 CALL 0x95fee8 */
        c->r[4] -= 4; wr32(c->r[4], 0x95dfbcu);
        recomp_call(c, 0x95fee8u);
    }
    c->eip = 0x95dfb7u; recomp_jump(c, 0x95dfbcu); return;
}
__attribute__((noinline)) void fn_0095dfbc(X86 *RECOMP_CTX c) {
    {   /* 0095dfbc ADD ESP,0x8 */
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
    wr8(c->r[6], (uint8_t)((uint8_t)c->r[0]));  /* 0095dfbf MOV byte ptr [ESI],AL */
    {   /* 0095dfc1 INC ESI */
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
    {   /* 0095dfc2 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x95dfc4u; recomp_jump(c, 0x95dfb2u); return; }  /* 0095dfc4 JNE 0x95dfb2 */
    c->eip = 0x95dfc4u; recomp_jump(c, 0x95dfc6u); return;
}
__attribute__((noinline)) void fn_0095dfc6(X86 *RECOMP_CTX c) {
    {   /* 0095dfc6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x95dfc6u; recomp_jump(c, 0x95dfc7u); return;
}
__attribute__((noinline)) void fn_0095dfc7(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095dfc7 MOV EAX,ESI */
    {   /* 0095dfc9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095dfca POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095dfcb RET 0x8 */
}
__attribute__((noinline)) void fn_0095dfd0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0095dfd0 MOV AL,byte ptr [ESP + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095dfd4 RET 0x4 */
}
__attribute__((noinline)) void fn_0095dfe0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0095dfe0 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0095dfe4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0095dfe5 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[1] = c->r[0];  /* 0095dfe9 MOV ECX,EAX */
    {   /* 0095dfeb SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    c->r[2] = c->r[1];  /* 0095dfed MOV EDX,ECX */
    {   /* 0095dfef PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0095dff0 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0095dff4 SHR ECX,0x2 */
    rep_movsd(c);  /* 0095dff7 MOVSD.REP */
    c->r[1] = c->r[2];  /* 0095dff9 MOV ECX,EDX */
    {   /* 0095dffb AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0095dffe MOVSB.REP */
    {   /* 0095e000 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095e001 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095e002 RET 0xc */
}
__attribute__((noinline)) void fn_0095e010(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0095e010 MOV AL,byte ptr [ESP + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095e014 RET 0x8 */
}
__attribute__((noinline)) void fn_0095e020(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0095e020 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0095e024 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0095e025 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[1] = c->r[0];  /* 0095e029 MOV ECX,EAX */
    {   /* 0095e02b SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    c->r[2] = c->r[1];  /* 0095e02d MOV EDX,ECX */
    {   /* 0095e02f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0095e030 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0095e034 SHR ECX,0x2 */
    rep_movsd(c);  /* 0095e037 MOVSD.REP */
    c->r[1] = c->r[2];  /* 0095e039 MOV ECX,EDX */
    {   /* 0095e03b AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0095e03e MOVSB.REP */
    {   /* 0095e040 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095e041 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0095e042 RET 0x10 */
}
__attribute__((noinline)) void fn_0095e050(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0095e050 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095e056 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e058 PUSH 0x9980bb */
        uint32_t v_ = 0x9980bbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e05d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095e05e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095e065 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0095e066 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0095e06a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e06cu; recomp_jump(c, 0x95e0a0u); return; }  /* 0095e06c JE 0x95e0a0 */
    c->eip = 0x95e06cu; recomp_jump(c, 0x95e06eu); return;
}
__attribute__((noinline)) void fn_0095e06e(X86 *RECOMP_CTX c) {
    {   /* 0095e06e CMP dword ptr [ESI],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x95e071u; recomp_jump(c, 0x95e0a0u); return; }  /* 0095e071 JNE 0x95e0a0 */
    c->eip = 0x95e071u; recomp_jump(c, 0x95e073u); return;
}
__attribute__((noinline)) void fn_0095e073(X86 *RECOMP_CTX c) {
    {   /* 0095e073 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e075 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e07au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95e075u; recomp_jump(c, 0x95e07au); return;
}
__attribute__((noinline)) void fn_0095e07a(X86 *RECOMP_CTX c) {
    {   /* 0095e07a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0095e07d MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0095e081 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0095e083 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x95e08bu; recomp_jump(c, 0x95e09cu); return; }  /* 0095e08b JE 0x95e09c */
    c->eip = 0x95e08bu; recomp_jump(c, 0x95e08du); return;
}
__attribute__((noinline)) void fn_0095e08d(X86 *RECOMP_CTX c) {
    {   /* 0095e08d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e08f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e091 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0095e093 MOV ECX,EAX */
    {   /* 0095e095 CALL 0x95de50 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e09au);
        recomp_call(c, 0x95de50u);
    }
    c->eip = 0x95e095u; recomp_jump(c, 0x95e09au); return;
}
__attribute__((noinline)) void fn_0095e09a(X86 *RECOMP_CTX c) {
    c->eip = 0x95e09au; recomp_jump(c, 0x95e09eu); return;  /* 0095e09a JMP 0x95e09e */
}
__attribute__((noinline)) void fn_0095e09c(X86 *RECOMP_CTX c) {
    {   /* 0095e09c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95e09cu; recomp_jump(c, 0x95e09eu); return;
}
__attribute__((noinline)) void fn_0095e09e(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0095e09e MOV dword ptr [ESI],EAX */
    c->eip = 0x95e09eu; recomp_jump(c, 0x95e0a0u); return;
}
__attribute__((noinline)) void fn_0095e0a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0095e0a0 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = 0x2u;  /* 0095e0a4 MOV EAX,0x2 */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095e0a9 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095e0b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095e0b1 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e0b4 RET */
}
__attribute__((noinline)) void fn_0095e0c0(X86 *RECOMP_CTX c) {
    {   /* 0095e0c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e0c1 MOV ESI,ECX */
    {   /* 0095e0c3 CALL 0x95e0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e0c8u);
        recomp_call(c, 0x95e0e0u);
    }
    c->eip = 0x95e0c3u; recomp_jump(c, 0x95e0c8u); return;
}
__attribute__((noinline)) void fn_0095e0c8(X86 *RECOMP_CTX c) {
    {   /* 0095e0c8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e0cdu; recomp_jump(c, 0x95e0d8u); return; }  /* 0095e0cd JE 0x95e0d8 */
    c->eip = 0x95e0cdu; recomp_jump(c, 0x95e0cfu); return;
}
__attribute__((noinline)) void fn_0095e0cf(X86 *RECOMP_CTX c) {
    {   /* 0095e0cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e0d0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e0d5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95e0d0u; recomp_jump(c, 0x95e0d5u); return;
}
__attribute__((noinline)) void fn_0095e0d5(X86 *RECOMP_CTX c) {
    {   /* 0095e0d5 ADD ESP,0x4 */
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
    c->eip = 0x95e0d5u; recomp_jump(c, 0x95e0d8u); return;
}
__attribute__((noinline)) void fn_0095e0d8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095e0d8 MOV EAX,ESI */
    {   /* 0095e0da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e0db RET 0x4 */
}
__attribute__((noinline)) void fn_0095e0e0(X86 *RECOMP_CTX c) {
    {   /* 0095e0e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e0e1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0095e0e3 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0095e0e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa60900u));  /* 0095e0e8 MOV dword ptr [ESI],0xa60900 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95e0eeu; recomp_jump(c, 0x95e104u); return; }  /* 0095e0ee JLE 0x95e104 */
    c->eip = 0x95e0eeu; recomp_jump(c, 0x95e0f0u); return;
}
__attribute__((noinline)) void fn_0095e0f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0095e0f0 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0095e0f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e0f4 CALL 0x9600b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e0f9u);
        recomp_call(c, 0x9600b9u);
    }
    c->eip = 0x95e0f4u; recomp_jump(c, 0x95e0f9u); return;
}
__attribute__((noinline)) void fn_0095e0f9(X86 *RECOMP_CTX c) {
    {   /* 0095e0f9 ADD ESP,0x4 */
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
    wr32(c->r[6], (uint32_t)(0xa601c4u));  /* 0095e0fc MOV dword ptr [ESI],0xa601c4 */
    {   /* 0095e102 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e103 RET */
}
__attribute__((noinline)) void fn_0095e104(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x95e104u; recomp_jump(c, 0x95e112u); return; }  /* 0095e104 JGE 0x95e112 */
    c->eip = 0x95e104u; recomp_jump(c, 0x95e106u); return;
}
__attribute__((noinline)) void fn_0095e106(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0095e106 MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 0095e109 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e10a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e10fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95e10au; recomp_jump(c, 0x95e10fu); return;
}
__attribute__((noinline)) void fn_0095e10f(X86 *RECOMP_CTX c) {
    {   /* 0095e10f ADD ESP,0x4 */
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
    c->eip = 0x95e10fu; recomp_jump(c, 0x95e112u); return;
}
__attribute__((noinline)) void fn_0095e112(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa601c4u));  /* 0095e112 MOV dword ptr [ESI],0xa601c4 */
    {   /* 0095e118 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e119 RET */
}
__attribute__((noinline)) void fn_0095e120(X86 *RECOMP_CTX c) {
    {   /* 0095e120 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e121 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0095e122 MOV EBX,ECX */
    {   /* 0095e124 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x38u));  /* 0095e125 MOV EDI,dword ptr [EBX + 0x38] */
    {   /* 0095e128 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[3], (uint32_t)(0xa60928u));  /* 0095e12a MOV dword ptr [EBX],0xa60928 */
    if (c->eflags_zf) { c->eip = 0x95e130u; recomp_jump(c, 0x95e180u); return; }  /* 0095e130 JE 0x95e180 */
    c->eip = 0x95e130u; recomp_jump(c, 0x95e132u); return;
}
__attribute__((noinline)) void fn_0095e132(X86 *RECOMP_CTX c) {
    {   /* 0095e132 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[7]);  /* 0095e133 MOV ESI,dword ptr [EDI] */
    {   /* 0095e135 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e137u; recomp_jump(c, 0x95e176u); return; }  /* 0095e137 JE 0x95e176 */
    c->eip = 0x95e137u; recomp_jump(c, 0x95e139u); return;
}
__attribute__((noinline)) void fn_0095e139(X86 *RECOMP_CTX c) {
    {   /* 0095e139 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0095e13b LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0095e13f CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e144u);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95e13fu; recomp_jump(c, 0x95e144u); return;
}
__attribute__((noinline)) void fn_0095e144(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095e144 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0095e147 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x95e149u; recomp_jump(c, 0x95e154u); return; }  /* 0095e149 JBE 0x95e154 */
    c->eip = 0x95e149u; recomp_jump(c, 0x95e14bu); return;
}
__attribute__((noinline)) void fn_0095e14b(X86 *RECOMP_CTX c) {
    {   /* 0095e14b CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95e14eu; recomp_jump(c, 0x95e154u); return; }  /* 0095e14e JAE 0x95e154 */
    c->eip = 0x95e14eu; recomp_jump(c, 0x95e150u); return;
}
__attribute__((noinline)) void fn_0095e150(X86 *RECOMP_CTX c) {
    {   /* 0095e150 DEC EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0095e151 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x95e151u; recomp_jump(c, 0x95e154u); return;
}
__attribute__((noinline)) void fn_0095e154(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0095e154 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0095e157 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e159 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0095e15b SETNE AL */
    c->r[1] = (c->r[4] + 0xcu);  /* 0095e15e LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0095e162 DEC EAX */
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
    {   /* 0095e163 AND ESI,EAX */
        uint32_t r_ = (c->r[6] & c->r[0]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e165 CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e16au);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95e165u; recomp_jump(c, 0x95e16au); return;
}
__attribute__((noinline)) void fn_0095e16a(X86 *RECOMP_CTX c) {
    {   /* 0095e16a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e16cu; recomp_jump(c, 0x95e176u); return; }  /* 0095e16c JE 0x95e176 */
    c->eip = 0x95e16cu; recomp_jump(c, 0x95e16eu); return;
}
__attribute__((noinline)) void fn_0095e16e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0095e16e MOV EDX,dword ptr [ESI] */
    {   /* 0095e170 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095e172 MOV ECX,ESI */
    {   /* 0095e174 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x95e176u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e174u; recomp_jump(c, 0x95e176u); return;
}
__attribute__((noinline)) void fn_0095e176(X86 *RECOMP_CTX c) {
    {   /* 0095e176 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e177 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e17cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95e177u; recomp_jump(c, 0x95e17cu); return;
}
__attribute__((noinline)) void fn_0095e17c(X86 *RECOMP_CTX c) {
    {   /* 0095e17c ADD ESP,0x4 */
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
    {   /* 0095e17f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x95e17fu; recomp_jump(c, 0x95e180u); return;
}
__attribute__((noinline)) void fn_0095e180(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 0095e180 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 0095e183 CALL 0x95fb5f */
        c->r[4] -= 4; wr32(c->r[4], 0x95e188u);
        recomp_call(c, 0x95fb5fu);
    }
    c->eip = 0x95e183u; recomp_jump(c, 0x95e188u); return;
}
__attribute__((noinline)) void fn_0095e188(X86 *RECOMP_CTX c) {
    {   /* 0095e188 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095e189 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095e18a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e18b RET */
}
__attribute__((noinline)) void fn_0095e190(X86 *RECOMP_CTX c) {
    {   /* 0095e190 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e193 RET 0x4 */
}
__attribute__((noinline)) void fn_0095e1a0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0095e1a0 MOV EAX,ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095e1a2 RET 0x8 */
}
__attribute__((noinline)) void fn_0095e1b0(X86 *RECOMP_CTX c) {
    {   /* 0095e1b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e1b1 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0095e1b3 MOV EAX,dword ptr [ESI] */
    {   /* 0095e1b5 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x95e1b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e1b5u; recomp_jump(c, 0x95e1b8u); return;
}
__attribute__((noinline)) void fn_0095e1b8(X86 *RECOMP_CTX c) {
    {   /* 0095e1b8 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e1bbu; recomp_jump(c, 0x95e1c1u); return; }  /* 0095e1bb JNE 0x95e1c1 */
    c->eip = 0x95e1bbu; recomp_jump(c, 0x95e1bdu); return;
}
__attribute__((noinline)) void fn_0095e1bd(X86 *RECOMP_CTX c) {
    {   /* 0095e1bd OR EAX,EAX */
        uint32_t r_ = (c->r[0] | c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e1bf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e1c0 RET */
}
__attribute__((noinline)) void fn_0095e1c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0095e1c1 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0095e1c4 DEC dword ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->r[6] = rd32((c->r[6] + 0x20u));  /* 0095e1c6 MOV ESI,dword ptr [ESI + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0095e1c9 MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[0] + 0x1u);  /* 0095e1cb LEA ECX,dword ptr [EAX + 0x1] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0095e1ce MOV dword ptr [ESI],ECX */
    c->r[0] = (uint32_t)(rd8(c->r[0]));  /* 0095e1d0 MOVZX EAX,byte ptr [EAX] */
    {   /* 0095e1d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e1d4 RET */
}
__attribute__((noinline)) void fn_0095e1e0(X86 *RECOMP_CTX c) {
    {   /* 0095e1e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e1e1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e1e2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0095e1e3 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0095e1e7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e1e9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 0095e1eb MOV EBX,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0095e1ed MOV dword ptr [ESP + 0x8],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95e1f1u; recomp_jump(c, 0x95e278u); return; }  /* 0095e1f1 JLE 0x95e278 */
    c->eip = 0x95e1f1u; recomp_jump(c, 0x95e1f7u); return;
}
__attribute__((noinline)) void fn_0095e1f7(X86 *RECOMP_CTX c) {
    {   /* 0095e1f7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0095e1f8 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 0095e1fc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 0095e1fd LEA ECX,dword ptr [ECX] */
    c->eip = 0x95e1fdu; recomp_jump(c, 0x95e200u); return;
}
__attribute__((noinline)) void fn_0095e200(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x20u));  /* 0095e200 MOV EAX,dword ptr [EBX + 0x20] */
    c->r[6] = rd32(c->r[0]);  /* 0095e203 MOV ESI,dword ptr [EAX] */
    {   /* 0095e205 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e207u; recomp_jump(c, 0x95e250u); return; }  /* 0095e207 JE 0x95e250 */
    c->eip = 0x95e207u; recomp_jump(c, 0x95e209u); return;
}
__attribute__((noinline)) void fn_0095e209(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x30u));  /* 0095e209 MOV ECX,dword ptr [EBX + 0x30] */
    c->r[0] = rd32(c->r[1]);  /* 0095e20c MOV EAX,dword ptr [ECX] */
    {   /* 0095e20e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95e210u; recomp_jump(c, 0x95e250u); return; }  /* 0095e210 JLE 0x95e250 */
    c->eip = 0x95e210u; recomp_jump(c, 0x95e212u); return;
}
__attribute__((noinline)) void fn_0095e212(X86 *RECOMP_CTX c) {
    {   /* 0095e212 CMP EDI,EAX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x95e214u; recomp_jump(c, 0x95e218u); return; }  /* 0095e214 JGE 0x95e218 */
    c->eip = 0x95e214u; recomp_jump(c, 0x95e216u); return;
}
__attribute__((noinline)) void fn_0095e216(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0095e216 MOV EAX,EDI */
    c->eip = 0x95e216u; recomp_jump(c, 0x95e218u); return;
}
__attribute__((noinline)) void fn_0095e218(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0095e218 MOV ECX,EAX */
    c->r[2] = c->r[1];  /* 0095e21a MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0095e21c SHR ECX,0x2 */
    c->r[7] = c->r[5];  /* 0095e21f MOV EDI,EBP */
    rep_movsd(c);  /* 0095e221 MOVSD.REP */
    c->r[1] = c->r[2];  /* 0095e223 MOV ECX,EDX */
    {   /* 0095e225 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0095e228 MOVSB.REP */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0095e22a MOV ECX,dword ptr [ESP + 0x10] */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0095e22e MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0095e232 ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0095e234 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32((c->r[3] + 0x30u));  /* 0095e238 MOV ECX,dword ptr [EBX + 0x30] */
    {   /* 0095e23b SUB dword ptr [ECX],EAX */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[3] + 0x20u));  /* 0095e23d MOV ECX,dword ptr [EBX + 0x20] */
    c->r[2] = rd32(c->r[1]);  /* 0095e240 MOV EDX,dword ptr [ECX] */
    {   /* 0095e242 SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0095e244 ADD EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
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
    {   /* 0095e246 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0095e248 MOV dword ptr [ESP + 0x1c],EDI */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0095e24c MOV dword ptr [ECX],EDX */
    c->eip = 0x95e24eu; recomp_jump(c, 0x95e26eu); return;  /* 0095e24e JMP 0x95e26e */
}
__attribute__((noinline)) void fn_0095e250(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0095e250 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0095e252 MOV ECX,EBX */
    {   /* 0095e254 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x95e257u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e254u; recomp_jump(c, 0x95e257u); return;
}
__attribute__((noinline)) void fn_0095e257(X86 *RECOMP_CTX c) {
    {   /* 0095e257 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e25au; recomp_jump(c, 0x95e272u); return; }  /* 0095e25a JE 0x95e272 */
    c->eip = 0x95e25au; recomp_jump(c, 0x95e25cu); return;
}
__attribute__((noinline)) void fn_0095e25c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0095e25c MOV ECX,dword ptr [ESP + 0x10] */
    wr8(c->r[5], (uint8_t)((uint8_t)c->r[0]));  /* 0095e260 MOV byte ptr [EBP],AL */
    {   /* 0095e263 INC EBP */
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
    {   /* 0095e264 INC ECX */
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
    {   /* 0095e265 DEC EDI */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0095e266 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0095e26a MOV dword ptr [ESP + 0x1c],EDI */
    c->eip = 0x95e26au; recomp_jump(c, 0x95e26eu); return;
}
__attribute__((noinline)) void fn_0095e26e(X86 *RECOMP_CTX c) {
    {   /* 0095e26e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x95e270u; recomp_jump(c, 0x95e200u); return; }  /* 0095e270 JG 0x95e200 */
    c->eip = 0x95e270u; recomp_jump(c, 0x95e272u); return;
}
__attribute__((noinline)) void fn_0095e272(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0095e272 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0095e276 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095e277 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x95e277u; recomp_jump(c, 0x95e278u); return;
}
__attribute__((noinline)) void fn_0095e278(X86 *RECOMP_CTX c) {
    {   /* 0095e278 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095e279 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095e27a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095e27b RET 0x8 */
}
__attribute__((noinline)) void fn_0095e280(X86 *RECOMP_CTX c) {
    {   /* 0095e280 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e281 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e282 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0095e283 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0095e287 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e289 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 0095e28b MOV EBX,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0095e28d MOV dword ptr [ESP + 0x8],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95e291u; recomp_jump(c, 0x95e31cu); return; }  /* 0095e291 JLE 0x95e31c */
    c->eip = 0x95e291u; recomp_jump(c, 0x95e297u); return;
}
__attribute__((noinline)) void fn_0095e297(X86 *RECOMP_CTX c) {
    {   /* 0095e297 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0095e298 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 0095e29c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 0095e29d LEA ECX,dword ptr [ECX] */
    c->eip = 0x95e29du; recomp_jump(c, 0x95e2a0u); return;
}
__attribute__((noinline)) void fn_0095e2a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0095e2a0 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32(c->r[0]);  /* 0095e2a3 MOV EDI,dword ptr [EAX] */
    {   /* 0095e2a5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e2a7u; recomp_jump(c, 0x95e2f2u); return; }  /* 0095e2a7 JE 0x95e2f2 */
    c->eip = 0x95e2a7u; recomp_jump(c, 0x95e2a9u); return;
}
__attribute__((noinline)) void fn_0095e2a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x34u));  /* 0095e2a9 MOV ECX,dword ptr [EBX + 0x34] */
    c->r[0] = rd32(c->r[1]);  /* 0095e2ac MOV EAX,dword ptr [ECX] */
    {   /* 0095e2ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95e2b0u; recomp_jump(c, 0x95e2f2u); return; }  /* 0095e2b0 JLE 0x95e2f2 */
    c->eip = 0x95e2b0u; recomp_jump(c, 0x95e2b2u); return;
}
__attribute__((noinline)) void fn_0095e2b2(X86 *RECOMP_CTX c) {
    {   /* 0095e2b2 CMP ESI,EAX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x95e2b4u; recomp_jump(c, 0x95e2b8u); return; }  /* 0095e2b4 JGE 0x95e2b8 */
    c->eip = 0x95e2b4u; recomp_jump(c, 0x95e2b6u); return;
}
__attribute__((noinline)) void fn_0095e2b6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095e2b6 MOV EAX,ESI */
    c->eip = 0x95e2b6u; recomp_jump(c, 0x95e2b8u); return;
}
__attribute__((noinline)) void fn_0095e2b8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0095e2b8 MOV ECX,EAX */
    c->r[2] = c->r[1];  /* 0095e2ba MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0095e2bc SHR ECX,0x2 */
    c->r[6] = c->r[5];  /* 0095e2bf MOV ESI,EBP */
    rep_movsd(c);  /* 0095e2c1 MOVSD.REP */
    c->r[1] = c->r[2];  /* 0095e2c3 MOV ECX,EDX */
    {   /* 0095e2c5 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0095e2c8 MOVSB.REP */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0095e2ca MOV ECX,dword ptr [ESP + 0x10] */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0095e2ce MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0095e2d2 ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0095e2d4 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32((c->r[3] + 0x34u));  /* 0095e2d8 MOV ECX,dword ptr [EBX + 0x34] */
    {   /* 0095e2db SUB dword ptr [ECX],EAX */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 0095e2dd MOV ECX,dword ptr [EBX + 0x24] */
    c->r[2] = rd32(c->r[1]);  /* 0095e2e0 MOV EDX,dword ptr [ECX] */
    {   /* 0095e2e2 SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0095e2e4 ADD EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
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
    {   /* 0095e2e6 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0095e2e8 MOV dword ptr [ESP + 0x1c],EDI */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0095e2ec MOV dword ptr [ECX],EDX */
    c->r[6] = c->r[7];  /* 0095e2ee MOV ESI,EDI */
    c->eip = 0x95e2f0u; recomp_jump(c, 0x95e312u); return;  /* 0095e2f0 JMP 0x95e312 */
}
__attribute__((noinline)) void fn_0095e2f2(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8(c->r[5]));  /* 0095e2f2 MOVZX ECX,byte ptr [EBP] */
    c->r[0] = rd32(c->r[3]);  /* 0095e2f6 MOV EAX,dword ptr [EBX] */
    {   /* 0095e2f8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0095e2f9 MOV ECX,EBX */
    {   /* 0095e2fb CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x95e2feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e2fbu; recomp_jump(c, 0x95e2feu); return;
}
__attribute__((noinline)) void fn_0095e2fe(X86 *RECOMP_CTX c) {
    {   /* 0095e2fe CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e301u; recomp_jump(c, 0x95e316u); return; }  /* 0095e301 JE 0x95e316 */
    c->eip = 0x95e301u; recomp_jump(c, 0x95e303u); return;
}
__attribute__((noinline)) void fn_0095e303(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0095e303 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0095e307 INC EBP */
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
    {   /* 0095e308 INC ECX */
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
    {   /* 0095e309 DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0095e30a MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0095e30e MOV dword ptr [ESP + 0x1c],ESI */
    c->eip = 0x95e30eu; recomp_jump(c, 0x95e312u); return;
}
__attribute__((noinline)) void fn_0095e312(X86 *RECOMP_CTX c) {
    {   /* 0095e312 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x95e314u; recomp_jump(c, 0x95e2a0u); return; }  /* 0095e314 JG 0x95e2a0 */
    c->eip = 0x95e314u; recomp_jump(c, 0x95e316u); return;
}
__attribute__((noinline)) void fn_0095e316(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0095e316 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0095e31a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095e31b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x95e31bu; recomp_jump(c, 0x95e31cu); return;
}
__attribute__((noinline)) void fn_0095e31c(X86 *RECOMP_CTX c) {
    {   /* 0095e31c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095e31d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095e31e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095e31f RET 0x8 */
}
__attribute__((noinline)) void fn_0095e330(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa6088cu);  /* 0095e330 MOV ECX,dword ptr [0xa6088c] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0095e336 MOV EAX,dword ptr [ESP + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0095e33a MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb542c8u);  /* 0095e33c MOV EDX,dword ptr [0xb542c8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0095e342 MOV dword ptr [EAX + 0x8],EDX */
    c->r[1] = rd32(0xb542ccu);  /* 0095e345 MOV ECX,dword ptr [0xb542cc] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0095e34b MOV dword ptr [EAX + 0xc],ECX */
    c->r[2] = rd32(0xb54224u);  /* 0095e34e MOV EDX,dword ptr [0xb54224] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[2]));  /* 0095e354 MOV dword ptr [EAX + 0x10],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0095e357 RET 0x10 */
}
__attribute__((noinline)) void fn_0095e360(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa6088cu);  /* 0095e360 MOV ECX,dword ptr [0xa6088c] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0095e366 MOV EAX,dword ptr [ESP + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0095e36a MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb542c8u);  /* 0095e36c MOV EDX,dword ptr [0xb542c8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0095e372 MOV dword ptr [EAX + 0x8],EDX */
    c->r[1] = rd32(0xb542ccu);  /* 0095e375 MOV ECX,dword ptr [0xb542cc] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0095e37b MOV dword ptr [EAX + 0xc],ECX */
    c->r[2] = rd32(0xb54224u);  /* 0095e37e MOV EDX,dword ptr [0xb54224] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[2]));  /* 0095e384 MOV dword ptr [EAX + 0x10],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0095e387 RET 0x20 */
}
__attribute__((noinline)) void fn_0095e3c0(X86 *RECOMP_CTX c) {
    {   /* 0095e3c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e3c1 MOV ESI,ECX */
    {   /* 0095e3c3 CALL 0x95e120 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e3c8u);
        recomp_call(c, 0x95e120u);
    }
    c->eip = 0x95e3c3u; recomp_jump(c, 0x95e3c8u); return;
}
__attribute__((noinline)) void fn_0095e3c8(X86 *RECOMP_CTX c) {
    {   /* 0095e3c8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e3cdu; recomp_jump(c, 0x95e3d8u); return; }  /* 0095e3cd JE 0x95e3d8 */
    c->eip = 0x95e3cdu; recomp_jump(c, 0x95e3cfu); return;
}
__attribute__((noinline)) void fn_0095e3cf(X86 *RECOMP_CTX c) {
    {   /* 0095e3cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e3d0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e3d5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95e3d0u; recomp_jump(c, 0x95e3d5u); return;
}
__attribute__((noinline)) void fn_0095e3d5(X86 *RECOMP_CTX c) {
    {   /* 0095e3d5 ADD ESP,0x4 */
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
    c->eip = 0x95e3d5u; recomp_jump(c, 0x95e3d8u); return;
}
__attribute__((noinline)) void fn_0095e3d8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095e3d8 MOV EAX,ESI */
    {   /* 0095e3da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e3db RET 0x4 */
}
__attribute__((noinline)) void fn_0095e3e0(X86 *RECOMP_CTX c) {
    {   /* 0095e3e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e3e2 PUSH 0x9980db */
        uint32_t v_ = 0x9980dbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095e3e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095e3ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095e3ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0095e3f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e3f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e3f7 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x4u);  /* 0095e3f9 LEA ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0095e3fc MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa60928u));  /* 0095e400 MOV dword ptr [ESI],0xa60928 */
    {   /* 0095e406 CALL 0x95fb47 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e40bu);
        recomp_call(c, 0x95fb47u);
    }
    c->eip = 0x95e406u; recomp_jump(c, 0x95e40bu); return;
}
__attribute__((noinline)) void fn_0095e40b(X86 *RECOMP_CTX c) {
    {   /* 0095e40b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0095e40d MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0095e415 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e41au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95e415u; recomp_jump(c, 0x95e41au); return;
}
__attribute__((noinline)) void fn_0095e41a(X86 *RECOMP_CTX c) {
    {   /* 0095e41a ADD ESP,0x4 */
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
    {   /* 0095e41d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e41fu; recomp_jump(c, 0x95e42au); return; }  /* 0095e41f JE 0x95e42a */
    c->eip = 0x95e41fu; recomp_jump(c, 0x95e421u); return;
}
__attribute__((noinline)) void fn_0095e421(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0095e421 MOV ECX,EAX */
    {   /* 0095e423 CALL 0x95f8ee */
        c->r[4] -= 4; wr32(c->r[4], 0x95e428u);
        recomp_call(c, 0x95f8eeu);
    }
    c->eip = 0x95e423u; recomp_jump(c, 0x95e428u); return;
}
__attribute__((noinline)) void fn_0095e428(X86 *RECOMP_CTX c) {
    c->eip = 0x95e428u; recomp_jump(c, 0x95e42cu); return;  /* 0095e428 JMP 0x95e42c */
}
__attribute__((noinline)) void fn_0095e42a(X86 *RECOMP_CTX c) {
    {   /* 0095e42a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95e42au; recomp_jump(c, 0x95e42cu); return;
}
__attribute__((noinline)) void fn_0095e42c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095e42c MOV ECX,ESI */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0095e42e MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0095e431 CALL 0x95ddf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e436u);
        recomp_call(c, 0x95ddf0u);
    }
    c->eip = 0x95e431u; recomp_jump(c, 0x95e436u); return;
}
__attribute__((noinline)) void fn_0095e436(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0095e436 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0095e43a MOV EAX,ESI */
    {   /* 0095e43c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095e43d MOV dword ptr FS:[0x0],ECX */
    {   /* 0095e444 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e447 RET */
}
__attribute__((noinline)) void fn_0095e450(X86 *RECOMP_CTX c) {
    {   /* 0095e450 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e452 PUSH 0x998138 */
        uint32_t v_ = 0x998138u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095e457 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095e45d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095e45e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095e465 SUB ESP,0x18 */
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
    {   /* 0095e468 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e469 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e46a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0095e46c LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0095e470 CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e475u);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95e470u; recomp_jump(c, 0x95e475u); return;
}
__attribute__((noinline)) void fn_0095e475(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb542b0u);  /* 0095e475 MOV EAX,dword ptr [0xb542b0] */
    {   /* 0095e47a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(0xb5422cu);  /* 0095e47c MOV EDI,dword ptr [0xb5422c] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0095e482 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0095e48a MOV dword ptr [ESP + 0x8],EDI */
    if (!c->eflags_zf) { c->eip = 0x95e48eu; recomp_jump(c, 0x95e4bdu); return; }  /* 0095e48e JNE 0x95e4bd */
    c->eip = 0x95e48eu; recomp_jump(c, 0x95e490u); return;
}
__attribute__((noinline)) void fn_0095e490(X86 *RECOMP_CTX c) {
    {   /* 0095e490 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0095e492 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0095e496 CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e49bu);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95e496u; recomp_jump(c, 0x95e49bu); return;
}
__attribute__((noinline)) void fn_0095e49b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb542b0u);  /* 0095e49b MOV EAX,dword ptr [0xb542b0] */
    {   /* 0095e4a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e4a2u; recomp_jump(c, 0x95e4b4u); return; }  /* 0095e4a2 JNE 0x95e4b4 */
    c->eip = 0x95e4a2u; recomp_jump(c, 0x95e4a4u); return;
}
__attribute__((noinline)) void fn_0095e4a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb542a8u);  /* 0095e4a4 MOV EAX,dword ptr [0xb542a8] */
    {   /* 0095e4a9 INC EAX */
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
    wr32(0xb542a8u, (uint32_t)(c->r[0]));  /* 0095e4aa MOV dword ptr [0xb542a8],EAX */
    wr32(0xb542b0u, (uint32_t)(c->r[0]));  /* 0095e4af MOV dword ptr [0xb542b0],EAX */
    c->eip = 0x95e4afu; recomp_jump(c, 0x95e4b4u); return;
}
__attribute__((noinline)) void fn_0095e4b4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 0095e4b4 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0095e4b8 CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e4bdu);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95e4b8u; recomp_jump(c, 0x95e4bdu); return;
}
__attribute__((noinline)) void fn_0095e4bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb542b0u);  /* 0095e4bd MOV EAX,dword ptr [0xb542b0] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0095e4c2 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0095e4c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e4c7 CALL 0x95f5c6 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e4ccu);
        recomp_call(c, 0x95f5c6u);
    }
    c->eip = 0x95e4c7u; recomp_jump(c, 0x95e4ccu); return;
}
__attribute__((noinline)) void fn_0095e4cc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0095e4cc MOV ESI,EAX */
    {   /* 0095e4ce TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e4d0u; recomp_jump(c, 0x95e53au); return; }  /* 0095e4d0 JNE 0x95e53a */
    c->eip = 0x95e4d0u; recomp_jump(c, 0x95e4d2u); return;
}
__attribute__((noinline)) void fn_0095e4d2(X86 *RECOMP_CTX c) {
    {   /* 0095e4d2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e4d4u; recomp_jump(c, 0x95e4dau); return; }  /* 0095e4d4 JE 0x95e4da */
    c->eip = 0x95e4d4u; recomp_jump(c, 0x95e4d6u); return;
}
__attribute__((noinline)) void fn_0095e4d6(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 0095e4d6 MOV ESI,EDI */
    c->eip = 0x95e4d8u; recomp_jump(c, 0x95e53au); return;  /* 0095e4d8 JMP 0x95e53a */
}
__attribute__((noinline)) void fn_0095e4da(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x8u);  /* 0095e4da LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0095e4de PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e4df CALL 0x95e050 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e4e4u);
        recomp_call(c, 0x95e050u);
    }
    c->eip = 0x95e4dfu; recomp_jump(c, 0x95e4e4u); return;
}
__attribute__((noinline)) void fn_0095e4e4(X86 *RECOMP_CTX c) {
    {   /* 0095e4e4 ADD ESP,0x4 */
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
    {   /* 0095e4e7 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e4eau; recomp_jump(c, 0x95e509u); return; }  /* 0095e4ea JNE 0x95e509 */
    c->eip = 0x95e4eau; recomp_jump(c, 0x95e4ecu); return;
}
__attribute__((noinline)) void fn_0095e4ec(X86 *RECOMP_CTX c) {
    {   /* 0095e4ec PUSH 0xa601c8 */
        uint32_t v_ = 0xa601c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0095e4f1 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0095e4f5 CALL 0x962552 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e4fau);
        recomp_call(c, 0x962552u);
    }
    c->eip = 0x95e4f5u; recomp_jump(c, 0x95e4fau); return;
}
__attribute__((noinline)) void fn_0095e4fa(X86 *RECOMP_CTX c) {
    {   /* 0095e4fa PUSH 0xa9d274 */
        uint32_t v_ = 0xa9d274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0095e4ff LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0095e503 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e504 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x95e509u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x95e504u; recomp_jump(c, 0x95e509u); return;
}
__attribute__((noinline)) void fn_0095e509(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0095e509 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0095e50d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0095e50f LEA ECX,dword ptr [ESP + 0x10] */
    wr32(0xb5422cu, (uint32_t)(c->r[6]));  /* 0095e513 MOV dword ptr [0xb5422c],ESI */
    {   /* 0095e519 CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e51eu);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95e519u; recomp_jump(c, 0x95e51eu); return;
}
__attribute__((noinline)) void fn_0095e51e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095e51e MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0095e521 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95e524u; recomp_jump(c, 0x95e52au); return; }  /* 0095e524 JAE 0x95e52a */
    c->eip = 0x95e524u; recomp_jump(c, 0x95e526u); return;
}
__attribute__((noinline)) void fn_0095e526(X86 *RECOMP_CTX c) {
    {   /* 0095e526 INC EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0095e527 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x95e527u; recomp_jump(c, 0x95e52au); return;
}
__attribute__((noinline)) void fn_0095e52a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 0095e52a LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0095e52e CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e533u);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95e52eu; recomp_jump(c, 0x95e533u); return;
}
__attribute__((noinline)) void fn_0095e533(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095e533 MOV ECX,ESI */
    {   /* 0095e535 CALL 0x95f63e */
        c->r[4] -= 4; wr32(c->r[4], 0x95e53au);
        recomp_call(c, 0x95f63eu);
    }
    c->eip = 0x95e535u; recomp_jump(c, 0x95e53au); return;
}
__attribute__((noinline)) void fn_0095e53a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0095e53a LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0095e53e MOV dword ptr [ESP + 0x28],0xffffffff */
    {   /* 0095e546 CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e54bu);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95e546u; recomp_jump(c, 0x95e54bu); return;
}
__attribute__((noinline)) void fn_0095e54b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0095e54b MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0095e54f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0095e550 MOV EAX,ESI */
    {   /* 0095e552 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095e553 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095e55a ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e55d RET */
}
__attribute__((noinline)) void fn_0095e560(X86 *RECOMP_CTX c) {
    {   /* 0095e560 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e562 PUSH 0x9980fb */
        uint32_t v_ = 0x9980fbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095e567 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095e56d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095e56e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095e575 SUB ESP,0x78 */
        uint32_t a_ = c->r[4], b_ = 0x78u;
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
    c->r[0] = rd32((c->r[4] + 0x88u));  /* 0095e578 MOV EAX,dword ptr [ESP + 0x88] */
    {   /* 0095e57f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e580 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0095e582 MOV dword ptr [ESP + 0x4],ESI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0095e586 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0095e589 PUSH 0xa1de04 */
        uint32_t v_ = 0xa1de04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0095e58e LEA ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x88u), (uint32_t)(0x0u));  /* 0095e592 MOV dword ptr [ESP + 0x88],0x0 */
    wr32(c->r[6], (uint32_t)(0xa60998u));  /* 0095e59d MOV dword ptr [ESI],0xa60998 */
    {   /* 0095e5a3 CALL 0x95f7c2 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e5a8u);
        recomp_call(c, 0x95f7c2u);
    }
    c->eip = 0x95e5a3u; recomp_jump(c, 0x95e5a8u); return;
}
__attribute__((noinline)) void fn_0095e5a8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x8u);  /* 0095e5a8 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0095e5ac CALL 0x95f6ff */
        c->r[4] -= 4; wr32(c->r[4], 0x95e5b1u);
        recomp_call(c, 0x95f6ffu);
    }
    c->eip = 0x95e5acu; recomp_jump(c, 0x95e5b1u); return;
}
__attribute__((noinline)) void fn_0095e5b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 0095e5b1 MOV ECX,dword ptr [ESP + 0x7c] */
    c->r[0] = c->r[6];  /* 0095e5b5 MOV EAX,ESI */
    {   /* 0095e5b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095e5b8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095e5bf ADD ESP,0x84 */
        uint32_t a_ = c->r[4], b_ = 0x84u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e5c5 RET 0x4 */
}
__attribute__((noinline)) void fn_0095e5d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0095e5d0 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0095e5d4 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0095e5d8 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0095e5dc MOV dword ptr [EAX],ECX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0095e5de MOV EAX,dword ptr [ESP + 0x14] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0095e5e2 MOV dword ptr [EDX],EAX */
    c->r[0] = 0x3u;  /* 0095e5e4 MOV EAX,0x3 */
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0095e5e9 RET 0x1c */
}
__attribute__((noinline)) void fn_0095e5f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3u;  /* 0095e5f0 MOV EAX,0x3 */
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0095e5f5 RET 0x10 */
}
__attribute__((noinline)) void fn_0095e600(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0095e600 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0095e604 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0095e608 SUB EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0095e60a MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0095e60e CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x95e610u; recomp_jump(c, 0x95e614u); return; }  /* 0095e610 JAE 0x95e614 */
    c->eip = 0x95e610u; recomp_jump(c, 0x95e612u); return;
}
__attribute__((noinline)) void fn_0095e612(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0095e612 MOV EAX,ECX */
    c->eip = 0x95e612u; recomp_jump(c, 0x95e614u); return;
}
__attribute__((noinline)) void fn_0095e614(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0095e614 RET 0x10 */
}
__attribute__((noinline)) void fn_0095e620(X86 *RECOMP_CTX c) {
    {   /* 0095e620 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e621 MOV ESI,ECX */
    {   /* 0095e623 CALL 0x95e640 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e628u);
        recomp_call(c, 0x95e640u);
    }
    c->eip = 0x95e623u; recomp_jump(c, 0x95e628u); return;
}
__attribute__((noinline)) void fn_0095e628(X86 *RECOMP_CTX c) {
    {   /* 0095e628 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e62du; recomp_jump(c, 0x95e638u); return; }  /* 0095e62d JE 0x95e638 */
    c->eip = 0x95e62du; recomp_jump(c, 0x95e62fu); return;
}
__attribute__((noinline)) void fn_0095e62f(X86 *RECOMP_CTX c) {
    {   /* 0095e62f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e630 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e635u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95e630u; recomp_jump(c, 0x95e635u); return;
}
__attribute__((noinline)) void fn_0095e635(X86 *RECOMP_CTX c) {
    {   /* 0095e635 ADD ESP,0x4 */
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
    c->eip = 0x95e635u; recomp_jump(c, 0x95e638u); return;
}
__attribute__((noinline)) void fn_0095e638(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095e638 MOV EAX,ESI */
    {   /* 0095e63a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e63b RET 0x4 */
}
__attribute__((noinline)) void fn_0095e640(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa601c4u));  /* 0095e640 MOV dword ptr [ECX],0xa601c4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e646 RET */
}
__attribute__((noinline)) void fn_0095e650(X86 *RECOMP_CTX c) {
    {   /* 0095e650 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e651 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e652 MOV ESI,ECX */
    {   /* 0095e654 CALL 0x95e3e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e659u);
        recomp_call(c, 0x95e3e0u);
    }
    c->eip = 0x95e654u; recomp_jump(c, 0x95e659u); return;
}
__attribute__((noinline)) void fn_0095e659(X86 *RECOMP_CTX c) {
    {   /* 0095e659 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0095e65b MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0xa60960u));  /* 0095e65d MOV dword ptr [ESI],0xa60960 */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[3]));  /* 0095e663 MOV dword ptr [ESI + 0x48],EBX */
    wr8((c->r[6] + 0x54u), (uint8_t)((uint8_t)c->r[3]));  /* 0095e666 MOV byte ptr [ESI + 0x54],BL */
    wr8((c->r[6] + 0x4cu), (uint8_t)((uint8_t)c->r[3]));  /* 0095e669 MOV byte ptr [ESI + 0x4c],BL */
    {   /* 0095e66c CALL 0x95ddf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e671u);
        recomp_call(c, 0x95ddf0u);
    }
    c->eip = 0x95e66cu; recomp_jump(c, 0x95e671u); return;
}
__attribute__((noinline)) void fn_0095e671(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0095e671 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0095e675 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x95e677u; recomp_jump(c, 0x95e691u); return; }  /* 0095e677 JE 0x95e691 */
    c->eip = 0x95e677u; recomp_jump(c, 0x95e679u); return;
}
__attribute__((noinline)) void fn_0095e679(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x8u);  /* 0095e679 LEA ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 0095e67c MOV dword ptr [ESI + 0x10],ECX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[1]));  /* 0095e67f MOV dword ptr [ESI + 0x14],ECX */
    c->r[1] = (c->r[0] + 0x4u);  /* 0095e682 LEA ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 0095e685 MOV dword ptr [ESI + 0x20],EAX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 0095e688 MOV dword ptr [ESI + 0x24],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[1]));  /* 0095e68b MOV dword ptr [ESI + 0x30],ECX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[1]));  /* 0095e68e MOV dword ptr [ESI + 0x34],ECX */
    c->eip = 0x95e68eu; recomp_jump(c, 0x95e691u); return;
}
__attribute__((noinline)) void fn_0095e691(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 0095e691 MOV dword ptr [ESI + 0x58],EAX */
    c->r[0] = rd32(0xb54228u);  /* 0095e694 MOV EAX,dword ptr [0xb54228] */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[0]));  /* 0095e699 MOV dword ptr [ESI + 0x50],EAX */
    c->r[1] = rd32(0xb54228u);  /* 0095e69c MOV ECX,dword ptr [0xb54228] */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[3]));  /* 0095e6a2 MOV dword ptr [ESI + 0x3c],EBX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[1]));  /* 0095e6a5 MOV dword ptr [ESI + 0x40],ECX */
    c->r[0] = c->r[6];  /* 0095e6a8 MOV EAX,ESI */
    {   /* 0095e6aa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095e6ab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e6ac RET 0x4 */
}
__attribute__((noinline)) void fn_0095e6b0(X86 *RECOMP_CTX c) {
    {   /* 0095e6b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0095e6b1 MOV EDI,ECX */
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 0095e6b3 MOV ECX,dword ptr [EDI + 0x58] */
    {   /* 0095e6b6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e6b8u; recomp_jump(c, 0x95e6ebu); return; }  /* 0095e6b8 JE 0x95e6eb */
    c->eip = 0x95e6b8u; recomp_jump(c, 0x95e6bau); return;
}
__attribute__((noinline)) void fn_0095e6ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0095e6ba MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0095e6be TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e6c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0095e6c1 MOV ESI,dword ptr [ESP + 0x10] */
    if (!c->eflags_zf) { c->eip = 0x95e6c5u; recomp_jump(c, 0x95e6d2u); return; }  /* 0095e6c5 JNE 0x95e6d2 */
    c->eip = 0x95e6c5u; recomp_jump(c, 0x95e6c7u); return;
}
__attribute__((noinline)) void fn_0095e6c7(X86 *RECOMP_CTX c) {
    {   /* 0095e6c7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e6c9u; recomp_jump(c, 0x95e6d2u); return; }  /* 0095e6c9 JNE 0x95e6d2 */
    c->eip = 0x95e6c9u; recomp_jump(c, 0x95e6cbu); return;
}
__attribute__((noinline)) void fn_0095e6cb(X86 *RECOMP_CTX c) {
    c->r[0] = 0x4u;  /* 0095e6cb MOV EAX,0x4 */
    c->eip = 0x95e6d0u; recomp_jump(c, 0x95e6d4u); return;  /* 0095e6d0 JMP 0x95e6d4 */
}
__attribute__((noinline)) void fn_0095e6d2(X86 *RECOMP_CTX c) {
    {   /* 0095e6d2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95e6d2u; recomp_jump(c, 0x95e6d4u); return;
}
__attribute__((noinline)) void fn_0095e6d4(X86 *RECOMP_CTX c) {
    {   /* 0095e6d4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e6d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e6d6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e6d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e6d8 CALL 0x964f66 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e6ddu);
        recomp_call(c, 0x964f66u);
    }
    c->eip = 0x95e6d8u; recomp_jump(c, 0x95e6ddu); return;
}
__attribute__((noinline)) void fn_0095e6dd(X86 *RECOMP_CTX c) {
    {   /* 0095e6dd ADD ESP,0x10 */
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
    {   /* 0095e6e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e6e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x95e6e3u; recomp_jump(c, 0x95e6ebu); return; }  /* 0095e6e3 JNE 0x95e6eb */
    c->eip = 0x95e6e3u; recomp_jump(c, 0x95e6e5u); return;
}
__attribute__((noinline)) void fn_0095e6e5(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0095e6e5 MOV EAX,EDI */
    {   /* 0095e6e7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095e6e8 RET 0x8 */
}
__attribute__((noinline)) void fn_0095e6eb(X86 *RECOMP_CTX c) {
    {   /* 0095e6eb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e6ed POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095e6ee RET 0x8 */
}
__attribute__((noinline)) void fn_0095e700(X86 *RECOMP_CTX c) {
    {   /* 0095e700 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e701 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095e703 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095e706 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e708u; recomp_jump(c, 0x95e72bu); return; }  /* 0095e708 JE 0x95e72b */
    c->eip = 0x95e708u; recomp_jump(c, 0x95e70au); return;
}
__attribute__((noinline)) void fn_0095e70a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0095e70a MOV EAX,dword ptr [ESI] */
    {   /* 0095e70c PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e70e CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x95e711u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e70eu; recomp_jump(c, 0x95e711u); return;
}
__attribute__((noinline)) void fn_0095e711(X86 *RECOMP_CTX c) {
    {   /* 0095e711 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e714u; recomp_jump(c, 0x95e72bu); return; }  /* 0095e714 JE 0x95e72b */
    c->eip = 0x95e714u; recomp_jump(c, 0x95e716u); return;
}
__attribute__((noinline)) void fn_0095e716(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0095e716 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0095e719 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e71a CALL 0x964d1d */
        c->r[4] -= 4; wr32(c->r[4], 0x95e71fu);
        recomp_call(c, 0x964d1du);
    }
    c->eip = 0x95e71au; recomp_jump(c, 0x95e71fu); return;
}
__attribute__((noinline)) void fn_0095e71f(X86 *RECOMP_CTX c) {
    {   /* 0095e71f ADD ESP,0x4 */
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
    {   /* 0095e722 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x95e724u; recomp_jump(c, 0x95e72bu); return; }  /* 0095e724 JGE 0x95e72b */
    c->eip = 0x95e724u; recomp_jump(c, 0x95e726u); return;
}
__attribute__((noinline)) void fn_0095e726(X86 *RECOMP_CTX c) {
    {   /* 0095e726 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e729 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e72a RET */
}
__attribute__((noinline)) void fn_0095e72b(X86 *RECOMP_CTX c) {
    {   /* 0095e72b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e72d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e72e RET */
}
__attribute__((noinline)) void fn_0095e730(X86 *RECOMP_CTX c) {
    {   /* 0095e730 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0095e731 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0095e735 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e736 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 0095e738 MOV EAX,dword ptr [ESI + 0x20] */
    c->r[0] = rd32(c->r[0]);  /* 0095e73b MOV EAX,dword ptr [EAX] */
    {   /* 0095e73d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e73fu; recomp_jump(c, 0x95e76cu); return; }  /* 0095e73f JE 0x95e76c */
    c->eip = 0x95e73fu; recomp_jump(c, 0x95e741u); return;
}
__attribute__((noinline)) void fn_0095e741(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0095e741 MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 0095e744 CMP dword ptr [ECX],EAX */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_cf) { c->eip = 0x95e746u; recomp_jump(c, 0x95e76cu); return; }  /* 0095e746 JAE 0x95e76c */
    c->eip = 0x95e746u; recomp_jump(c, 0x95e748u); return;
}
__attribute__((noinline)) void fn_0095e748(X86 *RECOMP_CTX c) {
    {   /* 0095e748 CMP EBX,-0x1 */
        uint32_t a_ = c->r[3], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e74bu; recomp_jump(c, 0x95e755u); return; }  /* 0095e74b JE 0x95e755 */
    c->eip = 0x95e74bu; recomp_jump(c, 0x95e74du); return;
}
__attribute__((noinline)) void fn_0095e74d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[0] + 0xffffffffu)));  /* 0095e74d MOVZX EDX,byte ptr [EAX + -0x1] */
    {   /* 0095e751 CMP EDX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x95e753u; recomp_jump(c, 0x95e76cu); return; }  /* 0095e753 JNE 0x95e76c */
    c->eip = 0x95e753u; recomp_jump(c, 0x95e755u); return;
}
__attribute__((noinline)) void fn_0095e755(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095e755 MOV ECX,ESI */
    {   /* 0095e757 CALL 0x95e7d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e75cu);
        recomp_call(c, 0x95e7d0u);
    }
    c->eip = 0x95e757u; recomp_jump(c, 0x95e75cu); return;
}
__attribute__((noinline)) void fn_0095e75c(X86 *RECOMP_CTX c) {
    {   /* 0095e75c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e75e CMP EBX,-0x1 */
        uint32_t a_ = c->r[3], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0095e761 SETE AL */
    {   /* 0095e764 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095e765 DEC EAX */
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
    {   /* 0095e766 AND EAX,EBX */
        uint32_t r_ = (c->r[0] & c->r[3]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e768 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e769 RET 0x4 */
}
__attribute__((noinline)) void fn_0095e76c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095e76c MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095e76f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e771u; recomp_jump(c, 0x95e7bcu); return; }  /* 0095e771 JE 0x95e7bc */
    c->eip = 0x95e771u; recomp_jump(c, 0x95e773u); return;
}
__attribute__((noinline)) void fn_0095e773(X86 *RECOMP_CTX c) {
    {   /* 0095e773 CMP EBX,-0x1 */
        uint32_t a_ = c->r[3], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e776u; recomp_jump(c, 0x95e7bcu); return; }  /* 0095e776 JE 0x95e7bc */
    c->eip = 0x95e776u; recomp_jump(c, 0x95e778u); return;
}
__attribute__((noinline)) void fn_0095e778(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0095e778 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0095e77b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e77du; recomp_jump(c, 0x95e791u); return; }  /* 0095e77d JNE 0x95e791 */
    c->eip = 0x95e77du; recomp_jump(c, 0x95e77fu); return;
}
__attribute__((noinline)) void fn_0095e77f(X86 *RECOMP_CTX c) {
    {   /* 0095e77f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0095e780 MOVZX EAX,BL */
    {   /* 0095e783 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e784 CALL 0x9650ae */
        c->r[4] -= 4; wr32(c->r[4], 0x95e789u);
        recomp_call(c, 0x9650aeu);
    }
    c->eip = 0x95e784u; recomp_jump(c, 0x95e789u); return;
}
__attribute__((noinline)) void fn_0095e789(X86 *RECOMP_CTX c) {
    {   /* 0095e789 ADD ESP,0x8 */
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
    {   /* 0095e78c CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e78fu; recomp_jump(c, 0x95e7b5u); return; }  /* 0095e78f JNE 0x95e7b5 */
    c->eip = 0x95e78fu; recomp_jump(c, 0x95e791u); return;
}
__attribute__((noinline)) void fn_0095e791(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0095e791 MOV ECX,dword ptr [ESI + 0x20] */
    c->r[2] = rd32(c->r[1]);  /* 0095e794 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x44u);  /* 0095e796 LEA EAX,dword ptr [ESI + 0x44] */
    {   /* 0095e799 CMP EDX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x95e79bu; recomp_jump(c, 0x95e7bcu); return; }  /* 0095e79b JE 0x95e7bc */
    c->eip = 0x95e79bu; recomp_jump(c, 0x95e79du); return;
}
__attribute__((noinline)) void fn_0095e79d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0095e79d MOV EDX,dword ptr [ESI + 0x10] */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[3]));  /* 0095e7a0 MOV byte ptr [EAX],BL */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0095e7a2 MOV dword ptr [EDX],EAX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0095e7a4 MOV ECX,dword ptr [ESI + 0x20] */
    c->r[2] = c->r[6];  /* 0095e7a7 MOV EDX,ESI */
    {   /* 0095e7a9 SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0095e7ab MOV dword ptr [ECX],EAX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0095e7ad MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0095e7b0 ADD EDX,0x45 */
        uint32_t a_ = c->r[2], b_ = 0x45u;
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
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0095e7b3 MOV dword ptr [EAX],EDX */
    c->eip = 0x95e7b3u; recomp_jump(c, 0x95e7b5u); return;
}
__attribute__((noinline)) void fn_0095e7b5(X86 *RECOMP_CTX c) {
    {   /* 0095e7b5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0095e7b6 MOV EAX,EBX */
    {   /* 0095e7b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e7b9 RET 0x4 */
}
__attribute__((noinline)) void fn_0095e7bc(X86 *RECOMP_CTX c) {
    {   /* 0095e7bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095e7bd OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e7c0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e7c1 RET 0x4 */
}
__attribute__((noinline)) void fn_0095e7d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 0095e7d0 MOV EAX,dword ptr [ECX + 0x30] */
    {   /* 0095e7d3 INC dword ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->r[0] = rd32((c->r[1] + 0x20u));  /* 0095e7d5 MOV EAX,dword ptr [ECX + 0x20] */
    {   /* 0095e7d8 DEC dword ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->r[0] = rd32((c->r[1] + 0x20u));  /* 0095e7da MOV EAX,dword ptr [ECX + 0x20] */
    c->r[0] = rd32(c->r[0]);  /* 0095e7dd MOV EAX,dword ptr [EAX] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e7df RET */
}
__attribute__((noinline)) void fn_0095e7e0(X86 *RECOMP_CTX c) {
    {   /* 0095e7e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e7e1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 0095e7e3 MOV EAX,dword ptr [ESI + 0x20] */
    c->r[1] = rd32(c->r[0]);  /* 0095e7e6 MOV ECX,dword ptr [EAX] */
    {   /* 0095e7e8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e7eau; recomp_jump(c, 0x95e800u); return; }  /* 0095e7ea JE 0x95e800 */
    c->eip = 0x95e7eau; recomp_jump(c, 0x95e7ecu); return;
}
__attribute__((noinline)) void fn_0095e7ec(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0095e7ec MOV EDX,EAX */
    c->r[0] = rd32(c->r[2]);  /* 0095e7ee MOV EAX,dword ptr [EDX] */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 0095e7f0 MOV EDX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[2]);  /* 0095e7f3 MOV EDX,dword ptr [EDX] */
    {   /* 0095e7f5 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    {   /* 0095e7f7 CMP EAX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x95e7f9u; recomp_jump(c, 0x95e800u); return; }  /* 0095e7f9 JAE 0x95e800 */
    c->eip = 0x95e7f9u; recomp_jump(c, 0x95e7fbu); return;
}
__attribute__((noinline)) void fn_0095e7fb(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[1]));  /* 0095e7fb MOVZX EAX,byte ptr [ECX] */
    {   /* 0095e7fe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e7ff RET */
}
__attribute__((noinline)) void fn_0095e800(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0095e800 MOV EAX,dword ptr [ESI] */
    {   /* 0095e802 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095e803 MOV ECX,ESI */
    {   /* 0095e805 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x95e808u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e805u; recomp_jump(c, 0x95e808u); return;
}
__attribute__((noinline)) void fn_0095e808(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0095e808 MOV EDI,EAX */
    {   /* 0095e80a CMP EDI,-0x1 */
        uint32_t a_ = c->r[7], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e80du; recomp_jump(c, 0x95e814u); return; }  /* 0095e80d JNE 0x95e814 */
    c->eip = 0x95e80du; recomp_jump(c, 0x95e80fu); return;
}
__attribute__((noinline)) void fn_0095e80f(X86 *RECOMP_CTX c) {
    {   /* 0095e80f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095e810 OR EAX,EAX */
        uint32_t r_ = (c->r[0] | c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e812 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e813 RET */
}
__attribute__((noinline)) void fn_0095e814(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0095e814 MOV EDX,dword ptr [ESI] */
    {   /* 0095e816 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095e817 MOV ECX,ESI */
    {   /* 0095e819 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x95e81cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e819u; recomp_jump(c, 0x95e81cu); return;
}
__attribute__((noinline)) void fn_0095e81c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0095e81c MOV EAX,EDI */
    {   /* 0095e81e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095e81f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e820 RET */
}
__attribute__((noinline)) void fn_0095e830(X86 *RECOMP_CTX c) {
    {   /* 0095e830 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e832 PUSH 0x998118 */
        uint32_t v_ = 0x998118u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095e837 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095e83d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095e83e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095e845 SUB ESP,0x8 */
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
    {   /* 0095e848 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e849 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x8u);  /* 0095e84a LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0095e84e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e84f CALL 0x93e8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e854u);
        recomp_call(c, 0x93e8e0u);
    }
    c->eip = 0x95e84fu; recomp_jump(c, 0x95e854u); return;
}
__attribute__((noinline)) void fn_0095e854(X86 *RECOMP_CTX c) {
    {   /* 0095e854 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0095e855 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 0095e85d CALL 0x95e450 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e862u);
        recomp_call(c, 0x95e450u);
    }
    c->eip = 0x95e85du; recomp_jump(c, 0x95e862u); return;
}
__attribute__((noinline)) void fn_0095e862(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0095e862 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0095e866 ADD ESP,0x4 */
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
    {   /* 0095e869 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0095e86b MOV EDI,EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0095e86d MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x95e875u; recomp_jump(c, 0x95e8b4u); return; }  /* 0095e875 JE 0x95e8b4 */
    c->eip = 0x95e875u; recomp_jump(c, 0x95e877u); return;
}
__attribute__((noinline)) void fn_0095e877(X86 *RECOMP_CTX c) {
    {   /* 0095e877 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0095e879 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0095e87d CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e882u);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95e87du; recomp_jump(c, 0x95e882u); return;
}
__attribute__((noinline)) void fn_0095e882(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095e882 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0095e885 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x95e887u; recomp_jump(c, 0x95e892u); return; }  /* 0095e887 JBE 0x95e892 */
    c->eip = 0x95e887u; recomp_jump(c, 0x95e889u); return;
}
__attribute__((noinline)) void fn_0095e889(X86 *RECOMP_CTX c) {
    {   /* 0095e889 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95e88cu; recomp_jump(c, 0x95e892u); return; }  /* 0095e88c JAE 0x95e892 */
    c->eip = 0x95e88cu; recomp_jump(c, 0x95e88eu); return;
}
__attribute__((noinline)) void fn_0095e88e(X86 *RECOMP_CTX c) {
    {   /* 0095e88e DEC EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0095e88f MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x95e88fu; recomp_jump(c, 0x95e892u); return;
}
__attribute__((noinline)) void fn_0095e892(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0095e892 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0095e895 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e897 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0095e899 SETNE CL */
    {   /* 0095e89c DEC ECX */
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
    {   /* 0095e89d AND ESI,ECX */
        uint32_t r_ = (c->r[6] & c->r[1]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0095e89f LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0095e8a3 CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e8a8u);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95e8a3u; recomp_jump(c, 0x95e8a8u); return;
}
__attribute__((noinline)) void fn_0095e8a8(X86 *RECOMP_CTX c) {
    {   /* 0095e8a8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e8aau; recomp_jump(c, 0x95e8b4u); return; }  /* 0095e8aa JE 0x95e8b4 */
    c->eip = 0x95e8aau; recomp_jump(c, 0x95e8acu); return;
}
__attribute__((noinline)) void fn_0095e8ac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0095e8ac MOV EDX,dword ptr [ESI] */
    {   /* 0095e8ae PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095e8b0 MOV ECX,ESI */
    {   /* 0095e8b2 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x95e8b4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e8b2u; recomp_jump(c, 0x95e8b4u); return;
}
__attribute__((noinline)) void fn_0095e8b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0095e8b4 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[7]);  /* 0095e8b8 MOV EAX,dword ptr [EDI] */
    {   /* 0095e8ba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095e8bb MOV ECX,EDI */
    {   /* 0095e8bd CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x95e8c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e8bdu; recomp_jump(c, 0x95e8c0u); return;
}
__attribute__((noinline)) void fn_0095e8c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0095e8c0 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0095e8c4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095e8c5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095e8c6 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095e8cd ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e8d0 RET 0x4 */
}
__attribute__((noinline)) void fn_0095e8e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0095e8e0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095e8e6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e8e8 PUSH 0x9980bb */
        uint32_t v_ = 0x9980bbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e8ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095e8ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0095e8f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0095e8f6 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0095e8fa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e8fcu; recomp_jump(c, 0x95e92cu); return; }  /* 0095e8fc JE 0x95e92c */
    c->eip = 0x95e8fcu; recomp_jump(c, 0x95e8feu); return;
}
__attribute__((noinline)) void fn_0095e8fe(X86 *RECOMP_CTX c) {
    {   /* 0095e8fe CMP dword ptr [ESI],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x95e901u; recomp_jump(c, 0x95e92cu); return; }  /* 0095e901 JNE 0x95e92c */
    c->eip = 0x95e901u; recomp_jump(c, 0x95e903u); return;
}
__attribute__((noinline)) void fn_0095e903(X86 *RECOMP_CTX c) {
    {   /* 0095e903 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e905 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e90au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95e905u; recomp_jump(c, 0x95e90au); return;
}
__attribute__((noinline)) void fn_0095e90a(X86 *RECOMP_CTX c) {
    {   /* 0095e90a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0095e90d MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0095e911 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0095e913 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x95e91bu; recomp_jump(c, 0x95e928u); return; }  /* 0095e91b JE 0x95e928 */
    c->eip = 0x95e91bu; recomp_jump(c, 0x95e91du); return;
}
__attribute__((noinline)) void fn_0095e91d(X86 *RECOMP_CTX c) {
    {   /* 0095e91d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0095e91f MOV ECX,EAX */
    {   /* 0095e921 CALL 0x95e560 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e926u);
        recomp_call(c, 0x95e560u);
    }
    c->eip = 0x95e921u; recomp_jump(c, 0x95e926u); return;
}
__attribute__((noinline)) void fn_0095e926(X86 *RECOMP_CTX c) {
    c->eip = 0x95e926u; recomp_jump(c, 0x95e92au); return;  /* 0095e926 JMP 0x95e92a */
}
__attribute__((noinline)) void fn_0095e928(X86 *RECOMP_CTX c) {
    {   /* 0095e928 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95e928u; recomp_jump(c, 0x95e92au); return;
}
__attribute__((noinline)) void fn_0095e92a(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0095e92a MOV dword ptr [ESI],EAX */
    c->eip = 0x95e92au; recomp_jump(c, 0x95e92cu); return;
}
__attribute__((noinline)) void fn_0095e92c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0095e92c MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = 0x2u;  /* 0095e930 MOV EAX,0x2 */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095e935 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095e93c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095e93d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095e940 RET */
}
__attribute__((noinline)) void fn_0095e950(X86 *RECOMP_CTX c) {
    {   /* 0095e950 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e951 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0095e952 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32(c->r[7]);  /* 0095e956 MOV EAX,dword ptr [EDI] */
    c->r[6] = c->r[1];  /* 0095e958 MOV ESI,ECX */
    c->r[1] = c->r[7];  /* 0095e95a MOV ECX,EDI */
    {   /* 0095e95c CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x95e95fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95e95cu; recomp_jump(c, 0x95e95fu); return;
}
__attribute__((noinline)) void fn_0095e95f(X86 *RECOMP_CTX c) {
    {   /* 0095e95f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e961u; recomp_jump(c, 0x95e96fu); return; }  /* 0095e961 JE 0x95e96f */
    c->eip = 0x95e961u; recomp_jump(c, 0x95e963u); return;
}
__attribute__((noinline)) void fn_0095e963(X86 *RECOMP_CTX c) {
    {   /* 0095e963 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x0u));  /* 0095e964 MOV dword ptr [ESI + 0x3c],0x0 */
    {   /* 0095e96b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e96c RET 0x4 */
}
__attribute__((noinline)) void fn_0095e96f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095e96f MOV ECX,ESI */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[7]));  /* 0095e971 MOV dword ptr [ESI + 0x3c],EDI */
    {   /* 0095e974 CALL 0x95ddf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e979u);
        recomp_call(c, 0x95ddf0u);
    }
    c->eip = 0x95e974u; recomp_jump(c, 0x95e979u); return;
}
__attribute__((noinline)) void fn_0095e979(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 0095e979 MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 0095e97c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e97eu; recomp_jump(c, 0x95e9adu); return; }  /* 0095e97e JNE 0x95e9ad */
    c->eip = 0x95e97eu; recomp_jump(c, 0x95e980u); return;
}
__attribute__((noinline)) void fn_0095e980(X86 *RECOMP_CTX c) {
    {   /* 0095e980 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e982 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e987u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95e982u; recomp_jump(c, 0x95e987u); return;
}
__attribute__((noinline)) void fn_0095e987(X86 *RECOMP_CTX c) {
    {   /* 0095e987 ADD ESP,0x4 */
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
    {   /* 0095e98a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e98cu; recomp_jump(c, 0x95e9a8u); return; }  /* 0095e98c JE 0x95e9a8 */
    c->eip = 0x95e98cu; recomp_jump(c, 0x95e98eu); return;
}
__attribute__((noinline)) void fn_0095e98e(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x18u), (uint32_t)(0xfu));  /* 0095e98e MOV dword ptr [EAX + 0x18],0xf */
    wr32((c->r[0] + 0x14u), (uint32_t)(0x0u));  /* 0095e995 MOV dword ptr [EAX + 0x14],0x0 */
    wr8((c->r[0] + 0x4u), (uint8_t)(0x0u));  /* 0095e99c MOV byte ptr [EAX + 0x4],0x0 */
    {   /* 0095e9a0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0095e9a1 MOV dword ptr [ESI + 0x48],EAX */
    {   /* 0095e9a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e9a5 RET 0x4 */
}
__attribute__((noinline)) void fn_0095e9a8(X86 *RECOMP_CTX c) {
    {   /* 0095e9a8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0095e9aa MOV dword ptr [ESI + 0x48],EAX */
    c->eip = 0x95e9aau; recomp_jump(c, 0x95e9adu); return;
}
__attribute__((noinline)) void fn_0095e9ad(X86 *RECOMP_CTX c) {
    {   /* 0095e9ad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095e9ae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095e9af RET 0x4 */
}
__attribute__((noinline)) void fn_0095e9c0(X86 *RECOMP_CTX c) {
    {   /* 0095e9c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095e9c1 MOV ESI,ECX */
    {   /* 0095e9c3 CALL 0x95fb01 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e9c8u);
        recomp_call(c, 0x95fb01u);
    }
    c->eip = 0x95e9c3u; recomp_jump(c, 0x95e9c8u); return;
}
__attribute__((noinline)) void fn_0095e9c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0095e9c8 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0095e9cc PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095e9ce MOV ECX,ESI */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 0095e9d0 MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(0x0u));  /* 0095e9d3 MOV dword ptr [ESI + 0x2c],0x0 */
    {   /* 0095e9da CALL 0x95e830 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e9dfu);
        recomp_call(c, 0x95e830u);
    }
    c->eip = 0x95e9dau; recomp_jump(c, 0x95e9dfu); return;
}
__attribute__((noinline)) void fn_0095e9df(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x30u), (uint8_t)((uint8_t)c->r[0]));  /* 0095e9df MOV byte ptr [ESI + 0x30],AL */
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 0095e9e2 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 0095e9e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95e9e7u; recomp_jump(c, 0x95e9f9u); return; }  /* 0095e9e7 JNE 0x95e9f9 */
    c->eip = 0x95e9e7u; recomp_jump(c, 0x95e9e9u); return;
}
__attribute__((noinline)) void fn_0095e9e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0095e9e9 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0095e9ec OR EAX,0x4 */
        uint32_t r_ = (c->r[0] | 0x4u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095e9ef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095e9f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095e9f2 MOV ECX,ESI */
    {   /* 0095e9f4 CALL 0x95fa23 */
        c->r[4] -= 4; wr32(c->r[4], 0x95e9f9u);
        recomp_call(c, 0x95fa23u);
    }
    c->eip = 0x95e9f4u; recomp_jump(c, 0x95e9f9u); return;
}
__attribute__((noinline)) void fn_0095e9f9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0095e9f9 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 0095e9fd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95e9ffu; recomp_jump(c, 0x95ea0cu); return; }  /* 0095e9ff JE 0x95ea0c */
    c->eip = 0x95e9ffu; recomp_jump(c, 0x95ea01u); return;
}
__attribute__((noinline)) void fn_0095ea01(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095ea01 MOV ECX,ESI */
    {   /* 0095ea03 CALL 0x95f929 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ea08u);
        recomp_call(c, 0x95f929u);
    }
    c->eip = 0x95ea03u; recomp_jump(c, 0x95ea08u); return;
}
__attribute__((noinline)) void fn_0095ea08(X86 *RECOMP_CTX c) {
    {   /* 0095ea08 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095ea09 RET 0x8 */
}
__attribute__((noinline)) void fn_0095ea0c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 0095ea0c MOV dword ptr [ESI + 0x4],0x0 */
    {   /* 0095ea13 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095ea14 RET 0x8 */
}
__attribute__((noinline)) void fn_0095ea20(X86 *RECOMP_CTX c) {
    {   /* 0095ea20 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ea22 PUSH 0x998138 */
        uint32_t v_ = 0x998138u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095ea27 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095ea2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095ea2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095ea35 SUB ESP,0x18 */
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
    {   /* 0095ea38 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ea39 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ea3a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0095ea3c LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0095ea40 CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ea45u);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95ea40u; recomp_jump(c, 0x95ea45u); return;
}
__attribute__((noinline)) void fn_0095ea45(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad5434u);  /* 0095ea45 MOV EAX,dword ptr [0xad5434] */
    {   /* 0095ea4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(0xb54230u);  /* 0095ea4c MOV EDI,dword ptr [0xb54230] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0095ea52 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0095ea5a MOV dword ptr [ESP + 0x8],EDI */
    if (!c->eflags_zf) { c->eip = 0x95ea5eu; recomp_jump(c, 0x95ea8du); return; }  /* 0095ea5e JNE 0x95ea8d */
    c->eip = 0x95ea5eu; recomp_jump(c, 0x95ea60u); return;
}
__attribute__((noinline)) void fn_0095ea60(X86 *RECOMP_CTX c) {
    {   /* 0095ea60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0095ea62 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0095ea66 CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ea6bu);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95ea66u; recomp_jump(c, 0x95ea6bu); return;
}
__attribute__((noinline)) void fn_0095ea6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad5434u);  /* 0095ea6b MOV EAX,dword ptr [0xad5434] */
    {   /* 0095ea70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95ea72u; recomp_jump(c, 0x95ea84u); return; }  /* 0095ea72 JNE 0x95ea84 */
    c->eip = 0x95ea72u; recomp_jump(c, 0x95ea74u); return;
}
__attribute__((noinline)) void fn_0095ea74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb542a8u);  /* 0095ea74 MOV EAX,dword ptr [0xb542a8] */
    {   /* 0095ea79 INC EAX */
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
    wr32(0xb542a8u, (uint32_t)(c->r[0]));  /* 0095ea7a MOV dword ptr [0xb542a8],EAX */
    wr32(0xad5434u, (uint32_t)(c->r[0]));  /* 0095ea7f MOV dword ptr [0xad5434],EAX */
    c->eip = 0x95ea7fu; recomp_jump(c, 0x95ea84u); return;
}
__attribute__((noinline)) void fn_0095ea84(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 0095ea84 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0095ea88 CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ea8du);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95ea88u; recomp_jump(c, 0x95ea8du); return;
}
__attribute__((noinline)) void fn_0095ea8d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad5434u);  /* 0095ea8d MOV EAX,dword ptr [0xad5434] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0095ea92 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0095ea96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ea97 CALL 0x95f5c6 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ea9cu);
        recomp_call(c, 0x95f5c6u);
    }
    c->eip = 0x95ea97u; recomp_jump(c, 0x95ea9cu); return;
}
__attribute__((noinline)) void fn_0095ea9c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0095ea9c MOV ESI,EAX */
    {   /* 0095ea9e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95eaa0u; recomp_jump(c, 0x95eb0au); return; }  /* 0095eaa0 JNE 0x95eb0a */
    c->eip = 0x95eaa0u; recomp_jump(c, 0x95eaa2u); return;
}
__attribute__((noinline)) void fn_0095eaa2(X86 *RECOMP_CTX c) {
    {   /* 0095eaa2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95eaa4u; recomp_jump(c, 0x95eaaau); return; }  /* 0095eaa4 JE 0x95eaaa */
    c->eip = 0x95eaa4u; recomp_jump(c, 0x95eaa6u); return;
}
__attribute__((noinline)) void fn_0095eaa6(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 0095eaa6 MOV ESI,EDI */
    c->eip = 0x95eaa8u; recomp_jump(c, 0x95eb0au); return;  /* 0095eaa8 JMP 0x95eb0a */
}
__attribute__((noinline)) void fn_0095eaaa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x8u);  /* 0095eaaa LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0095eaae PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095eaaf CALL 0x95e8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eab4u);
        recomp_call(c, 0x95e8e0u);
    }
    c->eip = 0x95eaafu; recomp_jump(c, 0x95eab4u); return;
}
__attribute__((noinline)) void fn_0095eab4(X86 *RECOMP_CTX c) {
    {   /* 0095eab4 ADD ESP,0x4 */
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
    {   /* 0095eab7 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95eabau; recomp_jump(c, 0x95ead9u); return; }  /* 0095eaba JNE 0x95ead9 */
    c->eip = 0x95eabau; recomp_jump(c, 0x95eabcu); return;
}
__attribute__((noinline)) void fn_0095eabc(X86 *RECOMP_CTX c) {
    {   /* 0095eabc PUSH 0xa601c8 */
        uint32_t v_ = 0xa601c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0095eac1 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0095eac5 CALL 0x962552 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eacau);
        recomp_call(c, 0x962552u);
    }
    c->eip = 0x95eac5u; recomp_jump(c, 0x95eacau); return;
}
__attribute__((noinline)) void fn_0095eaca(X86 *RECOMP_CTX c) {
    {   /* 0095eaca PUSH 0xa9d274 */
        uint32_t v_ = 0xa9d274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0095eacf LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0095ead3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ead4 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x95ead9u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x95ead4u; recomp_jump(c, 0x95ead9u); return;
}
__attribute__((noinline)) void fn_0095ead9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0095ead9 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0095eadd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0095eadf LEA ECX,dword ptr [ESP + 0x10] */
    wr32(0xb54230u, (uint32_t)(c->r[6]));  /* 0095eae3 MOV dword ptr [0xb54230],ESI */
    {   /* 0095eae9 CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eaeeu);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95eae9u; recomp_jump(c, 0x95eaeeu); return;
}
__attribute__((noinline)) void fn_0095eaee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095eaee MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0095eaf1 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95eaf4u; recomp_jump(c, 0x95eafau); return; }  /* 0095eaf4 JAE 0x95eafa */
    c->eip = 0x95eaf4u; recomp_jump(c, 0x95eaf6u); return;
}
__attribute__((noinline)) void fn_0095eaf6(X86 *RECOMP_CTX c) {
    {   /* 0095eaf6 INC EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0095eaf7 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x95eaf7u; recomp_jump(c, 0x95eafau); return;
}
__attribute__((noinline)) void fn_0095eafa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 0095eafa LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0095eafe CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eb03u);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95eafeu; recomp_jump(c, 0x95eb03u); return;
}
__attribute__((noinline)) void fn_0095eb03(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095eb03 MOV ECX,ESI */
    {   /* 0095eb05 CALL 0x95f63e */
        c->r[4] -= 4; wr32(c->r[4], 0x95eb0au);
        recomp_call(c, 0x95f63eu);
    }
    c->eip = 0x95eb05u; recomp_jump(c, 0x95eb0au); return;
}
__attribute__((noinline)) void fn_0095eb0a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0095eb0a LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0095eb0e MOV dword ptr [ESP + 0x28],0xffffffff */
    {   /* 0095eb16 CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eb1bu);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95eb16u; recomp_jump(c, 0x95eb1bu); return;
}
__attribute__((noinline)) void fn_0095eb1b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0095eb1b MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0095eb1f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0095eb20 MOV EAX,ESI */
    {   /* 0095eb22 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095eb23 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095eb2a ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095eb2d RET */
}
__attribute__((noinline)) void fn_0095eb30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0095eb30 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0095eb34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095eb35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095eb36 MOV ESI,ECX */
    {   /* 0095eb38 CALL 0x95ea20 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eb3du);
        recomp_call(c, 0x95ea20u);
    }
    c->eip = 0x95eb38u; recomp_jump(c, 0x95eb3du); return;
}
__attribute__((noinline)) void fn_0095eb3d(X86 *RECOMP_CTX c) {
    {   /* 0095eb3d ADD ESP,0x4 */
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
    {   /* 0095eb40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095eb41 MOV ECX,ESI */
    {   /* 0095eb43 CALL 0x95e950 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eb48u);
        recomp_call(c, 0x95e950u);
    }
    c->eip = 0x95eb43u; recomp_jump(c, 0x95eb48u); return;
}
__attribute__((noinline)) void fn_0095eb48(X86 *RECOMP_CTX c) {
    {   /* 0095eb48 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095eb49 RET 0x4 */
}
__attribute__((noinline)) void fn_0095eb50(X86 *RECOMP_CTX c) {
    {   /* 0095eb50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095eb52 PUSH 0x99816c */
        uint32_t v_ = 0x99816cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095eb57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095eb5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095eb5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095eb65 SUB ESP,0x8 */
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
    {   /* 0095eb68 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095eb69 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0095eb6b MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0095eb6f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095eb71 CMP ECX,EAX */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0095eb73 MOV dword ptr [ESP + 0x8],ESI */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0095eb77 MOV dword ptr [ESP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x95eb7bu; recomp_jump(c, 0x95eb96u); return; }  /* 0095eb7b JE 0x95eb96 */
    c->eip = 0x95eb7bu; recomp_jump(c, 0x95eb7du); return;
}
__attribute__((noinline)) void fn_0095eb7d(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa60850u));  /* 0095eb7d MOV dword ptr [ESI],0xa60850 */
    wr32((c->r[6] + 0x4u), (uint32_t)(0xa608f8u));  /* 0095eb83 MOV dword ptr [ESI + 0x4],0xa608f8 */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0095eb8a MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x1u));  /* 0095eb8e MOV dword ptr [ESP + 0x4],0x1 */
    c->eip = 0x95eb8eu; recomp_jump(c, 0x95eb96u); return;
}
__attribute__((noinline)) void fn_0095eb96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0095eb96 MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0095eb98 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0095eb9b MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0095eb9f MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[6] + c->r[1]), (uint32_t)(0xa608f0u));  /* 0095eba3 MOV dword ptr [ESI + ECX*0x1],0xa608f0 */
    c->r[1] = rd32(c->r[6]);  /* 0095ebaa MOV ECX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0095ebac MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0095ebaf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ebb0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ebb1 ADD ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    {   /* 0095ebb3 CALL 0x95e9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ebb8u);
        recomp_call(c, 0x95e9c0u);
    }
    c->eip = 0x95ebb3u; recomp_jump(c, 0x95ebb8u); return;
}
__attribute__((noinline)) void fn_0095ebb8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0095ebb8 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[6];  /* 0095ebbc MOV EAX,ESI */
    {   /* 0095ebbe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095ebbf MOV dword ptr FS:[0x0],ECX */
    {   /* 0095ebc6 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0095ebc9 RET 0xc */
}
__attribute__((noinline)) void fn_0095ebd0(X86 *RECOMP_CTX c) {
    {   /* 0095ebd0 SUB ESP,0xc */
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
    {   /* 0095ebd3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095ebd4 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0095ebd6 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 0095ebd9 CMP dword ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x95ebdcu; recomp_jump(c, 0x95ebffu); return; }  /* 0095ebdc JE 0x95ebff */
    c->eip = 0x95ebdcu; recomp_jump(c, 0x95ebdeu); return;
}
__attribute__((noinline)) void fn_0095ebde(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0095ebde MOV EAX,dword ptr [ESI + 0x30] */
    c->r[1] = rd32(c->r[1]);  /* 0095ebe1 MOV ECX,dword ptr [ECX] */
    c->r[2] = rd32(c->r[0]);  /* 0095ebe3 MOV EDX,dword ptr [EAX] */
    {   /* 0095ebe5 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    {   /* 0095ebe7 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95ebe9u; recomp_jump(c, 0x95ebffu); return; }  /* 0095ebe9 JAE 0x95ebff */
    c->eip = 0x95ebe9u; recomp_jump(c, 0x95ebebu); return;
}
__attribute__((noinline)) void fn_0095ebeb(X86 *RECOMP_CTX c) {
    {   /* 0095ebeb DEC dword ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->r[6] = rd32((c->r[6] + 0x20u));  /* 0095ebed MOV ESI,dword ptr [ESI + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0095ebf0 MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[0] + 0x1u);  /* 0095ebf2 LEA ECX,dword ptr [EAX + 0x1] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0095ebf5 MOV dword ptr [ESI],ECX */
    c->r[0] = (uint32_t)(rd8(c->r[0]));  /* 0095ebf7 MOVZX EAX,byte ptr [EAX] */
    {   /* 0095ebfa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095ebfb ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ebfe RET */
}
__attribute__((noinline)) void fn_0095ebff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095ebff MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095ec02 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95ec04u; recomp_jump(c, 0x95ec0eu); return; }  /* 0095ec04 JNE 0x95ec0e */
    c->eip = 0x95ec04u; recomp_jump(c, 0x95ec06u); return;
}
__attribute__((noinline)) void fn_0095ec06(X86 *RECOMP_CTX c) {
    {   /* 0095ec06 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095ec09 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095ec0a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ec0d RET */
}
__attribute__((noinline)) void fn_0095ec0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0095ec0e MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0095ec11 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95ec13u; recomp_jump(c, 0x95ec2bu); return; }  /* 0095ec13 JNE 0x95ec2b */
    c->eip = 0x95ec13u; recomp_jump(c, 0x95ec15u); return;
}
__attribute__((noinline)) void fn_0095ec15(X86 *RECOMP_CTX c) {
    {   /* 0095ec15 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ec16 CALL 0x9650f3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ec1bu);
        recomp_call(c, 0x9650f3u);
    }
    c->eip = 0x95ec16u; recomp_jump(c, 0x95ec1bu); return;
}
__attribute__((noinline)) void fn_0095ec1b(X86 *RECOMP_CTX c) {
    {   /* 0095ec1b ADD ESP,0x4 */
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
    {   /* 0095ec1e CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95ec21u; recomp_jump(c, 0x95ec06u); return; }  /* 0095ec21 JE 0x95ec06 */
    c->eip = 0x95ec21u; recomp_jump(c, 0x95ec23u); return;
}
__attribute__((noinline)) void fn_0095ec23(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0095ec23 MOVZX EAX,AL */
    {   /* 0095ec26 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095ec27 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ec2a RET */
}
__attribute__((noinline)) void fn_0095ec2b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x50u));  /* 0095ec2b MOV EDX,dword ptr [ESI + 0x50] */
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0095ec2e MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0095ec31 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ec32 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ec33 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ec34 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ec36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[2]));  /* 0095ec38 MOV dword ptr [ESI + 0x40],EDX */
    {   /* 0095ec3b CALL 0x412dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ec40u);
        recomp_call(c, 0x412dc0u);
    }
    c->eip = 0x95ec3bu; recomp_jump(c, 0x95ec40u); return;
}
__attribute__((noinline)) void fn_0095ec40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095ec40 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095ec43 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ec44 CALL 0x9650f3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ec49u);
        recomp_call(c, 0x9650f3u);
    }
    c->eip = 0x95ec44u; recomp_jump(c, 0x95ec49u); return;
}
__attribute__((noinline)) void fn_0095ec49(X86 *RECOMP_CTX c) {
    {   /* 0095ec49 ADD ESP,0x4 */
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
    {   /* 0095ec4c CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95ec4fu; recomp_jump(c, 0x95ed0au); return; }  /* 0095ec4f JE 0x95ed0a */
    c->eip = 0x95ec4fu; recomp_jump(c, 0x95ec55u); return;
}
__attribute__((noinline)) void fn_0095ec55(X86 *RECOMP_CTX c) {
    c->r[3] = 0x10u;  /* 0095ec55 MOV EBX,0x10 */
    c->r[3] = c->r[3];  /* 0095ec5a LEA EBX,dword ptr [EBX] */
    c->eip = 0x95ec5au; recomp_jump(c, 0x95ec60u); return;
}
__attribute__((noinline)) void fn_0095ec60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0095ec60 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0095ec63 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ec64 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ec66 CALL 0x93edf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ec6bu);
        recomp_call(c, 0x93edf0u);
    }
    c->eip = 0x95ec66u; recomp_jump(c, 0x95ec6bu); return;
}
__attribute__((noinline)) void fn_0095ec6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 0095ec6b MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 0095ec6e CMP dword ptr [EAX + 0x18],EBX */
        uint32_t ad_ = (c->r[0] + 0x18u);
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
    if (c->eflags_cf) { c->eip = 0x95ec71u; recomp_jump(c, 0x95ec78u); return; }  /* 0095ec71 JB 0x95ec78 */
    c->eip = 0x95ec71u; recomp_jump(c, 0x95ec73u); return;
}
__attribute__((noinline)) void fn_0095ec73(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 0095ec73 MOV EDI,dword ptr [EAX + 0x4] */
    c->eip = 0x95ec76u; recomp_jump(c, 0x95ec7bu); return;  /* 0095ec76 JMP 0x95ec7b */
}
__attribute__((noinline)) void fn_0095ec78(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[0] + 0x4u);  /* 0095ec78 LEA EDI,dword ptr [EAX + 0x4] */
    c->eip = 0x95ec78u; recomp_jump(c, 0x95ec7bu); return;
}
__attribute__((noinline)) void fn_0095ec7b(X86 *RECOMP_CTX c) {
    {   /* 0095ec7b CMP dword ptr [EAX + 0x18],EBX */
        uint32_t ad_ = (c->r[0] + 0x18u);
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
    c->r[2] = rd32((c->r[0] + 0x14u));  /* 0095ec7e MOV EDX,dword ptr [EAX + 0x14] */
    if (c->eflags_cf) { c->eip = 0x95ec81u; recomp_jump(c, 0x95ec88u); return; }  /* 0095ec81 JB 0x95ec88 */
    c->eip = 0x95ec81u; recomp_jump(c, 0x95ec83u); return;
}
__attribute__((noinline)) void fn_0095ec83(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0095ec83 MOV EAX,dword ptr [EAX + 0x4] */
    c->eip = 0x95ec86u; recomp_jump(c, 0x95ec8bu); return;  /* 0095ec86 JMP 0x95ec8b */
}
__attribute__((noinline)) void fn_0095ec88(X86 *RECOMP_CTX c) {
    {   /* 0095ec88 ADD EAX,0x4 */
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
    c->eip = 0x95ec88u; recomp_jump(c, 0x95ec8bu); return;
}
__attribute__((noinline)) void fn_0095ec8b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0095ec8b MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[3] = rd32(c->r[1]);  /* 0095ec8e MOV EBX,dword ptr [ECX] */
    c->r[5] = (c->r[4] + 0x18u);  /* 0095ec90 LEA EBP,dword ptr [ESP + 0x18] */
    {   /* 0095ec94 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[4] + 0x18u);  /* 0095ec95 LEA EBP,dword ptr [ESP + 0x18] */
    {   /* 0095ec99 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[4] + 0x1bu);  /* 0095ec9a LEA EBP,dword ptr [ESP + 0x1b] */
    {   /* 0095ec9e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[4] + 0x20u);  /* 0095ec9f LEA EBP,dword ptr [ESP + 0x20] */
    {   /* 0095eca3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095eca4 ADD EDI,EDX */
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
    {   /* 0095eca6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095eca7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x50u);  /* 0095eca8 LEA EAX,dword ptr [ESI + 0x50] */
    {   /* 0095ecab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ecac CALL dword ptr [EBX + 0x10] */
        uint32_t t_ = rd32((c->r[3] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x95ecafu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95ecacu; recomp_jump(c, 0x95ecafu); return;
}
__attribute__((noinline)) void fn_0095ecaf(X86 *RECOMP_CTX c) {
    {   /* 0095ecaf SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    if (c->eflags_zf) { c->eip = 0x95ecb2u; recomp_jump(c, 0x95ed3bu); return; }  /* 0095ecb2 JE 0x95ed3b */
    c->eip = 0x95ecb2u; recomp_jump(c, 0x95ecb8u); return;
}
__attribute__((noinline)) void fn_0095ecb8(X86 *RECOMP_CTX c) {
    {   /* 0095ecb8 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x95ecb9u; recomp_jump(c, 0x95ecd0u); return; }  /* 0095ecb9 JE 0x95ecd0 */
    c->eip = 0x95ecb9u; recomp_jump(c, 0x95ecbbu); return;
}
__attribute__((noinline)) void fn_0095ecbb(X86 *RECOMP_CTX c) {
    {   /* 0095ecbb SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    if (!c->eflags_zf) { c->eip = 0x95ecbeu; recomp_jump(c, 0x95ed0au); return; }  /* 0095ecbe JNE 0x95ed0a */
    c->eip = 0x95ecbeu; recomp_jump(c, 0x95ecc0u); return;
}
__attribute__((noinline)) void fn_0095ecc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0095ecc0 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0095ecc3 CMP dword ptr [ECX + 0x14],0x1 */
        uint32_t ad_ = (c->r[1] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95ecc7u; recomp_jump(c, 0x95ed15u); return; }  /* 0095ecc7 JAE 0x95ed15 */
    c->eip = 0x95ecc7u; recomp_jump(c, 0x95ecc9u); return;
}
__attribute__((noinline)) void fn_0095ecc9(X86 *RECOMP_CTX c) {
    c->r[3] = 0x10u;  /* 0095ecc9 MOV EBX,0x10 */
    c->eip = 0x95ecceu; recomp_jump(c, 0x95ecf5u); return;  /* 0095ecce JMP 0x95ecf5 */
}
__attribute__((noinline)) void fn_0095ecd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0095ecd0 MOV ECX,dword ptr [ESI + 0x48] */
    c->r[0] = rd32((c->r[1] + 0x18u));  /* 0095ecd3 MOV EAX,dword ptr [ECX + 0x18] */
    c->r[3] = 0x10u;  /* 0095ecd6 MOV EBX,0x10 */
    {   /* 0095ecdb CMP EAX,EBX */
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
    if (c->eflags_cf) { c->eip = 0x95ecddu; recomp_jump(c, 0x95ece4u); return; }  /* 0095ecdd JB 0x95ece4 */
    c->eip = 0x95ecddu; recomp_jump(c, 0x95ecdfu); return;
}
__attribute__((noinline)) void fn_0095ecdf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0095ecdf MOV EAX,dword ptr [ECX + 0x4] */
    c->eip = 0x95ece2u; recomp_jump(c, 0x95ece7u); return;  /* 0095ece2 JMP 0x95ece7 */
}
__attribute__((noinline)) void fn_0095ece4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0x4u);  /* 0095ece4 LEA EAX,dword ptr [ECX + 0x4] */
    c->eip = 0x95ece4u; recomp_jump(c, 0x95ece7u); return;
}
__attribute__((noinline)) void fn_0095ece7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0095ece7 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0095eceb SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095eced PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ecee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ecf0 CALL 0x412dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ecf5u);
        recomp_call(c, 0x412dc0u);
    }
    c->eip = 0x95ecf0u; recomp_jump(c, 0x95ecf5u); return;
}
__attribute__((noinline)) void fn_0095ecf5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095ecf5 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095ecf8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ecf9 CALL 0x9650f3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ecfeu);
        recomp_call(c, 0x9650f3u);
    }
    c->eip = 0x95ecf9u; recomp_jump(c, 0x95ecfeu); return;
}
__attribute__((noinline)) void fn_0095ecfe(X86 *RECOMP_CTX c) {
    {   /* 0095ecfe ADD ESP,0x4 */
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
    {   /* 0095ed01 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95ed04u; recomp_jump(c, 0x95ec60u); return; }  /* 0095ed04 JNE 0x95ec60 */
    c->eip = 0x95ed04u; recomp_jump(c, 0x95ed0au); return;
}
__attribute__((noinline)) void fn_0095ed0a(X86 *RECOMP_CTX c) {
    {   /* 0095ed0a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095ed0b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095ed0c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095ed0d OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095ed10 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095ed11 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ed14 RET */
}
__attribute__((noinline)) void fn_0095ed15(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x48u));  /* 0095ed15 MOV ESI,dword ptr [ESI + 0x48] */
    {   /* 0095ed18 CMP dword ptr [ESI + 0x18],0x10 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95ed1cu; recomp_jump(c, 0x95ed2cu); return; }  /* 0095ed1c JB 0x95ed2c */
    c->eip = 0x95ed1cu; recomp_jump(c, 0x95ed1eu); return;
}
__attribute__((noinline)) void fn_0095ed1e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0095ed1e MOV ESI,dword ptr [ESI + 0x4] */
    c->r[0] = (uint32_t)(rd8(c->r[6]));  /* 0095ed21 MOVZX EAX,byte ptr [ESI] */
    {   /* 0095ed24 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095ed25 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095ed26 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095ed27 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095ed28 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ed2b RET */
}
__attribute__((noinline)) void fn_0095ed2c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 0095ed2c MOVZX EAX,byte ptr [ESI + 0x4] */
    {   /* 0095ed30 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095ed31 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095ed32 ADD ESI,0x4 */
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
    {   /* 0095ed35 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095ed36 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095ed37 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ed3a RET */
}
__attribute__((noinline)) void fn_0095ed3b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 0095ed3b MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 0095ed3e CMP dword ptr [EAX + 0x18],0x10 */
        uint32_t ad_ = (c->r[0] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95ed42u; recomp_jump(c, 0x95ed49u); return; }  /* 0095ed42 JB 0x95ed49 */
    c->eip = 0x95ed42u; recomp_jump(c, 0x95ed44u); return;
}
__attribute__((noinline)) void fn_0095ed44(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0095ed44 MOV ECX,dword ptr [EAX + 0x4] */
    c->eip = 0x95ed47u; recomp_jump(c, 0x95ed4cu); return;  /* 0095ed47 JMP 0x95ed4c */
}
__attribute__((noinline)) void fn_0095ed49(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x4u);  /* 0095ed49 LEA ECX,dword ptr [EAX + 0x4] */
    c->eip = 0x95ed49u; recomp_jump(c, 0x95ed4cu); return;
}
__attribute__((noinline)) void fn_0095ed4c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x14u));  /* 0095ed4c MOV EDI,dword ptr [EAX + 0x14] */
    {   /* 0095ed4f SUB EDI,dword ptr [ESP + 0x14] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x14u));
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
    {   /* 0095ed53 ADD EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    {   /* 0095ed55 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95ed57u; recomp_jump(c, 0x95ed7bu); return; }  /* 0095ed57 JLE 0x95ed7b */
    c->eip = 0x95ed57u; recomp_jump(c, 0x95ed59u); return;
}
__attribute__((noinline)) void fn_0095ed59(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0095ed59 LEA ESP,dword ptr [ESP] */
    c->eip = 0x95ed59u; recomp_jump(c, 0x95ed60u); return;
}
__attribute__((noinline)) void fn_0095ed60(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0095ed60 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0095ed64 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[7] + c->r[2] + 0xffffffffu)));  /* 0095ed67 MOVSX EAX,byte ptr [EDI + EDX*0x1 + -0x1] */
    {   /* 0095ed6c DEC EDI */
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
    {   /* 0095ed6d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ed6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ed6f CALL 0x9650ae */
        c->r[4] -= 4; wr32(c->r[4], 0x95ed74u);
        recomp_call(c, 0x9650aeu);
    }
    c->eip = 0x95ed6fu; recomp_jump(c, 0x95ed74u); return;
}
__attribute__((noinline)) void fn_0095ed74(X86 *RECOMP_CTX c) {
    {   /* 0095ed74 ADD ESP,0x8 */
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
    {   /* 0095ed77 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x95ed79u; recomp_jump(c, 0x95ed60u); return; }  /* 0095ed79 JG 0x95ed60 */
    c->eip = 0x95ed79u; recomp_jump(c, 0x95ed7bu); return;
}
__attribute__((noinline)) void fn_0095ed7b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[4] + 0x13u)));  /* 0095ed7b MOVZX EAX,byte ptr [ESP + 0x13] */
    {   /* 0095ed80 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095ed81 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095ed82 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095ed83 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095ed84 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ed87 RET */
}
__attribute__((noinline)) void fn_0095ed90(X86 *RECOMP_CTX c) {
    {   /* 0095ed90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ed92 PUSH 0x998188 */
        uint32_t v_ = 0x998188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095ed97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095ed9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095ed9e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095eda5 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[0] = rd32(0xad3404u);  /* 0095eda8 MOV EAX,dword ptr [0xad3404] */
    {   /* 0095edad PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095edae PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095edaf MOV ESI,ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0095edb1 MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095edb5 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095edb8 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095edba CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x95edbcu; recomp_jump(c, 0x95eed1u); return; }  /* 0095edbc JE 0x95eed1 */
    c->eip = 0x95edbcu; recomp_jump(c, 0x95edc2u); return;
}
__attribute__((noinline)) void fn_0095edc2(X86 *RECOMP_CTX c) {
    {   /* 0095edc2 CMP byte ptr [ESI + 0x4c],BL */
        uint32_t ad_ = (c->r[6] + 0x4cu);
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
    if (c->eflags_zf) { c->eip = 0x95edc5u; recomp_jump(c, 0x95eed1u); return; }  /* 0095edc5 JE 0x95eed1 */
    c->eip = 0x95edc5u; recomp_jump(c, 0x95edcbu); return;
}
__attribute__((noinline)) void fn_0095edcb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0095edcb MOV EAX,dword ptr [ESI] */
    {   /* 0095edcd PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095edcf CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x95edd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95edcfu; recomp_jump(c, 0x95edd2u); return;
}
__attribute__((noinline)) void fn_0095edd2(X86 *RECOMP_CTX c) {
    {   /* 0095edd2 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0xfu;  /* 0095edd4 MOV EAX,0xf */
    {   /* 0095edd9 CMP EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[2];  /* 0095eddc MOV ECX,EDX */
    wr8((c->r[4] + 0x10u), (uint8_t)((uint8_t)c->r[3]));  /* 0095edde MOV byte ptr [ESP + 0x10],BL */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0095ede2 MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0095ede6 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0095edea MOV dword ptr [ESP + 0x14],EDX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x8u));  /* 0095edee MOV dword ptr [ESP + 0x20],0x8 */
    if (!c->eflags_cf) { c->eip = 0x95edf6u; recomp_jump(c, 0x95edfcu); return; }  /* 0095edf6 JAE 0x95edfc */
    c->eip = 0x95edf6u; recomp_jump(c, 0x95edf8u); return;
}
__attribute__((noinline)) void fn_0095edf8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0095edf8 LEA ECX,dword ptr [ESP + 0x10] */
    c->eip = 0x95edf8u; recomp_jump(c, 0x95edfcu); return;
}
__attribute__((noinline)) void fn_0095edfc(X86 *RECOMP_CTX c) {
    {   /* 0095edfc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 0095edfd MOV byte ptr [ECX + 0x8],BL */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 0095ee00 MOV dword ptr [ESP + 0x38],EBX */
    c->r[5] = (c->r[6] + 0x50u);  /* 0095ee04 LEA EBP,dword ptr [ESI + 0x50] */
    {   /* 0095ee07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x95ee08u; recomp_jump(c, 0x95ee10u); return;  /* 0095ee08 JMP 0x95ee10 */
}
__attribute__((noinline)) void fn_0095ee10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0095ee10 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0095ee14 CMP ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0095ee17 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = c->r[0];  /* 0095ee1b MOV EDX,EAX */
    if (!c->eflags_cf) { c->eip = 0x95ee1du; recomp_jump(c, 0x95ee25u); return; }  /* 0095ee1d JAE 0x95ee25 */
    c->eip = 0x95ee1du; recomp_jump(c, 0x95ee1fu); return;
}
__attribute__((noinline)) void fn_0095ee1f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 0095ee1f LEA EDX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[2];  /* 0095ee23 MOV EAX,EDX */
    c->eip = 0x95ee23u; recomp_jump(c, 0x95ee25u); return;
}
__attribute__((noinline)) void fn_0095ee25(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0095ee25 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[7] = rd32(c->r[1]);  /* 0095ee28 MOV EDI,dword ptr [ECX] */
    c->r[3] = (c->r[4] + 0x10u);  /* 0095ee2a LEA EBX,dword ptr [ESP + 0x10] */
    {   /* 0095ee2e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 0095ee2f MOV EBX,dword ptr [ESP + 0x2c] */
    {   /* 0095ee33 ADD EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    {   /* 0095ee35 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ee36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ee37 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ee38 CALL dword ptr [EDI + 0x18] */
        uint32_t t_ = rd32((c->r[7] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x95ee3bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95ee38u; recomp_jump(c, 0x95ee3bu); return;
}
__attribute__((noinline)) void fn_0095ee3b(X86 *RECOMP_CTX c) {
    {   /* 0095ee3b SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    if (c->eflags_zf) { c->eip = 0x95ee3eu; recomp_jump(c, 0x95ee6fu); return; }  /* 0095ee3e JE 0x95ee6f */
    c->eip = 0x95ee3eu; recomp_jump(c, 0x95ee40u); return;
}
__attribute__((noinline)) void fn_0095ee40(X86 *RECOMP_CTX c) {
    {   /* 0095ee40 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x95ee41u; recomp_jump(c, 0x95ee73u); return; }  /* 0095ee41 JE 0x95ee73 */
    c->eip = 0x95ee41u; recomp_jump(c, 0x95ee43u); return;
}
__attribute__((noinline)) void fn_0095ee43(X86 *RECOMP_CTX c) {
    {   /* 0095ee43 SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    c->r[1] = (c->r[4] + 0x14u);  /* 0095ee46 LEA ECX,dword ptr [ESP + 0x14] */
    if (!c->eflags_zf) { c->eip = 0x95ee4au; recomp_jump(c, 0x95eec8u); return; }  /* 0095ee4a JNE 0x95eec8 */
    c->eip = 0x95ee4au; recomp_jump(c, 0x95ee4cu); return;
}
__attribute__((noinline)) void fn_0095ee4c(X86 *RECOMP_CTX c) {
    {   /* 0095ee4c CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ee51u);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95ee4cu; recomp_jump(c, 0x95ee51u); return;
}
__attribute__((noinline)) void fn_0095ee51(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0095ee51 MOV AL,0x1 */
    c->eip = 0x95ee51u; recomp_jump(c, 0x95ee53u); return;
}
__attribute__((noinline)) void fn_0095ee53(X86 *RECOMP_CTX c) {
    {   /* 0095ee53 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095ee54 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x95ee54u; recomp_jump(c, 0x95ee55u); return;
}
__attribute__((noinline)) void fn_0095ee55(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0095ee55 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0095ee59 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095ee5a MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0095ee61 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0095ee65 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095ee66 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x95ee6bu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x95ee66u; recomp_jump(c, 0x95ee6bu); return;
}
__attribute__((noinline)) void fn_0095ee6b(X86 *RECOMP_CTX c) {
    {   /* 0095ee6b ADD ESP,0x30 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ee6e RET */
}
__attribute__((noinline)) void fn_0095ee6f(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x4cu), (uint8_t)(0x0u));  /* 0095ee6f MOV byte ptr [ESI + 0x4c],0x0 */
    c->eip = 0x95ee6fu; recomp_jump(c, 0x95ee73u); return;
}
__attribute__((noinline)) void fn_0095ee73(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0095ee73 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0095ee77 CMP EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0095ee7a MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[0];  /* 0095ee7e MOV ECX,EAX */
    if (!c->eflags_cf) { c->eip = 0x95ee80u; recomp_jump(c, 0x95ee86u); return; }  /* 0095ee80 JAE 0x95ee86 */
    c->eip = 0x95ee80u; recomp_jump(c, 0x95ee82u); return;
}
__attribute__((noinline)) void fn_0095ee82(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0095ee82 LEA ECX,dword ptr [ESP + 0x18] */
    c->eip = 0x95ee82u; recomp_jump(c, 0x95ee86u); return;
}
__attribute__((noinline)) void fn_0095ee86(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0095ee86 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0095ee8a SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x95ee8cu; recomp_jump(c, 0x95eeabu); return; }  /* 0095ee8c JE 0x95eeab */
    c->eip = 0x95ee8cu; recomp_jump(c, 0x95ee8eu); return;
}
__attribute__((noinline)) void fn_0095ee8e(X86 *RECOMP_CTX c) {
    {   /* 0095ee8e CMP EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95ee91u; recomp_jump(c, 0x95ee97u); return; }  /* 0095ee91 JAE 0x95ee97 */
    c->eip = 0x95ee91u; recomp_jump(c, 0x95ee93u); return;
}
__attribute__((noinline)) void fn_0095ee93(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0095ee93 LEA EAX,dword ptr [ESP + 0x18] */
    c->eip = 0x95ee93u; recomp_jump(c, 0x95ee97u); return;
}
__attribute__((noinline)) void fn_0095ee97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0095ee97 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0095ee9a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ee9b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ee9d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ee9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ee9f CALL 0x964738 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eea4u);
        recomp_call(c, 0x964738u);
    }
    c->eip = 0x95ee9fu; recomp_jump(c, 0x95eea4u); return;
}
__attribute__((noinline)) void fn_0095eea4(X86 *RECOMP_CTX c) {
    {   /* 0095eea4 ADD ESP,0x10 */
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
    {   /* 0095eea7 CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x95eea9u; recomp_jump(c, 0x95eec4u); return; }  /* 0095eea9 JNE 0x95eec4 */
    c->eip = 0x95eea9u; recomp_jump(c, 0x95eeabu); return;
}
__attribute__((noinline)) void fn_0095eeab(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4cu))) & 0xffu);  /* 0095eeab MOV AL,byte ptr [ESI + 0x4c] */
    {   /* 0095eeae TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0095eeb0 LEA ECX,dword ptr [ESP + 0x14] */
    if (c->eflags_zf) { c->eip = 0x95eeb4u; recomp_jump(c, 0x95ee4cu); return; }  /* 0095eeb4 JE 0x95ee4c */
    c->eip = 0x95eeb4u; recomp_jump(c, 0x95eeb6u); return;
}
__attribute__((noinline)) void fn_0095eeb6(X86 *RECOMP_CTX c) {
    {   /* 0095eeb6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095eeb8 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095eeba CALL 0x93edf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eebfu);
        recomp_call(c, 0x93edf0u);
    }
    c->eip = 0x95eebau; recomp_jump(c, 0x95eebfu); return;
}
__attribute__((noinline)) void fn_0095eebf(X86 *RECOMP_CTX c) {
    c->eip = 0x95eebfu; recomp_jump(c, 0x95ee10u); return;  /* 0095eebf JMP 0x95ee10 */
}
__attribute__((noinline)) void fn_0095eec4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0095eec4 LEA ECX,dword ptr [ESP + 0x14] */
    c->eip = 0x95eec4u; recomp_jump(c, 0x95eec8u); return;
}
__attribute__((noinline)) void fn_0095eec8(X86 *RECOMP_CTX c) {
    {   /* 0095eec8 CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95eecdu);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95eec8u; recomp_jump(c, 0x95eecdu); return;
}
__attribute__((noinline)) void fn_0095eecd(X86 *RECOMP_CTX c) {
    {   /* 0095eecd XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95eecfu; recomp_jump(c, 0x95ee53u); return;  /* 0095eecf JMP 0x95ee53 */
}
__attribute__((noinline)) void fn_0095eed1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0095eed1 MOV AL,0x1 */
    c->eip = 0x95eed3u; recomp_jump(c, 0x95ee55u); return;  /* 0095eed3 JMP 0x95ee55 */
}
__attribute__((noinline)) void fn_0095eee0(X86 *RECOMP_CTX c) {
    {   /* 0095eee0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095eee2 PUSH 0x998188 */
        uint32_t v_ = 0x998188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095eee7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095eeed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095eeee MOV dword ptr FS:[0x0],ESP */
    {   /* 0095eef5 SUB ESP,0x2c */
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
    c->r[0] = rd32(0xad3404u);  /* 0095eef8 MOV EAX,dword ptr [0xad3404] */
    {   /* 0095eefd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x40u));  /* 0095eefe MOV EBX,dword ptr [ESP + 0x40] */
    {   /* 0095ef02 CMP EBX,-0x1 */
        uint32_t a_ = c->r[3], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095ef05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0095ef06 MOV dword ptr [ESP + 0x30],EAX */
    c->r[6] = c->r[1];  /* 0095ef0a MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x95ef0cu; recomp_jump(c, 0x95ef15u); return; }  /* 0095ef0c JNE 0x95ef15 */
    c->eip = 0x95ef0cu; recomp_jump(c, 0x95ef0eu); return;
}
__attribute__((noinline)) void fn_0095ef0e(X86 *RECOMP_CTX c) {
    {   /* 0095ef0e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95ef10u; recomp_jump(c, 0x95f0c3u); return;  /* 0095ef10 JMP 0x95f0c3 */
}
__attribute__((noinline)) void fn_0095ef15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0095ef15 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[1] = rd32(c->r[0]);  /* 0095ef18 MOV ECX,dword ptr [EAX] */
    {   /* 0095ef1a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95ef1cu; recomp_jump(c, 0x95ef3eu); return; }  /* 0095ef1c JE 0x95ef3e */
    c->eip = 0x95ef1cu; recomp_jump(c, 0x95ef1eu); return;
}
__attribute__((noinline)) void fn_0095ef1e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 0095ef1e MOV EAX,dword ptr [ESI + 0x34] */
    c->r[2] = rd32(c->r[0]);  /* 0095ef21 MOV EDX,dword ptr [EAX] */
    {   /* 0095ef23 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    {   /* 0095ef25 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95ef27u; recomp_jump(c, 0x95ef3eu); return; }  /* 0095ef27 JAE 0x95ef3e */
    c->eip = 0x95ef27u; recomp_jump(c, 0x95ef29u); return;
}
__attribute__((noinline)) void fn_0095ef29(X86 *RECOMP_CTX c) {
    {   /* 0095ef29 DEC dword ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->r[6] = rd32((c->r[6] + 0x24u));  /* 0095ef2b MOV ESI,dword ptr [ESI + 0x24] */
    c->r[0] = rd32(c->r[6]);  /* 0095ef2e MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[0] + 0x1u);  /* 0095ef30 LEA ECX,dword ptr [EAX + 0x1] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0095ef33 MOV dword ptr [ESI],ECX */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[3]));  /* 0095ef35 MOV byte ptr [EAX],BL */
    c->r[0] = c->r[3];  /* 0095ef37 MOV EAX,EBX */
    c->eip = 0x95ef39u; recomp_jump(c, 0x95f0c3u); return;  /* 0095ef39 JMP 0x95f0c3 */
}
__attribute__((noinline)) void fn_0095ef3e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095ef3e MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095ef41 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95ef43u; recomp_jump(c, 0x95ef4du); return; }  /* 0095ef43 JNE 0x95ef4d */
    c->eip = 0x95ef43u; recomp_jump(c, 0x95ef45u); return;
}
__attribute__((noinline)) void fn_0095ef45(X86 *RECOMP_CTX c) {
    {   /* 0095ef45 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95ef48u; recomp_jump(c, 0x95f0c3u); return;  /* 0095ef48 JMP 0x95f0c3 */
}
__attribute__((noinline)) void fn_0095ef4d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0095ef4d MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0095ef50 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95ef52u; recomp_jump(c, 0x95ef6du); return; }  /* 0095ef52 JNE 0x95ef6d */
    c->eip = 0x95ef52u; recomp_jump(c, 0x95ef54u); return;
}
__attribute__((noinline)) void fn_0095ef54(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 0095ef54 MOVSX EDX,BL */
    {   /* 0095ef57 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ef58 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ef59 CALL 0x965143 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ef5eu);
        recomp_call(c, 0x965143u);
    }
    c->eip = 0x95ef59u; recomp_jump(c, 0x95ef5eu); return;
}
__attribute__((noinline)) void fn_0095ef5e(X86 *RECOMP_CTX c) {
    {   /* 0095ef5e ADD ESP,0x8 */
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
    {   /* 0095ef61 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95ef64u; recomp_jump(c, 0x95ef45u); return; }  /* 0095ef64 JE 0x95ef45 */
    c->eip = 0x95ef64u; recomp_jump(c, 0x95ef66u); return;
}
__attribute__((noinline)) void fn_0095ef66(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0095ef66 MOV EAX,EBX */
    c->eip = 0x95ef68u; recomp_jump(c, 0x95f0c3u); return;  /* 0095ef68 JMP 0x95f0c3 */
}
__attribute__((noinline)) void fn_0095ef6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0095ef6d MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0095ef70 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ef72 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[3]));  /* 0095ef74 MOV byte ptr [ESP + 0x13],BL */
    {   /* 0095ef78 CALL 0x412dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ef7du);
        recomp_call(c, 0x412dc0u);
    }
    c->eip = 0x95ef78u; recomp_jump(c, 0x95ef7du); return;
}
__attribute__((noinline)) void fn_0095ef7d(X86 *RECOMP_CTX c) {
    {   /* 0095ef7d XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0xfu;  /* 0095ef7f MOV EAX,0xf */
    {   /* 0095ef84 CMP EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[2];  /* 0095ef87 MOV ECX,EDX */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 0095ef89 MOV byte ptr [ESP + 0x18],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0095ef8e MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0095ef92 MOV dword ptr [ESP + 0x18],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0095ef96 MOV dword ptr [ESP + 0x1c],EDX */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x8u));  /* 0095ef9a MOV dword ptr [ESP + 0x28],0x8 */
    if (!c->eflags_cf) { c->eip = 0x95efa2u; recomp_jump(c, 0x95efa8u); return; }  /* 0095efa2 JAE 0x95efa8 */
    c->eip = 0x95efa2u; recomp_jump(c, 0x95efa4u); return;
}
__attribute__((noinline)) void fn_0095efa4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0095efa4 LEA ECX,dword ptr [ESP + 0x18] */
    c->eip = 0x95efa4u; recomp_jump(c, 0x95efa8u); return;
}
__attribute__((noinline)) void fn_0095efa8(X86 *RECOMP_CTX c) {
    {   /* 0095efa8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[1] + 0x8u), (uint8_t)(0x0u));  /* 0095efa9 MOV byte ptr [ECX + 0x8],0x0 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0095efad MOV dword ptr [ESP + 0x40],0x0 */
    c->r[3] = (c->r[6] + 0x50u);  /* 0095efb5 LEA EBX,dword ptr [ESI + 0x50] */
    {   /* 0095efb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x95efb8u; recomp_jump(c, 0x95efb9u); return;
}
__attribute__((noinline)) void fn_0095efb9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0095efb9 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 0095efbd MOV EBP,dword ptr [ESP + 0x34] */
    c->eip = 0x95efbdu; recomp_jump(c, 0x95efc1u); return;
}
__attribute__((noinline)) void fn_0095efc1(X86 *RECOMP_CTX c) {
    {   /* 0095efc1 CMP EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[0];  /* 0095efc4 MOV EDX,EAX */
    if (!c->eflags_cf) { c->eip = 0x95efc6u; recomp_jump(c, 0x95efceu); return; }  /* 0095efc6 JAE 0x95efce */
    c->eip = 0x95efc6u; recomp_jump(c, 0x95efc8u); return;
}
__attribute__((noinline)) void fn_0095efc8(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x20u);  /* 0095efc8 LEA EDX,dword ptr [ESP + 0x20] */
    c->r[0] = c->r[2];  /* 0095efcc MOV EAX,EDX */
    c->eip = 0x95efccu; recomp_jump(c, 0x95efceu); return;
}
__attribute__((noinline)) void fn_0095efce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0095efce MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[7] = rd32(c->r[1]);  /* 0095efd1 MOV EDI,dword ptr [ECX] */
    c->r[5] = (c->r[4] + 0x14u);  /* 0095efd3 LEA EBP,dword ptr [ESP + 0x14] */
    {   /* 0095efd7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 0095efd8 MOV EBP,dword ptr [ESP + 0x34] */
    {   /* 0095efdc ADD EBP,EDX */
        uint32_t a_ = c->r[5], b_ = c->r[2];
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
    {   /* 0095efde PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095efdf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0095efe0 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0095efe4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0095efe5 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0095efe9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x27u);  /* 0095efea LEA EAX,dword ptr [ESP + 0x27] */
    {   /* 0095efee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095efef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095eff0 CALL dword ptr [EDI + 0x14] */
        uint32_t t_ = rd32((c->r[7] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x95eff3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95eff0u; recomp_jump(c, 0x95eff3u); return;
}
__attribute__((noinline)) void fn_0095eff3(X86 *RECOMP_CTX c) {
    {   /* 0095eff3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x95eff5u; recomp_jump(c, 0x95f0b5u); return; }  /* 0095eff5 JL 0x95f0b5 */
    c->eip = 0x95eff5u; recomp_jump(c, 0x95effbu); return;
}
__attribute__((noinline)) void fn_0095effb(X86 *RECOMP_CTX c) {
    {   /* 0095effb CMP EAX,0x1 */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x95effeu; recomp_jump(c, 0x95f069u); return; }  /* 0095effe JG 0x95f069 */
    c->eip = 0x95effeu; recomp_jump(c, 0x95f000u); return;
}
__attribute__((noinline)) void fn_0095f000(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 0095f000 MOV EBP,dword ptr [ESP + 0x34] */
    {   /* 0095f004 CMP EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0095f007 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = c->r[0];  /* 0095f00b MOV ECX,EAX */
    if (!c->eflags_cf) { c->eip = 0x95f00du; recomp_jump(c, 0x95f013u); return; }  /* 0095f00d JAE 0x95f013 */
    c->eip = 0x95f00du; recomp_jump(c, 0x95f00fu); return;
}
__attribute__((noinline)) void fn_0095f00f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 0095f00f LEA ECX,dword ptr [ESP + 0x20] */
    c->eip = 0x95f00fu; recomp_jump(c, 0x95f013u); return;
}
__attribute__((noinline)) void fn_0095f013(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0095f013 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0095f017 SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x95f019u; recomp_jump(c, 0x95f040u); return; }  /* 0095f019 JE 0x95f040 */
    c->eip = 0x95f019u; recomp_jump(c, 0x95f01bu); return;
}
__attribute__((noinline)) void fn_0095f01b(X86 *RECOMP_CTX c) {
    {   /* 0095f01b CMP EBP,0x10 */
        uint32_t a_ = c->r[5], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95f01eu; recomp_jump(c, 0x95f024u); return; }  /* 0095f01e JAE 0x95f024 */
    c->eip = 0x95f01eu; recomp_jump(c, 0x95f020u); return;
}
__attribute__((noinline)) void fn_0095f020(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 0095f020 LEA EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x95f020u; recomp_jump(c, 0x95f024u); return;
}
__attribute__((noinline)) void fn_0095f024(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0095f024 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0095f027 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f028 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f029 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f02b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f02c CALL 0x964738 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f031u);
        recomp_call(c, 0x964738u);
    }
    c->eip = 0x95f02cu; recomp_jump(c, 0x95f031u); return;
}
__attribute__((noinline)) void fn_0095f031(X86 *RECOMP_CTX c) {
    {   /* 0095f031 ADD ESP,0x10 */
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
    {   /* 0095f034 CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x95f036u; recomp_jump(c, 0x95f0b5u); return; }  /* 0095f036 JNE 0x95f0b5 */
    c->eip = 0x95f036u; recomp_jump(c, 0x95f038u); return;
}
__attribute__((noinline)) void fn_0095f038(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0095f038 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 0095f03c MOV EBP,dword ptr [ESP + 0x34] */
    c->eip = 0x95f03cu; recomp_jump(c, 0x95f040u); return;
}
__attribute__((noinline)) void fn_0095f040(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0095f040 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = (c->r[4] + 0x13u);  /* 0095f044 LEA EDX,dword ptr [ESP + 0x13] */
    {   /* 0095f048 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[6] + 0x4cu), (uint8_t)(0x1u));  /* 0095f04a MOV byte ptr [ESI + 0x4c],0x1 */
    if (!c->eflags_zf) { c->eip = 0x95f04eu; recomp_jump(c, 0x95f0a6u); return; }  /* 0095f04e JNE 0x95f0a6 */
    c->eip = 0x95f04eu; recomp_jump(c, 0x95f050u); return;
}
__attribute__((noinline)) void fn_0095f050(X86 *RECOMP_CTX c) {
    {   /* 0095f050 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f052u; recomp_jump(c, 0x95efc1u); return; }  /* 0095f052 JNE 0x95efc1 */
    c->eip = 0x95f052u; recomp_jump(c, 0x95f058u); return;
}
__attribute__((noinline)) void fn_0095f058(X86 *RECOMP_CTX c) {
    {   /* 0095f058 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f059 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0095f05b LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0095f05f CALL 0x93edf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f064u);
        recomp_call(c, 0x93edf0u);
    }
    c->eip = 0x95f05fu; recomp_jump(c, 0x95f064u); return;
}
__attribute__((noinline)) void fn_0095f064(X86 *RECOMP_CTX c) {
    c->eip = 0x95f064u; recomp_jump(c, 0x95efb9u); return;  /* 0095f064 JMP 0x95efb9 */
}
__attribute__((noinline)) void fn_0095f069(X86 *RECOMP_CTX c) {
    {   /* 0095f069 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x95f06cu; recomp_jump(c, 0x95f0b5u); return; }  /* 0095f06c JNE 0x95f0b5 */
    c->eip = 0x95f06cu; recomp_jump(c, 0x95f06eu); return;
}
__attribute__((noinline)) void fn_0095f06e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x58u));  /* 0095f06e MOV ESI,dword ptr [ESI + 0x58] */
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + 0x13u)));  /* 0095f071 MOVSX EAX,byte ptr [ESP + 0x13] */
    {   /* 0095f076 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f077 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f078 CALL 0x965143 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f07du);
        recomp_call(c, 0x965143u);
    }
    c->eip = 0x95f078u; recomp_jump(c, 0x95f07du); return;
}
__attribute__((noinline)) void fn_0095f07d(X86 *RECOMP_CTX c) {
    {   /* 0095f07d ADD ESP,0x8 */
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
    {   /* 0095f080 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f083u; recomp_jump(c, 0x95f096u); return; }  /* 0095f083 JE 0x95f096 */
    c->eip = 0x95f083u; recomp_jump(c, 0x95f085u); return;
}
__attribute__((noinline)) void fn_0095f085(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x4cu));  /* 0095f085 MOV ESI,dword ptr [ESP + 0x4c] */
    c->r[1] = (c->r[4] + 0x1cu);  /* 0095f089 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0095f08d CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f092u);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95f08du; recomp_jump(c, 0x95f092u); return;
}
__attribute__((noinline)) void fn_0095f092(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095f092 MOV EAX,ESI */
    c->eip = 0x95f094u; recomp_jump(c, 0x95f0c1u); return;  /* 0095f094 JMP 0x95f0c1 */
}
__attribute__((noinline)) void fn_0095f096(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0095f096 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0095f09a OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f09d CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f0a2u);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95f09du; recomp_jump(c, 0x95f0a2u); return;
}
__attribute__((noinline)) void fn_0095f0a2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095f0a2 MOV EAX,ESI */
    c->eip = 0x95f0a4u; recomp_jump(c, 0x95f0c1u); return;  /* 0095f0a4 JMP 0x95f0c1 */
}
__attribute__((noinline)) void fn_0095f0a6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0095f0a6 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0095f0aa CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f0afu);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95f0aau; recomp_jump(c, 0x95f0afu); return;
}
__attribute__((noinline)) void fn_0095f0af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0095f0af MOV EAX,dword ptr [ESP + 0x4c] */
    c->eip = 0x95f0b3u; recomp_jump(c, 0x95f0c1u); return;  /* 0095f0b3 JMP 0x95f0c1 */
}
__attribute__((noinline)) void fn_0095f0b5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0095f0b5 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0095f0b9 CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f0beu);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x95f0b9u; recomp_jump(c, 0x95f0beu); return;
}
__attribute__((noinline)) void fn_0095f0be(X86 *RECOMP_CTX c) {
    {   /* 0095f0be OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95f0beu; recomp_jump(c, 0x95f0c1u); return;
}
__attribute__((noinline)) void fn_0095f0c1(X86 *RECOMP_CTX c) {
    {   /* 0095f0c1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095f0c2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x95f0c2u; recomp_jump(c, 0x95f0c3u); return;
}
__attribute__((noinline)) void fn_0095f0c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0095f0c3 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0095f0c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095f0c8 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0095f0cf MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0095f0d3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095f0d4 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x95f0d9u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x95f0d4u; recomp_jump(c, 0x95f0d9u); return;
}
__attribute__((noinline)) void fn_0095f0d9(X86 *RECOMP_CTX c) {
    {   /* 0095f0d9 ADD ESP,0x38 */
        uint32_t a_ = c->r[4], b_ = 0x38u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095f0dc RET 0x4 */
}
__attribute__((noinline)) void fn_0095f0e0(X86 *RECOMP_CTX c) {
    {   /* 0095f0e0 SUB ESP,0x8 */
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
    {   /* 0095f0e3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0095f0e4 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0095f0e8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f0e9 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0095f0eb MOV ECX,dword ptr [ESI + 0x20] */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 0095f0ee MOV EDX,dword ptr [ESI + 0x30] */
    c->r[0] = rd32(c->r[1]);  /* 0095f0f1 MOV EAX,dword ptr [ECX] */
    c->r[2] = rd32(c->r[2]);  /* 0095f0f3 MOV EDX,dword ptr [EDX] */
    {   /* 0095f0f5 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    {   /* 0095f0f7 CMP EDX,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x95f0f9u; recomp_jump(c, 0x95f15du); return; }  /* 0095f0f9 JBE 0x95f15d */
    c->eip = 0x95f0f9u; recomp_jump(c, 0x95f0fbu); return;
}
__attribute__((noinline)) void fn_0095f0fb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0095f0fb MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x44u);  /* 0095f0fd LEA EAX,dword ptr [ESI + 0x44] */
    {   /* 0095f100 CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x95f102u; recomp_jump(c, 0x95f15du); return; }  /* 0095f102 JNE 0x95f15d */
    c->eip = 0x95f102u; recomp_jump(c, 0x95f104u); return;
}
__attribute__((noinline)) void fn_0095f104(X86 *RECOMP_CTX c) {
    {   /* 0095f104 CMP EBP,0x1 */
        uint32_t a_ = c->r[5], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f107u; recomp_jump(c, 0x95f15du); return; }  /* 0095f107 JNE 0x95f15d */
    c->eip = 0x95f107u; recomp_jump(c, 0x95f109u); return;
}
__attribute__((noinline)) void fn_0095f109(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0095f109 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0095f10c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f10eu; recomp_jump(c, 0x95f116u); return; }  /* 0095f10e JNE 0x95f116 */
    c->eip = 0x95f10eu; recomp_jump(c, 0x95f110u); return;
}
__attribute__((noinline)) void fn_0095f110(X86 *RECOMP_CTX c) {
    {   /* 0095f110 DEC dword ptr [ESP + 0x18] */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    c->eip = 0x95f114u; recomp_jump(c, 0x95f15du); return;  /* 0095f114 JMP 0x95f15d */
}
__attribute__((noinline)) void fn_0095f116(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0095f116 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0095f119 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 0095f11a MOV EDI,dword ptr [ECX + 0x14] */
    {   /* 0095f11d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x95f11fu; recomp_jump(c, 0x95f14au); return; }  /* 0095f11f JLE 0x95f14a */
    c->eip = 0x95f11fu; recomp_jump(c, 0x95f121u); return;
}
__attribute__((noinline)) void fn_0095f121(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 0095f121 MOV EAX,dword ptr [ESI + 0x48] */
    c->r[1] = rd32((c->r[0] + 0x18u));  /* 0095f124 MOV ECX,dword ptr [EAX + 0x18] */
    {   /* 0095f127 DEC EDI */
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
    {   /* 0095f128 CMP ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95f12bu; recomp_jump(c, 0x95f132u); return; }  /* 0095f12b JB 0x95f132 */
    c->eip = 0x95f12bu; recomp_jump(c, 0x95f12du); return;
}
__attribute__((noinline)) void fn_0095f12d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0095f12d MOV EAX,dword ptr [EAX + 0x4] */
    c->eip = 0x95f130u; recomp_jump(c, 0x95f135u); return;  /* 0095f130 JMP 0x95f135 */
}
__attribute__((noinline)) void fn_0095f132(X86 *RECOMP_CTX c) {
    {   /* 0095f132 ADD EAX,0x4 */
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
    c->eip = 0x95f132u; recomp_jump(c, 0x95f135u); return;
}
__attribute__((noinline)) void fn_0095f135(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x58u));  /* 0095f135 MOV EDX,dword ptr [ESI + 0x58] */
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + c->r[7])));  /* 0095f138 MOVSX EAX,byte ptr [EAX + EDI*0x1] */
    {   /* 0095f13c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f13d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f13e CALL 0x9650ae */
        c->r[4] -= 4; wr32(c->r[4], 0x95f143u);
        recomp_call(c, 0x9650aeu);
    }
    c->eip = 0x95f13eu; recomp_jump(c, 0x95f143u); return;
}
__attribute__((noinline)) void fn_0095f143(X86 *RECOMP_CTX c) {
    {   /* 0095f143 ADD ESP,0x8 */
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
    {   /* 0095f146 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x95f148u; recomp_jump(c, 0x95f121u); return; }  /* 0095f148 JG 0x95f121 */
    c->eip = 0x95f148u; recomp_jump(c, 0x95f14au); return;
}
__attribute__((noinline)) void fn_0095f14a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0095f14a MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0095f14d PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f14f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f151 CALL 0x412dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f156u);
        recomp_call(c, 0x412dc0u);
    }
    c->eip = 0x95f151u; recomp_jump(c, 0x95f156u); return;
}
__attribute__((noinline)) void fn_0095f156(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0095f156 MOV ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[1]));  /* 0095f159 MOV dword ptr [ESI + 0x50],ECX */
    {   /* 0095f15c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x95f15cu; recomp_jump(c, 0x95f15du); return;
}
__attribute__((noinline)) void fn_0095f15d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095f15d MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095f160 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f162u; recomp_jump(c, 0x95f1efu); return; }  /* 0095f162 JE 0x95f1ef */
    c->eip = 0x95f162u; recomp_jump(c, 0x95f168u); return;
}
__attribute__((noinline)) void fn_0095f168(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095f168 MOV ECX,ESI */
    {   /* 0095f16a CALL 0x95ed90 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f16fu);
        recomp_call(c, 0x95ed90u);
    }
    c->eip = 0x95f16au; recomp_jump(c, 0x95f16fu); return;
}
__attribute__((noinline)) void fn_0095f16f(X86 *RECOMP_CTX c) {
    {   /* 0095f16f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f171u; recomp_jump(c, 0x95f1efu); return; }  /* 0095f171 JE 0x95f1ef */
    c->eip = 0x95f171u; recomp_jump(c, 0x95f173u); return;
}
__attribute__((noinline)) void fn_0095f173(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0095f173 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0095f177 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f179u; recomp_jump(c, 0x95f180u); return; }  /* 0095f179 JNE 0x95f180 */
    c->eip = 0x95f179u; recomp_jump(c, 0x95f17bu); return;
}
__attribute__((noinline)) void fn_0095f17b(X86 *RECOMP_CTX c) {
    {   /* 0095f17b CMP EBP,0x1 */
        uint32_t a_ = c->r[5], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f17eu; recomp_jump(c, 0x95f192u); return; }  /* 0095f17e JE 0x95f192 */
    c->eip = 0x95f17eu; recomp_jump(c, 0x95f180u); return;
}
__attribute__((noinline)) void fn_0095f180(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x58u));  /* 0095f180 MOV EDX,dword ptr [ESI + 0x58] */
    {   /* 0095f183 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f184 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f185 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f186 CALL 0x962a61 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f18bu);
        recomp_call(c, 0x962a61u);
    }
    c->eip = 0x95f186u; recomp_jump(c, 0x95f18bu); return;
}
__attribute__((noinline)) void fn_0095f18b(X86 *RECOMP_CTX c) {
    {   /* 0095f18b ADD ESP,0xc */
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
    {   /* 0095f18e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f190u; recomp_jump(c, 0x95f1efu); return; }  /* 0095f190 JNE 0x95f1ef */
    c->eip = 0x95f190u; recomp_jump(c, 0x95f192u); return;
}
__attribute__((noinline)) void fn_0095f192(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0095f192 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = (c->r[4] + 0x8u);  /* 0095f195 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0095f199 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f19a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f19b CALL 0x96519b */
        c->r[4] -= 4; wr32(c->r[4], 0x95f1a0u);
        recomp_call(c, 0x96519bu);
    }
    c->eip = 0x95f19bu; recomp_jump(c, 0x95f1a0u); return;
}
__attribute__((noinline)) void fn_0095f1a0(X86 *RECOMP_CTX c) {
    {   /* 0095f1a0 ADD ESP,0x8 */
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
    {   /* 0095f1a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f1a5u; recomp_jump(c, 0x95f1efu); return; }  /* 0095f1a5 JNE 0x95f1ef */
    c->eip = 0x95f1a5u; recomp_jump(c, 0x95f1a7u); return;
}
__attribute__((noinline)) void fn_0095f1a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x20u));  /* 0095f1a7 MOV EDX,dword ptr [ESI + 0x20] */
    c->r[1] = rd32(c->r[2]);  /* 0095f1aa MOV ECX,dword ptr [EDX] */
    c->r[0] = (c->r[6] + 0x44u);  /* 0095f1ac LEA EAX,dword ptr [ESI + 0x44] */
    {   /* 0095f1af CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x95f1b1u; recomp_jump(c, 0x95f1c9u); return; }  /* 0095f1b1 JNE 0x95f1c9 */
    c->eip = 0x95f1b1u; recomp_jump(c, 0x95f1b3u); return;
}
__attribute__((noinline)) void fn_0095f1b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0095f1b3 MOV ECX,dword ptr [ESI + 0x10] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0095f1b6 MOV dword ptr [ECX],EAX */
    c->r[2] = rd32((c->r[6] + 0x20u));  /* 0095f1b8 MOV EDX,dword ptr [ESI + 0x20] */
    c->r[1] = c->r[6];  /* 0095f1bb MOV ECX,ESI */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0095f1bd MOV dword ptr [EDX],EAX */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 0095f1bf MOV EDX,dword ptr [ESI + 0x30] */
    {   /* 0095f1c2 SUB ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    {   /* 0095f1c4 ADD ECX,0x44 */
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
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0095f1c7 MOV dword ptr [EDX],ECX */
    c->eip = 0x95f1c7u; recomp_jump(c, 0x95f1c9u); return;
}
__attribute__((noinline)) void fn_0095f1c9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x50u));  /* 0095f1c9 MOV ESI,dword ptr [ESI + 0x50] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0095f1cc MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0095f1d0 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0095f1d4 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[6]));  /* 0095f1d8 MOV dword ptr [EAX + 0x10],ESI */
    {   /* 0095f1db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0095f1dc MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0095f1e2 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0095f1e5 MOV dword ptr [EAX + 0xc],EDX */
    {   /* 0095f1e8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095f1e9 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0095f1ec RET 0x10 */
}
__attribute__((noinline)) void fn_0095f1ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa6088cu);  /* 0095f1ef MOV ECX,dword ptr [0xa6088c] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0095f1f5 MOV EAX,dword ptr [ESP + 0x14] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0095f1f9 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb542c8u);  /* 0095f1fb MOV EDX,dword ptr [0xb542c8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0095f201 MOV dword ptr [EAX + 0x8],EDX */
    c->r[1] = rd32(0xb542ccu);  /* 0095f204 MOV ECX,dword ptr [0xb542cc] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0095f20a MOV dword ptr [EAX + 0xc],ECX */
    c->r[2] = rd32(0xb54224u);  /* 0095f20d MOV EDX,dword ptr [0xb54224] */
    {   /* 0095f213 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[2]));  /* 0095f214 MOV dword ptr [EAX + 0x10],EDX */
    {   /* 0095f217 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0095f218 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0095f21b RET 0x10 */
}
__attribute__((noinline)) void fn_0095f220(X86 *RECOMP_CTX c) {
    {   /* 0095f220 SUB ESP,0x8 */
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
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0095f223 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0095f227 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f228 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0095f22a MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0095f22e MOV dword ptr [ESP + 0x4],EAX */
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095f232 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095f235 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0095f237 MOV dword ptr [ESP + 0x8],ECX */
    if (c->eflags_zf) { c->eip = 0x95f23bu; recomp_jump(c, 0x95f2f6u); return; }  /* 0095f23b JE 0x95f2f6 */
    c->eip = 0x95f23bu; recomp_jump(c, 0x95f241u); return;
}
__attribute__((noinline)) void fn_0095f241(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095f241 MOV ECX,ESI */
    {   /* 0095f243 CALL 0x95ed90 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f248u);
        recomp_call(c, 0x95ed90u);
    }
    c->eip = 0x95f243u; recomp_jump(c, 0x95f248u); return;
}
__attribute__((noinline)) void fn_0095f248(X86 *RECOMP_CTX c) {
    {   /* 0095f248 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f24au; recomp_jump(c, 0x95f2f6u); return; }  /* 0095f24a JE 0x95f2f6 */
    c->eip = 0x95f24au; recomp_jump(c, 0x95f250u); return;
}
__attribute__((noinline)) void fn_0095f250(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095f250 MOV EAX,dword ptr [ESI + 0x58] */
    c->r[2] = (c->r[4] + 0x4u);  /* 0095f253 LEA EDX,dword ptr [ESP + 0x4] */
    {   /* 0095f257 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f258 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f259 CALL 0x9651bd */
        c->r[4] -= 4; wr32(c->r[4], 0x95f25eu);
        recomp_call(c, 0x9651bdu);
    }
    c->eip = 0x95f259u; recomp_jump(c, 0x95f25eu); return;
}
__attribute__((noinline)) void fn_0095f25e(X86 *RECOMP_CTX c) {
    {   /* 0095f25e ADD ESP,0x8 */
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
    {   /* 0095f261 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f263u; recomp_jump(c, 0x95f2f6u); return; }  /* 0095f263 JNE 0x95f2f6 */
    c->eip = 0x95f263u; recomp_jump(c, 0x95f269u); return;
}
__attribute__((noinline)) void fn_0095f269(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0095f269 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0095f26d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f26fu; recomp_jump(c, 0x95f284u); return; }  /* 0095f26f JE 0x95f284 */
    c->eip = 0x95f26fu; recomp_jump(c, 0x95f271u); return;
}
__attribute__((noinline)) void fn_0095f271(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0095f271 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 0095f274 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f276 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f277 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f278 CALL 0x962a61 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f27du);
        recomp_call(c, 0x962a61u);
    }
    c->eip = 0x95f278u; recomp_jump(c, 0x95f27du); return;
}
__attribute__((noinline)) void fn_0095f27d(X86 *RECOMP_CTX c) {
    {   /* 0095f27d ADD ESP,0xc */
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
    {   /* 0095f280 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f282u; recomp_jump(c, 0x95f2f6u); return; }  /* 0095f282 JNE 0x95f2f6 */
    c->eip = 0x95f282u; recomp_jump(c, 0x95f284u); return;
}
__attribute__((noinline)) void fn_0095f284(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095f284 MOV EAX,dword ptr [ESI + 0x58] */
    c->r[2] = (c->r[4] + 0x4u);  /* 0095f287 LEA EDX,dword ptr [ESP + 0x4] */
    {   /* 0095f28b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f28c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f28d CALL 0x96519b */
        c->r[4] -= 4; wr32(c->r[4], 0x95f292u);
        recomp_call(c, 0x96519bu);
    }
    c->eip = 0x95f28du; recomp_jump(c, 0x95f292u); return;
}
__attribute__((noinline)) void fn_0095f292(X86 *RECOMP_CTX c) {
    {   /* 0095f292 ADD ESP,0x8 */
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
    {   /* 0095f295 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f297u; recomp_jump(c, 0x95f2f6u); return; }  /* 0095f297 JNE 0x95f2f6 */
    c->eip = 0x95f297u; recomp_jump(c, 0x95f299u); return;
}
__attribute__((noinline)) void fn_0095f299(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 0095f299 MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 0095f29c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f29eu; recomp_jump(c, 0x95f2afu); return; }  /* 0095f29e JE 0x95f2af */
    c->eip = 0x95f29eu; recomp_jump(c, 0x95f2a0u); return;
}
__attribute__((noinline)) void fn_0095f2a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0095f2a0 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0095f2a4 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f2a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[2]));  /* 0095f2a7 MOV dword ptr [ESI + 0x50],EDX */
    {   /* 0095f2aa CALL 0x412dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f2afu);
        recomp_call(c, 0x412dc0u);
    }
    c->eip = 0x95f2aau; recomp_jump(c, 0x95f2afu); return;
}
__attribute__((noinline)) void fn_0095f2af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0095f2af MOV ECX,dword ptr [ESI + 0x20] */
    c->r[2] = rd32(c->r[1]);  /* 0095f2b2 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x44u);  /* 0095f2b4 LEA EAX,dword ptr [ESI + 0x44] */
    {   /* 0095f2b7 CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x95f2b9u; recomp_jump(c, 0x95f2d1u); return; }  /* 0095f2b9 JNE 0x95f2d1 */
    c->eip = 0x95f2b9u; recomp_jump(c, 0x95f2bbu); return;
}
__attribute__((noinline)) void fn_0095f2bb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0095f2bb MOV EDX,dword ptr [ESI + 0x10] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0095f2be MOV dword ptr [EDX],EAX */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0095f2c0 MOV ECX,dword ptr [ESI + 0x20] */
    c->r[2] = c->r[6];  /* 0095f2c3 MOV EDX,ESI */
    {   /* 0095f2c5 SUB EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0095f2c7 MOV dword ptr [ECX],EAX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0095f2c9 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0095f2cc ADD EDX,0x44 */
        uint32_t a_ = c->r[2], b_ = 0x44u;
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
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0095f2cf MOV dword ptr [EAX],EDX */
    c->eip = 0x95f2cfu; recomp_jump(c, 0x95f2d1u); return;
}
__attribute__((noinline)) void fn_0095f2d1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x50u));  /* 0095f2d1 MOV ESI,dword ptr [ESI + 0x50] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0095f2d4 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0095f2d8 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0095f2dc MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[6]));  /* 0095f2e0 MOV dword ptr [EAX + 0x10],ESI */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0095f2e3 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0095f2e9 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0095f2ec MOV dword ptr [EAX + 0xc],EDX */
    {   /* 0095f2ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095f2f0 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0095f2f3 RET 0x20 */
}
__attribute__((noinline)) void fn_0095f2f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa6088cu);  /* 0095f2f6 MOV ECX,dword ptr [0xa6088c] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0095f2fc MOV EAX,dword ptr [ESP + 0x10] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0095f300 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb542c8u);  /* 0095f302 MOV EDX,dword ptr [0xb542c8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0095f308 MOV dword ptr [EAX + 0x8],EDX */
    c->r[1] = rd32(0xb542ccu);  /* 0095f30b MOV ECX,dword ptr [0xb542cc] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0095f311 MOV dword ptr [EAX + 0xc],ECX */
    c->r[2] = rd32(0xb54224u);  /* 0095f314 MOV EDX,dword ptr [0xb54224] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[2]));  /* 0095f31a MOV dword ptr [EAX + 0x10],EDX */
    {   /* 0095f31d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095f31e ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0095f321 RET 0x20 */
}
__attribute__((noinline)) void fn_0095f330(X86 *RECOMP_CTX c) {
    {   /* 0095f330 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f331 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f332 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095f334 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095f337 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f339 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x95f33bu; recomp_jump(c, 0x95f380u); return; }  /* 0095f33b JE 0x95f380 */
    c->eip = 0x95f33bu; recomp_jump(c, 0x95f33du); return;
}
__attribute__((noinline)) void fn_0095f33d(X86 *RECOMP_CTX c) {
    {   /* 0095f33d CALL 0x95ed90 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f342u);
        recomp_call(c, 0x95ed90u);
    }
    c->eip = 0x95f33du; recomp_jump(c, 0x95f342u); return;
}
__attribute__((noinline)) void fn_0095f342(X86 *RECOMP_CTX c) {
    {   /* 0095f342 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f344u; recomp_jump(c, 0x95f380u); return; }  /* 0095f344 JE 0x95f380 */
    c->eip = 0x95f344u; recomp_jump(c, 0x95f346u); return;
}
__attribute__((noinline)) void fn_0095f346(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0095f346 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0095f349 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f34a CALL 0x960d39 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f34fu);
        recomp_call(c, 0x960d39u);
    }
    c->eip = 0x95f34au; recomp_jump(c, 0x95f34fu); return;
}
__attribute__((noinline)) void fn_0095f34f(X86 *RECOMP_CTX c) {
    {   /* 0095f34f ADD ESP,0x4 */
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
    {   /* 0095f352 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f354u; recomp_jump(c, 0x95f380u); return; }  /* 0095f354 JNE 0x95f380 */
    c->eip = 0x95f354u; recomp_jump(c, 0x95f356u); return;
}
__attribute__((noinline)) void fn_0095f356(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095f356 MOV ECX,ESI */
    wr8((c->r[6] + 0x54u), (uint8_t)((uint8_t)c->r[3]));  /* 0095f358 MOV byte ptr [ESI + 0x54],BL */
    wr8((c->r[6] + 0x4cu), (uint8_t)((uint8_t)c->r[3]));  /* 0095f35b MOV byte ptr [ESI + 0x4c],BL */
    {   /* 0095f35e CALL 0x95ddf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f363u);
        recomp_call(c, 0x95ddf0u);
    }
    c->eip = 0x95f35eu; recomp_jump(c, 0x95f363u); return;
}
__attribute__((noinline)) void fn_0095f363(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 0095f363 MOV dword ptr [ESI + 0x58],EBX */
    c->r[1] = rd32(0xb54228u);  /* 0095f366 MOV ECX,dword ptr [0xb54228] */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[1]));  /* 0095f36c MOV dword ptr [ESI + 0x50],ECX */
    c->r[2] = rd32(0xb54228u);  /* 0095f36f MOV EDX,dword ptr [0xb54228] */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[3]));  /* 0095f375 MOV dword ptr [ESI + 0x3c],EBX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[2]));  /* 0095f378 MOV dword ptr [ESI + 0x40],EDX */
    c->r[0] = c->r[6];  /* 0095f37b MOV EAX,ESI */
    {   /* 0095f37d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095f37e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f37f RET */
}
__attribute__((noinline)) void fn_0095f380(X86 *RECOMP_CTX c) {
    {   /* 0095f380 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095f381 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f383 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f384 RET */
}
__attribute__((noinline)) void fn_0095f390(X86 *RECOMP_CTX c) {
    {   /* 0095f390 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f392 PUSH 0x9981a8 */
        uint32_t v_ = 0x9981a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0095f397 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0095f39d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0095f39e MOV dword ptr FS:[0x0],ESP */
    {   /* 0095f3a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f3a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f3a7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0095f3a8 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0095f3aa MOV dword ptr [ESP + 0x8],EDI */
    wr32(c->r[7], (uint32_t)(0xa60960u));  /* 0095f3ae MOV dword ptr [EDI],0xa60960 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x54u))) & 0xffu);  /* 0095f3b4 MOV AL,byte ptr [EDI + 0x54] */
    {   /* 0095f3b7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0095f3b9 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x95f3c1u; recomp_jump(c, 0x95f3c8u); return; }  /* 0095f3c1 JE 0x95f3c8 */
    c->eip = 0x95f3c1u; recomp_jump(c, 0x95f3c3u); return;
}
__attribute__((noinline)) void fn_0095f3c3(X86 *RECOMP_CTX c) {
    {   /* 0095f3c3 CALL 0x95f330 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f3c8u);
        recomp_call(c, 0x95f330u);
    }
    c->eip = 0x95f3c3u; recomp_jump(c, 0x95f3c8u); return;
}
__attribute__((noinline)) void fn_0095f3c8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x48u));  /* 0095f3c8 MOV ESI,dword ptr [EDI + 0x48] */
    {   /* 0095f3cb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f3cdu; recomp_jump(c, 0x95f3fcu); return; }  /* 0095f3cd JE 0x95f3fc */
    c->eip = 0x95f3cdu; recomp_jump(c, 0x95f3cfu); return;
}
__attribute__((noinline)) void fn_0095f3cf(X86 *RECOMP_CTX c) {
    {   /* 0095f3cf CMP dword ptr [ESI + 0x18],0x10 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95f3d3u; recomp_jump(c, 0x95f3e1u); return; }  /* 0095f3d3 JB 0x95f3e1 */
    c->eip = 0x95f3d3u; recomp_jump(c, 0x95f3d5u); return;
}
__attribute__((noinline)) void fn_0095f3d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095f3d5 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0095f3d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f3d9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f3deu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95f3d9u; recomp_jump(c, 0x95f3deu); return;
}
__attribute__((noinline)) void fn_0095f3de(X86 *RECOMP_CTX c) {
    {   /* 0095f3de ADD ESP,0x4 */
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
    c->eip = 0x95f3deu; recomp_jump(c, 0x95f3e1u); return;
}
__attribute__((noinline)) void fn_0095f3e1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(0xfu));  /* 0095f3e1 MOV dword ptr [ESI + 0x18],0xf */
    wr32((c->r[6] + 0x14u), (uint32_t)(0x0u));  /* 0095f3e8 MOV dword ptr [ESI + 0x14],0x0 */
    {   /* 0095f3ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[6] + 0x4u), (uint8_t)(0x0u));  /* 0095f3f0 MOV byte ptr [ESI + 0x4],0x0 */
    {   /* 0095f3f4 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f3f9u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95f3f4u; recomp_jump(c, 0x95f3f9u); return;
}
__attribute__((noinline)) void fn_0095f3f9(X86 *RECOMP_CTX c) {
    {   /* 0095f3f9 ADD ESP,0x4 */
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
    c->eip = 0x95f3f9u; recomp_jump(c, 0x95f3fcu); return;
}
__attribute__((noinline)) void fn_0095f3fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0095f3fc MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0095f3fe MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0095f406 CALL 0x95e120 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f40bu);
        recomp_call(c, 0x95e120u);
    }
    c->eip = 0x95f406u; recomp_jump(c, 0x95f40bu); return;
}
__attribute__((noinline)) void fn_0095f40b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0095f40b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0095f40f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095f410 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095f411 MOV dword ptr FS:[0x0],ECX */
    {   /* 0095f418 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f41b RET */
}
__attribute__((noinline)) void fn_0095f420(X86 *RECOMP_CTX c) {
    {   /* 0095f420 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f421 MOV ESI,ECX */
    {   /* 0095f423 CALL 0x95f390 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f428u);
        recomp_call(c, 0x95f390u);
    }
    c->eip = 0x95f423u; recomp_jump(c, 0x95f428u); return;
}
__attribute__((noinline)) void fn_0095f428(X86 *RECOMP_CTX c) {
    {   /* 0095f428 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f42du; recomp_jump(c, 0x95f438u); return; }  /* 0095f42d JE 0x95f438 */
    c->eip = 0x95f42du; recomp_jump(c, 0x95f42fu); return;
}
__attribute__((noinline)) void fn_0095f42f(X86 *RECOMP_CTX c) {
    {   /* 0095f42f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f430 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f435u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95f430u; recomp_jump(c, 0x95f435u); return;
}
__attribute__((noinline)) void fn_0095f435(X86 *RECOMP_CTX c) {
    {   /* 0095f435 ADD ESP,0x4 */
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
    c->eip = 0x95f435u; recomp_jump(c, 0x95f438u); return;
}
__attribute__((noinline)) void fn_0095f438(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095f438 MOV EAX,ESI */
    {   /* 0095f43a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095f43b RET 0x4 */
}
__attribute__((noinline)) void fn_0095f43e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9981bau;  /* 0095f43e MOV EAX,0x9981ba */
    {   /* 0095f443 CALL 0x9655b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f448u);
        recomp_call(c, 0x9655b0u);
    }
    c->eip = 0x95f443u; recomp_jump(c, 0x95f448u); return;
}
__attribute__((noinline)) void fn_0095f448(X86 *RECOMP_CTX c) {
    {   /* 0095f448 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    {   /* 0095f44b PUSH 0xa60858 */
        uint32_t v_ = 0xa60858u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0095f450 LEA ECX,dword ptr [EBP + -0x28] */
    {   /* 0095f453 CALL 0x414050 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f458u);
        recomp_call(c, 0x414050u);
    }
    c->eip = 0x95f453u; recomp_jump(c, 0x95f458u); return;
}
__attribute__((noinline)) void fn_0095f458(X86 *RECOMP_CTX c) {
    {   /* 0095f458 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xffffffd8u);  /* 0095f45c LEA EAX,dword ptr [EBP + -0x28] */
    {   /* 0095f45f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffb0u);  /* 0095f460 LEA ECX,dword ptr [EBP + -0x50] */
    {   /* 0095f463 CALL 0x413fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f468u);
        recomp_call(c, 0x413fd0u);
    }
    c->eip = 0x95f463u; recomp_jump(c, 0x95f468u); return;
}
__attribute__((noinline)) void fn_0095f468(X86 *RECOMP_CTX c) {
    {   /* 0095f468 PUSH 0xa971a8 */
        uint32_t v_ = 0xa971a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffb0u);  /* 0095f46d LEA EAX,dword ptr [EBP + -0x50] */
    {   /* 0095f470 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffb0u), (uint32_t)(0xa5f62cu));  /* 0095f471 MOV dword ptr [EBP + -0x50],0xa5f62c */
    {   /* 0095f478 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x95f47du);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x95f478u; recomp_jump(c, 0x95f47du); return;
}
__attribute__((noinline)) void fn_0095f47e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9981bau;  /* 0095f47e MOV EAX,0x9981ba */
    {   /* 0095f483 CALL 0x9655b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f488u);
        recomp_call(c, 0x9655b0u);
    }
    c->eip = 0x95f483u; recomp_jump(c, 0x95f488u); return;
}
__attribute__((noinline)) void fn_0095f488(X86 *RECOMP_CTX c) {
    {   /* 0095f488 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    {   /* 0095f48b PUSH 0xa60870 */
        uint32_t v_ = 0xa60870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffd8u);  /* 0095f490 LEA ECX,dword ptr [EBP + -0x28] */
    {   /* 0095f493 CALL 0x414050 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f498u);
        recomp_call(c, 0x414050u);
    }
    c->eip = 0x95f493u; recomp_jump(c, 0x95f498u); return;
}
__attribute__((noinline)) void fn_0095f498(X86 *RECOMP_CTX c) {
    {   /* 0095f498 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0xffffffd8u);  /* 0095f49c LEA EAX,dword ptr [EBP + -0x28] */
    {   /* 0095f49f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffb0u);  /* 0095f4a0 LEA ECX,dword ptr [EBP + -0x50] */
    {   /* 0095f4a3 CALL 0x413fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f4a8u);
        recomp_call(c, 0x413fd0u);
    }
    c->eip = 0x95f4a3u; recomp_jump(c, 0x95f4a8u); return;
}
__attribute__((noinline)) void fn_0095f4a8(X86 *RECOMP_CTX c) {
    {   /* 0095f4a8 PUSH 0xa7d3c8 */
        uint32_t v_ = 0xa7d3c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffb0u);  /* 0095f4ad LEA EAX,dword ptr [EBP + -0x50] */
    {   /* 0095f4b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffb0u), (uint32_t)(0x9f8a08u));  /* 0095f4b1 MOV dword ptr [EBP + -0x50],0x9f8a08 */
    {   /* 0095f4b8 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x95f4bdu);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x95f4b8u; recomp_jump(c, 0x95f4bdu); return;
}
__attribute__((noinline)) void fn_0095f4be(X86 *RECOMP_CTX c) {
    {   /* 0095f4be PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f4bf PUSH 0xad318c */
        uint32_t v_ = 0xad318cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0095f4c4 MOV EDI,ECX */
    {   /* 0095f4c6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x95f4ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95f4c6u; recomp_jump(c, 0x95f4ccu); return;
}
__attribute__((noinline)) void fn_0095f4cc(X86 *RECOMP_CTX c) {
    {   /* 0095f4cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f4ceu; recomp_jump(c, 0x95f4e9u); return; }  /* 0095f4ce JNE 0x95f4e9 */
    c->eip = 0x95f4ceu; recomp_jump(c, 0x95f4d0u); return;
}
__attribute__((noinline)) void fn_0095f4d0(X86 *RECOMP_CTX c) {
    {   /* 0095f4d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = 0xb54238u;  /* 0095f4d1 MOV ESI,0xb54238 */
    c->eip = 0x95f4d1u; recomp_jump(c, 0x95f4d6u); return;
}
__attribute__((noinline)) void fn_0095f4d6(X86 *RECOMP_CTX c) {
    {   /* 0095f4d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f4d7 CALL 0x95ff94 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f4dcu);
        recomp_call(c, 0x95ff94u);
    }
    c->eip = 0x95f4d7u; recomp_jump(c, 0x95f4dcu); return;
}
__attribute__((noinline)) void fn_0095f4dc(X86 *RECOMP_CTX c) {
    {   /* 0095f4dc ADD ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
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
    {   /* 0095f4df CMP ESI,0xb54298 */
        uint32_t a_ = c->r[6], b_ = 0xb54298u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f4e5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x95f4e6u; recomp_jump(c, 0x95f4d6u); return; }  /* 0095f4e6 JL 0x95f4d6 */
    c->eip = 0x95f4e6u; recomp_jump(c, 0x95f4e8u); return;
}
__attribute__((noinline)) void fn_0095f4e8(X86 *RECOMP_CTX c) {
    {   /* 0095f4e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x95f4e8u; recomp_jump(c, 0x95f4e9u); return;
}
__attribute__((noinline)) void fn_0095f4e9(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0095f4e9 MOV EAX,EDI */
    {   /* 0095f4eb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f4ec RET */
}
__attribute__((noinline)) void fn_0095f516(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0095f516 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0095f51a AND EAX,0x3 */
        uint32_t r_ = (c->r[0] & 0x3u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f51d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f51e MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0095f520 MOV dword ptr [ESI],EAX */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0095f522 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[0] * 8u + 0xb54238u);  /* 0095f525 LEA EAX,dword ptr [EAX*0x8 + 0xb54238] */
    {   /* 0095f52c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f52d CALL 0x95ffaa */
        c->r[4] -= 4; wr32(c->r[4], 0x95f532u);
        recomp_call(c, 0x95ffaau);
    }
    c->eip = 0x95f52du; recomp_jump(c, 0x95f532u); return;
}
__attribute__((noinline)) void fn_0095f532(X86 *RECOMP_CTX c) {
    {   /* 0095f532 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = c->r[6];  /* 0095f533 MOV EAX,ESI */
    {   /* 0095f535 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095f536 RET 0x4 */
}
__attribute__((noinline)) void fn_0095f539(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0095f539 MOV EAX,dword ptr [ECX] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0095f53b LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[0] * 8u + 0xb54238u);  /* 0095f53e LEA EAX,dword ptr [EAX*0x8 + 0xb54238] */
    {   /* 0095f545 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f546 CALL 0x95ffb5 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f54bu);
        recomp_call(c, 0x95ffb5u);
    }
    c->eip = 0x95f546u; recomp_jump(c, 0x95f54bu); return;
}
__attribute__((noinline)) void fn_0095f54b(X86 *RECOMP_CTX c) {
    {   /* 0095f54b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f54c RET */
}
__attribute__((noinline)) void fn_0095f5a1(X86 *RECOMP_CTX c) {
    {   /* 0095f5a1 CMP byte ptr [0xb542c4],0x0 */
        uint32_t ad_ = 0xb542c4u;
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
    if (!c->eflags_zf) { c->eip = 0x95f5a8u; recomp_jump(c, 0x95f5bcu); return; }  /* 0095f5a8 JNE 0x95f5bc */
    c->eip = 0x95f5a8u; recomp_jump(c, 0x95f5aau); return;
}
__attribute__((noinline)) void fn_0095f5aa(X86 *RECOMP_CTX c) {
    {   /* 0095f5aa PUSH 0x95f57e */
        uint32_t v_ = 0x95f57eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xb542c4u, (uint8_t)(0x1u));  /* 0095f5af MOV byte ptr [0xb542c4],0x1 */
    {   /* 0095f5b6 CALL 0x95ffc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f5bbu);
        recomp_call(c, 0x95ffc0u);
    }
    c->eip = 0x95f5b6u; recomp_jump(c, 0x95f5bbu); return;
}
__attribute__((noinline)) void fn_0095f5bb(X86 *RECOMP_CTX c) {
    {   /* 0095f5bb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x95f5bbu; recomp_jump(c, 0x95f5bcu); return;
}
__attribute__((noinline)) void fn_0095f5bc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0095f5bc MOV EAX,dword ptr [ESP + 0x4] */
    wr32(0xb542a0u, (uint32_t)(c->r[0]));  /* 0095f5c0 MOV dword ptr [0xb542a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f5c5 RET */
}
__attribute__((noinline)) void fn_0095f5c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 0095f5c6 MOV ECX,dword ptr [ECX] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0095f5c8 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0095f5cc CMP EDX,dword ptr [ECX + 0xc] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[1] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95f5cfu; recomp_jump(c, 0x95f5d9u); return; }  /* 0095f5cf JAE 0x95f5d9 */
    c->eip = 0x95f5cfu; recomp_jump(c, 0x95f5d1u); return;
}
__attribute__((noinline)) void fn_0095f5d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0095f5d1 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u));  /* 0095f5d4 MOV EAX,dword ptr [EAX + EDX*0x4] */
    c->eip = 0x95f5d7u; recomp_jump(c, 0x95f5dbu); return;  /* 0095f5d7 JMP 0x95f5db */
}
__attribute__((noinline)) void fn_0095f5d9(X86 *RECOMP_CTX c) {
    {   /* 0095f5d9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95f5d9u; recomp_jump(c, 0x95f5dbu); return;
}
__attribute__((noinline)) void fn_0095f5db(X86 *RECOMP_CTX c) {
    {   /* 0095f5db TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95f5ddu; recomp_jump(c, 0x95f5f8u); return; }  /* 0095f5dd JNE 0x95f5f8 */
    c->eip = 0x95f5ddu; recomp_jump(c, 0x95f5dfu); return;
}
__attribute__((noinline)) void fn_0095f5df(X86 *RECOMP_CTX c) {
    {   /* 0095f5df CMP byte ptr [ECX + 0x14],AL */
        uint32_t ad_ = (c->r[1] + 0x14u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f5e2u; recomp_jump(c, 0x95f5f8u); return; }  /* 0095f5e2 JE 0x95f5f8 */
    c->eip = 0x95f5e2u; recomp_jump(c, 0x95f5e4u); return;
}
__attribute__((noinline)) void fn_0095f5e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb542a0u);  /* 0095f5e4 MOV EAX,dword ptr [0xb542a0] */
    {   /* 0095f5e9 CMP EDX,dword ptr [EAX + 0xc] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[0] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95f5ecu; recomp_jump(c, 0x95f5f6u); return; }  /* 0095f5ec JAE 0x95f5f6 */
    c->eip = 0x95f5ecu; recomp_jump(c, 0x95f5eeu); return;
}
__attribute__((noinline)) void fn_0095f5ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0095f5ee MOV EAX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[0] + c->r[2] * 4u));  /* 0095f5f1 MOV EAX,dword ptr [EAX + EDX*0x4] */
    c->eip = 0x95f5f4u; recomp_jump(c, 0x95f5f8u); return;  /* 0095f5f4 JMP 0x95f5f8 */
}
__attribute__((noinline)) void fn_0095f5f6(X86 *RECOMP_CTX c) {
    {   /* 0095f5f6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95f5f6u; recomp_jump(c, 0x95f5f8u); return;
}
__attribute__((noinline)) void fn_0095f5f8(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095f5f8 RET 0x4 */
}
__attribute__((noinline)) void fn_0095f63e(X86 *RECOMP_CTX c) {
    {   /* 0095f63e CMP dword ptr [0xb5429c],0x0 */
        uint32_t ad_ = 0xb5429cu;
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
    {   /* 0095f645 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f646 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x95f648u; recomp_jump(c, 0x95f655u); return; }  /* 0095f648 JNE 0x95f655 */
    c->eip = 0x95f648u; recomp_jump(c, 0x95f64au); return;
}
__attribute__((noinline)) void fn_0095f64a(X86 *RECOMP_CTX c) {
    {   /* 0095f64a PUSH 0x95f5fb */
        uint32_t v_ = 0x95f5fbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f64f CALL 0x95ffc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f654u);
        recomp_call(c, 0x95ffc0u);
    }
    c->eip = 0x95f64fu; recomp_jump(c, 0x95f654u); return;
}
__attribute__((noinline)) void fn_0095f654(X86 *RECOMP_CTX c) {
    {   /* 0095f654 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x95f654u; recomp_jump(c, 0x95f655u); return;
}
__attribute__((noinline)) void fn_0095f655(X86 *RECOMP_CTX c) {
    {   /* 0095f655 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f657 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f65cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95f657u; recomp_jump(c, 0x95f65cu); return;
}
__attribute__((noinline)) void fn_0095f65c(X86 *RECOMP_CTX c) {
    {   /* 0095f65c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f65e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x95f65fu; recomp_jump(c, 0x95f66eu); return; }  /* 0095f65f JE 0x95f66e */
    c->eip = 0x95f65fu; recomp_jump(c, 0x95f661u); return;
}
__attribute__((noinline)) void fn_0095f661(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb5429cu);  /* 0095f661 MOV ECX,dword ptr [0xb5429c] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0095f667 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 0095f669 MOV dword ptr [EAX + 0x4],ESI */
    c->eip = 0x95f66cu; recomp_jump(c, 0x95f670u); return;  /* 0095f66c JMP 0x95f670 */
}
__attribute__((noinline)) void fn_0095f66e(X86 *RECOMP_CTX c) {
    {   /* 0095f66e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95f66eu; recomp_jump(c, 0x95f670u); return;
}
__attribute__((noinline)) void fn_0095f670(X86 *RECOMP_CTX c) {
    wr32(0xb5429cu, (uint32_t)(c->r[0]));  /* 0095f670 MOV dword ptr [0xb5429c],EAX */
    {   /* 0095f675 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f676 RET */
}
__attribute__((noinline)) void fn_0095f677(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9981dfu;  /* 0095f677 MOV EAX,0x9981df */
    {   /* 0095f67c CALL 0x9655b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f681u);
        recomp_call(c, 0x9655b0u);
    }
    c->eip = 0x95f67cu; recomp_jump(c, 0x95f681u); return;
}
__attribute__((noinline)) void fn_0095f681(X86 *RECOMP_CTX c) {
    {   /* 0095f681 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f682 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f683 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f684 MOV ESI,ECX */
    {   /* 0095f686 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0095f687 MOV dword ptr [EBP + -0x14],ESI */
    wr32(c->r[6], (uint32_t)(0xa60888u));  /* 0095f68a MOV dword ptr [ESI],0xa60888 */
    {   /* 0095f690 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xfffffff0u);  /* 0095f692 LEA ECX,dword ptr [EBP + -0x10] */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 0095f695 MOV dword ptr [EBP + -0x4],0x1 */
    {   /* 0095f69c CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f6a1u);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95f69cu; recomp_jump(c, 0x95f6a1u); return;
}
__attribute__((noinline)) void fn_0095f6a1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 0095f6a1 MOV EDI,dword ptr [ESI + 0xc] */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x2u));  /* 0095f6a4 MOV byte ptr [EBP + -0x4],0x2 */
    c->eip = 0x95f6a8u; recomp_jump(c, 0x95f6c6u); return;  /* 0095f6a8 JMP 0x95f6c6 */
}
__attribute__((noinline)) void fn_0095f6aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0095f6aa MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0095f6ad DEC EDI */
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
    c->r[1] = rd32((c->r[0] + c->r[7] * 4u));  /* 0095f6ae MOV ECX,dword ptr [EAX + EDI*0x4] */
    {   /* 0095f6b1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f6b3u; recomp_jump(c, 0x95f6c6u); return; }  /* 0095f6b3 JE 0x95f6c6 */
    c->eip = 0x95f6b3u; recomp_jump(c, 0x95f6b5u); return;
}
__attribute__((noinline)) void fn_0095f6b5(X86 *RECOMP_CTX c) {
    {   /* 0095f6b5 CALL 0x93e860 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f6bau);
        recomp_call(c, 0x93e860u);
    }
    c->eip = 0x95f6b5u; recomp_jump(c, 0x95f6bau); return;
}
__attribute__((noinline)) void fn_0095f6ba(X86 *RECOMP_CTX c) {
    {   /* 0095f6ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f6bcu; recomp_jump(c, 0x95f6c6u); return; }  /* 0095f6bc JE 0x95f6c6 */
    c->eip = 0x95f6bcu; recomp_jump(c, 0x95f6beu); return;
}
__attribute__((noinline)) void fn_0095f6be(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0095f6be MOV EDX,dword ptr [EAX] */
    {   /* 0095f6c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0095f6c2 MOV ECX,EAX */
    {   /* 0095f6c4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x95f6c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95f6c4u; recomp_jump(c, 0x95f6c6u); return;
}
__attribute__((noinline)) void fn_0095f6c6(X86 *RECOMP_CTX c) {
    {   /* 0095f6c6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x95f6c8u; recomp_jump(c, 0x95f6aau); return; }  /* 0095f6c8 JA 0x95f6aa */
    c->eip = 0x95f6c8u; recomp_jump(c, 0x95f6cau); return;
}
__attribute__((noinline)) void fn_0095f6ca(X86 *RECOMP_CTX c) {
    {   /* 0095f6ca PUSH dword ptr [ESI + 0x8] */
        uint32_t v_ = rd32((c->r[6] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f6cd CALL 0x9600b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f6d2u);
        recomp_call(c, 0x9600b9u);
    }
    c->eip = 0x95f6cdu; recomp_jump(c, 0x95f6d2u); return;
}
__attribute__((noinline)) void fn_0095f6d2(X86 *RECOMP_CTX c) {
    {   /* 0095f6d2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[1] = (c->r[5] + 0xfffffff0u);  /* 0095f6d3 LEA ECX,dword ptr [EBP + -0x10] */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0095f6d6 MOV byte ptr [EBP + -0x4],0x1 */
    {   /* 0095f6da CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f6dfu);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95f6dau; recomp_jump(c, 0x95f6dfu); return;
}
__attribute__((noinline)) void fn_0095f6df(X86 *RECOMP_CTX c) {
    {   /* 0095f6df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f6e1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x18u);  /* 0095f6e3 LEA ECX,dword ptr [ESI + 0x18] */
    {   /* 0095f6e6 CALL 0x412d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f6ebu);
        recomp_call(c, 0x412d60u);
    }
    c->eip = 0x95f6e6u; recomp_jump(c, 0x95f6ebu); return;
}
__attribute__((noinline)) void fn_0095f6eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0095f6eb MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->r[6], (uint32_t)(0xa601c4u));  /* 0095f6ee MOV dword ptr [ESI],0xa601c4 */
    {   /* 0095f6f4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095f6f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095f6f6 MOV dword ptr FS:[0x0],ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0095f6fd LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f6fe RET */
}
__attribute__((noinline)) void fn_0095f6ff(X86 *RECOMP_CTX c) {
    {   /* 0095f6ff PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f700 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f701 MOV ESI,ECX */
    {   /* 0095f703 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f705 CMP dword ptr [ESI + 0x50],EBX */
        uint32_t ad_ = (c->r[6] + 0x50u);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x95f708u; recomp_jump(c, 0x95f721u); return; }  /* 0095f708 JBE 0x95f721 */
    c->eip = 0x95f708u; recomp_jump(c, 0x95f70au); return;
}
__attribute__((noinline)) void fn_0095f70a(X86 *RECOMP_CTX c) {
    {   /* 0095f70a CMP dword ptr [ESI + 0x54],0x10 */
        uint32_t ad_ = (c->r[6] + 0x54u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95f70eu; recomp_jump(c, 0x95f715u); return; }  /* 0095f70e JB 0x95f715 */
    c->eip = 0x95f70eu; recomp_jump(c, 0x95f710u); return;
}
__attribute__((noinline)) void fn_0095f710(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0095f710 MOV EAX,dword ptr [ESI + 0x40] */
    c->eip = 0x95f713u; recomp_jump(c, 0x95f718u); return;  /* 0095f713 JMP 0x95f718 */
}
__attribute__((noinline)) void fn_0095f715(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x40u);  /* 0095f715 LEA EAX,dword ptr [ESI + 0x40] */
    c->eip = 0x95f715u; recomp_jump(c, 0x95f718u); return;
}
__attribute__((noinline)) void fn_0095f718(X86 *RECOMP_CTX c) {
    {   /* 0095f718 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f719 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f71a CALL 0x96631b */
        c->r[4] -= 4; wr32(c->r[4], 0x95f71fu);
        recomp_call(c, 0x96631bu);
    }
    c->eip = 0x95f71au; recomp_jump(c, 0x95f71fu); return;
}
__attribute__((noinline)) void fn_0095f71f(X86 *RECOMP_CTX c) {
    {   /* 0095f71f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095f720 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x95f720u; recomp_jump(c, 0x95f721u); return;
}
__attribute__((noinline)) void fn_0095f721(X86 *RECOMP_CTX c) {
    {   /* 0095f721 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f722 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x58u);  /* 0095f724 LEA ECX,dword ptr [ESI + 0x58] */
    {   /* 0095f727 CALL 0x412d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f72cu);
        recomp_call(c, 0x412d60u);
    }
    c->eip = 0x95f727u; recomp_jump(c, 0x95f72cu); return;
}
__attribute__((noinline)) void fn_0095f72c(X86 *RECOMP_CTX c) {
    {   /* 0095f72c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f72d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x3cu);  /* 0095f72f LEA ECX,dword ptr [ESI + 0x3c] */
    {   /* 0095f732 CALL 0x412d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f737u);
        recomp_call(c, 0x412d60u);
    }
    c->eip = 0x95f732u; recomp_jump(c, 0x95f737u); return;
}
__attribute__((noinline)) void fn_0095f737(X86 *RECOMP_CTX c) {
    {   /* 0095f737 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f738 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x20u);  /* 0095f73a LEA ECX,dword ptr [ESI + 0x20] */
    {   /* 0095f73d CALL 0x412d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f742u);
        recomp_call(c, 0x412d60u);
    }
    c->eip = 0x95f73du; recomp_jump(c, 0x95f742u); return;
}
__attribute__((noinline)) void fn_0095f742(X86 *RECOMP_CTX c) {
    {   /* 0095f742 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f743 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0095f745 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0095f748 CALL 0x412d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f74du);
        recomp_call(c, 0x412d60u);
    }
    c->eip = 0x95f748u; recomp_jump(c, 0x95f74du); return;
}
__attribute__((noinline)) void fn_0095f74d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095f74d MOV ECX,ESI */
    {   /* 0095f74f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095f750 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x95f751u; recomp_jump(c, 0x95f539u); return;  /* 0095f751 JMP 0x95f539 */
}
__attribute__((noinline)) void fn_0095f756(X86 *RECOMP_CTX c) {
    {   /* 0095f756 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f757 MOV ESI,ECX */
    {   /* 0095f759 CALL 0x95f677 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f75eu);
        recomp_call(c, 0x95f677u);
    }
    c->eip = 0x95f759u; recomp_jump(c, 0x95f75eu); return;
}
__attribute__((noinline)) void fn_0095f75e(X86 *RECOMP_CTX c) {
    {   /* 0095f75e TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f763u; recomp_jump(c, 0x95f76cu); return; }  /* 0095f763 JE 0x95f76c */
    c->eip = 0x95f763u; recomp_jump(c, 0x95f765u); return;
}
__attribute__((noinline)) void fn_0095f765(X86 *RECOMP_CTX c) {
    {   /* 0095f765 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f766 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f76bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95f766u; recomp_jump(c, 0x95f76bu); return;
}
__attribute__((noinline)) void fn_0095f76b(X86 *RECOMP_CTX c) {
    {   /* 0095f76b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x95f76bu; recomp_jump(c, 0x95f76cu); return;
}
__attribute__((noinline)) void fn_0095f76c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095f76c MOV EAX,ESI */
    {   /* 0095f76e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095f76f RET 0x4 */
}
__attribute__((noinline)) void fn_0095f772(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9981f1u;  /* 0095f772 MOV EAX,0x9981f1 */
    {   /* 0095f777 CALL 0x9655b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f77cu);
        recomp_call(c, 0x9655b0u);
    }
    c->eip = 0x95f777u; recomp_jump(c, 0x95f77cu); return;
}
__attribute__((noinline)) void fn_0095f77c(X86 *RECOMP_CTX c) {
    {   /* 0095f77c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f77d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f77e MOV ESI,ECX */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[6]));  /* 0095f780 MOV dword ptr [EBP + -0x10],ESI */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x1u));  /* 0095f783 MOV dword ptr [ESI + 0x4],0x1 */
    {   /* 0095f78a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0095f78c MOV dword ptr [EBP + -0x4],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0095f78f MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0095f792 MOV dword ptr [ESI + 0xc],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0095f795 MOV dword ptr [ESI + 0x10],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x8u))) & 0xffu);  /* 0095f798 MOV AL,byte ptr [EBP + 0x8] */
    {   /* 0095f79b PUSH 0x9f23b4 */
        uint32_t v_ = 0x9f23b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x18u);  /* 0095f7a0 LEA ECX,dword ptr [ESI + 0x18] */
    wr32(c->r[6], (uint32_t)(0xa60888u));  /* 0095f7a3 MOV dword ptr [ESI],0xa60888 */
    wr8((c->r[6] + 0x14u), (uint8_t)((uint8_t)c->r[0]));  /* 0095f7a9 MOV byte ptr [ESI + 0x14],AL */
    {   /* 0095f7ac CALL 0x414050 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f7b1u);
        recomp_call(c, 0x414050u);
    }
    c->eip = 0x95f7acu; recomp_jump(c, 0x95f7b1u); return;
}
__attribute__((noinline)) void fn_0095f7b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0095f7b1 MOV ECX,dword ptr [EBP + -0xc] */
    c->r[0] = c->r[6];  /* 0095f7b4 MOV EAX,ESI */
    {   /* 0095f7b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095f7b7 MOV dword ptr FS:[0x0],ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0095f7be LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095f7bf RET 0x4 */
}
__attribute__((noinline)) void fn_0095f7c2(X86 *RECOMP_CTX c) {
    c->r[0] = 0x99822fu;  /* 0095f7c2 MOV EAX,0x99822f */
    {   /* 0095f7c7 CALL 0x9655b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f7ccu);
        recomp_call(c, 0x9655b0u);
    }
    c->eip = 0x95f7c7u; recomp_jump(c, 0x95f7ccu); return;
}
__attribute__((noinline)) void fn_0095f7cc(X86 *RECOMP_CTX c) {
    {   /* 0095f7cc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f7cd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f7ce PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f7cf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f7d0 MOV ESI,ECX */
    {   /* 0095f7d2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f7d4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[6]));  /* 0095f7d5 MOV dword ptr [EBP + -0x10],ESI */
    {   /* 0095f7d8 CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f7ddu);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95f7d8u; recomp_jump(c, 0x95f7ddu); return;
}
__attribute__((noinline)) void fn_0095f7dd(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0095f7dd LEA ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0095f7e0 MOV dword ptr [EBP + -0x4],EBX */
    {   /* 0095f7e3 CALL 0x8525a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f7e8u);
        recomp_call(c, 0x8525a0u);
    }
    c->eip = 0x95f7e3u; recomp_jump(c, 0x95f7e8u); return;
}
__attribute__((noinline)) void fn_0095f7e8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x20u);  /* 0095f7e8 LEA ECX,dword ptr [ESI + 0x20] */
    {   /* 0095f7eb CALL 0x8525a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f7f0u);
        recomp_call(c, 0x8525a0u);
    }
    c->eip = 0x95f7ebu; recomp_jump(c, 0x95f7f0u); return;
}
__attribute__((noinline)) void fn_0095f7f0(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x3cu);  /* 0095f7f0 LEA EDI,dword ptr [ESI + 0x3c] */
    c->r[1] = c->r[7];  /* 0095f7f3 MOV ECX,EDI */
    {   /* 0095f7f5 CALL 0x8525a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f7fau);
        recomp_call(c, 0x8525a0u);
    }
    c->eip = 0x95f7f5u; recomp_jump(c, 0x95f7fau); return;
}
__attribute__((noinline)) void fn_0095f7fa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x58u);  /* 0095f7fa LEA ECX,dword ptr [ESI + 0x58] */
    {   /* 0095f7fd CALL 0x8525a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f802u);
        recomp_call(c, 0x8525a0u);
    }
    c->eip = 0x95f7fdu; recomp_jump(c, 0x95f802u); return;
}
__attribute__((noinline)) void fn_0095f802(X86 *RECOMP_CTX c) {
    {   /* 0095f802 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f803 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x4u));  /* 0095f804 MOV byte ptr [EBP + -0x4],0x4 */
    {   /* 0095f808 CALL 0x96631b */
        c->r[4] -= 4; wr32(c->r[4], 0x95f80du);
        recomp_call(c, 0x96631bu);
    }
    c->eip = 0x95f808u; recomp_jump(c, 0x95f80du); return;
}
__attribute__((noinline)) void fn_0095f80d(X86 *RECOMP_CTX c) {
    {   /* 0095f80d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095f80e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095f80f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0095f810 MOV ECX,EDI */
    {   /* 0095f812 CALL 0x413fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f817u);
        recomp_call(c, 0x413fa0u);
    }
    c->eip = 0x95f812u; recomp_jump(c, 0x95f817u); return;
}
__attribute__((noinline)) void fn_0095f817(X86 *RECOMP_CTX c) {
    {   /* 0095f817 CMP dword ptr [EBP + 0x8],EBX */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x95f81au; recomp_jump(c, 0x95f82bu); return; }  /* 0095f81a JE 0x95f82b */
    c->eip = 0x95f81au; recomp_jump(c, 0x95f81cu); return;
}
__attribute__((noinline)) void fn_0095f81c(X86 *RECOMP_CTX c) {
    {   /* 0095f81c PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f81f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f820 CALL 0x96631b */
        c->r[4] -= 4; wr32(c->r[4], 0x95f825u);
        recomp_call(c, 0x96631bu);
    }
    c->eip = 0x95f820u; recomp_jump(c, 0x95f825u); return;
}
__attribute__((noinline)) void fn_0095f825(X86 *RECOMP_CTX c) {
    {   /* 0095f825 CMP EAX,EBX */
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
    {   /* 0095f827 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095f828 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x95f829u; recomp_jump(c, 0x95f830u); return; }  /* 0095f829 JNE 0x95f830 */
    c->eip = 0x95f829u; recomp_jump(c, 0x95f82bu); return;
}
__attribute__((noinline)) void fn_0095f82b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9f23b4u;  /* 0095f82b MOV EAX,0x9f23b4 */
    c->eip = 0x95f82bu; recomp_jump(c, 0x95f830u); return;
}
__attribute__((noinline)) void fn_0095f830(X86 *RECOMP_CTX c) {
    {   /* 0095f830 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x58u);  /* 0095f831 LEA ECX,dword ptr [ESI + 0x58] */
    {   /* 0095f834 CALL 0x413fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f839u);
        recomp_call(c, 0x413fa0u);
    }
    c->eip = 0x95f834u; recomp_jump(c, 0x95f839u); return;
}
__attribute__((noinline)) void fn_0095f839(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0095f839 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0095f83c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0095f83d MOV EAX,ESI */
    {   /* 0095f83f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0095f840 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095f841 MOV dword ptr FS:[0x0],ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0095f848 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0095f849 RET 0x4 */
}
__attribute__((noinline)) void fn_0095f84c(X86 *RECOMP_CTX c) {
    c->r[0] = 0x99824bu;  /* 0095f84c MOV EAX,0x99824b */
    {   /* 0095f851 CALL 0x9655b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f856u);
        recomp_call(c, 0x9655b0u);
    }
    c->eip = 0x95f851u; recomp_jump(c, 0x95f856u); return;
}
__attribute__((noinline)) void fn_0095f856(X86 *RECOMP_CTX c) {
    {   /* 0095f856 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f857 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xb542a0u);  /* 0095f858 MOV EAX,dword ptr [0xb542a0] */
    {   /* 0095f85d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f85f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0095f860 MOV ESI,EAX */
    if (!c->eflags_zf) { c->eip = 0x95f862u; recomp_jump(c, 0x95f8dfu); return; }  /* 0095f862 JNE 0x95f8df */
    c->eip = 0x95f862u; recomp_jump(c, 0x95f864u); return;
}
__attribute__((noinline)) void fn_0095f864(X86 *RECOMP_CTX c) {
    {   /* 0095f864 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xfffffff0u);  /* 0095f865 LEA ECX,dword ptr [EBP + -0x10] */
    {   /* 0095f868 CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f86du);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95f868u; recomp_jump(c, 0x95f86du); return;
}
__attribute__((noinline)) void fn_0095f86d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb542a0u);  /* 0095f86d MOV EAX,dword ptr [0xb542a0] */
    {   /* 0095f872 AND dword ptr [EBP + -0x4],ESI */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & c->r[6]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095f875 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0095f877 MOV ESI,EAX */
    if (!c->eflags_zf) { c->eip = 0x95f879u; recomp_jump(c, 0x95f8d3u); return; }  /* 0095f879 JNE 0x95f8d3 */
    c->eip = 0x95f879u; recomp_jump(c, 0x95f87bu); return;
}
__attribute__((noinline)) void fn_0095f87b(X86 *RECOMP_CTX c) {
    {   /* 0095f87b PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f87d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f882u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95f87du; recomp_jump(c, 0x95f882u); return;
}
__attribute__((noinline)) void fn_0095f882(X86 *RECOMP_CTX c) {
    {   /* 0095f882 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[1] = c->r[0];  /* 0095f883 MOV ECX,EAX */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0095f885 MOV dword ptr [EBP + -0x14],ECX */
    {   /* 0095f888 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0095f88a MOV byte ptr [EBP + -0x4],0x1 */
    if (c->eflags_zf) { c->eip = 0x95f88eu; recomp_jump(c, 0x95f89au); return; }  /* 0095f88e JE 0x95f89a */
    c->eip = 0x95f88eu; recomp_jump(c, 0x95f890u); return;
}
__attribute__((noinline)) void fn_0095f890(X86 *RECOMP_CTX c) {
    {   /* 0095f890 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f891 CALL 0x95f772 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f896u);
        recomp_call(c, 0x95f772u);
    }
    c->eip = 0x95f891u; recomp_jump(c, 0x95f896u); return;
}
__attribute__((noinline)) void fn_0095f896(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0095f896 MOV ESI,EAX */
    c->eip = 0x95f898u; recomp_jump(c, 0x95f89cu); return;  /* 0095f898 JMP 0x95f89c */
}
__attribute__((noinline)) void fn_0095f89a(X86 *RECOMP_CTX c) {
    {   /* 0095f89a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95f89au; recomp_jump(c, 0x95f89cu); return;
}
__attribute__((noinline)) void fn_0095f89c(X86 *RECOMP_CTX c) {
    {   /* 0095f89c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x0u));  /* 0095f89d MOV byte ptr [EBP + -0x4],0x0 */
    {   /* 0095f8a1 CALL 0x95f5a1 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f8a6u);
        recomp_call(c, 0x95f5a1u);
    }
    c->eip = 0x95f8a1u; recomp_jump(c, 0x95f8a6u); return;
}
__attribute__((noinline)) void fn_0095f8a6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x18u);  /* 0095f8a6 LEA ECX,dword ptr [ESI + 0x18] */
    wr32((c->r[6] + 0x10u), (uint32_t)(0x3fu));  /* 0095f8a9 MOV dword ptr [ESI + 0x10],0x3f */
    wr32(c->r[4], (uint32_t)(0xa1de04u));  /* 0095f8b0 MOV dword ptr [ESP],0xa1de04 */
    {   /* 0095f8b7 CALL 0x413fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f8bcu);
        recomp_call(c, 0x413fa0u);
    }
    c->eip = 0x95f8b7u; recomp_jump(c, 0x95f8bcu); return;
}
__attribute__((noinline)) void fn_0095f8bc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0095f8bc MOV ECX,ESI */
    wr32(0xb542a4u, (uint32_t)(c->r[6]));  /* 0095f8be MOV dword ptr [0xb542a4],ESI */
    {   /* 0095f8c4 CALL 0x93e830 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f8c9u);
        recomp_call(c, 0x93e830u);
    }
    c->eip = 0x95f8c4u; recomp_jump(c, 0x95f8c9u); return;
}
__attribute__((noinline)) void fn_0095f8c9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb542a4u);  /* 0095f8c9 MOV EAX,dword ptr [0xb542a4] */
    wr32(0xb542acu, (uint32_t)(c->r[0]));  /* 0095f8ce MOV dword ptr [0xb542ac],EAX */
    c->eip = 0x95f8ceu; recomp_jump(c, 0x95f8d3u); return;
}
__attribute__((noinline)) void fn_0095f8d3(X86 *RECOMP_CTX c) {
    {   /* 0095f8d3 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[5] + 0xfffffff0u);  /* 0095f8d7 LEA ECX,dword ptr [EBP + -0x10] */
    {   /* 0095f8da CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f8dfu);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95f8dau; recomp_jump(c, 0x95f8dfu); return;
}
__attribute__((noinline)) void fn_0095f8df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0095f8df MOV ECX,dword ptr [EBP + -0xc] */
    c->r[0] = c->r[6];  /* 0095f8e2 MOV EAX,ESI */
    {   /* 0095f8e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095f8e5 MOV dword ptr FS:[0x0],ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0095f8ec LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f8ed RET */
}
__attribute__((noinline)) void fn_0095f8ee(X86 *RECOMP_CTX c) {
    {   /* 0095f8ee PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f8ef MOV ESI,ECX */
    {   /* 0095f8f1 CALL 0x95f84c */
        c->r[4] -= 4; wr32(c->r[4], 0x95f8f6u);
        recomp_call(c, 0x95f84cu);
    }
    c->eip = 0x95f8f1u; recomp_jump(c, 0x95f8f6u); return;
}
__attribute__((noinline)) void fn_0095f8f6(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0095f8f6 MOV dword ptr [ESI],EAX */
    c->r[1] = rd32(0xb542a0u);  /* 0095f8f8 MOV ECX,dword ptr [0xb542a0] */
    {   /* 0095f8fe CALL 0x93e830 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f903u);
        recomp_call(c, 0x93e830u);
    }
    c->eip = 0x95f8feu; recomp_jump(c, 0x95f903u); return;
}
__attribute__((noinline)) void fn_0095f903(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0095f903 MOV EAX,ESI */
    {   /* 0095f905 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f906 RET */
}
__attribute__((noinline)) void fn_0095f929(X86 *RECOMP_CTX c) {
    {   /* 0095f929 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0095f92a MOV EBP,ESP */
    {   /* 0095f92c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095f92d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095f92e MOV ESI,ECX */
    {   /* 0095f930 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xfffffffcu);  /* 0095f932 LEA ECX,dword ptr [EBP + -0x4] */
    {   /* 0095f935 CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f93au);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x95f935u; recomp_jump(c, 0x95f93au); return;
}
__attribute__((noinline)) void fn_0095f93a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(0x1u));  /* 0095f93a MOV dword ptr [ESI + 0x4],0x1 */
    c->eip = 0x95f93au; recomp_jump(c, 0x95f941u); return;
}
__attribute__((noinline)) void fn_0095f941(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095f941 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[0] * 4u + 0xb542d4u));  /* 0095f944 MOV EAX,dword ptr [EAX*0x4 + 0xb542d4] */
    {   /* 0095f94b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95f94du; recomp_jump(c, 0x95f95cu); return; }  /* 0095f94d JE 0x95f95c */
    c->eip = 0x95f94du; recomp_jump(c, 0x95f94fu); return;
}
__attribute__((noinline)) void fn_0095f94f(X86 *RECOMP_CTX c) {
    {   /* 0095f94f CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x95f951u; recomp_jump(c, 0x95f95cu); return; }  /* 0095f951 JE 0x95f95c */
    c->eip = 0x95f951u; recomp_jump(c, 0x95f953u); return;
}
__attribute__((noinline)) void fn_0095f953(X86 *RECOMP_CTX c) {
    {   /* 0095f953 INC dword ptr [ESI + 0x4] */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    {   /* 0095f956 CMP dword ptr [ESI + 0x4],0x8 */
        uint32_t ad_ = (c->r[6] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x95f95au; recomp_jump(c, 0x95f941u); return; }  /* 0095f95a JB 0x95f941 */
    c->eip = 0x95f95au; recomp_jump(c, 0x95f95cu); return;
}
__attribute__((noinline)) void fn_0095f95c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095f95c MOV EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] * 4u + 0xb542d4u), (uint32_t)(c->r[6]));  /* 0095f95f MOV dword ptr [EAX*0x4 + 0xb542d4],ESI */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0095f966 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0095f969 INC byte ptr [ESI + 0xb542fc] */
        uint32_t ad_ = (c->r[6] + 0xb542fcu);
        uint32_t a_ = rd8(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[5] + 0xfffffffcu);  /* 0095f96f LEA ECX,dword ptr [EBP + -0x4] */
    {   /* 0095f972 CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x95f977u);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x95f972u; recomp_jump(c, 0x95f977u); return;
}
__attribute__((noinline)) void fn_0095f977(X86 *RECOMP_CTX c) {
    {   /* 0095f977 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0095f978 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095f979 RET */
}
__attribute__((noinline)) void fn_0095fa23(X86 *RECOMP_CTX c) {
    c->r[0] = 0x998270u;  /* 0095fa23 MOV EAX,0x998270 */
    {   /* 0095fa28 CALL 0x9655b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fa2du);
        recomp_call(c, 0x9655b0u);
    }
    c->eip = 0x95fa28u; recomp_jump(c, 0x95fa2du); return;
}
__attribute__((noinline)) void fn_0095fa2d(X86 *RECOMP_CTX c) {
    {   /* 0095fa2d SUB ESP,0x88 */
        uint32_t a_ = c->r[4], b_ = 0x88u;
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0095fa33 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0095fa36 AND EAX,0x17 */
        uint32_t r_ = (c->r[0] & 0x17u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0095fa39 MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 0095fa3c MOV ECX,dword ptr [ECX + 0xc] */
    {   /* 0095fa3f AND ECX,EAX */
        uint32_t r_ = (c->r[1] & c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fa41u; recomp_jump(c, 0x95fadbu); return; }  /* 0095fa41 JE 0x95fadb */
    c->eip = 0x95fa41u; recomp_jump(c, 0x95fa47u); return;
}
__attribute__((noinline)) void fn_0095fa47(X86 *RECOMP_CTX c) {
    {   /* 0095fa47 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095fa49 CMP byte ptr [EBP + 0xc],BL */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x95fa4cu; recomp_jump(c, 0x95fa55u); return; }  /* 0095fa4c JE 0x95fa55 */
    c->eip = 0x95fa4cu; recomp_jump(c, 0x95fa4eu); return;
}
__attribute__((noinline)) void fn_0095fa4e(X86 *RECOMP_CTX c) {
    {   /* 0095fa4e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fa4f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x95fa50u; recomp_jump(c, 0x95fad6u); return;  /* 0095fa50 JMP 0x95fad6 */
}
__attribute__((noinline)) void fn_0095fa55(X86 *RECOMP_CTX c) {
    {   /* 0095fa55 TEST CL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fa58u; recomp_jump(c, 0x95fa87u); return; }  /* 0095fa58 JE 0x95fa87 */
    c->eip = 0x95fa58u; recomp_jump(c, 0x95fa5au); return;
}
__attribute__((noinline)) void fn_0095fa5a(X86 *RECOMP_CTX c) {
    {   /* 0095fa5a PUSH 0xa608d4 */
        uint32_t v_ = 0xa608d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffb0u);  /* 0095fa5f LEA ECX,dword ptr [EBP + -0x50] */
    {   /* 0095fa62 CALL 0x414050 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fa67u);
        recomp_call(c, 0x414050u);
    }
    c->eip = 0x95fa62u; recomp_jump(c, 0x95fa67u); return;
}
__attribute__((noinline)) void fn_0095fa67(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0095fa67 MOV dword ptr [EBP + -0x4],EBX */
    c->eip = 0x95fa67u; recomp_jump(c, 0x95fa6au); return;
}
__attribute__((noinline)) void fn_0095fa6a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffb0u);  /* 0095fa6a LEA EAX,dword ptr [EBP + -0x50] */
    {   /* 0095fa6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffccu);  /* 0095fa6e LEA ECX,dword ptr [EBP + -0x34] */
    {   /* 0095fa71 CALL 0x9395f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fa76u);
        recomp_call(c, 0x9395f0u);
    }
    c->eip = 0x95fa71u; recomp_jump(c, 0x95fa76u); return;
}
__attribute__((noinline)) void fn_0095fa76(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffccu), (uint32_t)(0xa6089cu));  /* 0095fa76 MOV dword ptr [EBP + -0x34],0xa6089c */
    {   /* 0095fa7d PUSH 0xa9ffac */
        uint32_t v_ = 0xa9ffacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffccu);  /* 0095fa82 LEA EAX,dword ptr [EBP + -0x34] */
    c->eip = 0x95fa85u; recomp_jump(c, 0x95fad5u); return;  /* 0095fa85 JMP 0x95fad5 */
}
__attribute__((noinline)) void fn_0095fa87(X86 *RECOMP_CTX c) {
    {   /* 0095fa87 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fa89 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0095fa8a TEST BL,CL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fa8cu; recomp_jump(c, 0x95faa4u); return; }  /* 0095fa8c JE 0x95faa4 */
    c->eip = 0x95fa8cu; recomp_jump(c, 0x95fa8eu); return;
}
__attribute__((noinline)) void fn_0095fa8e(X86 *RECOMP_CTX c) {
    {   /* 0095fa8e PUSH 0xa608bc */
        uint32_t v_ = 0xa608bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffb0u);  /* 0095fa93 LEA ECX,dword ptr [EBP + -0x50] */
    {   /* 0095fa96 CALL 0x414050 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fa9bu);
        recomp_call(c, 0x414050u);
    }
    c->eip = 0x95fa96u; recomp_jump(c, 0x95fa9bu); return;
}
__attribute__((noinline)) void fn_0095fa9b(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x1u));  /* 0095fa9b MOV dword ptr [EBP + -0x4],0x1 */
    c->eip = 0x95faa2u; recomp_jump(c, 0x95fa6au); return;  /* 0095faa2 JMP 0x95fa6a */
}
__attribute__((noinline)) void fn_0095faa4(X86 *RECOMP_CTX c) {
    {   /* 0095faa4 PUSH 0xa608a4 */
        uint32_t v_ = 0xa608a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffff6cu);  /* 0095faa9 LEA ECX,dword ptr [EBP + -0x94] */
    {   /* 0095faaf CALL 0x414050 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fab4u);
        recomp_call(c, 0x414050u);
    }
    c->eip = 0x95faafu; recomp_jump(c, 0x95fab4u); return;
}
__attribute__((noinline)) void fn_0095fab4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffff6cu);  /* 0095fab4 LEA EAX,dword ptr [EBP + -0x94] */
    {   /* 0095faba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffff88u);  /* 0095fabb LEA ECX,dword ptr [EBP + -0x78] */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0095fabe MOV dword ptr [EBP + -0x4],EBX */
    {   /* 0095fac1 CALL 0x9395f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fac6u);
        recomp_call(c, 0x9395f0u);
    }
    c->eip = 0x95fac1u; recomp_jump(c, 0x95fac6u); return;
}
__attribute__((noinline)) void fn_0095fac6(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffff88u), (uint32_t)(0xa6089cu));  /* 0095fac6 MOV dword ptr [EBP + -0x78],0xa6089c */
    {   /* 0095facd PUSH 0xa9ffac */
        uint32_t v_ = 0xa9ffacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffff88u);  /* 0095fad2 LEA EAX,dword ptr [EBP + -0x78] */
    c->eip = 0x95fad2u; recomp_jump(c, 0x95fad5u); return;
}
__attribute__((noinline)) void fn_0095fad5(X86 *RECOMP_CTX c) {
    {   /* 0095fad5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x95fad5u; recomp_jump(c, 0x95fad6u); return;
}
__attribute__((noinline)) void fn_0095fad6(X86 *RECOMP_CTX c) {
    {   /* 0095fad6 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x95fadbu);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x95fad6u; recomp_jump(c, 0x95fadbu); return;
}
__attribute__((noinline)) void fn_0095fadb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0095fadb MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0095fade MOV dword ptr FS:[0x0],ECX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0095fae5 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0095fae6 RET 0x8 */
}
__attribute__((noinline)) void fn_0095fb01(X86 *RECOMP_CTX c) {
    {   /* 0095fb01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fb02 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fb03 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095fb05 MOV ESI,ECX */
    {   /* 0095fb07 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fb0cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95fb07u; recomp_jump(c, 0x95fb0cu); return;
}
__attribute__((noinline)) void fn_0095fb0c(X86 *RECOMP_CTX c) {
    {   /* 0095fb0c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095fb0e CMP EAX,EDI */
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
    {   /* 0095fb10 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x95fb11u; recomp_jump(c, 0x95fb1cu); return; }  /* 0095fb11 JE 0x95fb1c */
    c->eip = 0x95fb11u; recomp_jump(c, 0x95fb13u); return;
}
__attribute__((noinline)) void fn_0095fb13(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0095fb13 MOV ECX,EAX */
    {   /* 0095fb15 CALL 0x95f8ee */
        c->r[4] -= 4; wr32(c->r[4], 0x95fb1au);
        recomp_call(c, 0x95f8eeu);
    }
    c->eip = 0x95fb15u; recomp_jump(c, 0x95fb1au); return;
}
__attribute__((noinline)) void fn_0095fb1a(X86 *RECOMP_CTX c) {
    c->eip = 0x95fb1au; recomp_jump(c, 0x95fb1eu); return;  /* 0095fb1a JMP 0x95fb1e */
}
__attribute__((noinline)) void fn_0095fb1c(X86 *RECOMP_CTX c) {
    {   /* 0095fb1c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95fb1cu; recomp_jump(c, 0x95fb1eu); return;
}
__attribute__((noinline)) void fn_0095fb1e(X86 *RECOMP_CTX c) {
    {   /* 0095fb1e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fb1f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0095fb20 MOV ECX,ESI */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 0095fb22 MOV dword ptr [ESI + 0x24],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 0095fb25 MOV dword ptr [ESI + 0xc],EDI */
    wr32((c->r[6] + 0x10u), (uint32_t)(0x201u));  /* 0095fb28 MOV dword ptr [ESI + 0x10],0x201 */
    wr32((c->r[6] + 0x14u), (uint32_t)(0x6u));  /* 0095fb2f MOV dword ptr [ESI + 0x14],0x6 */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[7]));  /* 0095fb36 MOV dword ptr [ESI + 0x18],EDI */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[7]));  /* 0095fb39 MOV dword ptr [ESI + 0x1c],EDI */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[7]));  /* 0095fb3c MOV dword ptr [ESI + 0x20],EDI */
    {   /* 0095fb3f CALL 0x95fa23 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fb44u);
        recomp_call(c, 0x95fa23u);
    }
    c->eip = 0x95fb3fu; recomp_jump(c, 0x95fb44u); return;
}
__attribute__((noinline)) void fn_0095fb44(X86 *RECOMP_CTX c) {
    {   /* 0095fb44 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095fb45 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fb46 RET */
}
__attribute__((noinline)) void fn_0095fb47(X86 *RECOMP_CTX c) {
    {   /* 0095fb47 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fb48 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095fb4a MOV ESI,ECX */
    {   /* 0095fb4c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fb51u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95fb4cu; recomp_jump(c, 0x95fb51u); return;
}
__attribute__((noinline)) void fn_0095fb51(X86 *RECOMP_CTX c) {
    {   /* 0095fb51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0095fb52 MOV dword ptr [ESI],EAX */
    {   /* 0095fb54 CALL 0x95ff94 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fb59u);
        recomp_call(c, 0x95ff94u);
    }
    c->eip = 0x95fb54u; recomp_jump(c, 0x95fb59u); return;
}
__attribute__((noinline)) void fn_0095fb59(X86 *RECOMP_CTX c) {
    {   /* 0095fb59 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095fb5a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = c->r[6];  /* 0095fb5b MOV EAX,ESI */
    {   /* 0095fb5d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fb5e RET */
}
__attribute__((noinline)) void fn_0095fb5f(X86 *RECOMP_CTX c) {
    {   /* 0095fb5f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0095fb60 MOV ESI,ECX */
    {   /* 0095fb62 PUSH dword ptr [ESI] */
        uint32_t v_ = rd32(c->r[6]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fb64 CALL 0x95ff9f */
        c->r[4] -= 4; wr32(c->r[4], 0x95fb69u);
        recomp_call(c, 0x95ff9fu);
    }
    c->eip = 0x95fb64u; recomp_jump(c, 0x95fb69u); return;
}
__attribute__((noinline)) void fn_0095fb69(X86 *RECOMP_CTX c) {
    {   /* 0095fb69 PUSH dword ptr [ESI] */
        uint32_t v_ = rd32(c->r[6]);
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fb6b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fb70u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x95fb6bu; recomp_jump(c, 0x95fb70u); return;
}
__attribute__((noinline)) void fn_0095fb70(X86 *RECOMP_CTX c) {
    {   /* 0095fb70 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095fb71 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095fb72 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fb73 RET */
}
__attribute__((noinline)) void fn_0095fb74(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb543a4u);  /* 0095fb74 MOV EDX,dword ptr [0xb543a4] */
    {   /* 0095fb7a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[1];  /* 0095fb7b MOV EAX,ECX */
    c->r[1] = rd32(0xb54368u);  /* 0095fb7d MOV ECX,dword ptr [0xb54368] */
    c->r[6] = 0xb54368u;  /* 0095fb83 MOV ESI,0xb54368 */
    wr32(0xb543a8u, (uint32_t)(c->r[6]));  /* 0095fb88 MOV dword ptr [0xb543a8],ESI */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0095fb8e MOV ECX,dword ptr [ECX + 0x4] */
    wr32((c->r[1] + 0xb54394u), (uint32_t)(c->r[2]));  /* 0095fb91 MOV dword ptr [ECX + 0xb54394],EDX */
    c->r[1] = rd32(0xb54368u);  /* 0095fb97 MOV ECX,dword ptr [0xb54368] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0095fb9d MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0095fba0 ADD EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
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
    {   /* 0095fba2 OR dword ptr [EDX + 0x10],0x2 */
        uint32_t ad_ = (c->r[2] + 0x10u);
        uint32_t r_ = (rd32(ad_) | 0x2u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095fba6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fba7 RET */
}
__attribute__((noinline)) void fn_0095fba8(X86 *RECOMP_CTX c) {
    {   /* 0095fba8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0095fba9 MOV EBP,ESP */
    {   /* 0095fbab SUB ESP,0x10 */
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
    {   /* 0095fbae PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0095fbaf MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 0095fbb2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95fbb4u; recomp_jump(c, 0x95fbc8u); return; }  /* 0095fbb4 JNE 0x95fbc8 */
    c->eip = 0x95fbb4u; recomp_jump(c, 0x95fbb6u); return;
}
__attribute__((noinline)) void fn_0095fbb6(X86 *RECOMP_CTX c) {
    {   /* 0095fbb6 CALL 0x9657d2 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fbbbu);
        recomp_call(c, 0x9657d2u);
    }
    c->eip = 0x95fbb6u; recomp_jump(c, 0x95fbbbu); return;
}
__attribute__((noinline)) void fn_0095fbbb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0095fbbb MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 0095fbbe MOV dword ptr [EBP + -0xc],EAX */
    {   /* 0095fbc1 CALL 0x9657b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fbc6u);
        recomp_call(c, 0x9657b9u);
    }
    c->eip = 0x95fbc1u; recomp_jump(c, 0x95fbc6u); return;
}
__attribute__((noinline)) void fn_0095fbc6(X86 *RECOMP_CTX c) {
    c->eip = 0x95fbc6u; recomp_jump(c, 0x95fbd0u); return;  /* 0095fbc6 JMP 0x95fbd0 */
}
__attribute__((noinline)) void fn_0095fbc8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0095fbc8 MOV EAX,dword ptr [ESI] */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 0095fbca MOV dword ptr [EBP + -0xc],EAX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095fbcd MOV EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x95fbcdu; recomp_jump(c, 0x95fbd0u); return;
}
__attribute__((noinline)) void fn_0095fbd0(X86 *RECOMP_CTX c) {
    {   /* 0095fbd0 CMP dword ptr [EBP + -0xc],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffff4u);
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
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[0]));  /* 0095fbd4 MOV dword ptr [EBP + -0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x95fbd7u; recomp_jump(c, 0x95fbf6u); return; }  /* 0095fbd7 JNE 0x95fbf6 */
    c->eip = 0x95fbd7u; recomp_jump(c, 0x95fbd9u); return;
}
__attribute__((noinline)) void fn_0095fbd9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0095fbd9 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0095fbdc CMP EAX,0x41 */
        uint32_t a_ = c->r[0], b_ = 0x41u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x95fbdfu; recomp_jump(c, 0x95fc8eu); return; }  /* 0095fbdf JL 0x95fc8e */
    c->eip = 0x95fbdfu; recomp_jump(c, 0x95fbe5u); return;
}
__attribute__((noinline)) void fn_0095fbe5(X86 *RECOMP_CTX c) {
    {   /* 0095fbe5 CMP EAX,0x5a */
        uint32_t a_ = c->r[0], b_ = 0x5au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x95fbe8u; recomp_jump(c, 0x95fc8eu); return; }  /* 0095fbe8 JG 0x95fc8e */
    c->eip = 0x95fbe8u; recomp_jump(c, 0x95fbeeu); return;
}
__attribute__((noinline)) void fn_0095fbee(X86 *RECOMP_CTX c) {
    {   /* 0095fbee ADD EAX,0x20 */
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
    c->eip = 0x95fbf1u; recomp_jump(c, 0x95fc8eu); return;  /* 0095fbf1 JMP 0x95fc8e */
}
__attribute__((noinline)) void fn_0095fbf6(X86 *RECOMP_CTX c) {
    {   /* 0095fbf6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0095fbf7 MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 0095fbfa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x100u;  /* 0095fbfb MOV EDI,0x100 */
    {   /* 0095fc00 CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95fc02u; recomp_jump(c, 0x95fc1eu); return; }  /* 0095fc02 JAE 0x95fc1e */
    c->eip = 0x95fc02u; recomp_jump(c, 0x95fc04u); return;
}
__attribute__((noinline)) void fn_0095fc04(X86 *RECOMP_CTX c) {
    {   /* 0095fc04 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95fc06u; recomp_jump(c, 0x95fc15u); return; }  /* 0095fc06 JNE 0x95fc15 */
    c->eip = 0x95fc06u; recomp_jump(c, 0x95fc08u); return;
}
__attribute__((noinline)) void fn_0095fc08(X86 *RECOMP_CTX c) {
    {   /* 0095fc08 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fc09 CALL 0x962df5 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fc0eu);
        recomp_call(c, 0x962df5u);
    }
    c->eip = 0x95fc09u; recomp_jump(c, 0x95fc0eu); return;
}
__attribute__((noinline)) void fn_0095fc0e(X86 *RECOMP_CTX c) {
    {   /* 0095fc0e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095fc10 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x95fc11u; recomp_jump(c, 0x95fc1eu); return; }  /* 0095fc11 JNE 0x95fc1e */
    c->eip = 0x95fc11u; recomp_jump(c, 0x95fc13u); return;
}
__attribute__((noinline)) void fn_0095fc13(X86 *RECOMP_CTX c) {
    c->eip = 0x95fc13u; recomp_jump(c, 0x95fc72u); return;  /* 0095fc13 JMP 0x95fc72 */
}
__attribute__((noinline)) void fn_0095fc15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0095fc15 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0095fc18 TEST byte ptr [EAX + EBX*0x2],0x1 */
        uint32_t r_ = (rd8((c->r[0] + c->r[3] * 2u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fc1cu; recomp_jump(c, 0x95fc72u); return; }  /* 0095fc1c JE 0x95fc72 */
    c->eip = 0x95fc1cu; recomp_jump(c, 0x95fc1eu); return;
}
__attribute__((noinline)) void fn_0095fc1e(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[3]));  /* 0095fc1e MOV dword ptr [EBP + -0x8],EBX */
    {   /* 0095fc21 SAR dword ptr [EBP + -0x8],0x8 */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
        wr32(ad_, (uint32_t)(sar32_f(c, rd32(ad_), 0x8u)));
    }
    {   /* 0095fc25 CALL 0x9673c3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fc2au);
        recomp_call(c, 0x9673c3u);
    }
    c->eip = 0x95fc25u; recomp_jump(c, 0x95fc2au); return;
}
__attribute__((noinline)) void fn_0095fc2a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0095fc2a MOV ECX,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0xfffffff8u))) & 0xffu);  /* 0095fc2c MOV AL,byte ptr [EBP + -0x8] */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0095fc2f MOVZX EDX,AL */
    {   /* 0095fc32 TEST byte ptr [ECX + EDX*0x2 + 0x1],0x80 */
        uint32_t r_ = (rd8((c->r[1] + c->r[2] * 2u + 0x1u)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fc37u; recomp_jump(c, 0x95fc48u); return; }  /* 0095fc37 JE 0x95fc48 */
    c->eip = 0x95fc37u; recomp_jump(c, 0x95fc39u); return;
}
__attribute__((noinline)) void fn_0095fc39(X86 *RECOMP_CTX c) {
    {   /* 0095fc39 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 0095fc3b MOV byte ptr [EBP + 0xc],AL */
    wr8((c->r[5] + 0xdu), (uint8_t)((uint8_t)c->r[3]));  /* 0095fc3e MOV byte ptr [EBP + 0xd],BL */
    wr8((c->r[5] + 0xeu), (uint8_t)(0x0u));  /* 0095fc41 MOV byte ptr [EBP + 0xe],0x0 */
    {   /* 0095fc45 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x95fc46u; recomp_jump(c, 0x95fc52u); return;  /* 0095fc46 JMP 0x95fc52 */
}
__attribute__((noinline)) void fn_0095fc48(X86 *RECOMP_CTX c) {
    {   /* 0095fc48 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[5] + 0xcu), (uint8_t)((uint8_t)c->r[3]));  /* 0095fc4a MOV byte ptr [EBP + 0xc],BL */
    wr8((c->r[5] + 0xdu), (uint8_t)(0x0u));  /* 0095fc4d MOV byte ptr [EBP + 0xd],0x0 */
    {   /* 0095fc51 INC EAX */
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
    c->eip = 0x95fc51u; recomp_jump(c, 0x95fc52u); return;
}
__attribute__((noinline)) void fn_0095fc52(X86 *RECOMP_CTX c) {
    {   /* 0095fc52 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fc54 PUSH dword ptr [EBP + -0x10] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff0u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xfffffffcu);  /* 0095fc57 LEA ECX,dword ptr [EBP + -0x4] */
    {   /* 0095fc5a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fc5c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fc5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xcu);  /* 0095fc5e LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 0095fc61 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fc62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fc63 PUSH dword ptr [EBP + -0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fc66 CALL 0x967007 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fc6bu);
        recomp_call(c, 0x967007u);
    }
    c->eip = 0x95fc66u; recomp_jump(c, 0x95fc6bu); return;
}
__attribute__((noinline)) void fn_0095fc6b(X86 *RECOMP_CTX c) {
    {   /* 0095fc6b ADD ESP,0x20 */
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
    {   /* 0095fc6e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95fc70u; recomp_jump(c, 0x95fc76u); return; }  /* 0095fc70 JNE 0x95fc76 */
    c->eip = 0x95fc70u; recomp_jump(c, 0x95fc72u); return;
}
__attribute__((noinline)) void fn_0095fc72(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0095fc72 MOV EAX,EBX */
    c->eip = 0x95fc74u; recomp_jump(c, 0x95fc8cu); return;  /* 0095fc74 JMP 0x95fc8c */
}
__attribute__((noinline)) void fn_0095fc76(X86 *RECOMP_CTX c) {
    {   /* 0095fc76 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x95fc79u; recomp_jump(c, 0x95fc81u); return; }  /* 0095fc79 JNE 0x95fc81 */
    c->eip = 0x95fc79u; recomp_jump(c, 0x95fc7bu); return;
}
__attribute__((noinline)) void fn_0095fc7b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[5] + 0xfffffffcu)));  /* 0095fc7b MOVZX EAX,byte ptr [EBP + -0x4] */
    c->eip = 0x95fc7fu; recomp_jump(c, 0x95fc8cu); return;  /* 0095fc7f JMP 0x95fc8c */
}
__attribute__((noinline)) void fn_0095fc81(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[5] + 0xfffffffdu)));  /* 0095fc81 MOVZX ECX,byte ptr [EBP + -0x3] */
    {   /* 0095fc85 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff00ffu) | (((rd8((c->r[5] + 0xfffffffcu))) & 0xffu) << 8);  /* 0095fc87 MOV AH,byte ptr [EBP + -0x4] */
    {   /* 0095fc8a OR EAX,ECX */
        uint32_t r_ = (c->r[0] | c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95fc8au; recomp_jump(c, 0x95fc8cu); return;
}
__attribute__((noinline)) void fn_0095fc8c(X86 *RECOMP_CTX c) {
    {   /* 0095fc8c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095fc8d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x95fc8du; recomp_jump(c, 0x95fc8eu); return;
}
__attribute__((noinline)) void fn_0095fc8e(X86 *RECOMP_CTX c) {
    {   /* 0095fc8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0095fc8f LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fc90 RET */
}
__attribute__((noinline)) void fn_0095fc91(X86 *RECOMP_CTX c) {
    {   /* 0095fc91 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fc93 PUSH 0xa609b8 */
        uint32_t v_ = 0xa609b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fc98 CALL 0x966478 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fc9du);
        recomp_call(c, 0x966478u);
    }
    c->eip = 0x95fc98u; recomp_jump(c, 0x95fc9du); return;
}
__attribute__((noinline)) void fn_0095fc9d(X86 *RECOMP_CTX c) {
    {   /* 0095fc9d CALL 0x965975 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fca2u);
        recomp_call(c, 0x965975u);
    }
    c->eip = 0x95fc9du; recomp_jump(c, 0x95fca2u); return;
}
__attribute__((noinline)) void fn_0095fca2(X86 *RECOMP_CTX c) {
    {   /* 0095fca2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fca3 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x95fca9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95fca3u; recomp_jump(c, 0x95fca9u); return;
}
__attribute__((noinline)) void fn_0095fca9(X86 *RECOMP_CTX c) {
    {   /* 0095fca9 CALL 0x96596f */
        c->r[4] -= 4; wr32(c->r[4], 0x95fcaeu);
        recomp_call(c, 0x96596fu);
    }
    c->eip = 0x95fca9u; recomp_jump(c, 0x95fcaeu); return;
}
__attribute__((noinline)) void fn_0095fcae(X86 *RECOMP_CTX c) {
    {   /* 0095fcae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fcb0u; recomp_jump(c, 0x95fccfu); return; }  /* 0095fcb0 JE 0x95fccf */
    c->eip = 0x95fcb0u; recomp_jump(c, 0x95fcb2u); return;
}
__attribute__((noinline)) void fn_0095fcb2(X86 *RECOMP_CTX c) {
    {   /* 0095fcb2 CALL 0x965975 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fcb7u);
        recomp_call(c, 0x965975u);
    }
    c->eip = 0x95fcb2u; recomp_jump(c, 0x95fcb7u); return;
}
__attribute__((noinline)) void fn_0095fcb7(X86 *RECOMP_CTX c) {
    {   /* 0095fcb7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fcb8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x95fcbeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95fcb8u; recomp_jump(c, 0x95fcbeu); return;
}
__attribute__((noinline)) void fn_0095fcbe(X86 *RECOMP_CTX c) {
    {   /* 0095fcbe PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fcc0 CALL 0x96593e */
        c->r[4] -= 4; wr32(c->r[4], 0x95fcc5u);
        recomp_call(c, 0x96593eu);
    }
    c->eip = 0x95fcc0u; recomp_jump(c, 0x95fcc5u); return;
}
__attribute__((noinline)) void fn_0095fcc5(X86 *RECOMP_CTX c) {
    {   /* 0095fcc5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(0x1u));  /* 0095fcc6 MOV dword ptr [EBP + -0x1c],0x1 */
    c->eip = 0x95fccdu; recomp_jump(c, 0x95fcd3u); return;  /* 0095fccd JMP 0x95fcd3 */
}
__attribute__((noinline)) void fn_0095fccf(X86 *RECOMP_CTX c) {
    {   /* 0095fccf AND dword ptr [EBP + -0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95fccfu; recomp_jump(c, 0x95fcd3u); return;
}
__attribute__((noinline)) void fn_0095fcd3(X86 *RECOMP_CTX c) {
    {   /* 0095fcd3 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095fcd7 CALL 0x9657d2 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fcdcu);
        recomp_call(c, 0x9657d2u);
    }
    c->eip = 0x95fcd7u; recomp_jump(c, 0x95fcdcu); return;
}
__attribute__((noinline)) void fn_0095fcdc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0095fcdc MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[0]));  /* 0095fcdf MOV dword ptr [EBP + -0x2c],EAX */
    {   /* 0095fce2 CALL 0x9657b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fce7u);
        recomp_call(c, 0x9657b9u);
    }
    c->eip = 0x95fce2u; recomp_jump(c, 0x95fce7u); return;
}
__attribute__((noinline)) void fn_0095fce7(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[0]));  /* 0095fce7 MOV dword ptr [EBP + -0x28],EAX */
    c->r[6] = 0x200u;  /* 0095fcea MOV ESI,0x200 */
    {   /* 0095fcef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fcf0 CALL 0x9600a7 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fcf5u);
        recomp_call(c, 0x9600a7u);
    }
    c->eip = 0x95fcf0u; recomp_jump(c, 0x95fcf5u); return;
}
__attribute__((noinline)) void fn_0095fcf5(X86 *RECOMP_CTX c) {
    {   /* 0095fcf5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[0]));  /* 0095fcf6 MOV dword ptr [EBP + -0x24],EAX */
    {   /* 0095fcf9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fcfbu; recomp_jump(c, 0x95fd18u); return; }  /* 0095fcfb JE 0x95fd18 */
    c->eip = 0x95fcfbu; recomp_jump(c, 0x95fcfdu); return;
}
__attribute__((noinline)) void fn_0095fcfd(X86 *RECOMP_CTX c) {
    {   /* 0095fcfd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fcfe CALL 0x9673c3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd03u);
        recomp_call(c, 0x9673c3u);
    }
    c->eip = 0x95fcfeu; recomp_jump(c, 0x95fd03u); return;
}
__attribute__((noinline)) void fn_0095fd03(X86 *RECOMP_CTX c) {
    {   /* 0095fd03 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fd04 PUSH dword ptr [EBP + -0x24] */
        uint32_t v_ = rd32((c->r[5] + 0xffffffdcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fd07 CALL 0x965270 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd0cu);
        recomp_call(c, 0x965270u);
    }
    c->eip = 0x95fd07u; recomp_jump(c, 0x95fd0cu); return;
}
__attribute__((noinline)) void fn_0095fd0c(X86 *RECOMP_CTX c) {
    {   /* 0095fd0c ADD ESP,0xc */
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
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(0x1u));  /* 0095fd0f MOV dword ptr [EBP + -0x20],0x1 */
    c->eip = 0x95fd16u; recomp_jump(c, 0x95fd24u); return;  /* 0095fd16 JMP 0x95fd24 */
}
__attribute__((noinline)) void fn_0095fd18(X86 *RECOMP_CTX c) {
    {   /* 0095fd18 CALL 0x9673c3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd1du);
        recomp_call(c, 0x9673c3u);
    }
    c->eip = 0x95fd18u; recomp_jump(c, 0x95fd1du); return;
}
__attribute__((noinline)) void fn_0095fd1d(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[0]));  /* 0095fd1d MOV dword ptr [EBP + -0x24],EAX */
    {   /* 0095fd20 AND dword ptr [EBP + -0x20],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe0u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95fd20u; recomp_jump(c, 0x95fd24u); return;
}
__attribute__((noinline)) void fn_0095fd24(X86 *RECOMP_CTX c) {
    {   /* 0095fd24 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095fd28 CALL 0x95fd3f */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd2du);
        recomp_call(c, 0x95fd3fu);
    }
    c->eip = 0x95fd28u; recomp_jump(c, 0x95fd2du); return;
}
__attribute__((noinline)) void fn_0095fd2d(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0xffffffd4u);  /* 0095fd2d LEA ESI,dword ptr [EBP + -0x2c] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0095fd30 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[7] = c->r[0];  /* 0095fd33 MOV EDI,EAX */
    movsd(c);  /* 0095fd35 MOVSD */
    movsd(c);  /* 0095fd36 MOVSD */
    movsd(c);  /* 0095fd37 MOVSD */
    movsd(c);  /* 0095fd38 MOVSD */
    {   /* 0095fd39 CALL 0x9664b3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd3eu);
        recomp_call(c, 0x9664b3u);
    }
    c->eip = 0x95fd39u; recomp_jump(c, 0x95fd3eu); return;
}
__attribute__((noinline)) void fn_0095fd3e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fd3e RET */
}
__attribute__((noinline)) void fn_0095fd3f(X86 *RECOMP_CTX c) {
    {   /* 0095fd3f CMP dword ptr [EBP + -0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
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
    if (c->eflags_zf) { c->eip = 0x95fd43u; recomp_jump(c, 0x95fd4fu); return; }  /* 0095fd43 JE 0x95fd4f */
    c->eip = 0x95fd43u; recomp_jump(c, 0x95fd45u); return;
}
__attribute__((noinline)) void fn_0095fd45(X86 *RECOMP_CTX c) {
    {   /* 0095fd45 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fd47 CALL 0x965889 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd4cu);
        recomp_call(c, 0x965889u);
    }
    c->eip = 0x95fd47u; recomp_jump(c, 0x95fd4cu); return;
}
__attribute__((noinline)) void fn_0095fd4c(X86 *RECOMP_CTX c) {
    {   /* 0095fd4c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x95fd4du; recomp_jump(c, 0x95fd5bu); return;  /* 0095fd4d JMP 0x95fd5b */
}
__attribute__((noinline)) void fn_0095fd4f(X86 *RECOMP_CTX c) {
    {   /* 0095fd4f CALL 0x965975 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd54u);
        recomp_call(c, 0x965975u);
    }
    c->eip = 0x95fd4fu; recomp_jump(c, 0x95fd54u); return;
}
__attribute__((noinline)) void fn_0095fd54(X86 *RECOMP_CTX c) {
    {   /* 0095fd54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fd55 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x95fd5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95fd55u; recomp_jump(c, 0x95fd5bu); return;
}
__attribute__((noinline)) void fn_0095fd5b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fd5b RET */
}
__attribute__((noinline)) void fn_0095fd5c(X86 *RECOMP_CTX c) {
    {   /* 0095fd5c PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fd5e PUSH 0xa609c8 */
        uint32_t v_ = 0xa609c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fd63 CALL 0x966478 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd68u);
        recomp_call(c, 0x966478u);
    }
    c->eip = 0x95fd63u; recomp_jump(c, 0x95fd68u); return;
}
__attribute__((noinline)) void fn_0095fd68(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0095fd68 MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 0095fd6b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95fd6du; recomp_jump(c, 0x95fd79u); return; }  /* 0095fd6d JNE 0x95fd79 */
    c->eip = 0x95fd6du; recomp_jump(c, 0x95fd6fu); return;
}
__attribute__((noinline)) void fn_0095fd6f(X86 *RECOMP_CTX c) {
    {   /* 0095fd6f CALL 0x9657d2 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd74u);
        recomp_call(c, 0x9657d2u);
    }
    c->eip = 0x95fd6fu; recomp_jump(c, 0x95fd74u); return;
}
__attribute__((noinline)) void fn_0095fd74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0095fd74 MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x95fd77u; recomp_jump(c, 0x95fd7bu); return;  /* 0095fd77 JMP 0x95fd7b */
}
__attribute__((noinline)) void fn_0095fd79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0095fd79 MOV EAX,dword ptr [ESI] */
    c->eip = 0x95fd79u; recomp_jump(c, 0x95fd7bu); return;
}
__attribute__((noinline)) void fn_0095fd7b(X86 *RECOMP_CTX c) {
    {   /* 0095fd7b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95fd7du; recomp_jump(c, 0x95fd91u); return; }  /* 0095fd7d JNE 0x95fd91 */
    c->eip = 0x95fd7du; recomp_jump(c, 0x95fd7fu); return;
}
__attribute__((noinline)) void fn_0095fd7f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0095fd7f MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0095fd82 CMP EAX,0x41 */
        uint32_t a_ = c->r[0], b_ = 0x41u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x95fd85u; recomp_jump(c, 0x95fde5u); return; }  /* 0095fd85 JL 0x95fde5 */
    c->eip = 0x95fd85u; recomp_jump(c, 0x95fd87u); return;
}
__attribute__((noinline)) void fn_0095fd87(X86 *RECOMP_CTX c) {
    {   /* 0095fd87 CMP EAX,0x5a */
        uint32_t a_ = c->r[0], b_ = 0x5au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x95fd8au; recomp_jump(c, 0x95fde5u); return; }  /* 0095fd8a JG 0x95fde5 */
    c->eip = 0x95fd8au; recomp_jump(c, 0x95fd8cu); return;
}
__attribute__((noinline)) void fn_0095fd8c(X86 *RECOMP_CTX c) {
    {   /* 0095fd8c ADD EAX,0x20 */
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
    c->eip = 0x95fd8fu; recomp_jump(c, 0x95fde5u); return;  /* 0095fd8f JMP 0x95fde5 */
}
__attribute__((noinline)) void fn_0095fd91(X86 *RECOMP_CTX c) {
    {   /* 0095fd91 CALL 0x965975 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fd96u);
        recomp_call(c, 0x965975u);
    }
    c->eip = 0x95fd91u; recomp_jump(c, 0x95fd96u); return;
}
__attribute__((noinline)) void fn_0095fd96(X86 *RECOMP_CTX c) {
    {   /* 0095fd96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fd97 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x95fd9du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95fd97u; recomp_jump(c, 0x95fd9du); return;
}
__attribute__((noinline)) void fn_0095fd9d(X86 *RECOMP_CTX c) {
    {   /* 0095fd9d CALL 0x96596f */
        c->r[4] -= 4; wr32(c->r[4], 0x95fda2u);
        recomp_call(c, 0x96596fu);
    }
    c->eip = 0x95fd9du; recomp_jump(c, 0x95fda2u); return;
}
__attribute__((noinline)) void fn_0095fda2(X86 *RECOMP_CTX c) {
    {   /* 0095fda2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fda4u; recomp_jump(c, 0x95fdc3u); return; }  /* 0095fda4 JE 0x95fdc3 */
    c->eip = 0x95fda4u; recomp_jump(c, 0x95fda6u); return;
}
__attribute__((noinline)) void fn_0095fda6(X86 *RECOMP_CTX c) {
    {   /* 0095fda6 CALL 0x965975 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fdabu);
        recomp_call(c, 0x965975u);
    }
    c->eip = 0x95fda6u; recomp_jump(c, 0x95fdabu); return;
}
__attribute__((noinline)) void fn_0095fdab(X86 *RECOMP_CTX c) {
    {   /* 0095fdab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fdac CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x95fdb2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95fdacu; recomp_jump(c, 0x95fdb2u); return;
}
__attribute__((noinline)) void fn_0095fdb2(X86 *RECOMP_CTX c) {
    {   /* 0095fdb2 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fdb4 CALL 0x96593e */
        c->r[4] -= 4; wr32(c->r[4], 0x95fdb9u);
        recomp_call(c, 0x96593eu);
    }
    c->eip = 0x95fdb4u; recomp_jump(c, 0x95fdb9u); return;
}
__attribute__((noinline)) void fn_0095fdb9(X86 *RECOMP_CTX c) {
    {   /* 0095fdb9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(0x1u));  /* 0095fdba MOV dword ptr [EBP + -0x1c],0x1 */
    c->eip = 0x95fdc1u; recomp_jump(c, 0x95fdc7u); return;  /* 0095fdc1 JMP 0x95fdc7 */
}
__attribute__((noinline)) void fn_0095fdc3(X86 *RECOMP_CTX c) {
    {   /* 0095fdc3 AND dword ptr [EBP + -0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95fdc3u; recomp_jump(c, 0x95fdc7u); return;
}
__attribute__((noinline)) void fn_0095fdc7(X86 *RECOMP_CTX c) {
    {   /* 0095fdc7 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095fdcb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fdcc PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fdcf CALL 0x95fba8 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fdd4u);
        recomp_call(c, 0x95fba8u);
    }
    c->eip = 0x95fdcfu; recomp_jump(c, 0x95fdd4u); return;
}
__attribute__((noinline)) void fn_0095fdd4(X86 *RECOMP_CTX c) {
    {   /* 0095fdd4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095fdd5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0095fdd6 MOV dword ptr [EBP + 0x8],EAX */
    {   /* 0095fdd9 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095fddd CALL 0x95fdeb */
        c->r[4] -= 4; wr32(c->r[4], 0x95fde2u);
        recomp_call(c, 0x95fdebu);
    }
    c->eip = 0x95fdddu; recomp_jump(c, 0x95fde2u); return;
}
__attribute__((noinline)) void fn_0095fde2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0095fde2 MOV EAX,dword ptr [EBP + 0x8] */
    c->eip = 0x95fde2u; recomp_jump(c, 0x95fde5u); return;
}
__attribute__((noinline)) void fn_0095fde5(X86 *RECOMP_CTX c) {
    {   /* 0095fde5 CALL 0x9664b3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fdeau);
        recomp_call(c, 0x9664b3u);
    }
    c->eip = 0x95fde5u; recomp_jump(c, 0x95fdeau); return;
}
__attribute__((noinline)) void fn_0095fdea(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fdea RET */
}
__attribute__((noinline)) void fn_0095fdeb(X86 *RECOMP_CTX c) {
    {   /* 0095fdeb CMP dword ptr [EBP + -0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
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
    if (c->eflags_zf) { c->eip = 0x95fdefu; recomp_jump(c, 0x95fdfbu); return; }  /* 0095fdef JE 0x95fdfb */
    c->eip = 0x95fdefu; recomp_jump(c, 0x95fdf1u); return;
}
__attribute__((noinline)) void fn_0095fdf1(X86 *RECOMP_CTX c) {
    {   /* 0095fdf1 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fdf3 CALL 0x965889 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fdf8u);
        recomp_call(c, 0x965889u);
    }
    c->eip = 0x95fdf3u; recomp_jump(c, 0x95fdf8u); return;
}
__attribute__((noinline)) void fn_0095fdf8(X86 *RECOMP_CTX c) {
    {   /* 0095fdf8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x95fdf9u; recomp_jump(c, 0x95fe07u); return;  /* 0095fdf9 JMP 0x95fe07 */
}
__attribute__((noinline)) void fn_0095fdfb(X86 *RECOMP_CTX c) {
    {   /* 0095fdfb CALL 0x965975 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fe00u);
        recomp_call(c, 0x965975u);
    }
    c->eip = 0x95fdfbu; recomp_jump(c, 0x95fe00u); return;
}
__attribute__((noinline)) void fn_0095fe00(X86 *RECOMP_CTX c) {
    {   /* 0095fe00 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fe01 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x95fe07u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95fe01u; recomp_jump(c, 0x95fe07u); return;
}
__attribute__((noinline)) void fn_0095fe07(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fe07 RET */
}
__attribute__((noinline)) void fn_0095fe08(X86 *RECOMP_CTX c) {
    {   /* 0095fe08 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0095fe09 MOV EBP,ESP */
    {   /* 0095fe0b SUB ESP,0xc */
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
    {   /* 0095fe0e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0095fe0f MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 0095fe12 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095fe14 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x95fe15u; recomp_jump(c, 0x95fe26u); return; }  /* 0095fe15 JNE 0x95fe26 */
    c->eip = 0x95fe15u; recomp_jump(c, 0x95fe17u); return;
}
__attribute__((noinline)) void fn_0095fe17(X86 *RECOMP_CTX c) {
    {   /* 0095fe17 CALL 0x9657d2 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fe1cu);
        recomp_call(c, 0x9657d2u);
    }
    c->eip = 0x95fe17u; recomp_jump(c, 0x95fe1cu); return;
}
__attribute__((noinline)) void fn_0095fe1c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 0095fe1c MOV EDI,dword ptr [EAX + 0x8] */
    {   /* 0095fe1f CALL 0x9657b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fe24u);
        recomp_call(c, 0x9657b9u);
    }
    c->eip = 0x95fe1fu; recomp_jump(c, 0x95fe24u); return;
}
__attribute__((noinline)) void fn_0095fe24(X86 *RECOMP_CTX c) {
    c->eip = 0x95fe24u; recomp_jump(c, 0x95fe2bu); return;  /* 0095fe24 JMP 0x95fe2b */
}
__attribute__((noinline)) void fn_0095fe26(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0095fe26 MOV EDI,dword ptr [ESI] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0095fe28 MOV EAX,dword ptr [ESI + 0x4] */
    c->eip = 0x95fe28u; recomp_jump(c, 0x95fe2bu); return;
}
__attribute__((noinline)) void fn_0095fe2b(X86 *RECOMP_CTX c) {
    {   /* 0095fe2b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 0095fe2d MOV dword ptr [EBP + -0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x95fe30u; recomp_jump(c, 0x95fe4fu); return; }  /* 0095fe30 JNE 0x95fe4f */
    c->eip = 0x95fe30u; recomp_jump(c, 0x95fe32u); return;
}
__attribute__((noinline)) void fn_0095fe32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0095fe32 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0095fe35 CMP EAX,0x61 */
        uint32_t a_ = c->r[0], b_ = 0x61u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x95fe38u; recomp_jump(c, 0x95fee4u); return; }  /* 0095fe38 JL 0x95fee4 */
    c->eip = 0x95fe38u; recomp_jump(c, 0x95fe3eu); return;
}
__attribute__((noinline)) void fn_0095fe3e(X86 *RECOMP_CTX c) {
    {   /* 0095fe3e CMP EAX,0x7a */
        uint32_t a_ = c->r[0], b_ = 0x7au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x95fe41u; recomp_jump(c, 0x95fee4u); return; }  /* 0095fe41 JG 0x95fee4 */
    c->eip = 0x95fe41u; recomp_jump(c, 0x95fe47u); return;
}
__attribute__((noinline)) void fn_0095fe47(X86 *RECOMP_CTX c) {
    {   /* 0095fe47 SUB EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->eip = 0x95fe4au; recomp_jump(c, 0x95fee4u); return;  /* 0095fe4a JMP 0x95fee4 */
}
__attribute__((noinline)) void fn_0095fe4f(X86 *RECOMP_CTX c) {
    {   /* 0095fe4f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0095fe50 MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 0095fe53 CMP EBX,0x100 */
        uint32_t a_ = c->r[3], b_ = 0x100u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x95fe59u; recomp_jump(c, 0x95fe77u); return; }  /* 0095fe59 JAE 0x95fe77 */
    c->eip = 0x95fe59u; recomp_jump(c, 0x95fe5bu); return;
}
__attribute__((noinline)) void fn_0095fe5b(X86 *RECOMP_CTX c) {
    {   /* 0095fe5b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95fe5du; recomp_jump(c, 0x95fe6eu); return; }  /* 0095fe5d JNE 0x95fe6e */
    c->eip = 0x95fe5du; recomp_jump(c, 0x95fe5fu); return;
}
__attribute__((noinline)) void fn_0095fe5f(X86 *RECOMP_CTX c) {
    {   /* 0095fe5f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fe60 CALL 0x962e2f */
        c->r[4] -= 4; wr32(c->r[4], 0x95fe65u);
        recomp_call(c, 0x962e2fu);
    }
    c->eip = 0x95fe60u; recomp_jump(c, 0x95fe65u); return;
}
__attribute__((noinline)) void fn_0095fe65(X86 *RECOMP_CTX c) {
    {   /* 0095fe65 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095fe66 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95fe66u; recomp_jump(c, 0x95fe68u); return;
}
__attribute__((noinline)) void fn_0095fe68(X86 *RECOMP_CTX c) {
    if (!c->eflags_zf) { c->eip = 0x95fe68u; recomp_jump(c, 0x95fe77u); return; }  /* 0095fe68 JNE 0x95fe77 */
    c->eip = 0x95fe68u; recomp_jump(c, 0x95fe6au); return;
}
__attribute__((noinline)) void fn_0095fe6a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0095fe6a MOV EAX,EBX */
    c->eip = 0x95fe6cu; recomp_jump(c, 0x95fee3u); return;  /* 0095fe6c JMP 0x95fee3 */
}
__attribute__((noinline)) void fn_0095fe6e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0095fe6e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0095fe71 TEST byte ptr [EAX + EBX*0x2],0x2 */
        uint32_t r_ = (rd8((c->r[0] + c->r[3] * 2u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95fe75u; recomp_jump(c, 0x95fe68u); return;  /* 0095fe75 JMP 0x95fe68 */
}
__attribute__((noinline)) void fn_0095fe77(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[3]));  /* 0095fe77 MOV dword ptr [EBP + -0x8],EBX */
    {   /* 0095fe7a SAR dword ptr [EBP + -0x8],0x8 */
        uint32_t ad_ = (c->r[5] + 0xfffffff8u);
        wr32(ad_, (uint32_t)(sar32_f(c, rd32(ad_), 0x8u)));
    }
    {   /* 0095fe7e CALL 0x9673c3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fe83u);
        recomp_call(c, 0x9673c3u);
    }
    c->eip = 0x95fe7eu; recomp_jump(c, 0x95fe83u); return;
}
__attribute__((noinline)) void fn_0095fe83(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0095fe83 MOV ECX,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0xfffffff8u))) & 0xffu);  /* 0095fe85 MOV AL,byte ptr [EBP + -0x8] */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0095fe88 MOVZX EDX,AL */
    {   /* 0095fe8b TEST byte ptr [ECX + EDX*0x2 + 0x1],0x80 */
        uint32_t r_ = (rd8((c->r[1] + c->r[2] * 2u + 0x1u)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fe90u; recomp_jump(c, 0x95fea1u); return; }  /* 0095fe90 JE 0x95fea1 */
    c->eip = 0x95fe90u; recomp_jump(c, 0x95fe92u); return;
}
__attribute__((noinline)) void fn_0095fe92(X86 *RECOMP_CTX c) {
    {   /* 0095fe92 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 0095fe94 MOV byte ptr [EBP + 0xc],AL */
    wr8((c->r[5] + 0xdu), (uint8_t)((uint8_t)c->r[3]));  /* 0095fe97 MOV byte ptr [EBP + 0xd],BL */
    wr8((c->r[5] + 0xeu), (uint8_t)(0x0u));  /* 0095fe9a MOV byte ptr [EBP + 0xe],0x0 */
    {   /* 0095fe9e POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    c->eip = 0x95fe9fu; recomp_jump(c, 0x95feabu); return;  /* 0095fe9f JMP 0x95feab */
}
__attribute__((noinline)) void fn_0095fea1(X86 *RECOMP_CTX c) {
    {   /* 0095fea1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[5] + 0xcu), (uint8_t)((uint8_t)c->r[3]));  /* 0095fea3 MOV byte ptr [EBP + 0xc],BL */
    wr8((c->r[5] + 0xdu), (uint8_t)(0x0u));  /* 0095fea6 MOV byte ptr [EBP + 0xd],0x0 */
    {   /* 0095feaa INC EAX */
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
    c->eip = 0x95feaau; recomp_jump(c, 0x95feabu); return;
}
__attribute__((noinline)) void fn_0095feab(X86 *RECOMP_CTX c) {
    {   /* 0095feab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fead PUSH dword ptr [EBP + -0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xfffffff4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xfffffffcu);  /* 0095feb0 LEA ECX,dword ptr [EBP + -0x4] */
    {   /* 0095feb3 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095feb5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095feb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xcu);  /* 0095feb7 LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 0095feba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095febb PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fec0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095fec1 CALL 0x967007 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fec6u);
        recomp_call(c, 0x967007u);
    }
    c->eip = 0x95fec1u; recomp_jump(c, 0x95fec6u); return;
}
__attribute__((noinline)) void fn_0095fec6(X86 *RECOMP_CTX c) {
    {   /* 0095fec6 ADD ESP,0x20 */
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
    {   /* 0095fec9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95fecbu; recomp_jump(c, 0x95fe6au); return; }  /* 0095fecb JE 0x95fe6a */
    c->eip = 0x95fecbu; recomp_jump(c, 0x95fecdu); return;
}
__attribute__((noinline)) void fn_0095fecd(X86 *RECOMP_CTX c) {
    {   /* 0095fecd CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x95fed0u; recomp_jump(c, 0x95fed8u); return; }  /* 0095fed0 JNE 0x95fed8 */
    c->eip = 0x95fed0u; recomp_jump(c, 0x95fed2u); return;
}
__attribute__((noinline)) void fn_0095fed2(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[5] + 0xfffffffcu)));  /* 0095fed2 MOVZX EAX,byte ptr [EBP + -0x4] */
    c->eip = 0x95fed6u; recomp_jump(c, 0x95fee3u); return;  /* 0095fed6 JMP 0x95fee3 */
}
__attribute__((noinline)) void fn_0095fed8(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[5] + 0xfffffffdu)));  /* 0095fed8 MOVZX ECX,byte ptr [EBP + -0x3] */
    {   /* 0095fedc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff00ffu) | (((rd8((c->r[5] + 0xfffffffcu))) & 0xffu) << 8);  /* 0095fede MOV AH,byte ptr [EBP + -0x4] */
    {   /* 0095fee1 OR EAX,ECX */
        uint32_t r_ = (c->r[0] | c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95fee1u; recomp_jump(c, 0x95fee3u); return;
}
__attribute__((noinline)) void fn_0095fee3(X86 *RECOMP_CTX c) {
    {   /* 0095fee3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x95fee3u; recomp_jump(c, 0x95fee4u); return;
}
__attribute__((noinline)) void fn_0095fee4(X86 *RECOMP_CTX c) {
    {   /* 0095fee4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0095fee5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0095fee6 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095fee7 RET */
}
__attribute__((noinline)) void fn_0095fee8(X86 *RECOMP_CTX c) {
    {   /* 0095fee8 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095feea PUSH 0xa609d8 */
        uint32_t v_ = 0xa609d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095feef CALL 0x966478 */
        c->r[4] -= 4; wr32(c->r[4], 0x95fef4u);
        recomp_call(c, 0x966478u);
    }
    c->eip = 0x95feefu; recomp_jump(c, 0x95fef4u); return;
}
__attribute__((noinline)) void fn_0095fef4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0095fef4 MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 0095fef7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95fef9u; recomp_jump(c, 0x95ff05u); return; }  /* 0095fef9 JNE 0x95ff05 */
    c->eip = 0x95fef9u; recomp_jump(c, 0x95fefbu); return;
}
__attribute__((noinline)) void fn_0095fefb(X86 *RECOMP_CTX c) {
    {   /* 0095fefb CALL 0x9657d2 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff00u);
        recomp_call(c, 0x9657d2u);
    }
    c->eip = 0x95fefbu; recomp_jump(c, 0x95ff00u); return;
}
__attribute__((noinline)) void fn_0095ff00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0095ff00 MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x95ff03u; recomp_jump(c, 0x95ff07u); return;  /* 0095ff03 JMP 0x95ff07 */
}
__attribute__((noinline)) void fn_0095ff05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0095ff05 MOV EAX,dword ptr [ESI] */
    c->eip = 0x95ff05u; recomp_jump(c, 0x95ff07u); return;
}
__attribute__((noinline)) void fn_0095ff07(X86 *RECOMP_CTX c) {
    {   /* 0095ff07 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95ff09u; recomp_jump(c, 0x95ff1du); return; }  /* 0095ff09 JNE 0x95ff1d */
    c->eip = 0x95ff09u; recomp_jump(c, 0x95ff0bu); return;
}
__attribute__((noinline)) void fn_0095ff0b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0095ff0b MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0095ff0e CMP EAX,0x61 */
        uint32_t a_ = c->r[0], b_ = 0x61u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x95ff11u; recomp_jump(c, 0x95ff71u); return; }  /* 0095ff11 JL 0x95ff71 */
    c->eip = 0x95ff11u; recomp_jump(c, 0x95ff13u); return;
}
__attribute__((noinline)) void fn_0095ff13(X86 *RECOMP_CTX c) {
    {   /* 0095ff13 CMP EAX,0x7a */
        uint32_t a_ = c->r[0], b_ = 0x7au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x95ff16u; recomp_jump(c, 0x95ff71u); return; }  /* 0095ff16 JG 0x95ff71 */
    c->eip = 0x95ff16u; recomp_jump(c, 0x95ff18u); return;
}
__attribute__((noinline)) void fn_0095ff18(X86 *RECOMP_CTX c) {
    {   /* 0095ff18 SUB EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->eip = 0x95ff1bu; recomp_jump(c, 0x95ff71u); return;  /* 0095ff1b JMP 0x95ff71 */
}
__attribute__((noinline)) void fn_0095ff1d(X86 *RECOMP_CTX c) {
    {   /* 0095ff1d CALL 0x965975 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff22u);
        recomp_call(c, 0x965975u);
    }
    c->eip = 0x95ff1du; recomp_jump(c, 0x95ff22u); return;
}
__attribute__((noinline)) void fn_0095ff22(X86 *RECOMP_CTX c) {
    {   /* 0095ff22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ff23 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x95ff29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95ff23u; recomp_jump(c, 0x95ff29u); return;
}
__attribute__((noinline)) void fn_0095ff29(X86 *RECOMP_CTX c) {
    {   /* 0095ff29 CALL 0x96596f */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff2eu);
        recomp_call(c, 0x96596fu);
    }
    c->eip = 0x95ff29u; recomp_jump(c, 0x95ff2eu); return;
}
__attribute__((noinline)) void fn_0095ff2e(X86 *RECOMP_CTX c) {
    {   /* 0095ff2e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x95ff30u; recomp_jump(c, 0x95ff4fu); return; }  /* 0095ff30 JE 0x95ff4f */
    c->eip = 0x95ff30u; recomp_jump(c, 0x95ff32u); return;
}
__attribute__((noinline)) void fn_0095ff32(X86 *RECOMP_CTX c) {
    {   /* 0095ff32 CALL 0x965975 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff37u);
        recomp_call(c, 0x965975u);
    }
    c->eip = 0x95ff32u; recomp_jump(c, 0x95ff37u); return;
}
__attribute__((noinline)) void fn_0095ff37(X86 *RECOMP_CTX c) {
    {   /* 0095ff37 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ff38 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x95ff3eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95ff38u; recomp_jump(c, 0x95ff3eu); return;
}
__attribute__((noinline)) void fn_0095ff3e(X86 *RECOMP_CTX c) {
    {   /* 0095ff3e PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ff40 CALL 0x96593e */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff45u);
        recomp_call(c, 0x96593eu);
    }
    c->eip = 0x95ff40u; recomp_jump(c, 0x95ff45u); return;
}
__attribute__((noinline)) void fn_0095ff45(X86 *RECOMP_CTX c) {
    {   /* 0095ff45 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(0x1u));  /* 0095ff46 MOV dword ptr [EBP + -0x1c],0x1 */
    c->eip = 0x95ff4du; recomp_jump(c, 0x95ff53u); return;  /* 0095ff4d JMP 0x95ff53 */
}
__attribute__((noinline)) void fn_0095ff4f(X86 *RECOMP_CTX c) {
    {   /* 0095ff4f AND dword ptr [EBP + -0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95ff4fu; recomp_jump(c, 0x95ff53u); return;
}
__attribute__((noinline)) void fn_0095ff53(X86 *RECOMP_CTX c) {
    {   /* 0095ff53 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095ff57 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ff58 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ff5b CALL 0x95fe08 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff60u);
        recomp_call(c, 0x95fe08u);
    }
    c->eip = 0x95ff5bu; recomp_jump(c, 0x95ff60u); return;
}
__attribute__((noinline)) void fn_0095ff60(X86 *RECOMP_CTX c) {
    {   /* 0095ff60 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0095ff61 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0095ff62 MOV dword ptr [EBP + 0x8],EAX */
    {   /* 0095ff65 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0095ff69 CALL 0x95ff77 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff6eu);
        recomp_call(c, 0x95ff77u);
    }
    c->eip = 0x95ff69u; recomp_jump(c, 0x95ff6eu); return;
}
__attribute__((noinline)) void fn_0095ff6e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0095ff6e MOV EAX,dword ptr [EBP + 0x8] */
    c->eip = 0x95ff6eu; recomp_jump(c, 0x95ff71u); return;
}
__attribute__((noinline)) void fn_0095ff71(X86 *RECOMP_CTX c) {
    {   /* 0095ff71 CALL 0x9664b3 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff76u);
        recomp_call(c, 0x9664b3u);
    }
    c->eip = 0x95ff71u; recomp_jump(c, 0x95ff76u); return;
}
__attribute__((noinline)) void fn_0095ff76(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ff76 RET */
}
__attribute__((noinline)) void fn_0095ff77(X86 *RECOMP_CTX c) {
    {   /* 0095ff77 CMP dword ptr [EBP + -0x1c],0x0 */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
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
    if (c->eflags_zf) { c->eip = 0x95ff7bu; recomp_jump(c, 0x95ff87u); return; }  /* 0095ff7b JE 0x95ff87 */
    c->eip = 0x95ff7bu; recomp_jump(c, 0x95ff7du); return;
}
__attribute__((noinline)) void fn_0095ff7d(X86 *RECOMP_CTX c) {
    {   /* 0095ff7d PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ff7f CALL 0x965889 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff84u);
        recomp_call(c, 0x965889u);
    }
    c->eip = 0x95ff7fu; recomp_jump(c, 0x95ff84u); return;
}
__attribute__((noinline)) void fn_0095ff84(X86 *RECOMP_CTX c) {
    {   /* 0095ff84 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x95ff85u; recomp_jump(c, 0x95ff93u); return;  /* 0095ff85 JMP 0x95ff93 */
}
__attribute__((noinline)) void fn_0095ff87(X86 *RECOMP_CTX c) {
    {   /* 0095ff87 CALL 0x965975 */
        c->r[4] -= 4; wr32(c->r[4], 0x95ff8cu);
        recomp_call(c, 0x965975u);
    }
    c->eip = 0x95ff87u; recomp_jump(c, 0x95ff8cu); return;
}
__attribute__((noinline)) void fn_0095ff8c(X86 *RECOMP_CTX c) {
    {   /* 0095ff8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ff8d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x95ff93u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95ff8du; recomp_jump(c, 0x95ff93u); return;
}
__attribute__((noinline)) void fn_0095ff93(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ff93 RET */
}
__attribute__((noinline)) void fn_0095ff94(X86 *RECOMP_CTX c) {
    {   /* 0095ff94 PUSH dword ptr [ESP + 0x4] */
        uint32_t v_ = rd32((c->r[4] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ff98 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x95ff9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95ff98u; recomp_jump(c, 0x95ff9eu); return;
}
__attribute__((noinline)) void fn_0095ff9e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ff9e RET */
}
__attribute__((noinline)) void fn_0095ff9f(X86 *RECOMP_CTX c) {
    {   /* 0095ff9f PUSH dword ptr [ESP + 0x4] */
        uint32_t v_ = rd32((c->r[4] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ffa3 CALL dword ptr [0x9eb068] */
        uint32_t t_ = rd32(0x9eb068u);
        c->r[4] -= 4; wr32(c->r[4], 0x95ffa9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95ffa3u; recomp_jump(c, 0x95ffa9u); return;
}
__attribute__((noinline)) void fn_0095ffa9(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ffa9 RET */
}
__attribute__((noinline)) void fn_0095ffaa(X86 *RECOMP_CTX c) {
    {   /* 0095ffaa PUSH dword ptr [ESP + 0x4] */
        uint32_t v_ = rd32((c->r[4] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ffae CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x95ffb4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95ffaeu; recomp_jump(c, 0x95ffb4u); return;
}
__attribute__((noinline)) void fn_0095ffb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ffb4 RET */
}
__attribute__((noinline)) void fn_0095ffb5(X86 *RECOMP_CTX c) {
    {   /* 0095ffb5 PUSH dword ptr [ESP + 0x4] */
        uint32_t v_ = rd32((c->r[4] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095ffb9 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x95ffbfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x95ffb9u; recomp_jump(c, 0x95ffbfu); return;
}
__attribute__((noinline)) void fn_0095ffbf(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ffbf RET */
}
__attribute__((noinline)) void fn_0095ffc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad3378u);  /* 0095ffc0 MOV EAX,dword ptr [0xad3378] */
    {   /* 0095ffc5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x95ffc7u; recomp_jump(c, 0x95ffceu); return; }  /* 0095ffc7 JNE 0x95ffce */
    c->eip = 0x95ffc7u; recomp_jump(c, 0x95ffc9u); return;
}
__attribute__((noinline)) void fn_0095ffc9(X86 *RECOMP_CTX c) {
    c->eip = 0x95ffc9u; recomp_jump(c, 0x9673c9u); return;  /* 0095ffc9 JMP 0x9673c9 */
}
__attribute__((noinline)) void fn_0095ffce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0095ffce MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0095ffd2 DEC EAX */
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
    wr32(0xad3378u, (uint32_t)(c->r[0]));  /* 0095ffd3 MOV dword ptr [0xad3378],EAX */
    wr32((c->r[0] * 4u + 0xb543c0u), (uint32_t)(c->r[1]));  /* 0095ffd8 MOV dword ptr [EAX*0x4 + 0xb543c0],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0095ffdf RET */
}
bool unit_0095d0ac(X86* c, uint32_t va) {
    switch (va) {
    case 0x95d0ac: fn_0095d0ac(c); return true;
    case 0x95d0b6: fn_0095d0b6(c); return true;
    case 0x95d0c5: fn_0095d0c5(c); return true;
    case 0x95d0d0: fn_0095d0d0(c); return true;
    case 0x95d0e4: fn_0095d0e4(c); return true;
    case 0x95d100: fn_0095d100(c); return true;
    case 0x95d10a: fn_0095d10a(c); return true;
    case 0x95d122: fn_0095d122(c); return true;
    case 0x95d126: fn_0095d126(c); return true;
    case 0x95d14d: fn_0095d14d(c); return true;
    case 0x95d154: fn_0095d154(c); return true;
    case 0x95d15e: fn_0095d15e(c); return true;
    case 0x95d164: fn_0095d164(c); return true;
    case 0x95d16b: fn_0095d16b(c); return true;
    case 0x95d171: fn_0095d171(c); return true;
    case 0x95d180: fn_0095d180(c); return true;
    case 0x95d1d9: fn_0095d1d9(c); return true;
    case 0x95d1df: fn_0095d1df(c); return true;
    case 0x95d1eb: fn_0095d1eb(c); return true;
    case 0x95d1ee: fn_0095d1ee(c); return true;
    case 0x95d1fd: fn_0095d1fd(c); return true;
    case 0x95d202: fn_0095d202(c); return true;
    case 0x95d205: fn_0095d205(c); return true;
    case 0x95d20f: fn_0095d20f(c); return true;
    case 0x95d219: fn_0095d219(c); return true;
    case 0x95d21c: fn_0095d21c(c); return true;
    case 0x95d240: fn_0095d240(c); return true;
    case 0x95d24a: fn_0095d24a(c); return true;
    case 0x95d250: fn_0095d250(c); return true;
    case 0x95d253: fn_0095d253(c); return true;
    case 0x95d262: fn_0095d262(c); return true;
    case 0x95d270: fn_0095d270(c); return true;
    case 0x95d27b: fn_0095d27b(c); return true;
    case 0x95d290: fn_0095d290(c); return true;
    case 0x95d297: fn_0095d297(c); return true;
    case 0x95d2bf: fn_0095d2bf(c); return true;
    case 0x95d2c6: fn_0095d2c6(c); return true;
    case 0x95d2d0: fn_0095d2d0(c); return true;
    case 0x95d2d6: fn_0095d2d6(c); return true;
    case 0x95d2d9: fn_0095d2d9(c); return true;
    case 0x95d2e7: fn_0095d2e7(c); return true;
    case 0x95d2ee: fn_0095d2ee(c); return true;
    case 0x95d2f5: fn_0095d2f5(c); return true;
    case 0x95d300: fn_0095d300(c); return true;
    case 0x95d30b: fn_0095d30b(c); return true;
    case 0x95d320: fn_0095d320(c); return true;
    case 0x95d327: fn_0095d327(c); return true;
    case 0x95d34f: fn_0095d34f(c); return true;
    case 0x95d356: fn_0095d356(c); return true;
    case 0x95d360: fn_0095d360(c); return true;
    case 0x95d366: fn_0095d366(c); return true;
    case 0x95d369: fn_0095d369(c); return true;
    case 0x95d377: fn_0095d377(c); return true;
    case 0x95d37e: fn_0095d37e(c); return true;
    case 0x95d385: fn_0095d385(c); return true;
    case 0x95d390: fn_0095d390(c); return true;
    case 0x95d3a0: fn_0095d3a0(c); return true;
    case 0x95d3b0: fn_0095d3b0(c); return true;
    case 0x95d3f3: fn_0095d3f3(c); return true;
    case 0x95d3fa: fn_0095d3fa(c); return true;
    case 0x95d40a: fn_0095d40a(c); return true;
    case 0x95d414: fn_0095d414(c); return true;
    case 0x95d417: fn_0095d417(c); return true;
    case 0x95d430: fn_0095d430(c); return true;
    case 0x95d462: fn_0095d462(c); return true;
    case 0x95d466: fn_0095d466(c); return true;
    case 0x95d46b: fn_0095d46b(c); return true;
    case 0x95d478: fn_0095d478(c); return true;
    case 0x95d47d: fn_0095d47d(c); return true;
    case 0x95d484: fn_0095d484(c); return true;
    case 0x95d48a: fn_0095d48a(c); return true;
    case 0x95d4b0: fn_0095d4b0(c); return true;
    case 0x95d4b6: fn_0095d4b6(c); return true;
    case 0x95d4e0: fn_0095d4e0(c); return true;
    case 0x95d509: fn_0095d509(c); return true;
    case 0x95d50f: fn_0095d50f(c); return true;
    case 0x95d512: fn_0095d512(c); return true;
    case 0x95d522: fn_0095d522(c); return true;
    case 0x95d536: fn_0095d536(c); return true;
    case 0x95d53a: fn_0095d53a(c); return true;
    case 0x95d545: fn_0095d545(c); return true;
    case 0x95d54f: fn_0095d54f(c); return true;
    case 0x95d572: fn_0095d572(c); return true;
    case 0x95d579: fn_0095d579(c); return true;
    case 0x95d588: fn_0095d588(c); return true;
    case 0x95d592: fn_0095d592(c); return true;
    case 0x95d5ac: fn_0095d5ac(c); return true;
    case 0x95d5b4: fn_0095d5b4(c); return true;
    case 0x95d5b9: fn_0095d5b9(c); return true;
    case 0x95d5bc: fn_0095d5bc(c); return true;
    case 0x95d5c7: fn_0095d5c7(c); return true;
    case 0x95d5cb: fn_0095d5cb(c); return true;
    case 0x95d5ee: fn_0095d5ee(c); return true;
    case 0x95d5f5: fn_0095d5f5(c); return true;
    case 0x95d5ff: fn_0095d5ff(c); return true;
    case 0x95d605: fn_0095d605(c); return true;
    case 0x95d608: fn_0095d608(c); return true;
    case 0x95d615: fn_0095d615(c); return true;
    case 0x95d61e: fn_0095d61e(c); return true;
    case 0x95d628: fn_0095d628(c); return true;
    case 0x95d62b: fn_0095d62b(c); return true;
    case 0x95d642: fn_0095d642(c); return true;
    case 0x95d651: fn_0095d651(c); return true;
    case 0x95d657: fn_0095d657(c); return true;
    case 0x95d661: fn_0095d661(c); return true;
    case 0x95d664: fn_0095d664(c); return true;
    case 0x95d680: fn_0095d680(c); return true;
    case 0x95d6ab: fn_0095d6ab(c); return true;
    case 0x95d6b1: fn_0095d6b1(c); return true;
    case 0x95d6b4: fn_0095d6b4(c); return true;
    case 0x95d6c6: fn_0095d6c6(c); return true;
    case 0x95d6da: fn_0095d6da(c); return true;
    case 0x95d6de: fn_0095d6de(c); return true;
    case 0x95d6e9: fn_0095d6e9(c); return true;
    case 0x95d6f3: fn_0095d6f3(c); return true;
    case 0x95d717: fn_0095d717(c); return true;
    case 0x95d71e: fn_0095d71e(c); return true;
    case 0x95d730: fn_0095d730(c); return true;
    case 0x95d73a: fn_0095d73a(c); return true;
    case 0x95d754: fn_0095d754(c); return true;
    case 0x95d76c: fn_0095d76c(c); return true;
    case 0x95d783: fn_0095d783(c); return true;
    case 0x95d787: fn_0095d787(c); return true;
    case 0x95d78b: fn_0095d78b(c); return true;
    case 0x95d791: fn_0095d791(c); return true;
    case 0x95d794: fn_0095d794(c); return true;
    case 0x95d79d: fn_0095d79d(c); return true;
    case 0x95d7ab: fn_0095d7ab(c); return true;
    case 0x95d7ba: fn_0095d7ba(c); return true;
    case 0x95d7bf: fn_0095d7bf(c); return true;
    case 0x95d7c2: fn_0095d7c2(c); return true;
    case 0x95d7d1: fn_0095d7d1(c); return true;
    case 0x95d7d8: fn_0095d7d8(c); return true;
    case 0x95d7e9: fn_0095d7e9(c); return true;
    case 0x95d7f1: fn_0095d7f1(c); return true;
    case 0x95d81a: fn_0095d81a(c); return true;
    case 0x95d821: fn_0095d821(c); return true;
    case 0x95d82b: fn_0095d82b(c); return true;
    case 0x95d82f: fn_0095d82f(c); return true;
    case 0x95d835: fn_0095d835(c); return true;
    case 0x95d838: fn_0095d838(c); return true;
    case 0x95d83c: fn_0095d83c(c); return true;
    case 0x95d842: fn_0095d842(c); return true;
    case 0x95d845: fn_0095d845(c); return true;
    case 0x95d84a: fn_0095d84a(c); return true;
    case 0x95d84c: fn_0095d84c(c); return true;
    case 0x95d856: fn_0095d856(c); return true;
    case 0x95d859: fn_0095d859(c); return true;
    case 0x95d870: fn_0095d870(c); return true;
    case 0x95d876: fn_0095d876(c); return true;
    case 0x95d87c: fn_0095d87c(c); return true;
    case 0x95d881: fn_0095d881(c); return true;
    case 0x95d884: fn_0095d884(c); return true;
    case 0x95d88c: fn_0095d88c(c); return true;
    case 0x95d89f: fn_0095d89f(c); return true;
    case 0x95d8a6: fn_0095d8a6(c); return true;
    case 0x95d8b0: fn_0095d8b0(c); return true;
    case 0x95d8b9: fn_0095d8b9(c); return true;
    case 0x95d8c2: fn_0095d8c2(c); return true;
    case 0x95d8cb: fn_0095d8cb(c); return true;
    case 0x95d8e2: fn_0095d8e2(c); return true;
    case 0x95d8e8: fn_0095d8e8(c); return true;
    case 0x95d8ed: fn_0095d8ed(c); return true;
    case 0x95d8f0: fn_0095d8f0(c); return true;
    case 0x95d908: fn_0095d908(c); return true;
    case 0x95d911: fn_0095d911(c); return true;
    case 0x95d91a: fn_0095d91a(c); return true;
    case 0x95d923: fn_0095d923(c); return true;
    case 0x95d940: fn_0095d940(c); return true;
    case 0x95d971: fn_0095d971(c); return true;
    case 0x95d976: fn_0095d976(c); return true;
    case 0x95d987: fn_0095d987(c); return true;
    case 0x95d98b: fn_0095d98b(c); return true;
    case 0x95d998: fn_0095d998(c); return true;
    case 0x95d9a2: fn_0095d9a2(c); return true;
    case 0x95d9c5: fn_0095d9c5(c); return true;
    case 0x95d9cc: fn_0095d9cc(c); return true;
    case 0x95d9da: fn_0095d9da(c); return true;
    case 0x95d9f1: fn_0095d9f1(c); return true;
    case 0x95da08: fn_0095da08(c); return true;
    case 0x95da0c: fn_0095da0c(c); return true;
    case 0x95da10: fn_0095da10(c); return true;
    case 0x95da16: fn_0095da16(c); return true;
    case 0x95da19: fn_0095da19(c); return true;
    case 0x95da23: fn_0095da23(c); return true;
    case 0x95da2d: fn_0095da2d(c); return true;
    case 0x95da47: fn_0095da47(c); return true;
    case 0x95da55: fn_0095da55(c); return true;
    case 0x95da64: fn_0095da64(c); return true;
    case 0x95da69: fn_0095da69(c); return true;
    case 0x95da6c: fn_0095da6c(c); return true;
    case 0x95da80: fn_0095da80(c); return true;
    case 0x95da87: fn_0095da87(c); return true;
    case 0x95da97: fn_0095da97(c); return true;
    case 0x95da9f: fn_0095da9f(c); return true;
    case 0x95dac2: fn_0095dac2(c); return true;
    case 0x95dac9: fn_0095dac9(c); return true;
    case 0x95dad3: fn_0095dad3(c); return true;
    case 0x95dad9: fn_0095dad9(c); return true;
    case 0x95dae0: fn_0095dae0(c); return true;
    case 0x95dae6: fn_0095dae6(c); return true;
    case 0x95dae9: fn_0095dae9(c); return true;
    case 0x95daf1: fn_0095daf1(c); return true;
    case 0x95daf7: fn_0095daf7(c); return true;
    case 0x95dafa: fn_0095dafa(c); return true;
    case 0x95daff: fn_0095daff(c); return true;
    case 0x95db01: fn_0095db01(c); return true;
    case 0x95db0b: fn_0095db0b(c); return true;
    case 0x95db0e: fn_0095db0e(c); return true;
    case 0x95db25: fn_0095db25(c); return true;
    case 0x95db2f: fn_0095db2f(c); return true;
    case 0x95db35: fn_0095db35(c); return true;
    case 0x95db3a: fn_0095db3a(c); return true;
    case 0x95db3d: fn_0095db3d(c); return true;
    case 0x95db45: fn_0095db45(c); return true;
    case 0x95db58: fn_0095db58(c); return true;
    case 0x95db5f: fn_0095db5f(c); return true;
    case 0x95db69: fn_0095db69(c); return true;
    case 0x95db72: fn_0095db72(c); return true;
    case 0x95db7b: fn_0095db7b(c); return true;
    case 0x95db84: fn_0095db84(c); return true;
    case 0x95db9b: fn_0095db9b(c); return true;
    case 0x95dba1: fn_0095dba1(c); return true;
    case 0x95dba6: fn_0095dba6(c); return true;
    case 0x95dba9: fn_0095dba9(c); return true;
    case 0x95dbbf: fn_0095dbbf(c); return true;
    case 0x95dbce: fn_0095dbce(c); return true;
    case 0x95dbd7: fn_0095dbd7(c); return true;
    case 0x95dbe0: fn_0095dbe0(c); return true;
    case 0x95dc00: fn_0095dc00(c); return true;
    case 0x95dc13: fn_0095dc13(c); return true;
    case 0x95dc1a: fn_0095dc1a(c); return true;
    case 0x95dc20: fn_0095dc20(c); return true;
    case 0x95dc2a: fn_0095dc2a(c); return true;
    case 0x95dc40: fn_0095dc40(c); return true;
    case 0x95dc45: fn_0095dc45(c); return true;
    case 0x95dc60: fn_0095dc60(c); return true;
    case 0x95dc70: fn_0095dc70(c); return true;
    case 0x95dc7b: fn_0095dc7b(c); return true;
    case 0x95dc80: fn_0095dc80(c); return true;
    case 0x95dc85: fn_0095dc85(c); return true;
    case 0x95dc95: fn_0095dc95(c); return true;
    case 0x95dcb6: fn_0095dcb6(c); return true;
    case 0x95dcc7: fn_0095dcc7(c); return true;
    case 0x95dcf0: fn_0095dcf0(c); return true;
    case 0x95dd1d: fn_0095dd1d(c); return true;
    case 0x95dd32: fn_0095dd32(c); return true;
    case 0x95dd3e: fn_0095dd3e(c); return true;
    case 0x95dd46: fn_0095dd46(c); return true;
    case 0x95dd4f: fn_0095dd4f(c); return true;
    case 0x95dd53: fn_0095dd53(c); return true;
    case 0x95dd6f: fn_0095dd6f(c); return true;
    case 0x95dd74: fn_0095dd74(c); return true;
    case 0x95dd7e: fn_0095dd7e(c); return true;
    case 0x95dd81: fn_0095dd81(c); return true;
    case 0x95ddf0: fn_0095ddf0(c); return true;
    case 0x95de50: fn_0095de50(c); return true;
    case 0x95de9c: fn_0095de9c(c); return true;
    case 0x95dea6: fn_0095dea6(c); return true;
    case 0x95decb: fn_0095decb(c); return true;
    case 0x95ded6: fn_0095ded6(c); return true;
    case 0x95dedd: fn_0095dedd(c); return true;
    case 0x95dee6: fn_0095dee6(c); return true;
    case 0x95dee8: fn_0095dee8(c); return true;
    case 0x95deea: fn_0095deea(c); return true;
    case 0x95def3: fn_0095def3(c); return true;
    case 0x95def6: fn_0095def6(c); return true;
    case 0x95df07: fn_0095df07(c); return true;
    case 0x95df30: fn_0095df30(c); return true;
    case 0x95df3f: fn_0095df3f(c); return true;
    case 0x95df50: fn_0095df50(c); return true;
    case 0x95df5e: fn_0095df5e(c); return true;
    case 0x95df62: fn_0095df62(c); return true;
    case 0x95df6c: fn_0095df6c(c); return true;
    case 0x95df76: fn_0095df76(c); return true;
    case 0x95df77: fn_0095df77(c); return true;
    case 0x95df80: fn_0095df80(c); return true;
    case 0x95df8f: fn_0095df8f(c); return true;
    case 0x95dfa0: fn_0095dfa0(c); return true;
    case 0x95dfae: fn_0095dfae(c); return true;
    case 0x95dfb2: fn_0095dfb2(c); return true;
    case 0x95dfbc: fn_0095dfbc(c); return true;
    case 0x95dfc6: fn_0095dfc6(c); return true;
    case 0x95dfc7: fn_0095dfc7(c); return true;
    case 0x95dfd0: fn_0095dfd0(c); return true;
    case 0x95dfe0: fn_0095dfe0(c); return true;
    case 0x95e010: fn_0095e010(c); return true;
    case 0x95e020: fn_0095e020(c); return true;
    case 0x95e050: fn_0095e050(c); return true;
    case 0x95e06e: fn_0095e06e(c); return true;
    case 0x95e073: fn_0095e073(c); return true;
    case 0x95e07a: fn_0095e07a(c); return true;
    case 0x95e08d: fn_0095e08d(c); return true;
    case 0x95e09a: fn_0095e09a(c); return true;
    case 0x95e09c: fn_0095e09c(c); return true;
    case 0x95e09e: fn_0095e09e(c); return true;
    case 0x95e0a0: fn_0095e0a0(c); return true;
    case 0x95e0c0: fn_0095e0c0(c); return true;
    case 0x95e0c8: fn_0095e0c8(c); return true;
    case 0x95e0cf: fn_0095e0cf(c); return true;
    case 0x95e0d5: fn_0095e0d5(c); return true;
    case 0x95e0d8: fn_0095e0d8(c); return true;
    case 0x95e0e0: fn_0095e0e0(c); return true;
    case 0x95e0f0: fn_0095e0f0(c); return true;
    case 0x95e0f9: fn_0095e0f9(c); return true;
    case 0x95e104: fn_0095e104(c); return true;
    case 0x95e106: fn_0095e106(c); return true;
    case 0x95e10f: fn_0095e10f(c); return true;
    case 0x95e112: fn_0095e112(c); return true;
    case 0x95e120: fn_0095e120(c); return true;
    case 0x95e132: fn_0095e132(c); return true;
    case 0x95e139: fn_0095e139(c); return true;
    case 0x95e144: fn_0095e144(c); return true;
    case 0x95e14b: fn_0095e14b(c); return true;
    case 0x95e150: fn_0095e150(c); return true;
    case 0x95e154: fn_0095e154(c); return true;
    case 0x95e16a: fn_0095e16a(c); return true;
    case 0x95e16e: fn_0095e16e(c); return true;
    case 0x95e176: fn_0095e176(c); return true;
    case 0x95e17c: fn_0095e17c(c); return true;
    case 0x95e180: fn_0095e180(c); return true;
    case 0x95e188: fn_0095e188(c); return true;
    case 0x95e190: fn_0095e190(c); return true;
    case 0x95e1a0: fn_0095e1a0(c); return true;
    case 0x95e1b0: fn_0095e1b0(c); return true;
    case 0x95e1b8: fn_0095e1b8(c); return true;
    case 0x95e1bd: fn_0095e1bd(c); return true;
    case 0x95e1c1: fn_0095e1c1(c); return true;
    case 0x95e1e0: fn_0095e1e0(c); return true;
    case 0x95e1f7: fn_0095e1f7(c); return true;
    case 0x95e200: fn_0095e200(c); return true;
    case 0x95e209: fn_0095e209(c); return true;
    case 0x95e212: fn_0095e212(c); return true;
    case 0x95e216: fn_0095e216(c); return true;
    case 0x95e218: fn_0095e218(c); return true;
    case 0x95e250: fn_0095e250(c); return true;
    case 0x95e257: fn_0095e257(c); return true;
    case 0x95e25c: fn_0095e25c(c); return true;
    case 0x95e26e: fn_0095e26e(c); return true;
    case 0x95e272: fn_0095e272(c); return true;
    case 0x95e278: fn_0095e278(c); return true;
    case 0x95e280: fn_0095e280(c); return true;
    case 0x95e297: fn_0095e297(c); return true;
    case 0x95e2a0: fn_0095e2a0(c); return true;
    case 0x95e2a9: fn_0095e2a9(c); return true;
    case 0x95e2b2: fn_0095e2b2(c); return true;
    case 0x95e2b6: fn_0095e2b6(c); return true;
    case 0x95e2b8: fn_0095e2b8(c); return true;
    case 0x95e2f2: fn_0095e2f2(c); return true;
    case 0x95e2fe: fn_0095e2fe(c); return true;
    case 0x95e303: fn_0095e303(c); return true;
    case 0x95e312: fn_0095e312(c); return true;
    case 0x95e316: fn_0095e316(c); return true;
    case 0x95e31c: fn_0095e31c(c); return true;
    case 0x95e330: fn_0095e330(c); return true;
    case 0x95e360: fn_0095e360(c); return true;
    case 0x95e3c0: fn_0095e3c0(c); return true;
    case 0x95e3c8: fn_0095e3c8(c); return true;
    case 0x95e3cf: fn_0095e3cf(c); return true;
    case 0x95e3d5: fn_0095e3d5(c); return true;
    case 0x95e3d8: fn_0095e3d8(c); return true;
    case 0x95e3e0: fn_0095e3e0(c); return true;
    case 0x95e40b: fn_0095e40b(c); return true;
    case 0x95e41a: fn_0095e41a(c); return true;
    case 0x95e421: fn_0095e421(c); return true;
    case 0x95e428: fn_0095e428(c); return true;
    case 0x95e42a: fn_0095e42a(c); return true;
    case 0x95e42c: fn_0095e42c(c); return true;
    case 0x95e436: fn_0095e436(c); return true;
    case 0x95e450: fn_0095e450(c); return true;
    case 0x95e475: fn_0095e475(c); return true;
    case 0x95e490: fn_0095e490(c); return true;
    case 0x95e49b: fn_0095e49b(c); return true;
    case 0x95e4a4: fn_0095e4a4(c); return true;
    case 0x95e4b4: fn_0095e4b4(c); return true;
    case 0x95e4bd: fn_0095e4bd(c); return true;
    case 0x95e4cc: fn_0095e4cc(c); return true;
    case 0x95e4d2: fn_0095e4d2(c); return true;
    case 0x95e4d6: fn_0095e4d6(c); return true;
    case 0x95e4da: fn_0095e4da(c); return true;
    case 0x95e4e4: fn_0095e4e4(c); return true;
    case 0x95e4ec: fn_0095e4ec(c); return true;
    case 0x95e4fa: fn_0095e4fa(c); return true;
    case 0x95e509: fn_0095e509(c); return true;
    case 0x95e51e: fn_0095e51e(c); return true;
    case 0x95e526: fn_0095e526(c); return true;
    case 0x95e52a: fn_0095e52a(c); return true;
    case 0x95e533: fn_0095e533(c); return true;
    case 0x95e53a: fn_0095e53a(c); return true;
    case 0x95e54b: fn_0095e54b(c); return true;
    case 0x95e560: fn_0095e560(c); return true;
    case 0x95e5a8: fn_0095e5a8(c); return true;
    case 0x95e5b1: fn_0095e5b1(c); return true;
    case 0x95e5d0: fn_0095e5d0(c); return true;
    case 0x95e5f0: fn_0095e5f0(c); return true;
    case 0x95e600: fn_0095e600(c); return true;
    case 0x95e612: fn_0095e612(c); return true;
    case 0x95e614: fn_0095e614(c); return true;
    case 0x95e620: fn_0095e620(c); return true;
    case 0x95e628: fn_0095e628(c); return true;
    case 0x95e62f: fn_0095e62f(c); return true;
    case 0x95e635: fn_0095e635(c); return true;
    case 0x95e638: fn_0095e638(c); return true;
    case 0x95e640: fn_0095e640(c); return true;
    case 0x95e650: fn_0095e650(c); return true;
    case 0x95e659: fn_0095e659(c); return true;
    case 0x95e671: fn_0095e671(c); return true;
    case 0x95e679: fn_0095e679(c); return true;
    case 0x95e691: fn_0095e691(c); return true;
    case 0x95e6b0: fn_0095e6b0(c); return true;
    case 0x95e6ba: fn_0095e6ba(c); return true;
    case 0x95e6c7: fn_0095e6c7(c); return true;
    case 0x95e6cb: fn_0095e6cb(c); return true;
    case 0x95e6d2: fn_0095e6d2(c); return true;
    case 0x95e6d4: fn_0095e6d4(c); return true;
    case 0x95e6dd: fn_0095e6dd(c); return true;
    case 0x95e6e5: fn_0095e6e5(c); return true;
    case 0x95e6eb: fn_0095e6eb(c); return true;
    case 0x95e700: fn_0095e700(c); return true;
    case 0x95e70a: fn_0095e70a(c); return true;
    case 0x95e711: fn_0095e711(c); return true;
    case 0x95e716: fn_0095e716(c); return true;
    case 0x95e71f: fn_0095e71f(c); return true;
    case 0x95e726: fn_0095e726(c); return true;
    case 0x95e72b: fn_0095e72b(c); return true;
    case 0x95e730: fn_0095e730(c); return true;
    case 0x95e741: fn_0095e741(c); return true;
    case 0x95e748: fn_0095e748(c); return true;
    case 0x95e74d: fn_0095e74d(c); return true;
    case 0x95e755: fn_0095e755(c); return true;
    case 0x95e75c: fn_0095e75c(c); return true;
    case 0x95e76c: fn_0095e76c(c); return true;
    case 0x95e773: fn_0095e773(c); return true;
    case 0x95e778: fn_0095e778(c); return true;
    case 0x95e77f: fn_0095e77f(c); return true;
    case 0x95e789: fn_0095e789(c); return true;
    case 0x95e791: fn_0095e791(c); return true;
    case 0x95e79d: fn_0095e79d(c); return true;
    case 0x95e7b5: fn_0095e7b5(c); return true;
    case 0x95e7bc: fn_0095e7bc(c); return true;
    case 0x95e7d0: fn_0095e7d0(c); return true;
    case 0x95e7e0: fn_0095e7e0(c); return true;
    case 0x95e7ec: fn_0095e7ec(c); return true;
    case 0x95e7fb: fn_0095e7fb(c); return true;
    case 0x95e800: fn_0095e800(c); return true;
    case 0x95e808: fn_0095e808(c); return true;
    case 0x95e80f: fn_0095e80f(c); return true;
    case 0x95e814: fn_0095e814(c); return true;
    case 0x95e81c: fn_0095e81c(c); return true;
    case 0x95e830: fn_0095e830(c); return true;
    case 0x95e854: fn_0095e854(c); return true;
    case 0x95e862: fn_0095e862(c); return true;
    case 0x95e877: fn_0095e877(c); return true;
    case 0x95e882: fn_0095e882(c); return true;
    case 0x95e889: fn_0095e889(c); return true;
    case 0x95e88e: fn_0095e88e(c); return true;
    case 0x95e892: fn_0095e892(c); return true;
    case 0x95e8a8: fn_0095e8a8(c); return true;
    case 0x95e8ac: fn_0095e8ac(c); return true;
    case 0x95e8b4: fn_0095e8b4(c); return true;
    case 0x95e8c0: fn_0095e8c0(c); return true;
    case 0x95e8e0: fn_0095e8e0(c); return true;
    case 0x95e8fe: fn_0095e8fe(c); return true;
    case 0x95e903: fn_0095e903(c); return true;
    case 0x95e90a: fn_0095e90a(c); return true;
    case 0x95e91d: fn_0095e91d(c); return true;
    case 0x95e926: fn_0095e926(c); return true;
    case 0x95e928: fn_0095e928(c); return true;
    case 0x95e92a: fn_0095e92a(c); return true;
    case 0x95e92c: fn_0095e92c(c); return true;
    case 0x95e950: fn_0095e950(c); return true;
    case 0x95e95f: fn_0095e95f(c); return true;
    case 0x95e963: fn_0095e963(c); return true;
    case 0x95e96f: fn_0095e96f(c); return true;
    case 0x95e979: fn_0095e979(c); return true;
    case 0x95e980: fn_0095e980(c); return true;
    case 0x95e987: fn_0095e987(c); return true;
    case 0x95e98e: fn_0095e98e(c); return true;
    case 0x95e9a8: fn_0095e9a8(c); return true;
    case 0x95e9ad: fn_0095e9ad(c); return true;
    case 0x95e9c0: fn_0095e9c0(c); return true;
    case 0x95e9c8: fn_0095e9c8(c); return true;
    case 0x95e9df: fn_0095e9df(c); return true;
    case 0x95e9e9: fn_0095e9e9(c); return true;
    case 0x95e9f9: fn_0095e9f9(c); return true;
    case 0x95ea01: fn_0095ea01(c); return true;
    case 0x95ea08: fn_0095ea08(c); return true;
    case 0x95ea0c: fn_0095ea0c(c); return true;
    case 0x95ea20: fn_0095ea20(c); return true;
    case 0x95ea45: fn_0095ea45(c); return true;
    case 0x95ea60: fn_0095ea60(c); return true;
    case 0x95ea6b: fn_0095ea6b(c); return true;
    case 0x95ea74: fn_0095ea74(c); return true;
    case 0x95ea84: fn_0095ea84(c); return true;
    case 0x95ea8d: fn_0095ea8d(c); return true;
    case 0x95ea9c: fn_0095ea9c(c); return true;
    case 0x95eaa2: fn_0095eaa2(c); return true;
    case 0x95eaa6: fn_0095eaa6(c); return true;
    case 0x95eaaa: fn_0095eaaa(c); return true;
    case 0x95eab4: fn_0095eab4(c); return true;
    case 0x95eabc: fn_0095eabc(c); return true;
    case 0x95eaca: fn_0095eaca(c); return true;
    case 0x95ead9: fn_0095ead9(c); return true;
    case 0x95eaee: fn_0095eaee(c); return true;
    case 0x95eaf6: fn_0095eaf6(c); return true;
    case 0x95eafa: fn_0095eafa(c); return true;
    case 0x95eb03: fn_0095eb03(c); return true;
    case 0x95eb0a: fn_0095eb0a(c); return true;
    case 0x95eb1b: fn_0095eb1b(c); return true;
    case 0x95eb30: fn_0095eb30(c); return true;
    case 0x95eb3d: fn_0095eb3d(c); return true;
    case 0x95eb48: fn_0095eb48(c); return true;
    case 0x95eb50: fn_0095eb50(c); return true;
    case 0x95eb7d: fn_0095eb7d(c); return true;
    case 0x95eb96: fn_0095eb96(c); return true;
    case 0x95ebb8: fn_0095ebb8(c); return true;
    case 0x95ebd0: fn_0095ebd0(c); return true;
    case 0x95ebde: fn_0095ebde(c); return true;
    case 0x95ebeb: fn_0095ebeb(c); return true;
    case 0x95ebff: fn_0095ebff(c); return true;
    case 0x95ec06: fn_0095ec06(c); return true;
    case 0x95ec0e: fn_0095ec0e(c); return true;
    case 0x95ec15: fn_0095ec15(c); return true;
    case 0x95ec1b: fn_0095ec1b(c); return true;
    case 0x95ec23: fn_0095ec23(c); return true;
    case 0x95ec2b: fn_0095ec2b(c); return true;
    case 0x95ec40: fn_0095ec40(c); return true;
    case 0x95ec49: fn_0095ec49(c); return true;
    case 0x95ec55: fn_0095ec55(c); return true;
    case 0x95ec60: fn_0095ec60(c); return true;
    case 0x95ec6b: fn_0095ec6b(c); return true;
    case 0x95ec73: fn_0095ec73(c); return true;
    case 0x95ec78: fn_0095ec78(c); return true;
    case 0x95ec7b: fn_0095ec7b(c); return true;
    case 0x95ec83: fn_0095ec83(c); return true;
    case 0x95ec88: fn_0095ec88(c); return true;
    case 0x95ec8b: fn_0095ec8b(c); return true;
    case 0x95ecaf: fn_0095ecaf(c); return true;
    case 0x95ecb8: fn_0095ecb8(c); return true;
    case 0x95ecbb: fn_0095ecbb(c); return true;
    case 0x95ecc0: fn_0095ecc0(c); return true;
    case 0x95ecc9: fn_0095ecc9(c); return true;
    case 0x95ecd0: fn_0095ecd0(c); return true;
    case 0x95ecdf: fn_0095ecdf(c); return true;
    case 0x95ece4: fn_0095ece4(c); return true;
    case 0x95ece7: fn_0095ece7(c); return true;
    case 0x95ecf5: fn_0095ecf5(c); return true;
    case 0x95ecfe: fn_0095ecfe(c); return true;
    case 0x95ed0a: fn_0095ed0a(c); return true;
    case 0x95ed15: fn_0095ed15(c); return true;
    case 0x95ed1e: fn_0095ed1e(c); return true;
    case 0x95ed2c: fn_0095ed2c(c); return true;
    case 0x95ed3b: fn_0095ed3b(c); return true;
    case 0x95ed44: fn_0095ed44(c); return true;
    case 0x95ed49: fn_0095ed49(c); return true;
    case 0x95ed4c: fn_0095ed4c(c); return true;
    case 0x95ed59: fn_0095ed59(c); return true;
    case 0x95ed60: fn_0095ed60(c); return true;
    case 0x95ed74: fn_0095ed74(c); return true;
    case 0x95ed7b: fn_0095ed7b(c); return true;
    case 0x95ed90: fn_0095ed90(c); return true;
    case 0x95edc2: fn_0095edc2(c); return true;
    case 0x95edcb: fn_0095edcb(c); return true;
    case 0x95edd2: fn_0095edd2(c); return true;
    case 0x95edf8: fn_0095edf8(c); return true;
    case 0x95edfc: fn_0095edfc(c); return true;
    case 0x95ee10: fn_0095ee10(c); return true;
    case 0x95ee1f: fn_0095ee1f(c); return true;
    case 0x95ee25: fn_0095ee25(c); return true;
    case 0x95ee3b: fn_0095ee3b(c); return true;
    case 0x95ee40: fn_0095ee40(c); return true;
    case 0x95ee43: fn_0095ee43(c); return true;
    case 0x95ee4c: fn_0095ee4c(c); return true;
    case 0x95ee51: fn_0095ee51(c); return true;
    case 0x95ee53: fn_0095ee53(c); return true;
    case 0x95ee55: fn_0095ee55(c); return true;
    case 0x95ee6b: fn_0095ee6b(c); return true;
    case 0x95ee6f: fn_0095ee6f(c); return true;
    case 0x95ee73: fn_0095ee73(c); return true;
    case 0x95ee82: fn_0095ee82(c); return true;
    case 0x95ee86: fn_0095ee86(c); return true;
    case 0x95ee8e: fn_0095ee8e(c); return true;
    case 0x95ee93: fn_0095ee93(c); return true;
    case 0x95ee97: fn_0095ee97(c); return true;
    case 0x95eea4: fn_0095eea4(c); return true;
    case 0x95eeab: fn_0095eeab(c); return true;
    case 0x95eeb6: fn_0095eeb6(c); return true;
    case 0x95eebf: fn_0095eebf(c); return true;
    case 0x95eec4: fn_0095eec4(c); return true;
    case 0x95eec8: fn_0095eec8(c); return true;
    case 0x95eecd: fn_0095eecd(c); return true;
    case 0x95eed1: fn_0095eed1(c); return true;
    case 0x95eee0: fn_0095eee0(c); return true;
    case 0x95ef0e: fn_0095ef0e(c); return true;
    case 0x95ef15: fn_0095ef15(c); return true;
    case 0x95ef1e: fn_0095ef1e(c); return true;
    case 0x95ef29: fn_0095ef29(c); return true;
    case 0x95ef3e: fn_0095ef3e(c); return true;
    case 0x95ef45: fn_0095ef45(c); return true;
    case 0x95ef4d: fn_0095ef4d(c); return true;
    case 0x95ef54: fn_0095ef54(c); return true;
    case 0x95ef5e: fn_0095ef5e(c); return true;
    case 0x95ef66: fn_0095ef66(c); return true;
    case 0x95ef6d: fn_0095ef6d(c); return true;
    case 0x95ef7d: fn_0095ef7d(c); return true;
    case 0x95efa4: fn_0095efa4(c); return true;
    case 0x95efa8: fn_0095efa8(c); return true;
    case 0x95efb9: fn_0095efb9(c); return true;
    case 0x95efc1: fn_0095efc1(c); return true;
    case 0x95efc8: fn_0095efc8(c); return true;
    case 0x95efce: fn_0095efce(c); return true;
    case 0x95eff3: fn_0095eff3(c); return true;
    case 0x95effb: fn_0095effb(c); return true;
    case 0x95f000: fn_0095f000(c); return true;
    case 0x95f00f: fn_0095f00f(c); return true;
    case 0x95f013: fn_0095f013(c); return true;
    case 0x95f01b: fn_0095f01b(c); return true;
    case 0x95f020: fn_0095f020(c); return true;
    case 0x95f024: fn_0095f024(c); return true;
    case 0x95f031: fn_0095f031(c); return true;
    case 0x95f038: fn_0095f038(c); return true;
    case 0x95f040: fn_0095f040(c); return true;
    case 0x95f050: fn_0095f050(c); return true;
    case 0x95f058: fn_0095f058(c); return true;
    case 0x95f064: fn_0095f064(c); return true;
    case 0x95f069: fn_0095f069(c); return true;
    case 0x95f06e: fn_0095f06e(c); return true;
    case 0x95f07d: fn_0095f07d(c); return true;
    case 0x95f085: fn_0095f085(c); return true;
    case 0x95f092: fn_0095f092(c); return true;
    case 0x95f096: fn_0095f096(c); return true;
    case 0x95f0a2: fn_0095f0a2(c); return true;
    case 0x95f0a6: fn_0095f0a6(c); return true;
    case 0x95f0af: fn_0095f0af(c); return true;
    case 0x95f0b5: fn_0095f0b5(c); return true;
    case 0x95f0be: fn_0095f0be(c); return true;
    case 0x95f0c1: fn_0095f0c1(c); return true;
    case 0x95f0c3: fn_0095f0c3(c); return true;
    case 0x95f0d9: fn_0095f0d9(c); return true;
    case 0x95f0e0: fn_0095f0e0(c); return true;
    case 0x95f0fb: fn_0095f0fb(c); return true;
    case 0x95f104: fn_0095f104(c); return true;
    case 0x95f109: fn_0095f109(c); return true;
    case 0x95f110: fn_0095f110(c); return true;
    case 0x95f116: fn_0095f116(c); return true;
    case 0x95f121: fn_0095f121(c); return true;
    case 0x95f12d: fn_0095f12d(c); return true;
    case 0x95f132: fn_0095f132(c); return true;
    case 0x95f135: fn_0095f135(c); return true;
    case 0x95f143: fn_0095f143(c); return true;
    case 0x95f14a: fn_0095f14a(c); return true;
    case 0x95f156: fn_0095f156(c); return true;
    case 0x95f15d: fn_0095f15d(c); return true;
    case 0x95f168: fn_0095f168(c); return true;
    case 0x95f16f: fn_0095f16f(c); return true;
    case 0x95f173: fn_0095f173(c); return true;
    case 0x95f17b: fn_0095f17b(c); return true;
    case 0x95f180: fn_0095f180(c); return true;
    case 0x95f18b: fn_0095f18b(c); return true;
    case 0x95f192: fn_0095f192(c); return true;
    case 0x95f1a0: fn_0095f1a0(c); return true;
    case 0x95f1a7: fn_0095f1a7(c); return true;
    case 0x95f1b3: fn_0095f1b3(c); return true;
    case 0x95f1c9: fn_0095f1c9(c); return true;
    case 0x95f1ef: fn_0095f1ef(c); return true;
    case 0x95f220: fn_0095f220(c); return true;
    case 0x95f241: fn_0095f241(c); return true;
    case 0x95f248: fn_0095f248(c); return true;
    case 0x95f250: fn_0095f250(c); return true;
    case 0x95f25e: fn_0095f25e(c); return true;
    case 0x95f269: fn_0095f269(c); return true;
    case 0x95f271: fn_0095f271(c); return true;
    case 0x95f27d: fn_0095f27d(c); return true;
    case 0x95f284: fn_0095f284(c); return true;
    case 0x95f292: fn_0095f292(c); return true;
    case 0x95f299: fn_0095f299(c); return true;
    case 0x95f2a0: fn_0095f2a0(c); return true;
    case 0x95f2af: fn_0095f2af(c); return true;
    case 0x95f2bb: fn_0095f2bb(c); return true;
    case 0x95f2d1: fn_0095f2d1(c); return true;
    case 0x95f2f6: fn_0095f2f6(c); return true;
    case 0x95f330: fn_0095f330(c); return true;
    case 0x95f33d: fn_0095f33d(c); return true;
    case 0x95f342: fn_0095f342(c); return true;
    case 0x95f346: fn_0095f346(c); return true;
    case 0x95f34f: fn_0095f34f(c); return true;
    case 0x95f356: fn_0095f356(c); return true;
    case 0x95f363: fn_0095f363(c); return true;
    case 0x95f380: fn_0095f380(c); return true;
    case 0x95f390: fn_0095f390(c); return true;
    case 0x95f3c3: fn_0095f3c3(c); return true;
    case 0x95f3c8: fn_0095f3c8(c); return true;
    case 0x95f3cf: fn_0095f3cf(c); return true;
    case 0x95f3d5: fn_0095f3d5(c); return true;
    case 0x95f3de: fn_0095f3de(c); return true;
    case 0x95f3e1: fn_0095f3e1(c); return true;
    case 0x95f3f9: fn_0095f3f9(c); return true;
    case 0x95f3fc: fn_0095f3fc(c); return true;
    case 0x95f40b: fn_0095f40b(c); return true;
    case 0x95f420: fn_0095f420(c); return true;
    case 0x95f428: fn_0095f428(c); return true;
    case 0x95f42f: fn_0095f42f(c); return true;
    case 0x95f435: fn_0095f435(c); return true;
    case 0x95f438: fn_0095f438(c); return true;
    case 0x95f43e: fn_0095f43e(c); return true;
    case 0x95f448: fn_0095f448(c); return true;
    case 0x95f458: fn_0095f458(c); return true;
    case 0x95f468: fn_0095f468(c); return true;
    case 0x95f47e: fn_0095f47e(c); return true;
    case 0x95f488: fn_0095f488(c); return true;
    case 0x95f498: fn_0095f498(c); return true;
    case 0x95f4a8: fn_0095f4a8(c); return true;
    case 0x95f4be: fn_0095f4be(c); return true;
    case 0x95f4cc: fn_0095f4cc(c); return true;
    case 0x95f4d0: fn_0095f4d0(c); return true;
    case 0x95f4d6: fn_0095f4d6(c); return true;
    case 0x95f4dc: fn_0095f4dc(c); return true;
    case 0x95f4e8: fn_0095f4e8(c); return true;
    case 0x95f4e9: fn_0095f4e9(c); return true;
    case 0x95f516: fn_0095f516(c); return true;
    case 0x95f532: fn_0095f532(c); return true;
    case 0x95f539: fn_0095f539(c); return true;
    case 0x95f54b: fn_0095f54b(c); return true;
    case 0x95f5a1: fn_0095f5a1(c); return true;
    case 0x95f5aa: fn_0095f5aa(c); return true;
    case 0x95f5bb: fn_0095f5bb(c); return true;
    case 0x95f5bc: fn_0095f5bc(c); return true;
    case 0x95f5c6: fn_0095f5c6(c); return true;
    case 0x95f5d1: fn_0095f5d1(c); return true;
    case 0x95f5d9: fn_0095f5d9(c); return true;
    case 0x95f5db: fn_0095f5db(c); return true;
    case 0x95f5df: fn_0095f5df(c); return true;
    case 0x95f5e4: fn_0095f5e4(c); return true;
    case 0x95f5ee: fn_0095f5ee(c); return true;
    case 0x95f5f6: fn_0095f5f6(c); return true;
    case 0x95f5f8: fn_0095f5f8(c); return true;
    case 0x95f63e: fn_0095f63e(c); return true;
    case 0x95f64a: fn_0095f64a(c); return true;
    case 0x95f654: fn_0095f654(c); return true;
    case 0x95f655: fn_0095f655(c); return true;
    case 0x95f65c: fn_0095f65c(c); return true;
    case 0x95f661: fn_0095f661(c); return true;
    case 0x95f66e: fn_0095f66e(c); return true;
    case 0x95f670: fn_0095f670(c); return true;
    case 0x95f677: fn_0095f677(c); return true;
    case 0x95f681: fn_0095f681(c); return true;
    case 0x95f6a1: fn_0095f6a1(c); return true;
    case 0x95f6aa: fn_0095f6aa(c); return true;
    case 0x95f6b5: fn_0095f6b5(c); return true;
    case 0x95f6ba: fn_0095f6ba(c); return true;
    case 0x95f6be: fn_0095f6be(c); return true;
    case 0x95f6c6: fn_0095f6c6(c); return true;
    case 0x95f6ca: fn_0095f6ca(c); return true;
    case 0x95f6d2: fn_0095f6d2(c); return true;
    case 0x95f6df: fn_0095f6df(c); return true;
    case 0x95f6eb: fn_0095f6eb(c); return true;
    case 0x95f6ff: fn_0095f6ff(c); return true;
    case 0x95f70a: fn_0095f70a(c); return true;
    case 0x95f710: fn_0095f710(c); return true;
    case 0x95f715: fn_0095f715(c); return true;
    case 0x95f718: fn_0095f718(c); return true;
    case 0x95f71f: fn_0095f71f(c); return true;
    case 0x95f721: fn_0095f721(c); return true;
    case 0x95f72c: fn_0095f72c(c); return true;
    case 0x95f737: fn_0095f737(c); return true;
    case 0x95f742: fn_0095f742(c); return true;
    case 0x95f74d: fn_0095f74d(c); return true;
    case 0x95f756: fn_0095f756(c); return true;
    case 0x95f75e: fn_0095f75e(c); return true;
    case 0x95f765: fn_0095f765(c); return true;
    case 0x95f76b: fn_0095f76b(c); return true;
    case 0x95f76c: fn_0095f76c(c); return true;
    case 0x95f772: fn_0095f772(c); return true;
    case 0x95f77c: fn_0095f77c(c); return true;
    case 0x95f7b1: fn_0095f7b1(c); return true;
    case 0x95f7c2: fn_0095f7c2(c); return true;
    case 0x95f7cc: fn_0095f7cc(c); return true;
    case 0x95f7dd: fn_0095f7dd(c); return true;
    case 0x95f7e8: fn_0095f7e8(c); return true;
    case 0x95f7f0: fn_0095f7f0(c); return true;
    case 0x95f7fa: fn_0095f7fa(c); return true;
    case 0x95f802: fn_0095f802(c); return true;
    case 0x95f80d: fn_0095f80d(c); return true;
    case 0x95f817: fn_0095f817(c); return true;
    case 0x95f81c: fn_0095f81c(c); return true;
    case 0x95f825: fn_0095f825(c); return true;
    case 0x95f82b: fn_0095f82b(c); return true;
    case 0x95f830: fn_0095f830(c); return true;
    case 0x95f839: fn_0095f839(c); return true;
    case 0x95f84c: fn_0095f84c(c); return true;
    case 0x95f856: fn_0095f856(c); return true;
    case 0x95f864: fn_0095f864(c); return true;
    case 0x95f86d: fn_0095f86d(c); return true;
    case 0x95f87b: fn_0095f87b(c); return true;
    case 0x95f882: fn_0095f882(c); return true;
    case 0x95f890: fn_0095f890(c); return true;
    case 0x95f896: fn_0095f896(c); return true;
    case 0x95f89a: fn_0095f89a(c); return true;
    case 0x95f89c: fn_0095f89c(c); return true;
    case 0x95f8a6: fn_0095f8a6(c); return true;
    case 0x95f8bc: fn_0095f8bc(c); return true;
    case 0x95f8c9: fn_0095f8c9(c); return true;
    case 0x95f8d3: fn_0095f8d3(c); return true;
    case 0x95f8df: fn_0095f8df(c); return true;
    case 0x95f8ee: fn_0095f8ee(c); return true;
    case 0x95f8f6: fn_0095f8f6(c); return true;
    case 0x95f903: fn_0095f903(c); return true;
    case 0x95f929: fn_0095f929(c); return true;
    case 0x95f93a: fn_0095f93a(c); return true;
    case 0x95f941: fn_0095f941(c); return true;
    case 0x95f94f: fn_0095f94f(c); return true;
    case 0x95f953: fn_0095f953(c); return true;
    case 0x95f95c: fn_0095f95c(c); return true;
    case 0x95f977: fn_0095f977(c); return true;
    case 0x95fa23: fn_0095fa23(c); return true;
    case 0x95fa2d: fn_0095fa2d(c); return true;
    case 0x95fa47: fn_0095fa47(c); return true;
    case 0x95fa4e: fn_0095fa4e(c); return true;
    case 0x95fa55: fn_0095fa55(c); return true;
    case 0x95fa5a: fn_0095fa5a(c); return true;
    case 0x95fa67: fn_0095fa67(c); return true;
    case 0x95fa6a: fn_0095fa6a(c); return true;
    case 0x95fa76: fn_0095fa76(c); return true;
    case 0x95fa87: fn_0095fa87(c); return true;
    case 0x95fa8e: fn_0095fa8e(c); return true;
    case 0x95fa9b: fn_0095fa9b(c); return true;
    case 0x95faa4: fn_0095faa4(c); return true;
    case 0x95fab4: fn_0095fab4(c); return true;
    case 0x95fac6: fn_0095fac6(c); return true;
    case 0x95fad5: fn_0095fad5(c); return true;
    case 0x95fad6: fn_0095fad6(c); return true;
    case 0x95fadb: fn_0095fadb(c); return true;
    case 0x95fb01: fn_0095fb01(c); return true;
    case 0x95fb0c: fn_0095fb0c(c); return true;
    case 0x95fb13: fn_0095fb13(c); return true;
    case 0x95fb1a: fn_0095fb1a(c); return true;
    case 0x95fb1c: fn_0095fb1c(c); return true;
    case 0x95fb1e: fn_0095fb1e(c); return true;
    case 0x95fb44: fn_0095fb44(c); return true;
    case 0x95fb47: fn_0095fb47(c); return true;
    case 0x95fb51: fn_0095fb51(c); return true;
    case 0x95fb59: fn_0095fb59(c); return true;
    case 0x95fb5f: fn_0095fb5f(c); return true;
    case 0x95fb69: fn_0095fb69(c); return true;
    case 0x95fb70: fn_0095fb70(c); return true;
    case 0x95fb74: fn_0095fb74(c); return true;
    case 0x95fba8: fn_0095fba8(c); return true;
    case 0x95fbb6: fn_0095fbb6(c); return true;
    case 0x95fbbb: fn_0095fbbb(c); return true;
    case 0x95fbc6: fn_0095fbc6(c); return true;
    case 0x95fbc8: fn_0095fbc8(c); return true;
    case 0x95fbd0: fn_0095fbd0(c); return true;
    case 0x95fbd9: fn_0095fbd9(c); return true;
    case 0x95fbe5: fn_0095fbe5(c); return true;
    case 0x95fbee: fn_0095fbee(c); return true;
    case 0x95fbf6: fn_0095fbf6(c); return true;
    case 0x95fc04: fn_0095fc04(c); return true;
    case 0x95fc08: fn_0095fc08(c); return true;
    case 0x95fc0e: fn_0095fc0e(c); return true;
    case 0x95fc13: fn_0095fc13(c); return true;
    case 0x95fc15: fn_0095fc15(c); return true;
    case 0x95fc1e: fn_0095fc1e(c); return true;
    case 0x95fc2a: fn_0095fc2a(c); return true;
    case 0x95fc39: fn_0095fc39(c); return true;
    case 0x95fc48: fn_0095fc48(c); return true;
    case 0x95fc52: fn_0095fc52(c); return true;
    case 0x95fc6b: fn_0095fc6b(c); return true;
    case 0x95fc72: fn_0095fc72(c); return true;
    case 0x95fc76: fn_0095fc76(c); return true;
    case 0x95fc7b: fn_0095fc7b(c); return true;
    case 0x95fc81: fn_0095fc81(c); return true;
    case 0x95fc8c: fn_0095fc8c(c); return true;
    case 0x95fc8e: fn_0095fc8e(c); return true;
    case 0x95fc91: fn_0095fc91(c); return true;
    case 0x95fc9d: fn_0095fc9d(c); return true;
    case 0x95fca2: fn_0095fca2(c); return true;
    case 0x95fca9: fn_0095fca9(c); return true;
    case 0x95fcae: fn_0095fcae(c); return true;
    case 0x95fcb2: fn_0095fcb2(c); return true;
    case 0x95fcb7: fn_0095fcb7(c); return true;
    case 0x95fcbe: fn_0095fcbe(c); return true;
    case 0x95fcc5: fn_0095fcc5(c); return true;
    case 0x95fccf: fn_0095fccf(c); return true;
    case 0x95fcd3: fn_0095fcd3(c); return true;
    case 0x95fcdc: fn_0095fcdc(c); return true;
    case 0x95fce7: fn_0095fce7(c); return true;
    case 0x95fcf5: fn_0095fcf5(c); return true;
    case 0x95fcfd: fn_0095fcfd(c); return true;
    case 0x95fd03: fn_0095fd03(c); return true;
    case 0x95fd0c: fn_0095fd0c(c); return true;
    case 0x95fd18: fn_0095fd18(c); return true;
    case 0x95fd1d: fn_0095fd1d(c); return true;
    case 0x95fd24: fn_0095fd24(c); return true;
    case 0x95fd2d: fn_0095fd2d(c); return true;
    case 0x95fd3e: fn_0095fd3e(c); return true;
    case 0x95fd3f: fn_0095fd3f(c); return true;
    case 0x95fd45: fn_0095fd45(c); return true;
    case 0x95fd4c: fn_0095fd4c(c); return true;
    case 0x95fd4f: fn_0095fd4f(c); return true;
    case 0x95fd54: fn_0095fd54(c); return true;
    case 0x95fd5b: fn_0095fd5b(c); return true;
    case 0x95fd5c: fn_0095fd5c(c); return true;
    case 0x95fd68: fn_0095fd68(c); return true;
    case 0x95fd6f: fn_0095fd6f(c); return true;
    case 0x95fd74: fn_0095fd74(c); return true;
    case 0x95fd79: fn_0095fd79(c); return true;
    case 0x95fd7b: fn_0095fd7b(c); return true;
    case 0x95fd7f: fn_0095fd7f(c); return true;
    case 0x95fd87: fn_0095fd87(c); return true;
    case 0x95fd8c: fn_0095fd8c(c); return true;
    case 0x95fd91: fn_0095fd91(c); return true;
    case 0x95fd96: fn_0095fd96(c); return true;
    case 0x95fd9d: fn_0095fd9d(c); return true;
    case 0x95fda2: fn_0095fda2(c); return true;
    case 0x95fda6: fn_0095fda6(c); return true;
    case 0x95fdab: fn_0095fdab(c); return true;
    case 0x95fdb2: fn_0095fdb2(c); return true;
    case 0x95fdb9: fn_0095fdb9(c); return true;
    case 0x95fdc3: fn_0095fdc3(c); return true;
    case 0x95fdc7: fn_0095fdc7(c); return true;
    case 0x95fdd4: fn_0095fdd4(c); return true;
    case 0x95fde2: fn_0095fde2(c); return true;
    case 0x95fde5: fn_0095fde5(c); return true;
    case 0x95fdea: fn_0095fdea(c); return true;
    case 0x95fdeb: fn_0095fdeb(c); return true;
    case 0x95fdf1: fn_0095fdf1(c); return true;
    case 0x95fdf8: fn_0095fdf8(c); return true;
    case 0x95fdfb: fn_0095fdfb(c); return true;
    case 0x95fe00: fn_0095fe00(c); return true;
    case 0x95fe07: fn_0095fe07(c); return true;
    case 0x95fe08: fn_0095fe08(c); return true;
    case 0x95fe17: fn_0095fe17(c); return true;
    case 0x95fe1c: fn_0095fe1c(c); return true;
    case 0x95fe24: fn_0095fe24(c); return true;
    case 0x95fe26: fn_0095fe26(c); return true;
    case 0x95fe2b: fn_0095fe2b(c); return true;
    case 0x95fe32: fn_0095fe32(c); return true;
    case 0x95fe3e: fn_0095fe3e(c); return true;
    case 0x95fe47: fn_0095fe47(c); return true;
    case 0x95fe4f: fn_0095fe4f(c); return true;
    case 0x95fe5b: fn_0095fe5b(c); return true;
    case 0x95fe5f: fn_0095fe5f(c); return true;
    case 0x95fe65: fn_0095fe65(c); return true;
    case 0x95fe68: fn_0095fe68(c); return true;
    case 0x95fe6a: fn_0095fe6a(c); return true;
    case 0x95fe6e: fn_0095fe6e(c); return true;
    case 0x95fe77: fn_0095fe77(c); return true;
    case 0x95fe83: fn_0095fe83(c); return true;
    case 0x95fe92: fn_0095fe92(c); return true;
    case 0x95fea1: fn_0095fea1(c); return true;
    case 0x95feab: fn_0095feab(c); return true;
    case 0x95fec6: fn_0095fec6(c); return true;
    case 0x95fecd: fn_0095fecd(c); return true;
    case 0x95fed2: fn_0095fed2(c); return true;
    case 0x95fed8: fn_0095fed8(c); return true;
    case 0x95fee3: fn_0095fee3(c); return true;
    case 0x95fee4: fn_0095fee4(c); return true;
    case 0x95fee8: fn_0095fee8(c); return true;
    case 0x95fef4: fn_0095fef4(c); return true;
    case 0x95fefb: fn_0095fefb(c); return true;
    case 0x95ff00: fn_0095ff00(c); return true;
    case 0x95ff05: fn_0095ff05(c); return true;
    case 0x95ff07: fn_0095ff07(c); return true;
    case 0x95ff0b: fn_0095ff0b(c); return true;
    case 0x95ff13: fn_0095ff13(c); return true;
    case 0x95ff18: fn_0095ff18(c); return true;
    case 0x95ff1d: fn_0095ff1d(c); return true;
    case 0x95ff22: fn_0095ff22(c); return true;
    case 0x95ff29: fn_0095ff29(c); return true;
    case 0x95ff2e: fn_0095ff2e(c); return true;
    case 0x95ff32: fn_0095ff32(c); return true;
    case 0x95ff37: fn_0095ff37(c); return true;
    case 0x95ff3e: fn_0095ff3e(c); return true;
    case 0x95ff45: fn_0095ff45(c); return true;
    case 0x95ff4f: fn_0095ff4f(c); return true;
    case 0x95ff53: fn_0095ff53(c); return true;
    case 0x95ff60: fn_0095ff60(c); return true;
    case 0x95ff6e: fn_0095ff6e(c); return true;
    case 0x95ff71: fn_0095ff71(c); return true;
    case 0x95ff76: fn_0095ff76(c); return true;
    case 0x95ff77: fn_0095ff77(c); return true;
    case 0x95ff7d: fn_0095ff7d(c); return true;
    case 0x95ff84: fn_0095ff84(c); return true;
    case 0x95ff87: fn_0095ff87(c); return true;
    case 0x95ff8c: fn_0095ff8c(c); return true;
    case 0x95ff93: fn_0095ff93(c); return true;
    case 0x95ff94: fn_0095ff94(c); return true;
    case 0x95ff9e: fn_0095ff9e(c); return true;
    case 0x95ff9f: fn_0095ff9f(c); return true;
    case 0x95ffa9: fn_0095ffa9(c); return true;
    case 0x95ffaa: fn_0095ffaa(c); return true;
    case 0x95ffb4: fn_0095ffb4(c); return true;
    case 0x95ffb5: fn_0095ffb5(c); return true;
    case 0x95ffbf: fn_0095ffbf(c); return true;
    case 0x95ffc0: fn_0095ffc0(c); return true;
    case 0x95ffc9: fn_0095ffc9(c); return true;
    case 0x95ffce: fn_0095ffce(c); return true;
    default: return false;
    }
}
