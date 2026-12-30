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
__attribute__((noinline)) void fn_005b8fe9(X86 *RECOMP_CTX c) {
    {   /* 005b8fe9 ADD ESP,0x4 */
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
    {   /* 005b8fec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf280u);  /* 005b8fed MOV EAX,dword ptr [0xadf280] */
    {   /* 005b8ff2 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b8ff7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b8ffa MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005b8ffc MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005b9000 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9001 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[7]));  /* 005b9002 MOV dword ptr [ECX],EDI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[7]));  /* 005b9004 MOV word ptr [ECX + 0x4],DI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[7]));  /* 005b9008 MOV word ptr [ECX + 0x6],DI */
    {   /* 005b900c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9011u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b900cu; recomp_jump(c, 0x5b9011u); return;
}
__attribute__((noinline)) void fn_005b9011(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005b9011 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005b9016 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9019 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b901b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b901f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x1u));  /* 005b9020 MOV dword ptr [ESP + 0x40],0x1 */
    wr32(c->r[1], (uint32_t)(c->r[7]));  /* 005b9028 MOV dword ptr [ECX],EDI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[7]));  /* 005b902a MOV word ptr [ECX + 0x4],DI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[7]));  /* 005b902e MOV word ptr [ECX + 0x6],DI */
    {   /* 005b9032 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9033 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9038u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9033u; recomp_jump(c, 0x5b9038u); return;
}
__attribute__((noinline)) void fn_005b9038(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b9038 MOV ECX,EBP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0xffffffffu));  /* 005b903a MOV dword ptr [ESP + 0x3c],0xffffffff */
    {   /* 005b9042 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9047u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9042u; recomp_jump(c, 0x5b9047u); return;
}
__attribute__((noinline)) void fn_005b9047(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9047 MOV ECX,EAX */
    {   /* 005b9049 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b904eu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b9049u; recomp_jump(c, 0x5b904eu); return;
}
__attribute__((noinline)) void fn_005b904e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b904e MOV ECX,EBP */
    {   /* 005b9050 CALL 0x5b7f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9055u);
        recomp_call(c, 0x5b7f80u);
    }
    c->eip = 0x5b9050u; recomp_jump(c, 0x5b9055u); return;
}
__attribute__((noinline)) void fn_005b9055(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b9055 MOV ECX,EBP */
    {   /* 005b9057 CALL 0x5b5330 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b905cu);
        recomp_call(c, 0x5b5330u);
    }
    c->eip = 0x5b9057u; recomp_jump(c, 0x5b905cu); return;
}
__attribute__((noinline)) void fn_005b905c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005b905c MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 005b9060 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b9061 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b9062 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b9063 MOV dword ptr FS:[0x0],ECX */
    {   /* 005b906a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005b906b ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b906e RET */
}
__attribute__((noinline)) void fn_005b9070(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005b9070 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005b9076 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9078 PUSH 0x983293 */
        uint32_t v_ = 0x983293u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b907d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005b907e MOV dword ptr FS:[0x0],ESP */
    {   /* 005b9085 SUB ESP,0x68 */
        uint32_t a_ = c->r[4], b_ = 0x68u;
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
    {   /* 005b9088 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9089 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b908a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b908b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b908c PUSH 0x40c */
        uint32_t v_ = 0x40cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9091 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9096u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b9091u; recomp_jump(c, 0x5b9096u); return;
}
__attribute__((noinline)) void fn_005b9096(X86 *RECOMP_CTX c) {
    {   /* 005b9096 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b9098 ADD ESP,0x4 */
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
    {   /* 005b909b CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b909du; recomp_jump(c, 0x5b92a0u); return; }  /* 005b909d JE 0x5b92a0 */
    c->eip = 0x5b909du; recomp_jump(c, 0x5b90a3u); return;
}
__attribute__((noinline)) void fn_005b90a3(X86 *RECOMP_CTX c) {
    {   /* 005b90a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b90a4 PUSH 0xabe8f8 */
        uint32_t v_ = 0xabe8f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b90a9 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b90ae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b90af MOV ECX,EAX */
    {   /* 005b90b1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b90b6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b90b1u; recomp_jump(c, 0x5b90b6u); return;
}
__attribute__((noinline)) void fn_005b90b6(X86 *RECOMP_CTX c) {
    {   /* 005b90b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b90b7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5b90bcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5b90b7u; recomp_jump(c, 0x5b90bcu); return;
}
__attribute__((noinline)) void fn_005b90bc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005b90bc MOV ESI,EAX */
    {   /* 005b90be ADD ESP,0x14 */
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
    {   /* 005b90c1 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b90c3u; recomp_jump(c, 0x5b92a0u); return; }  /* 005b90c3 JE 0x5b92a0 */
    c->eip = 0x5b90c3u; recomp_jump(c, 0x5b90c9u); return;
}
__attribute__((noinline)) void fn_005b90c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005b90c9 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005b90cf MOV EAX,dword ptr [ECX] */
    {   /* 005b90d1 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b90d7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b90d1u; recomp_jump(c, 0x5b90d7u); return;
}
__attribute__((noinline)) void fn_005b90d7(X86 *RECOMP_CTX c) {
    {   /* 005b90d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005b90d8 MOV EDI,EAX */
    {   /* 005b90da PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b90db PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b90dc MOV ECX,EDI */
    {   /* 005b90de CALL 0x51c710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b90e3u);
        recomp_call(c, 0x51c710u);
    }
    c->eip = 0x5b90deu; recomp_jump(c, 0x5b90e3u); return;
}
__attribute__((noinline)) void fn_005b90e3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b90e3 MOV ECX,ESI */
    {   /* 005b90e5 CALL 0x5b79f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b90eau);
        recomp_call(c, 0x5b79f0u);
    }
    c->eip = 0x5b90e5u; recomp_jump(c, 0x5b90eau); return;
}
__attribute__((noinline)) void fn_005b90ea(X86 *RECOMP_CTX c) {
    {   /* 005b90ea PUSH 0x546310 */
        uint32_t v_ = 0x546310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b90ef PUSH 0x472300 */
        uint32_t v_ = 0x472300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b90f4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b90f6 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 005b90f8 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 005b90fc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b90fd CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9102u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x5b90fdu; recomp_jump(c, 0x5b9102u); return;
}
__attribute__((noinline)) void fn_005b9102(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 005b9102 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 005b9106 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b9107 MOV ECX,EDI */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[3]));  /* 005b9109 MOV dword ptr [ESP + 0x84],EBX */
    {   /* 005b9110 CALL 0x517100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9115u);
        recomp_call(c, 0x517100u);
    }
    c->eip = 0x5b9110u; recomp_jump(c, 0x5b9115u); return;
}
__attribute__((noinline)) void fn_005b9115(X86 *RECOMP_CTX c) {
    {   /* 005b9115 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 005b9116 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 005b911a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b911b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b911c CALL 0x547cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9121u);
        recomp_call(c, 0x547cb0u);
    }
    c->eip = 0x5b911cu; recomp_jump(c, 0x5b9121u); return;
}
__attribute__((noinline)) void fn_005b9121(X86 *RECOMP_CTX c) {
    {   /* 005b9121 FSUB float ptr [0xa0ff28] */
        double v_ = (double)rdf32(0xa0ff28u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005b9127 ADD ESP,0x4 */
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
    c->r[1] = c->r[4];  /* 005b912a MOV ECX,ESP */
    {   /* 005b912c FMUL float ptr [0x9f2a90] */
        double v_ = (double)rdf32(0x9f2a90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[4]));  /* 005b9132 MOV dword ptr [ESP + 0x18],ESP */
    {   /* 005b9136 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9137 FSTP float ptr [ESI + 0x880] */
        wrf32((c->r[6] + 0x880u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xadebe0u);  /* 005b913d MOV EAX,dword ptr [0xadebe0] */
    {   /* 005b9142 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9143 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9145 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9149 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b914d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9152u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b914du; recomp_jump(c, 0x5b9152u); return;
}
__attribute__((noinline)) void fn_005b9152(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b9152 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b9157 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b915a MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005b915c MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005b9160 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9161 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x98u), (uint8_t)(0x1u));  /* 005b9162 MOV byte ptr [ESP + 0x98],0x1 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b916a MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b916c MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9170 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9174 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9179u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9174u; recomp_jump(c, 0x5b9179u); return;
}
__attribute__((noinline)) void fn_005b9179(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9179 MOV ECX,ESI */
    wr8((c->r[4] + 0x90u), (uint8_t)((uint8_t)c->r[3]));  /* 005b917b MOV byte ptr [ESP + 0x90],BL */
    {   /* 005b9182 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9187u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9182u; recomp_jump(c, 0x5b9187u); return;
}
__attribute__((noinline)) void fn_005b9187(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x880u));  /* 005b9187 MOV ECX,dword ptr [ESI + 0x880] */
    c->r[5] = c->r[0];  /* 005b918d MOV EBP,EAX */
    {   /* 005b918f PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005b9194 MOV dword ptr [ESP + 0x14],ECX */
    {   /* 005b9198 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b919d MOV ECX,EBP */
    {   /* 005b919f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b91a4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b919fu; recomp_jump(c, 0x5b91a4u); return;
}
__attribute__((noinline)) void fn_005b91a4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005b91a4 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 005b91a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b91a9 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b91ae MOV ECX,EBP */
    {   /* 005b91b0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b91b5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b91b0u; recomp_jump(c, 0x5b91b5u); return;
}
__attribute__((noinline)) void fn_005b91b5(X86 *RECOMP_CTX c) {
    {   /* 005b91b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b91b6 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b91bb MOV ECX,EBP */
    {   /* 005b91bd CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b91c2u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b91bdu; recomp_jump(c, 0x5b91c2u); return;
}
__attribute__((noinline)) void fn_005b91c2(X86 *RECOMP_CTX c) {
    {   /* 005b91c2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 005b91c3 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 005b91c7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b91c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b91ca CALL 0x547cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b91cfu);
        recomp_call(c, 0x547cb0u);
    }
    c->eip = 0x5b91cau; recomp_jump(c, 0x5b91cfu); return;
}
__attribute__((noinline)) void fn_005b91cf(X86 *RECOMP_CTX c) {
    {   /* 005b91cf ADD ESP,0xc */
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
    {   /* 005b91d2 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[7];  /* 005b91d6 MOV ECX,EDI */
    {   /* 005b91d8 CALL 0x517170 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b91ddu);
        recomp_call(c, 0x517170u);
    }
    c->eip = 0x5b91d8u; recomp_jump(c, 0x5b91ddu); return;
}
__attribute__((noinline)) void fn_005b91dd(X86 *RECOMP_CTX c) {
    {   /* 005b91dd FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005b91e1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b91e4 MOV ECX,ESP */
    {   /* 005b91e6 FSUB float ptr [0x9fb130] */
        double v_ = (double)rdf32(0x9fb130u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[4]));  /* 005b91ec MOV dword ptr [ESP + 0x1c],ESP */
    {   /* 005b91f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b91f1 FMUL float ptr [0x9f833c] */
        double v_ = (double)rdf32(0x9f833cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005b91f7 FSTP float ptr [ESI + 0x884] */
        wrf32((c->r[6] + 0x884u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xadec98u);  /* 005b91fd MOV EAX,dword ptr [0xadec98] */
    {   /* 005b9202 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9203 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9205 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9209 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b920d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9212u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b920du; recomp_jump(c, 0x5b9212u); return;
}
__attribute__((noinline)) void fn_005b9212(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b9212 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b9217 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b921a MOV ECX,ESP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 005b921c MOV dword ptr [ESP + 0x20],ESP */
    {   /* 005b9220 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9221 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x98u), (uint8_t)(0x2u));  /* 005b9222 MOV byte ptr [ESP + 0x98],0x2 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b922a MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b922c MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9230 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9234 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9239u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9234u; recomp_jump(c, 0x5b9239u); return;
}
__attribute__((noinline)) void fn_005b9239(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9239 MOV ECX,ESI */
    wr8((c->r[4] + 0x90u), (uint8_t)((uint8_t)c->r[3]));  /* 005b923b MOV byte ptr [ESP + 0x90],BL */
    {   /* 005b9242 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9247u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9242u; recomp_jump(c, 0x5b9247u); return;
}
__attribute__((noinline)) void fn_005b9247(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x884u));  /* 005b9247 MOV ECX,dword ptr [ESI + 0x884] */
    c->r[7] = c->r[0];  /* 005b924d MOV EDI,EAX */
    {   /* 005b924f PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005b9254 MOV dword ptr [ESP + 0x14],ECX */
    {   /* 005b9258 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b925d MOV ECX,EDI */
    {   /* 005b925f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9264u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b925fu; recomp_jump(c, 0x5b9264u); return;
}
__attribute__((noinline)) void fn_005b9264(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005b9264 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 005b9268 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9269 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b926e MOV ECX,EDI */
    {   /* 005b9270 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9275u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9270u; recomp_jump(c, 0x5b9275u); return;
}
__attribute__((noinline)) void fn_005b9275(X86 *RECOMP_CTX c) {
    {   /* 005b9275 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9276 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005b927b MOV ECX,EDI */
    {   /* 005b927d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9282u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b927du; recomp_jump(c, 0x5b9282u); return;
}
__attribute__((noinline)) void fn_005b9282(X86 *RECOMP_CTX c) {
    {   /* 005b9282 PUSH 0x546310 */
        uint32_t v_ = 0x546310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9287 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9289 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 005b928b LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 005b928f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x90u), (uint32_t)(0xffffffffu));  /* 005b9290 MOV dword ptr [ESP + 0x90],0xffffffff */
    {   /* 005b929b CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x5b92a0u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x5b929bu; recomp_jump(c, 0x5b92a0u); return;
}
__attribute__((noinline)) void fn_005b92a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x78u));  /* 005b92a0 MOV ECX,dword ptr [ESP + 0x78] */
    {   /* 005b92a4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005b92a5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005b92a6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005b92a7 MOV dword ptr FS:[0x0],ECX */
    {   /* 005b92ae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005b92af ADD ESP,0x74 */
        uint32_t a_ = c->r[4], b_ = 0x74u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b92b2 RET */
}
__attribute__((noinline)) void fn_005b92c0(X86 *RECOMP_CTX c) {
    {   /* 005b92c0 PUSH 0x40c */
        uint32_t v_ = 0x40cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b92c5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b92cau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5b92c5u; recomp_jump(c, 0x5b92cau); return;
}
__attribute__((noinline)) void fn_005b92ca(X86 *RECOMP_CTX c) {
    {   /* 005b92ca ADD ESP,0x4 */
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
    {   /* 005b92cd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b92cfu; recomp_jump(c, 0x5b9308u); return; }  /* 005b92cf JE 0x5b9308 */
    c->eip = 0x5b92cfu; recomp_jump(c, 0x5b92d1u); return;
}
__attribute__((noinline)) void fn_005b92d1(X86 *RECOMP_CTX c) {
    {   /* 005b92d1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b92d3 PUSH 0xabe8f8 */
        uint32_t v_ = 0xabe8f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b92d8 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b92dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b92df MOV ECX,EAX */
    {   /* 005b92e1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b92e6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5b92e1u; recomp_jump(c, 0x5b92e6u); return;
}
__attribute__((noinline)) void fn_005b92e6(X86 *RECOMP_CTX c) {
    {   /* 005b92e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b92e7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5b92ecu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5b92e7u; recomp_jump(c, 0x5b92ecu); return;
}
__attribute__((noinline)) void fn_005b92ec(X86 *RECOMP_CTX c) {
    {   /* 005b92ec ADD ESP,0x14 */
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
    {   /* 005b92ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b92f1u; recomp_jump(c, 0x5b9308u); return; }  /* 005b92f1 JE 0x5b9308 */
    c->eip = 0x5b92f1u; recomp_jump(c, 0x5b92f3u); return;
}
__attribute__((noinline)) void fn_005b92f3(X86 *RECOMP_CTX c) {
    {   /* 005b92f3 CALL 0x56d100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b92f8u);
        recomp_call(c, 0x56d100u);
    }
    c->eip = 0x5b92f3u; recomp_jump(c, 0x5b92f8u); return;
}
__attribute__((noinline)) void fn_005b92f8(X86 *RECOMP_CTX c) {
    {   /* 005b92f8 CMP AL,0x2 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b92fau; recomp_jump(c, 0x5b9301u); return; }  /* 005b92fa JNE 0x5b9301 */
    c->eip = 0x5b92fau; recomp_jump(c, 0x5b92fcu); return;
}
__attribute__((noinline)) void fn_005b92fc(X86 *RECOMP_CTX c) {
    c->eip = 0x5b92fcu; recomp_jump(c, 0x5b9070u); return;  /* 005b92fc JMP 0x5b9070 */
}
__attribute__((noinline)) void fn_005b9301(X86 *RECOMP_CTX c) {
    wr8(0xae3388u, (uint8_t)(0x0u));  /* 005b9301 MOV byte ptr [0xae3388],0x0 */
    c->eip = 0x5b9301u; recomp_jump(c, 0x5b9308u); return;
}
__attribute__((noinline)) void fn_005b9308(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005b9308 RET */
}
__attribute__((noinline)) void fn_005b9310(X86 *RECOMP_CTX c) {
    {   /* 005b9310 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9312 PUSH 0x9833f3 */
        uint32_t v_ = 0x9833f3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005b9317 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005b931d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005b931e MOV dword ptr FS:[0x0],ESP */
    {   /* 005b9325 SUB ESP,0x78 */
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
    {   /* 005b9328 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9329 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b932a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005b932b MOV ESI,ECX */
    c->r[1] = rd32(0xad51d4u);  /* 005b932d MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005b9333 MOV EAX,dword ptr [ECX] */
    {   /* 005b9335 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9336 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b933cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b9336u; recomp_jump(c, 0x5b933cu); return;
}
__attribute__((noinline)) void fn_005b933c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005b933c MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[0] + 0xe8u));  /* 005b9340 MOV EAX,dword ptr [EAX + 0xe8] */
    {   /* 005b9346 ADD EAX,0xa8 */
        uint32_t a_ = c->r[0], b_ = 0xa8u;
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
    {   /* 005b934b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b934d XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b934f OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005b9352 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b9354 MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 005b9358 MOV dword ptr [ESP + 0x10],EBP */
    wr32((c->r[6] + 0x87cu), (uint32_t)(c->r[3]));  /* 005b935c MOV dword ptr [ESI + 0x87c],EBX */
    if (c->eflags_zf) { c->eip = 0x5b9362u; recomp_jump(c, 0x5b9596u); return; }  /* 005b9362 JE 0x5b9596 */
    c->eip = 0x5b9362u; recomp_jump(c, 0x5b9368u); return;
}
__attribute__((noinline)) void fn_005b9368(X86 *RECOMP_CTX c) {
    {   /* 005b9368 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x5b936bu; recomp_jump(c, 0x5b9375u); return; }  /* 005b936b JNE 0x5b9375 */
    c->eip = 0x5b936bu; recomp_jump(c, 0x5b936du); return;
}
__attribute__((noinline)) void fn_005b936d(X86 *RECOMP_CTX c) {
    {   /* 005b936d CMP dword ptr [EAX],EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b936fu; recomp_jump(c, 0x5b9596u); return; }  /* 005b936f JE 0x5b9596 */
    c->eip = 0x5b936fu; recomp_jump(c, 0x5b9375u); return;
}
__attribute__((noinline)) void fn_005b9375(X86 *RECOMP_CTX c) {
    {   /* 005b9375 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5b9375u; recomp_jump(c, 0x5b9377u); return;
}
__attribute__((noinline)) void fn_005b9377(X86 *RECOMP_CTX c) {
    {   /* 005b9377 CMP dword ptr [EAX],EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b9379u; recomp_jump(c, 0x5b937cu); return; }  /* 005b9379 JE 0x5b937c */
    c->eip = 0x5b9379u; recomp_jump(c, 0x5b937bu); return;
}
__attribute__((noinline)) void fn_005b937b(X86 *RECOMP_CTX c) {
    {   /* 005b937b INC ECX */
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
    c->eip = 0x5b937bu; recomp_jump(c, 0x5b937cu); return;
}
__attribute__((noinline)) void fn_005b937c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 005b937c MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 005b937f CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b9381u; recomp_jump(c, 0x5b9377u); return; }  /* 005b9381 JNE 0x5b9377 */
    c->eip = 0x5b9381u; recomp_jump(c, 0x5b9383u); return;
}
__attribute__((noinline)) void fn_005b9383(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005b9383 MOV EAX,dword ptr [0xade8b8] */
    {   /* 005b9388 SUB ESP,0x8 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005b938b MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005b938f CMP ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[4];  /* 005b9392 MOV ECX,ESP */
    {   /* 005b9394 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9395 MOV word ptr [ECX + 0x6],BX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9399 MOV word ptr [ECX + 0x4],BX */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b939d MOV dword ptr [ECX],EBX */
    {   /* 005b939f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x5b93a0u; recomp_jump(c, 0x5b93e2u); return; }  /* 005b93a0 JNE 0x5b93e2 */
    c->eip = 0x5b93a0u; recomp_jump(c, 0x5b93a2u); return;
}
__attribute__((noinline)) void fn_005b93a2(X86 *RECOMP_CTX c) {
    {   /* 005b93a2 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b93a7u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b93a2u; recomp_jump(c, 0x5b93a7u); return;
}
__attribute__((noinline)) void fn_005b93a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b93a7 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b93ac SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b93af MOV ECX,ESP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 005b93b1 MOV dword ptr [ESP + 0x20],ESP */
    {   /* 005b93b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b93b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[3]));  /* 005b93b7 MOV dword ptr [ESP + 0xa8],EBX */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b93be MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b93c0 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b93c4 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b93c8 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b93cdu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b93c8u; recomp_jump(c, 0x5b93cdu); return;
}
__attribute__((noinline)) void fn_005b93cd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b93cd MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b93cf MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b93d6 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b93dbu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b93d6u; recomp_jump(c, 0x5b93dbu); return;
}
__attribute__((noinline)) void fn_005b93db(X86 *RECOMP_CTX c) {
    {   /* 005b93db PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b93e0u; recomp_jump(c, 0x5b9424u); return;  /* 005b93e0 JMP 0x5b9424 */
}
__attribute__((noinline)) void fn_005b93e2(X86 *RECOMP_CTX c) {
    {   /* 005b93e2 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b93e7u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b93e2u; recomp_jump(c, 0x5b93e7u); return;
}
__attribute__((noinline)) void fn_005b93e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b93e7 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b93ec SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b93ef MOV ECX,ESP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 005b93f1 MOV dword ptr [ESP + 0x20],ESP */
    {   /* 005b93f5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b93f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x1u));  /* 005b93f7 MOV dword ptr [ESP + 0xa8],0x1 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9402 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9404 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9408 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b940c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9411u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b940cu; recomp_jump(c, 0x5b9411u); return;
}
__attribute__((noinline)) void fn_005b9411(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9411 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b9413 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b941a CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b941fu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b941au; recomp_jump(c, 0x5b941fu); return;
}
__attribute__((noinline)) void fn_005b941f(X86 *RECOMP_CTX c) {
    {   /* 005b941f PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5b941fu; recomp_jump(c, 0x5b9424u); return;
}
__attribute__((noinline)) void fn_005b9424(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9424 MOV ECX,EAX */
    {   /* 005b9426 PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b942b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9430u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b942bu; recomp_jump(c, 0x5b9430u); return;
}
__attribute__((noinline)) void fn_005b9430(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005b9430 MOV EAX,dword ptr [ESP + 0x18] */
    c->eip = 0x5b9430u; recomp_jump(c, 0x5b9434u); return;
}
__attribute__((noinline)) void fn_005b9434(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 005b9434 MOV ECX,dword ptr [EAX] */
    {   /* 005b9436 CMP ECX,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 005b9438 MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x5b943cu; recomp_jump(c, 0x5b9582u); return; }  /* 005b943c JE 0x5b9582 */
    c->eip = 0x5b943cu; recomp_jump(c, 0x5b9442u); return;
}
__attribute__((noinline)) void fn_005b9442(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005b9442 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005b9446 CMP dword ptr [ECX + 0x1d0],EBX */
        uint32_t ad_ = (c->r[1] + 0x1d0u);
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
    if (!c->eflags_zf) { c->eip = 0x5b944cu; recomp_jump(c, 0x5b94eau); return; }  /* 005b944c JNE 0x5b94ea */
    c->eip = 0x5b944cu; recomp_jump(c, 0x5b9452u); return;
}
__attribute__((noinline)) void fn_005b9452(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b9452 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005b9456 CALL 0x514290 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b945bu);
        recomp_call(c, 0x514290u);
    }
    c->eip = 0x5b9456u; recomp_jump(c, 0x5b945bu); return;
}
__attribute__((noinline)) void fn_005b945b(X86 *RECOMP_CTX c) {
    {   /* 005b945b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b945du; recomp_jump(c, 0x5b94eau); return; }  /* 005b945d JE 0x5b94ea */
    c->eip = 0x5b945du; recomp_jump(c, 0x5b9463u); return;
}
__attribute__((noinline)) void fn_005b9463(X86 *RECOMP_CTX c) {
    {   /* 005b9463 CMP EBP,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b9465u; recomp_jump(c, 0x5b94eau); return; }  /* 005b9465 JNE 0x5b94ea */
    c->eip = 0x5b9465u; recomp_jump(c, 0x5b946bu); return;
}
__attribute__((noinline)) void fn_005b946b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005b946b MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[2] + 0x1cu));  /* 005b946f MOV EAX,dword ptr [EDX + 0x1c] */
    {   /* 005b9472 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b9474u; recomp_jump(c, 0x5b947bu); return; }  /* 005b9474 JNE 0x5b947b */
    c->eip = 0x5b9474u; recomp_jump(c, 0x5b9476u); return;
}
__attribute__((noinline)) void fn_005b9476(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b9476 MOV EAX,0x9eb416 */
    c->eip = 0x5b9476u; recomp_jump(c, 0x5b947bu); return;
}
__attribute__((noinline)) void fn_005b947b(X86 *RECOMP_CTX c) {
    {   /* 005b947b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xade8b8u);  /* 005b947c MOV EAX,dword ptr [0xade8b8] */
    {   /* 005b9481 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9486 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9489 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b948b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b948f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9490 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9491 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9493 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9497 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b949b CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b94a0u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b949bu; recomp_jump(c, 0x5b94a0u); return;
}
__attribute__((noinline)) void fn_005b94a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b94a0 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b94a5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b94a8 MOV ECX,ESP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[4]));  /* 005b94aa MOV dword ptr [ESP + 0x38],ESP */
    {   /* 005b94ae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b94af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x2u));  /* 005b94b0 MOV dword ptr [ESP + 0xb0],0x2 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b94bb MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b94bd MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b94c1 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b94c5 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b94cau);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b94c5u; recomp_jump(c, 0x5b94cau); return;
}
__attribute__((noinline)) void fn_005b94ca(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b94ca MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b94cc MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b94d3 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b94d8u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b94d3u; recomp_jump(c, 0x5b94d8u); return;
}
__attribute__((noinline)) void fn_005b94d8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b94d8 MOV ECX,EAX */
    {   /* 005b94da CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b94dfu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b94dau; recomp_jump(c, 0x5b94dfu); return;
}
__attribute__((noinline)) void fn_005b94df(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x87cu), (uint32_t)(c->r[3]));  /* 005b94df MOV dword ptr [ESI + 0x87c],EBX */
    c->eip = 0x5b94e5u; recomp_jump(c, 0x5b9570u); return;  /* 005b94e5 JMP 0x5b9570 */
}
__attribute__((noinline)) void fn_005b94ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005b94ea MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005b94ee MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005b94f2 CMP dword ptr [ECX + 0x1d0],EAX */
        uint32_t ad_ = (c->r[1] + 0x1d0u);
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
    if (!c->eflags_zf) { c->eip = 0x5b94f8u; recomp_jump(c, 0x5b9570u); return; }  /* 005b94f8 JNE 0x5b9570 */
    c->eip = 0x5b94f8u; recomp_jump(c, 0x5b94fau); return;
}
__attribute__((noinline)) void fn_005b94fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 005b94fa MOV EAX,dword ptr [EAX + 0x1c] */
    {   /* 005b94fd CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b94ffu; recomp_jump(c, 0x5b9506u); return; }  /* 005b94ff JNE 0x5b9506 */
    c->eip = 0x5b94ffu; recomp_jump(c, 0x5b9501u); return;
}
__attribute__((noinline)) void fn_005b9501(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b9501 MOV EAX,0x9eb416 */
    c->eip = 0x5b9501u; recomp_jump(c, 0x5b9506u); return;
}
__attribute__((noinline)) void fn_005b9506(X86 *RECOMP_CTX c) {
    {   /* 005b9506 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xade8b8u);  /* 005b9507 MOV EAX,dword ptr [0xade8b8] */
    {   /* 005b950c PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9511 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9514 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9516 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b951a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b951b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b951c MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b951e MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9522 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9526 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b952bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9526u; recomp_jump(c, 0x5b952bu); return;
}
__attribute__((noinline)) void fn_005b952b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b952b MOV EAX,dword ptr [0xadf550] */
    {   /* 005b9530 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9533 MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b9535 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b9539 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b953a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x3u));  /* 005b953b MOV dword ptr [ESP + 0xb0],0x3 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9546 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9548 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b954c MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9550 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9555u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9550u; recomp_jump(c, 0x5b9555u); return;
}
__attribute__((noinline)) void fn_005b9555(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9555 MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b9557 MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b955e CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9563u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b955eu; recomp_jump(c, 0x5b9563u); return;
}
__attribute__((noinline)) void fn_005b9563(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9563 MOV ECX,EAX */
    {   /* 005b9565 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b956au);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b9565u; recomp_jump(c, 0x5b956au); return;
}
__attribute__((noinline)) void fn_005b956a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x87cu), (uint32_t)(c->r[5]));  /* 005b956a MOV dword ptr [ESI + 0x87c],EBP */
    c->eip = 0x5b956au; recomp_jump(c, 0x5b9570u); return;
}
__attribute__((noinline)) void fn_005b9570(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b9570 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005b9574 CALL 0x514290 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9579u);
        recomp_call(c, 0x514290u);
    }
    c->eip = 0x5b9574u; recomp_jump(c, 0x5b9579u); return;
}
__attribute__((noinline)) void fn_005b9579(X86 *RECOMP_CTX c) {
    {   /* 005b9579 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005b957b MOV EAX,dword ptr [ESP + 0x18] */
    if (c->eflags_zf) { c->eip = 0x5b957fu; recomp_jump(c, 0x5b9582u); return; }  /* 005b957f JE 0x5b9582 */
    c->eip = 0x5b957fu; recomp_jump(c, 0x5b9581u); return;
}
__attribute__((noinline)) void fn_005b9581(X86 *RECOMP_CTX c) {
    {   /* 005b9581 INC EBP */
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
    c->eip = 0x5b9581u; recomp_jump(c, 0x5b9582u); return;
}
__attribute__((noinline)) void fn_005b9582(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 005b9582 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 005b9585 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b9587 MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_zf) { c->eip = 0x5b958bu; recomp_jump(c, 0x5b9434u); return; }  /* 005b958b JNE 0x5b9434 */
    c->eip = 0x5b958bu; recomp_jump(c, 0x5b9591u); return;
}
__attribute__((noinline)) void fn_005b9591(X86 *RECOMP_CTX c) {
    c->eip = 0x5b9591u; recomp_jump(c, 0x5b9659u); return;  /* 005b9591 JMP 0x5b9659 */
}
__attribute__((noinline)) void fn_005b9596(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 005b9596 MOV EAX,dword ptr [0xad76b4] */
    {   /* 005b959b ADD EAX,0x3c */
        uint32_t a_ = c->r[0], b_ = 0x3cu;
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
    {   /* 005b959e CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b95a0 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x5b95a4u; recomp_jump(c, 0x5b9659u); return; }  /* 005b95a4 JE 0x5b9659 */
    c->eip = 0x5b95a4u; recomp_jump(c, 0x5b95aau); return;
}
__attribute__((noinline)) void fn_005b95aa(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 005b95aa LEA EBX,dword ptr [EBX] */
    c->eip = 0x5b95aau; recomp_jump(c, 0x5b95b0u); return;
}
__attribute__((noinline)) void fn_005b95b0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[0]);  /* 005b95b0 MOV EBP,dword ptr [EAX] */
    {   /* 005b95b2 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b95b4u; recomp_jump(c, 0x5b95d8u); return; }  /* 005b95b4 JE 0x5b95d8 */
    c->eip = 0x5b95b4u; recomp_jump(c, 0x5b95b6u); return;
}
__attribute__((noinline)) void fn_005b95b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x28u));  /* 005b95b6 MOV EAX,dword ptr [EBP + 0x28] */
    {   /* 005b95b9 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b95bbu; recomp_jump(c, 0x5b95c2u); return; }  /* 005b95bb JNE 0x5b95c2 */
    c->eip = 0x5b95bbu; recomp_jump(c, 0x5b95bdu); return;
}
__attribute__((noinline)) void fn_005b95bd(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b95bd MOV EAX,0x9eb416 */
    c->eip = 0x5b95bdu; recomp_jump(c, 0x5b95c2u); return;
}
__attribute__((noinline)) void fn_005b95c2(X86 *RECOMP_CTX c) {
    {   /* 005b95c2 PUSH 0xa1091c */
        uint32_t v_ = 0xa1091cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b95c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b95c8 CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x5b95cdu);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x5b95c8u; recomp_jump(c, 0x5b95cdu); return;
}
__attribute__((noinline)) void fn_005b95cd(X86 *RECOMP_CTX c) {
    {   /* 005b95cd ADD ESP,0x8 */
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
    {   /* 005b95d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b95d2u; recomp_jump(c, 0x5b95e5u); return; }  /* 005b95d2 JE 0x5b95e5 */
    c->eip = 0x5b95d2u; recomp_jump(c, 0x5b95d4u); return;
}
__attribute__((noinline)) void fn_005b95d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005b95d4 MOV EAX,dword ptr [ESP + 0x18] */
    c->eip = 0x5b95d4u; recomp_jump(c, 0x5b95d8u); return;
}
__attribute__((noinline)) void fn_005b95d8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 005b95d8 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 005b95db CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b95dd MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_zf) { c->eip = 0x5b95e1u; recomp_jump(c, 0x5b95b0u); return; }  /* 005b95e1 JNE 0x5b95b0 */
    c->eip = 0x5b95e1u; recomp_jump(c, 0x5b95e3u); return;
}
__attribute__((noinline)) void fn_005b95e3(X86 *RECOMP_CTX c) {
    c->eip = 0x5b95e3u; recomp_jump(c, 0x5b9655u); return;  /* 005b95e3 JMP 0x5b9655 */
}
__attribute__((noinline)) void fn_005b95e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005b95e5 MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 005b95e8 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b95eau; recomp_jump(c, 0x5b95f1u); return; }  /* 005b95ea JNE 0x5b95f1 */
    c->eip = 0x5b95eau; recomp_jump(c, 0x5b95ecu); return;
}
__attribute__((noinline)) void fn_005b95ec(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b95ec MOV EAX,0x9eb416 */
    c->eip = 0x5b95ecu; recomp_jump(c, 0x5b95f1u); return;
}
__attribute__((noinline)) void fn_005b95f1(X86 *RECOMP_CTX c) {
    {   /* 005b95f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xade8b8u);  /* 005b95f2 MOV EAX,dword ptr [0xade8b8] */
    {   /* 005b95f7 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b95fc SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b95ff MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9601 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b9605 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9606 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9607 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9609 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b960d MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9611 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9616u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9611u; recomp_jump(c, 0x5b9616u); return;
}
__attribute__((noinline)) void fn_005b9616(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b9616 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b961b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b961e MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b9620 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b9624 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9625 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x4u));  /* 005b9626 MOV dword ptr [ESP + 0xb0],0x4 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9631 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9633 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9637 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b963b CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9640u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b963bu; recomp_jump(c, 0x5b9640u); return;
}
__attribute__((noinline)) void fn_005b9640(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9640 MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b9642 MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b9649 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b964eu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9649u; recomp_jump(c, 0x5b964eu); return;
}
__attribute__((noinline)) void fn_005b964e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b964e MOV ECX,EAX */
    {   /* 005b9650 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9655u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b9650u; recomp_jump(c, 0x5b9655u); return;
}
__attribute__((noinline)) void fn_005b9655(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 005b9655 MOV EBP,dword ptr [ESP + 0x10] */
    c->eip = 0x5b9655u; recomp_jump(c, 0x5b9659u); return;
}
__attribute__((noinline)) void fn_005b9659(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005b9659 MOV EAX,dword ptr [0xade8b8] */
    {   /* 005b965e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9661 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005b9663 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005b9667 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9668 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9669 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b966b MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b966f MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9673 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9678u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9673u; recomp_jump(c, 0x5b9678u); return;
}
__attribute__((noinline)) void fn_005b9678(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b9678 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b967d SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9680 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b9682 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b9686 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9687 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x5u));  /* 005b9688 MOV dword ptr [ESP + 0xa8],0x5 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9693 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9695 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9699 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b969d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b96a2u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b969du; recomp_jump(c, 0x5b96a2u); return;
}
__attribute__((noinline)) void fn_005b96a2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b96a2 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b96a4 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b96ab CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b96b0u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b96abu; recomp_jump(c, 0x5b96b0u); return;
}
__attribute__((noinline)) void fn_005b96b0(X86 *RECOMP_CTX c) {
    {   /* 005b96b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b96b1 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b96b6 MOV ECX,EAX */
    {   /* 005b96b8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b96bdu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b96b8u; recomp_jump(c, 0x5b96bdu); return;
}
__attribute__((noinline)) void fn_005b96bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005b96bd MOV EAX,dword ptr [0xade8b8] */
    {   /* 005b96c2 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b96c5 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005b96c7 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005b96cb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b96cc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b96cd MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b96cf MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b96d3 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b96d7 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b96dcu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b96d7u; recomp_jump(c, 0x5b96dcu); return;
}
__attribute__((noinline)) void fn_005b96dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b96dc MOV EAX,dword ptr [0xadf550] */
    {   /* 005b96e1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b96e4 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b96e6 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b96ea PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b96eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x6u));  /* 005b96ec MOV dword ptr [ESP + 0xa8],0x6 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b96f7 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b96f9 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b96fd MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9701 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9706u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9701u; recomp_jump(c, 0x5b9706u); return;
}
__attribute__((noinline)) void fn_005b9706(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9706 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b9708 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b970f CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9714u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b970fu; recomp_jump(c, 0x5b9714u); return;
}
__attribute__((noinline)) void fn_005b9714(X86 *RECOMP_CTX c) {
    {   /* 005b9714 DEC EBP */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 005b9715 MOV dword ptr [ESP + 0x1c],EBP */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005b9719 FILD dword ptr [ESP + 0x1c] */
    {   /* 005b971d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b971e MOV ECX,EAX */
    {   /* 005b9720 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b9723 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9728 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b972du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9728u; recomp_jump(c, 0x5b972du); return;
}
__attribute__((noinline)) void fn_005b972d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005b972d MOV EAX,dword ptr [0xade8b8] */
    {   /* 005b9732 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9737 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b973a MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b973c MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b9740 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9741 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9742 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9744 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9748 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b974c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9751u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b974cu; recomp_jump(c, 0x5b9751u); return;
}
__attribute__((noinline)) void fn_005b9751(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b9751 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b9756 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9759 MOV ECX,ESP */
    wr32((c->r[4] + 0xa4u), (uint32_t)(0x7u));  /* 005b975b MOV dword ptr [ESP + 0xa4],0x7 */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9766 MOV dword ptr [ESP + 0x30],ESP */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b976a MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b976c MOV word ptr [ECX + 0x4],BX */
    {   /* 005b9770 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9771 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9772 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9776 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b977bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9776u; recomp_jump(c, 0x5b977bu); return;
}
__attribute__((noinline)) void fn_005b977b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b977b MOV ECX,ESI */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[7]));  /* 005b977d MOV dword ptr [ESP + 0xa4],EDI */
    {   /* 005b9784 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9789u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9784u; recomp_jump(c, 0x5b9789u); return;
}
__attribute__((noinline)) void fn_005b9789(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x87cu)));  /* 005b9789 FILD dword ptr [ESI + 0x87c] */
    c->r[1] = c->r[0];  /* 005b978f MOV ECX,EAX */
    {   /* 005b9791 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b9795 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b979au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b9795u; recomp_jump(c, 0x5b979au); return;
}
__attribute__((noinline)) void fn_005b979a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 005b979a FLD float ptr [ESP + 0x1c] */
    {   /* 005b979e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b97a0 FNSTSW AX */
    {   /* 005b97a2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5b97a5u; recomp_jump(c, 0x5b984au); return; }  /* 005b97a5 JNP 0x5b984a */
    c->eip = 0x5b97a5u; recomp_jump(c, 0x5b97abu); return;
}
__attribute__((noinline)) void fn_005b97ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005b97ab MOV EAX,dword ptr [0xade8b8] */
    {   /* 005b97b0 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b97b3 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005b97b5 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005b97b9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b97ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b97bb MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b97bd MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b97c1 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b97c5 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b97cau);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b97c5u; recomp_jump(c, 0x5b97cau); return;
}
__attribute__((noinline)) void fn_005b97ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b97ca MOV EAX,dword ptr [0xadf550] */
    {   /* 005b97cf SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b97d2 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b97d4 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b97d8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b97d9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x8u));  /* 005b97da MOV dword ptr [ESP + 0xa8],0x8 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b97e5 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b97e7 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b97eb MOV word ptr [ECX + 0x6],BX */
    {   /* 005b97ef CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b97f4u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b97efu; recomp_jump(c, 0x5b97f4u); return;
}
__attribute__((noinline)) void fn_005b97f4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b97f4 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b97f6 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b97fd CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9802u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b97fdu; recomp_jump(c, 0x5b9802u); return;
}
__attribute__((noinline)) void fn_005b9802(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x87cu)));  /* 005b9802 FILD dword ptr [ESI + 0x87c] */
    c->r[5] = c->r[0];  /* 005b9808 MOV EBP,EAX */
    {   /* 005b980a PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b980f MOV ECX,EBP */
    {   /* 005b9811 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b9815 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b981au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b9815u; recomp_jump(c, 0x5b981au); return;
}
__attribute__((noinline)) void fn_005b981a(X86 *RECOMP_CTX c) {
    fset(c, 0, -(ST(c, 0)));  /* 005b981a FCHS */
    {   /* 005b981c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b981d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b9820 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b9825 MOV ECX,EBP */
    {   /* 005b9827 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b982cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9827u; recomp_jump(c, 0x5b982cu); return;
}
__attribute__((noinline)) void fn_005b982c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005b982c MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 005b9830 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9831 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b9836 MOV ECX,EBP */
    {   /* 005b9838 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b983du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9838u; recomp_jump(c, 0x5b983du); return;
}
__attribute__((noinline)) void fn_005b983d(X86 *RECOMP_CTX c) {
    {   /* 005b983d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b983e PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b9843 MOV ECX,EBP */
    {   /* 005b9845 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b984au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9845u; recomp_jump(c, 0x5b984au); return;
}
__attribute__((noinline)) void fn_005b984a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 005b984a MOV EAX,dword ptr [0xad76b4] */
    {   /* 005b984f ADD EAX,0x44 */
        uint32_t a_ = c->r[0], b_ = 0x44u;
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
    {   /* 005b9852 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005b9854 MOV dword ptr [ESP + 0x1c],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 005b9858 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x5b985cu; recomp_jump(c, 0x5b9a4cu); return; }  /* 005b985c JE 0x5b9a4c */
    c->eip = 0x5b985cu; recomp_jump(c, 0x5b9862u); return;
}
__attribute__((noinline)) void fn_005b9862(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[0]);  /* 005b9862 MOV EBP,dword ptr [EAX] */
    {   /* 005b9864 CMP EBP,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 005b9866 MOV dword ptr [ESP + 0x18],EBP */
    if (c->eflags_zf) { c->eip = 0x5b986au; recomp_jump(c, 0x5b9a3du); return; }  /* 005b986a JE 0x5b9a3d */
    c->eip = 0x5b986au; recomp_jump(c, 0x5b9870u); return;
}
__attribute__((noinline)) void fn_005b9870(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005b9870 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005b9874 CMP dword ptr [ECX + 0xe8],EBP */
        uint32_t ad_ = (c->r[1] + 0xe8u);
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
    if (!c->eflags_zf) { c->eip = 0x5b987au; recomp_jump(c, 0x5b9a33u); return; }  /* 005b987a JNE 0x5b9a33 */
    c->eip = 0x5b987au; recomp_jump(c, 0x5b9880u); return;
}
__attribute__((noinline)) void fn_005b9880(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005b9880 MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 005b9883 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b9885u; recomp_jump(c, 0x5b988cu); return; }  /* 005b9885 JNE 0x5b988c */
    c->eip = 0x5b9885u; recomp_jump(c, 0x5b9887u); return;
}
__attribute__((noinline)) void fn_005b9887(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b9887 MOV EAX,0x9eb416 */
    c->eip = 0x5b9887u; recomp_jump(c, 0x5b988cu); return;
}
__attribute__((noinline)) void fn_005b988c(X86 *RECOMP_CTX c) {
    {   /* 005b988c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf398u);  /* 005b988d MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9892 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9897 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b989a MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b989c MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b98a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b98a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b98a2 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b98a4 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b98a8 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b98ac CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b98b1u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b98acu; recomp_jump(c, 0x5b98b1u); return;
}
__attribute__((noinline)) void fn_005b98b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b98b1 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b98b6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b98b9 MOV ECX,ESP */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[4]));  /* 005b98bb MOV dword ptr [ESP + 0x3c],ESP */
    {   /* 005b98bf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b98c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x9u));  /* 005b98c1 MOV dword ptr [ESP + 0xb0],0x9 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b98cc MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b98ce MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b98d2 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b98d6 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b98dbu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b98d6u; recomp_jump(c, 0x5b98dbu); return;
}
__attribute__((noinline)) void fn_005b98db(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b98db MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b98dd MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b98e4 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b98e9u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b98e4u; recomp_jump(c, 0x5b98e9u); return;
}
__attribute__((noinline)) void fn_005b98e9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b98e9 MOV ECX,EAX */
    {   /* 005b98eb CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b98f0u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b98ebu; recomp_jump(c, 0x5b98f0u); return;
}
__attribute__((noinline)) void fn_005b98f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005b98f0 MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 005b98f3 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b98f5u; recomp_jump(c, 0x5b98fcu); return; }  /* 005b98f5 JNE 0x5b98fc */
    c->eip = 0x5b98f5u; recomp_jump(c, 0x5b98f7u); return;
}
__attribute__((noinline)) void fn_005b98f7(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b98f7 MOV EAX,0x9eb416 */
    c->eip = 0x5b98f7u; recomp_jump(c, 0x5b98fcu); return;
}
__attribute__((noinline)) void fn_005b98fc(X86 *RECOMP_CTX c) {
    {   /* 005b98fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf398u);  /* 005b98fd MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9902 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9907 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b990a MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b990c MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b9910 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9911 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9912 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9914 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9918 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b991c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9921u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b991cu; recomp_jump(c, 0x5b9921u); return;
}
__attribute__((noinline)) void fn_005b9921(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b9921 MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9926 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9929 MOV ECX,ESP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[4]));  /* 005b992b MOV dword ptr [ESP + 0x38],ESP */
    {   /* 005b992f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9930 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(0xau));  /* 005b9931 MOV dword ptr [ESP + 0xb0],0xa */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b993c MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b993e MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9942 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9946 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b994bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9946u; recomp_jump(c, 0x5b994bu); return;
}
__attribute__((noinline)) void fn_005b994b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b994b MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b994d MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b9954 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9959u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9954u; recomp_jump(c, 0x5b9959u); return;
}
__attribute__((noinline)) void fn_005b9959(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9959 MOV ECX,EAX */
    {   /* 005b995b CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9960u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b995bu; recomp_jump(c, 0x5b9960u); return;
}
__attribute__((noinline)) void fn_005b9960(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005b9960 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 005b9964 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 005b9968 ADD EBP,0x24 */
        uint32_t a_ = c->r[5], b_ = 0x24u;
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
    {   /* 005b996b PUSH 0x43534544 */
        uint32_t v_ = 0x43534544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x86cu), (uint32_t)(c->r[2]));  /* 005b9970 MOV dword ptr [ESI + 0x86c],EDX */
    c->r[0] = rd32(c->r[5]);  /* 005b9976 MOV EAX,dword ptr [EBP] */
    {   /* 005b9979 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b997a MOV ECX,EBP */
    {   /* 005b997c CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b997fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b997cu; recomp_jump(c, 0x5b997fu); return;
}
__attribute__((noinline)) void fn_005b997f(X86 *RECOMP_CTX c) {
    {   /* 005b997f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b9981u; recomp_jump(c, 0x5b99c3u); return; }  /* 005b9981 JE 0x5b99c3 */
    c->eip = 0x5b9981u; recomp_jump(c, 0x5b9983u); return;
}
__attribute__((noinline)) void fn_005b9983(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 005b9983 MOV EDX,dword ptr [EBP] */
    {   /* 005b9986 PUSH 0x43534544 */
        uint32_t v_ = 0x43534544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b998b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b998c MOV ECX,EBP */
    {   /* 005b998e CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x5b9991u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5b998eu; recomp_jump(c, 0x5b9991u); return;
}
__attribute__((noinline)) void fn_005b9991(X86 *RECOMP_CTX c) {
    {   /* 005b9991 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf5d8u);  /* 005b9992 MOV EAX,dword ptr [0xadf5d8] */
    {   /* 005b9997 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b999c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b999f MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b99a1 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b99a5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b99a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b99a7 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b99a9 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b99ad MOV word ptr [ECX + 0x6],BX */
    {   /* 005b99b1 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b99b6u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b99b1u; recomp_jump(c, 0x5b99b6u); return;
}
__attribute__((noinline)) void fn_005b99b6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xbu));  /* 005b99b6 MOV dword ptr [ESP + 0xa0],0xb */
    c->eip = 0x5b99c1u; recomp_jump(c, 0x5b99f7u); return;  /* 005b99c1 JMP 0x5b99f7 */
}
__attribute__((noinline)) void fn_005b99c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf5d8u);  /* 005b99c3 MOV EAX,dword ptr [0xadf5d8] */
    {   /* 005b99c8 PUSH 0x9f23b8 */
        uint32_t v_ = 0x9f23b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b99cd PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b99d2 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b99d5 MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b99d7 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b99db PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b99dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b99dd MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b99df MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b99e3 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b99e7 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b99ecu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b99e7u; recomp_jump(c, 0x5b99ecu); return;
}
__attribute__((noinline)) void fn_005b99ec(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xa0u), (uint32_t)(0xcu));  /* 005b99ec MOV dword ptr [ESP + 0xa0],0xc */
    c->eip = 0x5b99ecu; recomp_jump(c, 0x5b99f7u); return;
}
__attribute__((noinline)) void fn_005b99f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b99f7 MOV EAX,dword ptr [0xadf398] */
    {   /* 005b99fc SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b99ff MOV ECX,ESP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[4]));  /* 005b9a01 MOV dword ptr [ESP + 0x38],ESP */
    {   /* 005b9a05 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9a06 MOV word ptr [ECX + 0x6],BX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9a0a MOV word ptr [ECX + 0x4],BX */
    {   /* 005b9a0e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9a0f MOV dword ptr [ECX],EBX */
    {   /* 005b9a11 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9a16u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9a11u; recomp_jump(c, 0x5b9a16u); return;
}
__attribute__((noinline)) void fn_005b9a16(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9a16 MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b9a18 MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b9a1f CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9a24u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9a1fu; recomp_jump(c, 0x5b9a24u); return;
}
__attribute__((noinline)) void fn_005b9a24(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9a24 MOV ECX,EAX */
    {   /* 005b9a26 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9a2bu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b9a26u; recomp_jump(c, 0x5b9a2bu); return;
}
__attribute__((noinline)) void fn_005b9a2b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005b9a2b MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 005b9a2f MOV EBP,dword ptr [ESP + 0x18] */
    c->eip = 0x5b9a2fu; recomp_jump(c, 0x5b9a33u); return;
}
__attribute__((noinline)) void fn_005b9a33(X86 *RECOMP_CTX c) {
    {   /* 005b9a33 TEST byte ptr [EBP + 0x70],0x1 */
        uint32_t r_ = (rd8((c->r[5] + 0x70u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b9a37u; recomp_jump(c, 0x5b9a3du); return; }  /* 005b9a37 JE 0x5b9a3d */
    c->eip = 0x5b9a37u; recomp_jump(c, 0x5b9a39u); return;
}
__attribute__((noinline)) void fn_005b9a39(X86 *RECOMP_CTX c) {
    {   /* 005b9a39 INC dword ptr [ESP + 0x10] */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    c->eip = 0x5b9a39u; recomp_jump(c, 0x5b9a3du); return;
}
__attribute__((noinline)) void fn_005b9a3d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 005b9a3d MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 005b9a40 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005b9a42 MOV dword ptr [ESP + 0x1c],EAX */
    if (!c->eflags_zf) { c->eip = 0x5b9a46u; recomp_jump(c, 0x5b9862u); return; }  /* 005b9a46 JNE 0x5b9862 */
    c->eip = 0x5b9a46u; recomp_jump(c, 0x5b9a4cu); return;
}
__attribute__((noinline)) void fn_005b9a4c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b9a4c MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9a51 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9a54 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b9a56 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b9a5a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9a5b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9a5c MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9a5e MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9a62 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9a66 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9a6bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9a66u; recomp_jump(c, 0x5b9a6bu); return;
}
__attribute__((noinline)) void fn_005b9a6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b9a6b MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9a70 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9a73 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9a75 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b9a79 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9a7a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0xdu));  /* 005b9a7b MOV dword ptr [ESP + 0xa8],0xd */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9a86 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9a88 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9a8c MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9a90 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9a95u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9a90u; recomp_jump(c, 0x5b9a95u); return;
}
__attribute__((noinline)) void fn_005b9a95(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9a95 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b9a97 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b9a9e CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9aa3u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9a9eu; recomp_jump(c, 0x5b9aa3u); return;
}
__attribute__((noinline)) void fn_005b9aa3(X86 *RECOMP_CTX c) {
    {   /* 005b9aa3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9aa4 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b9aa9 MOV ECX,EAX */
    {   /* 005b9aab CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9ab0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9aabu; recomp_jump(c, 0x5b9ab0u); return;
}
__attribute__((noinline)) void fn_005b9ab0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b9ab0 MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9ab5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9ab8 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b9aba MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b9abe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9abf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9ac0 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9ac2 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9ac6 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9aca CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9acfu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9acau; recomp_jump(c, 0x5b9acfu); return;
}
__attribute__((noinline)) void fn_005b9acf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b9acf MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9ad4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9ad7 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9ad9 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b9add PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9ade PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0xeu));  /* 005b9adf MOV dword ptr [ESP + 0xa8],0xe */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9aea MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9aec MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9af0 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9af4 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9af9u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9af4u; recomp_jump(c, 0x5b9af9u); return;
}
__attribute__((noinline)) void fn_005b9af9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9af9 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b9afb MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b9b02 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9b07u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9b02u; recomp_jump(c, 0x5b9b07u); return;
}
__attribute__((noinline)) void fn_005b9b07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b9b07 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005b9b0b DEC ECX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 005b9b0c MOV dword ptr [ESP + 0x1c],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005b9b10 FILD dword ptr [ESP + 0x1c] */
    {   /* 005b9b14 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b9b15 MOV ECX,EAX */
    {   /* 005b9b17 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b9b1a PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9b1f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9b24u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9b1fu; recomp_jump(c, 0x5b9b24u); return;
}
__attribute__((noinline)) void fn_005b9b24(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b9b24 MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9b29 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9b2e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9b31 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9b33 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b9b37 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9b38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9b39 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9b3b MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9b3f MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9b43 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9b48u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9b43u; recomp_jump(c, 0x5b9b48u); return;
}
__attribute__((noinline)) void fn_005b9b48(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b9b48 MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9b4d SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9b50 MOV ECX,ESP */
    wr32((c->r[4] + 0xa4u), (uint32_t)(0xfu));  /* 005b9b52 MOV dword ptr [ESP + 0xa4],0xf */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b9b5d MOV dword ptr [ESP + 0x34],ESP */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9b61 MOV dword ptr [ECX],EBX */
    {   /* 005b9b63 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9b64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9b65 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9b69 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9b6d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9b72u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9b6du; recomp_jump(c, 0x5b9b72u); return;
}
__attribute__((noinline)) void fn_005b9b72(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9b72 MOV ECX,ESI */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[7]));  /* 005b9b74 MOV dword ptr [ESP + 0xa4],EDI */
    {   /* 005b9b7b CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9b80u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9b7bu; recomp_jump(c, 0x5b9b80u); return;
}
__attribute__((noinline)) void fn_005b9b80(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x86cu)));  /* 005b9b80 FILD dword ptr [ESI + 0x86c] */
    c->r[1] = c->r[0];  /* 005b9b86 MOV ECX,EAX */
    {   /* 005b9b88 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b9b8c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9b91u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b9b8cu; recomp_jump(c, 0x5b9b91u); return;
}
__attribute__((noinline)) void fn_005b9b91(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 005b9b91 FLD float ptr [ESP + 0x1c] */
    {   /* 005b9b95 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005b9b97 FNSTSW AX */
    {   /* 005b9b99 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5b9b9cu; recomp_jump(c, 0x5b9c41u); return; }  /* 005b9b9c JNP 0x5b9c41 */
    c->eip = 0x5b9b9cu; recomp_jump(c, 0x5b9ba2u); return;
}
__attribute__((noinline)) void fn_005b9ba2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b9ba2 MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9ba7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9baa MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b9bac MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b9bb0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9bb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9bb2 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9bb4 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9bb8 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9bbc CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9bc1u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9bbcu; recomp_jump(c, 0x5b9bc1u); return;
}
__attribute__((noinline)) void fn_005b9bc1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005b9bc1 MOV EAX,dword ptr [0xadf398] */
    {   /* 005b9bc6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9bc9 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9bcb MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b9bcf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9bd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x10u));  /* 005b9bd1 MOV dword ptr [ESP + 0xa8],0x10 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9bdc MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9bde MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9be2 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9be6 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9bebu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9be6u; recomp_jump(c, 0x5b9bebu); return;
}
__attribute__((noinline)) void fn_005b9beb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9beb MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b9bed MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b9bf4 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9bf9u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9bf4u; recomp_jump(c, 0x5b9bf9u); return;
}
__attribute__((noinline)) void fn_005b9bf9(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x86cu)));  /* 005b9bf9 FILD dword ptr [ESI + 0x86c] */
    c->r[5] = c->r[0];  /* 005b9bff MOV EBP,EAX */
    {   /* 005b9c01 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b9c06 MOV ECX,EBP */
    {   /* 005b9c08 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b9c0c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9c11u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5b9c0cu; recomp_jump(c, 0x5b9c11u); return;
}
__attribute__((noinline)) void fn_005b9c11(X86 *RECOMP_CTX c) {
    fset(c, 0, -(ST(c, 0)));  /* 005b9c11 FCHS */
    {   /* 005b9c13 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9c14 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b9c17 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b9c1c MOV ECX,EBP */
    {   /* 005b9c1e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9c23u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9c1eu; recomp_jump(c, 0x5b9c23u); return;
}
__attribute__((noinline)) void fn_005b9c23(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005b9c23 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 005b9c27 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9c28 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b9c2d MOV ECX,EBP */
    {   /* 005b9c2f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9c34u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9c2fu; recomp_jump(c, 0x5b9c34u); return;
}
__attribute__((noinline)) void fn_005b9c34(X86 *RECOMP_CTX c) {
    {   /* 005b9c34 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9c35 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b9c3a MOV ECX,EBP */
    {   /* 005b9c3c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9c41u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9c3cu; recomp_jump(c, 0x5b9c41u); return;
}
__attribute__((noinline)) void fn_005b9c41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005b9c41 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[0] + 0xe8u));  /* 005b9c45 MOV EAX,dword ptr [EAX + 0xe8] */
    {   /* 005b9c4b ADD EAX,0x8c */
        uint32_t a_ = c->r[0], b_ = 0x8cu;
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
    {   /* 005b9c50 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b9c52 MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 005b9c56 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x5b9c5au; recomp_jump(c, 0x5b9ea7u); return; }  /* 005b9c5a JE 0x5b9ea7 */
    c->eip = 0x5b9c5au; recomp_jump(c, 0x5b9c60u); return;
}
__attribute__((noinline)) void fn_005b9c60(X86 *RECOMP_CTX c) {
    {   /* 005b9c60 CMP dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x5b9c63u; recomp_jump(c, 0x5b9c6du); return; }  /* 005b9c63 JNE 0x5b9c6d */
    c->eip = 0x5b9c63u; recomp_jump(c, 0x5b9c65u); return;
}
__attribute__((noinline)) void fn_005b9c65(X86 *RECOMP_CTX c) {
    {   /* 005b9c65 CMP dword ptr [EAX],EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b9c67u; recomp_jump(c, 0x5b9ea7u); return; }  /* 005b9c67 JE 0x5b9ea7 */
    c->eip = 0x5b9c67u; recomp_jump(c, 0x5b9c6du); return;
}
__attribute__((noinline)) void fn_005b9c6d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005b9c6d MOV EAX,dword ptr [ESP + 0x18] */
    c->eip = 0x5b9c6du; recomp_jump(c, 0x5b9c71u); return;
}
__attribute__((noinline)) void fn_005b9c71(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[0]);  /* 005b9c71 MOV EBP,dword ptr [EAX] */
    {   /* 005b9c73 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5b9c75u; recomp_jump(c, 0x5b9e96u); return; }  /* 005b9c75 JE 0x5b9e96 */
    c->eip = 0x5b9c75u; recomp_jump(c, 0x5b9c7bu); return;
}
__attribute__((noinline)) void fn_005b9c7b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005b9c7b MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005b9c7f CMP dword ptr [ECX + 0x1c8],EBX */
        uint32_t ad_ = (c->r[1] + 0x1c8u);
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
    if (!c->eflags_zf) { c->eip = 0x5b9c85u; recomp_jump(c, 0x5b9d79u); return; }  /* 005b9c85 JNE 0x5b9d79 */
    c->eip = 0x5b9c85u; recomp_jump(c, 0x5b9c8bu); return;
}
__attribute__((noinline)) void fn_005b9c8b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b9c8b MOV ECX,EBP */
    {   /* 005b9c8d CALL 0x5153f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9c92u);
        recomp_call(c, 0x5153f0u);
    }
    c->eip = 0x5b9c8du; recomp_jump(c, 0x5b9c92u); return;
}
__attribute__((noinline)) void fn_005b9c92(X86 *RECOMP_CTX c) {
    {   /* 005b9c92 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b9c94u; recomp_jump(c, 0x5b9d79u); return; }  /* 005b9c94 JE 0x5b9d79 */
    c->eip = 0x5b9c94u; recomp_jump(c, 0x5b9c9au); return;
}
__attribute__((noinline)) void fn_005b9c9a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005b9c9a MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 005b9c9e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b9c9f MOV ECX,EBP */
    {   /* 005b9ca1 CALL 0x515410 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9ca6u);
        recomp_call(c, 0x515410u);
    }
    c->eip = 0x5b9ca1u; recomp_jump(c, 0x5b9ca6u); return;
}
__attribute__((noinline)) void fn_005b9ca6(X86 *RECOMP_CTX c) {
    {   /* 005b9ca6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b9ca8u; recomp_jump(c, 0x5b9d79u); return; }  /* 005b9ca8 JE 0x5b9d79 */
    c->eip = 0x5b9ca8u; recomp_jump(c, 0x5b9caeu); return;
}
__attribute__((noinline)) void fn_005b9cae(X86 *RECOMP_CTX c) {
    {   /* 005b9cae CMP dword ptr [ESP + 0x10],EBX */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    if (!c->eflags_zf) { c->eip = 0x5b9cb2u; recomp_jump(c, 0x5b9d79u); return; }  /* 005b9cb2 JNE 0x5b9d79 */
    c->eip = 0x5b9cb2u; recomp_jump(c, 0x5b9cb8u); return;
}
__attribute__((noinline)) void fn_005b9cb8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005b9cb8 MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 005b9cbb CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b9cbdu; recomp_jump(c, 0x5b9cc4u); return; }  /* 005b9cbd JNE 0x5b9cc4 */
    c->eip = 0x5b9cbdu; recomp_jump(c, 0x5b9cbfu); return;
}
__attribute__((noinline)) void fn_005b9cbf(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b9cbf MOV EAX,0x9eb416 */
    c->eip = 0x5b9cbfu; recomp_jump(c, 0x5b9cc4u); return;
}
__attribute__((noinline)) void fn_005b9cc4(X86 *RECOMP_CTX c) {
    {   /* 005b9cc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadeef0u);  /* 005b9cc5 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005b9cca PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9ccf SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9cd2 MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b9cd4 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b9cd8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9cd9 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9cdeu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5b9cd9u; recomp_jump(c, 0x5b9cdeu); return;
}
__attribute__((noinline)) void fn_005b9cde(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005b9cde MOV EDX,dword ptr [0xadf550] */
    {   /* 005b9ce4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9ce7 MOV ECX,ESP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[4]));  /* 005b9ce9 MOV dword ptr [ESP + 0x38],ESP */
    {   /* 005b9ced PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xacu), (uint32_t)(0x11u));  /* 005b9cee MOV dword ptr [ESP + 0xac],0x11 */
    {   /* 005b9cf9 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9cfeu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5b9cf9u; recomp_jump(c, 0x5b9cfeu); return;
}
__attribute__((noinline)) void fn_005b9cfe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9cfe MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b9d00 MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b9d07 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9d0cu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9d07u; recomp_jump(c, 0x5b9d0cu); return;
}
__attribute__((noinline)) void fn_005b9d0c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9d0c MOV ECX,EAX */
    {   /* 005b9d0e CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9d13u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b9d0eu; recomp_jump(c, 0x5b9d13u); return;
}
__attribute__((noinline)) void fn_005b9d13(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005b9d13 MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 005b9d16 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b9d18u; recomp_jump(c, 0x5b9d1fu); return; }  /* 005b9d18 JNE 0x5b9d1f */
    c->eip = 0x5b9d18u; recomp_jump(c, 0x5b9d1au); return;
}
__attribute__((noinline)) void fn_005b9d1a(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b9d1a MOV EAX,0x9eb416 */
    c->eip = 0x5b9d1au; recomp_jump(c, 0x5b9d1fu); return;
}
__attribute__((noinline)) void fn_005b9d1f(X86 *RECOMP_CTX c) {
    {   /* 005b9d1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf4c8u);  /* 005b9d20 MOV EAX,dword ptr [0xadf4c8] */
    {   /* 005b9d25 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9d2a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9d2d MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b9d2f MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b9d33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9d34 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9d39u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5b9d34u; recomp_jump(c, 0x5b9d39u); return;
}
__attribute__((noinline)) void fn_005b9d39(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeef0u);  /* 005b9d39 MOV EDX,dword ptr [0xadeef0] */
    {   /* 005b9d3f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9d42 MOV ECX,ESP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[4]));  /* 005b9d44 MOV dword ptr [ESP + 0x38],ESP */
    {   /* 005b9d48 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xacu), (uint32_t)(0x12u));  /* 005b9d49 MOV dword ptr [ESP + 0xac],0x12 */
    {   /* 005b9d54 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9d59u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5b9d54u; recomp_jump(c, 0x5b9d59u); return;
}
__attribute__((noinline)) void fn_005b9d59(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9d59 MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b9d5b MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b9d62 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9d67u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9d62u; recomp_jump(c, 0x5b9d67u); return;
}
__attribute__((noinline)) void fn_005b9d67(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9d67 MOV ECX,EAX */
    {   /* 005b9d69 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9d6eu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b9d69u; recomp_jump(c, 0x5b9d6eu); return;
}
__attribute__((noinline)) void fn_005b9d6e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x870u), (uint32_t)(c->r[3]));  /* 005b9d6e MOV dword ptr [ESI + 0x870],EBX */
    c->eip = 0x5b9d74u; recomp_jump(c, 0x5b9e73u); return;  /* 005b9d74 JMP 0x5b9e73 */
}
__attribute__((noinline)) void fn_005b9d79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005b9d79 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 005b9d7d CMP dword ptr [EAX + 0x1c8],EBP */
        uint32_t ad_ = (c->r[0] + 0x1c8u);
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
    if (!c->eflags_zf) { c->eip = 0x5b9d83u; recomp_jump(c, 0x5b9e73u); return; }  /* 005b9d83 JNE 0x5b9e73 */
    c->eip = 0x5b9d83u; recomp_jump(c, 0x5b9d89u); return;
}
__attribute__((noinline)) void fn_005b9d89(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005b9d89 MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 005b9d8c CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b9d8eu; recomp_jump(c, 0x5b9d95u); return; }  /* 005b9d8e JNE 0x5b9d95 */
    c->eip = 0x5b9d8eu; recomp_jump(c, 0x5b9d90u); return;
}
__attribute__((noinline)) void fn_005b9d90(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b9d90 MOV EAX,0x9eb416 */
    c->eip = 0x5b9d90u; recomp_jump(c, 0x5b9d95u); return;
}
__attribute__((noinline)) void fn_005b9d95(X86 *RECOMP_CTX c) {
    {   /* 005b9d95 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadeef0u);  /* 005b9d96 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005b9d9b PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9da0 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9da3 MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b9da5 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b9da9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9daa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9dab MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9dad MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9db1 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9db5 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9dbau);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9db5u; recomp_jump(c, 0x5b9dbau); return;
}
__attribute__((noinline)) void fn_005b9dba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b9dba MOV EAX,dword ptr [0xadf550] */
    {   /* 005b9dbf SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9dc2 MOV ECX,ESP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[4]));  /* 005b9dc4 MOV dword ptr [ESP + 0x38],ESP */
    {   /* 005b9dc8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9dc9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x13u));  /* 005b9dca MOV dword ptr [ESP + 0xb0],0x13 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9dd5 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9dd7 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9ddb MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9ddf CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9de4u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9ddfu; recomp_jump(c, 0x5b9de4u); return;
}
__attribute__((noinline)) void fn_005b9de4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9de4 MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b9de6 MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b9ded CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9df2u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9dedu; recomp_jump(c, 0x5b9df2u); return;
}
__attribute__((noinline)) void fn_005b9df2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9df2 MOV ECX,EAX */
    {   /* 005b9df4 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9df9u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b9df4u; recomp_jump(c, 0x5b9df9u); return;
}
__attribute__((noinline)) void fn_005b9df9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 005b9df9 MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 005b9dfc CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5b9dfeu; recomp_jump(c, 0x5b9e05u); return; }  /* 005b9dfe JNE 0x5b9e05 */
    c->eip = 0x5b9dfeu; recomp_jump(c, 0x5b9e00u); return;
}
__attribute__((noinline)) void fn_005b9e00(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005b9e00 MOV EAX,0x9eb416 */
    c->eip = 0x5b9e00u; recomp_jump(c, 0x5b9e05u); return;
}
__attribute__((noinline)) void fn_005b9e05(X86 *RECOMP_CTX c) {
    {   /* 005b9e05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf4c8u);  /* 005b9e06 MOV EAX,dword ptr [0xadf4c8] */
    {   /* 005b9e0b PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9e10 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9e13 MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b9e15 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b9e19 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9e1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9e1b MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9e1d MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9e21 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9e25 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9e2au);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9e25u; recomp_jump(c, 0x5b9e2au); return;
}
__attribute__((noinline)) void fn_005b9e2a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005b9e2a MOV EAX,dword ptr [0xadeef0] */
    {   /* 005b9e2f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9e32 MOV ECX,ESP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[4]));  /* 005b9e34 MOV dword ptr [ESP + 0x38],ESP */
    {   /* 005b9e38 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9e39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x14u));  /* 005b9e3a MOV dword ptr [ESP + 0xb0],0x14 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9e45 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9e47 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9e4b MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9e4f CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9e54u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9e4fu; recomp_jump(c, 0x5b9e54u); return;
}
__attribute__((noinline)) void fn_005b9e54(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9e54 MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b9e56 MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b9e5d CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9e62u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9e5du; recomp_jump(c, 0x5b9e62u); return;
}
__attribute__((noinline)) void fn_005b9e62(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9e62 MOV ECX,EAX */
    {   /* 005b9e64 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9e69u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b9e64u; recomp_jump(c, 0x5b9e69u); return;
}
__attribute__((noinline)) void fn_005b9e69(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b9e69 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0x870u), (uint32_t)(c->r[1]));  /* 005b9e6d MOV dword ptr [ESI + 0x870],ECX */
    c->eip = 0x5b9e6du; recomp_jump(c, 0x5b9e73u); return;
}
__attribute__((noinline)) void fn_005b9e73(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005b9e73 MOV ECX,EBP */
    {   /* 005b9e75 CALL 0x5153f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9e7au);
        recomp_call(c, 0x5153f0u);
    }
    c->eip = 0x5b9e75u; recomp_jump(c, 0x5b9e7au); return;
}
__attribute__((noinline)) void fn_005b9e7a(X86 *RECOMP_CTX c) {
    {   /* 005b9e7a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b9e7cu; recomp_jump(c, 0x5b9e92u); return; }  /* 005b9e7c JE 0x5b9e92 */
    c->eip = 0x5b9e7cu; recomp_jump(c, 0x5b9e7eu); return;
}
__attribute__((noinline)) void fn_005b9e7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005b9e7e MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 005b9e82 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005b9e83 MOV ECX,EBP */
    {   /* 005b9e85 CALL 0x515410 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9e8au);
        recomp_call(c, 0x515410u);
    }
    c->eip = 0x5b9e85u; recomp_jump(c, 0x5b9e8au); return;
}
__attribute__((noinline)) void fn_005b9e8a(X86 *RECOMP_CTX c) {
    {   /* 005b9e8a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5b9e8cu; recomp_jump(c, 0x5b9e92u); return; }  /* 005b9e8c JE 0x5b9e92 */
    c->eip = 0x5b9e8cu; recomp_jump(c, 0x5b9e8eu); return;
}
__attribute__((noinline)) void fn_005b9e8e(X86 *RECOMP_CTX c) {
    {   /* 005b9e8e INC dword ptr [ESP + 0x10] */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    c->eip = 0x5b9e8eu; recomp_jump(c, 0x5b9e92u); return;
}
__attribute__((noinline)) void fn_005b9e92(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005b9e92 MOV EAX,dword ptr [ESP + 0x18] */
    c->eip = 0x5b9e92u; recomp_jump(c, 0x5b9e96u); return;
}
__attribute__((noinline)) void fn_005b9e96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 005b9e96 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 005b9e99 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005b9e9b MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_zf) { c->eip = 0x5b9e9fu; recomp_jump(c, 0x5b9c71u); return; }  /* 005b9e9f JNE 0x5b9c71 */
    c->eip = 0x5b9e9fu; recomp_jump(c, 0x5b9ea5u); return;
}
__attribute__((noinline)) void fn_005b9ea5(X86 *RECOMP_CTX c) {
    c->eip = 0x5b9ea5u; recomp_jump(c, 0x5b9f10u); return;  /* 005b9ea5 JMP 0x5b9f10 */
}
__attribute__((noinline)) void fn_005b9ea7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade910u);  /* 005b9ea7 MOV EAX,dword ptr [0xade910] */
    {   /* 005b9eac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadeef0u);  /* 005b9ead MOV EAX,dword ptr [0xadeef0] */
    {   /* 005b9eb2 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9eb7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9eba MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005b9ebc MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005b9ec0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9ec1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9ec2 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9ec4 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9ec8 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9ecc CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9ed1u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9eccu; recomp_jump(c, 0x5b9ed1u); return;
}
__attribute__((noinline)) void fn_005b9ed1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005b9ed1 MOV EAX,dword ptr [0xadf550] */
    {   /* 005b9ed6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9ed9 MOV ECX,ESP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[4]));  /* 005b9edb MOV dword ptr [ESP + 0x38],ESP */
    {   /* 005b9edf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9ee0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x15u));  /* 005b9ee1 MOV dword ptr [ESP + 0xb0],0x15 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9eec MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9eee MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9ef2 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9ef6 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9efbu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9ef6u; recomp_jump(c, 0x5b9efbu); return;
}
__attribute__((noinline)) void fn_005b9efb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9efb MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005b9efd MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005b9f04 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9f09u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9f04u; recomp_jump(c, 0x5b9f09u); return;
}
__attribute__((noinline)) void fn_005b9f09(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005b9f09 MOV ECX,EAX */
    {   /* 005b9f0b CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9f10u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5b9f0bu; recomp_jump(c, 0x5b9f10u); return;
}
__attribute__((noinline)) void fn_005b9f10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4c8u);  /* 005b9f10 MOV EAX,dword ptr [0xadf4c8] */
    {   /* 005b9f15 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9f18 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b9f1a MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b9f1e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9f1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9f20 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9f22 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9f26 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9f2a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9f2fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9f2au; recomp_jump(c, 0x5b9f2fu); return;
}
__attribute__((noinline)) void fn_005b9f2f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005b9f2f MOV EAX,dword ptr [0xadeef0] */
    {   /* 005b9f34 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9f37 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9f39 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b9f3d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9f3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x16u));  /* 005b9f3f MOV dword ptr [ESP + 0xa8],0x16 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9f4a MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9f4c MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9f50 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9f54 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9f59u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9f54u; recomp_jump(c, 0x5b9f59u); return;
}
__attribute__((noinline)) void fn_005b9f59(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9f59 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b9f5b MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b9f62 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9f67u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9f62u; recomp_jump(c, 0x5b9f67u); return;
}
__attribute__((noinline)) void fn_005b9f67(X86 *RECOMP_CTX c) {
    {   /* 005b9f67 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9f68 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b9f6d MOV ECX,EAX */
    {   /* 005b9f6f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9f74u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9f6fu; recomp_jump(c, 0x5b9f74u); return;
}
__attribute__((noinline)) void fn_005b9f74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4c8u);  /* 005b9f74 MOV EAX,dword ptr [0xadf4c8] */
    {   /* 005b9f79 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9f7c MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005b9f7e MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005b9f82 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9f83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9f84 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9f86 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9f8a MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9f8e CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9f93u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9f8eu; recomp_jump(c, 0x5b9f93u); return;
}
__attribute__((noinline)) void fn_005b9f93(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005b9f93 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005b9f98 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9f9b MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9f9d MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b9fa1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9fa2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x17u));  /* 005b9fa3 MOV dword ptr [ESP + 0xa8],0x17 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9fae MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9fb0 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9fb4 MOV word ptr [ECX + 0x6],BX */
    {   /* 005b9fb8 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9fbdu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5b9fb8u; recomp_jump(c, 0x5b9fbdu); return;
}
__attribute__((noinline)) void fn_005b9fbd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005b9fbd MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005b9fbf MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005b9fc6 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9fcbu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5b9fc6u; recomp_jump(c, 0x5b9fcbu); return;
}
__attribute__((noinline)) void fn_005b9fcb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005b9fcb MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005b9fcf DEC ECX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 005b9fd0 MOV dword ptr [ESP + 0x1c],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005b9fd4 FILD dword ptr [ESP + 0x1c] */
    {   /* 005b9fd8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005b9fd9 MOV ECX,EAX */
    {   /* 005b9fdb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005b9fde PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9fe3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5b9fe8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5b9fe3u; recomp_jump(c, 0x5b9fe8u); return;
}
__attribute__((noinline)) void fn_005b9fe8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4c8u);  /* 005b9fe8 MOV EAX,dword ptr [0xadf4c8] */
    {   /* 005b9fed PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9ff2 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005b9ff5 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005b9ff7 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005b9ffb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005b9ffc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005b9ffd MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005b9fff MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba003 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba007 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba00cu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba007u; recomp_jump(c, 0x5ba00cu); return;
}
__attribute__((noinline)) void fn_005ba00c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005ba00c MOV EAX,dword ptr [0xadeef0] */
    {   /* 005ba011 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba014 MOV ECX,ESP */
    wr32((c->r[4] + 0xa4u), (uint32_t)(0x18u));  /* 005ba016 MOV dword ptr [ESP + 0xa4],0x18 */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005ba021 MOV dword ptr [ESP + 0x34],ESP */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba025 MOV dword ptr [ECX],EBX */
    {   /* 005ba027 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba028 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba029 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba02d MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba031 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba036u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba031u; recomp_jump(c, 0x5ba036u); return;
}
__attribute__((noinline)) void fn_005ba036(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba036 MOV ECX,ESI */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[7]));  /* 005ba038 MOV dword ptr [ESP + 0xa4],EDI */
    {   /* 005ba03f CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba044u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba03fu; recomp_jump(c, 0x5ba044u); return;
}
__attribute__((noinline)) void fn_005ba044(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x870u)));  /* 005ba044 FILD dword ptr [ESI + 0x870] */
    c->r[1] = c->r[0];  /* 005ba04a MOV ECX,EAX */
    {   /* 005ba04c FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ba050 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba055u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ba050u; recomp_jump(c, 0x5ba055u); return;
}
__attribute__((noinline)) void fn_005ba055(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 005ba055 FLD float ptr [ESP + 0x1c] */
    {   /* 005ba059 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ba05b FNSTSW AX */
    {   /* 005ba05d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5ba060u; recomp_jump(c, 0x5ba105u); return; }  /* 005ba060 JNP 0x5ba105 */
    c->eip = 0x5ba060u; recomp_jump(c, 0x5ba066u); return;
}
__attribute__((noinline)) void fn_005ba066(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4c8u);  /* 005ba066 MOV EAX,dword ptr [0xadf4c8] */
    {   /* 005ba06b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba06e MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba070 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba074 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba075 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba076 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba078 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba07c MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba080 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba085u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba080u; recomp_jump(c, 0x5ba085u); return;
}
__attribute__((noinline)) void fn_005ba085(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005ba085 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005ba08a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba08d MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba08f MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba093 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba094 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x19u));  /* 005ba095 MOV dword ptr [ESP + 0xa8],0x19 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba0a0 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba0a2 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba0a6 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba0aa CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba0afu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba0aau; recomp_jump(c, 0x5ba0afu); return;
}
__attribute__((noinline)) void fn_005ba0af(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba0af MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba0b1 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba0b8 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba0bdu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba0b8u; recomp_jump(c, 0x5ba0bdu); return;
}
__attribute__((noinline)) void fn_005ba0bd(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x870u)));  /* 005ba0bd FILD dword ptr [ESI + 0x870] */
    c->r[5] = c->r[0];  /* 005ba0c3 MOV EBP,EAX */
    {   /* 005ba0c5 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba0ca MOV ECX,EBP */
    {   /* 005ba0cc FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ba0d0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba0d5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ba0d0u; recomp_jump(c, 0x5ba0d5u); return;
}
__attribute__((noinline)) void fn_005ba0d5(X86 *RECOMP_CTX c) {
    fset(c, 0, -(ST(c, 0)));  /* 005ba0d5 FCHS */
    {   /* 005ba0d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba0d8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ba0db PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba0e0 MOV ECX,EBP */
    {   /* 005ba0e2 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba0e7u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba0e2u; recomp_jump(c, 0x5ba0e7u); return;
}
__attribute__((noinline)) void fn_005ba0e7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005ba0e7 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 005ba0eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba0ec PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba0f1 MOV ECX,EBP */
    {   /* 005ba0f3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba0f8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba0f3u; recomp_jump(c, 0x5ba0f8u); return;
}
__attribute__((noinline)) void fn_005ba0f8(X86 *RECOMP_CTX c) {
    {   /* 005ba0f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba0f9 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba0fe MOV ECX,EBP */
    {   /* 005ba100 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba105u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba100u; recomp_jump(c, 0x5ba105u); return;
}
__attribute__((noinline)) void fn_005ba105(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf280u);  /* 005ba105 MOV EAX,dword ptr [0xadf280] */
    {   /* 005ba10a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba10d MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba10f MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba113 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba114 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba115 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba117 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba11b MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba11f CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba124u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba11fu; recomp_jump(c, 0x5ba124u); return;
}
__attribute__((noinline)) void fn_005ba124(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005ba124 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005ba129 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba12c MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba12e MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba132 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba133 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x1au));  /* 005ba134 MOV dword ptr [ESP + 0xa8],0x1a */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba13f MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba141 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba145 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba149 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba14eu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba149u; recomp_jump(c, 0x5ba14eu); return;
}
__attribute__((noinline)) void fn_005ba14e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba14e MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba150 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba157 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba15cu);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba157u; recomp_jump(c, 0x5ba15cu); return;
}
__attribute__((noinline)) void fn_005ba15c(X86 *RECOMP_CTX c) {
    {   /* 005ba15c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba15d PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ba162 MOV ECX,EAX */
    {   /* 005ba164 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba169u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba164u; recomp_jump(c, 0x5ba169u); return;
}
__attribute__((noinline)) void fn_005ba169(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf280u);  /* 005ba169 MOV EAX,dword ptr [0xadf280] */
    {   /* 005ba16e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba171 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba173 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba177 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba178 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba179 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba17b MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba17f MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba183 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba188u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba183u; recomp_jump(c, 0x5ba188u); return;
}
__attribute__((noinline)) void fn_005ba188(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005ba188 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005ba18d SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba190 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba192 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba196 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba197 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x1bu));  /* 005ba198 MOV dword ptr [ESP + 0xa8],0x1b */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba1a3 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba1a5 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba1a9 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba1ad CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba1b2u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba1adu; recomp_jump(c, 0x5ba1b2u); return;
}
__attribute__((noinline)) void fn_005ba1b2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba1b2 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba1b4 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba1bb CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba1c0u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba1bbu; recomp_jump(c, 0x5ba1c0u); return;
}
__attribute__((noinline)) void fn_005ba1c0(X86 *RECOMP_CTX c) {
    {   /* 005ba1c0 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba1c5 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ba1ca MOV ECX,EAX */
    {   /* 005ba1cc CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba1d1u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba1ccu; recomp_jump(c, 0x5ba1d1u); return;
}
__attribute__((noinline)) void fn_005ba1d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf280u);  /* 005ba1d1 MOV EAX,dword ptr [0xadf280] */
    {   /* 005ba1d6 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba1db SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba1de MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba1e0 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba1e4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba1e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba1e6 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba1e8 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba1ec MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba1f0 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba1f5u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba1f0u; recomp_jump(c, 0x5ba1f5u); return;
}
__attribute__((noinline)) void fn_005ba1f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005ba1f5 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005ba1fa SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba1fd MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005ba1ff MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005ba203 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba204 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xacu), (uint32_t)(0x1cu));  /* 005ba205 MOV dword ptr [ESP + 0xac],0x1c */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba210 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba212 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba216 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba21a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba21fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba21au; recomp_jump(c, 0x5ba21fu); return;
}
__attribute__((noinline)) void fn_005ba21f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba21f MOV ECX,ESI */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[7]));  /* 005ba221 MOV dword ptr [ESP + 0xa4],EDI */
    {   /* 005ba228 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba22du);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba228u; recomp_jump(c, 0x5ba22du); return;
}
__attribute__((noinline)) void fn_005ba22d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ba22d MOV ECX,EAX */
    {   /* 005ba22f CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba234u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ba22fu; recomp_jump(c, 0x5ba234u); return;
}
__attribute__((noinline)) void fn_005ba234(X86 *RECOMP_CTX c) {
    {   /* 005ba234 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba239u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5ba234u; recomp_jump(c, 0x5ba239u); return;
}
__attribute__((noinline)) void fn_005ba239(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x88cu), (uint32_t)(c->r[0]));  /* 005ba239 MOV dword ptr [ESI + 0x88c],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005ba23f MOV EAX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[0] + 0x1e8u));  /* 005ba243 MOV EAX,dword ptr [EAX + 0x1e8] */
    wr32((c->r[6] + 0x878u), (uint32_t)(c->r[0]));  /* 005ba249 MOV dword ptr [ESI + 0x878],EAX */
    {   /* 005ba24f CMP byte ptr [ESP + 0x98],BL */
        uint32_t ad_ = (c->r[4] + 0x98u);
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
    if (c->eflags_zf) { c->eip = 0x5ba256u; recomp_jump(c, 0x5ba260u); return; }  /* 005ba256 JE 0x5ba260 */
    c->eip = 0x5ba256u; recomp_jump(c, 0x5ba258u); return;
}
__attribute__((noinline)) void fn_005ba258(X86 *RECOMP_CTX c) {
    {   /* 005ba258 CMP byte ptr [0xabf940],BL */
        uint32_t ad_ = 0xabf940u;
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
    if (c->eflags_zf) { c->eip = 0x5ba25eu; recomp_jump(c, 0x5ba267u); return; }  /* 005ba25e JE 0x5ba267 */
    c->eip = 0x5ba25eu; recomp_jump(c, 0x5ba260u); return;
}
__attribute__((noinline)) void fn_005ba260(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba260 MOV ECX,ESI */
    {   /* 005ba262 CALL 0x5b7f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba267u);
        recomp_call(c, 0x5b7f80u);
    }
    c->eip = 0x5ba262u; recomp_jump(c, 0x5ba267u); return;
}
__attribute__((noinline)) void fn_005ba267(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0x878u)));  /* 005ba267 MOVZX ECX,byte ptr [ESI + 0x878] */
    c->r[0] = rd32(0xade9a8u);  /* 005ba26e MOV EAX,dword ptr [0xade9a8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 005ba273 MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 005ba277 SUB ESP,0x8 */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005ba27a FILD dword ptr [ESP + 0x24] */
    c->r[1] = c->r[4];  /* 005ba27e MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba280 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba284 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba285 FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005ba28b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba28c MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba28e MOV word ptr [ECX + 0x4],BX */
    {   /* 005ba292 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba296 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba29a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba29fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba29au; recomp_jump(c, 0x5ba29fu); return;
}
__attribute__((noinline)) void fn_005ba29f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005ba29f MOV EAX,dword ptr [0xadeef0] */
    {   /* 005ba2a4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba2a7 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba2a9 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba2ad PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba2ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x1du));  /* 005ba2af MOV dword ptr [ESP + 0xa8],0x1d */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba2ba MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba2bc MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba2c0 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba2c4 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba2c9u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba2c4u; recomp_jump(c, 0x5ba2c9u); return;
}
__attribute__((noinline)) void fn_005ba2c9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba2c9 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba2cb MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba2d2 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba2d7u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba2d2u; recomp_jump(c, 0x5ba2d7u); return;
}
__attribute__((noinline)) void fn_005ba2d7(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ba2d7 MOV EBP,EAX */
    {   /* 005ba2d9 PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba2de PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba2e3 MOV ECX,EBP */
    {   /* 005ba2e5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba2eau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba2e5u; recomp_jump(c, 0x5ba2eau); return;
}
__attribute__((noinline)) void fn_005ba2ea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005ba2ea MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005ba2ee PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba2ef PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba2f4 MOV ECX,EBP */
    {   /* 005ba2f6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba2fbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba2f6u; recomp_jump(c, 0x5ba2fbu); return;
}
__attribute__((noinline)) void fn_005ba2fb(X86 *RECOMP_CTX c) {
    {   /* 005ba2fb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba2fc PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba301 MOV ECX,EBP */
    {   /* 005ba303 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba308u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba303u; recomp_jump(c, 0x5ba308u); return;
}
__attribute__((noinline)) void fn_005ba308(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x879u)));  /* 005ba308 MOVZX EAX,byte ptr [ESI + 0x879] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ba30f MOV dword ptr [ESP + 0x1c],EAX */
    c->r[0] = rd32(0xadf3d0u);  /* 005ba313 MOV EAX,dword ptr [0xadf3d0] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ba318 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ba31c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba31f MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba321 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba325 FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005ba32b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba32c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba32d MOV dword ptr [ECX],EBX */
    {   /* 005ba32f FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba333 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba337 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba33b CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba340u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba33bu; recomp_jump(c, 0x5ba340u); return;
}
__attribute__((noinline)) void fn_005ba340(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005ba340 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005ba345 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba348 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba34a MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba34e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba34f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x1eu));  /* 005ba350 MOV dword ptr [ESP + 0xa8],0x1e */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba35b MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba35d MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba361 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba365 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba36au);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba365u; recomp_jump(c, 0x5ba36au); return;
}
__attribute__((noinline)) void fn_005ba36a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba36a MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba36c MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba373 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba378u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba373u; recomp_jump(c, 0x5ba378u); return;
}
__attribute__((noinline)) void fn_005ba378(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ba378 MOV EBP,EAX */
    {   /* 005ba37a PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba37f PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba384 MOV ECX,EBP */
    {   /* 005ba386 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba38bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba386u; recomp_jump(c, 0x5ba38bu); return;
}
__attribute__((noinline)) void fn_005ba38b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005ba38b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005ba38f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba390 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba395 MOV ECX,EBP */
    {   /* 005ba397 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba39cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba397u; recomp_jump(c, 0x5ba39cu); return;
}
__attribute__((noinline)) void fn_005ba39c(X86 *RECOMP_CTX c) {
    {   /* 005ba39c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba39d PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba3a2 MOV ECX,EBP */
    {   /* 005ba3a4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba3a9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba3a4u; recomp_jump(c, 0x5ba3a9u); return;
}
__attribute__((noinline)) void fn_005ba3a9(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[6] + 0x87au)));  /* 005ba3a9 MOVZX EDX,byte ptr [ESI + 0x87a] */
    c->r[0] = rd32(0xadf6c8u);  /* 005ba3b0 MOV EAX,dword ptr [0xadf6c8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 005ba3b5 MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 005ba3b9 SUB ESP,0x8 */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005ba3bc FILD dword ptr [ESP + 0x24] */
    c->r[1] = c->r[4];  /* 005ba3c0 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba3c2 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba3c6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba3c7 FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005ba3cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba3ce MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba3d0 MOV word ptr [ECX + 0x4],BX */
    {   /* 005ba3d4 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba3d8 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba3dc CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba3e1u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba3dcu; recomp_jump(c, 0x5ba3e1u); return;
}
__attribute__((noinline)) void fn_005ba3e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005ba3e1 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005ba3e6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba3e9 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba3eb MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba3ef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba3f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x1fu));  /* 005ba3f1 MOV dword ptr [ESP + 0xa8],0x1f */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba3fc MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba3fe MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba402 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba406 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba40bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba406u; recomp_jump(c, 0x5ba40bu); return;
}
__attribute__((noinline)) void fn_005ba40b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba40b MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba40d MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba414 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba419u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba414u; recomp_jump(c, 0x5ba419u); return;
}
__attribute__((noinline)) void fn_005ba419(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ba419 MOV EBP,EAX */
    {   /* 005ba41b PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba420 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba425 MOV ECX,EBP */
    {   /* 005ba427 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba42cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba427u; recomp_jump(c, 0x5ba42cu); return;
}
__attribute__((noinline)) void fn_005ba42c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005ba42c MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005ba430 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba431 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba436 MOV ECX,EBP */
    {   /* 005ba438 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba43du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba438u; recomp_jump(c, 0x5ba43du); return;
}
__attribute__((noinline)) void fn_005ba43d(X86 *RECOMP_CTX c) {
    {   /* 005ba43d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba43e PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba443 MOV ECX,EBP */
    {   /* 005ba445 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba44au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba445u; recomp_jump(c, 0x5ba44au); return;
}
__attribute__((noinline)) void fn_005ba44a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005ba44a MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[1] + 0x1ccu));  /* 005ba44e MOV EDX,dword ptr [ECX + 0x1cc] */
    {   /* 005ba454 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba457 MOV ECX,ESP */
    wr32((c->r[6] + 0x874u), (uint32_t)(c->r[2]));  /* 005ba459 MOV dword ptr [ESI + 0x874],EDX */
    c->r[0] = rd32(0xadf9d8u);  /* 005ba45f MOV EAX,dword ptr [0xadf9d8] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba464 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba468 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba469 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba46a MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba46c MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba470 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba474 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba479u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba474u; recomp_jump(c, 0x5ba479u); return;
}
__attribute__((noinline)) void fn_005ba479(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeef0u);  /* 005ba479 MOV EAX,dword ptr [0xadeef0] */
    {   /* 005ba47e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba481 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba483 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba487 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba488 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x20u));  /* 005ba489 MOV dword ptr [ESP + 0xa8],0x20 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba494 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba496 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba49a MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba49e CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba4a3u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba49eu; recomp_jump(c, 0x5ba4a3u); return;
}
__attribute__((noinline)) void fn_005ba4a3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba4a3 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba4a5 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba4ac CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba4b1u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba4acu; recomp_jump(c, 0x5ba4b1u); return;
}
__attribute__((noinline)) void fn_005ba4b1(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ba4b1 MOV EBP,EAX */
    c->r[0] = rd32((c->r[6] + 0x874u));  /* 005ba4b3 MOV EAX,dword ptr [ESI + 0x874] */
    {   /* 005ba4b9 PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba4be PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba4c3 MOV ECX,EBP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005ba4c5 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 005ba4c9 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba4ceu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba4c9u; recomp_jump(c, 0x5ba4ceu); return;
}
__attribute__((noinline)) void fn_005ba4ce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005ba4ce MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 005ba4d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba4d3 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba4d8 MOV ECX,EBP */
    {   /* 005ba4da CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba4dfu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba4dau; recomp_jump(c, 0x5ba4dfu); return;
}
__attribute__((noinline)) void fn_005ba4df(X86 *RECOMP_CTX c) {
    {   /* 005ba4df PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba4e0 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba4e5 MOV ECX,EBP */
    {   /* 005ba4e7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba4ecu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba4e7u; recomp_jump(c, 0x5ba4ecu); return;
}
__attribute__((noinline)) void fn_005ba4ec(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 005ba4ec MOV EBP,dword ptr [ESP + 0x14] */
    c->r[1] = c->r[5];  /* 005ba4f0 MOV ECX,EBP */
    {   /* 005ba4f2 CALL 0x50f4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba4f7u);
        recomp_call(c, 0x50f4c0u);
    }
    c->eip = 0x5ba4f2u; recomp_jump(c, 0x5ba4f7u); return;
}
__attribute__((noinline)) void fn_005ba4f7(X86 *RECOMP_CTX c) {
    {   /* 005ba4f7 DEC EAX */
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
    {   /* 005ba4f8 NEG EAX */
        uint32_t b_ = c->r[0], a_ = 0u;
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
    {   /* 005ba4fa SBB AL,AL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ba4fc INC AL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[5];  /* 005ba4fe MOV ECX,EBP */
    wr8((c->r[6] + 0x868u), (uint8_t)((uint8_t)c->r[0]));  /* 005ba500 MOV byte ptr [ESI + 0x868],AL */
    {   /* 005ba506 CALL 0x50f4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba50bu);
        recomp_call(c, 0x50f4c0u);
    }
    c->eip = 0x5ba506u; recomp_jump(c, 0x5ba50bu); return;
}
__attribute__((noinline)) void fn_005ba50b(X86 *RECOMP_CTX c) {
    {   /* 005ba50b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xadf100u);  /* 005ba50d MOV EAX,dword ptr [0xadf100] */
    if (c->eflags_zf) { c->eip = 0x5ba512u; recomp_jump(c, 0x5ba519u); return; }  /* 005ba512 JE 0x5ba519 */
    c->eip = 0x5ba512u; recomp_jump(c, 0x5ba514u); return;
}
__attribute__((noinline)) void fn_005ba514(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf070u);  /* 005ba514 MOV EAX,dword ptr [0xadf070] */
    c->eip = 0x5ba514u; recomp_jump(c, 0x5ba519u); return;
}
__attribute__((noinline)) void fn_005ba519(X86 *RECOMP_CTX c) {
    {   /* 005ba519 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf978u);  /* 005ba51a MOV EAX,dword ptr [0xadf978] */
    {   /* 005ba51f PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba524 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba527 MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005ba529 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005ba52d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba52e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba52f MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba531 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba535 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba539 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba53eu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba539u; recomp_jump(c, 0x5ba53eu); return;
}
__attribute__((noinline)) void fn_005ba53e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005ba53e MOV EAX,dword ptr [0xadf398] */
    {   /* 005ba543 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba546 MOV ECX,ESP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[4]));  /* 005ba548 MOV dword ptr [ESP + 0x38],ESP */
    {   /* 005ba54c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba54d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(0x21u));  /* 005ba54e MOV dword ptr [ESP + 0xb0],0x21 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba559 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba55b MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba55f MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba563 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba568u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba563u; recomp_jump(c, 0x5ba568u); return;
}
__attribute__((noinline)) void fn_005ba568(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba568 MOV ECX,ESI */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[7]));  /* 005ba56a MOV dword ptr [ESP + 0xa8],EDI */
    {   /* 005ba571 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba576u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba571u; recomp_jump(c, 0x5ba576u); return;
}
__attribute__((noinline)) void fn_005ba576(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ba576 MOV ECX,EAX */
    {   /* 005ba578 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba57du);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5ba578u; recomp_jump(c, 0x5ba57du); return;
}
__attribute__((noinline)) void fn_005ba57d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf978u);  /* 005ba57d MOV EAX,dword ptr [0xadf978] */
    {   /* 005ba582 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba585 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba587 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba58b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba58c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba58d MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba58f MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba593 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba597 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba59cu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba597u; recomp_jump(c, 0x5ba59cu); return;
}
__attribute__((noinline)) void fn_005ba59c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005ba59c MOV EAX,dword ptr [0xadf398] */
    {   /* 005ba5a1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba5a4 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba5a6 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba5aa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba5ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x22u));  /* 005ba5ac MOV dword ptr [ESP + 0xa8],0x22 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba5b7 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba5b9 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba5bd MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba5c1 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba5c6u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba5c1u; recomp_jump(c, 0x5ba5c6u); return;
}
__attribute__((noinline)) void fn_005ba5c6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba5c6 MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba5c8 MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba5cf CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba5d4u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba5cfu; recomp_jump(c, 0x5ba5d4u); return;
}
__attribute__((noinline)) void fn_005ba5d4(X86 *RECOMP_CTX c) {
    {   /* 005ba5d4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba5d5 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ba5da MOV ECX,EAX */
    {   /* 005ba5dc CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba5e1u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba5dcu; recomp_jump(c, 0x5ba5e1u); return;
}
__attribute__((noinline)) void fn_005ba5e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf978u);  /* 005ba5e1 MOV EAX,dword ptr [0xadf978] */
    {   /* 005ba5e6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba5e9 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba5eb MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba5ef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba5f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba5f1 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba5f3 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba5f7 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba5fb CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba600u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba5fbu; recomp_jump(c, 0x5ba600u); return;
}
__attribute__((noinline)) void fn_005ba600(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005ba600 MOV EAX,dword ptr [0xadf398] */
    {   /* 005ba605 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba608 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba60a MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba60e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba60f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x23u));  /* 005ba610 MOV dword ptr [ESP + 0xa8],0x23 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba61b MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba61d MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba621 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba625 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba62au);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba625u; recomp_jump(c, 0x5ba62au); return;
}
__attribute__((noinline)) void fn_005ba62a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba62a MOV dword ptr [ESP + 0xa0],EDI */
    c->r[1] = c->r[6];  /* 005ba631 MOV ECX,ESI */
    {   /* 005ba633 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba638u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba633u; recomp_jump(c, 0x5ba638u); return;
}
__attribute__((noinline)) void fn_005ba638(X86 *RECOMP_CTX c) {
    {   /* 005ba638 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba63d PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005ba642 MOV ECX,EAX */
    {   /* 005ba644 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba649u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba644u; recomp_jump(c, 0x5ba649u); return;
}
__attribute__((noinline)) void fn_005ba649(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf978u);  /* 005ba649 MOV EAX,dword ptr [0xadf978] */
    {   /* 005ba64e PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba653 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba656 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba658 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba65c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba65d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba65e MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba660 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba664 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba668 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba66du);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba668u; recomp_jump(c, 0x5ba66du); return;
}
__attribute__((noinline)) void fn_005ba66d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005ba66d MOV EAX,dword ptr [0xadf398] */
    {   /* 005ba672 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba675 MOV ECX,ESP */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[4]));  /* 005ba677 MOV dword ptr [ESP + 0x34],ESP */
    {   /* 005ba67b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba67c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xacu), (uint32_t)(0x24u));  /* 005ba67d MOV dword ptr [ESP + 0xac],0x24 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba688 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba68a MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba68e MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba692 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba697u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba692u; recomp_jump(c, 0x5ba697u); return;
}
__attribute__((noinline)) void fn_005ba697(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba697 MOV ECX,ESI */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[7]));  /* 005ba699 MOV dword ptr [ESP + 0xa4],EDI */
    {   /* 005ba6a0 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba6a5u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba6a0u; recomp_jump(c, 0x5ba6a5u); return;
}
__attribute__((noinline)) void fn_005ba6a5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ba6a5 MOV ECX,EAX */
    {   /* 005ba6a7 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba6acu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ba6a7u; recomp_jump(c, 0x5ba6acu); return;
}
__attribute__((noinline)) void fn_005ba6ac(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 005ba6ac FLD float ptr [0x9f5b50] */
    {   /* 005ba6b2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ba6b4 FNSTSW AX */
    {   /* 005ba6b6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5ba6b9u; recomp_jump(c, 0x5ba6c2u); return; }  /* 005ba6b9 JP 0x5ba6c2 */
    c->eip = 0x5ba6b9u; recomp_jump(c, 0x5ba6bbu); return;
}
__attribute__((noinline)) void fn_005ba6bb(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 005ba6bb MOV EAX,0x1 */
    c->eip = 0x5ba6c0u; recomp_jump(c, 0x5ba6c4u); return;  /* 005ba6c0 JMP 0x5ba6c4 */
}
__attribute__((noinline)) void fn_005ba6c2(X86 *RECOMP_CTX c) {
    {   /* 005ba6c2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ba6c2u; recomp_jump(c, 0x5ba6c4u); return;
}
__attribute__((noinline)) void fn_005ba6c4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[6] + 0x868u)));  /* 005ba6c4 MOVZX EDX,byte ptr [ESI + 0x868] */
    {   /* 005ba6cb CMP EDX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x5ba6cdu; recomp_jump(c, 0x5ba77bu); return; }  /* 005ba6cd JE 0x5ba77b */
    c->eip = 0x5ba6cdu; recomp_jump(c, 0x5ba6d3u); return;
}
__attribute__((noinline)) void fn_005ba6d3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf978u);  /* 005ba6d3 MOV EAX,dword ptr [0xadf978] */
    {   /* 005ba6d8 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba6db MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba6dd MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba6e1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba6e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba6e3 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba6e5 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba6e9 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba6ed CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba6f2u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba6edu; recomp_jump(c, 0x5ba6f2u); return;
}
__attribute__((noinline)) void fn_005ba6f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005ba6f2 MOV EAX,dword ptr [0xadf398] */
    {   /* 005ba6f7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba6fa MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba6fc MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba700 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba701 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa8u), (uint32_t)(0x25u));  /* 005ba702 MOV dword ptr [ESP + 0xa8],0x25 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba70d MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba70f MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba713 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba717 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba71cu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba717u; recomp_jump(c, 0x5ba71cu); return;
}
__attribute__((noinline)) void fn_005ba71c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba71c MOV ECX,ESI */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba71e MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba725 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba72au);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba725u; recomp_jump(c, 0x5ba72au); return;
}
__attribute__((noinline)) void fn_005ba72a(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005ba72a MOV EBP,EAX */
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x868u)));  /* 005ba72c MOVZX EAX,byte ptr [ESI + 0x868] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ba733 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 005ba737 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005ba73c FILD dword ptr [ESP + 0x20] */
    c->r[1] = c->r[5];  /* 005ba740 MOV ECX,EBP */
    {   /* 005ba742 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ba746 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba74bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ba746u; recomp_jump(c, 0x5ba74bu); return;
}
__attribute__((noinline)) void fn_005ba74b(X86 *RECOMP_CTX c) {
    {   /* 005ba74b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, -(ST(c, 0)));  /* 005ba74c FCHS */
    {   /* 005ba74e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ba751 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba756 MOV ECX,EBP */
    {   /* 005ba758 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba75du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba758u; recomp_jump(c, 0x5ba75du); return;
}
__attribute__((noinline)) void fn_005ba75d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005ba75d MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 005ba761 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba762 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba767 MOV ECX,EBP */
    {   /* 005ba769 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba76eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba769u; recomp_jump(c, 0x5ba76eu); return;
}
__attribute__((noinline)) void fn_005ba76e(X86 *RECOMP_CTX c) {
    {   /* 005ba76e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba76f PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba774 MOV ECX,EBP */
    {   /* 005ba776 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba77bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba776u; recomp_jump(c, 0x5ba77bu); return;
}
__attribute__((noinline)) void fn_005ba77b(X86 *RECOMP_CTX c) {
    {   /* 005ba77b PUSH 0x546310 */
        uint32_t v_ = 0x546310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba780 PUSH 0x472300 */
        uint32_t v_ = 0x472300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba785 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba787 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x38u);  /* 005ba789 LEA EDX,dword ptr [ESP + 0x38] */
    {   /* 005ba78d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba78e CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba793u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x5ba78eu; recomp_jump(c, 0x5ba793u); return;
}
__attribute__((noinline)) void fn_005ba793(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005ba793 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[5] = rd32((c->r[1] + 0xe8u));  /* 005ba797 MOV EBP,dword ptr [ECX + 0xe8] */
    {   /* 005ba79d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba79e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x30u);  /* 005ba79f LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 005ba7a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x9cu), (uint32_t)(0x26u));  /* 005ba7a4 MOV dword ptr [ESP + 0x9c],0x26 */
    {   /* 005ba7af CALL 0x516e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba7b4u);
        recomp_call(c, 0x516e90u);
    }
    c->eip = 0x5ba7afu; recomp_jump(c, 0x5ba7b4u); return;
}
__attribute__((noinline)) void fn_005ba7b4(X86 *RECOMP_CTX c) {
    {   /* 005ba7b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba7b5 ADD EBP,0x29c */
        uint32_t a_ = c->r[5], b_ = 0x29cu;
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
    {   /* 005ba7bb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba7bc CALL 0x546c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba7c1u);
        recomp_call(c, 0x546c80u);
    }
    c->eip = 0x5ba7bcu; recomp_jump(c, 0x5ba7c1u); return;
}
__attribute__((noinline)) void fn_005ba7c1(X86 *RECOMP_CTX c) {
    {   /* 005ba7c1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x40u);  /* 005ba7c2 LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 005ba7c6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba7c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba7c8 CALL 0x547cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba7cdu);
        recomp_call(c, 0x547cb0u);
    }
    c->eip = 0x5ba7c8u; recomp_jump(c, 0x5ba7cdu); return;
}
__attribute__((noinline)) void fn_005ba7cd(X86 *RECOMP_CTX c) {
    {   /* 005ba7cd FSUB float ptr [0xa0ff28] */
        double v_ = (double)rdf32(0xa0ff28u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005ba7d3 ADD ESP,0x18 */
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
    c->r[1] = c->r[4];  /* 005ba7d6 MOV ECX,ESP */
    {   /* 005ba7d8 FMUL float ptr [0x9f2a90] */
        double v_ = (double)rdf32(0x9f2a90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba7de MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba7e2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba7e3 FSTP float ptr [ESI + 0x880] */
        wrf32((c->r[6] + 0x880u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xadebe0u);  /* 005ba7e9 MOV EAX,dword ptr [0xadebe0] */
    {   /* 005ba7ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba7ef MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba7f1 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba7f5 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba7f9 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba7feu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba7f9u; recomp_jump(c, 0x5ba7feu); return;
}
__attribute__((noinline)) void fn_005ba7fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005ba7fe MOV EAX,dword ptr [0xadf550] */
    {   /* 005ba803 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba806 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba808 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba80c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba80d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xa8u), (uint8_t)(0x27u));  /* 005ba80e MOV byte ptr [ESP + 0xa8],0x27 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba816 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba818 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba81c MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba820 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba825u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba820u; recomp_jump(c, 0x5ba825u); return;
}
__attribute__((noinline)) void fn_005ba825(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba825 MOV ECX,ESI */
    wr8((c->r[4] + 0xa0u), (uint8_t)(0x26u));  /* 005ba827 MOV byte ptr [ESP + 0xa0],0x26 */
    {   /* 005ba82f CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba834u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba82fu; recomp_jump(c, 0x5ba834u); return;
}
__attribute__((noinline)) void fn_005ba834(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x880u));  /* 005ba834 MOV EDX,dword ptr [ESI + 0x880] */
    c->r[5] = c->r[0];  /* 005ba83a MOV EBP,EAX */
    {   /* 005ba83c PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba841 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba846 MOV ECX,EBP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 005ba848 MOV dword ptr [ESP + 0x24],EDX */
    {   /* 005ba84c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba851u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba84cu; recomp_jump(c, 0x5ba851u); return;
}
__attribute__((noinline)) void fn_005ba851(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005ba851 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005ba855 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba856 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba85b MOV ECX,EBP */
    {   /* 005ba85d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba862u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba85du; recomp_jump(c, 0x5ba862u); return;
}
__attribute__((noinline)) void fn_005ba862(X86 *RECOMP_CTX c) {
    {   /* 005ba862 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba863 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba868 MOV ECX,EBP */
    {   /* 005ba86a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba86fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba86au; recomp_jump(c, 0x5ba86fu); return;
}
__attribute__((noinline)) void fn_005ba86f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005ba86f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005ba873 CALL 0x50f4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba878u);
        recomp_call(c, 0x50f4c0u);
    }
    c->eip = 0x5ba873u; recomp_jump(c, 0x5ba878u); return;
}
__attribute__((noinline)) void fn_005ba878(X86 *RECOMP_CTX c) {
    {   /* 005ba878 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xc0000000u));  /* 005ba87a MOV dword ptr [ESP + 0x1c],0xc0000000 */
    if (c->eflags_zf) { c->eip = 0x5ba882u; recomp_jump(c, 0x5ba88cu); return; }  /* 005ba882 JE 0x5ba88c */
    c->eip = 0x5ba882u; recomp_jump(c, 0x5ba884u); return;
}
__attribute__((noinline)) void fn_005ba884(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x40000000u));  /* 005ba884 MOV dword ptr [ESP + 0x1c],0x40000000 */
    c->eip = 0x5ba884u; recomp_jump(c, 0x5ba88cu); return;
}
__attribute__((noinline)) void fn_005ba88c(X86 *RECOMP_CTX c) {
    {   /* 005ba88c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 005ba88d LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 005ba891 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba893 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba894 CALL 0x547cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba899u);
        recomp_call(c, 0x547cb0u);
    }
    c->eip = 0x5ba894u; recomp_jump(c, 0x5ba899u); return;
}
__attribute__((noinline)) void fn_005ba899(X86 *RECOMP_CTX c) {
    {   /* 005ba899 FSUB float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005ba89d ADD ESP,0x4 */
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
    c->r[1] = c->r[4];  /* 005ba8a0 MOV ECX,ESP */
    {   /* 005ba8a2 FSUB float ptr [0x9fb130] */
        double v_ = (double)rdf32(0x9fb130u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005ba8a8 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005ba8ac PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba8ad FMUL float ptr [0x9f833c] */
        double v_ = (double)rdf32(0x9f833cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005ba8b3 FSTP float ptr [ESI + 0x884] */
        wrf32((c->r[6] + 0x884u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xadec98u);  /* 005ba8b9 MOV EAX,dword ptr [0xadec98] */
    {   /* 005ba8be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba8bf MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba8c1 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba8c5 MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba8c9 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba8ceu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba8c9u; recomp_jump(c, 0x5ba8ceu); return;
}
__attribute__((noinline)) void fn_005ba8ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005ba8ce MOV EAX,dword ptr [0xadf550] */
    {   /* 005ba8d3 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005ba8d6 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005ba8d8 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005ba8dc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba8dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xa8u), (uint8_t)(0x28u));  /* 005ba8de MOV byte ptr [ESP + 0xa8],0x28 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005ba8e6 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba8e8 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba8ec MOV word ptr [ECX + 0x6],BX */
    {   /* 005ba8f0 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba8f5u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ba8f0u; recomp_jump(c, 0x5ba8f5u); return;
}
__attribute__((noinline)) void fn_005ba8f5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005ba8f5 MOV ECX,ESI */
    wr8((c->r[4] + 0xa0u), (uint8_t)(0x26u));  /* 005ba8f7 MOV byte ptr [ESP + 0xa0],0x26 */
    {   /* 005ba8ff CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba904u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5ba8ffu; recomp_jump(c, 0x5ba904u); return;
}
__attribute__((noinline)) void fn_005ba904(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x884u));  /* 005ba904 MOV EDX,dword ptr [ESI + 0x884] */
    c->r[5] = c->r[0];  /* 005ba90a MOV EBP,EAX */
    {   /* 005ba90c PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba911 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba916 MOV ECX,EBP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 005ba918 MOV dword ptr [ESP + 0x24],EDX */
    {   /* 005ba91c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba921u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba91cu; recomp_jump(c, 0x5ba921u); return;
}
__attribute__((noinline)) void fn_005ba921(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005ba921 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005ba925 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba926 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba92b MOV ECX,EBP */
    {   /* 005ba92d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba932u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba92du; recomp_jump(c, 0x5ba932u); return;
}
__attribute__((noinline)) void fn_005ba932(X86 *RECOMP_CTX c) {
    {   /* 005ba932 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba933 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ba938 MOV ECX,EBP */
    {   /* 005ba93a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba93fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ba93au; recomp_jump(c, 0x5ba93fu); return;
}
__attribute__((noinline)) void fn_005ba93f(X86 *RECOMP_CTX c) {
    {   /* 005ba93f PUSH 0x546310 */
        uint32_t v_ = 0x546310u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba944 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba946 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 005ba948 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 005ba94c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[7]));  /* 005ba94d MOV dword ptr [ESP + 0xa0],EDI */
    {   /* 005ba954 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba959u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x5ba954u; recomp_jump(c, 0x5ba959u); return;
}
__attribute__((noinline)) void fn_005ba959(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x88u));  /* 005ba959 MOV ECX,dword ptr [ESP + 0x88] */
    {   /* 005ba960 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ba961 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ba962 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005ba963 MOV AL,0x1 */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005ba965 MOV dword ptr FS:[0x0],ECX */
    {   /* 005ba96c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ba96d ADD ESP,0x84 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005ba973 RET 0x4 */
}
__attribute__((noinline)) void fn_005ba980(X86 *RECOMP_CTX c) {
    {   /* 005ba980 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba982 PUSH 0x982e38 */
        uint32_t v_ = 0x982e38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005ba987 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005ba98d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005ba98e MOV dword ptr FS:[0x0],ESP */
    {   /* 005ba995 SUB ESP,0x18 */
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
    {   /* 005ba998 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba999 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba99a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba99b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005ba99c MOV EDI,ECX */
    c->r[0] = rd32(0xae3498u);  /* 005ba99e MOV EAX,dword ptr [0xae3498] */
    {   /* 005ba9a3 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ba9a5 INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005ba9a6 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 005ba9aa INC EAX */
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
    {   /* 005ba9ab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 005ba9ac MOV EBP,EAX */
    wr32(0xae3498u, (uint32_t)(c->r[0]));  /* 005ba9ae MOV dword ptr [0xae3498],EAX */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 005ba9b3 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 005ba9b7 PUSH 0xa29af4 */
        uint32_t v_ = 0xa29af4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba9bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 005ba9bd MOV dword ptr [ESP + 0x3c],EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 005ba9c1 MOV dword ptr [ESP + 0x20],EBP */
    {   /* 005ba9c5 CALL 0x578a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba9cau);
        recomp_call(c, 0x578a80u);
    }
    c->eip = 0x5ba9c5u; recomp_jump(c, 0x5ba9cau); return;
}
__attribute__((noinline)) void fn_005ba9ca(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005ba9ca MOV ESI,EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 005ba9cc MOV dword ptr [ESP + 0x20],EBX */
    wr16((c->r[4] + 0x24u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba9d0 MOV word ptr [ESP + 0x24],BX */
    wr16((c->r[4] + 0x26u), (uint16_t)((uint16_t)c->r[3]));  /* 005ba9d5 MOV word ptr [ESP + 0x26],BX */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 005ba9da MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 005ba9de PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 005ba9df LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 005ba9e3 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba9e8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x3cu), (uint8_t)(0x1u));  /* 005ba9e9 MOV byte ptr [ESP + 0x3c],0x1 */
    {   /* 005ba9ee CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ba9f3u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5ba9eeu; recomp_jump(c, 0x5ba9f3u); return;
}
__attribute__((noinline)) void fn_005ba9f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 005ba9f3 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 005ba9f7 ADD ESP,0xc */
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
    {   /* 005ba9fa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ba9fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 005ba9fc LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 005baa00 MOV dword ptr [ESP + 0x20],EBX */
    wr16((c->r[4] + 0x24u), (uint16_t)((uint16_t)c->r[3]));  /* 005baa04 MOV word ptr [ESP + 0x24],BX */
    wr16((c->r[4] + 0x26u), (uint16_t)((uint16_t)c->r[3]));  /* 005baa09 MOV word ptr [ESP + 0x26],BX */
    {   /* 005baa0e CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baa13u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5baa0eu; recomp_jump(c, 0x5baa13u); return;
}
__attribute__((noinline)) void fn_005baa13(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005baa13 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005baa17 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 005baa18 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 005baa1b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x38u), (uint8_t)(0x2u));  /* 005baa1c MOV byte ptr [ESP + 0x38],0x2 */
    {   /* 005baa21 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baa26u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5baa21u; recomp_jump(c, 0x5baa26u); return;
}
__attribute__((noinline)) void fn_005baa26(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005baa26 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005baa2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x34u), (uint8_t)(0x1u));  /* 005baa2b MOV byte ptr [ESP + 0x34],0x1 */
    {   /* 005baa30 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baa35u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5baa30u; recomp_jump(c, 0x5baa35u); return;
}
__attribute__((noinline)) void fn_005baa35(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005baa35 FILD dword ptr [ESP + 0x14] */
    c->r[1] = c->r[6];  /* 005baa39 MOV ECX,ESI */
    {   /* 005baa3b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005baa3e PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baa43 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baa48u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5baa43u; recomp_jump(c, 0x5baa48u); return;
}
__attribute__((noinline)) void fn_005baa48(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 005baa48 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 005baa4c PUSH 0xfd0 */
        uint32_t v_ = 0xfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baa51 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baa56u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5baa51u; recomp_jump(c, 0x5baa56u); return;
}
__attribute__((noinline)) void fn_005baa56(X86 *RECOMP_CTX c) {
    {   /* 005baa56 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005baa5c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005baa5d MOV ECX,ESI */
    {   /* 005baa5f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005baa62 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baa67 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baa6cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5baa67u; recomp_jump(c, 0x5baa6cu); return;
}
__attribute__((noinline)) void fn_005baa6c(X86 *RECOMP_CTX c) {
    {   /* 005baa6c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baa6d PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005baa72 MOV ECX,ESI */
    {   /* 005baa74 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baa79u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5baa74u; recomp_jump(c, 0x5baa79u); return;
}
__attribute__((noinline)) void fn_005baa79(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 005baa79 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 005baa7d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baa7e PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005baa83 MOV ECX,ESI */
    {   /* 005baa85 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baa8au);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5baa85u; recomp_jump(c, 0x5baa8au); return;
}
__attribute__((noinline)) void fn_005baa8a(X86 *RECOMP_CTX c) {
    {   /* 005baa8a PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baa8f PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005baa94 MOV ECX,ESI */
    {   /* 005baa96 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baa9bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5baa96u; recomp_jump(c, 0x5baa9bu); return;
}
__attribute__((noinline)) void fn_005baa9b(X86 *RECOMP_CTX c) {
    {   /* 005baa9b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baa9c PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005baaa1 MOV ECX,ESI */
    {   /* 005baaa3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baaa8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5baaa3u; recomp_jump(c, 0x5baaa8u); return;
}
__attribute__((noinline)) void fn_005baaa8(X86 *RECOMP_CTX c) {
    {   /* 005baaa8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baaa9 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005baaae MOV ECX,ESI */
    {   /* 005baab0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baab5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5baab0u; recomp_jump(c, 0x5baab5u); return;
}
__attribute__((noinline)) void fn_005baab5(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005baab5 FILD dword ptr [ESP + 0x14] */
    {   /* 005baab9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005baaba MOV ECX,ESI */
    {   /* 005baabc FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005baabf PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baac4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baac9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5baac4u; recomp_jump(c, 0x5baac9u); return;
}
__attribute__((noinline)) void fn_005baac9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 005baac9 MOV EDX,dword ptr [ESP + 0x44] */
    {   /* 005baacd INC EDX */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 005baace MOV dword ptr [ESP + 0x38],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 005baad2 FILD dword ptr [ESP + 0x38] */
    {   /* 005baad6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005baad7 MOV ECX,ESI */
    {   /* 005baad9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005baadc PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baae1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baae6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5baae1u; recomp_jump(c, 0x5baae6u); return;
}
__attribute__((noinline)) void fn_005baae6(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x48u)));  /* 005baae6 FILD dword ptr [ESP + 0x48] */
    {   /* 005baaea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005baaeb MOV ECX,ESI */
    {   /* 005baaed FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005baaf0 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baaf5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baafau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5baaf5u; recomp_jump(c, 0x5baafau); return;
}
__attribute__((noinline)) void fn_005baafa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005baafa MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[7] + c->r[0] * 4u + 0x94u), (uint32_t)(c->r[6]));  /* 005baafe MOV dword ptr [EDI + EAX*0x4 + 0x94],ESI */
    {   /* 005bab05 CMP dword ptr [ESP + 0x44],-0x1 */
        uint32_t ad_ = (c->r[4] + 0x44u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + c->r[5] * 4u + 0x94u), (uint32_t)(c->r[6]));  /* 005bab0a MOV dword ptr [EDI + EBP*0x4 + 0x94],ESI */
    if (c->eflags_zf) { c->eip = 0x5bab11u; recomp_jump(c, 0x5bab6cu); return; }  /* 005bab11 JE 0x5bab6c */
    c->eip = 0x5bab11u; recomp_jump(c, 0x5bab13u); return;
}
__attribute__((noinline)) void fn_005bab13(X86 *RECOMP_CTX c) {
    {   /* 005bab13 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bab14 MOV ECX,EDI */
    {   /* 005bab16 CALL 0x5b8950 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bab1bu);
        recomp_call(c, 0x5b8950u);
    }
    c->eip = 0x5bab16u; recomp_jump(c, 0x5bab1bu); return;
}
__attribute__((noinline)) void fn_005bab1b(X86 *RECOMP_CTX c) {
    {   /* 005bab1b FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bab1f PUSH 0xcf000000 */
        uint32_t v_ = 0xcf000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bab24 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bab29 MOV ECX,ESI */
    {   /* 005bab2b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bab30u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bab2bu; recomp_jump(c, 0x5bab30u); return;
}
__attribute__((noinline)) void fn_005bab30(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 005bab30 MOV EDI,dword ptr [ESP + 0x38] */
    {   /* 005bab34 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bab35 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bab3a MOV ECX,ESI */
    {   /* 005bab3c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bab41u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bab3cu; recomp_jump(c, 0x5bab41u); return;
}
__attribute__((noinline)) void fn_005bab41(X86 *RECOMP_CTX c) {
    {   /* 005bab41 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bab42 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bab47 MOV ECX,ESI */
    {   /* 005bab49 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bab4eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bab49u; recomp_jump(c, 0x5bab4eu); return;
}
__attribute__((noinline)) void fn_005bab4e(X86 *RECOMP_CTX c) {
    {   /* 005bab4e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bab4f PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bab54 MOV ECX,ESI */
    {   /* 005bab56 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bab5bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bab56u; recomp_jump(c, 0x5bab5bu); return;
}
__attribute__((noinline)) void fn_005bab5b(X86 *RECOMP_CTX c) {
    {   /* 005bab5b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bab60 PUSH 0xfc2 */
        uint32_t v_ = 0xfc2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bab65 MOV ECX,ESI */
    {   /* 005bab67 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bab6cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bab67u; recomp_jump(c, 0x5bab6cu); return;
}
__attribute__((noinline)) void fn_005bab6c(X86 *RECOMP_CTX c) {
    {   /* 005bab6c CMP byte ptr [ESP + 0x4c],BL */
        uint32_t ad_ = (c->r[4] + 0x4cu);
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
    if (c->eflags_zf) { c->eip = 0x5bab70u; recomp_jump(c, 0x5bab83u); return; }  /* 005bab70 JE 0x5bab83 */
    c->eip = 0x5bab70u; recomp_jump(c, 0x5bab72u); return;
}
__attribute__((noinline)) void fn_005bab72(X86 *RECOMP_CTX c) {
    {   /* 005bab72 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bab77 PUSH 0xff0 */
        uint32_t v_ = 0xff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bab7c MOV ECX,ESI */
    {   /* 005bab7e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bab83u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bab7eu; recomp_jump(c, 0x5bab83u); return;
}
__attribute__((noinline)) void fn_005bab83(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005bab83 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 005bab87 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bab88 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bab8du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bab88u; recomp_jump(c, 0x5bab8du); return;
}
__attribute__((noinline)) void fn_005bab8d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 005bab8d MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 005bab91 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bab92 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bab97u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bab92u; recomp_jump(c, 0x5bab97u); return;
}
__attribute__((noinline)) void fn_005bab97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005bab97 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 005bab9b ADD ESP,0x8 */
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
    {   /* 005bab9e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 005bab9f MOV EAX,ESI */
    {   /* 005baba1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005baba2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005baba3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005baba4 MOV dword ptr FS:[0x0],ECX */
    {   /* 005babab ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 005babae RET 0x18 */
}
__attribute__((noinline)) void fn_005babc0(X86 *RECOMP_CTX c) {
    {   /* 005babc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005babc2 PUSH 0x983410 */
        uint32_t v_ = 0x983410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005babc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005babcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005babce MOV dword ptr FS:[0x0],ESP */
    {   /* 005babd5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005babd6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005babd7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005babd8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005babd9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005babda MOV ESI,ECX */
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 005babdc MOV EBX,dword ptr [ESP + 0x2c] */
    {   /* 005babe0 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005babe3 MOV ECX,ESP */
    {   /* 005babe5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[4]));  /* 005babe7 MOV dword ptr [ESP + 0x18],ESP */
    {   /* 005babeb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005babec PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x1u));  /* 005babed MOV dword ptr [ESP + 0x2c],0x1 */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 005babf5 MOV dword ptr [ECX],EAX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 005babf7 MOV word ptr [ECX + 0x4],AX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 005babfb MOV word ptr [ECX + 0x6],AX */
    {   /* 005babff CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac04u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5babffu; recomp_jump(c, 0x5bac04u); return;
}
__attribute__((noinline)) void fn_005bac04(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bac04 MOV ECX,ESI */
    {   /* 005bac06 CALL 0x5b4f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac0bu);
        recomp_call(c, 0x5b4f80u);
    }
    c->eip = 0x5bac06u; recomp_jump(c, 0x5bac0bu); return;
}
__attribute__((noinline)) void fn_005bac0b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005bac0b MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005bac0e PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bac13 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005bac18 MOV EDI,EAX */
    {   /* 005bac1a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac1fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bac1au; recomp_jump(c, 0x5bac1fu); return;
}
__attribute__((noinline)) void fn_005bac1f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x4u));  /* 005bac1f MOV EBP,dword ptr [ESI + 0x4] */
    {   /* 005bac22 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bac27 MOV ECX,EDI */
    {   /* 005bac29 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac2eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bac29u; recomp_jump(c, 0x5bac2eu); return;
}
__attribute__((noinline)) void fn_005bac2e(X86 *RECOMP_CTX c) {
    {   /* 005bac2e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bac2f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bac32 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005bac37 MOV ECX,EBP */
    {   /* 005bac39 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac3eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bac39u; recomp_jump(c, 0x5bac3eu); return;
}
__attribute__((noinline)) void fn_005bac3e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x4u));  /* 005bac3e MOV EBP,dword ptr [ESI + 0x4] */
    {   /* 005bac41 PUSH 0xfd0 */
        uint32_t v_ = 0xfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bac46 MOV ECX,EDI */
    {   /* 005bac48 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac4du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bac48u; recomp_jump(c, 0x5bac4du); return;
}
__attribute__((noinline)) void fn_005bac4d(X86 *RECOMP_CTX c) {
    {   /* 005bac4d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bac4e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bac51 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005bac56 MOV ECX,EBP */
    {   /* 005bac58 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac5du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bac58u; recomp_jump(c, 0x5bac5du); return;
}
__attribute__((noinline)) void fn_005bac5d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 005bac5d MOV AL,byte ptr [ESP + 0x34] */
    {   /* 005bac61 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bac63u; recomp_jump(c, 0x5bac6fu); return; }  /* 005bac63 JE 0x5bac6f */
    c->eip = 0x5bac63u; recomp_jump(c, 0x5bac65u); return;
}
__attribute__((noinline)) void fn_005bac65(X86 *RECOMP_CTX c) {
    {   /* 005bac65 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bac67 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bac68 MOV ECX,ESI */
    {   /* 005bac6a CALL 0x5b8b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac6fu);
        recomp_call(c, 0x5b8b80u);
    }
    c->eip = 0x5bac6au; recomp_jump(c, 0x5bac6fu); return;
}
__attribute__((noinline)) void fn_005bac6f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005bac6f MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005bac72 PUSH 0xc97423f0 */
        uint32_t v_ = 0xc97423f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bac77 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bac7c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac81u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bac7cu; recomp_jump(c, 0x5bac81u); return;
}
__attribute__((noinline)) void fn_005bac81(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x34u));  /* 005bac81 MOV ESI,dword ptr [ESI + 0x34] */
    {   /* 005bac84 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bac86 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bac8b MOV ECX,ESI */
    {   /* 005bac8d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac92u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bac8du; recomp_jump(c, 0x5bac92u); return;
}
__attribute__((noinline)) void fn_005bac92(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 005bac92 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 005bac96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bac97 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bac9cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bac97u; recomp_jump(c, 0x5bac9cu); return;
}
__attribute__((noinline)) void fn_005bac9c(X86 *RECOMP_CTX c) {
    {   /* 005bac9c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bac9d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baca2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bac9du; recomp_jump(c, 0x5baca2u); return;
}
__attribute__((noinline)) void fn_005baca2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005baca2 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 005baca6 ADD ESP,0x8 */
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
    {   /* 005baca9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bacaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bacab POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bacac MOV dword ptr FS:[0x0],ECX */
    {   /* 005bacb3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bacb4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 005bacb7 RET 0x14 */
}
__attribute__((noinline)) void fn_005bacc0(X86 *RECOMP_CTX c) {
    {   /* 005bacc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bacc2 PUSH 0x983440 */
        uint32_t v_ = 0x983440u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005bacc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005baccd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005bacce MOV dword ptr FS:[0x0],ESP */
    {   /* 005bacd5 SUB ESP,0x10 */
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
    {   /* 005bacd8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bacd9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bacda PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bacdb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005bacdc MOV EDI,ECX */
    c->r[1] = rd32(0xad51d4u);  /* 005bacde MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005bace4 MOV EAX,dword ptr [ECX] */
    {   /* 005bace6 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bacecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bace6u; recomp_jump(c, 0x5bacecu); return;
}
__attribute__((noinline)) void fn_005bacec(X86 *RECOMP_CTX c) {
    {   /* 005bacec PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bacf1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bacf4 MOV ECX,ESP */
    {   /* 005bacf6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[4]));  /* 005bacf8 MOV dword ptr [ESP + 0x1c],ESP */
    c->r[5] = c->r[0];  /* 005bacfc MOV EBP,EAX */
    c->r[0] = rd32(0xadf978u);  /* 005bacfe MOV EAX,dword ptr [0xadf978] */
    {   /* 005bad03 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bad04 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bad05 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bad07 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bad0b MOV word ptr [ECX + 0x6],SI */
    {   /* 005bad0f CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bad14u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bad0fu; recomp_jump(c, 0x5bad14u); return;
}
__attribute__((noinline)) void fn_005bad14(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005bad14 MOV EAX,dword ptr [0xadf398] */
    {   /* 005bad19 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bad1c MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bad1e MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bad22 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bad23 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[6]));  /* 005bad24 MOV dword ptr [ESP + 0x44],ESI */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bad28 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bad2a MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bad2e MOV word ptr [ECX + 0x6],SI */
    {   /* 005bad32 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bad37u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bad32u; recomp_jump(c, 0x5bad37u); return;
}
__attribute__((noinline)) void fn_005bad37(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bad37 MOV ECX,EDI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0xffffffffu));  /* 005bad39 MOV dword ptr [ESP + 0x3c],0xffffffff */
    {   /* 005bad41 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bad46u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bad41u; recomp_jump(c, 0x5bad46u); return;
}
__attribute__((noinline)) void fn_005bad46(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bad46 MOV ECX,EAX */
    {   /* 005bad48 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bad4du);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5bad48u; recomp_jump(c, 0x5bad4du); return;
}
__attribute__((noinline)) void fn_005bad4d(X86 *RECOMP_CTX c) {
    {   /* 005bad4d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bad4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 005bad4f LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 005bad53 MOV dword ptr [ESP + 0x20],ESI */
    wr16((c->r[4] + 0x24u), (uint16_t)((uint16_t)c->r[6]));  /* 005bad57 MOV word ptr [ESP + 0x24],SI */
    wr16((c->r[4] + 0x26u), (uint16_t)((uint16_t)c->r[6]));  /* 005bad5c MOV word ptr [ESP + 0x26],SI */
    {   /* 005bad61 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bad66u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bad61u; recomp_jump(c, 0x5bad66u); return;
}
__attribute__((noinline)) void fn_005bad66(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf100u);  /* 005bad66 MOV ECX,dword ptr [0xadf100] */
    {   /* 005bad6c CMP ECX,ESI */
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
    c->r[3] = 0x1u;  /* 005bad6e MOV EBX,0x1 */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 005bad73 MOV dword ptr [ESP + 0x28],EBX */
    if (c->eflags_zf) { c->eip = 0x5bad77u; recomp_jump(c, 0x5bad93u); return; }  /* 005bad77 JE 0x5bad93 */
    c->eip = 0x5bad77u; recomp_jump(c, 0x5bad79u); return;
}
__attribute__((noinline)) void fn_005bad79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005bad79 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005bad7d CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x5bad7fu; recomp_jump(c, 0x5bad93u); return; }  /* 005bad7f JE 0x5bad93 */
    c->eip = 0x5bad7fu; recomp_jump(c, 0x5bad81u); return;
}
__attribute__((noinline)) void fn_005bad81(X86 *RECOMP_CTX c) {
    {   /* 005bad81 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bad82 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bad83 CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x5bad88u);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x5bad83u; recomp_jump(c, 0x5bad88u); return;
}
__attribute__((noinline)) void fn_005bad88(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf100u);  /* 005bad88 MOV ECX,dword ptr [0xadf100] */
    {   /* 005bad8e ADD ESP,0x8 */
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
    c->eip = 0x5bad91u; recomp_jump(c, 0x5bad9eu); return;  /* 005bad91 JMP 0x5bad9e */
}
__attribute__((noinline)) void fn_005bad93(X86 *RECOMP_CTX c) {
    {   /* 005bad93 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bad95 CMP ECX,ESI */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005bad97 SETE AL */
    c->r[0] = (c->r[0] + c->r[0] + 0xffffffffu);  /* 005bad9a LEA EAX,dword ptr [EAX + EAX*0x1 + -0x1] */
    c->eip = 0x5bad9au; recomp_jump(c, 0x5bad9eu); return;
}
__attribute__((noinline)) void fn_005bad9e(X86 *RECOMP_CTX c) {
    {   /* 005bad9e CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x5bada0u; recomp_jump(c, 0x5bae07u); return; }  /* 005bada0 JNE 0x5bae07 */
    c->eip = 0x5bada0u; recomp_jump(c, 0x5bada2u); return;
}
__attribute__((noinline)) void fn_005bada2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf978u);  /* 005bada2 MOV EAX,dword ptr [0xadf978] */
    {   /* 005bada7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bada8 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005badad SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005badb0 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005badb2 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005badb6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005badb7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005badb8 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005badba MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005badbe MOV word ptr [ECX + 0x6],SI */
    {   /* 005badc2 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5badc7u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5badc2u; recomp_jump(c, 0x5badc7u); return;
}
__attribute__((noinline)) void fn_005badc7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005badc7 MOV EAX,dword ptr [0xadf398] */
    {   /* 005badcc SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005badcf MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005badd1 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005badd5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005badd6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x48u), (uint8_t)(0x2u));  /* 005badd7 MOV byte ptr [ESP + 0x48],0x2 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005baddc MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005badde MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bade2 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bade6 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5badebu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bade6u; recomp_jump(c, 0x5badebu); return;
}
__attribute__((noinline)) void fn_005badeb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005badeb MOV ECX,EDI */
    wr8((c->r[4] + 0x40u), (uint8_t)((uint8_t)c->r[3]));  /* 005baded MOV byte ptr [ESP + 0x40],BL */
    {   /* 005badf1 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5badf6u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5badf1u; recomp_jump(c, 0x5badf6u); return;
}
__attribute__((noinline)) void fn_005badf6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005badf6 MOV ECX,EAX */
    {   /* 005badf8 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5badfdu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5badf8u; recomp_jump(c, 0x5badfdu); return;
}
__attribute__((noinline)) void fn_005badfd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x28u));  /* 005badfd MOV EDX,dword ptr [EBP + 0x28] */
    c->r[1] = (c->r[5] + 0x24u);  /* 005bae00 LEA ECX,dword ptr [EBP + 0x24] */
    {   /* 005bae03 OR EDX,EBX */
        uint32_t r_ = (c->r[2] | c->r[3]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5bae05u; recomp_jump(c, 0x5bae70u); return;  /* 005bae05 JMP 0x5bae70 */
}
__attribute__((noinline)) void fn_005bae07(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf070u);  /* 005bae07 MOV EAX,dword ptr [0xadf070] */
    {   /* 005bae0c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf978u);  /* 005bae0d MOV EAX,dword ptr [0xadf978] */
    {   /* 005bae12 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bae17 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bae1a MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bae1c MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bae20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bae21 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bae22 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bae24 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bae28 MOV word ptr [ECX + 0x6],SI */
    {   /* 005bae2c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bae31u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bae2cu; recomp_jump(c, 0x5bae31u); return;
}
__attribute__((noinline)) void fn_005bae31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005bae31 MOV EAX,dword ptr [0xadf398] */
    {   /* 005bae36 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bae39 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bae3b MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bae3f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bae40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x48u), (uint8_t)(0x3u));  /* 005bae41 MOV byte ptr [ESP + 0x48],0x3 */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 005bae46 MOV dword ptr [ECX],ESI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[6]));  /* 005bae48 MOV word ptr [ECX + 0x4],SI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[6]));  /* 005bae4c MOV word ptr [ECX + 0x6],SI */
    {   /* 005bae50 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bae55u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bae50u; recomp_jump(c, 0x5bae55u); return;
}
__attribute__((noinline)) void fn_005bae55(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bae55 MOV ECX,EDI */
    wr8((c->r[4] + 0x40u), (uint8_t)((uint8_t)c->r[3]));  /* 005bae57 MOV byte ptr [ESP + 0x40],BL */
    {   /* 005bae5b CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bae60u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bae5bu; recomp_jump(c, 0x5bae60u); return;
}
__attribute__((noinline)) void fn_005bae60(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bae60 MOV ECX,EAX */
    {   /* 005bae62 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bae67u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bae62u; recomp_jump(c, 0x5bae67u); return;
}
__attribute__((noinline)) void fn_005bae67(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x28u));  /* 005bae67 MOV EDX,dword ptr [EBP + 0x28] */
    c->r[1] = (c->r[5] + 0x24u);  /* 005bae6a LEA ECX,dword ptr [EBP + 0x24] */
    {   /* 005bae6d AND EDX,0xfffffffe */
        uint32_t r_ = (c->r[2] & 0xfffffffeu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5bae6du; recomp_jump(c, 0x5bae70u); return;
}
__attribute__((noinline)) void fn_005bae70(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 005bae70 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(c->r[1]);  /* 005bae73 MOV EDX,dword ptr [ECX] */
    {   /* 005bae75 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bae77 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bae7au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bae77u; recomp_jump(c, 0x5bae7au); return;
}
__attribute__((noinline)) void fn_005bae7a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005bae7a MOV ECX,EDI */
    {   /* 005bae7c CALL 0x5b5ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bae81u);
        recomp_call(c, 0x5b5ed0u);
    }
    c->eip = 0x5bae7cu; recomp_jump(c, 0x5bae81u); return;
}
__attribute__((noinline)) void fn_005bae81(X86 *RECOMP_CTX c) {
    {   /* 005bae81 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bae82 CALL 0x5b6600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bae87u);
        recomp_call(c, 0x5b6600u);
    }
    c->eip = 0x5bae82u; recomp_jump(c, 0x5bae87u); return;
}
__attribute__((noinline)) void fn_005bae87(X86 *RECOMP_CTX c) {
    {   /* 005bae87 ADD ESP,0x4 */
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
    {   /* 005bae8a CALL 0x5b4660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bae8fu);
        recomp_call(c, 0x5b4660u);
    }
    c->eip = 0x5bae8au; recomp_jump(c, 0x5bae8fu); return;
}
__attribute__((noinline)) void fn_005bae8f(X86 *RECOMP_CTX c) {
    {   /* 005bae8f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bae90 MOV ECX,EDI */
    {   /* 005bae92 CALL 0x5b9310 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bae97u);
        recomp_call(c, 0x5b9310u);
    }
    c->eip = 0x5bae92u; recomp_jump(c, 0x5bae97u); return;
}
__attribute__((noinline)) void fn_005bae97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005bae97 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005bae9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bae9c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baea1u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5bae9cu; recomp_jump(c, 0x5baea1u); return;
}
__attribute__((noinline)) void fn_005baea1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005baea1 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 005baea5 ADD ESP,0x4 */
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
    {   /* 005baea8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005baea9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005baeaa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005baeab MOV dword ptr FS:[0x0],ECX */
    {   /* 005baeb2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005baeb3 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005baeb6 RET */
}
__attribute__((noinline)) void fn_005baec0(X86 *RECOMP_CTX c) {
    {   /* 005baec0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baec2 PUSH 0x983488 */
        uint32_t v_ = 0x983488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005baec7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005baecd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005baece MOV dword ptr FS:[0x0],ESP */
    {   /* 005baed5 SUB ESP,0x10 */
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
    {   /* 005baed8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baed9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baeda PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005baedb MOV ESI,ECX */
    c->r[1] = rd32(0xad51d4u);  /* 005baedd MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005baee3 MOV EAX,dword ptr [ECX] */
    {   /* 005baee5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baee6 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5baeecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5baee6u; recomp_jump(c, 0x5baeecu); return;
}
__attribute__((noinline)) void fn_005baeec(X86 *RECOMP_CTX c) {
    {   /* 005baeec PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baef1 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005baef4 MOV ECX,ESP */
    {   /* 005baef6 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005baef8 MOV dword ptr [ESP + 0x24],ESP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 005baefc MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32(0xadf398u);  /* 005baf00 MOV EAX,dword ptr [0xadf398] */
    {   /* 005baf05 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baf06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005baf07 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005baf09 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005baf0d MOV word ptr [ECX + 0x6],BX */
    {   /* 005baf11 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baf16u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5baf11u; recomp_jump(c, 0x5baf16u); return;
}
__attribute__((noinline)) void fn_005baf16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005baf16 MOV EAX,dword ptr [0xadf398] */
    {   /* 005baf1b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005baf1e MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005baf20 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005baf24 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005baf25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 005baf26 MOV dword ptr [ESP + 0x44],EBX */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005baf2a MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005baf2c MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005baf30 MOV word ptr [ECX + 0x6],BX */
    {   /* 005baf34 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baf39u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5baf34u; recomp_jump(c, 0x5baf39u); return;
}
__attribute__((noinline)) void fn_005baf39(X86 *RECOMP_CTX c) {
    {   /* 005baf39 OR EBP,0xffffffff */
        uint32_t r_ = (c->r[5] | 0xffffffffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 005baf3c MOV ECX,ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[5]));  /* 005baf3e MOV dword ptr [ESP + 0x3c],EBP */
    {   /* 005baf42 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baf47u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5baf42u; recomp_jump(c, 0x5baf47u); return;
}
__attribute__((noinline)) void fn_005baf47(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005baf47 MOV ECX,EAX */
    {   /* 005baf49 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baf4eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5baf49u; recomp_jump(c, 0x5baf4eu); return;
}
__attribute__((noinline)) void fn_005baf4e(X86 *RECOMP_CTX c) {
    {   /* 005baf4e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baf53u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5baf4eu; recomp_jump(c, 0x5baf53u); return;
}
__attribute__((noinline)) void fn_005baf53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 005baf53 MOV ECX,dword ptr [0xad76b4] */
    {   /* 005baf59 ADD ECX,0x44 */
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
    {   /* 005baf5c CMP ECX,EBX */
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
    c->r[2] = c->r[5];  /* 005baf5e MOV EDX,EBP */
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[3]));  /* 005baf60 MOV byte ptr [ESP + 0x13],BL */
    wr8((c->r[4] + 0x12u), (uint8_t)((uint8_t)c->r[3]));  /* 005baf64 MOV byte ptr [ESP + 0x12],BL */
    if (c->eflags_zf) { c->eip = 0x5baf68u; recomp_jump(c, 0x5baf94u); return; }  /* 005baf68 JE 0x5baf94 */
    c->eip = 0x5baf68u; recomp_jump(c, 0x5baf6au); return;
}
__attribute__((noinline)) void fn_005baf6a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 005baf6a LEA EBX,dword ptr [EBX] */
    c->eip = 0x5baf6au; recomp_jump(c, 0x5baf70u); return;
}
__attribute__((noinline)) void fn_005baf70(X86 *RECOMP_CTX c) {
    {   /* 005baf70 CMP EDX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x5baf72u; recomp_jump(c, 0x5bb12cu); return; }  /* 005baf72 JE 0x5bb12c */
    c->eip = 0x5baf72u; recomp_jump(c, 0x5baf78u); return;
}
__attribute__((noinline)) void fn_005baf78(X86 *RECOMP_CTX c) {
    {   /* 005baf78 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5baf7au; recomp_jump(c, 0x5baf89u); return; }  /* 005baf7a JE 0x5baf89 */
    c->eip = 0x5baf7au; recomp_jump(c, 0x5baf7cu); return;
}
__attribute__((noinline)) void fn_005baf7c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[1]);  /* 005baf7c MOV EDI,dword ptr [ECX] */
    {   /* 005baf7e CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5baf80u; recomp_jump(c, 0x5baf89u); return; }  /* 005baf80 JE 0x5baf89 */
    c->eip = 0x5baf80u; recomp_jump(c, 0x5baf82u); return;
}
__attribute__((noinline)) void fn_005baf82(X86 *RECOMP_CTX c) {
    {   /* 005baf82 TEST byte ptr [EDI + 0x70],0x1 */
        uint32_t r_ = (rd8((c->r[7] + 0x70u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5baf86u; recomp_jump(c, 0x5baf89u); return; }  /* 005baf86 JE 0x5baf89 */
    c->eip = 0x5baf86u; recomp_jump(c, 0x5baf88u); return;
}
__attribute__((noinline)) void fn_005baf88(X86 *RECOMP_CTX c) {
    {   /* 005baf88 INC EDX */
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
    c->eip = 0x5baf88u; recomp_jump(c, 0x5baf89u); return;
}
__attribute__((noinline)) void fn_005baf89(X86 *RECOMP_CTX c) {
    {   /* 005baf89 CMP EDX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x5baf8bu; recomp_jump(c, 0x5baf90u); return; }  /* 005baf8b JE 0x5baf90 */
    c->eip = 0x5baf8bu; recomp_jump(c, 0x5baf8du); return;
}
__attribute__((noinline)) void fn_005baf8d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 005baf8d MOV ECX,dword ptr [ECX + 0x4] */
    c->eip = 0x5baf8du; recomp_jump(c, 0x5baf90u); return;
}
__attribute__((noinline)) void fn_005baf90(X86 *RECOMP_CTX c) {
    {   /* 005baf90 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5baf92u; recomp_jump(c, 0x5baf70u); return; }  /* 005baf92 JNE 0x5baf70 */
    c->eip = 0x5baf92u; recomp_jump(c, 0x5baf94u); return;
}
__attribute__((noinline)) void fn_005baf94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadecd8u);  /* 005baf94 MOV ECX,dword ptr [0xadecd8] */
    c->r[0] = rd32(0xadf398u);  /* 005baf9a MOV EAX,dword ptr [0xadf398] */
    {   /* 005baf9f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bafa0 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bafa5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bafa8 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bafaa MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bafae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bafaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bafb0 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bafb2 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bafb6 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bafba CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bafbfu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bafbau; recomp_jump(c, 0x5bafbfu); return;
}
__attribute__((noinline)) void fn_005bafbf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005bafbf MOV EAX,dword ptr [0xadf398] */
    {   /* 005bafc4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bafc7 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bafc9 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bafcd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bafce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x5u));  /* 005bafcf MOV dword ptr [ESP + 0x48],0x5 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bafd7 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bafd9 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bafdd MOV word ptr [ECX + 0x6],BX */
    {   /* 005bafe1 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bafe6u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bafe1u; recomp_jump(c, 0x5bafe6u); return;
}
__attribute__((noinline)) void fn_005bafe6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bafe6 MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bafe8 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bafec CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baff1u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bafecu; recomp_jump(c, 0x5baff1u); return;
}
__attribute__((noinline)) void fn_005baff1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005baff1 MOV ECX,EAX */
    {   /* 005baff3 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5baff8u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5baff3u; recomp_jump(c, 0x5baff8u); return;
}
__attribute__((noinline)) void fn_005baff8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf5d8u);  /* 005baff8 MOV EAX,dword ptr [0xadf5d8] */
    {   /* 005baffd PUSH 0x9f23b8 */
        uint32_t v_ = 0x9f23b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb002 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb007 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bb00a MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bb00c MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bb010 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb011 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bb012 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb014 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb018 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bb01c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb021u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bb01cu; recomp_jump(c, 0x5bb021u); return;
}
__attribute__((noinline)) void fn_005bb021(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(0x6u));  /* 005bb021 MOV dword ptr [ESP + 0x38],0x6 */
    c->eip = 0x5bb021u; recomp_jump(c, 0x5bb029u); return;
}
__attribute__((noinline)) void fn_005bb029(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005bb029 MOV EAX,dword ptr [0xadf398] */
    {   /* 005bb02e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bb031 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bb033 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bb037 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb038 MOV word ptr [ECX + 0x6],BX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb03c MOV word ptr [ECX + 0x4],BX */
    {   /* 005bb040 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bb041 MOV dword ptr [ECX],EBX */
    {   /* 005bb043 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb048u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bb043u; recomp_jump(c, 0x5bb048u); return;
}
__attribute__((noinline)) void fn_005bb048(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bb048 MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bb04a MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bb04e CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb053u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bb04eu; recomp_jump(c, 0x5bb053u); return;
}
__attribute__((noinline)) void fn_005bb053(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bb053 MOV ECX,EAX */
    {   /* 005bb055 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb05au);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bb055u; recomp_jump(c, 0x5bb05au); return;
}
__attribute__((noinline)) void fn_005bb05a(X86 *RECOMP_CTX c) {
    {   /* 005bb05a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb05b MOV ECX,ESI */
    {   /* 005bb05d CALL 0x5b83c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb062u);
        recomp_call(c, 0x5b83c0u);
    }
    c->eip = 0x5bb05du; recomp_jump(c, 0x5bb062u); return;
}
__attribute__((noinline)) void fn_005bb062(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bb062 MOV ECX,ESI */
    {   /* 005bb064 CALL 0x5b8ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb069u);
        recomp_call(c, 0x5b8ec0u);
    }
    c->eip = 0x5bb064u; recomp_jump(c, 0x5bb069u); return;
}
__attribute__((noinline)) void fn_005bb069(X86 *RECOMP_CTX c) {
    {   /* 005bb069 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb06b CALL 0x5b6600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb070u);
        recomp_call(c, 0x5b6600u);
    }
    c->eip = 0x5bb06bu; recomp_jump(c, 0x5bb070u); return;
}
__attribute__((noinline)) void fn_005bb070(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x17u))) & 0xffu);  /* 005bb070 MOV DL,byte ptr [ESP + 0x17] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x16u))) & 0xffu);  /* 005bb074 MOV AL,byte ptr [ESP + 0x16] */
    {   /* 005bb078 ADD ESP,0x4 */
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
    {   /* 005bb07b CMP AL,DL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb07du; recomp_jump(c, 0x5bb33bu); return; }  /* 005bb07d JE 0x5bb33b */
    c->eip = 0x5bb07du; recomp_jump(c, 0x5bb083u); return;
}
__attribute__((noinline)) void fn_005bb083(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb083 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32((c->r[1] + 0x3cu));  /* 005bb089 MOV EAX,dword ptr [ECX + 0x3c] */
    c->r[5] = rd32((c->r[0] + 0x104u));  /* 005bb08c MOV EBP,dword ptr [EAX + 0x104] */
    {   /* 005bb092 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb093 CALL 0x4d8480 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb098u);
        recomp_call(c, 0x4d8480u);
    }
    c->eip = 0x5bb093u; recomp_jump(c, 0x5bb098u); return;
}
__attribute__((noinline)) void fn_005bb098(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 005bb098 MOV AL,byte ptr [ESP + 0x12] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005bb09c MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[1] + 0xacu));  /* 005bb0a0 MOV EDX,dword ptr [ECX + 0xac] */
    {   /* 005bb0a6 ADD ECX,0xac */
        uint32_t a_ = c->r[1], b_ = 0xacu;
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
    {   /* 005bb0ac CMP AL,BL */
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
    c->r[0] = rd32(0xadf2b0u);  /* 005bb0ae MOV EAX,dword ptr [0xadf2b0] */
    if (!c->eflags_zf) { c->eip = 0x5bb0b3u; recomp_jump(c, 0x5bb0bau); return; }  /* 005bb0b3 JNE 0x5bb0ba */
    c->eip = 0x5bb0b3u; recomp_jump(c, 0x5bb0b5u); return;
}
__attribute__((noinline)) void fn_005bb0b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf8f0u);  /* 005bb0b5 MOV EAX,dword ptr [0xadf8f0] */
    c->eip = 0x5bb0b5u; recomp_jump(c, 0x5bb0bau); return;
}
__attribute__((noinline)) void fn_005bb0ba(X86 *RECOMP_CTX c) {
    {   /* 005bb0ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb0bb CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb0beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb0bbu; recomp_jump(c, 0x5bb0beu); return;
}
__attribute__((noinline)) void fn_005bb0be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb0be MOV ECX,dword ptr [0xad51d4] */
    wr8(0xad7d80u, (uint8_t)(0x1u));  /* 005bb0c4 MOV byte ptr [0xad7d80],0x1 */
    {   /* 005bb0cb CALL 0x645e80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb0d0u);
        recomp_call(c, 0x645e80u);
    }
    c->eip = 0x5bb0cbu; recomp_jump(c, 0x5bb0d0u); return;
}
__attribute__((noinline)) void fn_005bb0d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 005bb0d0 MOV EDX,dword ptr [EBP] */
    c->r[7] = c->r[0];  /* 005bb0d3 MOV EDI,EAX */
    {   /* 005bb0d5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb0d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005bb0d8 MOV ECX,EBP */
    {   /* 005bb0da CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb0e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb0dau; recomp_jump(c, 0x5bb0e0u); return;
}
__attribute__((noinline)) void fn_005bb0e0(X86 *RECOMP_CTX c) {
    {   /* 005bb0e0 PUSH 0x9f3a24 */
        uint32_t v_ = 0x9f3a24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bb0e5 MOV ECX,EDI */
    wr8(0xad7d80u, (uint8_t)((uint8_t)c->r[3]));  /* 005bb0e7 MOV byte ptr [0xad7d80],BL */
    {   /* 005bb0ed CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb0f2u);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x5bb0edu; recomp_jump(c, 0x5bb0f2u); return;
}
__attribute__((noinline)) void fn_005bb0f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005bb0f2 MOV EAX,dword ptr [EDI] */
    {   /* 005bb0f4 PUSH 0xa29b0c */
        uint32_t v_ = 0xa29b0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bb0f9 MOV ECX,EDI */
    {   /* 005bb0fb CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb0feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb0fbu; recomp_jump(c, 0x5bb0feu); return;
}
__attribute__((noinline)) void fn_005bb0fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb0fe MOV ECX,dword ptr [0xad51d4] */
    wr32(0xae476cu, (uint32_t)(c->r[0]));  /* 005bb104 MOV dword ptr [0xae476c],EAX */
    c->r[2] = rd32(c->r[1]);  /* 005bb109 MOV EDX,dword ptr [ECX] */
    {   /* 005bb10b CALL dword ptr [EDX + 0x148] */
        uint32_t t_ = rd32((c->r[2] + 0x148u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb111u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb10bu; recomp_jump(c, 0x5bb111u); return;
}
__attribute__((noinline)) void fn_005bb111(X86 *RECOMP_CTX c) {
    {   /* 005bb111 CALL 0x5b4660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb116u);
        recomp_call(c, 0x5b4660u);
    }
    c->eip = 0x5bb111u; recomp_jump(c, 0x5bb116u); return;
}
__attribute__((noinline)) void fn_005bb116(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005bb116 MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 005bb11b MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005bb11e MOV EDX,dword ptr [ECX] */
    {   /* 005bb120 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb121 CALL dword ptr [EDX + 0x380] */
        uint32_t t_ = rd32((c->r[2] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb127u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb121u; recomp_jump(c, 0x5bb127u); return;
}
__attribute__((noinline)) void fn_005bb127(X86 *RECOMP_CTX c) {
    c->eip = 0x5bb127u; recomp_jump(c, 0x5bb340u); return;  /* 005bb127 JMP 0x5bb340 */
}
__attribute__((noinline)) void fn_005bb12c(X86 *RECOMP_CTX c) {
    {   /* 005bb12c CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5bb12eu; recomp_jump(c, 0x5baf94u); return; }  /* 005bb12e JE 0x5baf94 */
    c->eip = 0x5bb12eu; recomp_jump(c, 0x5bb134u); return;
}
__attribute__((noinline)) void fn_005bb134(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[1]);  /* 005bb134 MOV EDI,dword ptr [ECX] */
    {   /* 005bb136 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5bb138u; recomp_jump(c, 0x5bb304u); return; }  /* 005bb138 JE 0x5bb304 */
    c->eip = 0x5bb138u; recomp_jump(c, 0x5bb13eu); return;
}
__attribute__((noinline)) void fn_005bb13e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005bb13e MOV ECX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[1] + 0xe8u));  /* 005bb142 MOV ECX,dword ptr [ECX + 0xe8] */
    {   /* 005bb148 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb149 CALL 0x520aa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb14eu);
        recomp_call(c, 0x520aa0u);
    }
    c->eip = 0x5bb149u; recomp_jump(c, 0x5bb14eu); return;
}
__attribute__((noinline)) void fn_005bb14e(X86 *RECOMP_CTX c) {
    {   /* 005bb14e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 005bb150 MOV EAX,dword ptr [EDI + 0x1c] */
    wr8((c->r[4] + 0x13u), (uint8_t)((!c->eflags_zf) ? 1u : 0u));  /* 005bb153 SETNE byte ptr [ESP + 0x13] */
    {   /* 005bb158 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5bb15au; recomp_jump(c, 0x5bb161u); return; }  /* 005bb15a JNE 0x5bb161 */
    c->eip = 0x5bb15au; recomp_jump(c, 0x5bb15cu); return;
}
__attribute__((noinline)) void fn_005bb15c(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005bb15c MOV EAX,0x9eb416 */
    c->eip = 0x5bb15cu; recomp_jump(c, 0x5bb161u); return;
}
__attribute__((noinline)) void fn_005bb161(X86 *RECOMP_CTX c) {
    {   /* 005bb161 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf398u);  /* 005bb162 MOV EAX,dword ptr [0xadf398] */
    {   /* 005bb167 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb16c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bb16f MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bb171 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bb175 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb176 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bb177 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb179 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb17d MOV word ptr [ECX + 0x6],BX */
    {   /* 005bb181 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb186u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bb181u; recomp_jump(c, 0x5bb186u); return;
}
__attribute__((noinline)) void fn_005bb186(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf550u);  /* 005bb186 MOV EAX,dword ptr [0xadf550] */
    {   /* 005bb18b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bb18e MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bb190 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bb194 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb195 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x1u));  /* 005bb196 MOV dword ptr [ESP + 0x48],0x1 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bb19e MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb1a0 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb1a4 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bb1a8 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb1adu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bb1a8u; recomp_jump(c, 0x5bb1adu); return;
}
__attribute__((noinline)) void fn_005bb1ad(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bb1ad MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bb1af MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bb1b3 CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb1b8u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bb1b3u; recomp_jump(c, 0x5bb1b8u); return;
}
__attribute__((noinline)) void fn_005bb1b8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bb1b8 MOV ECX,EAX */
    {   /* 005bb1ba CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb1bfu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bb1bau; recomp_jump(c, 0x5bb1bfu); return;
}
__attribute__((noinline)) void fn_005bb1bf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 005bb1bf MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 005bb1c2 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5bb1c4u; recomp_jump(c, 0x5bb1cbu); return; }  /* 005bb1c4 JNE 0x5bb1cb */
    c->eip = 0x5bb1c4u; recomp_jump(c, 0x5bb1c6u); return;
}
__attribute__((noinline)) void fn_005bb1c6(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005bb1c6 MOV EAX,0x9eb416 */
    c->eip = 0x5bb1c6u; recomp_jump(c, 0x5bb1cbu); return;
}
__attribute__((noinline)) void fn_005bb1cb(X86 *RECOMP_CTX c) {
    {   /* 005bb1cb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf398u);  /* 005bb1cc MOV EAX,dword ptr [0xadf398] */
    {   /* 005bb1d1 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb1d6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bb1d9 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bb1db MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bb1df PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb1e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bb1e1 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb1e3 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb1e7 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bb1eb CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb1f0u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bb1ebu; recomp_jump(c, 0x5bb1f0u); return;
}
__attribute__((noinline)) void fn_005bb1f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005bb1f0 MOV EAX,dword ptr [0xadf398] */
    {   /* 005bb1f5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bb1f8 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bb1fa MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bb1fe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb1ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x2u));  /* 005bb200 MOV dword ptr [ESP + 0x48],0x2 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bb208 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb20a MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb20e MOV word ptr [ECX + 0x6],BX */
    {   /* 005bb212 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb217u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bb212u; recomp_jump(c, 0x5bb217u); return;
}
__attribute__((noinline)) void fn_005bb217(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bb217 MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bb219 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bb21d CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb222u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bb21du; recomp_jump(c, 0x5bb222u); return;
}
__attribute__((noinline)) void fn_005bb222(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bb222 MOV ECX,EAX */
    {   /* 005bb224 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb229u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bb224u; recomp_jump(c, 0x5bb229u); return;
}
__attribute__((noinline)) void fn_005bb229(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb229 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bb22f CALL 0x64f380 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb234u);
        recomp_call(c, 0x64f380u);
    }
    c->eip = 0x5bb22fu; recomp_jump(c, 0x5bb234u); return;
}
__attribute__((noinline)) void fn_005bb234(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb234 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bb23a ADD ECX,0x68 */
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
    {   /* 005bb23d CALL 0x68a8f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb242u);
        recomp_call(c, 0x68a8f0u);
    }
    c->eip = 0x5bb23du; recomp_jump(c, 0x5bb242u); return;
}
__attribute__((noinline)) void fn_005bb242(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb242 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bb248 CALL 0x5d9930 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb24du);
        recomp_call(c, 0x5d9930u);
    }
    c->eip = 0x5bb248u; recomp_jump(c, 0x5bb24du); return;
}
__attribute__((noinline)) void fn_005bb24d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005bb24d MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[2] + 0xe8u), (uint32_t)(c->r[7]));  /* 005bb251 MOV dword ptr [EDX + 0xe8],EDI */
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 005bb257 MOV EAX,dword ptr [EDI + 0x24] */
    {   /* 005bb25a ADD EDI,0x24 */
        uint32_t a_ = c->r[7], b_ = 0x24u;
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
    {   /* 005bb25d PUSH 0x43534544 */
        uint32_t v_ = 0x43534544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb262 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bb263 MOV ECX,EDI */
    {   /* 005bb265 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb268u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb265u; recomp_jump(c, 0x5bb268u); return;
}
__attribute__((noinline)) void fn_005bb268(X86 *RECOMP_CTX c) {
    {   /* 005bb268 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb26au; recomp_jump(c, 0x5bb2d7u); return; }  /* 005bb26a JE 0x5bb2d7 */
    c->eip = 0x5bb26au; recomp_jump(c, 0x5bb26cu); return;
}
__attribute__((noinline)) void fn_005bb26c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 005bb26c MOV EDX,dword ptr [EDI] */
    {   /* 005bb26e PUSH 0x43534544 */
        uint32_t v_ = 0x43534544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb273 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005bb274 MOV ECX,EDI */
    {   /* 005bb276 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb279u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb276u; recomp_jump(c, 0x5bb279u); return;
}
__attribute__((noinline)) void fn_005bb279(X86 *RECOMP_CTX c) {
    {   /* 005bb279 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf5d8u);  /* 005bb27a MOV EAX,dword ptr [0xadf5d8] */
    {   /* 005bb27f PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb284 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bb287 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bb289 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bb28d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb28e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bb28f MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb291 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb295 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bb299 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb29eu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bb299u; recomp_jump(c, 0x5bb29eu); return;
}
__attribute__((noinline)) void fn_005bb29e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf398u);  /* 005bb29e MOV EAX,dword ptr [0xadf398] */
    {   /* 005bb2a3 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bb2a6 MOV ECX,ESP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[4]));  /* 005bb2a8 MOV dword ptr [ESP + 0x30],ESP */
    {   /* 005bb2ac PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb2ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3u));  /* 005bb2ae MOV dword ptr [ESP + 0x48],0x3 */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bb2b6 MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb2b8 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb2bc MOV word ptr [ECX + 0x6],BX */
    {   /* 005bb2c0 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb2c5u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bb2c0u; recomp_jump(c, 0x5bb2c5u); return;
}
__attribute__((noinline)) void fn_005bb2c5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bb2c5 MOV ECX,ESI */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 005bb2c7 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 005bb2cb CALL 0x5b52b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb2d0u);
        recomp_call(c, 0x5b52b0u);
    }
    c->eip = 0x5bb2cbu; recomp_jump(c, 0x5bb2d0u); return;
}
__attribute__((noinline)) void fn_005bb2d0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bb2d0 MOV ECX,EAX */
    {   /* 005bb2d2 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb2d7u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5bb2d2u; recomp_jump(c, 0x5bb2d7u); return;
}
__attribute__((noinline)) void fn_005bb2d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005bb2d7 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0xe8u));  /* 005bb2db MOV ECX,dword ptr [EAX + 0xe8] */
    {   /* 005bb2e1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb2e2 CALL 0x520aa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb2e7u);
        recomp_call(c, 0x520aa0u);
    }
    c->eip = 0x5bb2e2u; recomp_jump(c, 0x5bb2e7u); return;
}
__attribute__((noinline)) void fn_005bb2e7(X86 *RECOMP_CTX c) {
    {   /* 005bb2e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad51d4u);  /* 005bb2e9 MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 005bb2ee MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 005bb2f1 MOV EDX,dword ptr [ECX] */
    {   /* 005bb2f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x16u), (uint8_t)((!c->eflags_zf) ? 1u : 0u));  /* 005bb2f4 SETNE byte ptr [ESP + 0x16] */
    {   /* 005bb2f9 CALL dword ptr [EDX + 0x380] */
        uint32_t t_ = rd32((c->r[2] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb2ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb2f9u; recomp_jump(c, 0x5bb2ffu); return;
}
__attribute__((noinline)) void fn_005bb2ff(X86 *RECOMP_CTX c) {
    c->eip = 0x5bb2ffu; recomp_jump(c, 0x5bb05au); return;  /* 005bb2ff JMP 0x5bb05a */
}
__attribute__((noinline)) void fn_005bb304(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadecd8u);  /* 005bb304 MOV EAX,dword ptr [0xadecd8] */
    {   /* 005bb309 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xadf5d8u);  /* 005bb30a MOV EAX,dword ptr [0xadf5d8] */
    {   /* 005bb30f PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb314 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bb317 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bb319 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bb31d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb31e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 005bb31f MOV dword ptr [ECX],EBX */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb321 MOV word ptr [ECX + 0x4],BX */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 005bb325 MOV word ptr [ECX + 0x6],BX */
    {   /* 005bb329 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb32eu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5bb329u; recomp_jump(c, 0x5bb32eu); return;
}
__attribute__((noinline)) void fn_005bb32e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(0x4u));  /* 005bb32e MOV dword ptr [ESP + 0x38],0x4 */
    c->eip = 0x5bb336u; recomp_jump(c, 0x5bb029u); return;  /* 005bb336 JMP 0x5bb029 */
}
__attribute__((noinline)) void fn_005bb33b(X86 *RECOMP_CTX c) {
    {   /* 005bb33b CALL 0x5b4660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb340u);
        recomp_call(c, 0x5b4660u);
    }
    c->eip = 0x5bb33bu; recomp_jump(c, 0x5bb340u); return;
}
__attribute__((noinline)) void fn_005bb340(X86 *RECOMP_CTX c) {
    {   /* 005bb340 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb341 MOV ECX,ESI */
    {   /* 005bb343 CALL 0x5b9310 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb348u);
        recomp_call(c, 0x5b9310u);
    }
    c->eip = 0x5bb343u; recomp_jump(c, 0x5bb348u); return;
}
__attribute__((noinline)) void fn_005bb348(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005bb348 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 005bb34c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bb34d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bb34e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bb34f MOV dword ptr FS:[0x0],ECX */
    {   /* 005bb356 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bb357 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bb35a RET */
}
__attribute__((noinline)) void fn_005bb360(X86 *RECOMP_CTX c) {
    {   /* 005bb360 SUB ESP,0x8 */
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
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005bb363 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005bb367 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb368 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb369 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x34u));  /* 005bb36a MOV EDI,dword ptr [EAX + 0x34] */
    {   /* 005bb36d XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bb36f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 005bb371 MOV EBX,ECX */
    wr8((c->r[4] + 0xeu), (uint8_t)(0x0u));  /* 005bb373 MOV byte ptr [ESP + 0xe],0x0 */
    wr8((c->r[4] + 0xfu), (uint8_t)(0x0u));  /* 005bb378 MOV byte ptr [ESP + 0xf],0x0 */
    if (c->eflags_zf) { c->eip = 0x5bb37du; recomp_jump(c, 0x5bb448u); return; }  /* 005bb37d JE 0x5bb448 */
    c->eip = 0x5bb37du; recomp_jump(c, 0x5bb383u); return;
}
__attribute__((noinline)) void fn_005bb383(X86 *RECOMP_CTX c) {
    {   /* 005bb383 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x5bb383u; recomp_jump(c, 0x5bb384u); return;
}
__attribute__((noinline)) void fn_005bb384(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 005bb384 MOV ESI,dword ptr [EDI + 0x8] */
    {   /* 005bb387 PUSH 0xfc2 */
        uint32_t v_ = 0xfc2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb38c MOV ECX,ESI */
    {   /* 005bb38e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb393u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bb38eu; recomp_jump(c, 0x5bb393u); return;
}
__attribute__((noinline)) void fn_005bb393(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005bb393 FLD float ptr [0x9eb4e0] */
    {   /* 005bb399 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bb39b FNSTSW AX */
    {   /* 005bb39d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bb3a0u; recomp_jump(c, 0x5bb40bu); return; }  /* 005bb3a0 JP 0x5bb40b */
    c->eip = 0x5bb3a0u; recomp_jump(c, 0x5bb3a2u); return;
}
__attribute__((noinline)) void fn_005bb3a2(X86 *RECOMP_CTX c) {
    {   /* 005bb3a2 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb3a7 MOV ECX,ESI */
    {   /* 005bb3a9 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb3aeu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bb3a9u; recomp_jump(c, 0x5bb3aeu); return;
}
__attribute__((noinline)) void fn_005bb3ae(X86 *RECOMP_CTX c) {
    {   /* 005bb3ae FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005bb3b2 PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb3b7 MOV ECX,ESI */
    {   /* 005bb3b9 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb3beu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bb3b9u; recomp_jump(c, 0x5bb3beu); return;
}
__attribute__((noinline)) void fn_005bb3be(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 005bb3be FLD float ptr [ESP + 0x14] */
    {   /* 005bb3c2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bb3c4 FNSTSW AX */
    {   /* 005bb3c6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bb3c9u; recomp_jump(c, 0x5bb40bu); return; }  /* 005bb3c9 JNP 0x5bb40b */
    c->eip = 0x5bb3c9u; recomp_jump(c, 0x5bb3cbu); return;
}
__attribute__((noinline)) void fn_005bb3cb(X86 *RECOMP_CTX c) {
    {   /* 005bb3cb PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb3d0 MOV ECX,ESI */
    {   /* 005bb3d2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb3d7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bb3d2u; recomp_jump(c, 0x5bb3d7u); return;
}
__attribute__((noinline)) void fn_005bb3d7(X86 *RECOMP_CTX c) {
    {   /* 005bb3d7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb3dcu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5bb3d7u; recomp_jump(c, 0x5bb3dcu); return;
}
__attribute__((noinline)) void fn_005bb3dc(X86 *RECOMP_CTX c) {
    {   /* 005bb3dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005bb3dd MOV ECX,EBX */
    {   /* 005bb3df CALL 0x5b84f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb3e4u);
        recomp_call(c, 0x5b84f0u);
    }
    c->eip = 0x5bb3dfu; recomp_jump(c, 0x5bb3e4u); return;
}
__attribute__((noinline)) void fn_005bb3e4(X86 *RECOMP_CTX c) {
    {   /* 005bb3e4 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb3e9 MOV ECX,ESI */
    wr8((c->r[4] + 0x17u), (uint8_t)(0x1u));  /* 005bb3eb MOV byte ptr [ESP + 0x17],0x1 */
    c->r[5] = c->r[6];  /* 005bb3f0 MOV EBP,ESI */
    {   /* 005bb3f2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb3f7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bb3f2u; recomp_jump(c, 0x5bb3f7u); return;
}
__attribute__((noinline)) void fn_005bb3f7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005bb3f7 FLD float ptr [0x9eb4e0] */
    {   /* 005bb3fd FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bb3ff FNSTSW AX */
    {   /* 005bb401 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bb404u; recomp_jump(c, 0x5bb40bu); return; }  /* 005bb404 JP 0x5bb40b */
    c->eip = 0x5bb404u; recomp_jump(c, 0x5bb406u); return;
}
__attribute__((noinline)) void fn_005bb406(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 005bb406 MOV byte ptr [ESP + 0x12],0x1 */
    c->eip = 0x5bb406u; recomp_jump(c, 0x5bb40bu); return;
}
__attribute__((noinline)) void fn_005bb40b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 005bb40b MOV EDI,dword ptr [EDI] */
    {   /* 005bb40d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bb40fu; recomp_jump(c, 0x5bb384u); return; }  /* 005bb40f JNE 0x5bb384 */
    c->eip = 0x5bb40fu; recomp_jump(c, 0x5bb415u); return;
}
__attribute__((noinline)) void fn_005bb415(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 005bb415 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 005bb419 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bb41b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x5bb41cu; recomp_jump(c, 0x5bb428u); return; }  /* 005bb41c JE 0x5bb428 */
    c->eip = 0x5bb41cu; recomp_jump(c, 0x5bb41eu); return;
}
__attribute__((noinline)) void fn_005bb41e(X86 *RECOMP_CTX c) {
    {   /* 005bb41e CALL 0x5b6cf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb423u);
        recomp_call(c, 0x5b6cf0u);
    }
    c->eip = 0x5bb41eu; recomp_jump(c, 0x5bb423u); return;
}
__attribute__((noinline)) void fn_005bb423(X86 *RECOMP_CTX c) {
    {   /* 005bb423 CALL 0x5b4660 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb428u);
        recomp_call(c, 0x5b4660u);
    }
    c->eip = 0x5bb423u; recomp_jump(c, 0x5bb428u); return;
}
__attribute__((noinline)) void fn_005bb428(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 005bb428 MOV AL,byte ptr [ESP + 0xf] */
    {   /* 005bb42c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb42eu; recomp_jump(c, 0x5bb448u); return; }  /* 005bb42e JE 0x5bb448 */
    c->eip = 0x5bb42eu; recomp_jump(c, 0x5bb430u); return;
}
__attribute__((noinline)) void fn_005bb430(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005bb430 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005bb434 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb435 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005bb436 MOV ECX,EBX */
    {   /* 005bb438 CALL 0x5b8b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb43du);
        recomp_call(c, 0x5b8b80u);
    }
    c->eip = 0x5bb438u; recomp_jump(c, 0x5bb43du); return;
}
__attribute__((noinline)) void fn_005bb43d(X86 *RECOMP_CTX c) {
    {   /* 005bb43d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bb43e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005bb43f MOV AL,0x1 */
    {   /* 005bb441 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bb442 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bb445 RET 0x4 */
}
__attribute__((noinline)) void fn_005bb448(X86 *RECOMP_CTX c) {
    {   /* 005bb448 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bb449 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005bb44a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bb44c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bb44d ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005bb450 RET 0x4 */
}
__attribute__((noinline)) void fn_005bb460(X86 *RECOMP_CTX c) {
    {   /* 005bb460 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005bb461 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 005bb463 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 005bb466 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb467 CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb46cu);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb467u; recomp_jump(c, 0x5bb46cu); return;
}
__attribute__((noinline)) void fn_005bb46c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005bb46c MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 005bb46f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb470 MOV ECX,ESI */
    {   /* 005bb472 CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb477u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb472u; recomp_jump(c, 0x5bb477u); return;
}
__attribute__((noinline)) void fn_005bb477(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x5cu));  /* 005bb477 MOV EDX,dword ptr [ESI + 0x5c] */
    {   /* 005bb47a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb47b MOV ECX,ESI */
    {   /* 005bb47d CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb482u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb47du; recomp_jump(c, 0x5bb482u); return;
}
__attribute__((noinline)) void fn_005bb482(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 005bb482 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 005bb485 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb486 MOV ECX,ESI */
    {   /* 005bb488 CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb48du);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb488u; recomp_jump(c, 0x5bb48du); return;
}
__attribute__((noinline)) void fn_005bb48d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 005bb48d MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 005bb490 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb491 MOV ECX,ESI */
    {   /* 005bb493 CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb498u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb493u; recomp_jump(c, 0x5bb498u); return;
}
__attribute__((noinline)) void fn_005bb498(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x68u));  /* 005bb498 MOV EDX,dword ptr [ESI + 0x68] */
    {   /* 005bb49b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb49c MOV ECX,ESI */
    {   /* 005bb49e CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb4a3u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb49eu; recomp_jump(c, 0x5bb4a3u); return;
}
__attribute__((noinline)) void fn_005bb4a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 005bb4a3 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 005bb4a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb4a7 MOV ECX,ESI */
    {   /* 005bb4a9 CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb4aeu);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb4a9u; recomp_jump(c, 0x5bb4aeu); return;
}
__attribute__((noinline)) void fn_005bb4ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 005bb4ae MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 005bb4b1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb4b2 MOV ECX,ESI */
    {   /* 005bb4b4 CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb4b9u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb4b4u; recomp_jump(c, 0x5bb4b9u); return;
}
__attribute__((noinline)) void fn_005bb4b9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x74u));  /* 005bb4b9 MOV EDX,dword ptr [ESI + 0x74] */
    {   /* 005bb4bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb4bd MOV ECX,ESI */
    {   /* 005bb4bf CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb4c4u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb4bfu; recomp_jump(c, 0x5bb4c4u); return;
}
__attribute__((noinline)) void fn_005bb4c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bb4c4 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bb4c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb4c8 MOV ECX,ESI */
    {   /* 005bb4ca CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb4cfu);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb4cau; recomp_jump(c, 0x5bb4cfu); return;
}
__attribute__((noinline)) void fn_005bb4cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 005bb4cf MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 005bb4d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb4d3 MOV ECX,ESI */
    {   /* 005bb4d5 CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb4dau);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb4d5u; recomp_jump(c, 0x5bb4dau); return;
}
__attribute__((noinline)) void fn_005bb4da(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x80u));  /* 005bb4da MOV EDX,dword ptr [ESI + 0x80] */
    {   /* 005bb4e0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb4e1 MOV ECX,ESI */
    {   /* 005bb4e3 CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb4e8u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb4e3u; recomp_jump(c, 0x5bb4e8u); return;
}
__attribute__((noinline)) void fn_005bb4e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 005bb4e8 MOV EAX,dword ptr [ESI + 0x84] */
    {   /* 005bb4ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb4ef MOV ECX,ESI */
    {   /* 005bb4f1 CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb4f6u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb4f1u; recomp_jump(c, 0x5bb4f6u); return;
}
__attribute__((noinline)) void fn_005bb4f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x88u));  /* 005bb4f6 MOV ECX,dword ptr [ESI + 0x88] */
    {   /* 005bb4fc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb4fd MOV ECX,ESI */
    {   /* 005bb4ff CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb504u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb4ffu; recomp_jump(c, 0x5bb504u); return;
}
__attribute__((noinline)) void fn_005bb504(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8cu));  /* 005bb504 MOV EDX,dword ptr [ESI + 0x8c] */
    {   /* 005bb50a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb50b MOV ECX,ESI */
    {   /* 005bb50d CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb512u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb50du; recomp_jump(c, 0x5bb512u); return;
}
__attribute__((noinline)) void fn_005bb512(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x90u));  /* 005bb512 MOV EAX,dword ptr [ESI + 0x90] */
    {   /* 005bb518 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb519 MOV ECX,ESI */
    {   /* 005bb51b CALL 0x5bb360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb520u);
        recomp_call(c, 0x5bb360u);
    }
    c->eip = 0x5bb51bu; recomp_jump(c, 0x5bb520u); return;
}
__attribute__((noinline)) void fn_005bb520(X86 *RECOMP_CTX c) {
    {   /* 005bb520 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bb521 RET */
}
__attribute__((noinline)) void fn_005bb530(X86 *RECOMP_CTX c) {
    {   /* 005bb530 PUSH 0x40c */
        uint32_t v_ = 0x40cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb535 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb53au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5bb535u; recomp_jump(c, 0x5bb53au); return;
}
__attribute__((noinline)) void fn_005bb53a(X86 *RECOMP_CTX c) {
    {   /* 005bb53a ADD ESP,0x4 */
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
    {   /* 005bb53d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb53fu; recomp_jump(c, 0x5bb58cu); return; }  /* 005bb53f JE 0x5bb58c */
    c->eip = 0x5bb53fu; recomp_jump(c, 0x5bb541u); return;
}
__attribute__((noinline)) void fn_005bb541(X86 *RECOMP_CTX c) {
    {   /* 005bb541 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb542 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb544 PUSH 0xabe8f8 */
        uint32_t v_ = 0xabe8f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb549 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb54e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005bb550 MOV ECX,EAX */
    {   /* 005bb552 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb557u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5bb552u; recomp_jump(c, 0x5bb557u); return;
}
__attribute__((noinline)) void fn_005bb557(X86 *RECOMP_CTX c) {
    {   /* 005bb557 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb558 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb55du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5bb558u; recomp_jump(c, 0x5bb55du); return;
}
__attribute__((noinline)) void fn_005bb55d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005bb55d MOV ESI,EAX */
    {   /* 005bb55f ADD ESP,0x14 */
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
    {   /* 005bb562 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb564u; recomp_jump(c, 0x5bb58bu); return; }  /* 005bb564 JE 0x5bb58b */
    c->eip = 0x5bb564u; recomp_jump(c, 0x5bb566u); return;
}
__attribute__((noinline)) void fn_005bb566(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb566 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005bb56c MOV EAX,dword ptr [ECX] */
    {   /* 005bb56e CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb574u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb56eu; recomp_jump(c, 0x5bb574u); return;
}
__attribute__((noinline)) void fn_005bb574(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bb574 MOV ECX,EAX */
    {   /* 005bb576 CALL 0x517c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb57bu);
        recomp_call(c, 0x517c80u);
    }
    c->eip = 0x5bb576u; recomp_jump(c, 0x5bb57bu); return;
}
__attribute__((noinline)) void fn_005bb57b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005bb57b MOV ECX,ESI */
    {   /* 005bb57d CALL 0x5b79f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb582u);
        recomp_call(c, 0x5b79f0u);
    }
    c->eip = 0x5bb57du; recomp_jump(c, 0x5bb582u); return;
}
__attribute__((noinline)) void fn_005bb582(X86 *RECOMP_CTX c) {
    {   /* 005bb582 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb584 MOV ECX,ESI */
    {   /* 005bb586 CALL 0x5b9310 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb58bu);
        recomp_call(c, 0x5b9310u);
    }
    c->eip = 0x5bb586u; recomp_jump(c, 0x5bb58bu); return;
}
__attribute__((noinline)) void fn_005bb58b(X86 *RECOMP_CTX c) {
    {   /* 005bb58b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5bb58bu; recomp_jump(c, 0x5bb58cu); return;
}
__attribute__((noinline)) void fn_005bb58c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bb58c RET */
}
__attribute__((noinline)) void fn_005bb590(X86 *RECOMP_CTX c) {
    {   /* 005bb590 PUSH 0x40c */
        uint32_t v_ = 0x40cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb595 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb59au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5bb595u; recomp_jump(c, 0x5bb59au); return;
}
__attribute__((noinline)) void fn_005bb59a(X86 *RECOMP_CTX c) {
    {   /* 005bb59a ADD ESP,0x4 */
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
    {   /* 005bb59d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb59fu; recomp_jump(c, 0x5bb5d8u); return; }  /* 005bb59f JE 0x5bb5d8 */
    c->eip = 0x5bb59fu; recomp_jump(c, 0x5bb5a1u); return;
}
__attribute__((noinline)) void fn_005bb5a1(X86 *RECOMP_CTX c) {
    {   /* 005bb5a1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5a3 PUSH 0xabe8f8 */
        uint32_t v_ = 0xabe8f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5a8 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5ad PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005bb5af MOV ECX,EAX */
    {   /* 005bb5b1 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb5b6u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5bb5b1u; recomp_jump(c, 0x5bb5b6u); return;
}
__attribute__((noinline)) void fn_005bb5b6(X86 *RECOMP_CTX c) {
    {   /* 005bb5b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5b7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb5bcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5bb5b7u; recomp_jump(c, 0x5bb5bcu); return;
}
__attribute__((noinline)) void fn_005bb5bc(X86 *RECOMP_CTX c) {
    {   /* 005bb5bc ADD ESP,0x14 */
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
    {   /* 005bb5bf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb5c1u; recomp_jump(c, 0x5bb5d8u); return; }  /* 005bb5c1 JE 0x5bb5d8 */
    c->eip = 0x5bb5c1u; recomp_jump(c, 0x5bb5c3u); return;
}
__attribute__((noinline)) void fn_005bb5c3(X86 *RECOMP_CTX c) {
    {   /* 005bb5c3 CALL 0x56d100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb5c8u);
        recomp_call(c, 0x56d100u);
    }
    c->eip = 0x5bb5c3u; recomp_jump(c, 0x5bb5c8u); return;
}
__attribute__((noinline)) void fn_005bb5c8(X86 *RECOMP_CTX c) {
    {   /* 005bb5c8 CMP AL,0x2 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bb5cau; recomp_jump(c, 0x5bb5d1u); return; }  /* 005bb5ca JNE 0x5bb5d1 */
    c->eip = 0x5bb5cau; recomp_jump(c, 0x5bb5ccu); return;
}
__attribute__((noinline)) void fn_005bb5cc(X86 *RECOMP_CTX c) {
    c->eip = 0x5bb5ccu; recomp_jump(c, 0x5bb530u); return;  /* 005bb5cc JMP 0x5bb530 */
}
__attribute__((noinline)) void fn_005bb5d1(X86 *RECOMP_CTX c) {
    wr8(0xae3494u, (uint8_t)(0x0u));  /* 005bb5d1 MOV byte ptr [0xae3494],0x0 */
    c->eip = 0x5bb5d1u; recomp_jump(c, 0x5bb5d8u); return;
}
__attribute__((noinline)) void fn_005bb5d8(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bb5d8 RET */
}
__attribute__((noinline)) void fn_005bb5e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005bb5e0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005bb5e6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5e8 PUSH 0x9835b0 */
        uint32_t v_ = 0x9835b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005bb5ee MOV dword ptr FS:[0x0],ESP */
    {   /* 005bb5f5 SUB ESP,0x14 */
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
    {   /* 005bb5f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5f9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5fa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5fb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb5fc PUSH 0x40c */
        uint32_t v_ = 0x40cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb601 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb606u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5bb601u; recomp_jump(c, 0x5bb606u); return;
}
__attribute__((noinline)) void fn_005bb606(X86 *RECOMP_CTX c) {
    {   /* 005bb606 ADD ESP,0x4 */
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
    {   /* 005bb609 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bb60bu; recomp_jump(c, 0x5bd743u); return; }  /* 005bb60b JNE 0x5bd743 */
    c->eip = 0x5bb60bu; recomp_jump(c, 0x5bb611u); return;
}
__attribute__((noinline)) void fn_005bb611(X86 *RECOMP_CTX c) {
    {   /* 005bb611 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb613 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb614 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb619u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5bb614u; recomp_jump(c, 0x5bb619u); return;
}
__attribute__((noinline)) void fn_005bb619(X86 *RECOMP_CTX c) {
    {   /* 005bb619 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 005bb61c MOV ESI,EAX */
    {   /* 005bb61e CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb623u);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5bb61eu; recomp_jump(c, 0x5bb623u); return;
}
__attribute__((noinline)) void fn_005bb623(X86 *RECOMP_CTX c) {
    {   /* 005bb623 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 005bb627 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 005bb62a PUSH 0xa25c3c */
        uint32_t v_ = 0xa25c3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb62f CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb634u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5bb62fu; recomp_jump(c, 0x5bb634u); return;
}
__attribute__((noinline)) void fn_005bb634(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005bb634 MOV EBX,EAX */
    c->r[1] = c->r[3];  /* 005bb636 MOV ECX,EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 005bb638 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 005bb63c CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb641u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5bb63cu; recomp_jump(c, 0x5bb641u); return;
}
__attribute__((noinline)) void fn_005bb641(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005bb641 MOV ESI,EAX */
    {   /* 005bb643 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb645u; recomp_jump(c, 0x5bd741u); return; }  /* 005bb645 JE 0x5bd741 */
    c->eip = 0x5bb645u; recomp_jump(c, 0x5bb64bu); return;
}
__attribute__((noinline)) void fn_005bb64b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005bb64b MOV EAX,dword ptr [0xad51d4] */
    {   /* 005bb650 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb652u; recomp_jump(c, 0x5bd732u); return; }  /* 005bb652 JE 0x5bd732 */
    c->eip = 0x5bb652u; recomp_jump(c, 0x5bb658u); return;
}
__attribute__((noinline)) void fn_005bb658(X86 *RECOMP_CTX c) {
    {   /* 005bb658 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb65a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x44u);  /* 005bb65c LEA ECX,dword ptr [EAX + 0x44] */
    {   /* 005bb65f CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb664u);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5bb65fu; recomp_jump(c, 0x5bb664u); return;
}
__attribute__((noinline)) void fn_005bb664(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bb664 MOV ECX,EAX */
    {   /* 005bb666 CALL 0x481770 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb66bu);
        recomp_call(c, 0x481770u);
    }
    c->eip = 0x5bb666u; recomp_jump(c, 0x5bb66bu); return;
}
__attribute__((noinline)) void fn_005bb66b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb66b MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bb671 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb673 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb675 ADD ECX,0x44 */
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
    c->r[7] = c->r[0];  /* 005bb678 MOV EDI,EAX */
    {   /* 005bb67a CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb67fu);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5bb67au; recomp_jump(c, 0x5bb67fu); return;
}
__attribute__((noinline)) void fn_005bb67f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005bb67f MOV ECX,EAX */
    {   /* 005bb681 CALL 0x481770 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb686u);
        recomp_call(c, 0x481770u);
    }
    c->eip = 0x5bb681u; recomp_jump(c, 0x5bb686u); return;
}
__attribute__((noinline)) void fn_005bb686(X86 *RECOMP_CTX c) {
    {   /* 005bb686 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb688u; recomp_jump(c, 0x5bb695u); return; }  /* 005bb688 JE 0x5bb695 */
    c->eip = 0x5bb688u; recomp_jump(c, 0x5bb68au); return;
}
__attribute__((noinline)) void fn_005bb68a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 005bb68a MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[6] + 0x864u), (uint32_t)(c->r[7]));  /* 005bb68d MOV dword ptr [ESI + 0x864],EDI */
    c->eip = 0x5bb693u; recomp_jump(c, 0x5bb6aeu); return;  /* 005bb693 JMP 0x5bb6ae */
}
__attribute__((noinline)) void fn_005bb695(X86 *RECOMP_CTX c) {
    {   /* 005bb695 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb697u; recomp_jump(c, 0x5bb6a4u); return; }  /* 005bb697 JE 0x5bb6a4 */
    c->eip = 0x5bb697u; recomp_jump(c, 0x5bb699u); return;
}
__attribute__((noinline)) void fn_005bb699(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005bb699 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x864u), (uint32_t)(c->r[0]));  /* 005bb69c MOV dword ptr [ESI + 0x864],EAX */
    c->eip = 0x5bb6a2u; recomp_jump(c, 0x5bb6aeu); return;  /* 005bb6a2 JMP 0x5bb6ae */
}
__attribute__((noinline)) void fn_005bb6a4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x864u), (uint32_t)(0x0u));  /* 005bb6a4 MOV dword ptr [ESI + 0x864],0x0 */
    c->eip = 0x5bb6a4u; recomp_jump(c, 0x5bb6aeu); return;
}
__attribute__((noinline)) void fn_005bb6ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x864u));  /* 005bb6ae MOV EAX,dword ptr [ESI + 0x864] */
    {   /* 005bb6b4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb6b6u; recomp_jump(c, 0x5bb6ceu); return; }  /* 005bb6b6 JE 0x5bb6ce */
    c->eip = 0x5bb6b6u; recomp_jump(c, 0x5bb6b8u); return;
}
__attribute__((noinline)) void fn_005bb6b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb6b8 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bb6be PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6c2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6c6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6c9 CALL 0x5e0010 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb6ceu);
        recomp_call(c, 0x5e0010u);
    }
    c->eip = 0x5bb6c9u; recomp_jump(c, 0x5bb6ceu); return;
}
__attribute__((noinline)) void fn_005bb6ce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb6ce MOV ECX,dword ptr [0xad51d4] */
    {   /* 005bb6d4 CALL 0x6498b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb6d9u);
        recomp_call(c, 0x6498b0u);
    }
    c->eip = 0x5bb6d4u; recomp_jump(c, 0x5bb6d9u); return;
}
__attribute__((noinline)) void fn_005bb6d9(X86 *RECOMP_CTX c) {
    {   /* 005bb6d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6db PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6e0 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6e5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6e7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb6e8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb6edu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5bb6e8u; recomp_jump(c, 0x5bb6edu); return;
}
__attribute__((noinline)) void fn_005bb6ed(X86 *RECOMP_CTX c) {
    {   /* 005bb6ed ADD ESP,0x14 */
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
    {   /* 005bb6f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bb6f1 MOV ECX,ESI */
    {   /* 005bb6f3 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb6f8u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x5bb6f3u; recomp_jump(c, 0x5bb6f8u); return;
}
__attribute__((noinline)) void fn_005bb6f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bb6f8 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bb6fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb6fdu; recomp_jump(c, 0x5bb714u); return; }  /* 005bb6fd JE 0x5bb714 */
    c->eip = 0x5bb6fdu; recomp_jump(c, 0x5bb6ffu); return;
}
__attribute__((noinline)) void fn_005bb6ff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 005bb6ff MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 005bb702 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb704u; recomp_jump(c, 0x5bb714u); return; }  /* 005bb704 JE 0x5bb714 */
    c->eip = 0x5bb704u; recomp_jump(c, 0x5bb706u); return;
}
__attribute__((noinline)) void fn_005bb706(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 005bb706 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 005bb709 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5bb70bu; recomp_jump(c, 0x5bb714u); return; }  /* 005bb70b JE 0x5bb714 */
    c->eip = 0x5bb70bu; recomp_jump(c, 0x5bb70du); return;
}
__attribute__((noinline)) void fn_005bb70d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 005bb70d MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 005bb710 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5bb712u; recomp_jump(c, 0x5bb736u); return; }  /* 005bb712 JNE 0x5bb736 */
    c->eip = 0x5bb712u; recomp_jump(c, 0x5bb714u); return;
}
__attribute__((noinline)) void fn_005bb714(X86 *RECOMP_CTX c) {
    {   /* 005bb714 PUSH 0xa29b28 */
        uint32_t v_ = 0xa29b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb719 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb71eu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5bb719u; recomp_jump(c, 0x5bb71eu); return;
}
__attribute__((noinline)) void fn_005bb71e(X86 *RECOMP_CTX c) {
    {   /* 005bb71e ADD ESP,0x4 */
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
    {   /* 005bb721 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005bb723 MOV ECX,dword ptr [ESP + 0x24] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005bb727 MOV dword ptr FS:[0x0],ECX */
    {   /* 005bb72e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005bb72f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005bb730 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005bb731 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005bb732 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005bb735 RET */
}
__attribute__((noinline)) void fn_005bb736(X86 *RECOMP_CTX c) {
    {   /* 005bb736 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005bb73b MOV ECX,EBX */
    {   /* 005bb73d CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb742u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bb73du; recomp_jump(c, 0x5bb742u); return;
}
__attribute__((noinline)) void fn_005bb742(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005bb742 FLD float ptr [0xa25b74] */
    {   /* 005bb748 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bb74a FNSTSW AX */
    {   /* 005bb74c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5bb74fu; recomp_jump(c, 0x5bb76cu); return; }  /* 005bb74f JNP 0x5bb76c */
    c->eip = 0x5bb74fu; recomp_jump(c, 0x5bb751u); return;
}
__attribute__((noinline)) void fn_005bb751(X86 *RECOMP_CTX c) {
    {   /* 005bb751 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005bb756 MOV ECX,EBX */
    {   /* 005bb758 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb75du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5bb758u; recomp_jump(c, 0x5bb75du); return;
}
__attribute__((noinline)) void fn_005bb75d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005bb75d FLD float ptr [0xa25b78] */
    {   /* 005bb763 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005bb765 FNSTSW AX */
    {   /* 005bb767 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5bb76au; recomp_jump(c, 0x5bb77du); return; }  /* 005bb76a JP 0x5bb77d */
    c->eip = 0x5bb76au; recomp_jump(c, 0x5bb76cu); return;
}
__attribute__((noinline)) void fn_005bb76c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005bb76c MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 005bb770 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb771 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005bb776 MOV ECX,EBX */
    {   /* 005bb778 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb77du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5bb778u; recomp_jump(c, 0x5bb77du); return;
}
__attribute__((noinline)) void fn_005bb77d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005bb77d MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005bb783 MOV EDX,dword ptr [ECX] */
    {   /* 005bb785 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5bb78bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5bb785u; recomp_jump(c, 0x5bb78bu); return;
}
__attribute__((noinline)) void fn_005bb78b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005bb78b MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x8d8u));  /* 005bb78d MOV EAX,dword ptr [ESI + 0x8d8] */
    c->r[7] = rd32((c->r[3] + 0xe8u));  /* 005bb793 MOV EDI,dword ptr [EBX + 0xe8] */
    {   /* 005bb799 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb79b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb79d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005bb79e MOV ECX,EBX */
    {   /* 005bb7a0 CALL 0x516e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb7a5u);
        recomp_call(c, 0x516e90u);
    }
    c->eip = 0x5bb7a0u; recomp_jump(c, 0x5bb7a5u); return;
}
__attribute__((noinline)) void fn_005bb7a5(X86 *RECOMP_CTX c) {
    {   /* 005bb7a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb7a6 ADD EDI,0x29c */
        uint32_t a_ = c->r[7], b_ = 0x29cu;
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
    {   /* 005bb7ac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb7ad CALL 0x546c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb7b2u);
        recomp_call(c, 0x546c80u);
    }
    c->eip = 0x5bb7adu; recomp_jump(c, 0x5bb7b2u); return;
}
__attribute__((noinline)) void fn_005bb7b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadea68u);  /* 005bb7b2 MOV ECX,dword ptr [0xadea68] */
    c->r[5] = (c->r[6] + 0x8f0u);  /* 005bb7b8 LEA EBP,dword ptr [ESI + 0x8f0] */
    wr32(c->r[5], (uint32_t)(c->r[1]));  /* 005bb7be MOV dword ptr [EBP],ECX */
    c->r[2] = rd32(0xadea88u);  /* 005bb7c1 MOV EDX,dword ptr [0xadea88] */
    {   /* 005bb7c7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x930u);  /* 005bb7c8 LEA EAX,dword ptr [ESI + 0x930] */
    {   /* 005bb7ce PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb7d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb7d4 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb7d9u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb7d4u; recomp_jump(c, 0x5bb7d9u); return;
}
__attribute__((noinline)) void fn_005bb7d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf7b0u);  /* 005bb7d9 MOV ECX,dword ptr [0xadf7b0] */
    wr32((c->r[6] + 0x8f4u), (uint32_t)(c->r[1]));  /* 005bb7df MOV dword ptr [ESI + 0x8f4],ECX */
    c->r[2] = rd32(0xadf600u);  /* 005bb7e5 MOV EDX,dword ptr [0xadf600] */
    {   /* 005bb7eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x938u);  /* 005bb7ec LEA EAX,dword ptr [ESI + 0x938] */
    {   /* 005bb7f2 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb7f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb7f8 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb7fdu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb7f8u; recomp_jump(c, 0x5bb7fdu); return;
}
__attribute__((noinline)) void fn_005bb7fd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadee50u);  /* 005bb7fd MOV ECX,dword ptr [0xadee50] */
    wr32((c->r[6] + 0x8f8u), (uint32_t)(c->r[1]));  /* 005bb803 MOV dword ptr [ESI + 0x8f8],ECX */
    c->r[2] = rd32(0xadf860u);  /* 005bb809 MOV EDX,dword ptr [0xadf860] */
    {   /* 005bb80f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x940u);  /* 005bb810 LEA EAX,dword ptr [ESI + 0x940] */
    {   /* 005bb816 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb81b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb81c CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb821u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb81cu; recomp_jump(c, 0x5bb821u); return;
}
__attribute__((noinline)) void fn_005bb821(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadefb0u);  /* 005bb821 MOV ECX,dword ptr [0xadefb0] */
    wr32((c->r[6] + 0x8fcu), (uint32_t)(c->r[1]));  /* 005bb827 MOV dword ptr [ESI + 0x8fc],ECX */
    c->r[2] = rd32(0xadea20u);  /* 005bb82d MOV EDX,dword ptr [0xadea20] */
    {   /* 005bb833 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x948u);  /* 005bb834 LEA EAX,dword ptr [ESI + 0x948] */
    {   /* 005bb83a PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb83f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb840 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb845u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb840u; recomp_jump(c, 0x5bb845u); return;
}
__attribute__((noinline)) void fn_005bb845(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadeec8u);  /* 005bb845 MOV ECX,dword ptr [0xadeec8] */
    {   /* 005bb84b ADD ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x900u), (uint32_t)(c->r[1]));  /* 005bb84e MOV dword ptr [ESI + 0x900],ECX */
    c->r[2] = rd32(0xadf3b8u);  /* 005bb854 MOV EDX,dword ptr [0xadf3b8] */
    {   /* 005bb85a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x950u);  /* 005bb85b LEA EAX,dword ptr [ESI + 0x950] */
    {   /* 005bb861 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb866 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb867 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb86cu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb867u; recomp_jump(c, 0x5bb86cu); return;
}
__attribute__((noinline)) void fn_005bb86c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade920u);  /* 005bb86c MOV ECX,dword ptr [0xade920] */
    wr32((c->r[6] + 0x904u), (uint32_t)(c->r[1]));  /* 005bb872 MOV dword ptr [ESI + 0x904],ECX */
    c->r[2] = rd32(0xadf3d8u);  /* 005bb878 MOV EDX,dword ptr [0xadf3d8] */
    {   /* 005bb87e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x958u);  /* 005bb87f LEA EAX,dword ptr [ESI + 0x958] */
    {   /* 005bb885 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb88a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb88b CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb890u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb88bu; recomp_jump(c, 0x5bb890u); return;
}
__attribute__((noinline)) void fn_005bb890(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf510u);  /* 005bb890 MOV ECX,dword ptr [0xadf510] */
    wr32((c->r[6] + 0x908u), (uint32_t)(c->r[1]));  /* 005bb896 MOV dword ptr [ESI + 0x908],ECX */
    c->r[2] = rd32(0xadf0c8u);  /* 005bb89c MOV EDX,dword ptr [0xadf0c8] */
    {   /* 005bb8a2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x960u);  /* 005bb8a3 LEA EAX,dword ptr [ESI + 0x960] */
    {   /* 005bb8a9 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb8ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb8af CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb8b4u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb8afu; recomp_jump(c, 0x5bb8b4u); return;
}
__attribute__((noinline)) void fn_005bb8b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf6d0u);  /* 005bb8b4 MOV ECX,dword ptr [0xadf6d0] */
    wr32((c->r[6] + 0x90cu), (uint32_t)(c->r[1]));  /* 005bb8ba MOV dword ptr [ESI + 0x90c],ECX */
    c->r[2] = rd32(0xadefe8u);  /* 005bb8c0 MOV EDX,dword ptr [0xadefe8] */
    {   /* 005bb8c6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x968u);  /* 005bb8c7 LEA EAX,dword ptr [ESI + 0x968] */
    {   /* 005bb8cd PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb8d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb8d3 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb8d8u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb8d3u; recomp_jump(c, 0x5bb8d8u); return;
}
__attribute__((noinline)) void fn_005bb8d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf4a8u);  /* 005bb8d8 MOV ECX,dword ptr [0xadf4a8] */
    wr32((c->r[6] + 0x910u), (uint32_t)(c->r[1]));  /* 005bb8de MOV dword ptr [ESI + 0x910],ECX */
    c->r[2] = rd32(0xadf090u);  /* 005bb8e4 MOV EDX,dword ptr [0xadf090] */
    {   /* 005bb8ea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x970u);  /* 005bb8eb LEA EAX,dword ptr [ESI + 0x970] */
    {   /* 005bb8f1 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb8f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb8f7 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb8fcu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb8f7u; recomp_jump(c, 0x5bb8fcu); return;
}
__attribute__((noinline)) void fn_005bb8fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade7b0u);  /* 005bb8fc MOV ECX,dword ptr [0xade7b0] */
    wr32((c->r[6] + 0x914u), (uint32_t)(c->r[1]));  /* 005bb902 MOV dword ptr [ESI + 0x914],ECX */
    c->r[2] = rd32(0xadf890u);  /* 005bb908 MOV EDX,dword ptr [0xadf890] */
    {   /* 005bb90e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x978u);  /* 005bb90f LEA EAX,dword ptr [ESI + 0x978] */
    {   /* 005bb915 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb91a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb91b CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb920u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb91bu; recomp_jump(c, 0x5bb920u); return;
}
__attribute__((noinline)) void fn_005bb920(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf470u);  /* 005bb920 MOV ECX,dword ptr [0xadf470] */
    {   /* 005bb926 ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x918u), (uint32_t)(c->r[1]));  /* 005bb929 MOV dword ptr [ESI + 0x918],ECX */
    c->r[2] = rd32(0xadec48u);  /* 005bb92f MOV EDX,dword ptr [0xadec48] */
    {   /* 005bb935 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x980u);  /* 005bb936 LEA EAX,dword ptr [ESI + 0x980] */
    {   /* 005bb93c PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb941 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb942 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb947u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb942u; recomp_jump(c, 0x5bb947u); return;
}
__attribute__((noinline)) void fn_005bb947(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf1d8u);  /* 005bb947 MOV ECX,dword ptr [0xadf1d8] */
    wr32((c->r[6] + 0x91cu), (uint32_t)(c->r[1]));  /* 005bb94d MOV dword ptr [ESI + 0x91c],ECX */
    c->r[2] = rd32(0xadebf8u);  /* 005bb953 MOV EDX,dword ptr [0xadebf8] */
    {   /* 005bb959 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x988u);  /* 005bb95a LEA EAX,dword ptr [ESI + 0x988] */
    {   /* 005bb960 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb965 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb966 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb96bu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb966u; recomp_jump(c, 0x5bb96bu); return;
}
__attribute__((noinline)) void fn_005bb96b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf8b8u);  /* 005bb96b MOV ECX,dword ptr [0xadf8b8] */
    wr32((c->r[6] + 0x920u), (uint32_t)(c->r[1]));  /* 005bb971 MOV dword ptr [ESI + 0x920],ECX */
    c->r[2] = rd32(0xadee18u);  /* 005bb977 MOV EDX,dword ptr [0xadee18] */
    {   /* 005bb97d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x990u);  /* 005bb97e LEA EAX,dword ptr [ESI + 0x990] */
    {   /* 005bb984 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb989 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb98a CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb98fu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb98au; recomp_jump(c, 0x5bb98fu); return;
}
__attribute__((noinline)) void fn_005bb98f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf078u);  /* 005bb98f MOV ECX,dword ptr [0xadf078] */
    wr32((c->r[6] + 0x924u), (uint32_t)(c->r[1]));  /* 005bb995 MOV dword ptr [ESI + 0x924],ECX */
    c->r[2] = rd32(0xadeb38u);  /* 005bb99b MOV EDX,dword ptr [0xadeb38] */
    {   /* 005bb9a1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x998u);  /* 005bb9a2 LEA EAX,dword ptr [ESI + 0x998] */
    {   /* 005bb9a8 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb9ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb9ae CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb9b3u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb9aeu; recomp_jump(c, 0x5bb9b3u); return;
}
__attribute__((noinline)) void fn_005bb9b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade7c0u);  /* 005bb9b3 MOV ECX,dword ptr [0xade7c0] */
    wr32((c->r[6] + 0x928u), (uint32_t)(c->r[1]));  /* 005bb9b9 MOV dword ptr [ESI + 0x928],ECX */
    c->r[2] = rd32(0xadecd0u);  /* 005bb9bf MOV EDX,dword ptr [0xadecd0] */
    {   /* 005bb9c5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x9a0u);  /* 005bb9c6 LEA EAX,dword ptr [ESI + 0x9a0] */
    {   /* 005bb9cc PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb9d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb9d2 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb9d7u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb9d2u; recomp_jump(c, 0x5bb9d7u); return;
}
__attribute__((noinline)) void fn_005bb9d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf710u);  /* 005bb9d7 MOV ECX,dword ptr [0xadf710] */
    wr32((c->r[6] + 0x92cu), (uint32_t)(c->r[1]));  /* 005bb9dd MOV dword ptr [ESI + 0x92c],ECX */
    c->r[2] = rd32(0xadef90u);  /* 005bb9e3 MOV EDX,dword ptr [0xadef90] */
    {   /* 005bb9e9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x9a8u);  /* 005bb9ea LEA EAX,dword ptr [ESI + 0x9a8] */
    {   /* 005bb9f0 PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb9f5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bb9f6 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bb9fbu);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5bb9f6u; recomp_jump(c, 0x5bb9fbu); return;
}
__attribute__((noinline)) void fn_005bb9fb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf550u);  /* 005bb9fb MOV EDX,dword ptr [0xadf550] */
    {   /* 005bba01 ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bba04 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bba06 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bba08 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bba0b MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bba0d MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bba11 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bba12 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bba17u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bba12u; recomp_jump(c, 0x5bba17u); return;
}
__attribute__((noinline)) void fn_005bba17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bba17 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bba1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bba1b MOV ECX,ESI */
    {   /* 005bba1d CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bba22u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bba1du; recomp_jump(c, 0x5bba22u); return;
}
__attribute__((noinline)) void fn_005bba22(X86 *RECOMP_CTX c) {
    {   /* 005bba22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 005bba24 MOV dword ptr [ESI + 0x40],EAX */
    {   /* 005bba27 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bba29 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bba2c MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bba2e MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bba32 PUSH 0xa29a30 */
        uint32_t v_ = 0xa29a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bba37 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bba3cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bba37u; recomp_jump(c, 0x5bba3cu); return;
}
__attribute__((noinline)) void fn_005bba3c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf398u);  /* 005bba3c MOV EDX,dword ptr [0xadf398] */
    {   /* 005bba42 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bba45 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bba47 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bba4b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x0u));  /* 005bba4c MOV dword ptr [ESP + 0x48],0x0 */
    {   /* 005bba54 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bba59u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bba54u; recomp_jump(c, 0x5bba59u); return;
}
__attribute__((noinline)) void fn_005bba59(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 005bba59 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 005bba5c OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005bba5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bba60 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bba62 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bba66 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bba6bu);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bba66u; recomp_jump(c, 0x5bba6bu); return;
}
__attribute__((noinline)) void fn_005bba6b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf2e0u);  /* 005bba6b MOV EDX,dword ptr [0xadf2e0] */
    {   /* 005bba71 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bba73 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bba75 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bba78 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bba7a MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bba7e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bba7f CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bba84u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bba7fu; recomp_jump(c, 0x5bba84u); return;
}
__attribute__((noinline)) void fn_005bba84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf2e0u);  /* 005bba84 MOV EAX,dword ptr [0xadf2e0] */
    {   /* 005bba89 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bba8c MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bba8e MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bba92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x1u));  /* 005bba93 MOV dword ptr [ESP + 0x48],0x1 */
    {   /* 005bba9b CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbaa0u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bba9bu; recomp_jump(c, 0x5bbaa0u); return;
}
__attribute__((noinline)) void fn_005bbaa0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005bbaa0 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005bbaa3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbaa4 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbaa6 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbaaa CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbaafu);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbaaau; recomp_jump(c, 0x5bbaafu); return;
}
__attribute__((noinline)) void fn_005bbaaf(X86 *RECOMP_CTX c) {
    {   /* 005bbaaf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbab1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbab3 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbab6 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbab8 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbabc PUSH 0xa29a30 */
        uint32_t v_ = 0xa29a30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbac1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbac6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbac1u; recomp_jump(c, 0x5bbac6u); return;
}
__attribute__((noinline)) void fn_005bbac6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeef0u);  /* 005bbac6 MOV EDX,dword ptr [0xadeef0] */
    {   /* 005bbacc SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbacf MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbad1 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbad5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x2u));  /* 005bbad6 MOV dword ptr [ESP + 0x48],0x2 */
    {   /* 005bbade CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbae3u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbadeu; recomp_jump(c, 0x5bbae3u); return;
}
__attribute__((noinline)) void fn_005bbae3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 005bbae3 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 005bbae6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbae7 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbae9 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbaed CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbaf2u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbaedu; recomp_jump(c, 0x5bbaf2u); return;
}
__attribute__((noinline)) void fn_005bbaf2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8b8u);  /* 005bbaf2 MOV EDX,dword ptr [0xade8b8] */
    {   /* 005bbaf8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbafa SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbafd MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bbaff MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bbb03 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb04 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbb09u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbb04u; recomp_jump(c, 0x5bbb09u); return;
}
__attribute__((noinline)) void fn_005bbb09(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 005bbb09 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 005bbb0c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbb0d MOV ECX,ESI */
    {   /* 005bbb0f CALL 0x5b4cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbb14u);
        recomp_call(c, 0x5b4cb0u);
    }
    c->eip = 0x5bbb0fu; recomp_jump(c, 0x5bbb14u); return;
}
__attribute__((noinline)) void fn_005bbb14(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadebe0u);  /* 005bbb14 MOV EDX,dword ptr [0xadebe0] */
    {   /* 005bbb1a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb1c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb1d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb1e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbb21 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbb23 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbb27 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb28 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbb2du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbb28u; recomp_jump(c, 0x5bbb2du); return;
}
__attribute__((noinline)) void fn_005bbb2d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 005bbb2d MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 005bbb30 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbb31 MOV ECX,ESI */
    {   /* 005bbb33 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbb38u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bbb33u; recomp_jump(c, 0x5bbb38u); return;
}
__attribute__((noinline)) void fn_005bbb38(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadec98u);  /* 005bbb38 MOV EDX,dword ptr [0xadec98] */
    {   /* 005bbb3e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb40 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb41 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb42 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbb45 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbb47 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbb4b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb4c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbb51u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbb4cu; recomp_jump(c, 0x5bbb51u); return;
}
__attribute__((noinline)) void fn_005bbb51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 005bbb51 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 005bbb54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbb55 MOV ECX,ESI */
    {   /* 005bbb57 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbb5cu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bbb57u; recomp_jump(c, 0x5bbb5cu); return;
}
__attribute__((noinline)) void fn_005bbb5c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf398u);  /* 005bbb5c MOV EDX,dword ptr [0xadf398] */
    {   /* 005bbb62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb63 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb64 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbb67 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbb69 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbb6d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb6e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbb73u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbb6eu; recomp_jump(c, 0x5bbb73u); return;
}
__attribute__((noinline)) void fn_005bbb73(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bbb73 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bbb76 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbb77 MOV ECX,ESI */
    {   /* 005bbb79 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbb7eu);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bbb79u; recomp_jump(c, 0x5bbb7eu); return;
}
__attribute__((noinline)) void fn_005bbb7e(X86 *RECOMP_CTX c) {
    {   /* 005bbb7e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb80 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 005bbb83 MOV dword ptr [ESI + 0x44],EAX */
    c->r[2] = rd32(0xadf978u);  /* 005bbb86 MOV EDX,dword ptr [0xadf978] */
    c->r[1] = c->r[4];  /* 005bbb8c MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bbb8e MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bbb92 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbb93 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbb98u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbb93u; recomp_jump(c, 0x5bbb98u); return;
}
__attribute__((noinline)) void fn_005bbb98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 005bbb98 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 005bbb9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbb9c MOV ECX,ESI */
    {   /* 005bbb9e CALL 0x5b4cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbba3u);
        recomp_call(c, 0x5b4cb0u);
    }
    c->eip = 0x5bbb9eu; recomp_jump(c, 0x5bbba3u); return;
}
__attribute__((noinline)) void fn_005bbba3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf398u);  /* 005bbba3 MOV EDX,dword ptr [0xadf398] */
    {   /* 005bbba9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbbab SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbbae MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bbbb0 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bbbb4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbbb5 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbbbau);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbbb5u; recomp_jump(c, 0x5bbbbau); return;
}
__attribute__((noinline)) void fn_005bbbba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 005bbbba MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 005bbbbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbbbe MOV ECX,ESI */
    {   /* 005bbbc0 CALL 0x5b4cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbbc5u);
        recomp_call(c, 0x5b4cb0u);
    }
    c->eip = 0x5bbbc0u; recomp_jump(c, 0x5bbbc5u); return;
}
__attribute__((noinline)) void fn_005bbbc5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf5d8u);  /* 005bbbc5 MOV EDX,dword ptr [0xadf5d8] */
    {   /* 005bbbcb SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbbce MOV ECX,ESP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[4]));  /* 005bbbd0 MOV dword ptr [ESP + 0x20],ESP */
    {   /* 005bbbd4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbbd5 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbbdau);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbbd5u; recomp_jump(c, 0x5bbbdau); return;
}
__attribute__((noinline)) void fn_005bbbda(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 005bbbda MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 005bbbdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbbde MOV ECX,ESI */
    {   /* 005bbbe0 CALL 0x5b4e60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbbe5u);
        recomp_call(c, 0x5b4e60u);
    }
    c->eip = 0x5bbbe0u; recomp_jump(c, 0x5bbbe5u); return;
}
__attribute__((noinline)) void fn_005bbbe5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeef0u);  /* 005bbbe5 MOV EDX,dword ptr [0xadeef0] */
    {   /* 005bbbeb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbbec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbbed SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbbf0 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbbf2 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbbf6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbbf7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbbfcu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbbf7u; recomp_jump(c, 0x5bbbfcu); return;
}
__attribute__((noinline)) void fn_005bbbfc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bbbfc MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bbbff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbc00 MOV ECX,ESI */
    {   /* 005bbc02 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbc07u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bbc02u; recomp_jump(c, 0x5bbc07u); return;
}
__attribute__((noinline)) void fn_005bbc07(X86 *RECOMP_CTX c) {
    {   /* 005bbc07 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc09 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 005bbc0c MOV dword ptr [ESI + 0x48],EAX */
    c->r[2] = rd32(0xadf4c8u);  /* 005bbc0f MOV EDX,dword ptr [0xadf4c8] */
    c->r[1] = c->r[4];  /* 005bbc15 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bbc17 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bbc1b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc1c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbc21u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbc1cu; recomp_jump(c, 0x5bbc21u); return;
}
__attribute__((noinline)) void fn_005bbc21(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005bbc21 MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005bbc24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbc25 MOV ECX,ESI */
    {   /* 005bbc27 CALL 0x5b4cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbc2cu);
        recomp_call(c, 0x5b4cb0u);
    }
    c->eip = 0x5bbc27u; recomp_jump(c, 0x5bbc2cu); return;
}
__attribute__((noinline)) void fn_005bbc2c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf280u);  /* 005bbc2c MOV EDX,dword ptr [0xadf280] */
    {   /* 005bbc32 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc34 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbc37 MOV ECX,ESP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[4]));  /* 005bbc39 MOV dword ptr [ESP + 0x24],ESP */
    {   /* 005bbc3d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc3e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbc43u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbc3eu; recomp_jump(c, 0x5bbc43u); return;
}
__attribute__((noinline)) void fn_005bbc43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005bbc43 MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005bbc46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbc47 MOV ECX,ESI */
    {   /* 005bbc49 CALL 0x5b4cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbc4eu);
        recomp_call(c, 0x5b4cb0u);
    }
    c->eip = 0x5bbc49u; recomp_jump(c, 0x5bbc4eu); return;
}
__attribute__((noinline)) void fn_005bbc4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade9a8u);  /* 005bbc4e MOV EDX,dword ptr [0xade9a8] */
    {   /* 005bbc54 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc56 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc57 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc58 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbc5b MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbc5d MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbc61 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc62 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbc67u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbc62u; recomp_jump(c, 0x5bbc67u); return;
}
__attribute__((noinline)) void fn_005bbc67(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005bbc67 MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005bbc6a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbc6b MOV ECX,ESI */
    {   /* 005bbc6d CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbc72u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bbc6du; recomp_jump(c, 0x5bbc72u); return;
}
__attribute__((noinline)) void fn_005bbc72(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf3d0u);  /* 005bbc72 MOV EDX,dword ptr [0xadf3d0] */
    {   /* 005bbc78 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc7a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc7b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc7c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbc7f MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbc81 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbc85 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc86 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbc8bu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbc86u; recomp_jump(c, 0x5bbc8bu); return;
}
__attribute__((noinline)) void fn_005bbc8b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005bbc8b MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005bbc8e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbc8f MOV ECX,ESI */
    {   /* 005bbc91 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbc96u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bbc91u; recomp_jump(c, 0x5bbc96u); return;
}
__attribute__((noinline)) void fn_005bbc96(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf6c8u);  /* 005bbc96 MOV EDX,dword ptr [0xadf6c8] */
    {   /* 005bbc9c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc9e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbc9f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbca0 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbca3 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbca5 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbca9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbcaa CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbcafu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbcaau; recomp_jump(c, 0x5bbcafu); return;
}
__attribute__((noinline)) void fn_005bbcaf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005bbcaf MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005bbcb2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbcb3 MOV ECX,ESI */
    {   /* 005bbcb5 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbcbau);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bbcb5u; recomp_jump(c, 0x5bbcbau); return;
}
__attribute__((noinline)) void fn_005bbcba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf9d8u);  /* 005bbcba MOV EDX,dword ptr [0xadf9d8] */
    {   /* 005bbcc0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbcc2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbcc3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbcc4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbcc7 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbcc9 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbccd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbcce CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbcd3u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbcceu; recomp_jump(c, 0x5bbcd3u); return;
}
__attribute__((noinline)) void fn_005bbcd3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005bbcd3 MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005bbcd6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbcd7 MOV ECX,ESI */
    {   /* 005bbcd9 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbcdeu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bbcd9u; recomp_jump(c, 0x5bbcdeu); return;
}
__attribute__((noinline)) void fn_005bbcde(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf2e0u);  /* 005bbcde MOV EDX,dword ptr [0xadf2e0] */
    {   /* 005bbce4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbce5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbce6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbce9 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbceb MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbcef PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbcf0 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbcf5u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbcf0u; recomp_jump(c, 0x5bbcf5u); return;
}
__attribute__((noinline)) void fn_005bbcf5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bbcf5 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bbcf8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbcf9 MOV ECX,ESI */
    {   /* 005bbcfb CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbd00u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bbcfbu; recomp_jump(c, 0x5bbd00u); return;
}
__attribute__((noinline)) void fn_005bbd00(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 005bbd00 MOV dword ptr [ESI + 0x4c],EAX */
    {   /* 005bbd03 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(0xade830u);  /* 005bbd05 MOV EDX,dword ptr [0xade830] */
    {   /* 005bbd0b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbd0d SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbd10 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbd12 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbd16 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbd17 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbd1cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbd17u; recomp_jump(c, 0x5bbd1cu); return;
}
__attribute__((noinline)) void fn_005bbd1c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade830u);  /* 005bbd1c MOV EAX,dword ptr [0xade830] */
    {   /* 005bbd21 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbd24 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbd26 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbd2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3u));  /* 005bbd2b MOV dword ptr [ESP + 0x48],0x3 */
    {   /* 005bbd33 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbd38u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbd33u; recomp_jump(c, 0x5bbd38u); return;
}
__attribute__((noinline)) void fn_005bbd38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 005bbd38 MOV ECX,dword ptr [ESI + 0x4c] */
    {   /* 005bbd3b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbd3c MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbd3e MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbd42 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbd47u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbd42u; recomp_jump(c, 0x5bbd47u); return;
}
__attribute__((noinline)) void fn_005bbd47(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005bbd47 MOV EDX,dword ptr [0xadeed0] */
    {   /* 005bbd4d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbd4f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbd51 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbd54 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbd56 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbd5a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbd5b CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbd60u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbd5bu; recomp_jump(c, 0x5bbd60u); return;
}
__attribute__((noinline)) void fn_005bbd60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeed0u);  /* 005bbd60 MOV EAX,dword ptr [0xadeed0] */
    {   /* 005bbd65 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbd68 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbd6a MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbd6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 005bbd6f MOV dword ptr [ESP + 0x48],0x4 */
    {   /* 005bbd77 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbd7cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbd77u; recomp_jump(c, 0x5bbd7cu); return;
}
__attribute__((noinline)) void fn_005bbd7c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 005bbd7c MOV ECX,dword ptr [ESI + 0x4c] */
    {   /* 005bbd7f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbd80 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbd82 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbd86 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbd8bu);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbd86u; recomp_jump(c, 0x5bbd8bu); return;
}
__attribute__((noinline)) void fn_005bbd8b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade9c8u);  /* 005bbd8b MOV EDX,dword ptr [0xade9c8] */
    {   /* 005bbd91 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbd93 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbd95 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbd98 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbd9a MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbd9e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbd9f CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbda4u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbd9fu; recomp_jump(c, 0x5bbda4u); return;
}
__attribute__((noinline)) void fn_005bbda4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade9c8u);  /* 005bbda4 MOV EAX,dword ptr [0xade9c8] */
    {   /* 005bbda9 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbdac MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbdae MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbdb2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x5u));  /* 005bbdb3 MOV dword ptr [ESP + 0x48],0x5 */
    {   /* 005bbdbb CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbdc0u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbdbbu; recomp_jump(c, 0x5bbdc0u); return;
}
__attribute__((noinline)) void fn_005bbdc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 005bbdc0 MOV ECX,dword ptr [ESI + 0x4c] */
    {   /* 005bbdc3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbdc4 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbdc6 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbdca CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbdcfu);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbdcau; recomp_jump(c, 0x5bbdcfu); return;
}
__attribute__((noinline)) void fn_005bbdcf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadee00u);  /* 005bbdcf MOV EDX,dword ptr [0xadee00] */
    {   /* 005bbdd5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbdd7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbdd9 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbddc MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbdde MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbde2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbde3 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbde8u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbde3u; recomp_jump(c, 0x5bbde8u); return;
}
__attribute__((noinline)) void fn_005bbde8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadee00u);  /* 005bbde8 MOV EAX,dword ptr [0xadee00] */
    {   /* 005bbded SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbdf0 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbdf2 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbdf6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x6u));  /* 005bbdf7 MOV dword ptr [ESP + 0x48],0x6 */
    {   /* 005bbdff CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbe04u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbdffu; recomp_jump(c, 0x5bbe04u); return;
}
__attribute__((noinline)) void fn_005bbe04(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 005bbe04 MOV ECX,dword ptr [ESI + 0x4c] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 005bbe07 MOV dword ptr [ESP + 0x44],EDI */
    {   /* 005bbe0b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbe0c MOV ECX,ESI */
    {   /* 005bbe0e CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbe13u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbe0eu; recomp_jump(c, 0x5bbe13u); return;
}
__attribute__((noinline)) void fn_005bbe13(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade830u);  /* 005bbe13 MOV EDX,dword ptr [0xade830] */
    {   /* 005bbe19 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbe1a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbe1b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbe1e MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbe20 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbe24 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbe25 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbe2au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbe25u; recomp_jump(c, 0x5bbe2au); return;
}
__attribute__((noinline)) void fn_005bbe2a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bbe2a MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bbe2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbe2e MOV ECX,ESI */
    {   /* 005bbe30 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbe35u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bbe30u; recomp_jump(c, 0x5bbe35u); return;
}
__attribute__((noinline)) void fn_005bbe35(X86 *RECOMP_CTX c) {
    {   /* 005bbe35 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbe37 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbe39 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[0]));  /* 005bbe3c MOV dword ptr [ESI + 0x50],EAX */
    c->r[2] = rd32(0xadf2e0u);  /* 005bbe3f MOV EDX,dword ptr [0xadf2e0] */
    c->r[1] = c->r[4];  /* 005bbe45 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbe47 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbe4b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbe4c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbe51u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbe4cu; recomp_jump(c, 0x5bbe51u); return;
}
__attribute__((noinline)) void fn_005bbe51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadeb28u);  /* 005bbe51 MOV EAX,dword ptr [0xadeb28] */
    {   /* 005bbe56 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbe59 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbe5b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbe5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x7u));  /* 005bbe60 MOV dword ptr [ESP + 0x48],0x7 */
    {   /* 005bbe68 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbe6du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbe68u; recomp_jump(c, 0x5bbe6du); return;
}
__attribute__((noinline)) void fn_005bbe6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005bbe6d MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005bbe70 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbe71 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbe73 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbe77 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbe7cu);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbe77u; recomp_jump(c, 0x5bbe7cu); return;
}
__attribute__((noinline)) void fn_005bbe7c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf5a0u);  /* 005bbe7c MOV EDX,dword ptr [0xadf5a0] */
    {   /* 005bbe82 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbe84 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbe86 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbe89 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbe8b MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbe8f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbe90 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbe95u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbe90u; recomp_jump(c, 0x5bbe95u); return;
}
__attribute__((noinline)) void fn_005bbe95(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf5a0u);  /* 005bbe95 MOV EAX,dword ptr [0xadf5a0] */
    {   /* 005bbe9a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbe9d MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbe9f MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbea3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x8u));  /* 005bbea4 MOV dword ptr [ESP + 0x48],0x8 */
    {   /* 005bbeac CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbeb1u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbeacu; recomp_jump(c, 0x5bbeb1u); return;
}
__attribute__((noinline)) void fn_005bbeb1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005bbeb1 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005bbeb4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbeb5 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbeb7 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbebb CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbec0u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbebbu; recomp_jump(c, 0x5bbec0u); return;
}
__attribute__((noinline)) void fn_005bbec0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf4f0u);  /* 005bbec0 MOV EDX,dword ptr [0xadf4f0] */
    {   /* 005bbec6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbec8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbeca SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbecd MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbecf MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbed3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbed4 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbed9u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbed4u; recomp_jump(c, 0x5bbed9u); return;
}
__attribute__((noinline)) void fn_005bbed9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4f0u);  /* 005bbed9 MOV EAX,dword ptr [0xadf4f0] */
    {   /* 005bbede SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbee1 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbee3 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbee7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x9u));  /* 005bbee8 MOV dword ptr [ESP + 0x48],0x9 */
    {   /* 005bbef0 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbef5u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbef0u; recomp_jump(c, 0x5bbef5u); return;
}
__attribute__((noinline)) void fn_005bbef5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005bbef5 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005bbef8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbef9 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbefb MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbeff CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbf04u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbeffu; recomp_jump(c, 0x5bbf04u); return;
}
__attribute__((noinline)) void fn_005bbf04(X86 *RECOMP_CTX c) {
    {   /* 005bbf04 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbf06 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbf08 SUB ESP,0x8 */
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
    c->r[2] = rd32(0xadf570u);  /* 005bbf0b MOV EDX,dword ptr [0xadf570] */
    c->r[1] = c->r[4];  /* 005bbf11 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbf13 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbf17 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbf18 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbf1du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbf18u; recomp_jump(c, 0x5bbf1du); return;
}
__attribute__((noinline)) void fn_005bbf1d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf570u);  /* 005bbf1d MOV EAX,dword ptr [0xadf570] */
    {   /* 005bbf22 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbf25 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbf27 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbf2b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0xau));  /* 005bbf2c MOV dword ptr [ESP + 0x48],0xa */
    {   /* 005bbf34 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbf39u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbf34u; recomp_jump(c, 0x5bbf39u); return;
}
__attribute__((noinline)) void fn_005bbf39(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005bbf39 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005bbf3c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbf3d MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbf3f MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbf43 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbf48u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbf43u; recomp_jump(c, 0x5bbf48u); return;
}
__attribute__((noinline)) void fn_005bbf48(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8b8u);  /* 005bbf48 MOV EDX,dword ptr [0xade8b8] */
    {   /* 005bbf4e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbf50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbf52 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbf55 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbf57 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbf5b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbf5c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbf61u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbf5cu; recomp_jump(c, 0x5bbf61u); return;
}
__attribute__((noinline)) void fn_005bbf61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade8b8u);  /* 005bbf61 MOV EAX,dword ptr [0xade8b8] */
    {   /* 005bbf66 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbf69 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbf6b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbf6f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0xbu));  /* 005bbf70 MOV dword ptr [ESP + 0x48],0xb */
    {   /* 005bbf78 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbf7du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbf78u; recomp_jump(c, 0x5bbf7du); return;
}
__attribute__((noinline)) void fn_005bbf7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005bbf7d MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005bbf80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbf81 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbf83 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbf87 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbf8cu);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbf87u; recomp_jump(c, 0x5bbf8cu); return;
}
__attribute__((noinline)) void fn_005bbf8c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf640u);  /* 005bbf8c MOV EDX,dword ptr [0xadf640] */
    {   /* 005bbf92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbf94 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbf96 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbf99 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbf9b MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbf9f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbfa0 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbfa5u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbfa0u; recomp_jump(c, 0x5bbfa5u); return;
}
__attribute__((noinline)) void fn_005bbfa5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf640u);  /* 005bbfa5 MOV EAX,dword ptr [0xadf640] */
    {   /* 005bbfaa SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbfad MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbfaf MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbfb3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0xcu));  /* 005bbfb4 MOV dword ptr [ESP + 0x48],0xc */
    {   /* 005bbfbc CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbfc1u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbfbcu; recomp_jump(c, 0x5bbfc1u); return;
}
__attribute__((noinline)) void fn_005bbfc1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005bbfc1 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005bbfc4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bbfc5 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bbfc7 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bbfcb CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbfd0u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bbfcbu; recomp_jump(c, 0x5bbfd0u); return;
}
__attribute__((noinline)) void fn_005bbfd0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf9d0u);  /* 005bbfd0 MOV EDX,dword ptr [0xadf9d0] */
    {   /* 005bbfd6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbfd8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbfda SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbfdd MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bbfdf MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bbfe3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bbfe4 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bbfe9u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bbfe4u; recomp_jump(c, 0x5bbfe9u); return;
}
__attribute__((noinline)) void fn_005bbfe9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf9d0u);  /* 005bbfe9 MOV EAX,dword ptr [0xadf9d0] */
    {   /* 005bbfee SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bbff1 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bbff3 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bbff7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0xdu));  /* 005bbff8 MOV dword ptr [ESP + 0x48],0xd */
    {   /* 005bc000 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc005u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc000u; recomp_jump(c, 0x5bc005u); return;
}
__attribute__((noinline)) void fn_005bc005(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005bc005 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005bc008 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc009 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bc00b MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bc00f CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc014u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bc00fu; recomp_jump(c, 0x5bc014u); return;
}
__attribute__((noinline)) void fn_005bc014(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade818u);  /* 005bc014 MOV EDX,dword ptr [0xade818] */
    {   /* 005bc01a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc01c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc01e SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc021 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc023 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc027 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc028 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc02du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc028u; recomp_jump(c, 0x5bc02du); return;
}
__attribute__((noinline)) void fn_005bc02d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade818u);  /* 005bc02d MOV EAX,dword ptr [0xade818] */
    {   /* 005bc032 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc035 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc037 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc03b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0xeu));  /* 005bc03c MOV dword ptr [ESP + 0x48],0xe */
    {   /* 005bc044 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc049u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc044u; recomp_jump(c, 0x5bc049u); return;
}
__attribute__((noinline)) void fn_005bc049(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005bc049 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005bc04c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc04d MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bc04f MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bc053 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc058u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bc053u; recomp_jump(c, 0x5bc058u); return;
}
__attribute__((noinline)) void fn_005bc058(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf158u);  /* 005bc058 MOV EDX,dword ptr [0xadf158] */
    {   /* 005bc05e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc060 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc062 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc065 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc067 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc06b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc06c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc071u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc06cu; recomp_jump(c, 0x5bc071u); return;
}
__attribute__((noinline)) void fn_005bc071(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf158u);  /* 005bc071 MOV EAX,dword ptr [0xadf158] */
    {   /* 005bc076 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc079 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc07b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc07f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0xfu));  /* 005bc080 MOV dword ptr [ESP + 0x48],0xf */
    {   /* 005bc088 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc08du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc088u; recomp_jump(c, 0x5bc08du); return;
}
__attribute__((noinline)) void fn_005bc08d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005bc08d MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005bc090 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc091 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bc093 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bc097 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc09cu);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bc097u; recomp_jump(c, 0x5bc09cu); return;
}
__attribute__((noinline)) void fn_005bc09c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeed0u);  /* 005bc09c MOV EDX,dword ptr [0xadeed0] */
    {   /* 005bc0a2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc0a3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc0a4 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc0a7 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc0a9 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc0ad PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc0ae CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc0b3u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc0aeu; recomp_jump(c, 0x5bc0b3u); return;
}
__attribute__((noinline)) void fn_005bc0b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc0b3 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc0b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc0b7 MOV ECX,ESI */
    {   /* 005bc0b9 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc0beu);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc0b9u; recomp_jump(c, 0x5bc0beu); return;
}
__attribute__((noinline)) void fn_005bc0be(X86 *RECOMP_CTX c) {
    {   /* 005bc0be PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc0c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc0c2 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[0]));  /* 005bc0c5 MOV dword ptr [ESI + 0x54],EAX */
    c->r[2] = rd32(0xadeb98u);  /* 005bc0c8 MOV EDX,dword ptr [0xadeb98] */
    c->r[1] = c->r[4];  /* 005bc0ce MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc0d0 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc0d4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc0d5 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc0dau);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc0d5u; recomp_jump(c, 0x5bc0dau); return;
}
__attribute__((noinline)) void fn_005bc0da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf880u);  /* 005bc0da MOV EAX,dword ptr [0xadf880] */
    {   /* 005bc0df SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc0e2 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc0e4 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc0e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x10u));  /* 005bc0e9 MOV dword ptr [ESP + 0x48],0x10 */
    {   /* 005bc0f1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc0f6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc0f1u; recomp_jump(c, 0x5bc0f6u); return;
}
__attribute__((noinline)) void fn_005bc0f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005bc0f6 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005bc0f9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc0fa MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bc0fc MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bc100 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc105u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bc100u; recomp_jump(c, 0x5bc105u); return;
}
__attribute__((noinline)) void fn_005bc105(X86 *RECOMP_CTX c) {
    {   /* 005bc105 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc107 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc109 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc10c MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc10e MOV dword ptr [ESP + 0x28],ESP */
    c->r[2] = rd32(0xadece0u);  /* 005bc112 MOV EDX,dword ptr [0xadece0] */
    {   /* 005bc118 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc119 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc11eu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc119u; recomp_jump(c, 0x5bc11eu); return;
}
__attribute__((noinline)) void fn_005bc11e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadece0u);  /* 005bc11e MOV EAX,dword ptr [0xadece0] */
    {   /* 005bc123 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc126 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc128 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc12c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x11u));  /* 005bc12d MOV dword ptr [ESP + 0x48],0x11 */
    {   /* 005bc135 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc13au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc135u; recomp_jump(c, 0x5bc13au); return;
}
__attribute__((noinline)) void fn_005bc13a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005bc13a MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005bc13d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc13e MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bc140 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bc144 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc149u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bc144u; recomp_jump(c, 0x5bc149u); return;
}
__attribute__((noinline)) void fn_005bc149(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8b8u);  /* 005bc149 MOV EDX,dword ptr [0xade8b8] */
    {   /* 005bc14f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc151 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc153 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc156 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc158 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc15c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc15d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc162u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc15du; recomp_jump(c, 0x5bc162u); return;
}
__attribute__((noinline)) void fn_005bc162(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf020u);  /* 005bc162 MOV EAX,dword ptr [0xadf020] */
    {   /* 005bc167 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc16a MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc16c MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc170 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x12u));  /* 005bc171 MOV dword ptr [ESP + 0x48],0x12 */
    {   /* 005bc179 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc17eu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc179u; recomp_jump(c, 0x5bc17eu); return;
}
__attribute__((noinline)) void fn_005bc17e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005bc17e MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005bc181 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc182 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bc184 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bc188 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc18du);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bc188u; recomp_jump(c, 0x5bc18du); return;
}
__attribute__((noinline)) void fn_005bc18d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade978u);  /* 005bc18d MOV EDX,dword ptr [0xade978] */
    {   /* 005bc193 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc195 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc197 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc19a MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc19c MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc1a0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc1a1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc1a6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc1a1u; recomp_jump(c, 0x5bc1a6u); return;
}
__attribute__((noinline)) void fn_005bc1a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade978u);  /* 005bc1a6 MOV EAX,dword ptr [0xade978] */
    {   /* 005bc1ab SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc1ae MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc1b0 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc1b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x13u));  /* 005bc1b5 MOV dword ptr [ESP + 0x48],0x13 */
    {   /* 005bc1bd CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc1c2u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc1bdu; recomp_jump(c, 0x5bc1c2u); return;
}
__attribute__((noinline)) void fn_005bc1c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005bc1c2 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005bc1c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc1c6 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bc1c8 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bc1cc CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc1d1u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bc1ccu; recomp_jump(c, 0x5bc1d1u); return;
}
__attribute__((noinline)) void fn_005bc1d1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf5f8u);  /* 005bc1d1 MOV EDX,dword ptr [0xadf5f8] */
    {   /* 005bc1d7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc1d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc1db SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc1de MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc1e0 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc1e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc1e5 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc1eau);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc1e5u; recomp_jump(c, 0x5bc1eau); return;
}
__attribute__((noinline)) void fn_005bc1ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadec60u);  /* 005bc1ea MOV EAX,dword ptr [0xadec60] */
    {   /* 005bc1ef SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc1f2 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc1f4 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc1f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x14u));  /* 005bc1f9 MOV dword ptr [ESP + 0x48],0x14 */
    {   /* 005bc201 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc206u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc201u; recomp_jump(c, 0x5bc206u); return;
}
__attribute__((noinline)) void fn_005bc206(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005bc206 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005bc209 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc20a MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bc20c MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bc210 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc215u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bc210u; recomp_jump(c, 0x5bc215u); return;
}
__attribute__((noinline)) void fn_005bc215(X86 *RECOMP_CTX c) {
    {   /* 005bc215 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc217 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(0xadf158u);  /* 005bc219 MOV EDX,dword ptr [0xadf158] */
    {   /* 005bc21f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc222 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc224 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc228 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc229 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc22eu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc229u; recomp_jump(c, 0x5bc22eu); return;
}
__attribute__((noinline)) void fn_005bc22e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf338u);  /* 005bc22e MOV EAX,dword ptr [0xadf338] */
    {   /* 005bc233 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc236 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc238 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc23c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x15u));  /* 005bc23d MOV dword ptr [ESP + 0x48],0x15 */
    {   /* 005bc245 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc24au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc245u; recomp_jump(c, 0x5bc24au); return;
}
__attribute__((noinline)) void fn_005bc24a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005bc24a MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005bc24d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc24e MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 005bc250 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 005bc254 CALL 0x5b4b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc259u);
        recomp_call(c, 0x5b4b10u);
    }
    c->eip = 0x5bc254u; recomp_jump(c, 0x5bc259u); return;
}
__attribute__((noinline)) void fn_005bc259(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeb28u);  /* 005bc259 MOV EDX,dword ptr [0xadeb28] */
    {   /* 005bc25f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc260 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc261 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc264 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc266 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc26a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc26b CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc270u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc26bu; recomp_jump(c, 0x5bc270u); return;
}
__attribute__((noinline)) void fn_005bc270(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc270 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc273 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc274 MOV ECX,ESI */
    {   /* 005bc276 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc27bu);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc276u; recomp_jump(c, 0x5bc27bu); return;
}
__attribute__((noinline)) void fn_005bc27b(X86 *RECOMP_CTX c) {
    {   /* 005bc27b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc27d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc27f PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc281 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 005bc284 MOV dword ptr [ESI + 0x58],EAX */
    c->r[2] = rd32(0xadeb80u);  /* 005bc287 MOV EDX,dword ptr [0xadeb80] */
    c->r[1] = c->r[4];  /* 005bc28d MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc28f MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc293 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc294 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc299u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc294u; recomp_jump(c, 0x5bc299u); return;
}
__attribute__((noinline)) void fn_005bc299(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005bc299 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005bc29c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc29d MOV ECX,ESI */
    {   /* 005bc29f CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc2a4u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc29fu; recomp_jump(c, 0x5bc2a4u); return;
}
__attribute__((noinline)) void fn_005bc2a4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadef10u);  /* 005bc2a4 MOV EDX,dword ptr [0xadef10] */
    {   /* 005bc2aa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2ac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2ae PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2b0 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc2b3 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc2b5 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc2b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2ba CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc2bfu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc2bau; recomp_jump(c, 0x5bc2bfu); return;
}
__attribute__((noinline)) void fn_005bc2bf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005bc2bf MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005bc2c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc2c3 MOV ECX,ESI */
    {   /* 005bc2c5 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc2cau);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc2c5u; recomp_jump(c, 0x5bc2cau); return;
}
__attribute__((noinline)) void fn_005bc2ca(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf408u);  /* 005bc2ca MOV EDX,dword ptr [0xadf408] */
    {   /* 005bc2d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2d2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2d4 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2d6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc2d9 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc2db MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc2df PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2e0 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc2e5u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc2e0u; recomp_jump(c, 0x5bc2e5u); return;
}
__attribute__((noinline)) void fn_005bc2e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005bc2e5 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005bc2e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc2e9 MOV ECX,ESI */
    {   /* 005bc2eb CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc2f0u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc2ebu; recomp_jump(c, 0x5bc2f0u); return;
}
__attribute__((noinline)) void fn_005bc2f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xaded88u);  /* 005bc2f0 MOV EDX,dword ptr [0xaded88] */
    {   /* 005bc2f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2f8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2fa PUSH 0x16 */
        uint32_t v_ = 0x16u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc2fc SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc2ff MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc301 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc305 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc306 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc30bu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc306u; recomp_jump(c, 0x5bc30bu); return;
}
__attribute__((noinline)) void fn_005bc30b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005bc30b MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005bc30e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc30f MOV ECX,ESI */
    {   /* 005bc311 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc316u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc311u; recomp_jump(c, 0x5bc316u); return;
}
__attribute__((noinline)) void fn_005bc316(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf6b0u);  /* 005bc316 MOV EDX,dword ptr [0xadf6b0] */
    {   /* 005bc31c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc31e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc320 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc322 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc325 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc327 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc32b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc32c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc331u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc32cu; recomp_jump(c, 0x5bc331u); return;
}
__attribute__((noinline)) void fn_005bc331(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005bc331 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005bc334 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc335 MOV ECX,ESI */
    {   /* 005bc337 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc33cu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc337u; recomp_jump(c, 0x5bc33cu); return;
}
__attribute__((noinline)) void fn_005bc33c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf5a0u);  /* 005bc33c MOV EDX,dword ptr [0xadf5a0] */
    {   /* 005bc342 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc343 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc344 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc347 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc349 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc34d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc34e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc353u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc34eu; recomp_jump(c, 0x5bc353u); return;
}
__attribute__((noinline)) void fn_005bc353(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc353 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc356 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc357 MOV ECX,ESI */
    {   /* 005bc359 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc35eu);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc359u; recomp_jump(c, 0x5bc35eu); return;
}
__attribute__((noinline)) void fn_005bc35e(X86 *RECOMP_CTX c) {
    {   /* 005bc35e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc360 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc362 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc364 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 005bc367 MOV dword ptr [ESI + 0x5c],EAX */
    c->r[2] = rd32(0xadf618u);  /* 005bc36a MOV EDX,dword ptr [0xadf618] */
    c->r[1] = c->r[4];  /* 005bc370 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc372 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc376 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc377 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc37cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc377u; recomp_jump(c, 0x5bc37cu); return;
}
__attribute__((noinline)) void fn_005bc37c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005bc37c MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 005bc37f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc380 MOV ECX,ESI */
    {   /* 005bc382 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc387u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc382u; recomp_jump(c, 0x5bc387u); return;
}
__attribute__((noinline)) void fn_005bc387(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade758u);  /* 005bc387 MOV EDX,dword ptr [0xade758] */
    {   /* 005bc38d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc38f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc391 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc393 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc396 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc398 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc39c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc39d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc3a2u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc39du; recomp_jump(c, 0x5bc3a2u); return;
}
__attribute__((noinline)) void fn_005bc3a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005bc3a2 MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 005bc3a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc3a6 MOV ECX,ESI */
    {   /* 005bc3a8 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc3adu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc3a8u; recomp_jump(c, 0x5bc3adu); return;
}
__attribute__((noinline)) void fn_005bc3ad(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf458u);  /* 005bc3ad MOV EDX,dword ptr [0xadf458] */
    {   /* 005bc3b3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc3b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc3b7 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc3b9 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc3bc MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc3be MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc3c2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc3c3 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc3c8u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc3c3u; recomp_jump(c, 0x5bc3c8u); return;
}
__attribute__((noinline)) void fn_005bc3c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 005bc3c8 MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 005bc3cb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc3cc MOV ECX,ESI */
    {   /* 005bc3ce CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc3d3u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc3ceu; recomp_jump(c, 0x5bc3d3u); return;
}
__attribute__((noinline)) void fn_005bc3d3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf4f0u);  /* 005bc3d3 MOV EDX,dword ptr [0xadf4f0] */
    {   /* 005bc3d9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc3da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc3db SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc3de MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc3e0 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc3e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc3e5 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc3eau);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc3e5u; recomp_jump(c, 0x5bc3eau); return;
}
__attribute__((noinline)) void fn_005bc3ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc3ea MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc3ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc3ee MOV ECX,ESI */
    {   /* 005bc3f0 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc3f5u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc3f0u; recomp_jump(c, 0x5bc3f5u); return;
}
__attribute__((noinline)) void fn_005bc3f5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 005bc3f5 MOV dword ptr [ESI + 0x60],EAX */
    c->r[2] = rd32(0xadf010u);  /* 005bc3f8 MOV EDX,dword ptr [0xadf010] */
    {   /* 005bc3fe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc400 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc402 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc404 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc407 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc409 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc40d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc40e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc413u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc40eu; recomp_jump(c, 0x5bc413u); return;
}
__attribute__((noinline)) void fn_005bc413(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 005bc413 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 005bc416 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc417 MOV ECX,ESI */
    {   /* 005bc419 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc41eu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc419u; recomp_jump(c, 0x5bc41eu); return;
}
__attribute__((noinline)) void fn_005bc41e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf548u);  /* 005bc41e MOV EDX,dword ptr [0xadf548] */
    {   /* 005bc424 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc426 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc428 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc42a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc42d MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc42f MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc433 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc434 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc439u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc434u; recomp_jump(c, 0x5bc439u); return;
}
__attribute__((noinline)) void fn_005bc439(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 005bc439 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 005bc43c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc43d MOV ECX,ESI */
    {   /* 005bc43f CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc444u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc43fu; recomp_jump(c, 0x5bc444u); return;
}
__attribute__((noinline)) void fn_005bc444(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf1b0u);  /* 005bc444 MOV EDX,dword ptr [0xadf1b0] */
    {   /* 005bc44a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc44c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc44e PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc450 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc453 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc455 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc459 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc45a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc45fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc45au; recomp_jump(c, 0x5bc45fu); return;
}
__attribute__((noinline)) void fn_005bc45f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 005bc45f MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 005bc462 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc463 MOV ECX,ESI */
    {   /* 005bc465 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc46au);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc465u; recomp_jump(c, 0x5bc46au); return;
}
__attribute__((noinline)) void fn_005bc46a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeaa0u);  /* 005bc46a MOV EDX,dword ptr [0xadeaa0] */
    {   /* 005bc470 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc472 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc474 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc476 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc479 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc47b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc47f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc480 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc485u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc480u; recomp_jump(c, 0x5bc485u); return;
}
__attribute__((noinline)) void fn_005bc485(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 005bc485 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 005bc488 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc489 MOV ECX,ESI */
    {   /* 005bc48b CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc490u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc48bu; recomp_jump(c, 0x5bc490u); return;
}
__attribute__((noinline)) void fn_005bc490(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeb60u);  /* 005bc490 MOV EDX,dword ptr [0xadeb60] */
    {   /* 005bc496 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc498 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc49a PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc49c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc49f MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc4a1 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc4a5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc4a6 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc4abu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc4a6u; recomp_jump(c, 0x5bc4abu); return;
}
__attribute__((noinline)) void fn_005bc4ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 005bc4ab MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 005bc4ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc4af MOV ECX,ESI */
    {   /* 005bc4b1 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc4b6u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc4b1u; recomp_jump(c, 0x5bc4b6u); return;
}
__attribute__((noinline)) void fn_005bc4b6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf570u);  /* 005bc4b6 MOV EDX,dword ptr [0xadf570] */
    {   /* 005bc4bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc4bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc4be SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc4c1 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc4c3 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc4c7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc4c8 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc4cdu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc4c8u; recomp_jump(c, 0x5bc4cdu); return;
}
__attribute__((noinline)) void fn_005bc4cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc4cd MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc4d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc4d1 MOV ECX,ESI */
    {   /* 005bc4d3 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc4d8u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc4d3u; recomp_jump(c, 0x5bc4d8u); return;
}
__attribute__((noinline)) void fn_005bc4d8(X86 *RECOMP_CTX c) {
    {   /* 005bc4d8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc4da PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x64u), (uint32_t)(c->r[0]));  /* 005bc4dc MOV dword ptr [ESI + 0x64],EAX */
    {   /* 005bc4df PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(0xadf7e8u);  /* 005bc4e1 MOV EDX,dword ptr [0xadf7e8] */
    {   /* 005bc4e7 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc4ea MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc4ec MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc4f0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc4f1 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc4f6u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc4f1u; recomp_jump(c, 0x5bc4f6u); return;
}
__attribute__((noinline)) void fn_005bc4f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 005bc4f6 MOV EAX,dword ptr [ESI + 0x64] */
    {   /* 005bc4f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc4fa MOV ECX,ESI */
    {   /* 005bc4fc CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc501u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc4fcu; recomp_jump(c, 0x5bc501u); return;
}
__attribute__((noinline)) void fn_005bc501(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf808u);  /* 005bc501 MOV EDX,dword ptr [0xadf808] */
    {   /* 005bc507 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc509 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc50b PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc50d SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc510 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc512 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc516 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc517 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc51cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc517u; recomp_jump(c, 0x5bc51cu); return;
}
__attribute__((noinline)) void fn_005bc51c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 005bc51c MOV EAX,dword ptr [ESI + 0x64] */
    {   /* 005bc51f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc520 MOV ECX,ESI */
    {   /* 005bc522 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc527u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc522u; recomp_jump(c, 0x5bc527u); return;
}
__attribute__((noinline)) void fn_005bc527(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadec68u);  /* 005bc527 MOV EDX,dword ptr [0xadec68] */
    {   /* 005bc52d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc52f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc531 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc533 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc536 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc538 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc53c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc53d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc542u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc53du; recomp_jump(c, 0x5bc542u); return;
}
__attribute__((noinline)) void fn_005bc542(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 005bc542 MOV EAX,dword ptr [ESI + 0x64] */
    {   /* 005bc545 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc546 MOV ECX,ESI */
    {   /* 005bc548 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc54du);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc548u; recomp_jump(c, 0x5bc54du); return;
}
__attribute__((noinline)) void fn_005bc54d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf660u);  /* 005bc54d MOV EDX,dword ptr [0xadf660] */
    {   /* 005bc553 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc555 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc557 PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc559 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc55c MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc55e MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc562 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc563 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc568u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc563u; recomp_jump(c, 0x5bc568u); return;
}
__attribute__((noinline)) void fn_005bc568(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 005bc568 MOV EAX,dword ptr [ESI + 0x64] */
    {   /* 005bc56b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc56c MOV ECX,ESI */
    {   /* 005bc56e CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc573u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc56eu; recomp_jump(c, 0x5bc573u); return;
}
__attribute__((noinline)) void fn_005bc573(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf218u);  /* 005bc573 MOV EDX,dword ptr [0xadf218] */
    {   /* 005bc579 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc57b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc57d PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc57f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc582 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc584 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc588 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc589 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc58eu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc589u; recomp_jump(c, 0x5bc58eu); return;
}
__attribute__((noinline)) void fn_005bc58e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 005bc58e MOV EAX,dword ptr [ESI + 0x64] */
    {   /* 005bc591 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc592 MOV ECX,ESI */
    {   /* 005bc594 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc599u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc594u; recomp_jump(c, 0x5bc599u); return;
}
__attribute__((noinline)) void fn_005bc599(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf1f0u);  /* 005bc599 MOV EDX,dword ptr [0xadf1f0] */
    {   /* 005bc59f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5a1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5a3 PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5a5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc5a8 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc5aa MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc5ae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5af CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc5b4u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc5afu; recomp_jump(c, 0x5bc5b4u); return;
}
__attribute__((noinline)) void fn_005bc5b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 005bc5b4 MOV EAX,dword ptr [ESI + 0x64] */
    {   /* 005bc5b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc5b8 MOV ECX,ESI */
    {   /* 005bc5ba CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc5bfu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc5bau; recomp_jump(c, 0x5bc5bfu); return;
}
__attribute__((noinline)) void fn_005bc5bf(X86 *RECOMP_CTX c) {
    {   /* 005bc5bf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5c1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5c3 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5c5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc5c8 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc5ca MOV dword ptr [ESP + 0x2c],ESP */
    c->r[2] = rd32(0xadef50u);  /* 005bc5ce MOV EDX,dword ptr [0xadef50] */
    {   /* 005bc5d4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5d5 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc5dau);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc5d5u; recomp_jump(c, 0x5bc5dau); return;
}
__attribute__((noinline)) void fn_005bc5da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 005bc5da MOV EAX,dword ptr [ESI + 0x64] */
    {   /* 005bc5dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc5de MOV ECX,ESI */
    {   /* 005bc5e0 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc5e5u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc5e0u; recomp_jump(c, 0x5bc5e5u); return;
}
__attribute__((noinline)) void fn_005bc5e5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8b8u);  /* 005bc5e5 MOV EDX,dword ptr [0xade8b8] */
    {   /* 005bc5eb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5ec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5ed SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc5f0 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc5f2 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc5f6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc5f7 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc5fcu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc5f7u; recomp_jump(c, 0x5bc5fcu); return;
}
__attribute__((noinline)) void fn_005bc5fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc5fc MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc5ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc600 MOV ECX,ESI */
    {   /* 005bc602 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc607u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc602u; recomp_jump(c, 0x5bc607u); return;
}
__attribute__((noinline)) void fn_005bc607(X86 *RECOMP_CTX c) {
    {   /* 005bc607 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc609 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc60b PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc60d SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[0]));  /* 005bc610 MOV dword ptr [ESI + 0x68],EAX */
    c->r[2] = rd32(0xadf9a8u);  /* 005bc613 MOV EDX,dword ptr [0xadf9a8] */
    c->r[1] = c->r[4];  /* 005bc619 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc61b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc61f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc620 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc625u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc620u; recomp_jump(c, 0x5bc625u); return;
}
__attribute__((noinline)) void fn_005bc625(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 005bc625 MOV EAX,dword ptr [ESI + 0x68] */
    {   /* 005bc628 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc629 MOV ECX,ESI */
    {   /* 005bc62b CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc630u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc62bu; recomp_jump(c, 0x5bc630u); return;
}
__attribute__((noinline)) void fn_005bc630(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade760u);  /* 005bc630 MOV EDX,dword ptr [0xade760] */
    {   /* 005bc636 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc638 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc63a PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc63c SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc63f MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc641 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc645 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc646 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc64bu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc646u; recomp_jump(c, 0x5bc64bu); return;
}
__attribute__((noinline)) void fn_005bc64b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 005bc64b MOV EAX,dword ptr [ESI + 0x68] */
    {   /* 005bc64e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc64f MOV ECX,ESI */
    {   /* 005bc651 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc656u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc651u; recomp_jump(c, 0x5bc656u); return;
}
__attribute__((noinline)) void fn_005bc656(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf0b8u);  /* 005bc656 MOV EDX,dword ptr [0xadf0b8] */
    {   /* 005bc65c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc65e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc660 PUSH 0x11 */
        uint32_t v_ = 0x11u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc662 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc665 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc667 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc66b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc66c CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc671u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc66cu; recomp_jump(c, 0x5bc671u); return;
}
__attribute__((noinline)) void fn_005bc671(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 005bc671 MOV EAX,dword ptr [ESI + 0x68] */
    {   /* 005bc674 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc675 MOV ECX,ESI */
    {   /* 005bc677 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc67cu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc677u; recomp_jump(c, 0x5bc67cu); return;
}
__attribute__((noinline)) void fn_005bc67c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf788u);  /* 005bc67c MOV EDX,dword ptr [0xadf788] */
    {   /* 005bc682 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc684 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc686 PUSH 0x12 */
        uint32_t v_ = 0x12u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc688 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc68b MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc68d MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc691 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc692 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc697u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc692u; recomp_jump(c, 0x5bc697u); return;
}
__attribute__((noinline)) void fn_005bc697(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 005bc697 MOV EAX,dword ptr [ESI + 0x68] */
    {   /* 005bc69a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc69b MOV ECX,ESI */
    {   /* 005bc69d CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc6a2u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc69du; recomp_jump(c, 0x5bc6a2u); return;
}
__attribute__((noinline)) void fn_005bc6a2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf640u);  /* 005bc6a2 MOV EDX,dword ptr [0xadf640] */
    {   /* 005bc6a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6a9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6aa SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc6ad MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc6af MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc6b3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6b4 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc6b9u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc6b4u; recomp_jump(c, 0x5bc6b9u); return;
}
__attribute__((noinline)) void fn_005bc6b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc6b9 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc6bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc6bd MOV ECX,ESI */
    {   /* 005bc6bf CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc6c4u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc6bfu; recomp_jump(c, 0x5bc6c4u); return;
}
__attribute__((noinline)) void fn_005bc6c4(X86 *RECOMP_CTX c) {
    {   /* 005bc6c4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6c8 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6ca SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x6cu), (uint32_t)(c->r[0]));  /* 005bc6cd MOV dword ptr [ESI + 0x6c],EAX */
    c->r[2] = rd32(0xadf500u);  /* 005bc6d0 MOV EDX,dword ptr [0xadf500] */
    c->r[1] = c->r[4];  /* 005bc6d6 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc6d8 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc6dc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6dd CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc6e2u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc6ddu; recomp_jump(c, 0x5bc6e2u); return;
}
__attribute__((noinline)) void fn_005bc6e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 005bc6e2 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 005bc6e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc6e6 MOV ECX,ESI */
    {   /* 005bc6e8 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc6edu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc6e8u; recomp_jump(c, 0x5bc6edu); return;
}
__attribute__((noinline)) void fn_005bc6ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf270u);  /* 005bc6ed MOV EDX,dword ptr [0xadf270] */
    {   /* 005bc6f3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6f5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6f7 PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc6f9 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc6fc MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc6fe MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc702 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc703 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc708u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc703u; recomp_jump(c, 0x5bc708u); return;
}
__attribute__((noinline)) void fn_005bc708(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 005bc708 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 005bc70b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc70c MOV ECX,ESI */
    {   /* 005bc70e CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc713u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc70eu; recomp_jump(c, 0x5bc713u); return;
}
__attribute__((noinline)) void fn_005bc713(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadee48u);  /* 005bc713 MOV EDX,dword ptr [0xadee48] */
    {   /* 005bc719 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc71b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc71d PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc71f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc722 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc724 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc728 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc729 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc72eu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc729u; recomp_jump(c, 0x5bc72eu); return;
}
__attribute__((noinline)) void fn_005bc72e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 005bc72e MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 005bc731 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc732 MOV ECX,ESI */
    {   /* 005bc734 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc739u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc734u; recomp_jump(c, 0x5bc739u); return;
}
__attribute__((noinline)) void fn_005bc739(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf9d0u);  /* 005bc739 MOV EDX,dword ptr [0xadf9d0] */
    {   /* 005bc73f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc740 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc741 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc744 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc746 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc74a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc74b CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc750u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc74bu; recomp_jump(c, 0x5bc750u); return;
}
__attribute__((noinline)) void fn_005bc750(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc750 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc753 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc754 MOV ECX,ESI */
    {   /* 005bc756 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc75bu);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc756u; recomp_jump(c, 0x5bc75bu); return;
}
__attribute__((noinline)) void fn_005bc75b(X86 *RECOMP_CTX c) {
    {   /* 005bc75b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc75d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc75f PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc761 SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[0]));  /* 005bc764 MOV dword ptr [ESI + 0x70],EAX */
    c->r[2] = rd32(0xadf400u);  /* 005bc767 MOV EDX,dword ptr [0xadf400] */
    c->r[1] = c->r[4];  /* 005bc76d MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc76f MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc773 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc774 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc779u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc774u; recomp_jump(c, 0x5bc779u); return;
}
__attribute__((noinline)) void fn_005bc779(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 005bc779 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 005bc77c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc77d MOV ECX,ESI */
    {   /* 005bc77f CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc784u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc77fu; recomp_jump(c, 0x5bc784u); return;
}
__attribute__((noinline)) void fn_005bc784(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade9b8u);  /* 005bc784 MOV EDX,dword ptr [0xade9b8] */
    {   /* 005bc78a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc78c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc78e PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc790 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc793 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc795 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc799 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc79a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc79fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc79au; recomp_jump(c, 0x5bc79fu); return;
}
__attribute__((noinline)) void fn_005bc79f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 005bc79f MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 005bc7a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc7a3 MOV ECX,ESI */
    {   /* 005bc7a5 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc7aau);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc7a5u; recomp_jump(c, 0x5bc7aau); return;
}
__attribute__((noinline)) void fn_005bc7aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xaded98u);  /* 005bc7aa MOV EDX,dword ptr [0xaded98] */
    {   /* 005bc7b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7b4 PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7b6 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc7b9 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc7bb MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc7bf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7c0 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc7c5u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc7c0u; recomp_jump(c, 0x5bc7c5u); return;
}
__attribute__((noinline)) void fn_005bc7c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 005bc7c5 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 005bc7c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc7c9 MOV ECX,ESI */
    {   /* 005bc7cb CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc7d0u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc7cbu; recomp_jump(c, 0x5bc7d0u); return;
}
__attribute__((noinline)) void fn_005bc7d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeca0u);  /* 005bc7d0 MOV EDX,dword ptr [0xadeca0] */
    {   /* 005bc7d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7d8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7da PUSH 0x1e */
        uint32_t v_ = 0x1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7dc SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc7df MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc7e1 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc7e5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7e6 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc7ebu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc7e6u; recomp_jump(c, 0x5bc7ebu); return;
}
__attribute__((noinline)) void fn_005bc7eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 005bc7eb MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 005bc7ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc7ef MOV ECX,ESI */
    {   /* 005bc7f1 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc7f6u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc7f1u; recomp_jump(c, 0x5bc7f6u); return;
}
__attribute__((noinline)) void fn_005bc7f6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade818u);  /* 005bc7f6 MOV EDX,dword ptr [0xade818] */
    {   /* 005bc7fc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7fd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc7fe SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc801 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc803 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc807 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc808 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc80du);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc808u; recomp_jump(c, 0x5bc80du); return;
}
__attribute__((noinline)) void fn_005bc80d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc80d MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc810 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc811 MOV ECX,ESI */
    {   /* 005bc813 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc818u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc813u; recomp_jump(c, 0x5bc818u); return;
}
__attribute__((noinline)) void fn_005bc818(X86 *RECOMP_CTX c) {
    {   /* 005bc818 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc81a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc81c PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc81e SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[0]));  /* 005bc821 MOV dword ptr [ESI + 0x74],EAX */
    c->r[2] = rd32(0xadf508u);  /* 005bc824 MOV EDX,dword ptr [0xadf508] */
    c->r[1] = c->r[4];  /* 005bc82a MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc82c MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc830 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc831 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc836u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc831u; recomp_jump(c, 0x5bc836u); return;
}
__attribute__((noinline)) void fn_005bc836(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc836 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc839 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc83a MOV ECX,ESI */
    {   /* 005bc83c CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc841u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc83cu; recomp_jump(c, 0x5bc841u); return;
}
__attribute__((noinline)) void fn_005bc841(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf700u);  /* 005bc841 MOV EDX,dword ptr [0xadf700] */
    {   /* 005bc847 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc849 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc84b PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc84d SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc850 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc852 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc856 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc857 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc85cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc857u; recomp_jump(c, 0x5bc85cu); return;
}
__attribute__((noinline)) void fn_005bc85c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc85c MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc85f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc860 MOV ECX,ESI */
    {   /* 005bc862 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc867u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc862u; recomp_jump(c, 0x5bc867u); return;
}
__attribute__((noinline)) void fn_005bc867(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf9b8u);  /* 005bc867 MOV EDX,dword ptr [0xadf9b8] */
    {   /* 005bc86d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc86f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc871 PUSH 0x21 */
        uint32_t v_ = 0x21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc873 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc876 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc878 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc87c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc87d CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc882u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc87du; recomp_jump(c, 0x5bc882u); return;
}
__attribute__((noinline)) void fn_005bc882(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc882 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc885 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc886 MOV ECX,ESI */
    {   /* 005bc888 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc88du);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc888u; recomp_jump(c, 0x5bc88du); return;
}
__attribute__((noinline)) void fn_005bc88d(X86 *RECOMP_CTX c) {
    {   /* 005bc88d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc88f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(0xadf8f8u);  /* 005bc891 MOV EDX,dword ptr [0xadf8f8] */
    {   /* 005bc897 PUSH 0x22 */
        uint32_t v_ = 0x22u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc899 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc89c MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc89e MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc8a2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc8a3 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc8a8u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc8a3u; recomp_jump(c, 0x5bc8a8u); return;
}
__attribute__((noinline)) void fn_005bc8a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc8a8 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc8ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc8ac MOV ECX,ESI */
    {   /* 005bc8ae CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc8b3u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc8aeu; recomp_jump(c, 0x5bc8b3u); return;
}
__attribute__((noinline)) void fn_005bc8b3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadee10u);  /* 005bc8b3 MOV EDX,dword ptr [0xadee10] */
    {   /* 005bc8b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc8bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc8bd PUSH 0x23 */
        uint32_t v_ = 0x23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc8bf SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc8c2 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc8c4 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc8c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc8c9 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc8ceu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc8c9u; recomp_jump(c, 0x5bc8ceu); return;
}
__attribute__((noinline)) void fn_005bc8ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc8ce MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc8d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc8d2 MOV ECX,ESI */
    {   /* 005bc8d4 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc8d9u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc8d4u; recomp_jump(c, 0x5bc8d9u); return;
}
__attribute__((noinline)) void fn_005bc8d9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf1c0u);  /* 005bc8d9 MOV EDX,dword ptr [0xadf1c0] */
    {   /* 005bc8df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc8e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc8e3 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc8e5 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc8e8 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc8ea MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc8ee PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc8ef CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc8f4u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc8efu; recomp_jump(c, 0x5bc8f4u); return;
}
__attribute__((noinline)) void fn_005bc8f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc8f4 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc8f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc8f8 MOV ECX,ESI */
    {   /* 005bc8fa CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc8ffu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc8fau; recomp_jump(c, 0x5bc8ffu); return;
}
__attribute__((noinline)) void fn_005bc8ff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf350u);  /* 005bc8ff MOV EDX,dword ptr [0xadf350] */
    {   /* 005bc905 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc907 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc909 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc90b SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc90e MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc910 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc914 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc915 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc91au);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc915u; recomp_jump(c, 0x5bc91au); return;
}
__attribute__((noinline)) void fn_005bc91a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc91a MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc91d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc91e MOV ECX,ESI */
    {   /* 005bc920 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc925u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc920u; recomp_jump(c, 0x5bc925u); return;
}
__attribute__((noinline)) void fn_005bc925(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadefd0u);  /* 005bc925 MOV EDX,dword ptr [0xadefd0] */
    {   /* 005bc92b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc92d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc92f PUSH 0x26 */
        uint32_t v_ = 0x26u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc931 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc934 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc936 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc93a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc93b CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc940u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc93bu; recomp_jump(c, 0x5bc940u); return;
}
__attribute__((noinline)) void fn_005bc940(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc940 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc943 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc944 MOV ECX,ESI */
    {   /* 005bc946 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc94bu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc946u; recomp_jump(c, 0x5bc94bu); return;
}
__attribute__((noinline)) void fn_005bc94b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade9c0u);  /* 005bc94b MOV EDX,dword ptr [0xade9c0] */
    {   /* 005bc951 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc953 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc955 PUSH 0x27 */
        uint32_t v_ = 0x27u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc957 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc95a MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc95c MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc960 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc961 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc966u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc961u; recomp_jump(c, 0x5bc966u); return;
}
__attribute__((noinline)) void fn_005bc966(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc966 MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc969 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc96a MOV ECX,ESI */
    {   /* 005bc96c CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc971u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc96cu; recomp_jump(c, 0x5bc971u); return;
}
__attribute__((noinline)) void fn_005bc971(X86 *RECOMP_CTX c) {
    {   /* 005bc971 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc973 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc975 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc977 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc97a MOV ECX,ESP */
    c->r[2] = rd32(0xadf418u);  /* 005bc97c MOV EDX,dword ptr [0xadf418] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc982 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc986 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc987 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc98cu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc987u; recomp_jump(c, 0x5bc98cu); return;
}
__attribute__((noinline)) void fn_005bc98c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 005bc98c MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 005bc98f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc990 MOV ECX,ESI */
    {   /* 005bc992 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc997u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc992u; recomp_jump(c, 0x5bc997u); return;
}
__attribute__((noinline)) void fn_005bc997(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf158u);  /* 005bc997 MOV EDX,dword ptr [0xadf158] */
    {   /* 005bc99d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc99e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc99f SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc9a2 MOV ECX,ESP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[4]));  /* 005bc9a4 MOV dword ptr [ESP + 0x28],ESP */
    {   /* 005bc9a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc9a9 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc9aeu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc9a9u; recomp_jump(c, 0x5bc9aeu); return;
}
__attribute__((noinline)) void fn_005bc9ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 005bc9ae MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 005bc9b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc9b2 MOV ECX,ESI */
    {   /* 005bc9b4 CALL 0x5b49d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc9b9u);
        recomp_call(c, 0x5b49d0u);
    }
    c->eip = 0x5bc9b4u; recomp_jump(c, 0x5bc9b9u); return;
}
__attribute__((noinline)) void fn_005bc9b9(X86 *RECOMP_CTX c) {
    {   /* 005bc9b9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc9bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc9bd PUSH 0x29 */
        uint32_t v_ = 0x29u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc9bf SUB ESP,0x8 */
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
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 005bc9c2 MOV dword ptr [ESI + 0x78],EAX */
    c->r[2] = rd32(0xaded68u);  /* 005bc9c5 MOV EDX,dword ptr [0xaded68] */
    c->r[1] = c->r[4];  /* 005bc9cb MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc9cd MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc9d1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc9d2 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc9d7u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc9d2u; recomp_jump(c, 0x5bc9d7u); return;
}
__attribute__((noinline)) void fn_005bc9d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bc9d7 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bc9da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bc9db MOV ECX,ESI */
    {   /* 005bc9dd CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc9e2u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bc9ddu; recomp_jump(c, 0x5bc9e2u); return;
}
__attribute__((noinline)) void fn_005bc9e2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeb30u);  /* 005bc9e2 MOV EDX,dword ptr [0xadeb30] */
    {   /* 005bc9e8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc9ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc9ec PUSH 0x2a */
        uint32_t v_ = 0x2au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc9ee SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bc9f1 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bc9f3 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bc9f7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bc9f8 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bc9fdu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bc9f8u; recomp_jump(c, 0x5bc9fdu); return;
}
__attribute__((noinline)) void fn_005bc9fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bc9fd MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bca00 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bca01 MOV ECX,ESI */
    {   /* 005bca03 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bca08u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bca03u; recomp_jump(c, 0x5bca08u); return;
}
__attribute__((noinline)) void fn_005bca08(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadee28u);  /* 005bca08 MOV EDX,dword ptr [0xadee28] */
    {   /* 005bca0e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca12 PUSH 0x2b */
        uint32_t v_ = 0x2bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca14 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bca17 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bca19 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bca1d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca1e CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bca23u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bca1eu; recomp_jump(c, 0x5bca23u); return;
}
__attribute__((noinline)) void fn_005bca23(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bca23 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bca26 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bca27 MOV ECX,ESI */
    {   /* 005bca29 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bca2eu);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bca29u; recomp_jump(c, 0x5bca2eu); return;
}
__attribute__((noinline)) void fn_005bca2e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade8e8u);  /* 005bca2e MOV EDX,dword ptr [0xade8e8] */
    {   /* 005bca34 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca38 PUSH 0x2c */
        uint32_t v_ = 0x2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca3a SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bca3d MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bca3f MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bca43 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca44 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bca49u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bca44u; recomp_jump(c, 0x5bca49u); return;
}
__attribute__((noinline)) void fn_005bca49(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bca49 MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bca4c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bca4d MOV ECX,ESI */
    {   /* 005bca4f CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bca54u);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bca4fu; recomp_jump(c, 0x5bca54u); return;
}
__attribute__((noinline)) void fn_005bca54(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf328u);  /* 005bca54 MOV EDX,dword ptr [0xadf328] */
    {   /* 005bca5a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca5c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca5e PUSH 0x2d */
        uint32_t v_ = 0x2du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca60 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bca63 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bca65 MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bca69 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca6a CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bca6fu);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bca6au; recomp_jump(c, 0x5bca6fu); return;
}
__attribute__((noinline)) void fn_005bca6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x78u));  /* 005bca6f MOV EAX,dword ptr [ESI + 0x78] */
    {   /* 005bca72 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005bca73 MOV ECX,ESI */
    {   /* 005bca75 CALL 0x5ba980 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bca7au);
        recomp_call(c, 0x5ba980u);
    }
    c->eip = 0x5bca75u; recomp_jump(c, 0x5bca7au); return;
}
__attribute__((noinline)) void fn_005bca7a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadeba0u);  /* 005bca7a MOV EDX,dword ptr [0xadeba0] */
    {   /* 005bca80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca82 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca84 PUSH 0x2e */
        uint32_t v_ = 0x2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca86 SUB ESP,0x8 */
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
    c->r[1] = c->r[4];  /* 005bca89 MOV ECX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 005bca8b MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 005bca8f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005bca90 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5bca95u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x5bca90u; recomp_jump(c, 0x5bca95u); return;
}
bool unit_005b8fe9(X86* c, uint32_t va) {
    switch (va) {
    case 0x5b8fe9: fn_005b8fe9(c); return true;
    case 0x5b9011: fn_005b9011(c); return true;
    case 0x5b9038: fn_005b9038(c); return true;
    case 0x5b9047: fn_005b9047(c); return true;
    case 0x5b904e: fn_005b904e(c); return true;
    case 0x5b9055: fn_005b9055(c); return true;
    case 0x5b905c: fn_005b905c(c); return true;
    case 0x5b9070: fn_005b9070(c); return true;
    case 0x5b9096: fn_005b9096(c); return true;
    case 0x5b90a3: fn_005b90a3(c); return true;
    case 0x5b90b6: fn_005b90b6(c); return true;
    case 0x5b90bc: fn_005b90bc(c); return true;
    case 0x5b90c9: fn_005b90c9(c); return true;
    case 0x5b90d7: fn_005b90d7(c); return true;
    case 0x5b90e3: fn_005b90e3(c); return true;
    case 0x5b90ea: fn_005b90ea(c); return true;
    case 0x5b9102: fn_005b9102(c); return true;
    case 0x5b9115: fn_005b9115(c); return true;
    case 0x5b9121: fn_005b9121(c); return true;
    case 0x5b9152: fn_005b9152(c); return true;
    case 0x5b9179: fn_005b9179(c); return true;
    case 0x5b9187: fn_005b9187(c); return true;
    case 0x5b91a4: fn_005b91a4(c); return true;
    case 0x5b91b5: fn_005b91b5(c); return true;
    case 0x5b91c2: fn_005b91c2(c); return true;
    case 0x5b91cf: fn_005b91cf(c); return true;
    case 0x5b91dd: fn_005b91dd(c); return true;
    case 0x5b9212: fn_005b9212(c); return true;
    case 0x5b9239: fn_005b9239(c); return true;
    case 0x5b9247: fn_005b9247(c); return true;
    case 0x5b9264: fn_005b9264(c); return true;
    case 0x5b9275: fn_005b9275(c); return true;
    case 0x5b9282: fn_005b9282(c); return true;
    case 0x5b92a0: fn_005b92a0(c); return true;
    case 0x5b92c0: fn_005b92c0(c); return true;
    case 0x5b92ca: fn_005b92ca(c); return true;
    case 0x5b92d1: fn_005b92d1(c); return true;
    case 0x5b92e6: fn_005b92e6(c); return true;
    case 0x5b92ec: fn_005b92ec(c); return true;
    case 0x5b92f3: fn_005b92f3(c); return true;
    case 0x5b92f8: fn_005b92f8(c); return true;
    case 0x5b92fc: fn_005b92fc(c); return true;
    case 0x5b9301: fn_005b9301(c); return true;
    case 0x5b9308: fn_005b9308(c); return true;
    case 0x5b9310: fn_005b9310(c); return true;
    case 0x5b933c: fn_005b933c(c); return true;
    case 0x5b9368: fn_005b9368(c); return true;
    case 0x5b936d: fn_005b936d(c); return true;
    case 0x5b9375: fn_005b9375(c); return true;
    case 0x5b9377: fn_005b9377(c); return true;
    case 0x5b937b: fn_005b937b(c); return true;
    case 0x5b937c: fn_005b937c(c); return true;
    case 0x5b9383: fn_005b9383(c); return true;
    case 0x5b93a2: fn_005b93a2(c); return true;
    case 0x5b93a7: fn_005b93a7(c); return true;
    case 0x5b93cd: fn_005b93cd(c); return true;
    case 0x5b93db: fn_005b93db(c); return true;
    case 0x5b93e2: fn_005b93e2(c); return true;
    case 0x5b93e7: fn_005b93e7(c); return true;
    case 0x5b9411: fn_005b9411(c); return true;
    case 0x5b941f: fn_005b941f(c); return true;
    case 0x5b9424: fn_005b9424(c); return true;
    case 0x5b9430: fn_005b9430(c); return true;
    case 0x5b9434: fn_005b9434(c); return true;
    case 0x5b9442: fn_005b9442(c); return true;
    case 0x5b9452: fn_005b9452(c); return true;
    case 0x5b945b: fn_005b945b(c); return true;
    case 0x5b9463: fn_005b9463(c); return true;
    case 0x5b946b: fn_005b946b(c); return true;
    case 0x5b9476: fn_005b9476(c); return true;
    case 0x5b947b: fn_005b947b(c); return true;
    case 0x5b94a0: fn_005b94a0(c); return true;
    case 0x5b94ca: fn_005b94ca(c); return true;
    case 0x5b94d8: fn_005b94d8(c); return true;
    case 0x5b94df: fn_005b94df(c); return true;
    case 0x5b94ea: fn_005b94ea(c); return true;
    case 0x5b94fa: fn_005b94fa(c); return true;
    case 0x5b9501: fn_005b9501(c); return true;
    case 0x5b9506: fn_005b9506(c); return true;
    case 0x5b952b: fn_005b952b(c); return true;
    case 0x5b9555: fn_005b9555(c); return true;
    case 0x5b9563: fn_005b9563(c); return true;
    case 0x5b956a: fn_005b956a(c); return true;
    case 0x5b9570: fn_005b9570(c); return true;
    case 0x5b9579: fn_005b9579(c); return true;
    case 0x5b9581: fn_005b9581(c); return true;
    case 0x5b9582: fn_005b9582(c); return true;
    case 0x5b9591: fn_005b9591(c); return true;
    case 0x5b9596: fn_005b9596(c); return true;
    case 0x5b95aa: fn_005b95aa(c); return true;
    case 0x5b95b0: fn_005b95b0(c); return true;
    case 0x5b95b6: fn_005b95b6(c); return true;
    case 0x5b95bd: fn_005b95bd(c); return true;
    case 0x5b95c2: fn_005b95c2(c); return true;
    case 0x5b95cd: fn_005b95cd(c); return true;
    case 0x5b95d4: fn_005b95d4(c); return true;
    case 0x5b95d8: fn_005b95d8(c); return true;
    case 0x5b95e3: fn_005b95e3(c); return true;
    case 0x5b95e5: fn_005b95e5(c); return true;
    case 0x5b95ec: fn_005b95ec(c); return true;
    case 0x5b95f1: fn_005b95f1(c); return true;
    case 0x5b9616: fn_005b9616(c); return true;
    case 0x5b9640: fn_005b9640(c); return true;
    case 0x5b964e: fn_005b964e(c); return true;
    case 0x5b9655: fn_005b9655(c); return true;
    case 0x5b9659: fn_005b9659(c); return true;
    case 0x5b9678: fn_005b9678(c); return true;
    case 0x5b96a2: fn_005b96a2(c); return true;
    case 0x5b96b0: fn_005b96b0(c); return true;
    case 0x5b96bd: fn_005b96bd(c); return true;
    case 0x5b96dc: fn_005b96dc(c); return true;
    case 0x5b9706: fn_005b9706(c); return true;
    case 0x5b9714: fn_005b9714(c); return true;
    case 0x5b972d: fn_005b972d(c); return true;
    case 0x5b9751: fn_005b9751(c); return true;
    case 0x5b977b: fn_005b977b(c); return true;
    case 0x5b9789: fn_005b9789(c); return true;
    case 0x5b979a: fn_005b979a(c); return true;
    case 0x5b97ab: fn_005b97ab(c); return true;
    case 0x5b97ca: fn_005b97ca(c); return true;
    case 0x5b97f4: fn_005b97f4(c); return true;
    case 0x5b9802: fn_005b9802(c); return true;
    case 0x5b981a: fn_005b981a(c); return true;
    case 0x5b982c: fn_005b982c(c); return true;
    case 0x5b983d: fn_005b983d(c); return true;
    case 0x5b984a: fn_005b984a(c); return true;
    case 0x5b9862: fn_005b9862(c); return true;
    case 0x5b9870: fn_005b9870(c); return true;
    case 0x5b9880: fn_005b9880(c); return true;
    case 0x5b9887: fn_005b9887(c); return true;
    case 0x5b988c: fn_005b988c(c); return true;
    case 0x5b98b1: fn_005b98b1(c); return true;
    case 0x5b98db: fn_005b98db(c); return true;
    case 0x5b98e9: fn_005b98e9(c); return true;
    case 0x5b98f0: fn_005b98f0(c); return true;
    case 0x5b98f7: fn_005b98f7(c); return true;
    case 0x5b98fc: fn_005b98fc(c); return true;
    case 0x5b9921: fn_005b9921(c); return true;
    case 0x5b994b: fn_005b994b(c); return true;
    case 0x5b9959: fn_005b9959(c); return true;
    case 0x5b9960: fn_005b9960(c); return true;
    case 0x5b997f: fn_005b997f(c); return true;
    case 0x5b9983: fn_005b9983(c); return true;
    case 0x5b9991: fn_005b9991(c); return true;
    case 0x5b99b6: fn_005b99b6(c); return true;
    case 0x5b99c3: fn_005b99c3(c); return true;
    case 0x5b99ec: fn_005b99ec(c); return true;
    case 0x5b99f7: fn_005b99f7(c); return true;
    case 0x5b9a16: fn_005b9a16(c); return true;
    case 0x5b9a24: fn_005b9a24(c); return true;
    case 0x5b9a2b: fn_005b9a2b(c); return true;
    case 0x5b9a33: fn_005b9a33(c); return true;
    case 0x5b9a39: fn_005b9a39(c); return true;
    case 0x5b9a3d: fn_005b9a3d(c); return true;
    case 0x5b9a4c: fn_005b9a4c(c); return true;
    case 0x5b9a6b: fn_005b9a6b(c); return true;
    case 0x5b9a95: fn_005b9a95(c); return true;
    case 0x5b9aa3: fn_005b9aa3(c); return true;
    case 0x5b9ab0: fn_005b9ab0(c); return true;
    case 0x5b9acf: fn_005b9acf(c); return true;
    case 0x5b9af9: fn_005b9af9(c); return true;
    case 0x5b9b07: fn_005b9b07(c); return true;
    case 0x5b9b24: fn_005b9b24(c); return true;
    case 0x5b9b48: fn_005b9b48(c); return true;
    case 0x5b9b72: fn_005b9b72(c); return true;
    case 0x5b9b80: fn_005b9b80(c); return true;
    case 0x5b9b91: fn_005b9b91(c); return true;
    case 0x5b9ba2: fn_005b9ba2(c); return true;
    case 0x5b9bc1: fn_005b9bc1(c); return true;
    case 0x5b9beb: fn_005b9beb(c); return true;
    case 0x5b9bf9: fn_005b9bf9(c); return true;
    case 0x5b9c11: fn_005b9c11(c); return true;
    case 0x5b9c23: fn_005b9c23(c); return true;
    case 0x5b9c34: fn_005b9c34(c); return true;
    case 0x5b9c41: fn_005b9c41(c); return true;
    case 0x5b9c60: fn_005b9c60(c); return true;
    case 0x5b9c65: fn_005b9c65(c); return true;
    case 0x5b9c6d: fn_005b9c6d(c); return true;
    case 0x5b9c71: fn_005b9c71(c); return true;
    case 0x5b9c7b: fn_005b9c7b(c); return true;
    case 0x5b9c8b: fn_005b9c8b(c); return true;
    case 0x5b9c92: fn_005b9c92(c); return true;
    case 0x5b9c9a: fn_005b9c9a(c); return true;
    case 0x5b9ca6: fn_005b9ca6(c); return true;
    case 0x5b9cae: fn_005b9cae(c); return true;
    case 0x5b9cb8: fn_005b9cb8(c); return true;
    case 0x5b9cbf: fn_005b9cbf(c); return true;
    case 0x5b9cc4: fn_005b9cc4(c); return true;
    case 0x5b9cde: fn_005b9cde(c); return true;
    case 0x5b9cfe: fn_005b9cfe(c); return true;
    case 0x5b9d0c: fn_005b9d0c(c); return true;
    case 0x5b9d13: fn_005b9d13(c); return true;
    case 0x5b9d1a: fn_005b9d1a(c); return true;
    case 0x5b9d1f: fn_005b9d1f(c); return true;
    case 0x5b9d39: fn_005b9d39(c); return true;
    case 0x5b9d59: fn_005b9d59(c); return true;
    case 0x5b9d67: fn_005b9d67(c); return true;
    case 0x5b9d6e: fn_005b9d6e(c); return true;
    case 0x5b9d79: fn_005b9d79(c); return true;
    case 0x5b9d89: fn_005b9d89(c); return true;
    case 0x5b9d90: fn_005b9d90(c); return true;
    case 0x5b9d95: fn_005b9d95(c); return true;
    case 0x5b9dba: fn_005b9dba(c); return true;
    case 0x5b9de4: fn_005b9de4(c); return true;
    case 0x5b9df2: fn_005b9df2(c); return true;
    case 0x5b9df9: fn_005b9df9(c); return true;
    case 0x5b9e00: fn_005b9e00(c); return true;
    case 0x5b9e05: fn_005b9e05(c); return true;
    case 0x5b9e2a: fn_005b9e2a(c); return true;
    case 0x5b9e54: fn_005b9e54(c); return true;
    case 0x5b9e62: fn_005b9e62(c); return true;
    case 0x5b9e69: fn_005b9e69(c); return true;
    case 0x5b9e73: fn_005b9e73(c); return true;
    case 0x5b9e7a: fn_005b9e7a(c); return true;
    case 0x5b9e7e: fn_005b9e7e(c); return true;
    case 0x5b9e8a: fn_005b9e8a(c); return true;
    case 0x5b9e8e: fn_005b9e8e(c); return true;
    case 0x5b9e92: fn_005b9e92(c); return true;
    case 0x5b9e96: fn_005b9e96(c); return true;
    case 0x5b9ea5: fn_005b9ea5(c); return true;
    case 0x5b9ea7: fn_005b9ea7(c); return true;
    case 0x5b9ed1: fn_005b9ed1(c); return true;
    case 0x5b9efb: fn_005b9efb(c); return true;
    case 0x5b9f09: fn_005b9f09(c); return true;
    case 0x5b9f10: fn_005b9f10(c); return true;
    case 0x5b9f2f: fn_005b9f2f(c); return true;
    case 0x5b9f59: fn_005b9f59(c); return true;
    case 0x5b9f67: fn_005b9f67(c); return true;
    case 0x5b9f74: fn_005b9f74(c); return true;
    case 0x5b9f93: fn_005b9f93(c); return true;
    case 0x5b9fbd: fn_005b9fbd(c); return true;
    case 0x5b9fcb: fn_005b9fcb(c); return true;
    case 0x5b9fe8: fn_005b9fe8(c); return true;
    case 0x5ba00c: fn_005ba00c(c); return true;
    case 0x5ba036: fn_005ba036(c); return true;
    case 0x5ba044: fn_005ba044(c); return true;
    case 0x5ba055: fn_005ba055(c); return true;
    case 0x5ba066: fn_005ba066(c); return true;
    case 0x5ba085: fn_005ba085(c); return true;
    case 0x5ba0af: fn_005ba0af(c); return true;
    case 0x5ba0bd: fn_005ba0bd(c); return true;
    case 0x5ba0d5: fn_005ba0d5(c); return true;
    case 0x5ba0e7: fn_005ba0e7(c); return true;
    case 0x5ba0f8: fn_005ba0f8(c); return true;
    case 0x5ba105: fn_005ba105(c); return true;
    case 0x5ba124: fn_005ba124(c); return true;
    case 0x5ba14e: fn_005ba14e(c); return true;
    case 0x5ba15c: fn_005ba15c(c); return true;
    case 0x5ba169: fn_005ba169(c); return true;
    case 0x5ba188: fn_005ba188(c); return true;
    case 0x5ba1b2: fn_005ba1b2(c); return true;
    case 0x5ba1c0: fn_005ba1c0(c); return true;
    case 0x5ba1d1: fn_005ba1d1(c); return true;
    case 0x5ba1f5: fn_005ba1f5(c); return true;
    case 0x5ba21f: fn_005ba21f(c); return true;
    case 0x5ba22d: fn_005ba22d(c); return true;
    case 0x5ba234: fn_005ba234(c); return true;
    case 0x5ba239: fn_005ba239(c); return true;
    case 0x5ba258: fn_005ba258(c); return true;
    case 0x5ba260: fn_005ba260(c); return true;
    case 0x5ba267: fn_005ba267(c); return true;
    case 0x5ba29f: fn_005ba29f(c); return true;
    case 0x5ba2c9: fn_005ba2c9(c); return true;
    case 0x5ba2d7: fn_005ba2d7(c); return true;
    case 0x5ba2ea: fn_005ba2ea(c); return true;
    case 0x5ba2fb: fn_005ba2fb(c); return true;
    case 0x5ba308: fn_005ba308(c); return true;
    case 0x5ba340: fn_005ba340(c); return true;
    case 0x5ba36a: fn_005ba36a(c); return true;
    case 0x5ba378: fn_005ba378(c); return true;
    case 0x5ba38b: fn_005ba38b(c); return true;
    case 0x5ba39c: fn_005ba39c(c); return true;
    case 0x5ba3a9: fn_005ba3a9(c); return true;
    case 0x5ba3e1: fn_005ba3e1(c); return true;
    case 0x5ba40b: fn_005ba40b(c); return true;
    case 0x5ba419: fn_005ba419(c); return true;
    case 0x5ba42c: fn_005ba42c(c); return true;
    case 0x5ba43d: fn_005ba43d(c); return true;
    case 0x5ba44a: fn_005ba44a(c); return true;
    case 0x5ba479: fn_005ba479(c); return true;
    case 0x5ba4a3: fn_005ba4a3(c); return true;
    case 0x5ba4b1: fn_005ba4b1(c); return true;
    case 0x5ba4ce: fn_005ba4ce(c); return true;
    case 0x5ba4df: fn_005ba4df(c); return true;
    case 0x5ba4ec: fn_005ba4ec(c); return true;
    case 0x5ba4f7: fn_005ba4f7(c); return true;
    case 0x5ba50b: fn_005ba50b(c); return true;
    case 0x5ba514: fn_005ba514(c); return true;
    case 0x5ba519: fn_005ba519(c); return true;
    case 0x5ba53e: fn_005ba53e(c); return true;
    case 0x5ba568: fn_005ba568(c); return true;
    case 0x5ba576: fn_005ba576(c); return true;
    case 0x5ba57d: fn_005ba57d(c); return true;
    case 0x5ba59c: fn_005ba59c(c); return true;
    case 0x5ba5c6: fn_005ba5c6(c); return true;
    case 0x5ba5d4: fn_005ba5d4(c); return true;
    case 0x5ba5e1: fn_005ba5e1(c); return true;
    case 0x5ba600: fn_005ba600(c); return true;
    case 0x5ba62a: fn_005ba62a(c); return true;
    case 0x5ba638: fn_005ba638(c); return true;
    case 0x5ba649: fn_005ba649(c); return true;
    case 0x5ba66d: fn_005ba66d(c); return true;
    case 0x5ba697: fn_005ba697(c); return true;
    case 0x5ba6a5: fn_005ba6a5(c); return true;
    case 0x5ba6ac: fn_005ba6ac(c); return true;
    case 0x5ba6bb: fn_005ba6bb(c); return true;
    case 0x5ba6c2: fn_005ba6c2(c); return true;
    case 0x5ba6c4: fn_005ba6c4(c); return true;
    case 0x5ba6d3: fn_005ba6d3(c); return true;
    case 0x5ba6f2: fn_005ba6f2(c); return true;
    case 0x5ba71c: fn_005ba71c(c); return true;
    case 0x5ba72a: fn_005ba72a(c); return true;
    case 0x5ba74b: fn_005ba74b(c); return true;
    case 0x5ba75d: fn_005ba75d(c); return true;
    case 0x5ba76e: fn_005ba76e(c); return true;
    case 0x5ba77b: fn_005ba77b(c); return true;
    case 0x5ba793: fn_005ba793(c); return true;
    case 0x5ba7b4: fn_005ba7b4(c); return true;
    case 0x5ba7c1: fn_005ba7c1(c); return true;
    case 0x5ba7cd: fn_005ba7cd(c); return true;
    case 0x5ba7fe: fn_005ba7fe(c); return true;
    case 0x5ba825: fn_005ba825(c); return true;
    case 0x5ba834: fn_005ba834(c); return true;
    case 0x5ba851: fn_005ba851(c); return true;
    case 0x5ba862: fn_005ba862(c); return true;
    case 0x5ba86f: fn_005ba86f(c); return true;
    case 0x5ba878: fn_005ba878(c); return true;
    case 0x5ba884: fn_005ba884(c); return true;
    case 0x5ba88c: fn_005ba88c(c); return true;
    case 0x5ba899: fn_005ba899(c); return true;
    case 0x5ba8ce: fn_005ba8ce(c); return true;
    case 0x5ba8f5: fn_005ba8f5(c); return true;
    case 0x5ba904: fn_005ba904(c); return true;
    case 0x5ba921: fn_005ba921(c); return true;
    case 0x5ba932: fn_005ba932(c); return true;
    case 0x5ba93f: fn_005ba93f(c); return true;
    case 0x5ba959: fn_005ba959(c); return true;
    case 0x5ba980: fn_005ba980(c); return true;
    case 0x5ba9ca: fn_005ba9ca(c); return true;
    case 0x5ba9f3: fn_005ba9f3(c); return true;
    case 0x5baa13: fn_005baa13(c); return true;
    case 0x5baa26: fn_005baa26(c); return true;
    case 0x5baa35: fn_005baa35(c); return true;
    case 0x5baa48: fn_005baa48(c); return true;
    case 0x5baa56: fn_005baa56(c); return true;
    case 0x5baa6c: fn_005baa6c(c); return true;
    case 0x5baa79: fn_005baa79(c); return true;
    case 0x5baa8a: fn_005baa8a(c); return true;
    case 0x5baa9b: fn_005baa9b(c); return true;
    case 0x5baaa8: fn_005baaa8(c); return true;
    case 0x5baab5: fn_005baab5(c); return true;
    case 0x5baac9: fn_005baac9(c); return true;
    case 0x5baae6: fn_005baae6(c); return true;
    case 0x5baafa: fn_005baafa(c); return true;
    case 0x5bab13: fn_005bab13(c); return true;
    case 0x5bab1b: fn_005bab1b(c); return true;
    case 0x5bab30: fn_005bab30(c); return true;
    case 0x5bab41: fn_005bab41(c); return true;
    case 0x5bab4e: fn_005bab4e(c); return true;
    case 0x5bab5b: fn_005bab5b(c); return true;
    case 0x5bab6c: fn_005bab6c(c); return true;
    case 0x5bab72: fn_005bab72(c); return true;
    case 0x5bab83: fn_005bab83(c); return true;
    case 0x5bab8d: fn_005bab8d(c); return true;
    case 0x5bab97: fn_005bab97(c); return true;
    case 0x5babc0: fn_005babc0(c); return true;
    case 0x5bac04: fn_005bac04(c); return true;
    case 0x5bac0b: fn_005bac0b(c); return true;
    case 0x5bac1f: fn_005bac1f(c); return true;
    case 0x5bac2e: fn_005bac2e(c); return true;
    case 0x5bac3e: fn_005bac3e(c); return true;
    case 0x5bac4d: fn_005bac4d(c); return true;
    case 0x5bac5d: fn_005bac5d(c); return true;
    case 0x5bac65: fn_005bac65(c); return true;
    case 0x5bac6f: fn_005bac6f(c); return true;
    case 0x5bac81: fn_005bac81(c); return true;
    case 0x5bac92: fn_005bac92(c); return true;
    case 0x5bac9c: fn_005bac9c(c); return true;
    case 0x5baca2: fn_005baca2(c); return true;
    case 0x5bacc0: fn_005bacc0(c); return true;
    case 0x5bacec: fn_005bacec(c); return true;
    case 0x5bad14: fn_005bad14(c); return true;
    case 0x5bad37: fn_005bad37(c); return true;
    case 0x5bad46: fn_005bad46(c); return true;
    case 0x5bad4d: fn_005bad4d(c); return true;
    case 0x5bad66: fn_005bad66(c); return true;
    case 0x5bad79: fn_005bad79(c); return true;
    case 0x5bad81: fn_005bad81(c); return true;
    case 0x5bad88: fn_005bad88(c); return true;
    case 0x5bad93: fn_005bad93(c); return true;
    case 0x5bad9e: fn_005bad9e(c); return true;
    case 0x5bada2: fn_005bada2(c); return true;
    case 0x5badc7: fn_005badc7(c); return true;
    case 0x5badeb: fn_005badeb(c); return true;
    case 0x5badf6: fn_005badf6(c); return true;
    case 0x5badfd: fn_005badfd(c); return true;
    case 0x5bae07: fn_005bae07(c); return true;
    case 0x5bae31: fn_005bae31(c); return true;
    case 0x5bae55: fn_005bae55(c); return true;
    case 0x5bae60: fn_005bae60(c); return true;
    case 0x5bae67: fn_005bae67(c); return true;
    case 0x5bae70: fn_005bae70(c); return true;
    case 0x5bae7a: fn_005bae7a(c); return true;
    case 0x5bae81: fn_005bae81(c); return true;
    case 0x5bae87: fn_005bae87(c); return true;
    case 0x5bae8f: fn_005bae8f(c); return true;
    case 0x5bae97: fn_005bae97(c); return true;
    case 0x5baea1: fn_005baea1(c); return true;
    case 0x5baec0: fn_005baec0(c); return true;
    case 0x5baeec: fn_005baeec(c); return true;
    case 0x5baf16: fn_005baf16(c); return true;
    case 0x5baf39: fn_005baf39(c); return true;
    case 0x5baf47: fn_005baf47(c); return true;
    case 0x5baf4e: fn_005baf4e(c); return true;
    case 0x5baf53: fn_005baf53(c); return true;
    case 0x5baf6a: fn_005baf6a(c); return true;
    case 0x5baf70: fn_005baf70(c); return true;
    case 0x5baf78: fn_005baf78(c); return true;
    case 0x5baf7c: fn_005baf7c(c); return true;
    case 0x5baf82: fn_005baf82(c); return true;
    case 0x5baf88: fn_005baf88(c); return true;
    case 0x5baf89: fn_005baf89(c); return true;
    case 0x5baf8d: fn_005baf8d(c); return true;
    case 0x5baf90: fn_005baf90(c); return true;
    case 0x5baf94: fn_005baf94(c); return true;
    case 0x5bafbf: fn_005bafbf(c); return true;
    case 0x5bafe6: fn_005bafe6(c); return true;
    case 0x5baff1: fn_005baff1(c); return true;
    case 0x5baff8: fn_005baff8(c); return true;
    case 0x5bb021: fn_005bb021(c); return true;
    case 0x5bb029: fn_005bb029(c); return true;
    case 0x5bb048: fn_005bb048(c); return true;
    case 0x5bb053: fn_005bb053(c); return true;
    case 0x5bb05a: fn_005bb05a(c); return true;
    case 0x5bb062: fn_005bb062(c); return true;
    case 0x5bb069: fn_005bb069(c); return true;
    case 0x5bb070: fn_005bb070(c); return true;
    case 0x5bb083: fn_005bb083(c); return true;
    case 0x5bb098: fn_005bb098(c); return true;
    case 0x5bb0b5: fn_005bb0b5(c); return true;
    case 0x5bb0ba: fn_005bb0ba(c); return true;
    case 0x5bb0be: fn_005bb0be(c); return true;
    case 0x5bb0d0: fn_005bb0d0(c); return true;
    case 0x5bb0e0: fn_005bb0e0(c); return true;
    case 0x5bb0f2: fn_005bb0f2(c); return true;
    case 0x5bb0fe: fn_005bb0fe(c); return true;
    case 0x5bb111: fn_005bb111(c); return true;
    case 0x5bb116: fn_005bb116(c); return true;
    case 0x5bb127: fn_005bb127(c); return true;
    case 0x5bb12c: fn_005bb12c(c); return true;
    case 0x5bb134: fn_005bb134(c); return true;
    case 0x5bb13e: fn_005bb13e(c); return true;
    case 0x5bb14e: fn_005bb14e(c); return true;
    case 0x5bb15c: fn_005bb15c(c); return true;
    case 0x5bb161: fn_005bb161(c); return true;
    case 0x5bb186: fn_005bb186(c); return true;
    case 0x5bb1ad: fn_005bb1ad(c); return true;
    case 0x5bb1b8: fn_005bb1b8(c); return true;
    case 0x5bb1bf: fn_005bb1bf(c); return true;
    case 0x5bb1c6: fn_005bb1c6(c); return true;
    case 0x5bb1cb: fn_005bb1cb(c); return true;
    case 0x5bb1f0: fn_005bb1f0(c); return true;
    case 0x5bb217: fn_005bb217(c); return true;
    case 0x5bb222: fn_005bb222(c); return true;
    case 0x5bb229: fn_005bb229(c); return true;
    case 0x5bb234: fn_005bb234(c); return true;
    case 0x5bb242: fn_005bb242(c); return true;
    case 0x5bb24d: fn_005bb24d(c); return true;
    case 0x5bb268: fn_005bb268(c); return true;
    case 0x5bb26c: fn_005bb26c(c); return true;
    case 0x5bb279: fn_005bb279(c); return true;
    case 0x5bb29e: fn_005bb29e(c); return true;
    case 0x5bb2c5: fn_005bb2c5(c); return true;
    case 0x5bb2d0: fn_005bb2d0(c); return true;
    case 0x5bb2d7: fn_005bb2d7(c); return true;
    case 0x5bb2e7: fn_005bb2e7(c); return true;
    case 0x5bb2ff: fn_005bb2ff(c); return true;
    case 0x5bb304: fn_005bb304(c); return true;
    case 0x5bb32e: fn_005bb32e(c); return true;
    case 0x5bb33b: fn_005bb33b(c); return true;
    case 0x5bb340: fn_005bb340(c); return true;
    case 0x5bb348: fn_005bb348(c); return true;
    case 0x5bb360: fn_005bb360(c); return true;
    case 0x5bb383: fn_005bb383(c); return true;
    case 0x5bb384: fn_005bb384(c); return true;
    case 0x5bb393: fn_005bb393(c); return true;
    case 0x5bb3a2: fn_005bb3a2(c); return true;
    case 0x5bb3ae: fn_005bb3ae(c); return true;
    case 0x5bb3be: fn_005bb3be(c); return true;
    case 0x5bb3cb: fn_005bb3cb(c); return true;
    case 0x5bb3d7: fn_005bb3d7(c); return true;
    case 0x5bb3dc: fn_005bb3dc(c); return true;
    case 0x5bb3e4: fn_005bb3e4(c); return true;
    case 0x5bb3f7: fn_005bb3f7(c); return true;
    case 0x5bb406: fn_005bb406(c); return true;
    case 0x5bb40b: fn_005bb40b(c); return true;
    case 0x5bb415: fn_005bb415(c); return true;
    case 0x5bb41e: fn_005bb41e(c); return true;
    case 0x5bb423: fn_005bb423(c); return true;
    case 0x5bb428: fn_005bb428(c); return true;
    case 0x5bb430: fn_005bb430(c); return true;
    case 0x5bb43d: fn_005bb43d(c); return true;
    case 0x5bb448: fn_005bb448(c); return true;
    case 0x5bb460: fn_005bb460(c); return true;
    case 0x5bb46c: fn_005bb46c(c); return true;
    case 0x5bb477: fn_005bb477(c); return true;
    case 0x5bb482: fn_005bb482(c); return true;
    case 0x5bb48d: fn_005bb48d(c); return true;
    case 0x5bb498: fn_005bb498(c); return true;
    case 0x5bb4a3: fn_005bb4a3(c); return true;
    case 0x5bb4ae: fn_005bb4ae(c); return true;
    case 0x5bb4b9: fn_005bb4b9(c); return true;
    case 0x5bb4c4: fn_005bb4c4(c); return true;
    case 0x5bb4cf: fn_005bb4cf(c); return true;
    case 0x5bb4da: fn_005bb4da(c); return true;
    case 0x5bb4e8: fn_005bb4e8(c); return true;
    case 0x5bb4f6: fn_005bb4f6(c); return true;
    case 0x5bb504: fn_005bb504(c); return true;
    case 0x5bb512: fn_005bb512(c); return true;
    case 0x5bb520: fn_005bb520(c); return true;
    case 0x5bb530: fn_005bb530(c); return true;
    case 0x5bb53a: fn_005bb53a(c); return true;
    case 0x5bb541: fn_005bb541(c); return true;
    case 0x5bb557: fn_005bb557(c); return true;
    case 0x5bb55d: fn_005bb55d(c); return true;
    case 0x5bb566: fn_005bb566(c); return true;
    case 0x5bb574: fn_005bb574(c); return true;
    case 0x5bb57b: fn_005bb57b(c); return true;
    case 0x5bb582: fn_005bb582(c); return true;
    case 0x5bb58b: fn_005bb58b(c); return true;
    case 0x5bb58c: fn_005bb58c(c); return true;
    case 0x5bb590: fn_005bb590(c); return true;
    case 0x5bb59a: fn_005bb59a(c); return true;
    case 0x5bb5a1: fn_005bb5a1(c); return true;
    case 0x5bb5b6: fn_005bb5b6(c); return true;
    case 0x5bb5bc: fn_005bb5bc(c); return true;
    case 0x5bb5c3: fn_005bb5c3(c); return true;
    case 0x5bb5c8: fn_005bb5c8(c); return true;
    case 0x5bb5cc: fn_005bb5cc(c); return true;
    case 0x5bb5d1: fn_005bb5d1(c); return true;
    case 0x5bb5d8: fn_005bb5d8(c); return true;
    case 0x5bb5e0: fn_005bb5e0(c); return true;
    case 0x5bb606: fn_005bb606(c); return true;
    case 0x5bb611: fn_005bb611(c); return true;
    case 0x5bb619: fn_005bb619(c); return true;
    case 0x5bb623: fn_005bb623(c); return true;
    case 0x5bb634: fn_005bb634(c); return true;
    case 0x5bb641: fn_005bb641(c); return true;
    case 0x5bb64b: fn_005bb64b(c); return true;
    case 0x5bb658: fn_005bb658(c); return true;
    case 0x5bb664: fn_005bb664(c); return true;
    case 0x5bb66b: fn_005bb66b(c); return true;
    case 0x5bb67f: fn_005bb67f(c); return true;
    case 0x5bb686: fn_005bb686(c); return true;
    case 0x5bb68a: fn_005bb68a(c); return true;
    case 0x5bb695: fn_005bb695(c); return true;
    case 0x5bb699: fn_005bb699(c); return true;
    case 0x5bb6a4: fn_005bb6a4(c); return true;
    case 0x5bb6ae: fn_005bb6ae(c); return true;
    case 0x5bb6b8: fn_005bb6b8(c); return true;
    case 0x5bb6ce: fn_005bb6ce(c); return true;
    case 0x5bb6d9: fn_005bb6d9(c); return true;
    case 0x5bb6ed: fn_005bb6ed(c); return true;
    case 0x5bb6f8: fn_005bb6f8(c); return true;
    case 0x5bb6ff: fn_005bb6ff(c); return true;
    case 0x5bb706: fn_005bb706(c); return true;
    case 0x5bb70d: fn_005bb70d(c); return true;
    case 0x5bb714: fn_005bb714(c); return true;
    case 0x5bb71e: fn_005bb71e(c); return true;
    case 0x5bb736: fn_005bb736(c); return true;
    case 0x5bb742: fn_005bb742(c); return true;
    case 0x5bb751: fn_005bb751(c); return true;
    case 0x5bb75d: fn_005bb75d(c); return true;
    case 0x5bb76c: fn_005bb76c(c); return true;
    case 0x5bb77d: fn_005bb77d(c); return true;
    case 0x5bb78b: fn_005bb78b(c); return true;
    case 0x5bb7a5: fn_005bb7a5(c); return true;
    case 0x5bb7b2: fn_005bb7b2(c); return true;
    case 0x5bb7d9: fn_005bb7d9(c); return true;
    case 0x5bb7fd: fn_005bb7fd(c); return true;
    case 0x5bb821: fn_005bb821(c); return true;
    case 0x5bb845: fn_005bb845(c); return true;
    case 0x5bb86c: fn_005bb86c(c); return true;
    case 0x5bb890: fn_005bb890(c); return true;
    case 0x5bb8b4: fn_005bb8b4(c); return true;
    case 0x5bb8d8: fn_005bb8d8(c); return true;
    case 0x5bb8fc: fn_005bb8fc(c); return true;
    case 0x5bb920: fn_005bb920(c); return true;
    case 0x5bb947: fn_005bb947(c); return true;
    case 0x5bb96b: fn_005bb96b(c); return true;
    case 0x5bb98f: fn_005bb98f(c); return true;
    case 0x5bb9b3: fn_005bb9b3(c); return true;
    case 0x5bb9d7: fn_005bb9d7(c); return true;
    case 0x5bb9fb: fn_005bb9fb(c); return true;
    case 0x5bba17: fn_005bba17(c); return true;
    case 0x5bba22: fn_005bba22(c); return true;
    case 0x5bba3c: fn_005bba3c(c); return true;
    case 0x5bba59: fn_005bba59(c); return true;
    case 0x5bba6b: fn_005bba6b(c); return true;
    case 0x5bba84: fn_005bba84(c); return true;
    case 0x5bbaa0: fn_005bbaa0(c); return true;
    case 0x5bbaaf: fn_005bbaaf(c); return true;
    case 0x5bbac6: fn_005bbac6(c); return true;
    case 0x5bbae3: fn_005bbae3(c); return true;
    case 0x5bbaf2: fn_005bbaf2(c); return true;
    case 0x5bbb09: fn_005bbb09(c); return true;
    case 0x5bbb14: fn_005bbb14(c); return true;
    case 0x5bbb2d: fn_005bbb2d(c); return true;
    case 0x5bbb38: fn_005bbb38(c); return true;
    case 0x5bbb51: fn_005bbb51(c); return true;
    case 0x5bbb5c: fn_005bbb5c(c); return true;
    case 0x5bbb73: fn_005bbb73(c); return true;
    case 0x5bbb7e: fn_005bbb7e(c); return true;
    case 0x5bbb98: fn_005bbb98(c); return true;
    case 0x5bbba3: fn_005bbba3(c); return true;
    case 0x5bbbba: fn_005bbbba(c); return true;
    case 0x5bbbc5: fn_005bbbc5(c); return true;
    case 0x5bbbda: fn_005bbbda(c); return true;
    case 0x5bbbe5: fn_005bbbe5(c); return true;
    case 0x5bbbfc: fn_005bbbfc(c); return true;
    case 0x5bbc07: fn_005bbc07(c); return true;
    case 0x5bbc21: fn_005bbc21(c); return true;
    case 0x5bbc2c: fn_005bbc2c(c); return true;
    case 0x5bbc43: fn_005bbc43(c); return true;
    case 0x5bbc4e: fn_005bbc4e(c); return true;
    case 0x5bbc67: fn_005bbc67(c); return true;
    case 0x5bbc72: fn_005bbc72(c); return true;
    case 0x5bbc8b: fn_005bbc8b(c); return true;
    case 0x5bbc96: fn_005bbc96(c); return true;
    case 0x5bbcaf: fn_005bbcaf(c); return true;
    case 0x5bbcba: fn_005bbcba(c); return true;
    case 0x5bbcd3: fn_005bbcd3(c); return true;
    case 0x5bbcde: fn_005bbcde(c); return true;
    case 0x5bbcf5: fn_005bbcf5(c); return true;
    case 0x5bbd00: fn_005bbd00(c); return true;
    case 0x5bbd1c: fn_005bbd1c(c); return true;
    case 0x5bbd38: fn_005bbd38(c); return true;
    case 0x5bbd47: fn_005bbd47(c); return true;
    case 0x5bbd60: fn_005bbd60(c); return true;
    case 0x5bbd7c: fn_005bbd7c(c); return true;
    case 0x5bbd8b: fn_005bbd8b(c); return true;
    case 0x5bbda4: fn_005bbda4(c); return true;
    case 0x5bbdc0: fn_005bbdc0(c); return true;
    case 0x5bbdcf: fn_005bbdcf(c); return true;
    case 0x5bbde8: fn_005bbde8(c); return true;
    case 0x5bbe04: fn_005bbe04(c); return true;
    case 0x5bbe13: fn_005bbe13(c); return true;
    case 0x5bbe2a: fn_005bbe2a(c); return true;
    case 0x5bbe35: fn_005bbe35(c); return true;
    case 0x5bbe51: fn_005bbe51(c); return true;
    case 0x5bbe6d: fn_005bbe6d(c); return true;
    case 0x5bbe7c: fn_005bbe7c(c); return true;
    case 0x5bbe95: fn_005bbe95(c); return true;
    case 0x5bbeb1: fn_005bbeb1(c); return true;
    case 0x5bbec0: fn_005bbec0(c); return true;
    case 0x5bbed9: fn_005bbed9(c); return true;
    case 0x5bbef5: fn_005bbef5(c); return true;
    case 0x5bbf04: fn_005bbf04(c); return true;
    case 0x5bbf1d: fn_005bbf1d(c); return true;
    case 0x5bbf39: fn_005bbf39(c); return true;
    case 0x5bbf48: fn_005bbf48(c); return true;
    case 0x5bbf61: fn_005bbf61(c); return true;
    case 0x5bbf7d: fn_005bbf7d(c); return true;
    case 0x5bbf8c: fn_005bbf8c(c); return true;
    case 0x5bbfa5: fn_005bbfa5(c); return true;
    case 0x5bbfc1: fn_005bbfc1(c); return true;
    case 0x5bbfd0: fn_005bbfd0(c); return true;
    case 0x5bbfe9: fn_005bbfe9(c); return true;
    case 0x5bc005: fn_005bc005(c); return true;
    case 0x5bc014: fn_005bc014(c); return true;
    case 0x5bc02d: fn_005bc02d(c); return true;
    case 0x5bc049: fn_005bc049(c); return true;
    case 0x5bc058: fn_005bc058(c); return true;
    case 0x5bc071: fn_005bc071(c); return true;
    case 0x5bc08d: fn_005bc08d(c); return true;
    case 0x5bc09c: fn_005bc09c(c); return true;
    case 0x5bc0b3: fn_005bc0b3(c); return true;
    case 0x5bc0be: fn_005bc0be(c); return true;
    case 0x5bc0da: fn_005bc0da(c); return true;
    case 0x5bc0f6: fn_005bc0f6(c); return true;
    case 0x5bc105: fn_005bc105(c); return true;
    case 0x5bc11e: fn_005bc11e(c); return true;
    case 0x5bc13a: fn_005bc13a(c); return true;
    case 0x5bc149: fn_005bc149(c); return true;
    case 0x5bc162: fn_005bc162(c); return true;
    case 0x5bc17e: fn_005bc17e(c); return true;
    case 0x5bc18d: fn_005bc18d(c); return true;
    case 0x5bc1a6: fn_005bc1a6(c); return true;
    case 0x5bc1c2: fn_005bc1c2(c); return true;
    case 0x5bc1d1: fn_005bc1d1(c); return true;
    case 0x5bc1ea: fn_005bc1ea(c); return true;
    case 0x5bc206: fn_005bc206(c); return true;
    case 0x5bc215: fn_005bc215(c); return true;
    case 0x5bc22e: fn_005bc22e(c); return true;
    case 0x5bc24a: fn_005bc24a(c); return true;
    case 0x5bc259: fn_005bc259(c); return true;
    case 0x5bc270: fn_005bc270(c); return true;
    case 0x5bc27b: fn_005bc27b(c); return true;
    case 0x5bc299: fn_005bc299(c); return true;
    case 0x5bc2a4: fn_005bc2a4(c); return true;
    case 0x5bc2bf: fn_005bc2bf(c); return true;
    case 0x5bc2ca: fn_005bc2ca(c); return true;
    case 0x5bc2e5: fn_005bc2e5(c); return true;
    case 0x5bc2f0: fn_005bc2f0(c); return true;
    case 0x5bc30b: fn_005bc30b(c); return true;
    case 0x5bc316: fn_005bc316(c); return true;
    case 0x5bc331: fn_005bc331(c); return true;
    case 0x5bc33c: fn_005bc33c(c); return true;
    case 0x5bc353: fn_005bc353(c); return true;
    case 0x5bc35e: fn_005bc35e(c); return true;
    case 0x5bc37c: fn_005bc37c(c); return true;
    case 0x5bc387: fn_005bc387(c); return true;
    case 0x5bc3a2: fn_005bc3a2(c); return true;
    case 0x5bc3ad: fn_005bc3ad(c); return true;
    case 0x5bc3c8: fn_005bc3c8(c); return true;
    case 0x5bc3d3: fn_005bc3d3(c); return true;
    case 0x5bc3ea: fn_005bc3ea(c); return true;
    case 0x5bc3f5: fn_005bc3f5(c); return true;
    case 0x5bc413: fn_005bc413(c); return true;
    case 0x5bc41e: fn_005bc41e(c); return true;
    case 0x5bc439: fn_005bc439(c); return true;
    case 0x5bc444: fn_005bc444(c); return true;
    case 0x5bc45f: fn_005bc45f(c); return true;
    case 0x5bc46a: fn_005bc46a(c); return true;
    case 0x5bc485: fn_005bc485(c); return true;
    case 0x5bc490: fn_005bc490(c); return true;
    case 0x5bc4ab: fn_005bc4ab(c); return true;
    case 0x5bc4b6: fn_005bc4b6(c); return true;
    case 0x5bc4cd: fn_005bc4cd(c); return true;
    case 0x5bc4d8: fn_005bc4d8(c); return true;
    case 0x5bc4f6: fn_005bc4f6(c); return true;
    case 0x5bc501: fn_005bc501(c); return true;
    case 0x5bc51c: fn_005bc51c(c); return true;
    case 0x5bc527: fn_005bc527(c); return true;
    case 0x5bc542: fn_005bc542(c); return true;
    case 0x5bc54d: fn_005bc54d(c); return true;
    case 0x5bc568: fn_005bc568(c); return true;
    case 0x5bc573: fn_005bc573(c); return true;
    case 0x5bc58e: fn_005bc58e(c); return true;
    case 0x5bc599: fn_005bc599(c); return true;
    case 0x5bc5b4: fn_005bc5b4(c); return true;
    case 0x5bc5bf: fn_005bc5bf(c); return true;
    case 0x5bc5da: fn_005bc5da(c); return true;
    case 0x5bc5e5: fn_005bc5e5(c); return true;
    case 0x5bc5fc: fn_005bc5fc(c); return true;
    case 0x5bc607: fn_005bc607(c); return true;
    case 0x5bc625: fn_005bc625(c); return true;
    case 0x5bc630: fn_005bc630(c); return true;
    case 0x5bc64b: fn_005bc64b(c); return true;
    case 0x5bc656: fn_005bc656(c); return true;
    case 0x5bc671: fn_005bc671(c); return true;
    case 0x5bc67c: fn_005bc67c(c); return true;
    case 0x5bc697: fn_005bc697(c); return true;
    case 0x5bc6a2: fn_005bc6a2(c); return true;
    case 0x5bc6b9: fn_005bc6b9(c); return true;
    case 0x5bc6c4: fn_005bc6c4(c); return true;
    case 0x5bc6e2: fn_005bc6e2(c); return true;
    case 0x5bc6ed: fn_005bc6ed(c); return true;
    case 0x5bc708: fn_005bc708(c); return true;
    case 0x5bc713: fn_005bc713(c); return true;
    case 0x5bc72e: fn_005bc72e(c); return true;
    case 0x5bc739: fn_005bc739(c); return true;
    case 0x5bc750: fn_005bc750(c); return true;
    case 0x5bc75b: fn_005bc75b(c); return true;
    case 0x5bc779: fn_005bc779(c); return true;
    case 0x5bc784: fn_005bc784(c); return true;
    case 0x5bc79f: fn_005bc79f(c); return true;
    case 0x5bc7aa: fn_005bc7aa(c); return true;
    case 0x5bc7c5: fn_005bc7c5(c); return true;
    case 0x5bc7d0: fn_005bc7d0(c); return true;
    case 0x5bc7eb: fn_005bc7eb(c); return true;
    case 0x5bc7f6: fn_005bc7f6(c); return true;
    case 0x5bc80d: fn_005bc80d(c); return true;
    case 0x5bc818: fn_005bc818(c); return true;
    case 0x5bc836: fn_005bc836(c); return true;
    case 0x5bc841: fn_005bc841(c); return true;
    case 0x5bc85c: fn_005bc85c(c); return true;
    case 0x5bc867: fn_005bc867(c); return true;
    case 0x5bc882: fn_005bc882(c); return true;
    case 0x5bc88d: fn_005bc88d(c); return true;
    case 0x5bc8a8: fn_005bc8a8(c); return true;
    case 0x5bc8b3: fn_005bc8b3(c); return true;
    case 0x5bc8ce: fn_005bc8ce(c); return true;
    case 0x5bc8d9: fn_005bc8d9(c); return true;
    case 0x5bc8f4: fn_005bc8f4(c); return true;
    case 0x5bc8ff: fn_005bc8ff(c); return true;
    case 0x5bc91a: fn_005bc91a(c); return true;
    case 0x5bc925: fn_005bc925(c); return true;
    case 0x5bc940: fn_005bc940(c); return true;
    case 0x5bc94b: fn_005bc94b(c); return true;
    case 0x5bc966: fn_005bc966(c); return true;
    case 0x5bc971: fn_005bc971(c); return true;
    case 0x5bc98c: fn_005bc98c(c); return true;
    case 0x5bc997: fn_005bc997(c); return true;
    case 0x5bc9ae: fn_005bc9ae(c); return true;
    case 0x5bc9b9: fn_005bc9b9(c); return true;
    case 0x5bc9d7: fn_005bc9d7(c); return true;
    case 0x5bc9e2: fn_005bc9e2(c); return true;
    case 0x5bc9fd: fn_005bc9fd(c); return true;
    case 0x5bca08: fn_005bca08(c); return true;
    case 0x5bca23: fn_005bca23(c); return true;
    case 0x5bca2e: fn_005bca2e(c); return true;
    case 0x5bca49: fn_005bca49(c); return true;
    case 0x5bca54: fn_005bca54(c); return true;
    case 0x5bca6f: fn_005bca6f(c); return true;
    case 0x5bca7a: fn_005bca7a(c); return true;
    default: return false;
    }
}
