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
__attribute__((noinline)) void fn_0078c080(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4b9d8u);  /* 0078c080 MOV EAX,dword ptr [0xb4b9d8] */
    {   /* 0078c085 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078c086 MOV ESI,ECX */
    c->r[1] = c->r[0];  /* 0078c088 MOV ECX,EAX */
    {   /* 0078c08a INC EAX */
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
    {   /* 0078c08b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb4b9d8u, (uint32_t)(c->r[0]));  /* 0078c08d MOV dword ptr [0xb4b9d8],EAX */
    if (!c->eflags_zf) { c->eip = 0x78c092u; recomp_jump(c, 0x78c0a6u); return; }  /* 0078c092 JNE 0x78c0a6 */
    c->eip = 0x78c092u; recomp_jump(c, 0x78c094u); return;
}
__attribute__((noinline)) void fn_0078c094(X86 *RECOMP_CTX c) {
    {   /* 0078c094 PUSH 0x78bd20 */
        uint32_t v_ = 0x78bd20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c099 PUSH 0x78b810 */
        uint32_t v_ = 0x78b810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c09e CALL 0x705fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c0a3u);
        recomp_call(c, 0x705fc0u);
    }
    c->eip = 0x78c09eu; recomp_jump(c, 0x78c0a3u); return;
}
__attribute__((noinline)) void fn_0078c0a3(X86 *RECOMP_CTX c) {
    {   /* 0078c0a3 ADD ESP,0x8 */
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
    c->eip = 0x78c0a3u; recomp_jump(c, 0x78c0a6u); return;
}
__attribute__((noinline)) void fn_0078c0a6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0078c0a6 MOV EAX,ESI */
    {   /* 0078c0a8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078c0a9 RET */
}
__attribute__((noinline)) void fn_0078c2c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 0078c2c0 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32(0xb54440u);  /* 0078c2c7 MOV EAX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0078c2cc MOV EAX,dword ptr [ECX + EAX*0x4] */
    {   /* 0078c2cf XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x1a0u), (uint32_t)(c->r[1]));  /* 0078c2d1 MOV dword ptr [EAX + 0x1a0],ECX */
    wr32((c->r[0] + 0x1acu), (uint32_t)(c->r[1]));  /* 0078c2d7 MOV dword ptr [EAX + 0x1ac],ECX */
    wr32((c->r[0] + 0x1a4u), (uint32_t)(c->r[1]));  /* 0078c2dd MOV dword ptr [EAX + 0x1a4],ECX */
    wr32((c->r[0] + 0x1a8u), (uint32_t)(c->r[1]));  /* 0078c2e3 MOV dword ptr [EAX + 0x1a8],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078c2e9 RET */
}
__attribute__((noinline)) void fn_0078c2f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb54440u);  /* 0078c2f0 MOV EAX,dword ptr [0xb54440] */
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 0078c2f5 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0078c2fc MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a0u));  /* 0078c2ff MOV EDX,dword ptr [EAX + 0x1a0] */
    wr32((c->r[0] + 0x1a4u), (uint32_t)(c->r[2]));  /* 0078c305 MOV dword ptr [EAX + 0x1a4],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078c30b RET */
}
__attribute__((noinline)) void fn_0078c310(X86 *RECOMP_CTX c) {
    {   /* 0078c310 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c311 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->fs_base + 0x2cu));  /* 0078c312 MOV ESI,dword ptr FS:[0x2c] */
    {   /* 0078c319 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb54440u);  /* 0078c31a MOV EDI,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u));  /* 0078c320 MOV EAX,dword ptr [ESI + EDI*0x4] */
    c->r[0] = rd32((c->r[0] + 0x1a0u));  /* 0078c323 MOV EAX,dword ptr [EAX + 0x1a0] */
    {   /* 0078c329 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c32b CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x78c32du; recomp_jump(c, 0x78c33bu); return; }  /* 0078c32d JE 0x78c33b */
    c->eip = 0x78c32du; recomp_jump(c, 0x78c32fu); return;
}
__attribute__((noinline)) void fn_0078c32f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0078c32f MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32(c->r[1]);  /* 0078c335 MOV EDX,dword ptr [ECX] */
    {   /* 0078c337 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c338 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x78c33bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78c338u; recomp_jump(c, 0x78c33bu); return;
}
__attribute__((noinline)) void fn_0078c33b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u));  /* 0078c33b MOV EAX,dword ptr [ESI + EDI*0x4] */
    wr32((c->r[0] + 0x1a0u), (uint32_t)(c->r[3]));  /* 0078c33e MOV dword ptr [EAX + 0x1a0],EBX */
    wr32((c->r[0] + 0x1acu), (uint32_t)(c->r[3]));  /* 0078c344 MOV dword ptr [EAX + 0x1ac],EBX */
    {   /* 0078c34a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[0] + 0x1a4u), (uint32_t)(c->r[3]));  /* 0078c34b MOV dword ptr [EAX + 0x1a4],EBX */
    {   /* 0078c351 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x1a8u), (uint32_t)(c->r[3]));  /* 0078c352 MOV dword ptr [EAX + 0x1a8],EBX */
    {   /* 0078c358 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078c359 RET */
}
__attribute__((noinline)) void fn_0078c360(X86 *RECOMP_CTX c) {
    {   /* 0078c360 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->fs_base + 0x2cu));  /* 0078c361 MOV EBX,dword ptr FS:[0x2c] */
    {   /* 0078c368 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb54440u);  /* 0078c369 MOV EBP,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[3] + c->r[5] * 4u));  /* 0078c36f MOV EAX,dword ptr [EBX + EBP*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1acu));  /* 0078c372 MOV ECX,dword ptr [EAX + 0x1ac] */
    c->r[2] = rd32((c->r[0] + 0x1a0u));  /* 0078c378 MOV EDX,dword ptr [EAX + 0x1a0] */
    {   /* 0078c37e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0078c37f MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0078c383 SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 0078c385 CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78c387u; recomp_jump(c, 0x78c3ddu); return; }  /* 0078c387 JE 0x78c3dd */
    c->eip = 0x78c387u; recomp_jump(c, 0x78c389u); return;
}
__attribute__((noinline)) void fn_0078c389(X86 *RECOMP_CTX c) {
    {   /* 0078c389 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0078c38a MOV EDI,EAX */
    c->r[0] = rd32((c->r[7] + 0x1a0u));  /* 0078c38c MOV EAX,dword ptr [EDI + 0x1a0] */
    {   /* 0078c392 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78c394u; recomp_jump(c, 0x78c3a2u); return; }  /* 0078c394 JE 0x78c3a2 */
    c->eip = 0x78c394u; recomp_jump(c, 0x78c396u); return;
}
__attribute__((noinline)) void fn_0078c396(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0078c396 MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32(c->r[1]);  /* 0078c39c MOV EDX,dword ptr [ECX] */
    {   /* 0078c39e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c39f CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x78c3a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78c39fu; recomp_jump(c, 0x78c3a2u); return;
}
__attribute__((noinline)) void fn_0078c3a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0078c3a2 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0078c3a8 MOV EAX,dword ptr [ECX] */
    {   /* 0078c3aa PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c3ac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c3ad CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x78c3afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78c3adu; recomp_jump(c, 0x78c3afu); return;
}
__attribute__((noinline)) void fn_0078c3af(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x1a0u), (uint32_t)(c->r[0]));  /* 0078c3af MOV dword ptr [EDI + 0x1a0],EAX */
    c->r[0] = rd32((c->r[3] + c->r[5] * 4u));  /* 0078c3b5 MOV EAX,dword ptr [EBX + EBP*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a0u));  /* 0078c3b8 MOV ECX,dword ptr [EAX + 0x1a0] */
    wr32((c->r[0] + 0x1a4u), (uint32_t)(c->r[1]));  /* 0078c3be MOV dword ptr [EAX + 0x1a4],ECX */
    c->r[2] = rd32((c->r[0] + 0x1a0u));  /* 0078c3c4 MOV EDX,dword ptr [EAX + 0x1a0] */
    c->r[1] = (c->r[2] + c->r[6]);  /* 0078c3ca LEA ECX,dword ptr [EDX + ESI*0x1] */
    wr32((c->r[0] + 0x1acu), (uint32_t)(c->r[1]));  /* 0078c3cd MOV dword ptr [EAX + 0x1ac],ECX */
    {   /* 0078c3d3 ADD ECX,-0x10 */
        uint32_t a_ = c->r[1], b_ = 0xfffffff0u;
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
    wr32((c->r[0] + 0x1a8u), (uint32_t)(c->r[1]));  /* 0078c3d6 MOV dword ptr [EAX + 0x1a8],ECX */
    {   /* 0078c3dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x78c3dcu; recomp_jump(c, 0x78c3ddu); return;
}
__attribute__((noinline)) void fn_0078c3dd(X86 *RECOMP_CTX c) {
    {   /* 0078c3dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078c3de POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0078c3df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078c3e0 RET */
}
__attribute__((noinline)) void fn_0078c410(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0078c410 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0078c414 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078c415 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0078c417 MOV ECX,dword ptr [ESP + 0x8] */
    wr8((c->r[6] + 0x10u), (uint8_t)(0x1u));  /* 0078c41b MOV byte ptr [ESI + 0x10],0x1 */
    c->r[2] = rd32(c->r[6]);  /* 0078c41f MOV EDX,dword ptr [ESI] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0078c421 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0078c424 MOV dword ptr [ESI + 0x8],ECX */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0078c427 MOV ECX,dword ptr [EDX + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0078c42a MOV EAX,dword ptr [ECX] */
    {   /* 0078c42c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c42d CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x78c430u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78c42du; recomp_jump(c, 0x78c430u); return;
}
__attribute__((noinline)) void fn_0078c430(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x104u));  /* 0078c430 MOV EAX,dword ptr [ESI + 0x104] */
    {   /* 0078c436 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c438 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x78c43au; recomp_jump(c, 0x78c458u); return; }  /* 0078c43a JLE 0x78c458 */
    c->eip = 0x78c43au; recomp_jump(c, 0x78c43cu); return;
}
__attribute__((noinline)) void fn_0078c43c(X86 *RECOMP_CTX c) {
    {   /* 0078c43c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0x24u);  /* 0078c43d LEA EBX,dword ptr [ESI + 0x24] */
    c->eip = 0x78c43du; recomp_jump(c, 0x78c440u); return;
}
__attribute__((noinline)) void fn_0078c440(X86 *RECOMP_CTX c) {
    {   /* 0078c440 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0078c442 MOV ECX,EBX */
    {   /* 0078c444 CALL 0x7e7750 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c449u);
        recomp_call(c, 0x7e7750u);
    }
    c->eip = 0x78c444u; recomp_jump(c, 0x78c449u); return;
}
__attribute__((noinline)) void fn_0078c449(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x104u));  /* 0078c449 MOV EAX,dword ptr [ESI + 0x104] */
    {   /* 0078c44f INC EDI */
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
    {   /* 0078c450 ADD EBX,0x28 */
        uint32_t a_ = c->r[3], b_ = 0x28u;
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
    {   /* 0078c453 CMP EDI,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78c455u; recomp_jump(c, 0x78c440u); return; }  /* 0078c455 JL 0x78c440 */
    c->eip = 0x78c455u; recomp_jump(c, 0x78c457u); return;
}
__attribute__((noinline)) void fn_0078c457(X86 *RECOMP_CTX c) {
    {   /* 0078c457 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x78c457u; recomp_jump(c, 0x78c458u); return;
}
__attribute__((noinline)) void fn_0078c458(X86 *RECOMP_CTX c) {
    {   /* 0078c458 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078c459 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0078c45a RET 0x8 */
}
__attribute__((noinline)) void fn_0078c460(X86 *RECOMP_CTX c) {
    {   /* 0078c460 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c461 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0078c462 MOV EBX,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x10u))) & 0xffu);  /* 0078c464 MOV AL,byte ptr [EBX + 0x10] */
    {   /* 0078c467 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c469 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c46a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x78c46bu; recomp_jump(c, 0x78c496u); return; }  /* 0078c46b JE 0x78c496 */
    c->eip = 0x78c46bu; recomp_jump(c, 0x78c46du); return;
}
__attribute__((noinline)) void fn_0078c46d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x104u));  /* 0078c46d MOV EAX,dword ptr [EBX + 0x104] */
    {   /* 0078c473 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c475 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x78c477u; recomp_jump(c, 0x78c492u); return; }  /* 0078c477 JLE 0x78c492 */
    c->eip = 0x78c477u; recomp_jump(c, 0x78c479u); return;
}
__attribute__((noinline)) void fn_0078c479(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[3] + 0xcu);  /* 0078c479 LEA EDI,dword ptr [EBX + 0xc] */
    c->r[4] = c->r[4];  /* 0078c47c LEA ESP,dword ptr [ESP] */
    c->eip = 0x78c47cu; recomp_jump(c, 0x78c480u); return;
}
__attribute__((noinline)) void fn_0078c480(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0078c480 MOV ECX,EDI */
    {   /* 0078c482 CALL 0x7e7740 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c487u);
        recomp_call(c, 0x7e7740u);
    }
    c->eip = 0x78c482u; recomp_jump(c, 0x78c487u); return;
}
__attribute__((noinline)) void fn_0078c487(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x104u));  /* 0078c487 MOV EAX,dword ptr [EBX + 0x104] */
    {   /* 0078c48d INC ESI */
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
    {   /* 0078c48e CMP ESI,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78c490u; recomp_jump(c, 0x78c480u); return; }  /* 0078c490 JL 0x78c480 */
    c->eip = 0x78c490u; recomp_jump(c, 0x78c492u); return;
}
__attribute__((noinline)) void fn_0078c492(X86 *RECOMP_CTX c) {
    wr8((c->r[3] + 0x10u), (uint8_t)(0x0u));  /* 0078c492 MOV byte ptr [EBX + 0x10],0x0 */
    c->eip = 0x78c492u; recomp_jump(c, 0x78c496u); return;
}
__attribute__((noinline)) void fn_0078c496(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x104u));  /* 0078c496 MOV EAX,dword ptr [EBX + 0x104] */
    {   /* 0078c49c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c49e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x78c4a0u; recomp_jump(c, 0x78c4dcu); return; }  /* 0078c4a0 JLE 0x78c4dc */
    c->eip = 0x78c4a0u; recomp_jump(c, 0x78c4a2u); return;
}
__attribute__((noinline)) void fn_0078c4a2(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x30u);  /* 0078c4a2 LEA ESI,dword ptr [EBX + 0x30] */
    c->eip = 0x78c4a2u; recomp_jump(c, 0x78c4a5u); return;
}
__attribute__((noinline)) void fn_0078c4a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0078c4a5 MOV EAX,dword ptr [ESI] */
    {   /* 0078c4a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78c4a9u; recomp_jump(c, 0x78c4c8u); return; }  /* 0078c4a9 JE 0x78c4c8 */
    c->eip = 0x78c4a9u; recomp_jump(c, 0x78c4abu); return;
}
__attribute__((noinline)) void fn_0078c4ab(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0078c4ab MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0078c4ae SUB EDI,EAX */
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
    {   /* 0078c4b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c4b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0xfffffff8u));  /* 0078c4b2 MOV EAX,dword ptr [ESI + -0x8] */
    {   /* 0078c4b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c4b6 CALL 0x759080 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c4bbu);
        recomp_call(c, 0x759080u);
    }
    c->eip = 0x78c4b6u; recomp_jump(c, 0x78c4bbu); return;
}
__attribute__((noinline)) void fn_0078c4bb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xfffffff8u));  /* 0078c4bb MOV ECX,dword ptr [ESI + -0x8] */
    {   /* 0078c4be ADD ESP,0xc */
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
    {   /* 0078c4c1 ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    wr32((c->r[6] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 0078c4c3 MOV dword ptr [ESI + -0x4],ECX */
    c->eip = 0x78c4c6u; recomp_jump(c, 0x78c4ceu); return;  /* 0078c4c6 JMP 0x78c4ce */
}
__attribute__((noinline)) void fn_0078c4c8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xfffffff8u));  /* 0078c4c8 MOV EDX,dword ptr [ESI + -0x8] */
    wr32((c->r[6] + 0xfffffffcu), (uint32_t)(c->r[2]));  /* 0078c4cb MOV dword ptr [ESI + -0x4],EDX */
    c->eip = 0x78c4cbu; recomp_jump(c, 0x78c4ceu); return;
}
__attribute__((noinline)) void fn_0078c4ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x104u));  /* 0078c4ce MOV EAX,dword ptr [EBX + 0x104] */
    {   /* 0078c4d4 INC EBP */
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
    {   /* 0078c4d5 ADD ESI,0x28 */
        uint32_t a_ = c->r[6], b_ = 0x28u;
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
    {   /* 0078c4d8 CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78c4dau; recomp_jump(c, 0x78c4a5u); return; }  /* 0078c4da JL 0x78c4a5 */
    c->eip = 0x78c4dau; recomp_jump(c, 0x78c4dcu); return;
}
__attribute__((noinline)) void fn_0078c4dc(X86 *RECOMP_CTX c) {
    {   /* 0078c4dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078c4dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078c4de POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0078c4df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078c4e0 RET */
}
__attribute__((noinline)) void fn_0078c4f0(X86 *RECOMP_CTX c) {
    {   /* 0078c4f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c4f1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c4f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c4f3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0078c4f4 MOV EDI,ECX */
    {   /* 0078c4f6 CALL 0x78c460 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c4fbu);
        recomp_call(c, 0x78c460u);
    }
    c->eip = 0x78c4f6u; recomp_jump(c, 0x78c4fbu); return;
}
__attribute__((noinline)) void fn_0078c4fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x104u));  /* 0078c4fb MOV EAX,dword ptr [EDI + 0x104] */
    {   /* 0078c501 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c503 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x78c505u; recomp_jump(c, 0x78c529u); return; }  /* 0078c505 JLE 0x78c529 */
    c->eip = 0x78c505u; recomp_jump(c, 0x78c507u); return;
}
__attribute__((noinline)) void fn_0078c507(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x24u);  /* 0078c507 LEA ESI,dword ptr [EDI + 0x24] */
    c->r[3] = 0x1u;  /* 0078c50a MOV EBX,0x1 */
    ;  /* 0078c50f NOP */
    c->eip = 0x78c50fu; recomp_jump(c, 0x78c510u); return;
}
__attribute__((noinline)) void fn_0078c510(X86 *RECOMP_CTX c) {
    {   /* 0078c510 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0078c511 MOV ECX,ESI */
    wr8((c->r[6] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0078c513 MOV byte ptr [ESI + -0x4],BL */
    {   /* 0078c516 CALL 0x7e7750 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c51bu);
        recomp_call(c, 0x7e7750u);
    }
    c->eip = 0x78c516u; recomp_jump(c, 0x78c51bu); return;
}
__attribute__((noinline)) void fn_0078c51b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x104u));  /* 0078c51b MOV EAX,dword ptr [EDI + 0x104] */
    {   /* 0078c521 INC EBP */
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
    {   /* 0078c522 ADD ESI,0x28 */
        uint32_t a_ = c->r[6], b_ = 0x28u;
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
    {   /* 0078c525 CMP EBP,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78c527u; recomp_jump(c, 0x78c510u); return; }  /* 0078c527 JL 0x78c510 */
    c->eip = 0x78c527u; recomp_jump(c, 0x78c529u); return;
}
__attribute__((noinline)) void fn_0078c529(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x104u));  /* 0078c529 MOV EAX,dword ptr [EDI + 0x104] */
    {   /* 0078c52f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c531 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x78c533u; recomp_jump(c, 0x78c54au); return; }  /* 0078c533 JLE 0x78c54a */
    c->eip = 0x78c533u; recomp_jump(c, 0x78c535u); return;
}
__attribute__((noinline)) void fn_0078c535(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[7] + 0xcu);  /* 0078c535 LEA EBX,dword ptr [EDI + 0xc] */
    c->eip = 0x78c535u; recomp_jump(c, 0x78c538u); return;
}
__attribute__((noinline)) void fn_0078c538(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0078c538 MOV ECX,EBX */
    {   /* 0078c53a CALL 0x7e7740 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c53fu);
        recomp_call(c, 0x7e7740u);
    }
    c->eip = 0x78c53au; recomp_jump(c, 0x78c53fu); return;
}
__attribute__((noinline)) void fn_0078c53f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x104u));  /* 0078c53f MOV EAX,dword ptr [EDI + 0x104] */
    {   /* 0078c545 INC ESI */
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
    {   /* 0078c546 CMP ESI,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78c548u; recomp_jump(c, 0x78c538u); return; }  /* 0078c548 JL 0x78c538 */
    c->eip = 0x78c548u; recomp_jump(c, 0x78c54au); return;
}
__attribute__((noinline)) void fn_0078c54a(X86 *RECOMP_CTX c) {
    {   /* 0078c54a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078c54b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078c54c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0078c54d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078c54e RET */
}
__attribute__((noinline)) void fn_0078c550(X86 *RECOMP_CTX c) {
    {   /* 0078c550 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c551 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c552 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c553 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0078c554 MOV EDI,ECX */
    {   /* 0078c556 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c558 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c55a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xcu);  /* 0078c55b LEA ECX,dword ptr [EDI + 0xc] */
    {   /* 0078c55e CALL 0x7e7710 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c563u);
        recomp_call(c, 0x7e7710u);
    }
    c->eip = 0x78c55eu; recomp_jump(c, 0x78c563u); return;
}
__attribute__((noinline)) void fn_0078c563(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x14u);  /* 0078c563 LEA ESI,dword ptr [EDI + 0x14] */
    c->r[5] = 0x6u;  /* 0078c566 MOV EBP,0x6 */
    c->eip = 0x78c56bu; recomp_jump(c, 0x78c570u); return;  /* 0078c56b JMP 0x78c570 */
}
__attribute__((noinline)) void fn_0078c570(X86 *RECOMP_CTX c) {
    {   /* 0078c570 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c572 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x10u);  /* 0078c573 LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 0078c576 CALL 0x7e7710 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c57bu);
        recomp_call(c, 0x7e7710u);
    }
    c->eip = 0x78c576u; recomp_jump(c, 0x78c57bu); return;
}
__attribute__((noinline)) void fn_0078c57b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 0078c57b MOV dword ptr [ESI + 0x14],EBX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[3]));  /* 0078c57e MOV dword ptr [ESI + 0x18],EBX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 0078c581 MOV dword ptr [ESI + 0x24],EBX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 0078c584 MOV dword ptr [ESI + 0x1c],EBX */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[3]));  /* 0078c587 MOV dword ptr [ESI + 0x20],EBX */
    wr8((c->r[6] + 0xcu), (uint8_t)((uint8_t)c->r[3]));  /* 0078c58a MOV byte ptr [ESI + 0xc],BL */
    wr32((c->r[6] + 0x8u), (uint32_t)(0xffffffffu));  /* 0078c58d MOV dword ptr [ESI + 0x8],0xffffffff */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0078c594 MOV dword ptr [ESI + 0x4],EBX */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0078c597 MOV dword ptr [ESI],EBX */
    {   /* 0078c599 ADD ESI,0x28 */
        uint32_t a_ = c->r[6], b_ = 0x28u;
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
    {   /* 0078c59c DEC EBP */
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
    if (!c->eflags_zf) { c->eip = 0x78c59du; recomp_jump(c, 0x78c570u); return; }  /* 0078c59d JNE 0x78c570 */
    c->eip = 0x78c59du; recomp_jump(c, 0x78c59fu); return;
}
__attribute__((noinline)) void fn_0078c59f(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x104u), (uint32_t)(c->r[3]));  /* 0078c59f MOV dword ptr [EDI + 0x104],EBX */
    wr8((c->r[7] + 0x10u), (uint8_t)((uint8_t)c->r[3]));  /* 0078c5a5 MOV byte ptr [EDI + 0x10],BL */
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0078c5a8 MOV dword ptr [EDI],EBX */
    wr32((c->r[7] + 0x4u), (uint32_t)(0x3c888889u));  /* 0078c5aa MOV dword ptr [EDI + 0x4],0x3c888889 */
    c->r[0] = c->r[7];  /* 0078c5b1 MOV EAX,EDI */
    {   /* 0078c5b3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078c5b4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078c5b5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0078c5b6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078c5b7 RET */
}
__attribute__((noinline)) void fn_0078c5c0(X86 *RECOMP_CTX c) {
    {   /* 0078c5c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0078c5c1 MOV EBX,ECX */
    c->r[1] = rd32(c->r[3]);  /* 0078c5c3 MOV ECX,dword ptr [EBX] */
    {   /* 0078c5c5 CMP word ptr [ECX + 0x4],0x0 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c5ca PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c5cb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x78c5ccu; recomp_jump(c, 0x78c5dfu); return; }  /* 0078c5cc JE 0x78c5df */
    c->eip = 0x78c5ccu; recomp_jump(c, 0x78c5ceu); return;
}
__attribute__((noinline)) void fn_0078c5ce(X86 *RECOMP_CTX c) {
    {   /* 0078c5ce DEC word ptr [ECX + 0x6] */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c5d2 CMP word ptr [ECX + 0x6],0x0 */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78c5d7u; recomp_jump(c, 0x78c5dfu); return; }  /* 0078c5d7 JNE 0x78c5df */
    c->eip = 0x78c5d7u; recomp_jump(c, 0x78c5d9u); return;
}
__attribute__((noinline)) void fn_0078c5d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0078c5d9 MOV EAX,dword ptr [ECX] */
    {   /* 0078c5db PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c5dd CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x78c5dfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78c5ddu; recomp_jump(c, 0x78c5dfu); return;
}
__attribute__((noinline)) void fn_0078c5df(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0078c5df MOV ECX,EBX */
    {   /* 0078c5e1 CALL 0x78c4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c5e6u);
        recomp_call(c, 0x78c4f0u);
    }
    c->eip = 0x78c5e1u; recomp_jump(c, 0x78c5e6u); return;
}
__attribute__((noinline)) void fn_0078c5e6(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x114u);  /* 0078c5e6 LEA ESI,dword ptr [EBX + 0x114] */
    c->r[7] = 0x6u;  /* 0078c5ec MOV EDI,0x6 */
    c->eip = 0x78c5ecu; recomp_jump(c, 0x78c5f1u); return;
}
__attribute__((noinline)) void fn_0078c5f1(X86 *RECOMP_CTX c) {
    {   /* 0078c5f1 SUB ESI,0x28 */
        uint32_t a_ = c->r[6], b_ = 0x28u;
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
    c->r[1] = c->r[6];  /* 0078c5f4 MOV ECX,ESI */
    {   /* 0078c5f6 CALL 0x7e7730 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c5fbu);
        recomp_call(c, 0x7e7730u);
    }
    c->eip = 0x78c5f6u; recomp_jump(c, 0x78c5fbu); return;
}
__attribute__((noinline)) void fn_0078c5fb(X86 *RECOMP_CTX c) {
    {   /* 0078c5fb DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x78c5fcu; recomp_jump(c, 0x78c5f1u); return; }  /* 0078c5fc JNE 0x78c5f1 */
    c->eip = 0x78c5fcu; recomp_jump(c, 0x78c5feu); return;
}
__attribute__((noinline)) void fn_0078c5fe(X86 *RECOMP_CTX c) {
    {   /* 0078c5fe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078c5ff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = (c->r[3] + 0xcu);  /* 0078c600 LEA ECX,dword ptr [EBX + 0xc] */
    {   /* 0078c603 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x78c604u; recomp_jump(c, 0x7e7730u); return;  /* 0078c604 JMP 0x7e7730 */
}
__attribute__((noinline)) void fn_0078c830(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0078c830 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0078c834 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c835 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0078c836 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0078c83a CMP EBP,0x6 */
        uint32_t a_ = c->r[5], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c83d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0078c83e MOV EDI,ECX */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0078c840 MOV dword ptr [EDI],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x78c842u; recomp_jump(c, 0x78c849u); return; }  /* 0078c842 JLE 0x78c849 */
    c->eip = 0x78c842u; recomp_jump(c, 0x78c844u); return;
}
__attribute__((noinline)) void fn_0078c844(X86 *RECOMP_CTX c) {
    c->r[5] = 0x6u;  /* 0078c844 MOV EBP,0x6 */
    c->eip = 0x78c844u; recomp_jump(c, 0x78c849u); return;
}
__attribute__((noinline)) void fn_0078c849(X86 *RECOMP_CTX c) {
    {   /* 0078c849 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078c84b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x78c84du; recomp_jump(c, 0x78c886u); return; }  /* 0078c84d JLE 0x78c886 */
    c->eip = 0x78c84du; recomp_jump(c, 0x78c84fu); return;
}
__attribute__((noinline)) void fn_0078c84f(X86 *RECOMP_CTX c) {
    {   /* 0078c84f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x78c84fu; recomp_jump(c, 0x78c850u); return;
}
__attribute__((noinline)) void fn_0078c850(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x104u));  /* 0078c850 MOV EAX,dword ptr [EDI + 0x104] */
    {   /* 0078c856 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + c->r[0] * 4u);  /* 0078c858 LEA ECX,dword ptr [EAX + EAX*0x4] */
    {   /* 0078c85b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + c->r[1] * 8u + 0x14u);  /* 0078c85d LEA ESI,dword ptr [EDI + ECX*0x8 + 0x14] */
    {   /* 0078c861 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c862 PUSH 0x78c6b0 */
        uint32_t v_ = 0x78c6b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c867 INC EAX */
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
    {   /* 0078c868 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x104u), (uint32_t)(c->r[0]));  /* 0078c86a MOV dword ptr [EDI + 0x104],EAX */
    {   /* 0078c870 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0078c872 MOV dword ptr [ESI],EDI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0078c874 MOV dword ptr [ESI + 0x8],EBX */
    {   /* 0078c877 CALL dword ptr [0x9eb0f8] */
        uint32_t t_ = rd32(0x9eb0f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x78c87du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78c877u; recomp_jump(c, 0x78c87du); return;
}
__attribute__((noinline)) void fn_0078c87d(X86 *RECOMP_CTX c) {
    {   /* 0078c87d INC EBX */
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
    {   /* 0078c87e CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0078c880 MOV dword ptr [ESI + 0x4],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78c883u; recomp_jump(c, 0x78c850u); return; }  /* 0078c883 JL 0x78c850 */
    c->eip = 0x78c883u; recomp_jump(c, 0x78c885u); return;
}
__attribute__((noinline)) void fn_0078c885(X86 *RECOMP_CTX c) {
    {   /* 0078c885 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x78c885u; recomp_jump(c, 0x78c886u); return;
}
__attribute__((noinline)) void fn_0078c886(X86 *RECOMP_CTX c) {
    {   /* 0078c886 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078c887 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0078c888 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0078c889 RET 0x8 */
}
__attribute__((noinline)) void fn_0078c890(X86 *RECOMP_CTX c) {
    {   /* 0078c890 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078c891 MOV ESI,ECX */
    {   /* 0078c893 CALL 0x78c550 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c898u);
        recomp_call(c, 0x78c550u);
    }
    c->eip = 0x78c893u; recomp_jump(c, 0x78c898u); return;
}
__attribute__((noinline)) void fn_0078c898(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0078c898 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0078c89c CMP word ptr [EAX + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78c8a1u; recomp_jump(c, 0x78c8a7u); return; }  /* 0078c8a1 JE 0x78c8a7 */
    c->eip = 0x78c8a1u; recomp_jump(c, 0x78c8a3u); return;
}
__attribute__((noinline)) void fn_0078c8a3(X86 *RECOMP_CTX c) {
    {   /* 0078c8a3 INC word ptr [EAX + 0x6] */
        uint32_t ad_ = (c->r[0] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x78c8a3u; recomp_jump(c, 0x78c8a7u); return;
}
__attribute__((noinline)) void fn_0078c8a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0078c8a7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0078c8ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078c8ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0078c8ad MOV ECX,ESI */
    {   /* 0078c8af CALL 0x78c830 */
        c->r[4] -= 4; wr32(c->r[4], 0x78c8b4u);
        recomp_call(c, 0x78c830u);
    }
    c->eip = 0x78c8afu; recomp_jump(c, 0x78c8b4u); return;
}
__attribute__((noinline)) void fn_0078c8b4(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0078c8b4 MOV EAX,ESI */
    {   /* 0078c8b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0078c8b7 RET 0x8 */
}
__attribute__((noinline)) void fn_0078ccb0(X86 *RECOMP_CTX c) {
    {   /* 0078ccb0 SUB ESP,0xc */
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
    {   /* 0078ccb3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078ccb4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb4d0fcu);  /* 0078ccb5 MOV ESI,dword ptr [0xb4d0fc] */
    {   /* 0078ccbb XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078ccbd CMP ESI,EBP */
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
    c->r[0] = 0x80000000u;  /* 0078ccbf MOV EAX,0x80000000 */
    {   /* 0078ccc4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0xb4d0fcu;  /* 0078ccc5 MOV EDI,0xb4d0fc */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[5]));  /* 0078ccca MOV dword ptr [ESP + 0xc],EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0078ccce MOV dword ptr [ESP + 0x10],EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0078ccd2 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x78ccd6u; recomp_jump(c, 0x78cd3fu); return; }  /* 0078ccd6 JE 0x78cd3f */
    c->eip = 0x78ccd6u; recomp_jump(c, 0x78ccd8u); return;
}
__attribute__((noinline)) void fn_0078ccd8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0078ccd8 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0078ccdb CMP dword ptr [EAX],EBP */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x78ccddu; recomp_jump(c, 0x78cceeu); return; }  /* 0078ccdd JNE 0x78ccee */
    c->eip = 0x78ccddu; recomp_jump(c, 0x78ccdfu); return;
}
__attribute__((noinline)) void fn_0078ccdf(X86 *RECOMP_CTX c) {
    {   /* 0078ccdf CALL dword ptr [ESI] */
        uint32_t t_ = rd32(c->r[6]);
        c->r[4] -= 4; wr32(c->r[4], 0x78cce1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78ccdfu; recomp_jump(c, 0x78cce1u); return;
}
__attribute__((noinline)) void fn_0078cce1(X86 *RECOMP_CTX c) {
    {   /* 0078cce1 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x78cce3u; recomp_jump(c, 0x78cd7fu); return; }  /* 0078cce3 JE 0x78cd7f */
    c->eip = 0x78cce3u; recomp_jump(c, 0x78cce9u); return;
}
__attribute__((noinline)) void fn_0078cce9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0078cce9 MOV ECX,dword ptr [ESI + 0x8] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0078ccec MOV dword ptr [ECX],EAX */
    c->eip = 0x78ccecu; recomp_jump(c, 0x78cceeu); return;
}
__attribute__((noinline)) void fn_0078ccee(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x4u);  /* 0078ccee LEA EDI,dword ptr [ESI + 0x4] */
    c->r[6] = rd32(c->r[7]);  /* 0078ccf1 MOV ESI,dword ptr [EDI] */
    c->eip = 0x78ccf1u; recomp_jump(c, 0x78ccf3u); return;
}
__attribute__((noinline)) void fn_0078ccf3(X86 *RECOMP_CTX c) {
    {   /* 0078ccf3 CMP ESI,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x78ccf5u; recomp_jump(c, 0x78ccd8u); return; }  /* 0078ccf5 JNE 0x78ccd8 */
    c->eip = 0x78ccf5u; recomp_jump(c, 0x78ccf7u); return;
}
__attribute__((noinline)) void fn_0078ccf7(X86 *RECOMP_CTX c) {
    {   /* 0078ccf7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0078ccf8 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0078ccfc CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78ccfeu; recomp_jump(c, 0x78cd3au); return; }  /* 0078ccfe JE 0x78cd3a */
    c->eip = 0x78ccfeu; recomp_jump(c, 0x78cd00u); return;
}
__attribute__((noinline)) void fn_0078cd00(X86 *RECOMP_CTX c) {
    {   /* 0078cd00 DEC EBX */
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
    {   /* 0078cd01 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78cd03u; recomp_jump(c, 0x78cd32u); return; }  /* 0078cd03 JL 0x78cd32 */
    c->eip = 0x78cd03u; recomp_jump(c, 0x78cd05u); return;
}
__attribute__((noinline)) void fn_0078cd05(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0078cd05 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[1] + c->r[3] * 4u));  /* 0078cd09 MOV ESI,dword ptr [ECX + EBX*0x4] */
    {   /* 0078cd0c CALL dword ptr [ESI] */
        uint32_t t_ = rd32(c->r[6]);
        c->r[4] -= 4; wr32(c->r[4], 0x78cd0eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78cd0cu; recomp_jump(c, 0x78cd0eu); return;
}
__attribute__((noinline)) void fn_0078cd0e(X86 *RECOMP_CTX c) {
    {   /* 0078cd0e CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x78cd10u; recomp_jump(c, 0x78cd2fu); return; }  /* 0078cd10 JE 0x78cd2f */
    c->eip = 0x78cd10u; recomp_jump(c, 0x78cd12u); return;
}
__attribute__((noinline)) void fn_0078cd12(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0078cd12 MOV EDX,dword ptr [ESI + 0x8] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0078cd15 MOV dword ptr [EDX],EAX */
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0078cd17 MOV dword ptr [EDI],ESI */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0078cd19 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0078cd1d MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0078cd21 DEC EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0078cd22 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 0078cd26 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->r[7] = (c->r[6] + 0x4u);  /* 0078cd29 LEA EDI,dword ptr [ESI + 0x4] */
    wr32((c->r[1] + c->r[3] * 4u), (uint32_t)(c->r[0]));  /* 0078cd2c MOV dword ptr [ECX + EBX*0x4],EAX */
    c->eip = 0x78cd2cu; recomp_jump(c, 0x78cd2fu); return;
}
__attribute__((noinline)) void fn_0078cd2f(X86 *RECOMP_CTX c) {
    {   /* 0078cd2f DEC EBX */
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
    if (!c->eflags_sf) { c->eip = 0x78cd30u; recomp_jump(c, 0x78cd05u); return; }  /* 0078cd30 JNS 0x78cd05 */
    c->eip = 0x78cd30u; recomp_jump(c, 0x78cd32u); return;
}
__attribute__((noinline)) void fn_0078cd32(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0078cd32 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0078cd36 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78cd38u; recomp_jump(c, 0x78cd00u); return; }  /* 0078cd38 JNE 0x78cd00 */
    c->eip = 0x78cd38u; recomp_jump(c, 0x78cd3au); return;
}
__attribute__((noinline)) void fn_0078cd3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0078cd3a MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0078cd3e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x78cd3eu; recomp_jump(c, 0x78cd3fu); return;
}
__attribute__((noinline)) void fn_0078cd3f(X86 *RECOMP_CTX c) {
    {   /* 0078cd3f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x78cd41u; recomp_jump(c, 0x78cd78u); return; }  /* 0078cd41 JS 0x78cd78 */
    c->eip = 0x78cd41u; recomp_jump(c, 0x78cd43u); return;
}
__attribute__((noinline)) void fn_0078cd43(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0078cd43 MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0078cd49 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0078cd50 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0078cd53 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0078cd59 CMP ECX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x78cd5bu; recomp_jump(c, 0x78cd63u); return; }  /* 0078cd5b JNE 0x78cd63 */
    c->eip = 0x78cd5bu; recomp_jump(c, 0x78cd5du); return;
}
__attribute__((noinline)) void fn_0078cd5d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0078cd5d MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x78cd5du; recomp_jump(c, 0x78cd63u); return;
}
__attribute__((noinline)) void fn_0078cd63(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0078cd63 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0078cd67 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078cd6c PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0078cd6e SHL EAX,0x2 */
    {   /* 0078cd71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078cd72 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078cd73 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x78cd78u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x78cd73u; recomp_jump(c, 0x78cd78u); return;
}
__attribute__((noinline)) void fn_0078cd78(X86 *RECOMP_CTX c) {
    {   /* 0078cd78 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078cd79 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078cd7a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0078cd7b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078cd7e RET */
}
__attribute__((noinline)) void fn_0078cd7f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0078cd7f MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0078cd83 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0078cd87 AND EDX,0x3fffffff */
        uint32_t r_ = (c->r[2] & 0x3fffffffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078cd8d CMP EAX,EDX */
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
    if (!c->eflags_zf) { c->eip = 0x78cd8fu; recomp_jump(c, 0x78cda0u); return; }  /* 0078cd8f JNE 0x78cda0 */
    c->eip = 0x78cd8fu; recomp_jump(c, 0x78cd91u); return;
}
__attribute__((noinline)) void fn_0078cd91(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 0078cd91 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0078cd95 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078cd97 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078cd98 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x78cd9du);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x78cd98u; recomp_jump(c, 0x78cd9du); return;
}
__attribute__((noinline)) void fn_0078cd9d(X86 *RECOMP_CTX c) {
    {   /* 0078cd9d ADD ESP,0x8 */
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
    c->eip = 0x78cd9du; recomp_jump(c, 0x78cda0u); return;
}
__attribute__((noinline)) void fn_0078cda0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0078cda0 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0078cda4 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + c->r[2] * 4u), (uint32_t)(c->r[6]));  /* 0078cda8 MOV dword ptr [ECX + EDX*0x4],ESI */
    {   /* 0078cdab INC dword ptr [ESP + 0x10] */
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
    c->r[0] = rd32(c->r[7]);  /* 0078cdaf MOV EAX,dword ptr [EDI] */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0078cdb1 MOV ESI,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0078cdb4 MOV dword ptr [EAX + 0x4],EBP */
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0078cdb7 MOV dword ptr [EDI],ESI */
    c->eip = 0x78cdb9u; recomp_jump(c, 0x78ccf3u); return;  /* 0078cdb9 JMP 0x78ccf3 */
}
__attribute__((noinline)) void fn_0078cdc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0078cdc0 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0078cdc6 MOV EAX,dword ptr [ECX] */
    {   /* 0078cdc8 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078cdca PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078cdcc CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x78cdcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78cdccu; recomp_jump(c, 0x78cdcfu); return;
}
__attribute__((noinline)) void fn_0078cdcf(X86 *RECOMP_CTX c) {
    wr16((c->r[0] + 0x4u), (uint16_t)(0x8u));  /* 0078cdcf MOV word ptr [EAX + 0x4],0x8 */
    wr16((c->r[0] + 0x6u), (uint16_t)(0x1u));  /* 0078cdd5 MOV word ptr [EAX + 0x6],0x1 */
    wr32(c->r[0], (uint32_t)(0xa44454u));  /* 0078cddb MOV dword ptr [EAX],0xa44454 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078cde1 RET */
}
__attribute__((noinline)) void fn_0078cdf0(X86 *RECOMP_CTX c) {
    {   /* 0078cdf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078cdf1 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x8u);  /* 0078cdf3 LEA ECX,dword ptr [ESI + 0x8] */
    wr16((c->r[6] + 0x6u), (uint16_t)(0x1u));  /* 0078cdf6 MOV word ptr [ESI + 0x6],0x1 */
    wr32(c->r[6], (uint32_t)(0xa444e0u));  /* 0078cdfc MOV dword ptr [ESI],0xa444e0 */
    {   /* 0078ce02 CALL 0x758660 */
        c->r[4] -= 4; wr32(c->r[4], 0x78ce07u);
        recomp_call(c, 0x758660u);
    }
    c->eip = 0x78ce02u; recomp_jump(c, 0x78ce07u); return;
}
__attribute__((noinline)) void fn_0078ce07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0078ce07 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0078ce0b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0078ce0d MOV dword ptr [ESI + 0x14],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0078ce10 MOV dword ptr [ESI + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0078ce13 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(0x80000000u));  /* 0078ce17 MOV dword ptr [ESI + 0x1c],0x80000000 */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 0078ce1e MOV dword ptr [ESI + 0x20],EAX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[1]));  /* 0078ce21 MOV dword ptr [ESI + 0x24],ECX */
    c->r[0] = c->r[6];  /* 0078ce24 MOV EAX,ESI */
    {   /* 0078ce26 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0078ce27 RET 0x8 */
}
__attribute__((noinline)) void fn_0078d100(X86 *RECOMP_CTX c) {
    {   /* 0078d100 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078d101 MOV ESI,ECX */
    {   /* 0078d103 CALL 0x78d130 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d108u);
        recomp_call(c, 0x78d130u);
    }
    c->eip = 0x78d103u; recomp_jump(c, 0x78d108u); return;
}
__attribute__((noinline)) void fn_0078d108(X86 *RECOMP_CTX c) {
    {   /* 0078d108 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78d10du; recomp_jump(c, 0x78d122u); return; }  /* 0078d10d JE 0x78d122 */
    c->eip = 0x78d10du; recomp_jump(c, 0x78d10fu); return;
}
__attribute__((noinline)) void fn_0078d10f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 0078d10f MOVZX EDX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 0078d113 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0078d119 MOV EAX,dword ptr [ECX] */
    {   /* 0078d11b PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d11d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d11e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d11f CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x78d122u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d11fu; recomp_jump(c, 0x78d122u); return;
}
__attribute__((noinline)) void fn_0078d122(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0078d122 MOV EAX,ESI */
    {   /* 0078d124 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078d125 RET 0x4 */
}
__attribute__((noinline)) void fn_0078d130(X86 *RECOMP_CTX c) {
    {   /* 0078d130 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078d131 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0078d133 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0078d136 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x78d138u; recomp_jump(c, 0x78d16eu); return; }  /* 0078d138 JS 0x78d16e */
    c->eip = 0x78d138u; recomp_jump(c, 0x78d13au); return;
}
__attribute__((noinline)) void fn_0078d13a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0078d13a MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0078d140 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0078d147 MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0078d14a MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0078d150 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d152u; recomp_jump(c, 0x78d15au); return; }  /* 0078d152 JNE 0x78d15a */
    c->eip = 0x78d152u; recomp_jump(c, 0x78d154u); return;
}
__attribute__((noinline)) void fn_0078d154(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0078d154 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x78d154u; recomp_jump(c, 0x78d15au); return;
}
__attribute__((noinline)) void fn_0078d15a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 0078d15a MOV EDX,dword ptr [ESI + 0x14] */
    {   /* 0078d15d AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d162 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0078d164 SHL EAX,0x2 */
    {   /* 0078d167 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d168 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d169 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d16eu);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x78d169u; recomp_jump(c, 0x78d16eu); return;
}
__attribute__((noinline)) void fn_0078d16e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x8u);  /* 0078d16e LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0078d171 CALL 0x7586b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d176u);
        recomp_call(c, 0x7586b0u);
    }
    c->eip = 0x78d171u; recomp_jump(c, 0x78d176u); return;
}
__attribute__((noinline)) void fn_0078d176(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa01ce4u));  /* 0078d176 MOV dword ptr [ESI],0xa01ce4 */
    {   /* 0078d17c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078d17d RET */
}
__attribute__((noinline)) void fn_0078d220(X86 *RECOMP_CTX c) {
    {   /* 0078d220 SUB ESP,0x20c */
        uint32_t a_ = c->r[4], b_ = 0x20cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 0078d226 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0078d22a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb4d0fcu);  /* 0078d22b MOV ESI,dword ptr [0xb4d0fc] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0078d231 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0078d235 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d237 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x80000080u;  /* 0078d239 MOV EAX,0x80000080 */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0078d23e MOV dword ptr [ESP + 0x8],ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0078d242 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_zf) { c->eip = 0x78d246u; recomp_jump(c, 0x78d287u); return; }  /* 0078d246 JE 0x78d287 */
    c->eip = 0x78d246u; recomp_jump(c, 0x78d248u); return;
}
__attribute__((noinline)) void fn_0078d248(X86 *RECOMP_CTX c) {
    c->eip = 0x78d248u; recomp_jump(c, 0x78d250u); return;  /* 0078d248 JMP 0x78d250 */
}
__attribute__((noinline)) void fn_0078d250(X86 *RECOMP_CTX c) {
    {   /* 0078d250 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d255 CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x78d257u; recomp_jump(c, 0x78d26cu); return; }  /* 0078d257 JNE 0x78d26c */
    c->eip = 0x78d257u; recomp_jump(c, 0x78d259u); return;
}
__attribute__((noinline)) void fn_0078d259(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4u);  /* 0078d259 LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0078d25d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d25f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d260 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d265u);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x78d260u; recomp_jump(c, 0x78d265u); return;
}
__attribute__((noinline)) void fn_0078d265(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0078d265 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0078d269 ADD ESP,0x8 */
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
    c->eip = 0x78d269u; recomp_jump(c, 0x78d26cu); return;
}
__attribute__((noinline)) void fn_0078d26c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0078d26c MOV EDX,dword ptr [ESP + 0x4] */
    wr32((c->r[2] + c->r[1] * 4u), (uint32_t)(c->r[6]));  /* 0078d270 MOV dword ptr [EDX + ECX*0x4],ESI */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0078d273 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0078d277 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0078d27b INC ECX */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0078d27c MOV dword ptr [ESP + 0x8],ECX */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0078d280 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0078d283 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d285u; recomp_jump(c, 0x78d250u); return; }  /* 0078d285 JNE 0x78d250 */
    c->eip = 0x78d285u; recomp_jump(c, 0x78d287u); return;
}
__attribute__((noinline)) void fn_0078d287(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[1] + 0xffffffffu);  /* 0078d287 LEA ESI,dword ptr [ECX + -0x1] */
    {   /* 0078d28a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78d28cu; recomp_jump(c, 0x78d2ccu); return; }  /* 0078d28c JL 0x78d2cc */
    c->eip = 0x78d28cu; recomp_jump(c, 0x78d28eu); return;
}
__attribute__((noinline)) void fn_0078d28e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0078d28e MOV EDI,EDI */
    c->eip = 0x78d28eu; recomp_jump(c, 0x78d290u); return;
}
__attribute__((noinline)) void fn_0078d290(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0078d290 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[0] + c->r[6] * 4u));  /* 0078d294 MOV ECX,dword ptr [EAX + ESI*0x4] */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0078d297 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32(c->r[2]);  /* 0078d29a MOV ECX,dword ptr [EDX] */
    {   /* 0078d29c CMP word ptr [ECX + 0x4],0x0 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78d2a1u; recomp_jump(c, 0x78d2b4u); return; }  /* 0078d2a1 JE 0x78d2b4 */
    c->eip = 0x78d2a1u; recomp_jump(c, 0x78d2a3u); return;
}
__attribute__((noinline)) void fn_0078d2a3(X86 *RECOMP_CTX c) {
    {   /* 0078d2a3 DEC word ptr [ECX + 0x6] */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d2a7 CMP word ptr [ECX + 0x6],0x0 */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d2acu; recomp_jump(c, 0x78d2b4u); return; }  /* 0078d2ac JNE 0x78d2b4 */
    c->eip = 0x78d2acu; recomp_jump(c, 0x78d2aeu); return;
}
__attribute__((noinline)) void fn_0078d2ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0078d2ae MOV EAX,dword ptr [ECX] */
    {   /* 0078d2b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d2b2 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x78d2b4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d2b2u; recomp_jump(c, 0x78d2b4u); return;
}
__attribute__((noinline)) void fn_0078d2b4(X86 *RECOMP_CTX c) {
    {   /* 0078d2b4 DEC ESI */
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
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0078d2b5 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u + 0x4u));  /* 0078d2b9 MOV EDX,dword ptr [ECX + ESI*0x4 + 0x4] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0078d2bd MOV EAX,dword ptr [EDX + 0x8] */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0078d2c0 MOV dword ptr [EAX],0x0 */
    if (!c->eflags_sf) { c->eip = 0x78d2c6u; recomp_jump(c, 0x78d290u); return; }  /* 0078d2c6 JNS 0x78d290 */
    c->eip = 0x78d2c6u; recomp_jump(c, 0x78d2c8u); return;
}
__attribute__((noinline)) void fn_0078d2c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0078d2c8 MOV EAX,dword ptr [ESP + 0xc] */
    c->eip = 0x78d2c8u; recomp_jump(c, 0x78d2ccu); return;
}
__attribute__((noinline)) void fn_0078d2cc(X86 *RECOMP_CTX c) {
    {   /* 0078d2cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d2ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_sf) { c->eip = 0x78d2cfu; recomp_jump(c, 0x78d305u); return; }  /* 0078d2cf JS 0x78d305 */
    c->eip = 0x78d2cfu; recomp_jump(c, 0x78d2d1u); return;
}
__attribute__((noinline)) void fn_0078d2d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 0078d2d1 MOV ECX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->fs_base + 0x2cu));  /* 0078d2d7 MOV EDX,dword ptr FS:[0x2c] */
    c->r[1] = rd32((c->r[2] + c->r[1] * 4u));  /* 0078d2de MOV ECX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0078d2e1 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0078d2e7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d2e9u; recomp_jump(c, 0x78d2f1u); return; }  /* 0078d2e9 JNE 0x78d2f1 */
    c->eip = 0x78d2e9u; recomp_jump(c, 0x78d2ebu); return;
}
__attribute__((noinline)) void fn_0078d2eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0078d2eb MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x78d2ebu; recomp_jump(c, 0x78d2f1u); return;
}
__attribute__((noinline)) void fn_0078d2f1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[4]);  /* 0078d2f1 MOV EDX,dword ptr [ESP] */
    {   /* 0078d2f4 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d2f9 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0078d2fb SHL EAX,0x2 */
    {   /* 0078d2fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d2ff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d300 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d305u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x78d300u; recomp_jump(c, 0x78d305u); return;
}
__attribute__((noinline)) void fn_0078d305(X86 *RECOMP_CTX c) {
    {   /* 0078d305 ADD ESP,0x20c */
        uint32_t a_ = c->r[4], b_ = 0x20cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078d30b RET */
}
__attribute__((noinline)) void fn_0078d310(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4b9f4u)) & 0xffu);  /* 0078d310 MOV AL,byte ptr [0xb4b9f4] */
    {   /* 0078d315 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d317 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d318u; recomp_jump(c, 0x78d406u); return; }  /* 0078d318 JNE 0x78d406 */
    c->eip = 0x78d318u; recomp_jump(c, 0x78d31eu); return;
}
__attribute__((noinline)) void fn_0078d31e(X86 *RECOMP_CTX c) {
    {   /* 0078d31e CALL 0x78c2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d323u);
        recomp_call(c, 0x78c2c0u);
    }
    c->eip = 0x78d31eu; recomp_jump(c, 0x78d323u); return;
}
__attribute__((noinline)) void fn_0078d323(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0078d323 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0078d327 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78d329u; recomp_jump(c, 0x78d40au); return; }  /* 0078d329 JE 0x78d40a */
    c->eip = 0x78d329u; recomp_jump(c, 0x78d32fu); return;
}
__attribute__((noinline)) void fn_0078d32f(X86 *RECOMP_CTX c) {
    {   /* 0078d32f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d330 CALL 0x744e30 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d335u);
        recomp_call(c, 0x744e30u);
    }
    c->eip = 0x78d330u; recomp_jump(c, 0x78d335u); return;
}
__attribute__((noinline)) void fn_0078d335(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0078d335 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0078d339 ADD ESP,0x4 */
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
    {   /* 0078d33c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d33eu; recomp_jump(c, 0x78d35fu); return; }  /* 0078d33e JNE 0x78d35f */
    c->eip = 0x78d33eu; recomp_jump(c, 0x78d340u); return;
}
__attribute__((noinline)) void fn_0078d340(X86 *RECOMP_CTX c) {
    {   /* 0078d340 PUSH 0x330 */
        uint32_t v_ = 0x330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d345 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d34au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x78d345u; recomp_jump(c, 0x78d34au); return;
}
__attribute__((noinline)) void fn_0078d34a(X86 *RECOMP_CTX c) {
    {   /* 0078d34a ADD ESP,0x4 */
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
    {   /* 0078d34d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78d34fu; recomp_jump(c, 0x78d35du); return; }  /* 0078d34f JE 0x78d35d */
    c->eip = 0x78d34fu; recomp_jump(c, 0x78d351u); return;
}
__attribute__((noinline)) void fn_0078d351(X86 *RECOMP_CTX c) {
    {   /* 0078d351 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d353 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0078d354 MOV ECX,EAX */
    {   /* 0078d356 CALL 0x744fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d35bu);
        recomp_call(c, 0x744fe0u);
    }
    c->eip = 0x78d356u; recomp_jump(c, 0x78d35bu); return;
}
__attribute__((noinline)) void fn_0078d35b(X86 *RECOMP_CTX c) {
    c->eip = 0x78d35bu; recomp_jump(c, 0x78d35fu); return;  /* 0078d35b JMP 0x78d35f */
}
__attribute__((noinline)) void fn_0078d35d(X86 *RECOMP_CTX c) {
    {   /* 0078d35d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x78d35du; recomp_jump(c, 0x78d35fu); return;
}
__attribute__((noinline)) void fn_0078d35f(X86 *RECOMP_CTX c) {
    {   /* 0078d35f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d360 CALL 0x744fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d365u);
        recomp_call(c, 0x744fa0u);
    }
    c->eip = 0x78d360u; recomp_jump(c, 0x78d365u); return;
}
__attribute__((noinline)) void fn_0078d365(X86 *RECOMP_CTX c) {
    {   /* 0078d365 CALL 0x78c2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d36au);
        recomp_call(c, 0x78c2c0u);
    }
    c->eip = 0x78d365u; recomp_jump(c, 0x78d36au); return;
}
__attribute__((noinline)) void fn_0078d36a(X86 *RECOMP_CTX c) {
    {   /* 0078d36a PUSH 0x330 */
        uint32_t v_ = 0x330u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d36f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d374u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x78d36fu; recomp_jump(c, 0x78d374u); return;
}
__attribute__((noinline)) void fn_0078d374(X86 *RECOMP_CTX c) {
    {   /* 0078d374 ADD ESP,0x8 */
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
    {   /* 0078d377 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78d379u; recomp_jump(c, 0x78d38cu); return; }  /* 0078d379 JE 0x78d38c */
    c->eip = 0x78d379u; recomp_jump(c, 0x78d37bu); return;
}
__attribute__((noinline)) void fn_0078d37b(X86 *RECOMP_CTX c) {
    {   /* 0078d37b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d37d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0078d37e MOV ECX,EAX */
    {   /* 0078d380 CALL 0x744fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d385u);
        recomp_call(c, 0x744fe0u);
    }
    c->eip = 0x78d380u; recomp_jump(c, 0x78d385u); return;
}
__attribute__((noinline)) void fn_0078d385(X86 *RECOMP_CTX c) {
    wr32(0xb4946cu, (uint32_t)(c->r[0]));  /* 0078d385 MOV dword ptr [0xb4946c],EAX */
    c->eip = 0x78d38au; recomp_jump(c, 0x78d396u); return;  /* 0078d38a JMP 0x78d396 */
}
__attribute__((noinline)) void fn_0078d38c(X86 *RECOMP_CTX c) {
    wr32(0xb4946cu, (uint32_t)(0x0u));  /* 0078d38c MOV dword ptr [0xb4946c],0x0 */
    c->eip = 0x78d38cu; recomp_jump(c, 0x78d396u); return;
}
__attribute__((noinline)) void fn_0078d396(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0078d396 MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0078d39c MOV EAX,dword ptr [ECX] */
    {   /* 0078d39e PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d3a0 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d3a2 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x78d3a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d3a2u; recomp_jump(c, 0x78d3a5u); return;
}
__attribute__((noinline)) void fn_0078d3a5(X86 *RECOMP_CTX c) {
    {   /* 0078d3a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr16((c->r[0] + 0x4u), (uint16_t)(0x8u));  /* 0078d3a6 MOV word ptr [EAX + 0x4],0x8 */
    wr16((c->r[0] + 0x6u), (uint16_t)(0x1u));  /* 0078d3ac MOV word ptr [EAX + 0x6],0x1 */
    wr32(c->r[0], (uint32_t)(0xa44460u));  /* 0078d3b2 MOV dword ptr [EAX],0xa44460 */
    {   /* 0078d3b8 CALL 0x529020 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d3bdu);
        recomp_call(c, 0x529020u);
    }
    c->eip = 0x78d3b8u; recomp_jump(c, 0x78d3bdu); return;
}
__attribute__((noinline)) void fn_0078d3bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 0078d3bd MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32(c->r[1]);  /* 0078d3c3 MOV EDX,dword ptr [ECX] */
    {   /* 0078d3c5 ADD ESP,0x4 */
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
    {   /* 0078d3c8 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d3ca PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d3cc CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x78d3cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d3ccu; recomp_jump(c, 0x78d3cfu); return;
}
__attribute__((noinline)) void fn_0078d3cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0078d3cf MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0078d3d3 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0078d3d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d3d8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0078d3d9 MOV ECX,EAX */
    wr16((c->r[0] + 0x4u), (uint16_t)(0x28u));  /* 0078d3db MOV word ptr [EAX + 0x4],0x28 */
    {   /* 0078d3e1 CALL 0x78cdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d3e6u);
        recomp_call(c, 0x78cdf0u);
    }
    c->eip = 0x78d3e1u; recomp_jump(c, 0x78d3e6u); return;
}
__attribute__((noinline)) void fn_0078d3e6(X86 *RECOMP_CTX c) {
    {   /* 0078d3e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d3e7 CALL 0x528fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d3ecu);
        recomp_call(c, 0x528fd0u);
    }
    c->eip = 0x78d3e7u; recomp_jump(c, 0x78d3ecu); return;
}
__attribute__((noinline)) void fn_0078d3ec(X86 *RECOMP_CTX c) {
    {   /* 0078d3ec ADD ESP,0x4 */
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
    {   /* 0078d3ef CALL 0x78ccb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d3f4u);
        recomp_call(c, 0x78ccb0u);
    }
    c->eip = 0x78d3efu; recomp_jump(c, 0x78d3f4u); return;
}
__attribute__((noinline)) void fn_0078d3f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4b9f0u);  /* 0078d3f4 MOV ECX,dword ptr [0xb4b9f0] */
    c->r[0] = rd32(c->r[1]);  /* 0078d3fa MOV EAX,dword ptr [ECX] */
    {   /* 0078d3fc CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x78d3ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d3fcu; recomp_jump(c, 0x78d3ffu); return;
}
__attribute__((noinline)) void fn_0078d3ff(X86 *RECOMP_CTX c) {
    wr8(0xb4b9f4u, (uint8_t)(0x1u));  /* 0078d3ff MOV byte ptr [0xb4b9f4],0x1 */
    c->eip = 0x78d3ffu; recomp_jump(c, 0x78d406u); return;
}
__attribute__((noinline)) void fn_0078d406(X86 *RECOMP_CTX c) {
    {   /* 0078d406 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d408 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078d409 RET */
}
__attribute__((noinline)) void fn_0078d40a(X86 *RECOMP_CTX c) {
    reob_stop(c,5u,0x78d40au); return;  /* 0078d40a INT3 */
}
__attribute__((noinline)) void fn_0078d420(X86 *RECOMP_CTX c) {
    {   /* 0078d420 CMP byte ptr [0xb4b9f4],0x1 */
        uint32_t ad_ = 0xb4b9f4u;
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d427u; recomp_jump(c, 0x78d4ecu); return; }  /* 0078d427 JNE 0x78d4ec */
    c->eip = 0x78d427u; recomp_jump(c, 0x78d42du); return;
}
__attribute__((noinline)) void fn_0078d42d(X86 *RECOMP_CTX c) {
    {   /* 0078d42d CALL 0x78d220 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d432u);
        recomp_call(c, 0x78d220u);
    }
    c->eip = 0x78d42du; recomp_jump(c, 0x78d432u); return;
}
__attribute__((noinline)) void fn_0078d432(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49820u);  /* 0078d432 MOV EAX,dword ptr [0xb49820] */
    {   /* 0078d437 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78d439u; recomp_jump(c, 0x78d456u); return; }  /* 0078d439 JE 0x78d456 */
    c->eip = 0x78d439u; recomp_jump(c, 0x78d43bu); return;
}
__attribute__((noinline)) void fn_0078d43b(X86 *RECOMP_CTX c) {
    {   /* 0078d43b CMP word ptr [EAX + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 0078d440 MOV ECX,EAX */
    if (c->eflags_zf) { c->eip = 0x78d442u; recomp_jump(c, 0x78d456u); return; }  /* 0078d442 JE 0x78d456 */
    c->eip = 0x78d442u; recomp_jump(c, 0x78d444u); return;
}
__attribute__((noinline)) void fn_0078d444(X86 *RECOMP_CTX c) {
    {   /* 0078d444 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0078d447 DEC word ptr [EAX] */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d44a CMP word ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d44eu; recomp_jump(c, 0x78d456u); return; }  /* 0078d44e JNE 0x78d456 */
    c->eip = 0x78d44eu; recomp_jump(c, 0x78d450u); return;
}
__attribute__((noinline)) void fn_0078d450(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0078d450 MOV EAX,dword ptr [ECX] */
    {   /* 0078d452 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d454 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x78d456u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d454u; recomp_jump(c, 0x78d456u); return;
}
__attribute__((noinline)) void fn_0078d456(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49824u);  /* 0078d456 MOV EAX,dword ptr [0xb49824] */
    {   /* 0078d45b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb49820u, (uint32_t)(0x0u));  /* 0078d45d MOV dword ptr [0xb49820],0x0 */
    if (c->eflags_zf) { c->eip = 0x78d467u; recomp_jump(c, 0x78d484u); return; }  /* 0078d467 JE 0x78d484 */
    c->eip = 0x78d467u; recomp_jump(c, 0x78d469u); return;
}
__attribute__((noinline)) void fn_0078d469(X86 *RECOMP_CTX c) {
    {   /* 0078d469 CMP word ptr [EAX + 0x4],0x0 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 0078d46e MOV ECX,EAX */
    if (c->eflags_zf) { c->eip = 0x78d470u; recomp_jump(c, 0x78d484u); return; }  /* 0078d470 JE 0x78d484 */
    c->eip = 0x78d470u; recomp_jump(c, 0x78d472u); return;
}
__attribute__((noinline)) void fn_0078d472(X86 *RECOMP_CTX c) {
    {   /* 0078d472 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0078d475 DEC word ptr [EAX] */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d478 CMP word ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d47cu; recomp_jump(c, 0x78d484u); return; }  /* 0078d47c JNE 0x78d484 */
    c->eip = 0x78d47cu; recomp_jump(c, 0x78d47eu); return;
}
__attribute__((noinline)) void fn_0078d47e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0078d47e MOV EDX,dword ptr [ECX] */
    {   /* 0078d480 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d482 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x78d484u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d482u; recomp_jump(c, 0x78d484u); return;
}
__attribute__((noinline)) void fn_0078d484(X86 *RECOMP_CTX c) {
    wr32(0xb49824u, (uint32_t)(0x0u));  /* 0078d484 MOV dword ptr [0xb49824],0x0 */
    {   /* 0078d48e CALL 0x78c310 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d493u);
        recomp_call(c, 0x78c310u);
    }
    c->eip = 0x78d48eu; recomp_jump(c, 0x78d493u); return;
}
__attribute__((noinline)) void fn_0078d493(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 0078d493 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32(0xb54440u);  /* 0078d49a MOV EAX,dword ptr [0xb54440] */
    c->r[2] = rd32((c->r[1] + c->r[0] * 4u));  /* 0078d49f MOV EDX,dword ptr [ECX + EAX*0x4] */
    c->r[1] = rd32((c->r[2] + 0x19cu));  /* 0078d4a2 MOV ECX,dword ptr [EDX + 0x19c] */
    {   /* 0078d4a8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d4aau; recomp_jump(c, 0x78d4b2u); return; }  /* 0078d4aa JNE 0x78d4b2 */
    c->eip = 0x78d4aau; recomp_jump(c, 0x78d4acu); return;
}
__attribute__((noinline)) void fn_0078d4ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0078d4ac MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x78d4acu; recomp_jump(c, 0x78d4b2u); return;
}
__attribute__((noinline)) void fn_0078d4b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0078d4b2 MOV EAX,dword ptr [ECX] */
    {   /* 0078d4b4 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x78d4b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d4b4u; recomp_jump(c, 0x78d4b7u); return;
}
__attribute__((noinline)) void fn_0078d4b7(X86 *RECOMP_CTX c) {
    {   /* 0078d4b7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d4b9 CALL 0x744fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d4beu);
        recomp_call(c, 0x744fa0u);
    }
    c->eip = 0x78d4b9u; recomp_jump(c, 0x78d4beu); return;
}
__attribute__((noinline)) void fn_0078d4be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0078d4be MOV ECX,dword ptr [0xb4946c] */
    {   /* 0078d4c4 ADD ESP,0x4 */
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
    {   /* 0078d4c7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78d4c9u; recomp_jump(c, 0x78d4dbu); return; }  /* 0078d4c9 JE 0x78d4db */
    c->eip = 0x78d4c9u; recomp_jump(c, 0x78d4cbu); return;
}
__attribute__((noinline)) void fn_0078d4cb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0078d4cb MOV EDX,dword ptr [ECX] */
    {   /* 0078d4cd CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x78d4d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d4cdu; recomp_jump(c, 0x78d4d0u); return;
}
__attribute__((noinline)) void fn_0078d4d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0078d4d0 MOV ECX,dword ptr [0xb4946c] */
    {   /* 0078d4d6 CALL 0x744f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d4dbu);
        recomp_call(c, 0x744f50u);
    }
    c->eip = 0x78d4d6u; recomp_jump(c, 0x78d4dbu); return;
}
__attribute__((noinline)) void fn_0078d4db(X86 *RECOMP_CTX c) {
    {   /* 0078d4db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d4dd CALL 0x744e30 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d4e2u);
        recomp_call(c, 0x744e30u);
    }
    c->eip = 0x78d4ddu; recomp_jump(c, 0x78d4e2u); return;
}
__attribute__((noinline)) void fn_0078d4e2(X86 *RECOMP_CTX c) {
    {   /* 0078d4e2 ADD ESP,0x4 */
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
    wr8(0xb4b9f4u, (uint8_t)(0x0u));  /* 0078d4e5 MOV byte ptr [0xb4b9f4],0x0 */
    c->eip = 0x78d4e5u; recomp_jump(c, 0x78d4ecu); return;
}
__attribute__((noinline)) void fn_0078d4ec(X86 *RECOMP_CTX c) {
    {   /* 0078d4ec XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078d4ee RET */
}
__attribute__((noinline)) void fn_0078d4f0(X86 *RECOMP_CTX c) {
    {   /* 0078d4f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0078d4f1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0078d4f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d4f6 CALL 0x7fd7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d4fbu);
        recomp_call(c, 0x7fd7a0u);
    }
    c->eip = 0x78d4f6u; recomp_jump(c, 0x78d4fbu); return;
}
__attribute__((noinline)) void fn_0078d4fb(X86 *RECOMP_CTX c) {
    {   /* 0078d4fb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d4fc CALL 0x7fd710 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d501u);
        recomp_call(c, 0x7fd710u);
    }
    c->eip = 0x78d4fcu; recomp_jump(c, 0x78d501u); return;
}
__attribute__((noinline)) void fn_0078d501(X86 *RECOMP_CTX c) {
    {   /* 0078d501 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d502 CALL 0x7fc540 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d507u);
        recomp_call(c, 0x7fc540u);
    }
    c->eip = 0x78d502u; recomp_jump(c, 0x78d507u); return;
}
__attribute__((noinline)) void fn_0078d507(X86 *RECOMP_CTX c) {
    {   /* 0078d507 ADD ESP,0x8 */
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
    c->r[0] = c->r[4];  /* 0078d50a MOV EAX,ESP */
    c->r[1] = c->r[6];  /* 0078d50c MOV ECX,ESI */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 0078d50e MOV byte ptr [EAX],0x0 */
    {   /* 0078d511 CALL 0x7c3660 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d516u);
        recomp_call(c, 0x7c3660u);
    }
    c->eip = 0x78d511u; recomp_jump(c, 0x78d516u); return;
}
__attribute__((noinline)) void fn_0078d516(X86 *RECOMP_CTX c) {
    {   /* 0078d516 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d517 CALL 0x7fb310 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d51cu);
        recomp_call(c, 0x7fb310u);
    }
    c->eip = 0x78d517u; recomp_jump(c, 0x78d51cu); return;
}
__attribute__((noinline)) void fn_0078d51c(X86 *RECOMP_CTX c) {
    {   /* 0078d51c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d51d CALL 0x7f81f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d522u);
        recomp_call(c, 0x7f81f0u);
    }
    c->eip = 0x78d51du; recomp_jump(c, 0x78d522u); return;
}
__attribute__((noinline)) void fn_0078d522(X86 *RECOMP_CTX c) {
    {   /* 0078d522 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d523 CALL 0x7e8f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d528u);
        recomp_call(c, 0x7e8f70u);
    }
    c->eip = 0x78d523u; recomp_jump(c, 0x78d528u); return;
}
__attribute__((noinline)) void fn_0078d528(X86 *RECOMP_CTX c) {
    {   /* 0078d528 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d529 CALL 0x7f7d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d52eu);
        recomp_call(c, 0x7f7d80u);
    }
    c->eip = 0x78d529u; recomp_jump(c, 0x78d52eu); return;
}
__attribute__((noinline)) void fn_0078d52e(X86 *RECOMP_CTX c) {
    {   /* 0078d52e ADD ESP,0xc */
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
    c->r[0] = c->r[4];  /* 0078d531 MOV EAX,ESP */
    c->r[1] = c->r[6];  /* 0078d533 MOV ECX,ESI */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 0078d535 MOV byte ptr [EAX],0x1 */
    {   /* 0078d538 CALL 0x7c3660 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d53du);
        recomp_call(c, 0x7c3660u);
    }
    c->eip = 0x78d538u; recomp_jump(c, 0x78d53du); return;
}
__attribute__((noinline)) void fn_0078d53d(X86 *RECOMP_CTX c) {
    {   /* 0078d53d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[4];  /* 0078d53e MOV EAX,ESP */
    c->r[1] = c->r[6];  /* 0078d540 MOV ECX,ESI */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 0078d542 MOV byte ptr [EAX],0x0 */
    {   /* 0078d545 CALL 0x7c3660 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d54au);
        recomp_call(c, 0x7c3660u);
    }
    c->eip = 0x78d545u; recomp_jump(c, 0x78d54au); return;
}
__attribute__((noinline)) void fn_0078d54a(X86 *RECOMP_CTX c) {
    {   /* 0078d54a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d54b CALL 0x7f7bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d550u);
        recomp_call(c, 0x7f7bc0u);
    }
    c->eip = 0x78d54bu; recomp_jump(c, 0x78d550u); return;
}
__attribute__((noinline)) void fn_0078d550(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[4];  /* 0078d550 MOV EAX,ESP */
    c->r[1] = c->r[6];  /* 0078d552 MOV ECX,ESI */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 0078d554 MOV byte ptr [EAX],0x1 */
    {   /* 0078d557 CALL 0x7c3660 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d55cu);
        recomp_call(c, 0x7c3660u);
    }
    c->eip = 0x78d557u; recomp_jump(c, 0x78d55cu); return;
}
__attribute__((noinline)) void fn_0078d55c(X86 *RECOMP_CTX c) {
    {   /* 0078d55c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d55d CALL 0x7f6b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d562u);
        recomp_call(c, 0x7f6b80u);
    }
    c->eip = 0x78d55du; recomp_jump(c, 0x78d562u); return;
}
__attribute__((noinline)) void fn_0078d562(X86 *RECOMP_CTX c) {
    {   /* 0078d562 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d563 CALL 0x7f5cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d568u);
        recomp_call(c, 0x7f5cc0u);
    }
    c->eip = 0x78d563u; recomp_jump(c, 0x78d568u); return;
}
__attribute__((noinline)) void fn_0078d568(X86 *RECOMP_CTX c) {
    {   /* 0078d568 ADD ESP,0x4 */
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
    c->r[0] = c->r[4];  /* 0078d56b MOV EAX,ESP */
    c->r[1] = c->r[6];  /* 0078d56d MOV ECX,ESI */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 0078d56f MOV byte ptr [EAX],0x0 */
    {   /* 0078d572 CALL 0x7c3660 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d577u);
        recomp_call(c, 0x7c3660u);
    }
    c->eip = 0x78d572u; recomp_jump(c, 0x78d577u); return;
}
__attribute__((noinline)) void fn_0078d577(X86 *RECOMP_CTX c) {
    {   /* 0078d577 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d578 CALL 0x7f5a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d57du);
        recomp_call(c, 0x7f5a80u);
    }
    c->eip = 0x78d578u; recomp_jump(c, 0x78d57du); return;
}
__attribute__((noinline)) void fn_0078d57d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[4];  /* 0078d57d MOV EAX,ESP */
    c->r[1] = c->r[6];  /* 0078d57f MOV ECX,ESI */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 0078d581 MOV byte ptr [EAX],0x1 */
    {   /* 0078d584 CALL 0x7c3660 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d589u);
        recomp_call(c, 0x7c3660u);
    }
    c->eip = 0x78d584u; recomp_jump(c, 0x78d589u); return;
}
__attribute__((noinline)) void fn_0078d589(X86 *RECOMP_CTX c) {
    {   /* 0078d589 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d58a CALL 0x7f4790 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d58fu);
        recomp_call(c, 0x7f4790u);
    }
    c->eip = 0x78d58au; recomp_jump(c, 0x78d58fu); return;
}
__attribute__((noinline)) void fn_0078d58f(X86 *RECOMP_CTX c) {
    {   /* 0078d58f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d590 CALL 0x7e9000 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d595u);
        recomp_call(c, 0x7e9000u);
    }
    c->eip = 0x78d590u; recomp_jump(c, 0x78d595u); return;
}
__attribute__((noinline)) void fn_0078d595(X86 *RECOMP_CTX c) {
    {   /* 0078d595 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d596 CALL 0x7f3860 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d59bu);
        recomp_call(c, 0x7f3860u);
    }
    c->eip = 0x78d596u; recomp_jump(c, 0x78d59bu); return;
}
__attribute__((noinline)) void fn_0078d59b(X86 *RECOMP_CTX c) {
    {   /* 0078d59b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d59c CALL 0x7f1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5a1u);
        recomp_call(c, 0x7f1a00u);
    }
    c->eip = 0x78d59cu; recomp_jump(c, 0x78d5a1u); return;
}
__attribute__((noinline)) void fn_0078d5a1(X86 *RECOMP_CTX c) {
    {   /* 0078d5a1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5a3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5a6 CALL 0x7f1910 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5abu);
        recomp_call(c, 0x7f1910u);
    }
    c->eip = 0x78d5a6u; recomp_jump(c, 0x78d5abu); return;
}
__attribute__((noinline)) void fn_0078d5ab(X86 *RECOMP_CTX c) {
    {   /* 0078d5ab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5ac CALL 0x7f0db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5b1u);
        recomp_call(c, 0x7f0db0u);
    }
    c->eip = 0x78d5acu; recomp_jump(c, 0x78d5b1u); return;
}
__attribute__((noinline)) void fn_0078d5b1(X86 *RECOMP_CTX c) {
    {   /* 0078d5b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5b2 CALL 0x7f0010 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5b7u);
        recomp_call(c, 0x7f0010u);
    }
    c->eip = 0x78d5b2u; recomp_jump(c, 0x78d5b7u); return;
}
__attribute__((noinline)) void fn_0078d5b7(X86 *RECOMP_CTX c) {
    {   /* 0078d5b7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5b8 CALL 0x7ef7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5bdu);
        recomp_call(c, 0x7ef7a0u);
    }
    c->eip = 0x78d5b8u; recomp_jump(c, 0x78d5bdu); return;
}
__attribute__((noinline)) void fn_0078d5bd(X86 *RECOMP_CTX c) {
    {   /* 0078d5bd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5be CALL 0x7ef460 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5c3u);
        recomp_call(c, 0x7ef460u);
    }
    c->eip = 0x78d5beu; recomp_jump(c, 0x78d5c3u); return;
}
__attribute__((noinline)) void fn_0078d5c3(X86 *RECOMP_CTX c) {
    {   /* 0078d5c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5c4 CALL 0x7eec70 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5c9u);
        recomp_call(c, 0x7eec70u);
    }
    c->eip = 0x78d5c4u; recomp_jump(c, 0x78d5c9u); return;
}
__attribute__((noinline)) void fn_0078d5c9(X86 *RECOMP_CTX c) {
    {   /* 0078d5c9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5ca CALL 0x7edf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5cfu);
        recomp_call(c, 0x7edf10u);
    }
    c->eip = 0x78d5cau; recomp_jump(c, 0x78d5cfu); return;
}
__attribute__((noinline)) void fn_0078d5cf(X86 *RECOMP_CTX c) {
    {   /* 0078d5cf PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5d1 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5d4 CALL 0x7f1910 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5d9u);
        recomp_call(c, 0x7f1910u);
    }
    c->eip = 0x78d5d4u; recomp_jump(c, 0x78d5d9u); return;
}
__attribute__((noinline)) void fn_0078d5d9(X86 *RECOMP_CTX c) {
    {   /* 0078d5d9 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d5dc PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5de PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5e1 CALL 0x7f1910 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5e6u);
        recomp_call(c, 0x7f1910u);
    }
    c->eip = 0x78d5e1u; recomp_jump(c, 0x78d5e6u); return;
}
__attribute__((noinline)) void fn_0078d5e6(X86 *RECOMP_CTX c) {
    {   /* 0078d5e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5e7 CALL 0x7ed400 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5ecu);
        recomp_call(c, 0x7ed400u);
    }
    c->eip = 0x78d5e7u; recomp_jump(c, 0x78d5ecu); return;
}
__attribute__((noinline)) void fn_0078d5ec(X86 *RECOMP_CTX c) {
    {   /* 0078d5ec PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5ed CALL 0x7ec700 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5f2u);
        recomp_call(c, 0x7ec700u);
    }
    c->eip = 0x78d5edu; recomp_jump(c, 0x78d5f2u); return;
}
__attribute__((noinline)) void fn_0078d5f2(X86 *RECOMP_CTX c) {
    {   /* 0078d5f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5f3 CALL 0x7ebe20 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5f8u);
        recomp_call(c, 0x7ebe20u);
    }
    c->eip = 0x78d5f3u; recomp_jump(c, 0x78d5f8u); return;
}
__attribute__((noinline)) void fn_0078d5f8(X86 *RECOMP_CTX c) {
    {   /* 0078d5f8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5f9 CALL 0x7eb030 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d5feu);
        recomp_call(c, 0x7eb030u);
    }
    c->eip = 0x78d5f9u; recomp_jump(c, 0x78d5feu); return;
}
__attribute__((noinline)) void fn_0078d5fe(X86 *RECOMP_CTX c) {
    {   /* 0078d5fe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d5ff CALL 0x7eaa70 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d604u);
        recomp_call(c, 0x7eaa70u);
    }
    c->eip = 0x78d5ffu; recomp_jump(c, 0x78d604u); return;
}
__attribute__((noinline)) void fn_0078d604(X86 *RECOMP_CTX c) {
    {   /* 0078d604 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d605 CALL 0x7e9d40 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d60au);
        recomp_call(c, 0x7e9d40u);
    }
    c->eip = 0x78d605u; recomp_jump(c, 0x78d60au); return;
}
__attribute__((noinline)) void fn_0078d60a(X86 *RECOMP_CTX c) {
    {   /* 0078d60a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d60b CALL 0x7e9090 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d610u);
        recomp_call(c, 0x7e9090u);
    }
    c->eip = 0x78d60bu; recomp_jump(c, 0x78d610u); return;
}
__attribute__((noinline)) void fn_0078d610(X86 *RECOMP_CTX c) {
    {   /* 0078d610 ADD ESP,0x28 */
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
    {   /* 0078d613 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078d614 RET */
}
__attribute__((noinline)) void fn_0078d620(X86 *RECOMP_CTX c) {
    {   /* 0078d620 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078d621 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0078d623 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0078d626 MOV EAX,dword ptr [ECX] */
    {   /* 0078d628 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 0078d62a LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 0078d62e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d62f CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x78d632u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d62fu; recomp_jump(c, 0x78d632u); return;
}
__attribute__((noinline)) void fn_0078d632(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0078d632 MOV EAX,ESI */
    {   /* 0078d634 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078d635 RET 0x4 */
}
__attribute__((noinline)) void fn_0078d640(X86 *RECOMP_CTX c) {
    {   /* 0078d640 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0078d641 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0078d645 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d647 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d648 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0078d649 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0078d64b MOV ESI,dword ptr [EDI + 0x8] */
    if (c->eflags_zf) { c->eip = 0x78d64eu; recomp_jump(c, 0x78d66cu); return; }  /* 0078d64e JE 0x78d66c */
    c->eip = 0x78d64eu; recomp_jump(c, 0x78d650u); return;
}
__attribute__((noinline)) void fn_0078d650(X86 *RECOMP_CTX c) {
    {   /* 0078d650 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(c->r[6]);  /* 0078d651 MOV EBP,dword ptr [ESI] */
    {   /* 0078d653 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d654 CALL 0x759050 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d659u);
        recomp_call(c, 0x759050u);
    }
    c->eip = 0x78d654u; recomp_jump(c, 0x78d659u); return;
}
__attribute__((noinline)) void fn_0078d659(X86 *RECOMP_CTX c) {
    {   /* 0078d659 ADD ESP,0x4 */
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
    {   /* 0078d65c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d65d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0078d65e MOV ECX,ESI */
    {   /* 0078d660 CALL dword ptr [EBP + 0xc] */
        uint32_t t_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x78d663u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d660u; recomp_jump(c, 0x78d663u); return;
}
__attribute__((noinline)) void fn_0078d663(X86 *RECOMP_CTX c) {
    {   /* 0078d663 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[7];  /* 0078d664 MOV EAX,EDI */
    {   /* 0078d666 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078d667 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078d668 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078d669 RET 0x4 */
}
__attribute__((noinline)) void fn_0078d66c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0078d66c MOV EAX,dword ptr [ESI] */
    {   /* 0078d66e PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d670 PUSH 0xa44530 */
        uint32_t v_ = 0xa44530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0078d675 MOV ECX,ESI */
    {   /* 0078d677 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x78d67au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d677u; recomp_jump(c, 0x78d67au); return;
}
__attribute__((noinline)) void fn_0078d67a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0078d67a MOV EAX,EDI */
    {   /* 0078d67c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078d67d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078d67e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078d67f RET 0x4 */
}
__attribute__((noinline)) void fn_0078d690(X86 *RECOMP_CTX c) {
    {   /* 0078d690 SUB ESP,0x404 */
        uint32_t a_ = c->r[4], b_ = 0x404u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad3404u);  /* 0078d696 MOV EAX,dword ptr [0xad3404] */
    {   /* 0078d69b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d69c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x408u), (uint32_t)(c->r[0]));  /* 0078d69d MOV dword ptr [ESP + 0x408],EAX */
    c->r[0] = rd32((c->r[4] + 0x410u));  /* 0078d6a4 MOV EAX,dword ptr [ESP + 0x410] */
    {   /* 0078d6ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d6ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d6ad PUSH 0x9ec034 */
        uint32_t v_ = 0x9ec034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078d6b2 MOV ESI,ECX */
    c->r[1] = (c->r[4] + 0x14u);  /* 0078d6b4 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0078d6b8 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d6bd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d6be CALL 0x758f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d6c3u);
        recomp_call(c, 0x758f70u);
    }
    c->eip = 0x78d6beu; recomp_jump(c, 0x78d6c3u); return;
}
__attribute__((noinline)) void fn_0078d6c3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0078d6c3 MOV EDI,dword ptr [ESI + 0x8] */
    c->r[3] = rd32(c->r[7]);  /* 0078d6c6 MOV EBX,dword ptr [EDI] */
    c->r[2] = (c->r[4] + 0x1cu);  /* 0078d6c8 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0078d6cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d6cd CALL 0x759050 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d6d2u);
        recomp_call(c, 0x759050u);
    }
    c->eip = 0x78d6cdu; recomp_jump(c, 0x78d6d2u); return;
}
__attribute__((noinline)) void fn_0078d6d2(X86 *RECOMP_CTX c) {
    {   /* 0078d6d2 ADD ESP,0x14 */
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
    {   /* 0078d6d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x10u);  /* 0078d6d6 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0078d6da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0078d6db MOV ECX,EDI */
    {   /* 0078d6dd CALL dword ptr [EBX + 0xc] */
        uint32_t t_ = rd32((c->r[3] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x78d6e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d6ddu; recomp_jump(c, 0x78d6e0u); return;
}
__attribute__((noinline)) void fn_0078d6e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40cu));  /* 0078d6e0 MOV ECX,dword ptr [ESP + 0x40c] */
    {   /* 0078d6e7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0078d6e8 MOV EAX,ESI */
    {   /* 0078d6ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078d6eb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0078d6ec CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x78d6f1u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x78d6ecu; recomp_jump(c, 0x78d6f1u); return;
}
__attribute__((noinline)) void fn_0078d6f1(X86 *RECOMP_CTX c) {
    {   /* 0078d6f1 ADD ESP,0x404 */
        uint32_t a_ = c->r[4], b_ = 0x404u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078d6f7 RET 0x4 */
}
__attribute__((noinline)) void fn_0078d700(X86 *RECOMP_CTX c) {
    {   /* 0078d700 SUB ESP,0x404 */
        uint32_t a_ = c->r[4], b_ = 0x404u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad3404u);  /* 0078d706 MOV EAX,dword ptr [0xad3404] */
    {   /* 0078d70b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d70c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x408u), (uint32_t)(c->r[0]));  /* 0078d70d MOV dword ptr [ESP + 0x408],EAX */
    c->r[0] = rd32((c->r[4] + 0x410u));  /* 0078d714 MOV EAX,dword ptr [ESP + 0x410] */
    {   /* 0078d71b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d71c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d71d PUSH 0x9fc3b4 */
        uint32_t v_ = 0x9fc3b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078d722 MOV ESI,ECX */
    c->r[1] = (c->r[4] + 0x14u);  /* 0078d724 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0078d728 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d72d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d72e CALL 0x758f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d733u);
        recomp_call(c, 0x758f70u);
    }
    c->eip = 0x78d72eu; recomp_jump(c, 0x78d733u); return;
}
__attribute__((noinline)) void fn_0078d733(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0078d733 MOV EDI,dword ptr [ESI + 0x8] */
    c->r[3] = rd32(c->r[7]);  /* 0078d736 MOV EBX,dword ptr [EDI] */
    c->r[2] = (c->r[4] + 0x1cu);  /* 0078d738 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0078d73c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d73d CALL 0x759050 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d742u);
        recomp_call(c, 0x759050u);
    }
    c->eip = 0x78d73du; recomp_jump(c, 0x78d742u); return;
}
__attribute__((noinline)) void fn_0078d742(X86 *RECOMP_CTX c) {
    {   /* 0078d742 ADD ESP,0x14 */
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
    {   /* 0078d745 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x10u);  /* 0078d746 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0078d74a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0078d74b MOV ECX,EDI */
    {   /* 0078d74d CALL dword ptr [EBX + 0xc] */
        uint32_t t_ = rd32((c->r[3] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x78d750u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d74du; recomp_jump(c, 0x78d750u); return;
}
__attribute__((noinline)) void fn_0078d750(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40cu));  /* 0078d750 MOV ECX,dword ptr [ESP + 0x40c] */
    {   /* 0078d757 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0078d758 MOV EAX,ESI */
    {   /* 0078d75a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078d75b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0078d75c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x78d761u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x78d75cu; recomp_jump(c, 0x78d761u); return;
}
__attribute__((noinline)) void fn_0078d761(X86 *RECOMP_CTX c) {
    {   /* 0078d761 ADD ESP,0x404 */
        uint32_t a_ = c->r[4], b_ = 0x404u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078d767 RET 0x4 */
}
__attribute__((noinline)) void fn_0078d840(X86 *RECOMP_CTX c) {
    {   /* 0078d840 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078d841 MOV ESI,ECX */
    wr16((c->r[6] + 0x6u), (uint16_t)(0x1u));  /* 0078d843 MOV word ptr [ESI + 0x6],0x1 */
    wr32(c->r[6], (uint32_t)(0xa44548u));  /* 0078d849 MOV dword ptr [ESI],0xa44548 */
    c->r[1] = rd32(0xb49468u);  /* 0078d84f MOV ECX,dword ptr [0xb49468] */
    c->r[0] = rd32(c->r[1]);  /* 0078d855 MOV EAX,dword ptr [ECX] */
    {   /* 0078d857 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d859 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d85b CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x78d85eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d85bu; recomp_jump(c, 0x78d85eu); return;
}
__attribute__((noinline)) void fn_0078d85e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0078d85e MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0078d862 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0078d866 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0078d867 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0078d86b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d86c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0078d86d MOV ECX,EAX */
    wr16((c->r[0] + 0x4u), (uint16_t)(0x1cu));  /* 0078d86f MOV word ptr [EAX + 0x4],0x1c */
    {   /* 0078d875 CALL 0x7e7cf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78d87au);
        recomp_call(c, 0x7e7cf0u);
    }
    c->eip = 0x78d875u; recomp_jump(c, 0x78d87au); return;
}
__attribute__((noinline)) void fn_0078d87a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0078d87a MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = c->r[6];  /* 0078d87d MOV EAX,ESI */
    {   /* 0078d87f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0078d880 RET 0xc */
}
__attribute__((noinline)) void fn_0078d890(X86 *RECOMP_CTX c) {
    {   /* 0078d890 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078d891 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0078d893 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0078d896 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa44548u));  /* 0078d898 MOV dword ptr [ESI],0xa44548 */
    if (c->eflags_zf) { c->eip = 0x78d89eu; recomp_jump(c, 0x78d8b8u); return; }  /* 0078d89e JE 0x78d8b8 */
    c->eip = 0x78d89eu; recomp_jump(c, 0x78d8a0u); return;
}
__attribute__((noinline)) void fn_0078d8a0(X86 *RECOMP_CTX c) {
    {   /* 0078d8a0 CMP word ptr [ECX + 0x4],0x0 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78d8a5u; recomp_jump(c, 0x78d8b8u); return; }  /* 0078d8a5 JE 0x78d8b8 */
    c->eip = 0x78d8a5u; recomp_jump(c, 0x78d8a7u); return;
}
__attribute__((noinline)) void fn_0078d8a7(X86 *RECOMP_CTX c) {
    {   /* 0078d8a7 DEC word ptr [ECX + 0x6] */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078d8ab CMP word ptr [ECX + 0x6],0x0 */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78d8b0u; recomp_jump(c, 0x78d8b8u); return; }  /* 0078d8b0 JNE 0x78d8b8 */
    c->eip = 0x78d8b0u; recomp_jump(c, 0x78d8b2u); return;
}
__attribute__((noinline)) void fn_0078d8b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0078d8b2 MOV EAX,dword ptr [ECX] */
    {   /* 0078d8b4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078d8b6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x78d8b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78d8b6u; recomp_jump(c, 0x78d8b8u); return;
}
__attribute__((noinline)) void fn_0078d8b8(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa01ce4u));  /* 0078d8b8 MOV dword ptr [ESI],0xa01ce4 */
    {   /* 0078d8be POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078d8bf RET */
}
__attribute__((noinline)) void fn_0078daa0(X86 *RECOMP_CTX c) {
    {   /* 0078daa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078daa1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0078daa3 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0078daa6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa44548u));  /* 0078daa8 MOV dword ptr [ESI],0xa44548 */
    if (c->eflags_zf) { c->eip = 0x78daaeu; recomp_jump(c, 0x78dac8u); return; }  /* 0078daae JE 0x78dac8 */
    c->eip = 0x78daaeu; recomp_jump(c, 0x78dab0u); return;
}
__attribute__((noinline)) void fn_0078dab0(X86 *RECOMP_CTX c) {
    {   /* 0078dab0 CMP word ptr [ECX + 0x4],0x0 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78dab5u; recomp_jump(c, 0x78dac8u); return; }  /* 0078dab5 JE 0x78dac8 */
    c->eip = 0x78dab5u; recomp_jump(c, 0x78dab7u); return;
}
__attribute__((noinline)) void fn_0078dab7(X86 *RECOMP_CTX c) {
    {   /* 0078dab7 DEC word ptr [ECX + 0x6] */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078dabb CMP word ptr [ECX + 0x6],0x0 */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78dac0u; recomp_jump(c, 0x78dac8u); return; }  /* 0078dac0 JNE 0x78dac8 */
    c->eip = 0x78dac0u; recomp_jump(c, 0x78dac2u); return;
}
__attribute__((noinline)) void fn_0078dac2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0078dac2 MOV EAX,dword ptr [ECX] */
    {   /* 0078dac4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078dac6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x78dac8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78dac6u; recomp_jump(c, 0x78dac8u); return;
}
__attribute__((noinline)) void fn_0078dac8(X86 *RECOMP_CTX c) {
    {   /* 0078dac8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa01ce4u));  /* 0078dacd MOV dword ptr [ESI],0xa01ce4 */
    if (c->eflags_zf) { c->eip = 0x78dad3u; recomp_jump(c, 0x78dae8u); return; }  /* 0078dad3 JE 0x78dae8 */
    c->eip = 0x78dad3u; recomp_jump(c, 0x78dad5u); return;
}
__attribute__((noinline)) void fn_0078dad5(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x4u)));  /* 0078dad5 MOVZX EAX,word ptr [ESI + 0x4] */
    c->r[1] = rd32(0xb49468u);  /* 0078dad9 MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32(c->r[1]);  /* 0078dadf MOV EDX,dword ptr [ECX] */
    {   /* 0078dae1 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078dae3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078dae4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078dae5 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x78dae8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78dae5u; recomp_jump(c, 0x78dae8u); return;
}
__attribute__((noinline)) void fn_0078dae8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0078dae8 MOV EAX,ESI */
    {   /* 0078daea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078daeb RET 0x4 */
}
__attribute__((noinline)) void fn_0078dfb0(X86 *RECOMP_CTX c) {
    {   /* 0078dfb0 CMP word ptr [ECX + 0x4],0x0 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78dfb5u; recomp_jump(c, 0x78dfbbu); return; }  /* 0078dfb5 JE 0x78dfbb */
    c->eip = 0x78dfb5u; recomp_jump(c, 0x78dfb7u); return;
}
__attribute__((noinline)) void fn_0078dfb7(X86 *RECOMP_CTX c) {
    {   /* 0078dfb7 INC word ptr [ECX + 0x6] */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x78dfb7u; recomp_jump(c, 0x78dfbbu); return;
}
__attribute__((noinline)) void fn_0078dfbb(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078dfbb RET */
}
__attribute__((noinline)) void fn_0078dfc0(X86 *RECOMP_CTX c) {
    {   /* 0078dfc0 CMP word ptr [ECX + 0x4],0x0 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78dfc5u; recomp_jump(c, 0x78dfd8u); return; }  /* 0078dfc5 JE 0x78dfd8 */
    c->eip = 0x78dfc5u; recomp_jump(c, 0x78dfc7u); return;
}
__attribute__((noinline)) void fn_0078dfc7(X86 *RECOMP_CTX c) {
    {   /* 0078dfc7 DEC word ptr [ECX + 0x6] */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078dfcb CMP word ptr [ECX + 0x6],0x0 */
        uint32_t ad_ = (c->r[1] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78dfd0u; recomp_jump(c, 0x78dfd8u); return; }  /* 0078dfd0 JNE 0x78dfd8 */
    c->eip = 0x78dfd0u; recomp_jump(c, 0x78dfd2u); return;
}
__attribute__((noinline)) void fn_0078dfd2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0078dfd2 MOV EAX,dword ptr [ECX] */
    {   /* 0078dfd4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078dfd6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x78dfd8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78dfd6u; recomp_jump(c, 0x78dfd8u); return;
}
__attribute__((noinline)) void fn_0078dfd8(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0078dfd8 RET */
}
__attribute__((noinline)) void fn_0078dfe0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x48u));  /* 0078dfe0 MOV EDX,dword ptr [ECX + 0x48] */
    {   /* 0078dfe3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078dfe4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078dfe6 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078dfe8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0078dfe9 MOV EDI,dword ptr [ESP + 0xc] */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x78dfedu; recomp_jump(c, 0x78dffeu); return; }  /* 0078dfed JLE 0x78dffe */
    c->eip = 0x78dfedu; recomp_jump(c, 0x78dfefu); return;
}
__attribute__((noinline)) void fn_0078dfef(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0x44u));  /* 0078dfef MOV ESI,dword ptr [ECX + 0x44] */
    c->eip = 0x78dfefu; recomp_jump(c, 0x78dff2u); return;
}
__attribute__((noinline)) void fn_0078dff2(X86 *RECOMP_CTX c) {
    {   /* 0078dff2 CMP dword ptr [ESI],EDI */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x78dff4u; recomp_jump(c, 0x78e03bu); return; }  /* 0078dff4 JE 0x78e03b */
    c->eip = 0x78dff4u; recomp_jump(c, 0x78dff6u); return;
}
__attribute__((noinline)) void fn_0078dff6(X86 *RECOMP_CTX c) {
    {   /* 0078dff6 INC EAX */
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
    {   /* 0078dff7 ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    {   /* 0078dffa CMP EAX,EDX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78dffcu; recomp_jump(c, 0x78dff2u); return; }  /* 0078dffc JL 0x78dff2 */
    c->eip = 0x78dffcu; recomp_jump(c, 0x78dffeu); return;
}
__attribute__((noinline)) void fn_0078dffe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4cu));  /* 0078dffe MOV EAX,dword ptr [ECX + 0x4c] */
    c->r[6] = (c->r[1] + 0x44u);  /* 0078e001 LEA ESI,dword ptr [ECX + 0x44] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0078e004 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0078e007 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078e00c CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x78e00eu; recomp_jump(c, 0x78e01bu); return; }  /* 0078e00e JNE 0x78e01b */
    c->eip = 0x78e00eu; recomp_jump(c, 0x78e010u); return;
}
__attribute__((noinline)) void fn_0078e010(X86 *RECOMP_CTX c) {
    {   /* 0078e010 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e012 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e013 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x78e018u);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x78e013u; recomp_jump(c, 0x78e018u); return;
}
__attribute__((noinline)) void fn_0078e018(X86 *RECOMP_CTX c) {
    {   /* 0078e018 ADD ESP,0x8 */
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
    c->eip = 0x78e018u; recomp_jump(c, 0x78e01bu); return;
}
__attribute__((noinline)) void fn_0078e01b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0078e01b MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 0078e01e MOV EDX,dword ptr [ESI] */
    c->r[0] = c->r[1];  /* 0078e020 MOV EAX,ECX */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0078e022 SHL EAX,0x4 */
    {   /* 0078e025 ADD EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0078e027 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0078e02b INC ECX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0078e02c MOV dword ptr [ESI + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0078e02f MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0078e033 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0078e036 MOV dword ptr [EAX + 0xc],EDX */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0078e039 MOV dword ptr [EAX],EDI */
    c->eip = 0x78e039u; recomp_jump(c, 0x78e03bu); return;
}
__attribute__((noinline)) void fn_0078e03b(X86 *RECOMP_CTX c) {
    {   /* 0078e03b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078e03c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0078e03d RET 0xc */
}
__attribute__((noinline)) void fn_0078e040(X86 *RECOMP_CTX c) {
    {   /* 0078e040 SUB ESP,0x10 */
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
    {   /* 0078e043 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e044 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e045 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x48u));  /* 0078e046 MOV ESI,dword ptr [ECX + 0x48] */
    {   /* 0078e049 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078e04b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078e04d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x78e04eu; recomp_jump(c, 0x78e06cu); return; }  /* 0078e04e JLE 0x78e06c */
    c->eip = 0x78e04eu; recomp_jump(c, 0x78e050u); return;
}
__attribute__((noinline)) void fn_0078e050(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x44u));  /* 0078e050 MOV EDI,dword ptr [ECX + 0x44] */
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 0078e053 MOV EBX,dword ptr [ESP + 0x28] */
    c->r[2] = c->r[7];  /* 0078e057 MOV EDX,EDI */
    c->r[4] = c->r[4];  /* 0078e059 LEA ESP,dword ptr [ESP] */
    c->eip = 0x78e059u; recomp_jump(c, 0x78e060u); return;
}
__attribute__((noinline)) void fn_0078e060(X86 *RECOMP_CTX c) {
    {   /* 0078e060 CMP dword ptr [EDX],EBX */
        uint32_t ad_ = c->r[2];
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
    if (c->eflags_zf) { c->eip = 0x78e062u; recomp_jump(c, 0x78e087u); return; }  /* 0078e062 JE 0x78e087 */
    c->eip = 0x78e062u; recomp_jump(c, 0x78e064u); return;
}
__attribute__((noinline)) void fn_0078e064(X86 *RECOMP_CTX c) {
    {   /* 0078e064 INC EAX */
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
    {   /* 0078e065 ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    {   /* 0078e068 CMP EAX,ESI */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x78e06au; recomp_jump(c, 0x78e060u); return; }  /* 0078e06a JL 0x78e060 */
    c->eip = 0x78e06au; recomp_jump(c, 0x78e06cu); return;
}
__attribute__((noinline)) void fn_0078e06c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0078e06c MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0078e070 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078e071 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078e072 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0078e073 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0078e079 MOV dword ptr [EAX + 0x4],0x0 */
    {   /* 0078e080 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0078e081 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0078e084 RET 0x8 */
}
__attribute__((noinline)) void fn_0078e087(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0078e087 MOV EDX,EAX */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0078e089 SHL EDX,0x4 */
    {   /* 0078e08c ADD EDI,EDX */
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
    c->r[6] = rd32(c->r[7]);  /* 0078e08e MOV ESI,dword ptr [EDI] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0078e090 MOV dword ptr [ESP + 0x10],ESI */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0078e094 MOV ESI,dword ptr [EDI + 0x4] */
    c->r[3] = rd32((c->r[7] + 0x8u));  /* 0078e097 MOV EBX,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0078e09a MOV dword ptr [ESP + 0x14],ESI */
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 0078e09e MOV ESI,dword ptr [EDI + 0xc] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0078e0a1 MOV dword ptr [ESP + 0x1c],ESI */
    c->r[6] = rd32((c->r[1] + 0x48u));  /* 0078e0a5 MOV ESI,dword ptr [ECX + 0x48] */
    {   /* 0078e0a8 DEC ESI */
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
    c->r[7] = c->r[6];  /* 0078e0a9 MOV EDI,ESI */
    {   /* 0078e0ab CMP EAX,EDI */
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
    wr32((c->r[1] + 0x48u), (uint32_t)(c->r[6]));  /* 0078e0ad MOV dword ptr [ECX + 0x48],ESI */
    c->r[6] = c->r[0];  /* 0078e0b0 MOV ESI,EAX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x78e0b2u; recomp_jump(c, 0x78e0ddu); return; }  /* 0078e0b2 JGE 0x78e0dd */
    c->eip = 0x78e0b2u; recomp_jump(c, 0x78e0b4u); return;
}
__attribute__((noinline)) void fn_0078e0b4(X86 *RECOMP_CTX c) {
L_0078e0b4: ;
    c->r[0] = rd32((c->r[1] + 0x44u));  /* 0078e0b4 MOV EAX,dword ptr [ECX + 0x44] */
    {   /* 0078e0b7 ADD EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[7] = (c->r[0] + 0x10u);  /* 0078e0b9 LEA EDI,dword ptr [EAX + 0x10] */
    c->r[5] = rd32(c->r[7]);  /* 0078e0bc MOV EBP,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0078e0be MOV dword ptr [EAX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0078e0c0 MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0078e0c3 MOV dword ptr [EAX + 0x4],EBP */
    c->r[5] = rd32((c->r[7] + 0x8u));  /* 0078e0c6 MOV EBP,dword ptr [EDI + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[5]));  /* 0078e0c9 MOV dword ptr [EAX + 0x8],EBP */
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 0078e0cc MOV EDI,dword ptr [EDI + 0xc] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[7]));  /* 0078e0cf MOV dword ptr [EAX + 0xc],EDI */
    c->r[0] = rd32((c->r[1] + 0x48u));  /* 0078e0d2 MOV EAX,dword ptr [ECX + 0x48] */
    {   /* 0078e0d5 INC ESI */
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
    {   /* 0078e0d6 ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    {   /* 0078e0d9 CMP ESI,EAX */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0078e0b4u); }  /* 0078e0db JL 0x78e0b4 */
    c->eip = 0x78e0dbu; recomp_jump(c, 0x78e0ddu); return;
}
__attribute__((noinline)) void fn_0078e0dd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0078e0dd MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0078e0e1 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0078e0e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078e0e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078e0e7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0078e0e8 MOV dword ptr [EAX],EBX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0078e0ea MOV dword ptr [EAX + 0x4],ECX */
    {   /* 0078e0ed POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0078e0ee ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0078e0f1 RET 0x8 */
}
__attribute__((noinline)) void fn_0078e100(X86 *RECOMP_CTX c) {
    {   /* 0078e100 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e101 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0078e102 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32(c->r[7]);  /* 0078e106 MOV EAX,dword ptr [EDI] */
    c->r[6] = c->r[1];  /* 0078e108 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0078e10a MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0078e10d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e10e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e110 PUSH 0xa1eb34 */
        uint32_t v_ = 0xa1eb34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0078e115 MOV ECX,EDI */
    {   /* 0078e117 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x78e11au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78e117u; recomp_jump(c, 0x78e11au); return;
}
__attribute__((noinline)) void fn_0078e11a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0078e11a MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 0078e11d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x78e11fu; recomp_jump(c, 0x78e143u); return; }  /* 0078e11f JS 0x78e143 */
    c->eip = 0x78e11fu; recomp_jump(c, 0x78e121u); return;
}
__attribute__((noinline)) void fn_0078e121(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0078e121 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[2] = rd32(c->r[7]);  /* 0078e124 MOV EDX,dword ptr [EDI] */
    {   /* 0078e126 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 0078e12b SHL EAX,0x3 */
    {   /* 0078e12e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0078e12f MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 0078e132 SHL EAX,0x3 */
    {   /* 0078e135 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e136 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e137 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e139 PUSH 0xa445a0 */
        uint32_t v_ = 0xa445a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0078e13e MOV ECX,EDI */
    {   /* 0078e140 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x78e143u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78e140u; recomp_jump(c, 0x78e143u); return;
}
__attribute__((noinline)) void fn_0078e143(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4cu));  /* 0078e143 MOV EAX,dword ptr [ESI + 0x4c] */
    {   /* 0078e146 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x78e148u; recomp_jump(c, 0x78e16cu); return; }  /* 0078e148 JS 0x78e16c */
    c->eip = 0x78e148u; recomp_jump(c, 0x78e14au); return;
}
__attribute__((noinline)) void fn_0078e14a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0078e14a MOV ECX,dword ptr [ESI + 0x44] */
    c->r[2] = rd32(c->r[7]);  /* 0078e14d MOV EDX,dword ptr [EDI] */
    {   /* 0078e14f AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0078e154 SHL EAX,0x4 */
    {   /* 0078e157 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 0078e158 MOV EAX,dword ptr [ESI + 0x48] */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0078e15b SHL EAX,0x4 */
    {   /* 0078e15e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e15f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e160 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e162 PUSH 0x9f99ec */
        uint32_t v_ = 0x9f99ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0078e167 MOV ECX,EDI */
    {   /* 0078e169 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x78e16cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78e169u; recomp_jump(c, 0x78e16cu); return;
}
__attribute__((noinline)) void fn_0078e16c(X86 *RECOMP_CTX c) {
    {   /* 0078e16c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078e16d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078e16e RET 0x4 */
}
__attribute__((noinline)) void fn_0078e180(X86 *RECOMP_CTX c) {
    {   /* 0078e180 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 0078e181 MOV EBP,dword ptr [ESP + 0x8] */
    {   /* 0078e185 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078e186 MOV ESI,ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0078e188 MOV CL,byte ptr [ESP + 0x10] */
    wr16((c->r[6] + 0x6u), (uint16_t)(0x1u));  /* 0078e18c MOV word ptr [ESI + 0x6],0x1 */
    wr32(c->r[6], (uint32_t)(0xa3f314u));  /* 0078e192 MOV dword ptr [ESI],0xa3f314 */
    c->r[2] = (c->r[6] + 0x14u);  /* 0078e198 LEA EDX,dword ptr [ESI + 0x14] */
    c->r[0] = (c->r[2] + 0x14u);  /* 0078e19b LEA EAX,dword ptr [EDX + 0x14] */
    {   /* 0078e19e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e19f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0078e1a1 MOV dword ptr [ESI + 0x8],EDI */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 0078e1a4 MOV dword ptr [ESI + 0xc],EDI */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[7]));  /* 0078e1a7 MOV dword ptr [ESI + 0x10],EDI */
    wr32(c->r[2], (uint32_t)(c->r[5]));  /* 0078e1aa MOV dword ptr [EDX],EBP */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[7]));  /* 0078e1ac MOV dword ptr [EDX + 0x8],EDI */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[7]));  /* 0078e1af MOV dword ptr [EDX + 0xc],EDI */
    wr32((c->r[2] + 0x4u), (uint32_t)(0xffffffffu));  /* 0078e1b2 MOV dword ptr [EDX + 0x4],0xffffffff */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[7]));  /* 0078e1b9 MOV dword ptr [EDX + 0x10],EDI */
    wr8((c->r[0] + 0x4u), (uint8_t)((uint8_t)c->r[1]));  /* 0078e1bc MOV byte ptr [EAX + 0x4],CL */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0078e1bf MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[7]));  /* 0078e1c1 MOV dword ptr [EAX + 0x8],EDI */
    wr8((c->r[0] + 0x5u), (uint8_t)(0x7fu));  /* 0078e1c4 MOV byte ptr [EAX + 0x5],0x7f */
    c->r[1] = (c->r[1] & 0xffffff00u) | (((uint8_t)c->r[2]) & 0xffu);  /* 0078e1c8 MOV CL,DL */
    {   /* 0078e1ca SUB CL,AL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[0] + 0x5u), (uint8_t)((uint8_t)c->r[1]));  /* 0078e1cc MOV byte ptr [EAX + 0x5],CL */
    c->r[0] = 0x80000000u;  /* 0078e1cf MOV EAX,0x80000000 */
    wr32((c->r[2] + 0x2cu), (uint32_t)(c->r[0]));  /* 0078e1d4 MOV dword ptr [EDX + 0x2c],EAX */
    wr32((c->r[2] + 0x24u), (uint32_t)(c->r[7]));  /* 0078e1d7 MOV dword ptr [EDX + 0x24],EDI */
    wr32((c->r[2] + 0x28u), (uint32_t)(c->r[7]));  /* 0078e1da MOV dword ptr [EDX + 0x28],EDI */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 0078e1dd MOV dword ptr [ESI + 0x4c],EAX */
    c->r[0] = c->r[6];  /* 0078e1e0 MOV EAX,ESI */
    {   /* 0078e1e2 SUB EAX,EDX */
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
    {   /* 0078e1e4 CMP EBP,EDI */
        uint32_t a_ = c->r[5], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[7]));  /* 0078e1e6 MOV dword ptr [ESI + 0x44],EDI */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[7]));  /* 0078e1e9 MOV dword ptr [ESI + 0x48],EDI */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[0]));  /* 0078e1ec MOV dword ptr [EDX + 0x10],EAX */
    c->r[0] = c->r[6];  /* 0078e1ef MOV EAX,ESI */
    if (c->eflags_zf) { c->eip = 0x78e1f1u; recomp_jump(c, 0x78e1fdu); return; }  /* 0078e1f1 JE 0x78e1fd */
    c->eip = 0x78e1f1u; recomp_jump(c, 0x78e1f3u); return;
}
__attribute__((noinline)) void fn_0078e1f3(X86 *RECOMP_CTX c) {
    {   /* 0078e1f3 CMP word ptr [EBP + 0x4],DI */
        uint32_t ad_ = (c->r[5] + 0x4u);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78e1f7u; recomp_jump(c, 0x78e1fdu); return; }  /* 0078e1f7 JE 0x78e1fd */
    c->eip = 0x78e1f7u; recomp_jump(c, 0x78e1f9u); return;
}
__attribute__((noinline)) void fn_0078e1f9(X86 *RECOMP_CTX c) {
    {   /* 0078e1f9 INC word ptr [EBP + 0x6] */
        uint32_t ad_ = (c->r[5] + 0x6u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x78e1f9u; recomp_jump(c, 0x78e1fdu); return;
}
__attribute__((noinline)) void fn_0078e1fd(X86 *RECOMP_CTX c) {
    {   /* 0078e1fd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078e1fe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078e1ff POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0078e200 RET 0x8 */
}
__attribute__((noinline)) void fn_0078e590(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0078e590 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0078e594 CMP EAX,dword ptr [ECX + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[1] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078e597 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 0078e598 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 0078e59c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e59d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_cf) { c->eip = 0x78e59eu; recomp_jump(c, 0x78e5b7u); return; }  /* 0078e59e JB 0x78e5b7 */
    c->eip = 0x78e59eu; recomp_jump(c, 0x78e5a0u); return;
}
__attribute__((noinline)) void fn_0078e5a0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 0078e5a0 LEA EDX,dword ptr [EAX + 0x1] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 0078e5a3 MOV dword ptr [ECX + 0xc],EDX */
    {   /* 0078e5a6 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0078e5aa SETNE DL */
    {   /* 0078e5ad TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78e5afu; recomp_jump(c, 0x78e5e7u); return; }  /* 0078e5af JE 0x78e5e7 */
    c->eip = 0x78e5afu; recomp_jump(c, 0x78e5b1u); return;
}
__attribute__((noinline)) void fn_0078e5b1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x10u));  /* 0078e5b1 MOV EDX,dword ptr [ECX + 0x10] */
    {   /* 0078e5b4 INC EDX */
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
    c->eip = 0x78e5b5u; recomp_jump(c, 0x78e5e4u); return;  /* 0078e5b5 JMP 0x78e5e4 */
}
__attribute__((noinline)) void fn_0078e5b7(X86 *RECOMP_CTX c) {
    {   /* 0078e5b7 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0078e5bb SETNE DL */
    {   /* 0078e5be TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0078e5c0 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[7] = rd32((c->r[2] + c->r[0] * 4u));  /* 0078e5c3 MOV EDI,dword ptr [EDX + EAX*0x4] */
    if (c->eflags_zf) { c->eip = 0x78e5c6u; recomp_jump(c, 0x78e5d7u); return; }  /* 0078e5c6 JE 0x78e5d7 */
    c->eip = 0x78e5c6u; recomp_jump(c, 0x78e5c8u); return;
}
__attribute__((noinline)) void fn_0078e5c8(X86 *RECOMP_CTX c) {
    {   /* 0078e5c8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0078e5ca SETE DL */
    {   /* 0078e5cd TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78e5cfu; recomp_jump(c, 0x78e5e7u); return; }  /* 0078e5cf JE 0x78e5e7 */
    c->eip = 0x78e5cfu; recomp_jump(c, 0x78e5d1u); return;
}
__attribute__((noinline)) void fn_0078e5d1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x10u));  /* 0078e5d1 MOV EDX,dword ptr [ECX + 0x10] */
    {   /* 0078e5d4 INC EDX */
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
    c->eip = 0x78e5d5u; recomp_jump(c, 0x78e5e4u); return;  /* 0078e5d5 JMP 0x78e5e4 */
}
__attribute__((noinline)) void fn_0078e5d7(X86 *RECOMP_CTX c) {
    {   /* 0078e5d7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0078e5d9 SETNE DL */
    {   /* 0078e5dc TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78e5deu; recomp_jump(c, 0x78e5e7u); return; }  /* 0078e5de JE 0x78e5e7 */
    c->eip = 0x78e5deu; recomp_jump(c, 0x78e5e0u); return;
}
__attribute__((noinline)) void fn_0078e5e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x10u));  /* 0078e5e0 MOV EDX,dword ptr [ECX + 0x10] */
    {   /* 0078e5e3 DEC EDX */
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
    c->eip = 0x78e5e3u; recomp_jump(c, 0x78e5e4u); return;
}
__attribute__((noinline)) void fn_0078e5e4(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[2]));  /* 0078e5e4 MOV dword ptr [ECX + 0x10],EDX */
    c->eip = 0x78e5e4u; recomp_jump(c, 0x78e5e7u); return;
}
__attribute__((noinline)) void fn_0078e5e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0078e5e7 MOV ECX,dword ptr [ECX + 0x4] */
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 0078e5ea MOV ESI,dword ptr [ECX + EAX*0x4] */
    c->r[7] = (c->r[1] + c->r[0] * 4u);  /* 0078e5ed LEA EDI,dword ptr [ECX + EAX*0x4] */
    {   /* 0078e5f0 CMP ESI,dword ptr [EBP] */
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
    if (c->eflags_zf) { c->eip = 0x78e5f3u; recomp_jump(c, 0x78e626u); return; }  /* 0078e5f3 JE 0x78e626 */
    c->eip = 0x78e5f3u; recomp_jump(c, 0x78e5f5u); return;
}
__attribute__((noinline)) void fn_0078e5f5(X86 *RECOMP_CTX c) {
    {   /* 0078e5f5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78e5f7u; recomp_jump(c, 0x78e613u); return; }  /* 0078e5f7 JE 0x78e613 */
    c->eip = 0x78e5f7u; recomp_jump(c, 0x78e5f9u); return;
}
__attribute__((noinline)) void fn_0078e5f9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0078e5f9 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0078e5fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e5fd CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x78e603u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78e5fdu; recomp_jump(c, 0x78e603u); return;
}
__attribute__((noinline)) void fn_0078e603(X86 *RECOMP_CTX c) {
    {   /* 0078e603 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x78e605u; recomp_jump(c, 0x78e613u); return; }  /* 0078e605 JNE 0x78e613 */
    c->eip = 0x78e605u; recomp_jump(c, 0x78e607u); return;
}
__attribute__((noinline)) void fn_0078e607(X86 *RECOMP_CTX c) {
    {   /* 0078e607 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78e609u; recomp_jump(c, 0x78e613u); return; }  /* 0078e609 JE 0x78e613 */
    c->eip = 0x78e609u; recomp_jump(c, 0x78e60bu); return;
}
__attribute__((noinline)) void fn_0078e60b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0078e60b MOV EAX,dword ptr [ESI] */
    {   /* 0078e60d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0078e60f MOV ECX,ESI */
    {   /* 0078e611 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x78e613u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78e611u; recomp_jump(c, 0x78e613u); return;
}
__attribute__((noinline)) void fn_0078e613(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0078e613 MOV EAX,dword ptr [EBP] */
    {   /* 0078e616 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0078e618 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x78e61au; recomp_jump(c, 0x78e626u); return; }  /* 0078e61a JE 0x78e626 */
    c->eip = 0x78e61au; recomp_jump(c, 0x78e61cu); return;
}
__attribute__((noinline)) void fn_0078e61c(X86 *RECOMP_CTX c) {
    {   /* 0078e61c ADD EAX,0x4 */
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
    {   /* 0078e61f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0078e620 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x78e626u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x78e620u; recomp_jump(c, 0x78e626u); return;
}
__attribute__((noinline)) void fn_0078e626(X86 *RECOMP_CTX c) {
    {   /* 0078e626 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0078e627 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0078e628 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0078e629 RET 0x8 */
}
__attribute__((noinline)) void fn_0078ed40(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0078ed40 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0078ed44 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078ed46 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0078ed47 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x78ed49u; recomp_jump(c, 0x78ed73u); return; }  /* 0078ed49 JE 0x78ed73 */
    c->eip = 0x78ed49u; recomp_jump(c, 0x78ed4bu); return;
}
__attribute__((noinline)) void fn_0078ed4b(X86 *RECOMP_CTX c) {
    {   /* 0078ed4b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0xcu));  /* 0078ed4c MOV ESI,dword ptr [EDI + 0xc] */
    {   /* 0078ed4f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78ed51u; recomp_jump(c, 0x78ed6bu); return; }  /* 0078ed51 JE 0x78ed6b */
    c->eip = 0x78ed51u; recomp_jump(c, 0x78ed53u); return;
}
__attribute__((noinline)) void fn_0078ed53(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0078ed53 MOV ECX,ESI */
    {   /* 0078ed55 CALL 0x5284e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78ed5au);
        recomp_call(c, 0x5284e0u);
    }
    c->eip = 0x78ed55u; recomp_jump(c, 0x78ed5au); return;
}
__attribute__((noinline)) void fn_0078ed5a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0xffffffffu)));  /* 0078ed5a MOVZX EAX,byte ptr [ESI + -0x1] */
    {   /* 0078ed5e SUB ESI,EAX */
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
    {   /* 0078ed60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0078ed61 MOV ECX,0xaae940 */
    {   /* 0078ed66 CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78ed6bu);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x78ed66u; recomp_jump(c, 0x78ed6bu); return;
}
__attribute__((noinline)) void fn_0078ed6b(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xcu), (uint32_t)(0x0u));  /* 0078ed6b MOV dword ptr [EDI + 0xc],0x0 */
    {   /* 0078ed72 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x78ed72u; recomp_jump(c, 0x78ed73u); return;
}
__attribute__((noinline)) void fn_0078ed73(X86 *RECOMP_CTX c) {
    {   /* 0078ed73 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078ed74 RET 0x4 */
}
__attribute__((noinline)) void fn_0078ff90(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0078ff90 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0078ff94 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0078ff96 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0078ff97 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x78ff99u; recomp_jump(c, 0x78ffbau); return; }  /* 0078ff99 JE 0x78ffba */
    c->eip = 0x78ff99u; recomp_jump(c, 0x78ff9bu); return;
}
__attribute__((noinline)) void fn_0078ff9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0078ff9b MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0078ff9e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x78ffa0u; recomp_jump(c, 0x78ffb3u); return; }  /* 0078ffa0 JE 0x78ffb3 */
    c->eip = 0x78ffa0u; recomp_jump(c, 0x78ffa2u); return;
}
__attribute__((noinline)) void fn_0078ffa2(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0xffffffffu)));  /* 0078ffa2 MOVZX ECX,byte ptr [EAX + -0x1] */
    {   /* 0078ffa6 SUB EAX,ECX */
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
    {   /* 0078ffa8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0078ffa9 MOV ECX,0xaae940 */
    {   /* 0078ffae CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x78ffb3u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x78ffaeu; recomp_jump(c, 0x78ffb3u); return;
}
__attribute__((noinline)) void fn_0078ffb3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0078ffb3 MOV dword ptr [ESI + 0xc],0x0 */
    c->eip = 0x78ffb3u; recomp_jump(c, 0x78ffbau); return;
}
__attribute__((noinline)) void fn_0078ffba(X86 *RECOMP_CTX c) {
    {   /* 0078ffba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0078ffbb RET 0x4 */
}
bool unit_0078c080(X86* c, uint32_t va) {
    switch (va) {
    case 0x78c080: fn_0078c080(c); return true;
    case 0x78c094: fn_0078c094(c); return true;
    case 0x78c0a3: fn_0078c0a3(c); return true;
    case 0x78c0a6: fn_0078c0a6(c); return true;
    case 0x78c2c0: fn_0078c2c0(c); return true;
    case 0x78c2f0: fn_0078c2f0(c); return true;
    case 0x78c310: fn_0078c310(c); return true;
    case 0x78c32f: fn_0078c32f(c); return true;
    case 0x78c33b: fn_0078c33b(c); return true;
    case 0x78c360: fn_0078c360(c); return true;
    case 0x78c389: fn_0078c389(c); return true;
    case 0x78c396: fn_0078c396(c); return true;
    case 0x78c3a2: fn_0078c3a2(c); return true;
    case 0x78c3af: fn_0078c3af(c); return true;
    case 0x78c3dd: fn_0078c3dd(c); return true;
    case 0x78c410: fn_0078c410(c); return true;
    case 0x78c430: fn_0078c430(c); return true;
    case 0x78c43c: fn_0078c43c(c); return true;
    case 0x78c440: fn_0078c440(c); return true;
    case 0x78c449: fn_0078c449(c); return true;
    case 0x78c457: fn_0078c457(c); return true;
    case 0x78c458: fn_0078c458(c); return true;
    case 0x78c460: fn_0078c460(c); return true;
    case 0x78c46d: fn_0078c46d(c); return true;
    case 0x78c479: fn_0078c479(c); return true;
    case 0x78c480: fn_0078c480(c); return true;
    case 0x78c487: fn_0078c487(c); return true;
    case 0x78c492: fn_0078c492(c); return true;
    case 0x78c496: fn_0078c496(c); return true;
    case 0x78c4a2: fn_0078c4a2(c); return true;
    case 0x78c4a5: fn_0078c4a5(c); return true;
    case 0x78c4ab: fn_0078c4ab(c); return true;
    case 0x78c4bb: fn_0078c4bb(c); return true;
    case 0x78c4c8: fn_0078c4c8(c); return true;
    case 0x78c4ce: fn_0078c4ce(c); return true;
    case 0x78c4dc: fn_0078c4dc(c); return true;
    case 0x78c4f0: fn_0078c4f0(c); return true;
    case 0x78c4fb: fn_0078c4fb(c); return true;
    case 0x78c507: fn_0078c507(c); return true;
    case 0x78c510: fn_0078c510(c); return true;
    case 0x78c51b: fn_0078c51b(c); return true;
    case 0x78c529: fn_0078c529(c); return true;
    case 0x78c535: fn_0078c535(c); return true;
    case 0x78c538: fn_0078c538(c); return true;
    case 0x78c53f: fn_0078c53f(c); return true;
    case 0x78c54a: fn_0078c54a(c); return true;
    case 0x78c550: fn_0078c550(c); return true;
    case 0x78c563: fn_0078c563(c); return true;
    case 0x78c570: fn_0078c570(c); return true;
    case 0x78c57b: fn_0078c57b(c); return true;
    case 0x78c59f: fn_0078c59f(c); return true;
    case 0x78c5c0: fn_0078c5c0(c); return true;
    case 0x78c5ce: fn_0078c5ce(c); return true;
    case 0x78c5d9: fn_0078c5d9(c); return true;
    case 0x78c5df: fn_0078c5df(c); return true;
    case 0x78c5e6: fn_0078c5e6(c); return true;
    case 0x78c5f1: fn_0078c5f1(c); return true;
    case 0x78c5fb: fn_0078c5fb(c); return true;
    case 0x78c5fe: fn_0078c5fe(c); return true;
    case 0x78c830: fn_0078c830(c); return true;
    case 0x78c844: fn_0078c844(c); return true;
    case 0x78c849: fn_0078c849(c); return true;
    case 0x78c84f: fn_0078c84f(c); return true;
    case 0x78c850: fn_0078c850(c); return true;
    case 0x78c87d: fn_0078c87d(c); return true;
    case 0x78c885: fn_0078c885(c); return true;
    case 0x78c886: fn_0078c886(c); return true;
    case 0x78c890: fn_0078c890(c); return true;
    case 0x78c898: fn_0078c898(c); return true;
    case 0x78c8a3: fn_0078c8a3(c); return true;
    case 0x78c8a7: fn_0078c8a7(c); return true;
    case 0x78c8b4: fn_0078c8b4(c); return true;
    case 0x78ccb0: fn_0078ccb0(c); return true;
    case 0x78ccd8: fn_0078ccd8(c); return true;
    case 0x78ccdf: fn_0078ccdf(c); return true;
    case 0x78cce1: fn_0078cce1(c); return true;
    case 0x78cce9: fn_0078cce9(c); return true;
    case 0x78ccee: fn_0078ccee(c); return true;
    case 0x78ccf3: fn_0078ccf3(c); return true;
    case 0x78ccf7: fn_0078ccf7(c); return true;
    case 0x78cd00: fn_0078cd00(c); return true;
    case 0x78cd05: fn_0078cd05(c); return true;
    case 0x78cd0e: fn_0078cd0e(c); return true;
    case 0x78cd12: fn_0078cd12(c); return true;
    case 0x78cd2f: fn_0078cd2f(c); return true;
    case 0x78cd32: fn_0078cd32(c); return true;
    case 0x78cd3a: fn_0078cd3a(c); return true;
    case 0x78cd3f: fn_0078cd3f(c); return true;
    case 0x78cd43: fn_0078cd43(c); return true;
    case 0x78cd5d: fn_0078cd5d(c); return true;
    case 0x78cd63: fn_0078cd63(c); return true;
    case 0x78cd78: fn_0078cd78(c); return true;
    case 0x78cd7f: fn_0078cd7f(c); return true;
    case 0x78cd91: fn_0078cd91(c); return true;
    case 0x78cd9d: fn_0078cd9d(c); return true;
    case 0x78cda0: fn_0078cda0(c); return true;
    case 0x78cdc0: fn_0078cdc0(c); return true;
    case 0x78cdcf: fn_0078cdcf(c); return true;
    case 0x78cdf0: fn_0078cdf0(c); return true;
    case 0x78ce07: fn_0078ce07(c); return true;
    case 0x78d100: fn_0078d100(c); return true;
    case 0x78d108: fn_0078d108(c); return true;
    case 0x78d10f: fn_0078d10f(c); return true;
    case 0x78d122: fn_0078d122(c); return true;
    case 0x78d130: fn_0078d130(c); return true;
    case 0x78d13a: fn_0078d13a(c); return true;
    case 0x78d154: fn_0078d154(c); return true;
    case 0x78d15a: fn_0078d15a(c); return true;
    case 0x78d16e: fn_0078d16e(c); return true;
    case 0x78d176: fn_0078d176(c); return true;
    case 0x78d220: fn_0078d220(c); return true;
    case 0x78d248: fn_0078d248(c); return true;
    case 0x78d250: fn_0078d250(c); return true;
    case 0x78d259: fn_0078d259(c); return true;
    case 0x78d265: fn_0078d265(c); return true;
    case 0x78d26c: fn_0078d26c(c); return true;
    case 0x78d287: fn_0078d287(c); return true;
    case 0x78d28e: fn_0078d28e(c); return true;
    case 0x78d290: fn_0078d290(c); return true;
    case 0x78d2a3: fn_0078d2a3(c); return true;
    case 0x78d2ae: fn_0078d2ae(c); return true;
    case 0x78d2b4: fn_0078d2b4(c); return true;
    case 0x78d2c8: fn_0078d2c8(c); return true;
    case 0x78d2cc: fn_0078d2cc(c); return true;
    case 0x78d2d1: fn_0078d2d1(c); return true;
    case 0x78d2eb: fn_0078d2eb(c); return true;
    case 0x78d2f1: fn_0078d2f1(c); return true;
    case 0x78d305: fn_0078d305(c); return true;
    case 0x78d310: fn_0078d310(c); return true;
    case 0x78d31e: fn_0078d31e(c); return true;
    case 0x78d323: fn_0078d323(c); return true;
    case 0x78d32f: fn_0078d32f(c); return true;
    case 0x78d335: fn_0078d335(c); return true;
    case 0x78d340: fn_0078d340(c); return true;
    case 0x78d34a: fn_0078d34a(c); return true;
    case 0x78d351: fn_0078d351(c); return true;
    case 0x78d35b: fn_0078d35b(c); return true;
    case 0x78d35d: fn_0078d35d(c); return true;
    case 0x78d35f: fn_0078d35f(c); return true;
    case 0x78d365: fn_0078d365(c); return true;
    case 0x78d36a: fn_0078d36a(c); return true;
    case 0x78d374: fn_0078d374(c); return true;
    case 0x78d37b: fn_0078d37b(c); return true;
    case 0x78d385: fn_0078d385(c); return true;
    case 0x78d38c: fn_0078d38c(c); return true;
    case 0x78d396: fn_0078d396(c); return true;
    case 0x78d3a5: fn_0078d3a5(c); return true;
    case 0x78d3bd: fn_0078d3bd(c); return true;
    case 0x78d3cf: fn_0078d3cf(c); return true;
    case 0x78d3e6: fn_0078d3e6(c); return true;
    case 0x78d3ec: fn_0078d3ec(c); return true;
    case 0x78d3f4: fn_0078d3f4(c); return true;
    case 0x78d3ff: fn_0078d3ff(c); return true;
    case 0x78d406: fn_0078d406(c); return true;
    case 0x78d40a: fn_0078d40a(c); return true;
    case 0x78d420: fn_0078d420(c); return true;
    case 0x78d42d: fn_0078d42d(c); return true;
    case 0x78d432: fn_0078d432(c); return true;
    case 0x78d43b: fn_0078d43b(c); return true;
    case 0x78d444: fn_0078d444(c); return true;
    case 0x78d450: fn_0078d450(c); return true;
    case 0x78d456: fn_0078d456(c); return true;
    case 0x78d469: fn_0078d469(c); return true;
    case 0x78d472: fn_0078d472(c); return true;
    case 0x78d47e: fn_0078d47e(c); return true;
    case 0x78d484: fn_0078d484(c); return true;
    case 0x78d493: fn_0078d493(c); return true;
    case 0x78d4ac: fn_0078d4ac(c); return true;
    case 0x78d4b2: fn_0078d4b2(c); return true;
    case 0x78d4b7: fn_0078d4b7(c); return true;
    case 0x78d4be: fn_0078d4be(c); return true;
    case 0x78d4cb: fn_0078d4cb(c); return true;
    case 0x78d4d0: fn_0078d4d0(c); return true;
    case 0x78d4db: fn_0078d4db(c); return true;
    case 0x78d4e2: fn_0078d4e2(c); return true;
    case 0x78d4ec: fn_0078d4ec(c); return true;
    case 0x78d4f0: fn_0078d4f0(c); return true;
    case 0x78d4fb: fn_0078d4fb(c); return true;
    case 0x78d501: fn_0078d501(c); return true;
    case 0x78d507: fn_0078d507(c); return true;
    case 0x78d516: fn_0078d516(c); return true;
    case 0x78d51c: fn_0078d51c(c); return true;
    case 0x78d522: fn_0078d522(c); return true;
    case 0x78d528: fn_0078d528(c); return true;
    case 0x78d52e: fn_0078d52e(c); return true;
    case 0x78d53d: fn_0078d53d(c); return true;
    case 0x78d54a: fn_0078d54a(c); return true;
    case 0x78d550: fn_0078d550(c); return true;
    case 0x78d55c: fn_0078d55c(c); return true;
    case 0x78d562: fn_0078d562(c); return true;
    case 0x78d568: fn_0078d568(c); return true;
    case 0x78d577: fn_0078d577(c); return true;
    case 0x78d57d: fn_0078d57d(c); return true;
    case 0x78d589: fn_0078d589(c); return true;
    case 0x78d58f: fn_0078d58f(c); return true;
    case 0x78d595: fn_0078d595(c); return true;
    case 0x78d59b: fn_0078d59b(c); return true;
    case 0x78d5a1: fn_0078d5a1(c); return true;
    case 0x78d5ab: fn_0078d5ab(c); return true;
    case 0x78d5b1: fn_0078d5b1(c); return true;
    case 0x78d5b7: fn_0078d5b7(c); return true;
    case 0x78d5bd: fn_0078d5bd(c); return true;
    case 0x78d5c3: fn_0078d5c3(c); return true;
    case 0x78d5c9: fn_0078d5c9(c); return true;
    case 0x78d5cf: fn_0078d5cf(c); return true;
    case 0x78d5d9: fn_0078d5d9(c); return true;
    case 0x78d5e6: fn_0078d5e6(c); return true;
    case 0x78d5ec: fn_0078d5ec(c); return true;
    case 0x78d5f2: fn_0078d5f2(c); return true;
    case 0x78d5f8: fn_0078d5f8(c); return true;
    case 0x78d5fe: fn_0078d5fe(c); return true;
    case 0x78d604: fn_0078d604(c); return true;
    case 0x78d60a: fn_0078d60a(c); return true;
    case 0x78d610: fn_0078d610(c); return true;
    case 0x78d620: fn_0078d620(c); return true;
    case 0x78d632: fn_0078d632(c); return true;
    case 0x78d640: fn_0078d640(c); return true;
    case 0x78d650: fn_0078d650(c); return true;
    case 0x78d659: fn_0078d659(c); return true;
    case 0x78d663: fn_0078d663(c); return true;
    case 0x78d66c: fn_0078d66c(c); return true;
    case 0x78d67a: fn_0078d67a(c); return true;
    case 0x78d690: fn_0078d690(c); return true;
    case 0x78d6c3: fn_0078d6c3(c); return true;
    case 0x78d6d2: fn_0078d6d2(c); return true;
    case 0x78d6e0: fn_0078d6e0(c); return true;
    case 0x78d6f1: fn_0078d6f1(c); return true;
    case 0x78d700: fn_0078d700(c); return true;
    case 0x78d733: fn_0078d733(c); return true;
    case 0x78d742: fn_0078d742(c); return true;
    case 0x78d750: fn_0078d750(c); return true;
    case 0x78d761: fn_0078d761(c); return true;
    case 0x78d840: fn_0078d840(c); return true;
    case 0x78d85e: fn_0078d85e(c); return true;
    case 0x78d87a: fn_0078d87a(c); return true;
    case 0x78d890: fn_0078d890(c); return true;
    case 0x78d8a0: fn_0078d8a0(c); return true;
    case 0x78d8a7: fn_0078d8a7(c); return true;
    case 0x78d8b2: fn_0078d8b2(c); return true;
    case 0x78d8b8: fn_0078d8b8(c); return true;
    case 0x78daa0: fn_0078daa0(c); return true;
    case 0x78dab0: fn_0078dab0(c); return true;
    case 0x78dab7: fn_0078dab7(c); return true;
    case 0x78dac2: fn_0078dac2(c); return true;
    case 0x78dac8: fn_0078dac8(c); return true;
    case 0x78dad5: fn_0078dad5(c); return true;
    case 0x78dae8: fn_0078dae8(c); return true;
    case 0x78dfb0: fn_0078dfb0(c); return true;
    case 0x78dfb7: fn_0078dfb7(c); return true;
    case 0x78dfbb: fn_0078dfbb(c); return true;
    case 0x78dfc0: fn_0078dfc0(c); return true;
    case 0x78dfc7: fn_0078dfc7(c); return true;
    case 0x78dfd2: fn_0078dfd2(c); return true;
    case 0x78dfd8: fn_0078dfd8(c); return true;
    case 0x78dfe0: fn_0078dfe0(c); return true;
    case 0x78dfef: fn_0078dfef(c); return true;
    case 0x78dff2: fn_0078dff2(c); return true;
    case 0x78dff6: fn_0078dff6(c); return true;
    case 0x78dffe: fn_0078dffe(c); return true;
    case 0x78e010: fn_0078e010(c); return true;
    case 0x78e018: fn_0078e018(c); return true;
    case 0x78e01b: fn_0078e01b(c); return true;
    case 0x78e03b: fn_0078e03b(c); return true;
    case 0x78e040: fn_0078e040(c); return true;
    case 0x78e050: fn_0078e050(c); return true;
    case 0x78e060: fn_0078e060(c); return true;
    case 0x78e064: fn_0078e064(c); return true;
    case 0x78e06c: fn_0078e06c(c); return true;
    case 0x78e087: fn_0078e087(c); return true;
    case 0x78e0b4: fn_0078e0b4(c); return true;
    case 0x78e0dd: fn_0078e0dd(c); return true;
    case 0x78e100: fn_0078e100(c); return true;
    case 0x78e11a: fn_0078e11a(c); return true;
    case 0x78e121: fn_0078e121(c); return true;
    case 0x78e143: fn_0078e143(c); return true;
    case 0x78e14a: fn_0078e14a(c); return true;
    case 0x78e16c: fn_0078e16c(c); return true;
    case 0x78e180: fn_0078e180(c); return true;
    case 0x78e1f3: fn_0078e1f3(c); return true;
    case 0x78e1f9: fn_0078e1f9(c); return true;
    case 0x78e1fd: fn_0078e1fd(c); return true;
    case 0x78e590: fn_0078e590(c); return true;
    case 0x78e5a0: fn_0078e5a0(c); return true;
    case 0x78e5b1: fn_0078e5b1(c); return true;
    case 0x78e5b7: fn_0078e5b7(c); return true;
    case 0x78e5c8: fn_0078e5c8(c); return true;
    case 0x78e5d1: fn_0078e5d1(c); return true;
    case 0x78e5d7: fn_0078e5d7(c); return true;
    case 0x78e5e0: fn_0078e5e0(c); return true;
    case 0x78e5e4: fn_0078e5e4(c); return true;
    case 0x78e5e7: fn_0078e5e7(c); return true;
    case 0x78e5f5: fn_0078e5f5(c); return true;
    case 0x78e5f9: fn_0078e5f9(c); return true;
    case 0x78e603: fn_0078e603(c); return true;
    case 0x78e607: fn_0078e607(c); return true;
    case 0x78e60b: fn_0078e60b(c); return true;
    case 0x78e613: fn_0078e613(c); return true;
    case 0x78e61c: fn_0078e61c(c); return true;
    case 0x78e626: fn_0078e626(c); return true;
    case 0x78ed40: fn_0078ed40(c); return true;
    case 0x78ed4b: fn_0078ed4b(c); return true;
    case 0x78ed53: fn_0078ed53(c); return true;
    case 0x78ed5a: fn_0078ed5a(c); return true;
    case 0x78ed6b: fn_0078ed6b(c); return true;
    case 0x78ed73: fn_0078ed73(c); return true;
    case 0x78ff90: fn_0078ff90(c); return true;
    case 0x78ff9b: fn_0078ff9b(c); return true;
    case 0x78ffa2: fn_0078ffa2(c); return true;
    case 0x78ffb3: fn_0078ffb3(c); return true;
    case 0x78ffba: fn_0078ffba(c); return true;
    default: return false;
    }
}
