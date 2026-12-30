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
__attribute__((noinline)) void fn_0073e1cd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0073e1cd MOV EDX,dword ptr [ECX] */
    {   /* 0073e1cf PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e1d0 CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x73e1d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e1d0u; recomp_jump(c, 0x73e1d3u); return;
}
__attribute__((noinline)) void fn_0073e1d3(X86 *RECOMP_CTX c) {
    {   /* 0073e1d3 INC ESI */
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
    {   /* 0073e1d4 CMP ESI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x73e1d6u; recomp_jump(c, 0x73e1c3u); return; }  /* 0073e1d6 JB 0x73e1c3 */
    c->eip = 0x73e1d6u; recomp_jump(c, 0x73e1d8u); return;
}
__attribute__((noinline)) void fn_0073e1d8(X86 *RECOMP_CTX c) {
    {   /* 0073e1d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073e1d9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0073e1da POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0073e1db MOV AL,0x1 */
    {   /* 0073e1dd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e1de RET 0x4 */
}
__attribute__((noinline)) void fn_0073e1f0(X86 *RECOMP_CTX c) {
    {   /* 0073e1f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e1f2 PUSH 0x989938 */
        uint32_t v_ = 0x989938u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073e1f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073e1fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073e1fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0073e205 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e206 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073e207 MOV ESI,ECX */
    {   /* 0073e209 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0073e20a MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa3f128u));  /* 0073e20e MOV dword ptr [ESI],0xa3f128 */
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0073e214 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0073e217 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e219 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0073e21a MOV dword ptr [ESP + 0x18],EDI */
    {   /* 0073e21e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e223u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73e21eu; recomp_jump(c, 0x73e223u); return;
}
__attribute__((noinline)) void fn_0073e223(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[7]));  /* 0073e223 MOV dword ptr [ESI + 0x58],EDI */
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0073e226 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0073e229 ADD ESP,0x4 */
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
    {   /* 0073e22c CMP EAX,EDI */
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
    wr32((c->r[6] + 0x40u), (uint32_t)(0xa0fb34u));  /* 0073e22e MOV dword ptr [ESI + 0x40],0xa0fb34 */
    if (c->eflags_zf) { c->eip = 0x73e235u; recomp_jump(c, 0x73e254u); return; }  /* 0073e235 JE 0x73e254 */
    c->eip = 0x73e235u; recomp_jump(c, 0x73e237u); return;
}
__attribute__((noinline)) void fn_0073e237(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 0073e237 MOV ECX,dword ptr [EAX + -0x4] */
    c->r[7] = (c->r[0] + 0xfffffffcu);  /* 0073e23a LEA EDI,dword ptr [EAX + -0x4] */
    {   /* 0073e23d PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e242 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e243 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e245 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e246 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x73e24bu);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x73e246u; recomp_jump(c, 0x73e24bu); return;
}
__attribute__((noinline)) void fn_0073e24b(X86 *RECOMP_CTX c) {
    {   /* 0073e24b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e24c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e251u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73e24cu; recomp_jump(c, 0x73e251u); return;
}
__attribute__((noinline)) void fn_0073e251(X86 *RECOMP_CTX c) {
    {   /* 0073e251 ADD ESP,0x4 */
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
    c->eip = 0x73e251u; recomp_jump(c, 0x73e254u); return;
}
__attribute__((noinline)) void fn_0073e254(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073e254 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0073e256 MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0073e25e CALL 0x6ff600 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e263u);
        recomp_call(c, 0x6ff600u);
    }
    c->eip = 0x73e25eu; recomp_jump(c, 0x73e263u); return;
}
__attribute__((noinline)) void fn_0073e263(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0073e263 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0073e267 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e268 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e269 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e270 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e273 RET */
}
__attribute__((noinline)) void fn_0073e280(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb4932cu;  /* 0073e280 MOV EAX,0xb4932c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e285 RET */
}
__attribute__((noinline)) void fn_0073e290(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0073e290 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073e296 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e298 PUSH 0x9898c8 */
        uint32_t v_ = 0x9898c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e29d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073e29e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073e2a5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e2a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073e2a7 MOV ESI,ECX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x4au)));  /* 0073e2a9 MOVZX EAX,word ptr [ESI + 0x4a] */
    {   /* 0073e2ad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0073e2ae MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0073e2b2 CMP EAX,EDI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x73e2b4u; recomp_jump(c, 0x73e2c2u); return; }  /* 0073e2b4 JA 0x73e2c2 */
    c->eip = 0x73e2b4u; recomp_jump(c, 0x73e2b6u); return;
}
__attribute__((noinline)) void fn_0073e2b6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x1u);  /* 0073e2b6 LEA ECX,dword ptr [EDI + 0x1] */
    {   /* 0073e2b9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0073e2ba LEA ECX,dword ptr [ESI + 0x40] */
    {   /* 0073e2bd CALL 0x51a2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e2c2u);
        recomp_call(c, 0x51a2b0u);
    }
    c->eip = 0x73e2bdu; recomp_jump(c, 0x73e2c2u); return;
}
__attribute__((noinline)) void fn_0073e2c2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0073e2c2 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 0073e2c6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0073e2c8 MOV dword ptr [ESP + 0x20],EBX */
    if (c->eflags_zf) { c->eip = 0x73e2ccu; recomp_jump(c, 0x73e2d8u); return; }  /* 0073e2cc JE 0x73e2d8 */
    c->eip = 0x73e2ccu; recomp_jump(c, 0x73e2ceu); return;
}
__attribute__((noinline)) void fn_0073e2ce(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 0073e2ce LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 0073e2d1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e2d2 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x73e2d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e2d2u; recomp_jump(c, 0x73e2d8u); return;
}
__attribute__((noinline)) void fn_0073e2d8(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x48u)));  /* 0073e2d8 MOVZX EAX,word ptr [ESI + 0x48] */
    {   /* 0073e2dc ADD ESI,0x40 */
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
    {   /* 0073e2df CMP EDI,EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0073e2e1 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_cf) { c->eip = 0x73e2e9u; recomp_jump(c, 0x73e2f9u); return; }  /* 0073e2e9 JB 0x73e2f9 */
    c->eip = 0x73e2e9u; recomp_jump(c, 0x73e2ebu); return;
}
__attribute__((noinline)) void fn_0073e2eb(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0073e2eb MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 0073e2ef ADD ECX,EDI */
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
    {   /* 0073e2f1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073e2f2 MOV ECX,ESI */
    {   /* 0073e2f4 CALL 0x51a2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e2f9u);
        recomp_call(c, 0x51a2b0u);
    }
    c->eip = 0x73e2f4u; recomp_jump(c, 0x73e2f9u); return;
}
__attribute__((noinline)) void fn_0073e2f9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x20u);  /* 0073e2f9 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0073e2fd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e2fe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073e2ff MOV ECX,ESI */
    {   /* 0073e301 CALL 0x51a4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e306u);
        recomp_call(c, 0x51a4c0u);
    }
    c->eip = 0x73e301u; recomp_jump(c, 0x73e306u); return;
}
__attribute__((noinline)) void fn_0073e306(X86 *RECOMP_CTX c) {
    {   /* 0073e306 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0073e308 MOV dword ptr [ESP + 0x14],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x73e310u; recomp_jump(c, 0x73e328u); return; }  /* 0073e310 JE 0x73e328 */
    c->eip = 0x73e310u; recomp_jump(c, 0x73e312u); return;
}
__attribute__((noinline)) void fn_0073e312(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0073e312 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0073e315 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e316 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73e31cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e316u; recomp_jump(c, 0x73e31cu); return;
}
__attribute__((noinline)) void fn_0073e31c(X86 *RECOMP_CTX c) {
    {   /* 0073e31c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73e31eu; recomp_jump(c, 0x73e328u); return; }  /* 0073e31e JNE 0x73e328 */
    c->eip = 0x73e31eu; recomp_jump(c, 0x73e320u); return;
}
__attribute__((noinline)) void fn_0073e320(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0073e320 MOV EDX,dword ptr [EBX] */
    {   /* 0073e322 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0073e324 MOV ECX,EBX */
    {   /* 0073e326 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73e328u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e326u; recomp_jump(c, 0x73e328u); return;
}
__attribute__((noinline)) void fn_0073e328(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0073e328 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0073e32c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e32d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e32e MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e335 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0073e336 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0073e339 RET 0x8 */
}
__attribute__((noinline)) void fn_0073e340(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0073e340 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0073e344 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0073e345 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0073e349 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e34a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e34b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e34c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0073e34d MOV EDI,ECX */
    {   /* 0073e34f CALL 0x7bbbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e354u);
        recomp_call(c, 0x7bbbe0u);
    }
    c->eip = 0x73e34fu; recomp_jump(c, 0x73e354u); return;
}
__attribute__((noinline)) void fn_0073e354(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x54u));  /* 0073e354 MOV ECX,dword ptr [EDI + 0x54] */
    wr32((c->r[3] + 0x54u), (uint32_t)(c->r[1]));  /* 0073e357 MOV dword ptr [EBX + 0x54],ECX */
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x4au)));  /* 0073e35a MOVZX EAX,word ptr [EDI + 0x4a] */
    {   /* 0073e35e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e360 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x73e362u; recomp_jump(c, 0x73e384u); return; }  /* 0073e362 JBE 0x73e384 */
    c->eip = 0x73e362u; recomp_jump(c, 0x73e364u); return;
}
__attribute__((noinline)) void fn_0073e364(X86 *RECOMP_CTX c) {
    {   /* 0073e364 CMP ESI,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x73e366u; recomp_jump(c, 0x73e370u); return; }  /* 0073e366 JAE 0x73e370 */
    c->eip = 0x73e366u; recomp_jump(c, 0x73e368u); return;
}
__attribute__((noinline)) void fn_0073e368(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x44u));  /* 0073e368 MOV EDX,dword ptr [EDI + 0x44] */
    c->r[0] = rd32((c->r[2] + c->r[6] * 4u));  /* 0073e36b MOV EAX,dword ptr [EDX + ESI*0x4] */
    c->eip = 0x73e36eu; recomp_jump(c, 0x73e372u); return;  /* 0073e36e JMP 0x73e372 */
}
__attribute__((noinline)) void fn_0073e370(X86 *RECOMP_CTX c) {
    {   /* 0073e370 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73e370u; recomp_jump(c, 0x73e372u); return;
}
__attribute__((noinline)) void fn_0073e372(X86 *RECOMP_CTX c) {
    {   /* 0073e372 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e373 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0073e374 MOV ECX,EBX */
    {   /* 0073e376 CALL 0x73e290 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e37bu);
        recomp_call(c, 0x73e290u);
    }
    c->eip = 0x73e376u; recomp_jump(c, 0x73e37bu); return;
}
__attribute__((noinline)) void fn_0073e37b(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x4au)));  /* 0073e37b MOVZX EAX,word ptr [EDI + 0x4a] */
    {   /* 0073e37f INC ESI */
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
    {   /* 0073e380 CMP ESI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x73e382u; recomp_jump(c, 0x73e368u); return; }  /* 0073e382 JB 0x73e368 */
    c->eip = 0x73e382u; recomp_jump(c, 0x73e384u); return;
}
__attribute__((noinline)) void fn_0073e384(X86 *RECOMP_CTX c) {
    {   /* 0073e384 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e385 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073e386 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0073e387 RET 0x8 */
}
__attribute__((noinline)) void fn_0073e390(X86 *RECOMP_CTX c) {
    {   /* 0073e390 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e392 PUSH 0x989901 */
        uint32_t v_ = 0x989901u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073e397 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073e39d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073e39e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073e3a5 SUB ESP,0x14 */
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
    {   /* 0073e3a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e3a9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 0073e3aa MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 0073e3ae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e3af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0073e3b0 MOV EBX,ECX */
    {   /* 0073e3b2 CALL 0x7de100 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e3b7u);
        recomp_call(c, 0x7de100u);
    }
    c->eip = 0x73e3b2u; recomp_jump(c, 0x73e3b7u); return;
}
__attribute__((noinline)) void fn_0073e3b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0073e3b7 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0073e3bd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 0073e3bf LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0073e3c3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = 0x4u;  /* 0073e3c4 MOV EDI,0x4 */
    {   /* 0073e3c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[3] + 0x54u);  /* 0073e3ca LEA EDX,dword ptr [EBX + 0x54] */
    {   /* 0073e3cd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e3ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 0073e3cf MOV dword ptr [ESP + 0x44],EDI */
    {   /* 0073e3d3 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73e3d6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e3d3u; recomp_jump(c, 0x73e3d6u); return;
}
__attribute__((noinline)) void fn_0073e3d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xd8u));  /* 0073e3d6 MOV EAX,dword ptr [ESI + 0xd8] */
    {   /* 0073e3dc ADD ESP,0x14 */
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
    {   /* 0073e3df CMP EAX,0xa010068 */
        uint32_t a_ = c->r[0], b_ = 0xa010068u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x73e3e4u; recomp_jump(c, 0x73e5b2u); return; }  /* 0073e3e4 JAE 0x73e5b2 */
    c->eip = 0x73e3e4u; recomp_jump(c, 0x73e3eau); return;
}
__attribute__((noinline)) void fn_0073e3ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0073e3ea MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0073e3f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e3f1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 0073e3f3 LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0073e3f7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e3f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0073e3f9 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0073e3fd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e3fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 0073e3ff MOV dword ptr [ESP + 0x48],EDI */
    {   /* 0073e403 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73e406u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e403u; recomp_jump(c, 0x73e406u); return;
}
__attribute__((noinline)) void fn_0073e406(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0073e406 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0073e40c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0073e40e LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0073e412 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e413 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x3cu);  /* 0073e414 LEA EDX,dword ptr [ESP + 0x3c] */
    {   /* 0073e418 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e419 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 0073e41a MOV dword ptr [ESP + 0x40],EDI */
    {   /* 0073e41e CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73e421u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e41eu; recomp_jump(c, 0x73e421u); return;
}
__attribute__((noinline)) void fn_0073e421(X86 *RECOMP_CTX c) {
    {   /* 0073e421 ADD ESP,0x28 */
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
    c->r[1] = c->r[6];  /* 0073e424 MOV ECX,ESI */
    {   /* 0073e426 CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e42bu);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x73e426u; recomp_jump(c, 0x73e42bu); return;
}
__attribute__((noinline)) void fn_0073e42b(X86 *RECOMP_CTX c) {
    {   /* 0073e42b PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0073e42d MOV EDI,EAX */
    {   /* 0073e42f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e434u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73e42fu; recomp_jump(c, 0x73e434u); return;
}
__attribute__((noinline)) void fn_0073e434(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073e434 MOV ESI,EAX */
    {   /* 0073e436 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 0073e439 MOV dword ptr [ESP + 0x34],ESI */
    {   /* 0073e43d XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e43f CMP ESI,EBP */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0073e441 MOV dword ptr [ESP + 0x2c],EBP */
    if (c->eflags_zf) { c->eip = 0x73e445u; recomp_jump(c, 0x73e467u); return; }  /* 0073e445 JE 0x73e467 */
    c->eip = 0x73e445u; recomp_jump(c, 0x73e447u); return;
}
__attribute__((noinline)) void fn_0073e447(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073e447 MOV ECX,ESI */
    {   /* 0073e449 CALL 0x6f10b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e44eu);
        recomp_call(c, 0x6f10b0u);
    }
    c->eip = 0x73e449u; recomp_jump(c, 0x73e44eu); return;
}
__attribute__((noinline)) void fn_0073e44e(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3f0d8u));  /* 0073e44e MOV dword ptr [ESI],0xa3f0d8 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[5]));  /* 0073e454 MOV dword ptr [ESI + 0x8],EBP */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[5]));  /* 0073e457 MOV dword ptr [ESI + 0xc],EBP */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[5]));  /* 0073e45a MOV dword ptr [ESI + 0x10],EBP */
    wr8((c->r[6] + 0x14u), (uint8_t)(0x0u));  /* 0073e45d MOV byte ptr [ESI + 0x14],0x0 */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 0073e461 MOV dword ptr [ESP + 0x34],ESI */
    c->eip = 0x73e465u; recomp_jump(c, 0x73e46bu); return;  /* 0073e465 JMP 0x73e46b */
}
__attribute__((noinline)) void fn_0073e467(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[5]));  /* 0073e467 MOV dword ptr [ESP + 0x34],EBP */
    c->eip = 0x73e467u; recomp_jump(c, 0x73e46bu); return;
}
__attribute__((noinline)) void fn_0073e46b(X86 *RECOMP_CTX c) {
    {   /* 0073e46b OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e46e CMP EDI,EBP */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 0073e470 MOV dword ptr [ESP + 0x2c],ESI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x73e474u; recomp_jump(c, 0x73e52fu); return; }  /* 0073e474 JBE 0x73e52f */
    c->eip = 0x73e474u; recomp_jump(c, 0x73e47au); return;
}
__attribute__((noinline)) void fn_0073e47a(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[7] + 0x1u);  /* 0073e47a LEA EBP,dword ptr [EDI + 0x1] */
    c->r[0] = (c->r[5] * 8u + 0x4u);  /* 0073e47d LEA EAX,dword ptr [EBP*0x8 + 0x4] */
    {   /* 0073e484 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e485 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e48au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73e485u; recomp_jump(c, 0x73e48au); return;
}
__attribute__((noinline)) void fn_0073e48a(X86 *RECOMP_CTX c) {
    {   /* 0073e48a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0073e48d MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0073e491 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x1u));  /* 0073e493 MOV dword ptr [ESP + 0x2c],0x1 */
    if (c->eflags_zf) { c->eip = 0x73e49bu; recomp_jump(c, 0x73e4bcu); return; }  /* 0073e49b JE 0x73e4bc */
    c->eip = 0x73e49bu; recomp_jump(c, 0x73e49du); return;
}
__attribute__((noinline)) void fn_0073e49d(X86 *RECOMP_CTX c) {
    {   /* 0073e49d PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e4a2 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e4a7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x4u);  /* 0073e4a8 LEA ESI,dword ptr [EAX + 0x4] */
    {   /* 0073e4ab PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e4ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 0073e4ae MOV dword ptr [EAX],EBP */
    {   /* 0073e4b0 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x73e4b5u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x73e4b0u; recomp_jump(c, 0x73e4b5u); return;
}
__attribute__((noinline)) void fn_0073e4b5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073e4b5 MOV ECX,ESI */
    {   /* 0073e4b7 OR ESI,0xffffffff */
        uint32_t r_ = (c->r[6] | 0xffffffffu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73e4bau; recomp_jump(c, 0x73e4beu); return;  /* 0073e4ba JMP 0x73e4be */
}
__attribute__((noinline)) void fn_0073e4bc(X86 *RECOMP_CTX c) {
    {   /* 0073e4bc XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73e4bcu; recomp_jump(c, 0x73e4beu); return;
}
__attribute__((noinline)) void fn_0073e4be(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0073e4be FLD float ptr [ESP + 0x10] */
    {   /* 0073e4c2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e4c4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 0073e4c6 FST float ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 0073e4ca MOV dword ptr [ESP + 0x2c],ESI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x73e4ceu; recomp_jump(c, 0x73e4f6u); return; }  /* 0073e4ce JBE 0x73e4f6 */
    c->eip = 0x73e4ceu; recomp_jump(c, 0x73e4d0u); return;
}
__attribute__((noinline)) void fn_0073e4d0(X86 *RECOMP_CTX c) {
    {   /* 0073e4d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wrf32((c->r[1] + c->r[0] * 8u), fto_float(c, ST(c, 0)));  /* 0073e4d2 FST float ptr [ECX + EAX*0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0073e4d5 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0073e4d9 FILD dword ptr [ESP + 0x14] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x73e4ddu; recomp_jump(c, 0x73e4e5u); return; }  /* 0073e4dd JGE 0x73e4e5 */
    c->eip = 0x73e4ddu; recomp_jump(c, 0x73e4dfu); return;
}
__attribute__((noinline)) void fn_0073e4df(X86 *RECOMP_CTX c) {
    {   /* 0073e4df FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x73e4dfu; recomp_jump(c, 0x73e4e5u); return;
}
__attribute__((noinline)) void fn_0073e4e5(X86 *RECOMP_CTX c) {
    {   /* 0073e4e5 FSTP float ptr [ECX + EAX*0x8 + 0x4] */
        wrf32((c->r[1] + c->r[0] * 8u + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0073e4e9 INC EAX */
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
    {   /* 0073e4ea CMP EAX,EDI */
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
    {   /* 0073e4ec FADD float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    if (c->eflags_cf) { c->eip = 0x73e4f0u; recomp_jump(c, 0x73e4d0u); return; }  /* 0073e4f0 JB 0x73e4d0 */
    c->eip = 0x73e4f0u; recomp_jump(c, 0x73e4f2u); return;
}
__attribute__((noinline)) void fn_0073e4f2(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 0073e4f2 FST float ptr [ESP + 0x14] */
    c->eip = 0x73e4f2u; recomp_jump(c, 0x73e4f6u); return;
}
__attribute__((noinline)) void fn_0073e4f6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0xffffffffu);  /* 0073e4f6 LEA EDX,dword ptr [EDI + -0x1] */
    {   /* 0073e4f9 FSTP float ptr [ECX + EDI*0x8] */
        wrf32((c->r[1] + c->r[7] * 8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0073e4fc TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0073e4fe MOV dword ptr [ESP + 0x20],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0073e502 FILD dword ptr [ESP + 0x20] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x73e506u; recomp_jump(c, 0x73e50eu); return; }  /* 0073e506 JGE 0x73e50e */
    c->eip = 0x73e506u; recomp_jump(c, 0x73e508u); return;
}
__attribute__((noinline)) void fn_0073e508(X86 *RECOMP_CTX c) {
    {   /* 0073e508 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x73e508u; recomp_jump(c, 0x73e50eu); return;
}
__attribute__((noinline)) void fn_0073e50e(X86 *RECOMP_CTX c) {
    {   /* 0073e50e PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e510 FSTP float ptr [ECX + EDI*0x8 + 0x4] */
        wrf32((c->r[1] + c->r[7] * 8u + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0073e514 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e515 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0073e516 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0073e51a CALL 0x7836c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e51fu);
        recomp_call(c, 0x7836c0u);
    }
    c->eip = 0x73e51au; recomp_jump(c, 0x73e51fu); return;
}
__attribute__((noinline)) void fn_0073e51f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0073e51f MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0073e523 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[3] + 0x14u), (uint32_t)(c->r[0]));  /* 0073e527 MOV dword ptr [EBX + 0x14],EAX */
    wr32((c->r[3] + 0x18u), (uint32_t)(c->r[1]));  /* 0073e52a MOV dword ptr [EBX + 0x18],ECX */
    {   /* 0073e52d XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73e52du; recomp_jump(c, 0x73e52fu); return;
}
__attribute__((noinline)) void fn_0073e52f(X86 *RECOMP_CTX c) {
    {   /* 0073e52f PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e531 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e536u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73e531u; recomp_jump(c, 0x73e536u); return;
}
__attribute__((noinline)) void fn_0073e536(X86 *RECOMP_CTX c) {
    {   /* 0073e536 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0073e539 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0073e53d CMP EAX,EBP */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x2u));  /* 0073e53f MOV dword ptr [ESP + 0x2c],0x2 */
    if (c->eflags_zf) { c->eip = 0x73e547u; recomp_jump(c, 0x73e559u); return; }  /* 0073e547 JE 0x73e559 */
    c->eip = 0x73e547u; recomp_jump(c, 0x73e549u); return;
}
__attribute__((noinline)) void fn_0073e549(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0073e549 MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 0073e54d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0073e54e MOV ECX,EAX */
    {   /* 0073e550 CALL 0x75edf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e555u);
        recomp_call(c, 0x75edf0u);
    }
    c->eip = 0x73e550u; recomp_jump(c, 0x73e555u); return;
}
__attribute__((noinline)) void fn_0073e555(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0073e555 MOV EDI,EAX */
    c->eip = 0x73e557u; recomp_jump(c, 0x73e55bu); return;  /* 0073e557 JMP 0x73e55b */
}
__attribute__((noinline)) void fn_0073e559(X86 *RECOMP_CTX c) {
    {   /* 0073e559 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73e559u; recomp_jump(c, 0x73e55bu); return;
}
__attribute__((noinline)) void fn_0073e55b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 0073e55b MOV dword ptr [ESP + 0x2c],ESI */
    c->r[6] = rd32((c->r[3] + 0x3cu));  /* 0073e55f MOV ESI,dword ptr [EBX + 0x3c] */
    {   /* 0073e562 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x73e564u; recomp_jump(c, 0x73e595u); return; }  /* 0073e564 JE 0x73e595 */
    c->eip = 0x73e564u; recomp_jump(c, 0x73e566u); return;
}
__attribute__((noinline)) void fn_0073e566(X86 *RECOMP_CTX c) {
    {   /* 0073e566 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x73e568u; recomp_jump(c, 0x73e584u); return; }  /* 0073e568 JE 0x73e584 */
    c->eip = 0x73e568u; recomp_jump(c, 0x73e56au); return;
}
__attribute__((noinline)) void fn_0073e56a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0073e56a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0073e56d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e56e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73e574u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e56eu; recomp_jump(c, 0x73e574u); return;
}
__attribute__((noinline)) void fn_0073e574(X86 *RECOMP_CTX c) {
    {   /* 0073e574 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73e576u; recomp_jump(c, 0x73e584u); return; }  /* 0073e576 JNE 0x73e584 */
    c->eip = 0x73e576u; recomp_jump(c, 0x73e578u); return;
}
__attribute__((noinline)) void fn_0073e578(X86 *RECOMP_CTX c) {
    {   /* 0073e578 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x73e57au; recomp_jump(c, 0x73e584u); return; }  /* 0073e57a JE 0x73e584 */
    c->eip = 0x73e57au; recomp_jump(c, 0x73e57cu); return;
}
__attribute__((noinline)) void fn_0073e57c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073e57c MOV EDX,dword ptr [ESI] */
    {   /* 0073e57e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073e580 MOV ECX,ESI */
    {   /* 0073e582 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73e584u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e582u; recomp_jump(c, 0x73e584u); return;
}
__attribute__((noinline)) void fn_0073e584(X86 *RECOMP_CTX c) {
    {   /* 0073e584 CMP EDI,EBP */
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
    wr32((c->r[3] + 0x3cu), (uint32_t)(c->r[7]));  /* 0073e586 MOV dword ptr [EBX + 0x3c],EDI */
    if (c->eflags_zf) { c->eip = 0x73e589u; recomp_jump(c, 0x73e595u); return; }  /* 0073e589 JE 0x73e595 */
    c->eip = 0x73e589u; recomp_jump(c, 0x73e58bu); return;
}
__attribute__((noinline)) void fn_0073e58b(X86 *RECOMP_CTX c) {
    {   /* 0073e58b ADD EDI,0x4 */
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
    {   /* 0073e58e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e58f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x73e595u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e58fu; recomp_jump(c, 0x73e595u); return;
}
__attribute__((noinline)) void fn_0073e595(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x3cu));  /* 0073e595 MOV ECX,dword ptr [EBX + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0073e598 MOV EAX,dword ptr [ECX] */
    {   /* 0073e59a CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x73e59du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e59au; recomp_jump(c, 0x73e59du); return;
}
__attribute__((noinline)) void fn_0073e59d(X86 *RECOMP_CTX c) {
    {   /* 0073e59d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0073e59e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e59f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073e5a0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0073e5a1 MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e5a5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e5ac ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e5af RET 0x4 */
}
__attribute__((noinline)) void fn_0073e5b2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073e5b2 MOV ECX,ESI */
    {   /* 0073e5b4 CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e5b9u);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x73e5b4u; recomp_jump(c, 0x73e5b9u); return;
}
__attribute__((noinline)) void fn_0073e5b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0073e5b9 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0073e5bd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e5be POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073e5bf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e5c0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e5c7 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e5ca RET 0x4 */
}
__attribute__((noinline)) void fn_0073e5d0(X86 *RECOMP_CTX c) {
    {   /* 0073e5d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e5d2 PUSH 0x989918 */
        uint32_t v_ = 0x989918u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073e5d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073e5dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073e5de MOV dword ptr FS:[0x0],ESP */
    {   /* 0073e5e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e5e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e5e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0073e5e8 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0073e5ec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073e5ed MOV ESI,ECX */
    {   /* 0073e5ef CALL 0x7b4960 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e5f4u);
        recomp_call(c, 0x7b4960u);
    }
    c->eip = 0x73e5efu; recomp_jump(c, 0x73e5f4u); return;
}
__attribute__((noinline)) void fn_0073e5f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0073e5f4 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0073e5f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73e5f9u; recomp_jump(c, 0x73e672u); return; }  /* 0073e5f9 JE 0x73e672 */
    c->eip = 0x73e5f9u; recomp_jump(c, 0x73e5fbu); return;
}
__attribute__((noinline)) void fn_0073e5fb(X86 *RECOMP_CTX c) {
    {   /* 0073e5fb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e5fc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073e5fd MOV ECX,EDI */
    {   /* 0073e5ff CALL 0x70d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e604u);
        recomp_call(c, 0x70d9a0u);
    }
    c->eip = 0x73e5ffu; recomp_jump(c, 0x73e604u); return;
}
__attribute__((noinline)) void fn_0073e604(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0073e604 MOV EBP,EAX */
    c->r[3] = (c->r[6] + 0x40u);  /* 0073e606 LEA EBX,dword ptr [ESI + 0x40] */
    {   /* 0073e609 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0073e60a MOV ECX,EBX */
    {   /* 0073e60c CALL 0x51a2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e611u);
        recomp_call(c, 0x51a2b0u);
    }
    c->eip = 0x73e60cu; recomp_jump(c, 0x73e611u); return;
}
__attribute__((noinline)) void fn_0073e611(X86 *RECOMP_CTX c) {
    {   /* 0073e611 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e613 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x73e615u; recomp_jump(c, 0x73e670u); return; }  /* 0073e615 JBE 0x73e670 */
    c->eip = 0x73e615u; recomp_jump(c, 0x73e617u); return;
}
__attribute__((noinline)) void fn_0073e617(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0073e617 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0073e61b CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e620u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x73e61bu; recomp_jump(c, 0x73e620u); return;
}
__attribute__((noinline)) void fn_0073e620(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073e620 MOV ESI,EAX */
    {   /* 0073e622 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0073e624 MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x73e628u; recomp_jump(c, 0x73e634u); return; }  /* 0073e628 JE 0x73e634 */
    c->eip = 0x73e628u; recomp_jump(c, 0x73e62au); return;
}
__attribute__((noinline)) void fn_0073e62a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0073e62a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0073e62d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e62e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x73e634u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e62eu; recomp_jump(c, 0x73e634u); return;
}
__attribute__((noinline)) void fn_0073e634(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0073e634 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0073e638 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e639 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0073e63a MOV ECX,EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0073e63c MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 0073e644 CALL 0x51a4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e649u);
        recomp_call(c, 0x51a4c0u);
    }
    c->eip = 0x73e644u; recomp_jump(c, 0x73e649u); return;
}
__attribute__((noinline)) void fn_0073e649(X86 *RECOMP_CTX c) {
    {   /* 0073e649 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0073e64b MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x73e653u; recomp_jump(c, 0x73e66bu); return; }  /* 0073e653 JE 0x73e66b */
    c->eip = 0x73e653u; recomp_jump(c, 0x73e655u); return;
}
__attribute__((noinline)) void fn_0073e655(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0073e655 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0073e658 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e659 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73e65fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e659u; recomp_jump(c, 0x73e65fu); return;
}
__attribute__((noinline)) void fn_0073e65f(X86 *RECOMP_CTX c) {
    {   /* 0073e65f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73e661u; recomp_jump(c, 0x73e66bu); return; }  /* 0073e661 JNE 0x73e66b */
    c->eip = 0x73e661u; recomp_jump(c, 0x73e663u); return;
}
__attribute__((noinline)) void fn_0073e663(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0073e663 MOV EAX,dword ptr [ESI] */
    {   /* 0073e665 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073e667 MOV ECX,ESI */
    {   /* 0073e669 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73e66bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e669u; recomp_jump(c, 0x73e66bu); return;
}
__attribute__((noinline)) void fn_0073e66b(X86 *RECOMP_CTX c) {
    {   /* 0073e66b INC EDI */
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
    {   /* 0073e66c CMP EDI,EBP */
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
    if (c->eflags_cf) { c->eip = 0x73e66eu; recomp_jump(c, 0x73e617u); return; }  /* 0073e66e JB 0x73e617 */
    c->eip = 0x73e66eu; recomp_jump(c, 0x73e670u); return;
}
__attribute__((noinline)) void fn_0073e670(X86 *RECOMP_CTX c) {
    {   /* 0073e670 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0073e671 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x73e671u; recomp_jump(c, 0x73e672u); return;
}
__attribute__((noinline)) void fn_0073e672(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0073e672 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0073e676 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e677 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e678 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e67f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e682 RET 0x4 */
}
__attribute__((noinline)) void fn_0073e690(X86 *RECOMP_CTX c) {
    {   /* 0073e690 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e691 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e692 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e693 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0073e694 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0073e698 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073e699 MOV ESI,ECX */
    {   /* 0073e69b CALL 0x6ff220 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e6a0u);
        recomp_call(c, 0x6ff220u);
    }
    c->eip = 0x73e69bu; recomp_jump(c, 0x73e6a0u); return;
}
__attribute__((noinline)) void fn_0073e6a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 0073e6a0 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 0073e6a6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0073e6a8 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0073e6ac PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x4u;  /* 0073e6ad MOV EBX,0x4 */
    {   /* 0073e6b2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x54u);  /* 0073e6b3 LEA EDX,dword ptr [ESI + 0x54] */
    {   /* 0073e6b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e6b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0073e6b8 MOV dword ptr [ESP + 0x20],EBX */
    {   /* 0073e6bc CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73e6bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e6bcu; recomp_jump(c, 0x73e6bfu); return;
}
__attribute__((noinline)) void fn_0073e6bf(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x4au)));  /* 0073e6bf MOVZX EAX,word ptr [ESI + 0x4a] */
    {   /* 0073e6c3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0073e6c5 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0073e6c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e6ca PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x34u);  /* 0073e6cb LEA EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0073e6cf MOV dword ptr [ESP + 0x34],EAX */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 0073e6d3 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 0073e6d9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e6da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0073e6db MOV dword ptr [ESP + 0x34],EBX */
    {   /* 0073e6df CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73e6e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e6dfu; recomp_jump(c, 0x73e6e2u); return;
}
__attribute__((noinline)) void fn_0073e6e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0073e6e2 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 0073e6e6 ADD ESP,0x28 */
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
    {   /* 0073e6e9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e6eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x73e6edu; recomp_jump(c, 0x73e707u); return; }  /* 0073e6ed JBE 0x73e707 */
    c->eip = 0x73e6edu; recomp_jump(c, 0x73e6efu); return;
}
__attribute__((noinline)) void fn_0073e6ef(X86 *RECOMP_CTX c) {
    ;  /* 0073e6ef NOP */
    c->eip = 0x73e6efu; recomp_jump(c, 0x73e6f0u); return;
}
__attribute__((noinline)) void fn_0073e6f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0073e6f0 MOV ECX,dword ptr [ESI + 0x44] */
    c->r[2] = rd32((c->r[1] + c->r[3] * 4u));  /* 0073e6f3 MOV EDX,dword ptr [ECX + EBX*0x4] */
    c->r[0] = rd32(c->r[7]);  /* 0073e6f6 MOV EAX,dword ptr [EDI] */
    {   /* 0073e6f8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073e6f9 MOV ECX,EDI */
    {   /* 0073e6fb CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x73e6feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e6fbu; recomp_jump(c, 0x73e6feu); return;
}
__attribute__((noinline)) void fn_0073e6fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0073e6fe MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0073e702 INC EBX */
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
    {   /* 0073e703 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x73e705u; recomp_jump(c, 0x73e6f0u); return; }  /* 0073e705 JB 0x73e6f0 */
    c->eip = 0x73e705u; recomp_jump(c, 0x73e707u); return;
}
__attribute__((noinline)) void fn_0073e707(X86 *RECOMP_CTX c) {
    {   /* 0073e707 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e708 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073e709 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0073e70a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e70b RET 0x4 */
}
__attribute__((noinline)) void fn_0073e710(X86 *RECOMP_CTX c) {
    {   /* 0073e710 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e712 PUSH 0x989938 */
        uint32_t v_ = 0x989938u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073e717 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073e71d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073e71e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073e725 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e726 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073e727 MOV ESI,ECX */
    {   /* 0073e729 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0073e72a MOV dword ptr [ESP + 0x8],ESI */
    {   /* 0073e72e CALL 0x7bbc50 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e733u);
        recomp_call(c, 0x7bbc50u);
    }
    c->eip = 0x73e72eu; recomp_jump(c, 0x73e733u); return;
}
__attribute__((noinline)) void fn_0073e733(X86 *RECOMP_CTX c) {
    {   /* 0073e733 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e735 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e737 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0073e739 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0073e73c MOV dword ptr [ESP + 0x1c],EDI */
    wr32(c->r[6], (uint32_t)(0xa3f128u));  /* 0073e740 MOV dword ptr [ESI],0xa3f128 */
    {   /* 0073e746 CALL 0x51a1d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e74bu);
        recomp_call(c, 0x51a1d0u);
    }
    c->eip = 0x73e746u; recomp_jump(c, 0x73e74bu); return;
}
__attribute__((noinline)) void fn_0073e74b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0073e74b MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[7]));  /* 0073e74f MOV dword ptr [ESI + 0x50],EDI */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[7]));  /* 0073e752 MOV dword ptr [ESI + 0x54],EDI */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[7]));  /* 0073e755 MOV dword ptr [ESI + 0x58],EDI */
    {   /* 0073e758 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0073e759 MOV EAX,ESI */
    {   /* 0073e75b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e75c MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e763 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e766 RET */
}
__attribute__((noinline)) void fn_0073e770(X86 *RECOMP_CTX c) {
    {   /* 0073e770 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073e771 MOV ESI,ECX */
    {   /* 0073e773 CALL 0x73e1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e778u);
        recomp_call(c, 0x73e1f0u);
    }
    c->eip = 0x73e773u; recomp_jump(c, 0x73e778u); return;
}
__attribute__((noinline)) void fn_0073e778(X86 *RECOMP_CTX c) {
    {   /* 0073e778 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73e77du; recomp_jump(c, 0x73e788u); return; }  /* 0073e77d JE 0x73e788 */
    c->eip = 0x73e77du; recomp_jump(c, 0x73e77fu); return;
}
__attribute__((noinline)) void fn_0073e77f(X86 *RECOMP_CTX c) {
    {   /* 0073e77f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e780 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e785u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73e780u; recomp_jump(c, 0x73e785u); return;
}
__attribute__((noinline)) void fn_0073e785(X86 *RECOMP_CTX c) {
    {   /* 0073e785 ADD ESP,0x4 */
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
    c->eip = 0x73e785u; recomp_jump(c, 0x73e788u); return;
}
__attribute__((noinline)) void fn_0073e788(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0073e788 MOV EAX,ESI */
    {   /* 0073e78a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e78b RET 0x4 */
}
__attribute__((noinline)) void fn_0073e790(X86 *RECOMP_CTX c) {
    {   /* 0073e790 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e792 PUSH 0x9898ab */
        uint32_t v_ = 0x9898abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073e797 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073e79d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073e79e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073e7a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e7a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e7a7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e7a8 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0073e7aa MOV EDI,ECX */
    {   /* 0073e7ac CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e7b1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73e7acu; recomp_jump(c, 0x73e7b1u); return;
}
__attribute__((noinline)) void fn_0073e7b1(X86 *RECOMP_CTX c) {
    {   /* 0073e7b1 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0073e7b4 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0073e7b8 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e7ba CMP EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0073e7bc MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x73e7c0u; recomp_jump(c, 0x73e7cbu); return; }  /* 0073e7c0 JE 0x73e7cb */
    c->eip = 0x73e7c0u; recomp_jump(c, 0x73e7c2u); return;
}
__attribute__((noinline)) void fn_0073e7c2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0073e7c2 MOV ECX,EAX */
    {   /* 0073e7c4 CALL 0x73e710 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e7c9u);
        recomp_call(c, 0x73e710u);
    }
    c->eip = 0x73e7c4u; recomp_jump(c, 0x73e7c9u); return;
}
__attribute__((noinline)) void fn_0073e7c9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073e7c9 MOV ESI,EAX */
    c->eip = 0x73e7c9u; recomp_jump(c, 0x73e7cbu); return;
}
__attribute__((noinline)) void fn_0073e7cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0073e7cb MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0073e7cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e7d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073e7d1 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0073e7d3 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0073e7db CALL 0x73e340 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e7e0u);
        recomp_call(c, 0x73e340u);
    }
    c->eip = 0x73e7dbu; recomp_jump(c, 0x73e7e0u); return;
}
__attribute__((noinline)) void fn_0073e7e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0073e7e0 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0073e7e4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0073e7e5 MOV EAX,ESI */
    {   /* 0073e7e7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e7e8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e7ef ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e7f2 RET 0x4 */
}
__attribute__((noinline)) void fn_0073e800(X86 *RECOMP_CTX c) {
    {   /* 0073e800 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e802 PUSH 0x9898ab */
        uint32_t v_ = 0x9898abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073e807 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073e80d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073e80e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073e815 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e816 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e818 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e81du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73e818u; recomp_jump(c, 0x73e81du); return;
}
__attribute__((noinline)) void fn_0073e81d(X86 *RECOMP_CTX c) {
    {   /* 0073e81d ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0073e820 MOV dword ptr [ESP],EAX */
    {   /* 0073e823 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0073e825 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x73e82du; recomp_jump(c, 0x73e845u); return; }  /* 0073e82d JE 0x73e845 */
    c->eip = 0x73e82du; recomp_jump(c, 0x73e82fu); return;
}
__attribute__((noinline)) void fn_0073e82f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0073e82f MOV ECX,EAX */
    {   /* 0073e831 CALL 0x73e710 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e836u);
        recomp_call(c, 0x73e710u);
    }
    c->eip = 0x73e831u; recomp_jump(c, 0x73e836u); return;
}
__attribute__((noinline)) void fn_0073e836(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0073e836 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e83a MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e841 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e844 RET */
}
__attribute__((noinline)) void fn_0073e845(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0073e845 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0073e849 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e84b MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e852 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e855 RET */
}
__attribute__((noinline)) void fn_0073e860(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae8000u);  /* 0073e860 MOV EAX,dword ptr [0xae8000] */
    {   /* 0073e865 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73e867u; recomp_jump(c, 0x73e879u); return; }  /* 0073e867 JE 0x73e879 */
    c->eip = 0x73e867u; recomp_jump(c, 0x73e869u); return;
}
__attribute__((noinline)) void fn_0073e869(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0073e869 MOV EDX,dword ptr [EAX] */
    {   /* 0073e86b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0073e86c MOV ECX,EAX */
    {   /* 0073e86e CALL dword ptr [EDX + 0x10c] */
        uint32_t t_ = rd32((c->r[2] + 0x10cu));
        c->r[4] -= 4; wr32(c->r[4], 0x73e874u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e86eu; recomp_jump(c, 0x73e874u); return;
}
__attribute__((noinline)) void fn_0073e874(X86 *RECOMP_CTX c) {
    {   /* 0073e874 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73e876u; recomp_jump(c, 0x73e879u); return; }  /* 0073e876 JNE 0x73e879 */
    c->eip = 0x73e876u; recomp_jump(c, 0x73e878u); return;
}
__attribute__((noinline)) void fn_0073e878(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e878 RET */
}
__attribute__((noinline)) void fn_0073e879(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0073e879 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e87b RET */
}
__attribute__((noinline)) void fn_0073e880(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0073e880 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0073e884 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e885 CALL 0x6f3c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e88au);
        recomp_call(c, 0x6f3c10u);
    }
    c->eip = 0x73e885u; recomp_jump(c, 0x73e88au); return;
}
__attribute__((noinline)) void fn_0073e88a(X86 *RECOMP_CTX c) {
    {   /* 0073e88a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0073e88c SETNE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e88f RET 0x4 */
}
__attribute__((noinline)) void fn_0073e8a0(X86 *RECOMP_CTX c) {
    c->eip = 0x73e8a0u; recomp_jump(c, 0x6f4230u); return;  /* 0073e8a0 JMP 0x6f4230 */
}
__attribute__((noinline)) void fn_0073e8b0(X86 *RECOMP_CTX c) {
    {   /* 0073e8b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e8b1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0073e8b2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0073e8b6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073e8b7 MOV ESI,ECX */
    {   /* 0073e8b9 CALL 0x6f3c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e8beu);
        recomp_call(c, 0x6f3c50u);
    }
    c->eip = 0x73e8b9u; recomp_jump(c, 0x73e8beu); return;
}
__attribute__((noinline)) void fn_0073e8be(X86 *RECOMP_CTX c) {
    {   /* 0073e8be TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73e8c0u; recomp_jump(c, 0x73e901u); return; }  /* 0073e8c0 JE 0x73e901 */
    c->eip = 0x73e8c0u; recomp_jump(c, 0x73e8c2u); return;
}
__attribute__((noinline)) void fn_0073e8c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x100u));  /* 0073e8c2 MOV EAX,dword ptr [ESI + 0x100] */
    {   /* 0073e8c8 CMP EAX,dword ptr [EDI + 0x100] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[7] + 0x100u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73e8ceu; recomp_jump(c, 0x73e901u); return; }  /* 0073e8ce JNE 0x73e901 */
    c->eip = 0x73e8ceu; recomp_jump(c, 0x73e8d0u); return;
}
__attribute__((noinline)) void fn_0073e8d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x108u));  /* 0073e8d0 MOV ECX,dword ptr [ESI + 0x108] */
    {   /* 0073e8d6 CMP ECX,dword ptr [EDI + 0x108] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[7] + 0x108u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73e8dcu; recomp_jump(c, 0x73e901u); return; }  /* 0073e8dc JNE 0x73e901 */
    c->eip = 0x73e8dcu; recomp_jump(c, 0x73e8deu); return;
}
__attribute__((noinline)) void fn_0073e8de(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x104u));  /* 0073e8de MOV EDX,dword ptr [ESI + 0x104] */
    {   /* 0073e8e4 CMP EDX,dword ptr [EDI + 0x104] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[7] + 0x104u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73e8eau; recomp_jump(c, 0x73e901u); return; }  /* 0073e8ea JNE 0x73e901 */
    c->eip = 0x73e8eau; recomp_jump(c, 0x73e8ecu); return;
}
__attribute__((noinline)) void fn_0073e8ec(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x190u))) & 0xffu);  /* 0073e8ec MOV AL,byte ptr [ESI + 0x190] */
    {   /* 0073e8f2 CMP AL,byte ptr [EDI + 0x190] */
        uint32_t a_ = (uint8_t)c->r[0], b_ = rd8((c->r[7] + 0x190u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73e8f8u; recomp_jump(c, 0x73e901u); return; }  /* 0073e8f8 JNE 0x73e901 */
    c->eip = 0x73e8f8u; recomp_jump(c, 0x73e8fau); return;
}
__attribute__((noinline)) void fn_0073e8fa(X86 *RECOMP_CTX c) {
    {   /* 0073e8fa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0073e8fb MOV AL,0x1 */
    {   /* 0073e8fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e8fe RET 0x4 */
}
__attribute__((noinline)) void fn_0073e901(X86 *RECOMP_CTX c) {
    {   /* 0073e901 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e902 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e904 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073e905 RET 0x4 */
}
__attribute__((noinline)) void fn_0073e910(X86 *RECOMP_CTX c) {
    {   /* 0073e910 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073e911 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x18cu));  /* 0073e913 MOV EAX,dword ptr [ESI + 0x18c] */
    {   /* 0073e919 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073e91b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x18cu);  /* 0073e91c LEA EDI,dword ptr [ESI + 0x18c] */
    if (!c->eflags_zf) { c->eip = 0x73e922u; recomp_jump(c, 0x73e94bu); return; }  /* 0073e922 JNE 0x73e94b */
    c->eip = 0x73e922u; recomp_jump(c, 0x73e924u); return;
}
__attribute__((noinline)) void fn_0073e924(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x188u));  /* 0073e924 MOV EAX,dword ptr [ESI + 0x188] */
    {   /* 0073e92a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73e92cu; recomp_jump(c, 0x73e94bu); return; }  /* 0073e92c JE 0x73e94b */
    c->eip = 0x73e92cu; recomp_jump(c, 0x73e92eu); return;
}
__attribute__((noinline)) void fn_0073e92e(X86 *RECOMP_CTX c) {
    {   /* 0073e92e CALL 0x739110 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e933u);
        recomp_call(c, 0x739110u);
    }
    c->eip = 0x73e92eu; recomp_jump(c, 0x73e933u); return;
}
__attribute__((noinline)) void fn_0073e933(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x188u));  /* 0073e933 MOV ECX,dword ptr [ESI + 0x188] */
    c->r[2] = rd32(c->r[0]);  /* 0073e939 MOV EDX,dword ptr [EAX] */
    {   /* 0073e93b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e93d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0073e93e MOV ECX,EAX */
    {   /* 0073e940 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73e943u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e940u; recomp_jump(c, 0x73e943u); return;
}
__attribute__((noinline)) void fn_0073e943(X86 *RECOMP_CTX c) {
    {   /* 0073e943 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073e944 MOV ECX,EDI */
    {   /* 0073e946 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e94bu);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x73e946u; recomp_jump(c, 0x73e94bu); return;
}
__attribute__((noinline)) void fn_0073e94b(X86 *RECOMP_CTX c) {
    {   /* 0073e94b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e94c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e94d RET */
}
__attribute__((noinline)) void fn_0073e950(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb4938cu;  /* 0073e950 MOV EAX,0xb4938c */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e955 RET */
}
__attribute__((noinline)) void fn_0073e960(X86 *RECOMP_CTX c) {
    {   /* 0073e960 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e962 PUSH 0x989958 */
        uint32_t v_ = 0x989958u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073e967 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073e96d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073e96e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073e975 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e976 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e977 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0073e978 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0073e97a MOV dword ptr [ESP + 0x8],EDI */
    wr32(c->r[7], (uint32_t)(0xa3f1d8u));  /* 0073e97e MOV dword ptr [EDI],0xa3f1d8 */
    c->r[6] = rd32((c->r[7] + 0x18cu));  /* 0073e984 MOV ESI,dword ptr [EDI + 0x18c] */
    {   /* 0073e98a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0073e98c MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x73e994u; recomp_jump(c, 0x73e9bau); return; }  /* 0073e994 JE 0x73e9ba */
    c->eip = 0x73e994u; recomp_jump(c, 0x73e996u); return;
}
__attribute__((noinline)) void fn_0073e996(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0073e996 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0073e999 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e99a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73e9a0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e99au; recomp_jump(c, 0x73e9a0u); return;
}
__attribute__((noinline)) void fn_0073e9a0(X86 *RECOMP_CTX c) {
    {   /* 0073e9a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73e9a2u; recomp_jump(c, 0x73e9b0u); return; }  /* 0073e9a2 JNE 0x73e9b0 */
    c->eip = 0x73e9a2u; recomp_jump(c, 0x73e9a4u); return;
}
__attribute__((noinline)) void fn_0073e9a4(X86 *RECOMP_CTX c) {
    {   /* 0073e9a4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73e9a6u; recomp_jump(c, 0x73e9b0u); return; }  /* 0073e9a6 JE 0x73e9b0 */
    c->eip = 0x73e9a6u; recomp_jump(c, 0x73e9a8u); return;
}
__attribute__((noinline)) void fn_0073e9a8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073e9a8 MOV EDX,dword ptr [ESI] */
    {   /* 0073e9aa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073e9ac MOV ECX,ESI */
    {   /* 0073e9ae CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73e9b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73e9aeu; recomp_jump(c, 0x73e9b0u); return;
}
__attribute__((noinline)) void fn_0073e9b0(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x18cu), (uint32_t)(0x0u));  /* 0073e9b0 MOV dword ptr [EDI + 0x18c],0x0 */
    c->eip = 0x73e9b0u; recomp_jump(c, 0x73e9bau); return;
}
__attribute__((noinline)) void fn_0073e9ba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0073e9ba MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0073e9bc MOV dword ptr [ESP + 0x14],0xffffffff */
    {   /* 0073e9c4 CALL 0x6f3d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x73e9c9u);
        recomp_call(c, 0x6f3d90u);
    }
    c->eip = 0x73e9c4u; recomp_jump(c, 0x73e9c9u); return;
}
__attribute__((noinline)) void fn_0073e9c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0073e9c9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0073e9cd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073e9ce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073e9cf MOV dword ptr FS:[0x0],ECX */
    {   /* 0073e9d6 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073e9d9 RET */
}
__attribute__((noinline)) void fn_0073e9e0(X86 *RECOMP_CTX c) {
    {   /* 0073e9e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e9e2 PUSH 0x98998e */
        uint32_t v_ = 0x98998eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073e9e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073e9ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073e9ee MOV dword ptr FS:[0x0],ESP */
    {   /* 0073e9f5 SUB ESP,0x20 */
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
    {   /* 0073e9f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e9f9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e9fa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073e9fb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0073e9fc MOV EBP,ECX */
    {   /* 0073e9fe PUSH 0x70 */
        uint32_t v_ = 0x70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0073ea00 MOV dword ptr [ESP + 0x14],EBP */
    {   /* 0073ea04 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ea09u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73ea04u; recomp_jump(c, 0x73ea09u); return;
}
__attribute__((noinline)) void fn_0073ea09(X86 *RECOMP_CTX c) {
    {   /* 0073ea09 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0073ea0c MOV dword ptr [ESP + 0x14],EAX */
    c->r[6] = rd32((c->r[4] + 0x40u));  /* 0073ea10 MOV ESI,dword ptr [ESP + 0x40] */
    {   /* 0073ea14 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073ea16 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 0073ea18 MOV dword ptr [ESP + 0x38],EBX */
    if (c->eflags_zf) { c->eip = 0x73ea1cu; recomp_jump(c, 0x73ea3du); return; }  /* 0073ea1c JE 0x73ea3d */
    c->eip = 0x73ea1cu; recomp_jump(c, 0x73ea1eu); return;
}
__attribute__((noinline)) void fn_0073ea1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0073ea1e MOV ECX,dword ptr [ESI + 0x60] */
    c->r[2] = rd32((c->r[6] + 0x58u));  /* 0073ea21 MOV EDX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[2]);  /* 0073ea24 MOV EDX,dword ptr [EDX] */
    c->r[7] = rd32((c->r[6] + 0x54u));  /* 0073ea26 MOV EDI,dword ptr [ESI + 0x54] */
    c->r[7] = rd32(c->r[7]);  /* 0073ea29 MOV EDI,dword ptr [EDI] */
    {   /* 0073ea2b PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ea2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0073ea2e LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0073ea31 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ea32 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ea33 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0073ea34 MOV ECX,EAX */
    {   /* 0073ea36 CALL 0x708e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ea3bu);
        recomp_call(c, 0x708e00u);
    }
    c->eip = 0x73ea36u; recomp_jump(c, 0x73ea3bu); return;
}
__attribute__((noinline)) void fn_0073ea3b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0073ea3b MOV EBX,EAX */
    c->eip = 0x73ea3bu; recomp_jump(c, 0x73ea3du); return;
}
__attribute__((noinline)) void fn_0073ea3d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x18cu));  /* 0073ea3d MOV EDI,dword ptr [EBP + 0x18c] */
    {   /* 0073ea43 CMP EDI,EBX */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(0xffffffffu));  /* 0073ea45 MOV dword ptr [ESP + 0x38],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x73ea4du; recomp_jump(c, 0x73ea85u); return; }  /* 0073ea4d JE 0x73ea85 */
    c->eip = 0x73ea4du; recomp_jump(c, 0x73ea4fu); return;
}
__attribute__((noinline)) void fn_0073ea4f(X86 *RECOMP_CTX c) {
    {   /* 0073ea4f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73ea51u; recomp_jump(c, 0x73ea6du); return; }  /* 0073ea51 JE 0x73ea6d */
    c->eip = 0x73ea51u; recomp_jump(c, 0x73ea53u); return;
}
__attribute__((noinline)) void fn_0073ea53(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0073ea53 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0073ea56 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ea57 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73ea5du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ea57u; recomp_jump(c, 0x73ea5du); return;
}
__attribute__((noinline)) void fn_0073ea5d(X86 *RECOMP_CTX c) {
    {   /* 0073ea5d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73ea5fu; recomp_jump(c, 0x73ea6du); return; }  /* 0073ea5f JNE 0x73ea6d */
    c->eip = 0x73ea5fu; recomp_jump(c, 0x73ea61u); return;
}
__attribute__((noinline)) void fn_0073ea61(X86 *RECOMP_CTX c) {
    {   /* 0073ea61 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73ea63u; recomp_jump(c, 0x73ea6du); return; }  /* 0073ea63 JE 0x73ea6d */
    c->eip = 0x73ea63u; recomp_jump(c, 0x73ea65u); return;
}
__attribute__((noinline)) void fn_0073ea65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0073ea65 MOV EAX,dword ptr [EDI] */
    {   /* 0073ea67 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073ea69 MOV ECX,EDI */
    {   /* 0073ea6b CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73ea6du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ea6bu; recomp_jump(c, 0x73ea6du); return;
}
__attribute__((noinline)) void fn_0073ea6d(X86 *RECOMP_CTX c) {
    {   /* 0073ea6d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x18cu), (uint32_t)(c->r[3]));  /* 0073ea6f MOV dword ptr [EBP + 0x18c],EBX */
    if (c->eflags_zf) { c->eip = 0x73ea75u; recomp_jump(c, 0x73ea85u); return; }  /* 0073ea75 JE 0x73ea85 */
    c->eip = 0x73ea75u; recomp_jump(c, 0x73ea77u); return;
}
__attribute__((noinline)) void fn_0073ea77(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(0x9eb078u);  /* 0073ea77 MOV EBP,dword ptr [0x9eb078] */
    {   /* 0073ea7d ADD EBX,0x4 */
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
    {   /* 0073ea80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ea81 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x73ea83u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ea81u; recomp_jump(c, 0x73ea83u); return;
}
__attribute__((noinline)) void fn_0073ea83(X86 *RECOMP_CTX c) {
    c->eip = 0x73ea83u; recomp_jump(c, 0x73ea8bu); return;  /* 0073ea83 JMP 0x73ea8b */
}
__attribute__((noinline)) void fn_0073ea85(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(0x9eb078u);  /* 0073ea85 MOV EBP,dword ptr [0x9eb078] */
    c->eip = 0x73ea85u; recomp_jump(c, 0x73ea8bu); return;
}
__attribute__((noinline)) void fn_0073ea8b(X86 *RECOMP_CTX c) {
    {   /* 0073ea8b PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ea90 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ea95 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ea97 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0073ea99 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0073ea9d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ea9e CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x73eaa3u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x73ea9eu; recomp_jump(c, 0x73eaa3u); return;
}
__attribute__((noinline)) void fn_0073eaa3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0073eaa3 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0073eaa7 CMP EAX,ESI */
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
    c->r[3] = rd32(0x9eb07cu);  /* 0073eaa9 MOV EBX,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x1u));  /* 0073eaaf MOV dword ptr [ESP + 0x38],0x1 */
    if (c->eflags_zf) { c->eip = 0x73eab7u; recomp_jump(c, 0x73eae3u); return; }  /* 0073eab7 JE 0x73eae3 */
    c->eip = 0x73eab7u; recomp_jump(c, 0x73eab9u); return;
}
__attribute__((noinline)) void fn_0073eab9(X86 *RECOMP_CTX c) {
    {   /* 0073eab9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eabbu; recomp_jump(c, 0x73ead5u); return; }  /* 0073eabb JE 0x73ead5 */
    c->eip = 0x73eabbu; recomp_jump(c, 0x73eabdu); return;
}
__attribute__((noinline)) void fn_0073eabd(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0073eabd MOV EDI,EAX */
    {   /* 0073eabf ADD EAX,0x4 */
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
    {   /* 0073eac2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eac3 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x73eac5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eac3u; recomp_jump(c, 0x73eac5u); return;
}
__attribute__((noinline)) void fn_0073eac5(X86 *RECOMP_CTX c) {
    {   /* 0073eac5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73eac7u; recomp_jump(c, 0x73ead5u); return; }  /* 0073eac7 JNE 0x73ead5 */
    c->eip = 0x73eac7u; recomp_jump(c, 0x73eac9u); return;
}
__attribute__((noinline)) void fn_0073eac9(X86 *RECOMP_CTX c) {
    {   /* 0073eac9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eacbu; recomp_jump(c, 0x73ead5u); return; }  /* 0073eacb JE 0x73ead5 */
    c->eip = 0x73eacbu; recomp_jump(c, 0x73eacdu); return;
}
__attribute__((noinline)) void fn_0073eacd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0073eacd MOV EDX,dword ptr [EDI] */
    {   /* 0073eacf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073ead1 MOV ECX,EDI */
    {   /* 0073ead3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73ead5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ead3u; recomp_jump(c, 0x73ead5u); return;
}
__attribute__((noinline)) void fn_0073ead5(X86 *RECOMP_CTX c) {
    {   /* 0073ead5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0073ead7 MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x73eadbu; recomp_jump(c, 0x73eae3u); return; }  /* 0073eadb JE 0x73eae3 */
    c->eip = 0x73eadbu; recomp_jump(c, 0x73eaddu); return;
}
__attribute__((noinline)) void fn_0073eadd(X86 *RECOMP_CTX c) {
    {   /* 0073eadd ADD ESI,0x4 */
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
    {   /* 0073eae0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eae1 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x73eae3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eae1u; recomp_jump(c, 0x73eae3u); return;
}
__attribute__((noinline)) void fn_0073eae3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0073eae3 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 0073eae7 MOV EDI,dword ptr [ESP + 0x44] */
    {   /* 0073eaeb CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x73eaedu; recomp_jump(c, 0x73eb19u); return; }  /* 0073eaed JE 0x73eb19 */
    c->eip = 0x73eaedu; recomp_jump(c, 0x73eaefu); return;
}
__attribute__((noinline)) void fn_0073eaef(X86 *RECOMP_CTX c) {
    {   /* 0073eaef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eaf1u; recomp_jump(c, 0x73eb0bu); return; }  /* 0073eaf1 JE 0x73eb0b */
    c->eip = 0x73eaf1u; recomp_jump(c, 0x73eaf3u); return;
}
__attribute__((noinline)) void fn_0073eaf3(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073eaf3 MOV ESI,EAX */
    {   /* 0073eaf5 ADD EAX,0x4 */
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
    {   /* 0073eaf8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eaf9 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x73eafbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eaf9u; recomp_jump(c, 0x73eafbu); return;
}
__attribute__((noinline)) void fn_0073eafb(X86 *RECOMP_CTX c) {
    {   /* 0073eafb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73eafdu; recomp_jump(c, 0x73eb0bu); return; }  /* 0073eafd JNE 0x73eb0b */
    c->eip = 0x73eafdu; recomp_jump(c, 0x73eaffu); return;
}
__attribute__((noinline)) void fn_0073eaff(X86 *RECOMP_CTX c) {
    {   /* 0073eaff TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eb01u; recomp_jump(c, 0x73eb0bu); return; }  /* 0073eb01 JE 0x73eb0b */
    c->eip = 0x73eb01u; recomp_jump(c, 0x73eb03u); return;
}
__attribute__((noinline)) void fn_0073eb03(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0073eb03 MOV EAX,dword ptr [ESI] */
    {   /* 0073eb05 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073eb07 MOV ECX,ESI */
    {   /* 0073eb09 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73eb0bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eb09u; recomp_jump(c, 0x73eb0bu); return;
}
__attribute__((noinline)) void fn_0073eb0b(X86 *RECOMP_CTX c) {
    {   /* 0073eb0b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0073eb0d MOV dword ptr [ESP + 0x1c],EDI */
    if (c->eflags_zf) { c->eip = 0x73eb11u; recomp_jump(c, 0x73eb19u); return; }  /* 0073eb11 JE 0x73eb19 */
    c->eip = 0x73eb11u; recomp_jump(c, 0x73eb13u); return;
}
__attribute__((noinline)) void fn_0073eb13(X86 *RECOMP_CTX c) {
    {   /* 0073eb13 ADD EDI,0x4 */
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
    {   /* 0073eb16 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eb17 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x73eb19u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eb17u; recomp_jump(c, 0x73eb19u); return;
}
__attribute__((noinline)) void fn_0073eb19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0073eb19 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[7] = rd32((c->r[4] + 0x48u));  /* 0073eb1d MOV EDI,dword ptr [ESP + 0x48] */
    {   /* 0073eb21 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x73eb23u; recomp_jump(c, 0x73eb4fu); return; }  /* 0073eb23 JE 0x73eb4f */
    c->eip = 0x73eb23u; recomp_jump(c, 0x73eb25u); return;
}
__attribute__((noinline)) void fn_0073eb25(X86 *RECOMP_CTX c) {
    {   /* 0073eb25 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eb27u; recomp_jump(c, 0x73eb41u); return; }  /* 0073eb27 JE 0x73eb41 */
    c->eip = 0x73eb27u; recomp_jump(c, 0x73eb29u); return;
}
__attribute__((noinline)) void fn_0073eb29(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073eb29 MOV ESI,EAX */
    {   /* 0073eb2b ADD EAX,0x4 */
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
    {   /* 0073eb2e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eb2f CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x73eb31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eb2fu; recomp_jump(c, 0x73eb31u); return;
}
__attribute__((noinline)) void fn_0073eb31(X86 *RECOMP_CTX c) {
    {   /* 0073eb31 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73eb33u; recomp_jump(c, 0x73eb41u); return; }  /* 0073eb33 JNE 0x73eb41 */
    c->eip = 0x73eb33u; recomp_jump(c, 0x73eb35u); return;
}
__attribute__((noinline)) void fn_0073eb35(X86 *RECOMP_CTX c) {
    {   /* 0073eb35 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eb37u; recomp_jump(c, 0x73eb41u); return; }  /* 0073eb37 JE 0x73eb41 */
    c->eip = 0x73eb37u; recomp_jump(c, 0x73eb39u); return;
}
__attribute__((noinline)) void fn_0073eb39(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073eb39 MOV EDX,dword ptr [ESI] */
    {   /* 0073eb3b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073eb3d MOV ECX,ESI */
    {   /* 0073eb3f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73eb41u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eb3fu; recomp_jump(c, 0x73eb41u); return;
}
__attribute__((noinline)) void fn_0073eb41(X86 *RECOMP_CTX c) {
    {   /* 0073eb41 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 0073eb43 MOV dword ptr [ESP + 0x20],EDI */
    if (c->eflags_zf) { c->eip = 0x73eb47u; recomp_jump(c, 0x73eb4fu); return; }  /* 0073eb47 JE 0x73eb4f */
    c->eip = 0x73eb47u; recomp_jump(c, 0x73eb49u); return;
}
__attribute__((noinline)) void fn_0073eb49(X86 *RECOMP_CTX c) {
    {   /* 0073eb49 ADD EDI,0x4 */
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
    {   /* 0073eb4c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eb4d CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x73eb4fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eb4du; recomp_jump(c, 0x73eb4fu); return;
}
__attribute__((noinline)) void fn_0073eb4f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0073eb4f MOV EAX,dword ptr [ESP + 0x24] */
    c->r[7] = rd32((c->r[4] + 0x4cu));  /* 0073eb53 MOV EDI,dword ptr [ESP + 0x4c] */
    {   /* 0073eb57 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x73eb59u; recomp_jump(c, 0x73eb85u); return; }  /* 0073eb59 JE 0x73eb85 */
    c->eip = 0x73eb59u; recomp_jump(c, 0x73eb5bu); return;
}
__attribute__((noinline)) void fn_0073eb5b(X86 *RECOMP_CTX c) {
    {   /* 0073eb5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eb5du; recomp_jump(c, 0x73eb77u); return; }  /* 0073eb5d JE 0x73eb77 */
    c->eip = 0x73eb5du; recomp_jump(c, 0x73eb5fu); return;
}
__attribute__((noinline)) void fn_0073eb5f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073eb5f MOV ESI,EAX */
    {   /* 0073eb61 ADD EAX,0x4 */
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
    {   /* 0073eb64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eb65 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x73eb67u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eb65u; recomp_jump(c, 0x73eb67u); return;
}
__attribute__((noinline)) void fn_0073eb67(X86 *RECOMP_CTX c) {
    {   /* 0073eb67 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73eb69u; recomp_jump(c, 0x73eb77u); return; }  /* 0073eb69 JNE 0x73eb77 */
    c->eip = 0x73eb69u; recomp_jump(c, 0x73eb6bu); return;
}
__attribute__((noinline)) void fn_0073eb6b(X86 *RECOMP_CTX c) {
    {   /* 0073eb6b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eb6du; recomp_jump(c, 0x73eb77u); return; }  /* 0073eb6d JE 0x73eb77 */
    c->eip = 0x73eb6du; recomp_jump(c, 0x73eb6fu); return;
}
__attribute__((noinline)) void fn_0073eb6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0073eb6f MOV EAX,dword ptr [ESI] */
    {   /* 0073eb71 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073eb73 MOV ECX,ESI */
    {   /* 0073eb75 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73eb77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eb75u; recomp_jump(c, 0x73eb77u); return;
}
__attribute__((noinline)) void fn_0073eb77(X86 *RECOMP_CTX c) {
    {   /* 0073eb77 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 0073eb79 MOV dword ptr [ESP + 0x24],EDI */
    if (c->eflags_zf) { c->eip = 0x73eb7du; recomp_jump(c, 0x73eb85u); return; }  /* 0073eb7d JE 0x73eb85 */
    c->eip = 0x73eb7du; recomp_jump(c, 0x73eb7fu); return;
}
__attribute__((noinline)) void fn_0073eb7f(X86 *RECOMP_CTX c) {
    {   /* 0073eb7f ADD EDI,0x4 */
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
    {   /* 0073eb82 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eb83 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x73eb85u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eb83u; recomp_jump(c, 0x73eb85u); return;
}
__attribute__((noinline)) void fn_0073eb85(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0073eb85 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[7] = rd32((c->r[4] + 0x50u));  /* 0073eb89 MOV EDI,dword ptr [ESP + 0x50] */
    {   /* 0073eb8d CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x73eb8fu; recomp_jump(c, 0x73ebbbu); return; }  /* 0073eb8f JE 0x73ebbb */
    c->eip = 0x73eb8fu; recomp_jump(c, 0x73eb91u); return;
}
__attribute__((noinline)) void fn_0073eb91(X86 *RECOMP_CTX c) {
    {   /* 0073eb91 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eb93u; recomp_jump(c, 0x73ebadu); return; }  /* 0073eb93 JE 0x73ebad */
    c->eip = 0x73eb93u; recomp_jump(c, 0x73eb95u); return;
}
__attribute__((noinline)) void fn_0073eb95(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073eb95 MOV ESI,EAX */
    {   /* 0073eb97 ADD EAX,0x4 */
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
    {   /* 0073eb9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eb9b CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x73eb9du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73eb9bu; recomp_jump(c, 0x73eb9du); return;
}
__attribute__((noinline)) void fn_0073eb9d(X86 *RECOMP_CTX c) {
    {   /* 0073eb9d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73eb9fu; recomp_jump(c, 0x73ebadu); return; }  /* 0073eb9f JNE 0x73ebad */
    c->eip = 0x73eb9fu; recomp_jump(c, 0x73eba1u); return;
}
__attribute__((noinline)) void fn_0073eba1(X86 *RECOMP_CTX c) {
    {   /* 0073eba1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73eba3u; recomp_jump(c, 0x73ebadu); return; }  /* 0073eba3 JE 0x73ebad */
    c->eip = 0x73eba3u; recomp_jump(c, 0x73eba5u); return;
}
__attribute__((noinline)) void fn_0073eba5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073eba5 MOV EDX,dword ptr [ESI] */
    {   /* 0073eba7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073eba9 MOV ECX,ESI */
    {   /* 0073ebab CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73ebadu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ebabu; recomp_jump(c, 0x73ebadu); return;
}
__attribute__((noinline)) void fn_0073ebad(X86 *RECOMP_CTX c) {
    {   /* 0073ebad TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 0073ebaf MOV dword ptr [ESP + 0x28],EDI */
    if (c->eflags_zf) { c->eip = 0x73ebb3u; recomp_jump(c, 0x73ebbbu); return; }  /* 0073ebb3 JE 0x73ebbb */
    c->eip = 0x73ebb3u; recomp_jump(c, 0x73ebb5u); return;
}
__attribute__((noinline)) void fn_0073ebb5(X86 *RECOMP_CTX c) {
    {   /* 0073ebb5 ADD EDI,0x4 */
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
    {   /* 0073ebb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ebb9 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x73ebbbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ebb9u; recomp_jump(c, 0x73ebbbu); return;
}
__attribute__((noinline)) void fn_0073ebbb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0073ebbb MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32((c->r[4] + 0x54u));  /* 0073ebbf MOV EDI,dword ptr [ESP + 0x54] */
    {   /* 0073ebc3 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x73ebc5u; recomp_jump(c, 0x73ebf1u); return; }  /* 0073ebc5 JE 0x73ebf1 */
    c->eip = 0x73ebc5u; recomp_jump(c, 0x73ebc7u); return;
}
__attribute__((noinline)) void fn_0073ebc7(X86 *RECOMP_CTX c) {
    {   /* 0073ebc7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73ebc9u; recomp_jump(c, 0x73ebe3u); return; }  /* 0073ebc9 JE 0x73ebe3 */
    c->eip = 0x73ebc9u; recomp_jump(c, 0x73ebcbu); return;
}
__attribute__((noinline)) void fn_0073ebcb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073ebcb MOV ESI,EAX */
    {   /* 0073ebcd ADD EAX,0x4 */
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
    {   /* 0073ebd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ebd1 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x73ebd3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ebd1u; recomp_jump(c, 0x73ebd3u); return;
}
__attribute__((noinline)) void fn_0073ebd3(X86 *RECOMP_CTX c) {
    {   /* 0073ebd3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73ebd5u; recomp_jump(c, 0x73ebe3u); return; }  /* 0073ebd5 JNE 0x73ebe3 */
    c->eip = 0x73ebd5u; recomp_jump(c, 0x73ebd7u); return;
}
__attribute__((noinline)) void fn_0073ebd7(X86 *RECOMP_CTX c) {
    {   /* 0073ebd7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73ebd9u; recomp_jump(c, 0x73ebe3u); return; }  /* 0073ebd9 JE 0x73ebe3 */
    c->eip = 0x73ebd9u; recomp_jump(c, 0x73ebdbu); return;
}
__attribute__((noinline)) void fn_0073ebdb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0073ebdb MOV EAX,dword ptr [ESI] */
    {   /* 0073ebdd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073ebdf MOV ECX,ESI */
    {   /* 0073ebe1 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73ebe3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ebe1u; recomp_jump(c, 0x73ebe3u); return;
}
__attribute__((noinline)) void fn_0073ebe3(X86 *RECOMP_CTX c) {
    {   /* 0073ebe3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0073ebe5 MOV dword ptr [ESP + 0x2c],EDI */
    if (c->eflags_zf) { c->eip = 0x73ebe9u; recomp_jump(c, 0x73ebf1u); return; }  /* 0073ebe9 JE 0x73ebf1 */
    c->eip = 0x73ebe9u; recomp_jump(c, 0x73ebebu); return;
}
__attribute__((noinline)) void fn_0073ebeb(X86 *RECOMP_CTX c) {
    {   /* 0073ebeb ADD EDI,0x4 */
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
    {   /* 0073ebee PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ebef CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x73ebf1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ebefu; recomp_jump(c, 0x73ebf1u); return;
}
__attribute__((noinline)) void fn_0073ebf1(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0073ebf1 MOV dword ptr [ESP + 0x40],0x0 */
    c->r[5] = (c->r[4] + 0x18u);  /* 0073ebf9 LEA EBP,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[1];  /* 0073ebfd LEA ECX,dword ptr [ECX] */
    c->eip = 0x73ebfdu; recomp_jump(c, 0x73ec00u); return;
}
__attribute__((noinline)) void fn_0073ec00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0073ec00 MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0073ec03 MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0073ec06 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073ec08 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x73ec0au; recomp_jump(c, 0x73ec75u); return; }  /* 0073ec0a JBE 0x73ec75 */
    c->eip = 0x73ec0au; recomp_jump(c, 0x73ec0cu); return;
}
__attribute__((noinline)) void fn_0073ec0c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0073ec0c LEA ESP,dword ptr [ESP] */
    c->eip = 0x73ec0cu; recomp_jump(c, 0x73ec10u); return;
}
__attribute__((noinline)) void fn_0073ec10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0073ec10 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x18cu));  /* 0073ec14 MOV EAX,dword ptr [ECX + 0x18c] */
    c->r[1] = rd32((c->r[0] + 0x5cu));  /* 0073ec1a MOV ECX,dword ptr [EAX + 0x5c] */
    c->r[6] = rd32((c->r[0] + 0x60u));  /* 0073ec1d MOV ESI,dword ptr [EAX + 0x60] */
    c->r[7] = rd32((c->r[1] + c->r[6] * 4u));  /* 0073ec20 MOV EDI,dword ptr [ECX + ESI*0x4] */
    c->r[7] = imul2_32_f(c, c->r[7], rd32((c->r[4] + 0x40u)));  /* 0073ec23 IMUL EDI,dword ptr [ESP + 0x40] */
    c->r[6] = rd32((c->r[1] + c->r[2] * 4u));  /* 0073ec28 MOV ESI,dword ptr [ECX + EDX*0x4] */
    c->r[3] = rd32((c->r[0] + 0x50u));  /* 0073ec2b MOV EBX,dword ptr [EAX + 0x50] */
    c->r[0] = c->r[1];  /* 0073ec2e MOV EAX,ECX */
    {   /* 0073ec30 ADD EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    c->r[6] = rd32((c->r[0] + c->r[2] * 4u));  /* 0073ec32 MOV ESI,dword ptr [EAX + EDX*0x4] */
    c->r[1] = (c->r[0] + c->r[2] * 4u);  /* 0073ec35 LEA ECX,dword ptr [EAX + EDX*0x4] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0073ec38 MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32(c->r[5]);  /* 0073ec3b MOV ECX,dword ptr [EBP] */
    {   /* 0073ec3e SUB EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    c->r[6] = rd32((c->r[1] + 0x5cu));  /* 0073ec40 MOV ESI,dword ptr [ECX + 0x5c] */
    c->r[6] = rd32((c->r[6] + c->r[2] * 4u));  /* 0073ec43 MOV ESI,dword ptr [ESI + EDX*0x4] */
    {   /* 0073ec46 ADD EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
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
    c->r[3] = rd32((c->r[1] + 0x50u));  /* 0073ec48 MOV EBX,dword ptr [ECX + 0x50] */
    c->r[1] = rd32((c->r[1] + 0x5cu));  /* 0073ec4b MOV ECX,dword ptr [ECX + 0x5c] */
    {   /* 0073ec4e ADD ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    c->r[3] = (c->r[1] + c->r[2] * 4u);  /* 0073ec50 LEA EBX,dword ptr [ECX + EDX*0x4] */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0073ec53 MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 0073ec56 SUB ECX,dword ptr [EBX] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[3]);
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
    {   /* 0073ec58 CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x73ec5au; recomp_jump(c, 0x73ec6au); return; }  /* 0073ec5a JB 0x73ec6a */
    c->eip = 0x73ec5au; recomp_jump(c, 0x73ec5cu); return;
}
__attribute__((noinline)) void fn_0073ec5c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0073ec5c MOV EAX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0073ec5e SHR ECX,0x2 */
    rep_movsd(c);  /* 0073ec61 MOVSD.REP */
    c->r[1] = c->r[0];  /* 0073ec63 MOV ECX,EAX */
    {   /* 0073ec65 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0073ec68 MOVSB.REP */
    c->eip = 0x73ec68u; recomp_jump(c, 0x73ec6au); return;
}
__attribute__((noinline)) void fn_0073ec6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0073ec6a MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0073ec6d MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0073ec70 INC EDX */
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
    {   /* 0073ec71 CMP EDX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x73ec73u; recomp_jump(c, 0x73ec10u); return; }  /* 0073ec73 JB 0x73ec10 */
    c->eip = 0x73ec73u; recomp_jump(c, 0x73ec75u); return;
}
__attribute__((noinline)) void fn_0073ec75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0073ec75 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 0073ec79 INC EAX */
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
    {   /* 0073ec7a ADD EBP,0x4 */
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
    {   /* 0073ec7d CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0073ec80 MOV dword ptr [ESP + 0x40],EAX */
    if (c->eflags_cf) { c->eip = 0x73ec84u; recomp_jump(c, 0x73ec00u); return; }  /* 0073ec84 JB 0x73ec00 */
    c->eip = 0x73ec84u; recomp_jump(c, 0x73ec8au); return;
}
__attribute__((noinline)) void fn_0073ec8a(X86 *RECOMP_CTX c) {
    {   /* 0073ec8a PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ec8f PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ec91 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0073ec93 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0073ec97 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0xffffffffu));  /* 0073ec98 MOV dword ptr [ESP + 0x48],0xffffffff */
    {   /* 0073eca0 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x73eca5u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x73eca0u; recomp_jump(c, 0x73eca5u); return;
}
__attribute__((noinline)) void fn_0073eca5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0073eca5 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0073eca9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073ecaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073ecab POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0073ecac POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073ecad MOV dword ptr FS:[0x0],ECX */
    {   /* 0073ecb4 ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0073ecb7 RET 0x18 */
}
__attribute__((noinline)) void fn_0073ed40(X86 *RECOMP_CTX c) {
    {   /* 0073ed40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ed42 PUSH 0x9899d3 */
        uint32_t v_ = 0x9899d3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073ed47 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073ed4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073ed4e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073ed55 SUB ESP,0x1c */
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
    {   /* 0073ed58 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 0073ed59 MOV EBX,dword ptr [ESP + 0x30] */
    {   /* 0073ed5d CMP dword ptr [EBX + 0xd8],0xa030006 */
        uint32_t ad_ = (c->r[3] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa030006u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073ed67 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073ed68 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0073ed6a MOV dword ptr [ESP + 0x8],ESI */
    if (!c->eflags_cf) { c->eip = 0x73ed6eu; recomp_jump(c, 0x73ee50u); return; }  /* 0073ed6e JAE 0x73ee50 */
    c->eip = 0x73ed6eu; recomp_jump(c, 0x73ed74u); return;
}
__attribute__((noinline)) void fn_0073ed74(X86 *RECOMP_CTX c) {
    {   /* 0073ed74 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ed75 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ed76 CALL 0x7780e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ed7bu);
        recomp_call(c, 0x7780e0u);
    }
    c->eip = 0x73ed76u; recomp_jump(c, 0x73ed7bu); return;
}
__attribute__((noinline)) void fn_0073ed7b(X86 *RECOMP_CTX c) {
    {   /* 0073ed7b PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ed80 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ed85 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ed87 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0073ed89 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0073ed8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ed8e CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x73ed93u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x73ed8eu; recomp_jump(c, 0x73ed93u); return;
}
__attribute__((noinline)) void fn_0073ed93(X86 *RECOMP_CTX c) {
    {   /* 0073ed93 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[3];  /* 0073ed95 MOV ECX,EBX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 0073ed97 MOV dword ptr [ESP + 0x30],EBP */
    {   /* 0073ed9b CALL 0x70d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73eda0u);
        recomp_call(c, 0x70d9a0u);
    }
    c->eip = 0x73ed9bu; recomp_jump(c, 0x73eda0u); return;
}
__attribute__((noinline)) void fn_0073eda0(X86 *RECOMP_CTX c) {
    {   /* 0073eda0 CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73eda3u; recomp_jump(c, 0x73edf2u); return; }  /* 0073eda3 JNE 0x73edf2 */
    c->eip = 0x73eda3u; recomp_jump(c, 0x73eda5u); return;
}
__attribute__((noinline)) void fn_0073eda5(X86 *RECOMP_CTX c) {
    {   /* 0073eda5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x73eda5u; recomp_jump(c, 0x73eda6u); return;
}
__attribute__((noinline)) void fn_0073eda6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0073eda6 MOV ECX,EBX */
    {   /* 0073eda8 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x73edadu);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x73eda8u; recomp_jump(c, 0x73edadu); return;
}
__attribute__((noinline)) void fn_0073edad(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + c->r[5] * 4u + 0x14u));  /* 0073edad MOV ESI,dword ptr [ESP + EBP*0x4 + 0x14] */
    c->r[7] = c->r[0];  /* 0073edb1 MOV EDI,EAX */
    {   /* 0073edb3 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x73edb5u; recomp_jump(c, 0x73ede7u); return; }  /* 0073edb5 JE 0x73ede7 */
    c->eip = 0x73edb5u; recomp_jump(c, 0x73edb7u); return;
}
__attribute__((noinline)) void fn_0073edb7(X86 *RECOMP_CTX c) {
    {   /* 0073edb7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73edb9u; recomp_jump(c, 0x73edd5u); return; }  /* 0073edb9 JE 0x73edd5 */
    c->eip = 0x73edb9u; recomp_jump(c, 0x73edbbu); return;
}
__attribute__((noinline)) void fn_0073edbb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0073edbb LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0073edbe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073edbf CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73edc5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73edbfu; recomp_jump(c, 0x73edc5u); return;
}
__attribute__((noinline)) void fn_0073edc5(X86 *RECOMP_CTX c) {
    {   /* 0073edc5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73edc7u; recomp_jump(c, 0x73edd5u); return; }  /* 0073edc7 JNE 0x73edd5 */
    c->eip = 0x73edc7u; recomp_jump(c, 0x73edc9u); return;
}
__attribute__((noinline)) void fn_0073edc9(X86 *RECOMP_CTX c) {
    {   /* 0073edc9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73edcbu; recomp_jump(c, 0x73edd5u); return; }  /* 0073edcb JE 0x73edd5 */
    c->eip = 0x73edcbu; recomp_jump(c, 0x73edcdu); return;
}
__attribute__((noinline)) void fn_0073edcd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073edcd MOV EDX,dword ptr [ESI] */
    {   /* 0073edcf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073edd1 MOV ECX,ESI */
    {   /* 0073edd3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73edd5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73edd3u; recomp_jump(c, 0x73edd5u); return;
}
__attribute__((noinline)) void fn_0073edd5(X86 *RECOMP_CTX c) {
    {   /* 0073edd5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + c->r[5] * 4u + 0x14u), (uint32_t)(c->r[7]));  /* 0073edd7 MOV dword ptr [ESP + EBP*0x4 + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x73eddbu; recomp_jump(c, 0x73ede7u); return; }  /* 0073eddb JE 0x73ede7 */
    c->eip = 0x73eddbu; recomp_jump(c, 0x73edddu); return;
}
__attribute__((noinline)) void fn_0073eddd(X86 *RECOMP_CTX c) {
    {   /* 0073eddd ADD EDI,0x4 */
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
    {   /* 0073ede0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ede1 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x73ede7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ede1u; recomp_jump(c, 0x73ede7u); return;
}
__attribute__((noinline)) void fn_0073ede7(X86 *RECOMP_CTX c) {
    {   /* 0073ede7 INC EBP */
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
    {   /* 0073ede8 CMP EBP,0x6 */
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
    if (c->eflags_cf) { c->eip = 0x73edebu; recomp_jump(c, 0x73eda6u); return; }  /* 0073edeb JB 0x73eda6 */
    c->eip = 0x73edebu; recomp_jump(c, 0x73ededu); return;
}
__attribute__((noinline)) void fn_0073eded(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0073eded MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0073edf1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x73edf1u; recomp_jump(c, 0x73edf2u); return;
}
__attribute__((noinline)) void fn_0073edf2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18cu));  /* 0073edf2 MOV EAX,dword ptr [ESI + 0x18c] */
    {   /* 0073edf8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073edfa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x73edfbu; recomp_jump(c, 0x73ee22u); return; }  /* 0073edfb JNE 0x73ee22 */
    c->eip = 0x73edfbu; recomp_jump(c, 0x73edfdu); return;
}
__attribute__((noinline)) void fn_0073edfd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0073edfd MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0073ee01 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0073ee05 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0073ee09 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0073ee0a MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0073ee0e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0073ee0f MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0073ee13 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0073ee14 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0073ee18 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ee19 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ee1a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073ee1b MOV ECX,ESI */
    {   /* 0073ee1d CALL 0x73e9e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ee22u);
        recomp_call(c, 0x73e9e0u);
    }
    c->eip = 0x73ee1du; recomp_jump(c, 0x73ee22u); return;
}
__attribute__((noinline)) void fn_0073ee22(X86 *RECOMP_CTX c) {
    {   /* 0073ee22 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ee27 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ee29 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0073ee2b LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0073ee2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(0xffffffffu));  /* 0073ee30 MOV dword ptr [ESP + 0x3c],0xffffffff */
    {   /* 0073ee38 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x73ee3du);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x73ee38u; recomp_jump(c, 0x73ee3du); return;
}
__attribute__((noinline)) void fn_0073ee3d(X86 *RECOMP_CTX c) {
    {   /* 0073ee3d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073ee3e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0073ee3f MOV ECX,dword ptr [ESP + 0x1c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073ee43 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073ee4a ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073ee4d RET 0x4 */
}
__attribute__((noinline)) void fn_0073ee50(X86 *RECOMP_CTX c) {
    {   /* 0073ee50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ee51 CALL 0x6f3ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ee56u);
        recomp_call(c, 0x6f3ba0u);
    }
    c->eip = 0x73ee51u; recomp_jump(c, 0x73ee56u); return;
}
__attribute__((noinline)) void fn_0073ee56(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0073ee56 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0073ee5a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073ee5b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073ee5c MOV dword ptr FS:[0x0],ECX */
    {   /* 0073ee63 ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073ee66 RET 0x4 */
}
__attribute__((noinline)) void fn_0073ee70(X86 *RECOMP_CTX c) {
    {   /* 0073ee70 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ee72 PUSH 0x9899ab */
        uint32_t v_ = 0x9899abu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073ee77 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073ee7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073ee7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073ee85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ee86 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ee87 PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ee8c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ee91u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73ee8cu; recomp_jump(c, 0x73ee91u); return;
}
__attribute__((noinline)) void fn_0073ee91(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073ee91 MOV ESI,EAX */
    {   /* 0073ee93 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0073ee96 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 0073ee9a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0073ee9c MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x73eea4u; recomp_jump(c, 0x73eebfu); return; }  /* 0073eea4 JE 0x73eebf */
    c->eip = 0x73eea4u; recomp_jump(c, 0x73eea6u); return;
}
__attribute__((noinline)) void fn_0073eea6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073eea6 MOV ECX,ESI */
    {   /* 0073eea8 CALL 0x6f3680 */
        c->r[4] -= 4; wr32(c->r[4], 0x73eeadu);
        recomp_call(c, 0x6f3680u);
    }
    c->eip = 0x73eea8u; recomp_jump(c, 0x73eeadu); return;
}
__attribute__((noinline)) void fn_0073eead(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3f1d8u));  /* 0073eead MOV dword ptr [ESI],0xa3f1d8 */
    wr32((c->r[6] + 0x200u), (uint32_t)(0x0u));  /* 0073eeb3 MOV dword ptr [ESI + 0x200],0x0 */
    c->eip = 0x73eebdu; recomp_jump(c, 0x73eec1u); return;  /* 0073eebd JMP 0x73eec1 */
}
__attribute__((noinline)) void fn_0073eebf(X86 *RECOMP_CTX c) {
    {   /* 0073eebf XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73eebfu; recomp_jump(c, 0x73eec1u); return;
}
__attribute__((noinline)) void fn_0073eec1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0073eec1 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32(c->r[1]);  /* 0073eec5 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x100u);  /* 0073eec7 LEA EAX,dword ptr [ESI + 0x100] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0073eecd MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0073eecf MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0073eed2 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0073eed5 MOV ECX,dword ptr [ECX + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0073eed8 MOV EDX,dword ptr [ESP + 0x2c] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0073eedc MOV dword ptr [EAX + 0x8],ECX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0073eedf MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0073eee3 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0073eee7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0073eee8 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0073eeec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0073eeed MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0073eef1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0073eef2 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0073eef6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eef7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073eef8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073eef9 MOV ECX,ESI */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0073eefb MOV dword ptr [ESP + 0x28],0xffffffff */
    {   /* 0073ef03 CALL 0x73e9e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ef08u);
        recomp_call(c, 0x73e9e0u);
    }
    c->eip = 0x73ef03u; recomp_jump(c, 0x73ef08u); return;
}
__attribute__((noinline)) void fn_0073ef08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x200u));  /* 0073ef08 MOV EAX,dword ptr [ESI + 0x200] */
    {   /* 0073ef0e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73ef10u; recomp_jump(c, 0x73ef1cu); return; }  /* 0073ef10 JE 0x73ef1c */
    c->eip = 0x73ef10u; recomp_jump(c, 0x73ef12u); return;
}
__attribute__((noinline)) void fn_0073ef12(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x200u), (uint32_t)(0x0u));  /* 0073ef12 MOV dword ptr [ESI + 0x200],0x0 */
    c->eip = 0x73ef12u; recomp_jump(c, 0x73ef1cu); return;
}
__attribute__((noinline)) void fn_0073ef1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0073ef1c MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0073ef20 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73ef22u; recomp_jump(c, 0x73ef4bu); return; }  /* 0073ef22 JE 0x73ef4b */
    c->eip = 0x73ef22u; recomp_jump(c, 0x73ef24u); return;
}
__attribute__((noinline)) void fn_0073ef24(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0073ef24 MOV EDX,dword ptr [ECX] */
    {   /* 0073ef26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ef27 CALL dword ptr [EDX + 0x10c] */
        uint32_t t_ = rd32((c->r[2] + 0x10cu));
        c->r[4] -= 4; wr32(c->r[4], 0x73ef2du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ef27u; recomp_jump(c, 0x73ef2du); return;
}
__attribute__((noinline)) void fn_0073ef2d(X86 *RECOMP_CTX c) {
    {   /* 0073ef2d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73ef2fu; recomp_jump(c, 0x73ef4bu); return; }  /* 0073ef2f JNE 0x73ef4b */
    c->eip = 0x73ef2fu; recomp_jump(c, 0x73ef31u); return;
}
__attribute__((noinline)) void fn_0073ef31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0073ef31 MOV EAX,dword ptr [ESI] */
    {   /* 0073ef33 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073ef35 MOV ECX,ESI */
    {   /* 0073ef37 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73ef39u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ef37u; recomp_jump(c, 0x73ef39u); return;
}
__attribute__((noinline)) void fn_0073ef39(X86 *RECOMP_CTX c) {
    {   /* 0073ef39 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073ef3b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0073ef3c MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073ef40 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073ef47 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073ef4a RET */
}
__attribute__((noinline)) void fn_0073ef4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0073ef4b MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0073ef4f MOV EAX,ESI */
    {   /* 0073ef51 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073ef52 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073ef59 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073ef5c RET */
}
__attribute__((noinline)) void fn_0073ef60(X86 *RECOMP_CTX c) {
    {   /* 0073ef60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073ef61 MOV ESI,ECX */
    {   /* 0073ef63 CALL 0x73e960 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ef68u);
        recomp_call(c, 0x73e960u);
    }
    c->eip = 0x73ef63u; recomp_jump(c, 0x73ef68u); return;
}
__attribute__((noinline)) void fn_0073ef68(X86 *RECOMP_CTX c) {
    {   /* 0073ef68 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73ef6du; recomp_jump(c, 0x73ef78u); return; }  /* 0073ef6d JE 0x73ef78 */
    c->eip = 0x73ef6du; recomp_jump(c, 0x73ef6fu); return;
}
__attribute__((noinline)) void fn_0073ef6f(X86 *RECOMP_CTX c) {
    {   /* 0073ef6f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ef70 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ef75u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73ef70u; recomp_jump(c, 0x73ef75u); return;
}
__attribute__((noinline)) void fn_0073ef75(X86 *RECOMP_CTX c) {
    {   /* 0073ef75 ADD ESP,0x4 */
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
    c->eip = 0x73ef75u; recomp_jump(c, 0x73ef78u); return;
}
__attribute__((noinline)) void fn_0073ef78(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0073ef78 MOV EAX,ESI */
    {   /* 0073ef7a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073ef7b RET 0x4 */
}
__attribute__((noinline)) void fn_0073ef80(X86 *RECOMP_CTX c) {
    {   /* 0073ef80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ef82 PUSH 0x9899f6 */
        uint32_t v_ = 0x9899f6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073ef87 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073ef8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073ef8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073ef95 SUB ESP,0x144 */
        uint32_t a_ = c->r[4], b_ = 0x144u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073ef9b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ef9c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ef9d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ef9e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ef9f PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073efa4 PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073efa9 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073efab PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0073efad LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0073efb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 0073efb2 MOV dword ptr [ESP + 0x28],ECX */
    {   /* 0073efb6 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x73efbbu);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x73efb6u; recomp_jump(c, 0x73efbbu); return;
}
__attribute__((noinline)) void fn_0073efbb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x164u));  /* 0073efbb MOV ECX,dword ptr [ESP + 0x164] */
    c->r[2] = rd32((c->r[4] + 0x168u));  /* 0073efc2 MOV EDX,dword ptr [ESP + 0x168] */
    c->r[0] = rd32((c->r[4] + 0x16cu));  /* 0073efc9 MOV EAX,dword ptr [ESP + 0x16c] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0073efd0 MOV dword ptr [ESP + 0x38],ECX */
    c->r[1] = rd32((c->r[4] + 0x170u));  /* 0073efd4 MOV ECX,dword ptr [ESP + 0x170] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 0073efdb MOV dword ptr [ESP + 0x3c],EDX */
    c->r[2] = rd32((c->r[4] + 0x174u));  /* 0073efdf MOV EDX,dword ptr [ESP + 0x174] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0073efe6 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[4] + 0x178u));  /* 0073efea MOV EAX,dword ptr [ESP + 0x178] */
    {   /* 0073eff1 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x15cu), (uint32_t)(c->r[6]));  /* 0073eff3 MOV dword ptr [ESP + 0x15c],ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[1]));  /* 0073effa MOV dword ptr [ESP + 0x44],ECX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[2]));  /* 0073effe MOV dword ptr [ESP + 0x48],EDX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 0073f002 MOV dword ptr [ESP + 0x4c],EAX */
    {   /* 0073f006 CALL 0x739110 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f00bu);
        recomp_call(c, 0x739110u);
    }
    c->eip = 0x73f006u; recomp_jump(c, 0x73f00bu); return;
}
__attribute__((noinline)) void fn_0073f00b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x17cu));  /* 0073f00b MOV EDI,dword ptr [ESP + 0x17c] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0073f012 MOV dword ptr [ESP + 0x34],EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0073f016 MOV dword ptr [ESP + 0x10],ESI */
    c->r[3] = c->r[3];  /* 0073f01a LEA EBX,dword ptr [EBX] */
    c->eip = 0x73f01au; recomp_jump(c, 0x73f020u); return;
}
__attribute__((noinline)) void fn_0073f020(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0073f020 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[3] = rd32((c->r[4] + c->r[1] + 0x38u));  /* 0073f024 MOV EBX,dword ptr [ESP + ECX*0x1 + 0x38] */
    c->r[0] = c->r[3];  /* 0073f028 MOV EAX,EBX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0073f02a LEA EDX,dword ptr [EAX + 0x1] */
    c->r[1] = c->r[1];  /* 0073f02d LEA ECX,dword ptr [ECX] */
    c->eip = 0x73f02du; recomp_jump(c, 0x73f030u); return;
}
__attribute__((noinline)) void fn_0073f030(X86 *RECOMP_CTX c) {
L_0073f030: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0073f030 MOV CL,byte ptr [EAX] */
    {   /* 0073f032 INC EAX */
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
    {   /* 0073f033 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0073f030u); }  /* 0073f035 JNE 0x73f030 */
    c->eip = 0x73f035u; recomp_jump(c, 0x73f037u); return;
}
__attribute__((noinline)) void fn_0073f037(X86 *RECOMP_CTX c) {
    {   /* 0073f037 SUB EAX,EDX */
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
    c->r[6] = (c->r[0] + 0x1u);  /* 0073f039 LEA ESI,dword ptr [EAX + 0x1] */
    {   /* 0073f03c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f03d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f042u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73f03du; recomp_jump(c, 0x73f042u); return;
}
__attribute__((noinline)) void fn_0073f042(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0073f042 MOV EBP,EAX */
    c->r[0] = c->r[3];  /* 0073f044 MOV EAX,EBX */
    {   /* 0073f046 ADD ESP,0x4 */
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
    c->r[2] = (c->r[0] + 0x1u);  /* 0073f049 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0073f04c LEA ESP,dword ptr [ESP] */
    c->eip = 0x73f04cu; recomp_jump(c, 0x73f050u); return;
}
__attribute__((noinline)) void fn_0073f050(X86 *RECOMP_CTX c) {
L_0073f050: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0073f050 MOV CL,byte ptr [EAX] */
    {   /* 0073f052 INC EAX */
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
    {   /* 0073f053 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0073f050u); }  /* 0073f055 JNE 0x73f050 */
    c->eip = 0x73f055u; recomp_jump(c, 0x73f057u); return;
}
__attribute__((noinline)) void fn_0073f057(X86 *RECOMP_CTX c) {
    {   /* 0073f057 SUB EAX,EDX */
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
    {   /* 0073f059 CMP ESI,EAX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x73f05bu; recomp_jump(c, 0x73f061u); return; }  /* 0073f05b JA 0x73f061 */
    c->eip = 0x73f05bu; recomp_jump(c, 0x73f05du); return;
}
__attribute__((noinline)) void fn_0073f05d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0073f05d MOV EAX,ESI */
    c->eip = 0x73f05fu; recomp_jump(c, 0x73f062u); return;  /* 0073f05f JMP 0x73f062 */
}
__attribute__((noinline)) void fn_0073f061(X86 *RECOMP_CTX c) {
    {   /* 0073f061 INC EAX */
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
    c->eip = 0x73f061u; recomp_jump(c, 0x73f062u); return;
}
__attribute__((noinline)) void fn_0073f062(X86 *RECOMP_CTX c) {
    {   /* 0073f062 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f063 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f064 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f065 CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f06au);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x73f065u; recomp_jump(c, 0x73f06au); return;
}
__attribute__((noinline)) void fn_0073f06a(X86 *RECOMP_CTX c) {
    {   /* 0073f06a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[0] + c->r[6] + 0xffffffffu), (uint8_t)(0x0u));  /* 0073f06b MOV byte ptr [EAX + ESI*0x1 + -0x1],0x0 */
    {   /* 0073f070 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f075u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x73f070u; recomp_jump(c, 0x73f075u); return;
}
__attribute__((noinline)) void fn_0073f075(X86 *RECOMP_CTX c) {
    {   /* 0073f075 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f076 CALL 0x738f10 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f07bu);
        recomp_call(c, 0x738f10u);
    }
    c->eip = 0x73f076u; recomp_jump(c, 0x73f07bu); return;
}
__attribute__((noinline)) void fn_0073f07b(X86 *RECOMP_CTX c) {
    {   /* 0073f07b ADD ESP,0x14 */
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
    {   /* 0073f07e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073f07f MOV ECX,EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0073f081 MOV dword ptr [ESP + 0x34],EAX */
    {   /* 0073f085 CALL 0x6f8280 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f08au);
        recomp_call(c, 0x6f8280u);
    }
    c->eip = 0x73f085u; recomp_jump(c, 0x73f08au); return;
}
__attribute__((noinline)) void fn_0073f08a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0073f08a MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0073f08c MOV ECX,EDI */
    {   /* 0073f08e CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f091u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f08eu; recomp_jump(c, 0x73f091u); return;
}
__attribute__((noinline)) void fn_0073f091(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0073f091 MOV EAX,dword ptr [EDI] */
    {   /* 0073f093 PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0073f098 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 0073f09c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073f09d MOV ECX,EDI */
    {   /* 0073f09f CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f0a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f09fu; recomp_jump(c, 0x73f0a2u); return;
}
__attribute__((noinline)) void fn_0073f0a2(X86 *RECOMP_CTX c) {
    {   /* 0073f0a2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f0a4u; recomp_jump(c, 0x73f13fu); return; }  /* 0073f0a4 JE 0x73f13f */
    c->eip = 0x73f0a4u; recomp_jump(c, 0x73f0aau); return;
}
__attribute__((noinline)) void fn_0073f0aa(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0073f0aa LEA EBX,dword ptr [EBX] */
    c->eip = 0x73f0aau; recomp_jump(c, 0x73f0b0u); return;
}
__attribute__((noinline)) void fn_0073f0b0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x50u);  /* 0073f0b0 LEA EDX,dword ptr [ESP + 0x50] */
    {   /* 0073f0b4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f0b6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f0b7 CALL 0x70c010 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f0bcu);
        recomp_call(c, 0x70c010u);
    }
    c->eip = 0x73f0b7u; recomp_jump(c, 0x73f0bcu); return;
}
__attribute__((noinline)) void fn_0073f0bc(X86 *RECOMP_CTX c) {
    {   /* 0073f0bc ADD ESP,0x8 */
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
    {   /* 0073f0bf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73f0c1u; recomp_jump(c, 0x73f0dau); return; }  /* 0073f0c1 JNE 0x73f0da */
    c->eip = 0x73f0c1u; recomp_jump(c, 0x73f0c3u); return;
}
__attribute__((noinline)) void fn_0073f0c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0073f0c3 MOV EAX,dword ptr [EDI] */
    {   /* 0073f0c5 PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0073f0ca LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 0073f0ce PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073f0cf MOV ECX,EDI */
    {   /* 0073f0d1 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f0d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f0d1u; recomp_jump(c, 0x73f0d4u); return;
}
__attribute__((noinline)) void fn_0073f0d4(X86 *RECOMP_CTX c) {
    {   /* 0073f0d4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73f0d6u; recomp_jump(c, 0x73f0b0u); return; }  /* 0073f0d6 JNE 0x73f0b0 */
    c->eip = 0x73f0d6u; recomp_jump(c, 0x73f0d8u); return;
}
__attribute__((noinline)) void fn_0073f0d8(X86 *RECOMP_CTX c) {
    c->eip = 0x73f0d8u; recomp_jump(c, 0x73f13fu); return;  /* 0073f0d8 JMP 0x73f13f */
}
__attribute__((noinline)) void fn_0073f0da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0073f0da MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32(c->r[1]);  /* 0073f0de MOV EDX,dword ptr [ECX] */
    {   /* 0073f0e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x54u);  /* 0073f0e2 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 0073f0e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f0e7 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f0eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f0e7u; recomp_jump(c, 0x73f0eau); return;
}
__attribute__((noinline)) void fn_0073f0ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0073f0ea MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + c->r[1] + 0x18u));  /* 0073f0ee MOV ESI,dword ptr [ESP + ECX*0x1 + 0x18] */
    c->r[3] = c->r[0];  /* 0073f0f2 MOV EBX,EAX */
    {   /* 0073f0f4 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x73f0f6u; recomp_jump(c, 0x73f12cu); return; }  /* 0073f0f6 JE 0x73f12c */
    c->eip = 0x73f0f6u; recomp_jump(c, 0x73f0f8u); return;
}
__attribute__((noinline)) void fn_0073f0f8(X86 *RECOMP_CTX c) {
    {   /* 0073f0f8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f0fau; recomp_jump(c, 0x73f116u); return; }  /* 0073f0fa JE 0x73f116 */
    c->eip = 0x73f0fau; recomp_jump(c, 0x73f0fcu); return;
}
__attribute__((noinline)) void fn_0073f0fc(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0073f0fc LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0073f0ff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f100 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73f106u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f100u; recomp_jump(c, 0x73f106u); return;
}
__attribute__((noinline)) void fn_0073f106(X86 *RECOMP_CTX c) {
    {   /* 0073f106 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73f108u; recomp_jump(c, 0x73f116u); return; }  /* 0073f108 JNE 0x73f116 */
    c->eip = 0x73f108u; recomp_jump(c, 0x73f10au); return;
}
__attribute__((noinline)) void fn_0073f10a(X86 *RECOMP_CTX c) {
    {   /* 0073f10a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f10cu; recomp_jump(c, 0x73f116u); return; }  /* 0073f10c JE 0x73f116 */
    c->eip = 0x73f10cu; recomp_jump(c, 0x73f10eu); return;
}
__attribute__((noinline)) void fn_0073f10e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0073f10e MOV EAX,dword ptr [ESI] */
    {   /* 0073f110 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f112 MOV ECX,ESI */
    {   /* 0073f114 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73f116u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f114u; recomp_jump(c, 0x73f116u); return;
}
__attribute__((noinline)) void fn_0073f116(X86 *RECOMP_CTX c) {
    {   /* 0073f116 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0073f118 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + c->r[1] + 0x18u), (uint32_t)(c->r[3]));  /* 0073f11c MOV dword ptr [ESP + ECX*0x1 + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x73f120u; recomp_jump(c, 0x73f12cu); return; }  /* 0073f120 JE 0x73f12c */
    c->eip = 0x73f120u; recomp_jump(c, 0x73f122u); return;
}
__attribute__((noinline)) void fn_0073f122(X86 *RECOMP_CTX c) {
    {   /* 0073f122 ADD EBX,0x4 */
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
    {   /* 0073f125 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f126 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x73f12cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f126u; recomp_jump(c, 0x73f12cu); return;
}
__attribute__((noinline)) void fn_0073f12c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0073f12c MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 0073f130 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f131 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f136u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73f131u; recomp_jump(c, 0x73f136u); return;
}
__attribute__((noinline)) void fn_0073f136(X86 *RECOMP_CTX c) {
    {   /* 0073f136 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f137 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f13cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73f137u; recomp_jump(c, 0x73f13cu); return;
}
__attribute__((noinline)) void fn_0073f13c(X86 *RECOMP_CTX c) {
    {   /* 0073f13c ADD ESP,0x8 */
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
    c->eip = 0x73f13cu; recomp_jump(c, 0x73f13fu); return;
}
__attribute__((noinline)) void fn_0073f13f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0073f13f MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + c->r[0] + 0x18u));  /* 0073f143 MOV ECX,dword ptr [ESP + EAX*0x1 + 0x18] */
    {   /* 0073f147 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f149u; recomp_jump(c, 0x73f1bbu); return; }  /* 0073f149 JE 0x73f1bb */
    c->eip = 0x73f149u; recomp_jump(c, 0x73f14bu); return;
}
__attribute__((noinline)) void fn_0073f14b(X86 *RECOMP_CTX c) {
    {   /* 0073f14b ADD EAX,0x4 */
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
    {   /* 0073f14e CMP EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0073f151 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x73f155u; recomp_jump(c, 0x73f020u); return; }  /* 0073f155 JB 0x73f020 */
    c->eip = 0x73f155u; recomp_jump(c, 0x73f15bu); return;
}
__attribute__((noinline)) void fn_0073f15b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0073f15b MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0073f15f MOV EDX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0073f163 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0073f167 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0073f168 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0073f16c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0073f16d MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0073f171 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0073f172 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0073f176 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0073f177 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0073f17b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f17c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f17d CALL 0x73e9e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f182u);
        recomp_call(c, 0x73e9e0u);
    }
    c->eip = 0x73f17du; recomp_jump(c, 0x73f182u); return;
}
__attribute__((noinline)) void fn_0073f182(X86 *RECOMP_CTX c) {
    {   /* 0073f182 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f187 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f189 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0073f18b LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0073f18f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x73f18fu; recomp_jump(c, 0x73f190u); return;
}
__attribute__((noinline)) void fn_0073f190(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x16cu), (uint32_t)(0xffffffffu));  /* 0073f190 MOV dword ptr [ESP + 0x16c],0xffffffff */
    {   /* 0073f19b CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x73f1a0u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x73f19bu; recomp_jump(c, 0x73f1a0u); return;
}
__attribute__((noinline)) void fn_0073f1a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x154u));  /* 0073f1a0 MOV ECX,dword ptr [ESP + 0x154] */
    {   /* 0073f1a7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f1a8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073f1a9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0073f1aa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073f1ab MOV dword ptr FS:[0x0],ECX */
    {   /* 0073f1b2 ADD ESP,0x150 */
        uint32_t a_ = c->r[4], b_ = 0x150u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0073f1b8 RET 0x1c */
}
__attribute__((noinline)) void fn_0073f1bb(X86 *RECOMP_CTX c) {
    {   /* 0073f1bb PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f1c0 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f1c2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0073f1c4 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0073f1c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x73f1c9u; recomp_jump(c, 0x73f190u); return;  /* 0073f1c9 JMP 0x73f190 */
}
__attribute__((noinline)) void fn_0073f1d0(X86 *RECOMP_CTX c) {
    {   /* 0073f1d0 SUB ESP,0x24 */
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
    {   /* 0073f1d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 0073f1d4 MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 0073f1d8 CMP dword ptr [ESI + 0xd8],0xa030006 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa030006u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073f1e2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0073f1e3 MOV EDI,ECX */
    if (!c->eflags_cf) { c->eip = 0x73f1e5u; recomp_jump(c, 0x73f387u); return; }  /* 0073f1e5 JAE 0x73f387 */
    c->eip = 0x73f1e5u; recomp_jump(c, 0x73f1ebu); return;
}
__attribute__((noinline)) void fn_0073f1eb(X86 *RECOMP_CTX c) {
    {   /* 0073f1eb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f1ec PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f1ed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f1ee CALL 0x7780d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f1f3u);
        recomp_call(c, 0x7780d0u);
    }
    c->eip = 0x73f1eeu; recomp_jump(c, 0x73f1f3u); return;
}
__attribute__((noinline)) void fn_0073f1f3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0073f1f3 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0073f1f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f1f7 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x73f1fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f1f7u; recomp_jump(c, 0x73f1fdu); return;
}
__attribute__((noinline)) void fn_0073f1fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0073f1fd MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0073f203 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0073f205 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0073f209 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f20a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x44u);  /* 0073f20c LEA EDX,dword ptr [ESP + 0x44] */
    {   /* 0073f210 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f211 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x4cu), (uint8_t)(0x0u));  /* 0073f212 MOV byte ptr [ESP + 0x4c],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 0073f217 MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 0073f21f CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f222u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f21fu; recomp_jump(c, 0x73f222u); return;
}
__attribute__((noinline)) void fn_0073f222(X86 *RECOMP_CTX c) {
    {   /* 0073f222 ADD ESP,0x14 */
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
    {   /* 0073f225 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0073f227 MOV dword ptr [ESP + 0x1c],EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0073f22b MOV dword ptr [ESP + 0x20],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0073f22f MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0073f233 MOV dword ptr [ESP + 0x28],EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0073f237 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0073f23b MOV dword ptr [ESP + 0x30],EAX */
    c->r[3] = (c->r[4] + 0x1cu);  /* 0073f23f LEA EBX,dword ptr [ESP + 0x1c] */
    c->r[5] = 0x6u;  /* 0073f243 MOV EBP,0x6 */
    c->eip = 0x73f243u; recomp_jump(c, 0x73f248u); return;
}
__attribute__((noinline)) void fn_0073f248(X86 *RECOMP_CTX c) {
    {   /* 0073f248 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f249 MOV ECX,ESI */
    {   /* 0073f24b CALL 0x70ef60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f250u);
        recomp_call(c, 0x70ef60u);
    }
    c->eip = 0x73f24bu; recomp_jump(c, 0x73f250u); return;
}
__attribute__((noinline)) void fn_0073f250(X86 *RECOMP_CTX c) {
    {   /* 0073f250 ADD EBX,0x4 */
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
    {   /* 0073f253 DEC EBP */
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
    if (!c->eflags_zf) { c->eip = 0x73f254u; recomp_jump(c, 0x73f248u); return; }  /* 0073f254 JNE 0x73f248 */
    c->eip = 0x73f254u; recomp_jump(c, 0x73f256u); return;
}
__attribute__((noinline)) void fn_0073f256(X86 *RECOMP_CTX c) {
    {   /* 0073f256 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f258 MOV ECX,ESI */
    {   /* 0073f25a CALL 0x70e580 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f25fu);
        recomp_call(c, 0x70e580u);
    }
    c->eip = 0x73f25au; recomp_jump(c, 0x73f25fu); return;
}
__attribute__((noinline)) void fn_0073f25f(X86 *RECOMP_CTX c) {
    c->r[3] = 0x6u;  /* 0073f25f MOV EBX,0x6 */
    c->eip = 0x73f25fu; recomp_jump(c, 0x73f264u); return;
}
__attribute__((noinline)) void fn_0073f264(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073f264 MOV ECX,ESI */
    {   /* 0073f266 CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f26bu);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x73f266u; recomp_jump(c, 0x73f26bu); return;
}
__attribute__((noinline)) void fn_0073f26b(X86 *RECOMP_CTX c) {
    {   /* 0073f26b DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x73f26cu; recomp_jump(c, 0x73f264u); return; }  /* 0073f26c JNE 0x73f264 */
    c->eip = 0x73f26cu; recomp_jump(c, 0x73f26eu); return;
}
__attribute__((noinline)) void fn_0073f26e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 0073f26e MOV AL,byte ptr [ESP + 0x38] */
    {   /* 0073f272 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f274u; recomp_jump(c, 0x73f2a2u); return; }  /* 0073f274 JE 0x73f2a2 */
    c->eip = 0x73f274u; recomp_jump(c, 0x73f276u); return;
}
__attribute__((noinline)) void fn_0073f276(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1e8u));  /* 0073f276 MOV ECX,dword ptr [ESI + 0x1e8] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0073f27c MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0073f280 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0073f284 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0073f285 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0073f289 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0073f28a MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0073f28e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0073f28f MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0073f293 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0073f294 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0073f298 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f299 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f29a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073f29b MOV ECX,EDI */
    {   /* 0073f29d CALL 0x73ef80 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f2a2u);
        recomp_call(c, 0x73ef80u);
    }
    c->eip = 0x73f29du; recomp_jump(c, 0x73f2a2u); return;
}
__attribute__((noinline)) void fn_0073f2a2(X86 *RECOMP_CTX c) {
    {   /* 0073f2a2 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73f2a2u; recomp_jump(c, 0x73f2a4u); return;
}
__attribute__((noinline)) void fn_0073f2a4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + c->r[3] * 4u + 0x1cu));  /* 0073f2a4 MOV EDX,dword ptr [ESP + EBX*0x4 + 0x1c] */
    {   /* 0073f2a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f2a9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f2aeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73f2a9u; recomp_jump(c, 0x73f2aeu); return;
}
__attribute__((noinline)) void fn_0073f2ae(X86 *RECOMP_CTX c) {
    {   /* 0073f2ae ADD ESP,0x4 */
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
    {   /* 0073f2b1 INC EBX */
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
    {   /* 0073f2b2 CMP EBX,0x6 */
        uint32_t a_ = c->r[3], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x73f2b5u; recomp_jump(c, 0x73f2a4u); return; }  /* 0073f2b5 JB 0x73f2a4 */
    c->eip = 0x73f2b5u; recomp_jump(c, 0x73f2b7u); return;
}
__attribute__((noinline)) void fn_0073f2b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0073f2b7 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0073f2bd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0073f2bf LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0073f2c3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x4u;  /* 0073f2c4 MOV EBX,0x4 */
    {   /* 0073f2c9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0073f2ca LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0073f2ce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f2cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0073f2d0 MOV dword ptr [ESP + 0x28],EBX */
    {   /* 0073f2d4 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f2d7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f2d4u; recomp_jump(c, 0x73f2d7u); return;
}
__attribute__((noinline)) void fn_0073f2d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0073f2d7 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0073f2db PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 0073f2dd LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0073f2e1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f2e2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x34u);  /* 0073f2e3 LEA EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[7] + 0x100u), (uint32_t)(c->r[0]));  /* 0073f2e7 MOV dword ptr [EDI + 0x100],EAX */
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0073f2ed MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0073f2f3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f2f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 0073f2f5 MOV dword ptr [ESP + 0x40],EBX */
    {   /* 0073f2f9 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f2fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f2f9u; recomp_jump(c, 0x73f2fcu); return;
}
__attribute__((noinline)) void fn_0073f2fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0073f2fc MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 0073f300 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0073f302 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0073f306 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f307 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x48u);  /* 0073f308 LEA EDX,dword ptr [ESP + 0x48] */
    wr32((c->r[7] + 0x108u), (uint32_t)(c->r[0]));  /* 0073f30c MOV dword ptr [EDI + 0x108],EAX */
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0073f312 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0073f318 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f319 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[3]));  /* 0073f31a MOV dword ptr [ESP + 0x54],EBX */
    {   /* 0073f31e CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f321u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f31eu; recomp_jump(c, 0x73f321u); return;
}
__attribute__((noinline)) void fn_0073f321(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 0073f321 MOV EAX,dword ptr [ESP + 0x50] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x190u))) & 0xffu);  /* 0073f325 MOV CL,byte ptr [EDI + 0x190] */
    {   /* 0073f32b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x58u);  /* 0073f32d LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 0073f331 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x104u), (uint32_t)(c->r[0]));  /* 0073f332 MOV dword ptr [EDI + 0x104],EAX */
    c->r[6] = rd32((c->r[6] + 0x21cu));  /* 0073f338 MOV ESI,dword ptr [ESI + 0x21c] */
    {   /* 0073f33e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x5bu);  /* 0073f340 LEA EAX,dword ptr [ESP + 0x5b] */
    {   /* 0073f344 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f345 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x63u), (uint8_t)((uint8_t)c->r[1]));  /* 0073f346 MOV byte ptr [ESP + 0x63],CL */
    wr32((c->r[4] + 0x68u), (uint32_t)(0x1u));  /* 0073f34a MOV dword ptr [ESP + 0x68],0x1 */
    {   /* 0073f352 CALL dword ptr [ESI + 0x4] */
        uint32_t t_ = rd32((c->r[6] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f355u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f352u; recomp_jump(c, 0x73f355u); return;
}
__attribute__((noinline)) void fn_0073f355(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x63u))) & 0xffu);  /* 0073f355 MOV BL,byte ptr [ESP + 0x63] */
    {   /* 0073f359 ADD ESP,0x50 */
        uint32_t a_ = c->r[4], b_ = 0x50u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073f35c TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[7] + 0x4u);  /* 0073f35e LEA EAX,dword ptr [EDI + 0x4] */
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0073f361 SETNE CL */
    {   /* 0073f364 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[7] + 0x190u), (uint8_t)((uint8_t)c->r[1]));  /* 0073f365 MOV byte ptr [EDI + 0x190],CL */
    {   /* 0073f36b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x73f371u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f36bu; recomp_jump(c, 0x73f371u); return;
}
__attribute__((noinline)) void fn_0073f371(X86 *RECOMP_CTX c) {
    {   /* 0073f371 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073f373 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0073f374 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x73f375u; recomp_jump(c, 0x73f38du); return; }  /* 0073f375 JNE 0x73f38d */
    c->eip = 0x73f375u; recomp_jump(c, 0x73f377u); return;
}
__attribute__((noinline)) void fn_0073f377(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0073f377 MOV EDX,dword ptr [EDI] */
    {   /* 0073f379 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073f37b MOV ECX,EDI */
    {   /* 0073f37d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73f37fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f37du; recomp_jump(c, 0x73f37fu); return;
}
__attribute__((noinline)) void fn_0073f37f(X86 *RECOMP_CTX c) {
    {   /* 0073f37f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f380 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073f381 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f384 RET 0x4 */
}
__attribute__((noinline)) void fn_0073f387(X86 *RECOMP_CTX c) {
    {   /* 0073f387 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f388 CALL 0x6f3e50 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f38du);
        recomp_call(c, 0x6f3e50u);
    }
    c->eip = 0x73f388u; recomp_jump(c, 0x73f38du); return;
}
__attribute__((noinline)) void fn_0073f38d(X86 *RECOMP_CTX c) {
    {   /* 0073f38d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f38e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073f38f ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f392 RET 0x4 */
}
__attribute__((noinline)) void fn_0073f3a0(X86 *RECOMP_CTX c) {
    {   /* 0073f3a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f3a2 PUSH 0x989a19 */
        uint32_t v_ = 0x989a19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073f3a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073f3ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073f3ae MOV dword ptr FS:[0x0],ESP */
    {   /* 0073f3b5 SUB ESP,0x214 */
        uint32_t a_ = c->r[4], b_ = 0x214u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073f3bb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f3bc PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f3c1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f3c6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73f3c1u; recomp_jump(c, 0x73f3c6u); return;
}
__attribute__((noinline)) void fn_0073f3c6(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073f3c6 MOV ESI,EAX */
    {   /* 0073f3c8 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0073f3cb MOV dword ptr [ESP + 0x4],ESI */
    {   /* 0073f3cf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x220u), (uint32_t)(0x0u));  /* 0073f3d1 MOV dword ptr [ESP + 0x220],0x0 */
    if (c->eflags_zf) { c->eip = 0x73f3dcu; recomp_jump(c, 0x73f3f7u); return; }  /* 0073f3dc JE 0x73f3f7 */
    c->eip = 0x73f3dcu; recomp_jump(c, 0x73f3deu); return;
}
__attribute__((noinline)) void fn_0073f3de(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073f3de MOV ECX,ESI */
    {   /* 0073f3e0 CALL 0x6f3680 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f3e5u);
        recomp_call(c, 0x6f3680u);
    }
    c->eip = 0x73f3e0u; recomp_jump(c, 0x73f3e5u); return;
}
__attribute__((noinline)) void fn_0073f3e5(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3f1d8u));  /* 0073f3e5 MOV dword ptr [ESI],0xa3f1d8 */
    wr32((c->r[6] + 0x200u), (uint32_t)(0x0u));  /* 0073f3eb MOV dword ptr [ESI + 0x200],0x0 */
    c->eip = 0x73f3f5u; recomp_jump(c, 0x73f3f9u); return;  /* 0073f3f5 JMP 0x73f3f9 */
}
__attribute__((noinline)) void fn_0073f3f7(X86 *RECOMP_CTX c) {
    {   /* 0073f3f7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73f3f7u; recomp_jump(c, 0x73f3f9u); return;
}
__attribute__((noinline)) void fn_0073f3f9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x244u));  /* 0073f3f9 MOV ECX,dword ptr [ESP + 0x244] */
    c->r[2] = rd32(c->r[1]);  /* 0073f400 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x100u);  /* 0073f402 LEA EAX,dword ptr [ESI + 0x100] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0073f408 MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0073f40a MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0073f40d MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0073f410 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0073f413 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = (c->r[4] + 0x8u);  /* 0073f416 LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x220u), (uint32_t)(0xffffffffu));  /* 0073f41a MOV dword ptr [ESP + 0x220],0xffffffff */
    {   /* 0073f425 CALL 0x6f8250 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f42au);
        recomp_call(c, 0x6f8250u);
    }
    c->eip = 0x73f425u; recomp_jump(c, 0x73f42au); return;
}
__attribute__((noinline)) void fn_0073f42a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x23cu));  /* 0073f42a MOV EAX,dword ptr [ESP + 0x23c] */
    c->r[1] = rd32((c->r[4] + 0x238u));  /* 0073f431 MOV ECX,dword ptr [ESP + 0x238] */
    c->r[2] = (c->r[4] + 0x8u);  /* 0073f438 LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0073f43c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x238u));  /* 0073f43d MOV EDX,dword ptr [ESP + 0x238] */
    {   /* 0073f444 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x238u));  /* 0073f445 MOV EAX,dword ptr [ESP + 0x238] */
    {   /* 0073f44c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x238u));  /* 0073f44d MOV ECX,dword ptr [ESP + 0x238] */
    {   /* 0073f454 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x238u));  /* 0073f455 MOV EDX,dword ptr [ESP + 0x238] */
    {   /* 0073f45c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f45d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f45e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f45f MOV ECX,ESI */
    wr32((c->r[4] + 0x23cu), (uint32_t)(0x1u));  /* 0073f461 MOV dword ptr [ESP + 0x23c],0x1 */
    {   /* 0073f46c CALL 0x73ef80 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f471u);
        recomp_call(c, 0x73ef80u);
    }
    c->eip = 0x73f46cu; recomp_jump(c, 0x73f471u); return;
}
__attribute__((noinline)) void fn_0073f471(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x200u));  /* 0073f471 MOV EAX,dword ptr [ESI + 0x200] */
    {   /* 0073f477 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f479u; recomp_jump(c, 0x73f485u); return; }  /* 0073f479 JE 0x73f485 */
    c->eip = 0x73f479u; recomp_jump(c, 0x73f47bu); return;
}
__attribute__((noinline)) void fn_0073f47b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x200u), (uint32_t)(0x0u));  /* 0073f47b MOV dword ptr [ESI + 0x200],0x0 */
    c->eip = 0x73f47bu; recomp_jump(c, 0x73f485u); return;
}
__attribute__((noinline)) void fn_0073f485(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x240u));  /* 0073f485 MOV ECX,dword ptr [ESP + 0x240] */
    {   /* 0073f48c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f48eu; recomp_jump(c, 0x73f4dbu); return; }  /* 0073f48e JE 0x73f4db */
    c->eip = 0x73f48eu; recomp_jump(c, 0x73f490u); return;
}
__attribute__((noinline)) void fn_0073f490(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18cu));  /* 0073f490 MOV EAX,dword ptr [ESI + 0x18c] */
    {   /* 0073f496 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f498u; recomp_jump(c, 0x73f4a7u); return; }  /* 0073f498 JE 0x73f4a7 */
    c->eip = 0x73f498u; recomp_jump(c, 0x73f49au); return;
}
__attribute__((noinline)) void fn_0073f49a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0073f49a MOV EAX,dword ptr [ECX] */
    {   /* 0073f49c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f49d CALL dword ptr [EAX + 0x10c] */
        uint32_t t_ = rd32((c->r[0] + 0x10cu));
        c->r[4] -= 4; wr32(c->r[4], 0x73f4a3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f49du; recomp_jump(c, 0x73f4a3u); return;
}
__attribute__((noinline)) void fn_0073f4a3(X86 *RECOMP_CTX c) {
    {   /* 0073f4a3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73f4a5u; recomp_jump(c, 0x73f4dbu); return; }  /* 0073f4a5 JNE 0x73f4db */
    c->eip = 0x73f4a5u; recomp_jump(c, 0x73f4a7u); return;
}
__attribute__((noinline)) void fn_0073f4a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073f4a7 MOV EDX,dword ptr [ESI] */
    {   /* 0073f4a9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f4ab MOV ECX,ESI */
    {   /* 0073f4ad CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x73f4afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f4adu; recomp_jump(c, 0x73f4afu); return;
}
__attribute__((noinline)) void fn_0073f4af(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x8u);  /* 0073f4af LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x220u), (uint32_t)(0xffffffffu));  /* 0073f4b3 MOV dword ptr [ESP + 0x220],0xffffffff */
    {   /* 0073f4be CALL 0x6f8270 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f4c3u);
        recomp_call(c, 0x6f8270u);
    }
    c->eip = 0x73f4beu; recomp_jump(c, 0x73f4c3u); return;
}
__attribute__((noinline)) void fn_0073f4c3(X86 *RECOMP_CTX c) {
    {   /* 0073f4c3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073f4c5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x214u));  /* 0073f4c6 MOV ECX,dword ptr [ESP + 0x214] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073f4cd MOV dword ptr FS:[0x0],ECX */
    {   /* 0073f4d4 ADD ESP,0x220 */
        uint32_t a_ = c->r[4], b_ = 0x220u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073f4da RET */
}
__attribute__((noinline)) void fn_0073f4db(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x8u);  /* 0073f4db LEA ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x220u), (uint32_t)(0xffffffffu));  /* 0073f4df MOV dword ptr [ESP + 0x220],0xffffffff */
    {   /* 0073f4ea CALL 0x6f8270 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f4efu);
        recomp_call(c, 0x6f8270u);
    }
    c->eip = 0x73f4eau; recomp_jump(c, 0x73f4efu); return;
}
__attribute__((noinline)) void fn_0073f4ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x218u));  /* 0073f4ef MOV ECX,dword ptr [ESP + 0x218] */
    c->r[0] = c->r[6];  /* 0073f4f6 MOV EAX,ESI */
    {   /* 0073f4f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073f4f9 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073f500 ADD ESP,0x220 */
        uint32_t a_ = c->r[4], b_ = 0x220u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073f506 RET */
}
__attribute__((noinline)) void fn_0073f510(X86 *RECOMP_CTX c) {
    {   /* 0073f510 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0073f511 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0073f515 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f516 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f517 CALL 0x6f4360 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f51cu);
        recomp_call(c, 0x6f4360u);
    }
    c->eip = 0x73f517u; recomp_jump(c, 0x73f51cu); return;
}
__attribute__((noinline)) void fn_0073f51c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4938cu);  /* 0073f51c MOV EAX,dword ptr [0xb4938c] */
    {   /* 0073f521 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f522 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f527u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x73f522u; recomp_jump(c, 0x73f527u); return;
}
__attribute__((noinline)) void fn_0073f527(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0073f527 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0073f52b MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0073f52f ADD ESP,0x4 */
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
    {   /* 0073f532 CMP EDI,ECX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0073f534 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x73f538u; recomp_jump(c, 0x73f548u); return; }  /* 0073f538 JB 0x73f548 */
    c->eip = 0x73f538u; recomp_jump(c, 0x73f53au); return;
}
__attribute__((noinline)) void fn_0073f53a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0073f53a MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0073f53e ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 0073f540 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f541 MOV ECX,ESI */
    {   /* 0073f543 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f548u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x73f543u; recomp_jump(c, 0x73f548u); return;
}
__attribute__((noinline)) void fn_0073f548(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 0073f548 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0073f54c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f54d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f54e MOV ECX,ESI */
    {   /* 0073f550 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f555u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x73f550u; recomp_jump(c, 0x73f555u); return;
}
__attribute__((noinline)) void fn_0073f555(X86 *RECOMP_CTX c) {
    {   /* 0073f555 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f556 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f557 RET 0x4 */
}
__attribute__((noinline)) void fn_0073f560(X86 *RECOMP_CTX c) {
    {   /* 0073f560 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073f561 MOV ESI,ECX */
    {   /* 0073f563 CALL 0x6f10b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f568u);
        recomp_call(c, 0x6f10b0u);
    }
    c->eip = 0x73f563u; recomp_jump(c, 0x73f568u); return;
}
__attribute__((noinline)) void fn_0073f568(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3f248u));  /* 0073f568 MOV dword ptr [ESI],0xa3f248 */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0073f56e MOV dword ptr [ESI + 0x8],0x0 */
    c->r[0] = c->r[6];  /* 0073f575 MOV EAX,ESI */
    {   /* 0073f577 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073f578 RET */
}
__attribute__((noinline)) void fn_0073f580(X86 *RECOMP_CTX c) {
    {   /* 0073f580 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f582 PUSH 0x989a38 */
        uint32_t v_ = 0x989a38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073f587 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073f58d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073f58e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073f595 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f596 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f597 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0073f598 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0073f59a MOV dword ptr [ESP + 0x8],EDI */
    {   /* 0073f59e CALL 0x6f10b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f5a3u);
        recomp_call(c, 0x6f10b0u);
    }
    c->eip = 0x73f59eu; recomp_jump(c, 0x73f5a3u); return;
}
__attribute__((noinline)) void fn_0073f5a3(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0073f5a3 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 0073f5a7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0073f5a9 MOV dword ptr [ESP + 0x14],0x0 */
    wr32(c->r[7], (uint32_t)(0xa3f248u));  /* 0073f5b1 MOV dword ptr [EDI],0xa3f248 */
    if (c->eflags_zf) { c->eip = 0x73f5b7u; recomp_jump(c, 0x73f5f6u); return; }  /* 0073f5b7 JE 0x73f5f6 */
    c->eip = 0x73f5b7u; recomp_jump(c, 0x73f5b9u); return;
}
__attribute__((noinline)) void fn_0073f5b9(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0073f5b9 MOV EAX,EBX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0073f5bb LEA EDX,dword ptr [EAX + 0x1] */
    c->r[7] = c->r[7];  /* 0073f5be MOV EDI,EDI */
    c->eip = 0x73f5beu; recomp_jump(c, 0x73f5c0u); return;
}
__attribute__((noinline)) void fn_0073f5c0(X86 *RECOMP_CTX c) {
L_0073f5c0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0073f5c0 MOV CL,byte ptr [EAX] */
    {   /* 0073f5c2 INC EAX */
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
    {   /* 0073f5c3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0073f5c0u); }  /* 0073f5c5 JNE 0x73f5c0 */
    c->eip = 0x73f5c5u; recomp_jump(c, 0x73f5c7u); return;
}
__attribute__((noinline)) void fn_0073f5c7(X86 *RECOMP_CTX c) {
    {   /* 0073f5c7 SUB EAX,EDX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0073f5c9 MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x73f5cdu; recomp_jump(c, 0x73f5f6u); return; }  /* 0073f5cd JE 0x73f5f6 */
    c->eip = 0x73f5cdu; recomp_jump(c, 0x73f5cfu); return;
}
__attribute__((noinline)) void fn_0073f5cf(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0073f5cf MOV EAX,EBX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0073f5d1 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x73f5d1u; recomp_jump(c, 0x73f5d4u); return;
}
__attribute__((noinline)) void fn_0073f5d4(X86 *RECOMP_CTX c) {
L_0073f5d4: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0073f5d4 MOV CL,byte ptr [EAX] */
    {   /* 0073f5d6 INC EAX */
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
    {   /* 0073f5d7 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0073f5d4u); }  /* 0073f5d9 JNE 0x73f5d4 */
    c->eip = 0x73f5d9u; recomp_jump(c, 0x73f5dbu); return;
}
__attribute__((noinline)) void fn_0073f5db(X86 *RECOMP_CTX c) {
    {   /* 0073f5db SUB EAX,EDX */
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
    {   /* 0073f5dd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x1u);  /* 0073f5de LEA ESI,dword ptr [EAX + 0x1] */
    {   /* 0073f5e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f5e2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f5e7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73f5e2u; recomp_jump(c, 0x73f5e7u); return;
}
__attribute__((noinline)) void fn_0073f5e7(X86 *RECOMP_CTX c) {
    {   /* 0073f5e7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f5e8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f5e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[0]));  /* 0073f5ea MOV dword ptr [EDI + 0x8],EAX */
    {   /* 0073f5ed CALL 0x4325f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f5f2u);
        recomp_call(c, 0x4325f0u);
    }
    c->eip = 0x73f5edu; recomp_jump(c, 0x73f5f2u); return;
}
__attribute__((noinline)) void fn_0073f5f2(X86 *RECOMP_CTX c) {
    {   /* 0073f5f2 ADD ESP,0x10 */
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
    {   /* 0073f5f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x73f5f5u; recomp_jump(c, 0x73f5f6u); return;
}
__attribute__((noinline)) void fn_0073f5f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0073f5f6 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[7];  /* 0073f5fa MOV EAX,EDI */
    {   /* 0073f5fc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f5fd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073f5fe MOV dword ptr FS:[0x0],ECX */
    {   /* 0073f605 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f608 RET 0x4 */
}
__attribute__((noinline)) void fn_0073f610(X86 *RECOMP_CTX c) {
    {   /* 0073f610 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073f611 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0073f613 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0073f616 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa3f248u));  /* 0073f617 MOV dword ptr [ESI],0xa3f248 */
    {   /* 0073f61d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f622u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73f61du; recomp_jump(c, 0x73f622u); return;
}
__attribute__((noinline)) void fn_0073f622(X86 *RECOMP_CTX c) {
    {   /* 0073f622 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0073f625 MOV dword ptr [ESI + 0x8],0x0 */
    c->r[1] = c->r[6];  /* 0073f62c MOV ECX,ESI */
    {   /* 0073f62e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x73f62fu; recomp_jump(c, 0x54f970u); return;  /* 0073f62f JMP 0x54f970 */
}
__attribute__((noinline)) void fn_0073f640(X86 *RECOMP_CTX c) {
    {   /* 0073f640 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0073f641 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0073f643 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0073f646 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073f648 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x73f649u; recomp_jump(c, 0x73f65bu); return; }  /* 0073f649 JE 0x73f65b */
    c->eip = 0x73f649u; recomp_jump(c, 0x73f64bu); return;
}
__attribute__((noinline)) void fn_0073f64b(X86 *RECOMP_CTX c) {
    {   /* 0073f64b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f64c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f651u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73f64cu; recomp_jump(c, 0x73f651u); return;
}
__attribute__((noinline)) void fn_0073f651(X86 *RECOMP_CTX c) {
    {   /* 0073f651 ADD ESP,0x4 */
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
    wr32((c->r[3] + 0x8u), (uint32_t)(0x0u));  /* 0073f654 MOV dword ptr [EBX + 0x8],0x0 */
    c->eip = 0x73f654u; recomp_jump(c, 0x73f65bu); return;
}
__attribute__((noinline)) void fn_0073f65b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0073f65b MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0073f65f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f661u; recomp_jump(c, 0x73f692u); return; }  /* 0073f661 JE 0x73f692 */
    c->eip = 0x73f661u; recomp_jump(c, 0x73f663u); return;
}
__attribute__((noinline)) void fn_0073f663(X86 *RECOMP_CTX c) {
    {   /* 0073f663 CMP byte ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x73f666u; recomp_jump(c, 0x73f692u); return; }  /* 0073f666 JE 0x73f692 */
    c->eip = 0x73f666u; recomp_jump(c, 0x73f668u); return;
}
__attribute__((noinline)) void fn_0073f668(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0073f668 MOV EAX,EDI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0073f66a LEA EDX,dword ptr [EAX + 0x1] */
    c->r[1] = c->r[1];  /* 0073f66d LEA ECX,dword ptr [ECX] */
    c->eip = 0x73f66du; recomp_jump(c, 0x73f670u); return;
}
__attribute__((noinline)) void fn_0073f670(X86 *RECOMP_CTX c) {
L_0073f670: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0073f670 MOV CL,byte ptr [EAX] */
    {   /* 0073f672 INC EAX */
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
    {   /* 0073f673 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0073f670u); }  /* 0073f675 JNE 0x73f670 */
    c->eip = 0x73f675u; recomp_jump(c, 0x73f677u); return;
}
__attribute__((noinline)) void fn_0073f677(X86 *RECOMP_CTX c) {
    {   /* 0073f677 SUB EAX,EDX */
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
    {   /* 0073f679 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x1u);  /* 0073f67a LEA ESI,dword ptr [EAX + 0x1] */
    {   /* 0073f67d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f67e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f683u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73f67eu; recomp_jump(c, 0x73f683u); return;
}
__attribute__((noinline)) void fn_0073f683(X86 *RECOMP_CTX c) {
    {   /* 0073f683 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f684 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f685 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[0]));  /* 0073f686 MOV dword ptr [EBX + 0x8],EAX */
    {   /* 0073f689 CALL 0x4325f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f68eu);
        recomp_call(c, 0x4325f0u);
    }
    c->eip = 0x73f689u; recomp_jump(c, 0x73f68eu); return;
}
__attribute__((noinline)) void fn_0073f68e(X86 *RECOMP_CTX c) {
    {   /* 0073f68e ADD ESP,0x10 */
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
    {   /* 0073f691 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x73f691u; recomp_jump(c, 0x73f692u); return;
}
__attribute__((noinline)) void fn_0073f692(X86 *RECOMP_CTX c) {
    {   /* 0073f692 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f693 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f694 RET 0x4 */
}
__attribute__((noinline)) void fn_0073f6a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0073f6a0 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0073f6a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f6a5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0073f6a6 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0073f6aa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f6ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073f6ac MOV ESI,ECX */
    {   /* 0073f6ae CALL 0x6f1210 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f6b3u);
        recomp_call(c, 0x6f1210u);
    }
    c->eip = 0x73f6aeu; recomp_jump(c, 0x73f6b3u); return;
}
__attribute__((noinline)) void fn_0073f6b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0073f6b3 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0073f6b6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073f6b7 MOV ECX,EDI */
    {   /* 0073f6b9 CALL 0x73f640 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f6beu);
        recomp_call(c, 0x73f640u);
    }
    c->eip = 0x73f6b9u; recomp_jump(c, 0x73f6beu); return;
}
__attribute__((noinline)) void fn_0073f6be(X86 *RECOMP_CTX c) {
    {   /* 0073f6be POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f6bf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0073f6c0 RET 0x8 */
}
__attribute__((noinline)) void fn_0073f740(X86 *RECOMP_CTX c) {
    {   /* 0073f740 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073f741 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0073f743 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0073f747 CMP dword ptr [ECX + 0xd8],0x500000b */
        uint32_t ad_ = (c->r[1] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x500000bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x73f751u; recomp_jump(c, 0x73f75bu); return; }  /* 0073f751 JAE 0x73f75b */
    c->eip = 0x73f751u; recomp_jump(c, 0x73f753u); return;
}
__attribute__((noinline)) void fn_0073f753(X86 *RECOMP_CTX c) {
    {   /* 0073f753 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f758u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x73f753u; recomp_jump(c, 0x73f758u); return;
}
__attribute__((noinline)) void fn_0073f758(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0073f758 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x73f758u; recomp_jump(c, 0x73f75bu); return;
}
__attribute__((noinline)) void fn_0073f75b(X86 *RECOMP_CTX c) {
    {   /* 0073f75b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f75c RET 0x4 */
}
__attribute__((noinline)) void fn_0073f760(X86 *RECOMP_CTX c) {
    {   /* 0073f760 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f761 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0073f762 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0073f766 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073f767 MOV ESI,ECX */
    {   /* 0073f769 CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f76eu);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x73f769u; recomp_jump(c, 0x73f76eu); return;
}
__attribute__((noinline)) void fn_0073f76e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0073f76e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0073f771 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073f772 MOV ECX,EDI */
    {   /* 0073f774 CALL 0x70f050 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f779u);
        recomp_call(c, 0x70f050u);
    }
    c->eip = 0x73f774u; recomp_jump(c, 0x73f779u); return;
}
__attribute__((noinline)) void fn_0073f779(X86 *RECOMP_CTX c) {
    {   /* 0073f779 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f77a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f77b RET 0x4 */
}
__attribute__((noinline)) void fn_0073f780(X86 *RECOMP_CTX c) {
    {   /* 0073f780 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0073f781 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0073f785 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f786 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0073f787 MOV EDI,ECX */
    {   /* 0073f789 CALL 0x6f1130 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f78eu);
        recomp_call(c, 0x6f1130u);
    }
    c->eip = 0x73f789u; recomp_jump(c, 0x73f78eu); return;
}
__attribute__((noinline)) void fn_0073f78e(X86 *RECOMP_CTX c) {
    {   /* 0073f78e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73f790u; recomp_jump(c, 0x73f797u); return; }  /* 0073f790 JNE 0x73f797 */
    c->eip = 0x73f790u; recomp_jump(c, 0x73f792u); return;
}
__attribute__((noinline)) void fn_0073f792(X86 *RECOMP_CTX c) {
    {   /* 0073f792 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f793 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f794 RET 0x4 */
}
__attribute__((noinline)) void fn_0073f797(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0073f797 MOV ESI,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0073f79a MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0073f79d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[7];  /* 0073f79e MOV EDI,EDI */
    c->eip = 0x73f79eu; recomp_jump(c, 0x73f7a0u); return;
}
__attribute__((noinline)) void fn_0073f7a0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0073f7a0 MOV DL,byte ptr [EAX] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 0073f7a2 MOV BL,byte ptr [ESI] */
    c->r[1] = (c->r[1] & 0xffffff00u) | (((uint8_t)c->r[2]) & 0xffu);  /* 0073f7a4 MOV CL,DL */
    {   /* 0073f7a6 CMP DL,BL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73f7a8u; recomp_jump(c, 0x73f7d1u); return; }  /* 0073f7a8 JNE 0x73f7d1 */
    c->eip = 0x73f7a8u; recomp_jump(c, 0x73f7aau); return;
}
__attribute__((noinline)) void fn_0073f7aa(X86 *RECOMP_CTX c) {
    {   /* 0073f7aa TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f7acu; recomp_jump(c, 0x73f7c4u); return; }  /* 0073f7ac JE 0x73f7c4 */
    c->eip = 0x73f7acu; recomp_jump(c, 0x73f7aeu); return;
}
__attribute__((noinline)) void fn_0073f7ae(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 0073f7ae MOV DL,byte ptr [EAX + 0x1] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[6] + 0x1u))) & 0xffu);  /* 0073f7b1 MOV BL,byte ptr [ESI + 0x1] */
    c->r[1] = (c->r[1] & 0xffffff00u) | (((uint8_t)c->r[2]) & 0xffu);  /* 0073f7b4 MOV CL,DL */
    {   /* 0073f7b6 CMP DL,BL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73f7b8u; recomp_jump(c, 0x73f7d1u); return; }  /* 0073f7b8 JNE 0x73f7d1 */
    c->eip = 0x73f7b8u; recomp_jump(c, 0x73f7bau); return;
}
__attribute__((noinline)) void fn_0073f7ba(X86 *RECOMP_CTX c) {
    {   /* 0073f7ba ADD EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    {   /* 0073f7bd ADD ESI,0x2 */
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
    {   /* 0073f7c0 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73f7c2u; recomp_jump(c, 0x73f7a0u); return; }  /* 0073f7c2 JNE 0x73f7a0 */
    c->eip = 0x73f7c2u; recomp_jump(c, 0x73f7c4u); return;
}
__attribute__((noinline)) void fn_0073f7c4(X86 *RECOMP_CTX c) {
    {   /* 0073f7c4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073f7c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0073f7c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073f7c9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0073f7ca SETE AL */
    {   /* 0073f7cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f7ce RET 0x4 */
}
__attribute__((noinline)) void fn_0073f7d1(X86 *RECOMP_CTX c) {
    {   /* 0073f7d1 SBB EAX,EAX */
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
    {   /* 0073f7d3 SBB EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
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
    {   /* 0073f7d6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0073f7d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073f7d9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0073f7da SETE AL */
    {   /* 0073f7dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f7de RET 0x4 */
}
__attribute__((noinline)) void fn_0073f7f0(X86 *RECOMP_CTX c) {
    {   /* 0073f7f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073f7f1 MOV ESI,ECX */
    {   /* 0073f7f3 CALL 0x73f610 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f7f8u);
        recomp_call(c, 0x73f610u);
    }
    c->eip = 0x73f7f3u; recomp_jump(c, 0x73f7f8u); return;
}
__attribute__((noinline)) void fn_0073f7f8(X86 *RECOMP_CTX c) {
    {   /* 0073f7f8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f7fdu; recomp_jump(c, 0x73f808u); return; }  /* 0073f7fd JE 0x73f808 */
    c->eip = 0x73f7fdu; recomp_jump(c, 0x73f7ffu); return;
}
__attribute__((noinline)) void fn_0073f7ff(X86 *RECOMP_CTX c) {
    {   /* 0073f7ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f800 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f805u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x73f800u; recomp_jump(c, 0x73f805u); return;
}
__attribute__((noinline)) void fn_0073f805(X86 *RECOMP_CTX c) {
    {   /* 0073f805 ADD ESP,0x4 */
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
    c->eip = 0x73f805u; recomp_jump(c, 0x73f808u); return;
}
__attribute__((noinline)) void fn_0073f808(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0073f808 MOV EAX,ESI */
    {   /* 0073f80a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f80b RET 0x4 */
}
__attribute__((noinline)) void fn_0073f810(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0073f810 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073f816 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f818 PUSH 0x989a7b */
        uint32_t v_ = 0x989a7bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f81d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073f81e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073f825 SUB ESP,0x8 */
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
    {   /* 0073f828 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0073f829 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 0073f82d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f82e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0073f82f MOV EDI,ECX */
    {   /* 0073f831 CALL 0x6f1330 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f836u);
        recomp_call(c, 0x6f1330u);
    }
    c->eip = 0x73f831u; recomp_jump(c, 0x73f836u); return;
}
__attribute__((noinline)) void fn_0073f836(X86 *RECOMP_CTX c) {
    {   /* 0073f836 CMP dword ptr [ESI + 0xd8],0x500000b */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x500000bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0073f840 MOV ECX,ESI */
    if (!c->eflags_cf) { c->eip = 0x73f842u; recomp_jump(c, 0x73f918u); return; }  /* 0073f842 JAE 0x73f918 */
    c->eip = 0x73f842u; recomp_jump(c, 0x73f848u); return;
}
__attribute__((noinline)) void fn_0073f848(X86 *RECOMP_CTX c) {
    {   /* 0073f848 CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f84du);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x73f848u; recomp_jump(c, 0x73f84du); return;
}
__attribute__((noinline)) void fn_0073f84d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0073f84d MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0073f853 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0073f855 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0073f859 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f85a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 0073f85c LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0073f860 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f861 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 0073f862 MOV dword ptr [ESP + 0x1c],0x4 */
    {   /* 0073f86a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f86du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f86au; recomp_jump(c, 0x73f86du); return;
}
__attribute__((noinline)) void fn_0073f86d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0073f86d MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0073f871 ADD ESP,0x14 */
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
    {   /* 0073f874 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x73f876u; recomp_jump(c, 0x73f921u); return; }  /* 0073f876 JBE 0x73f921 */
    c->eip = 0x73f876u; recomp_jump(c, 0x73f87cu); return;
}
__attribute__((noinline)) void fn_0073f87c(X86 *RECOMP_CTX c) {
    {   /* 0073f87c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f87eu; recomp_jump(c, 0x73f921u); return; }  /* 0073f87e JE 0x73f921 */
    c->eip = 0x73f87eu; recomp_jump(c, 0x73f884u); return;
}
__attribute__((noinline)) void fn_0073f884(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0073f884 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0073f886 MOV ECX,EDI */
    {   /* 0073f888 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f88bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f888u; recomp_jump(c, 0x73f88bu); return;
}
__attribute__((noinline)) void fn_0073f88b(X86 *RECOMP_CTX c) {
    {   /* 0073f88b CMP EAX,0xb49394 */
        uint32_t a_ = c->r[0], b_ = 0xb49394u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0073f890 SETE AL */
    {   /* 0073f893 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73f895u; recomp_jump(c, 0x73f921u); return; }  /* 0073f895 JE 0x73f921 */
    c->eip = 0x73f895u; recomp_jump(c, 0x73f89bu); return;
}
__attribute__((noinline)) void fn_0073f89b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0073f89b MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0073f89f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f8a0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f8a5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73f8a0u; recomp_jump(c, 0x73f8a5u); return;
}
__attribute__((noinline)) void fn_0073f8a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0073f8a5 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0073f8a9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0073f8ab LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0073f8af PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0073f8b0 MOV EDI,EAX */
    c->r[0] = rd32((c->r[6] + 0x21cu));  /* 0073f8b2 MOV EAX,dword ptr [ESI + 0x21c] */
    {   /* 0073f8b8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f8b9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f8ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x1u));  /* 0073f8bb MOV dword ptr [ESP + 0x24],0x1 */
    {   /* 0073f8c3 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f8c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f8c3u; recomp_jump(c, 0x73f8c6u); return;
}
__attribute__((noinline)) void fn_0073f8c6(X86 *RECOMP_CTX c) {
    {   /* 0073f8c6 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f8c8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f8cdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73f8c8u; recomp_jump(c, 0x73f8cdu); return;
}
__attribute__((noinline)) void fn_0073f8cd(X86 *RECOMP_CTX c) {
    {   /* 0073f8cd ADD ESP,0x1c */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0073f8d0 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0073f8d4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0073f8d6 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x73f8deu; recomp_jump(c, 0x73f8efu); return; }  /* 0073f8de JE 0x73f8ef */
    c->eip = 0x73f8deu; recomp_jump(c, 0x73f8e0u); return;
}
__attribute__((noinline)) void fn_0073f8e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0073f8e0 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0073f8e4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f8e5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0073f8e6 MOV ECX,EAX */
    {   /* 0073f8e8 CALL 0x4b76d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f8edu);
        recomp_call(c, 0x4b76d0u);
    }
    c->eip = 0x73f8e8u; recomp_jump(c, 0x73f8edu); return;
}
__attribute__((noinline)) void fn_0073f8ed(X86 *RECOMP_CTX c) {
    c->eip = 0x73f8edu; recomp_jump(c, 0x73f8f1u); return;  /* 0073f8ed JMP 0x73f8f1 */
}
__attribute__((noinline)) void fn_0073f8ef(X86 *RECOMP_CTX c) {
    {   /* 0073f8ef XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73f8efu; recomp_jump(c, 0x73f8f1u); return;
}
__attribute__((noinline)) void fn_0073f8f1(X86 *RECOMP_CTX c) {
    {   /* 0073f8f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0073f8f3 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x73f8fbu; recomp_jump(c, 0x73f921u); return; }  /* 0073f8fb JE 0x73f921 */
    c->eip = 0x73f8fbu; recomp_jump(c, 0x73f8fdu); return;
}
__attribute__((noinline)) void fn_0073f8fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073f8fd MOV EDX,dword ptr [ESI] */
    {   /* 0073f8ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f900 MOV ECX,ESI */
    {   /* 0073f902 CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x73f905u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73f902u; recomp_jump(c, 0x73f905u); return;
}
__attribute__((noinline)) void fn_0073f905(X86 *RECOMP_CTX c) {
    {   /* 0073f905 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f906 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0073f907 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073f90b MOV dword ptr FS:[0x0],ECX */
    {   /* 0073f912 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f915 RET 0x4 */
}
__attribute__((noinline)) void fn_0073f918(X86 *RECOMP_CTX c) {
    {   /* 0073f918 ADD EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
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
    {   /* 0073f91b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f91c CALL 0x70ef60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f921u);
        recomp_call(c, 0x70ef60u);
    }
    c->eip = 0x73f91cu; recomp_jump(c, 0x73f921u); return;
}
__attribute__((noinline)) void fn_0073f921(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0073f921 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0073f925 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f926 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073f927 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073f92e ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f931 RET 0x4 */
}
__attribute__((noinline)) void fn_0073f940(X86 *RECOMP_CTX c) {
    {   /* 0073f940 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xb49394u);  /* 0073f941 MOV EAX,dword ptr [0xb49394] */
    {   /* 0073f946 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f947 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f948 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f949 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0073f94a MOV EBX,ECX */
    {   /* 0073f94c CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f951u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x73f94cu; recomp_jump(c, 0x73f951u); return;
}
__attribute__((noinline)) void fn_0073f951(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0073f951 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0073f955 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0073f959 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0073f95d ADD ESP,0x4 */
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
    {   /* 0073f960 CMP EDI,ECX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0073f962 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_cf) { c->eip = 0x73f966u; recomp_jump(c, 0x73f976u); return; }  /* 0073f966 JB 0x73f976 */
    c->eip = 0x73f966u; recomp_jump(c, 0x73f968u); return;
}
__attribute__((noinline)) void fn_0073f968(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0073f968 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0073f96c ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 0073f96e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f96f MOV ECX,ESI */
    {   /* 0073f971 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f976u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x73f971u; recomp_jump(c, 0x73f976u); return;
}
__attribute__((noinline)) void fn_0073f976(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 0073f976 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0073f97a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f97b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f97c MOV ECX,ESI */
    {   /* 0073f97e CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f983u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x73f97eu; recomp_jump(c, 0x73f983u); return;
}
__attribute__((noinline)) void fn_0073f983(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0073f983 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0073f986 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f987 PUSH 0xa39bb4 */
        uint32_t v_ = 0xa39bb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f98c CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f991u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x73f98cu; recomp_jump(c, 0x73f991u); return;
}
__attribute__((noinline)) void fn_0073f991(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0073f991 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0073f995 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0073f999 ADD ESP,0x8 */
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
    {   /* 0073f99c CMP EDI,ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0073f99e MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x73f9a2u; recomp_jump(c, 0x73f9b2u); return; }  /* 0073f9a2 JB 0x73f9b2 */
    c->eip = 0x73f9a2u; recomp_jump(c, 0x73f9a4u); return;
}
__attribute__((noinline)) void fn_0073f9a4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0073f9a4 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0073f9a8 ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 0073f9aa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f9ab MOV ECX,ESI */
    {   /* 0073f9ad CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f9b2u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x73f9adu; recomp_jump(c, 0x73f9b2u); return;
}
__attribute__((noinline)) void fn_0073f9b2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0073f9b2 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0073f9b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f9b7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073f9b8 MOV ECX,ESI */
    {   /* 0073f9ba CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f9bfu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x73f9bau; recomp_jump(c, 0x73f9bfu); return;
}
__attribute__((noinline)) void fn_0073f9bf(X86 *RECOMP_CTX c) {
    {   /* 0073f9bf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f9c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073f9c1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0073f9c2 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073f9c3 RET 0x4 */
}
__attribute__((noinline)) void fn_0073f9d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0073f9d0 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0073f9d4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f9d5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0073f9d6 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0073f9da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073f9db PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073f9dc MOV ESI,ECX */
    {   /* 0073f9de CALL 0x73f6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73f9e3u);
        recomp_call(c, 0x73f6a0u);
    }
    c->eip = 0x73f9deu; recomp_jump(c, 0x73f9e3u); return;
}
__attribute__((noinline)) void fn_0073f9e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0073f9e3 MOV ECX,dword ptr [ESI + 0xc] */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[1]));  /* 0073f9e6 MOV dword ptr [EDI + 0xc],ECX */
    {   /* 0073f9e9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073f9ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0073f9eb RET 0x8 */
}
__attribute__((noinline)) void fn_0073fa60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0073fa60 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0073fa64 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73fa66u; recomp_jump(c, 0x73fa77u); return; }  /* 0073fa66 JE 0x73fa77 */
    c->eip = 0x73fa66u; recomp_jump(c, 0x73fa68u); return;
}
__attribute__((noinline)) void fn_0073fa68(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0073fa68 FLD float ptr [EAX + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0073fa6b FLD float ptr [ECX + 0xc] */
    {   /* 0073fa6e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0073fa70 FNSTSW AX */
    {   /* 0073fa72 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x73fa75u; recomp_jump(c, 0x73fa7cu); return; }  /* 0073fa75 JNP 0x73fa7c */
    c->eip = 0x73fa75u; recomp_jump(c, 0x73fa77u); return;
}
__attribute__((noinline)) void fn_0073fa77(X86 *RECOMP_CTX c) {
    {   /* 0073fa77 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fa79 RET 0x4 */
}
__attribute__((noinline)) void fn_0073fa7c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0073fa7c MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fa7e RET 0x4 */
}
__attribute__((noinline)) void fn_0073fa90(X86 *RECOMP_CTX c) {
    {   /* 0073fa90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fa92 PUSH 0x989a9b */
        uint32_t v_ = 0x989a9bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0073fa97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0073fa9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0073fa9e MOV dword ptr FS:[0x0],ESP */
    {   /* 0073faa5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073faa6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073faa7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073faa8 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0073faaa MOV EDI,ECX */
    {   /* 0073faac CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fab1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x73faacu; recomp_jump(c, 0x73fab1u); return;
}
__attribute__((noinline)) void fn_0073fab1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0073fab1 MOV ESI,EAX */
    {   /* 0073fab3 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0073fab6 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 0073faba TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0073fabc MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x73fac4u; recomp_jump(c, 0x73fadcu); return; }  /* 0073fac4 JE 0x73fadc */
    c->eip = 0x73fac4u; recomp_jump(c, 0x73fac6u); return;
}
__attribute__((noinline)) void fn_0073fac6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0073fac6 MOV ECX,ESI */
    {   /* 0073fac8 CALL 0x73f560 */
        c->r[4] -= 4; wr32(c->r[4], 0x73facdu);
        recomp_call(c, 0x73f560u);
    }
    c->eip = 0x73fac8u; recomp_jump(c, 0x73facdu); return;
}
__attribute__((noinline)) void fn_0073facd(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x9fb6a4u));  /* 0073facd MOV dword ptr [ESI],0x9fb6a4 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0073fad3 MOV dword ptr [ESI + 0xc],0x0 */
    c->eip = 0x73fadau; recomp_jump(c, 0x73fadeu); return;  /* 0073fada JMP 0x73fade */
}
__attribute__((noinline)) void fn_0073fadc(X86 *RECOMP_CTX c) {
    {   /* 0073fadc XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x73fadcu; recomp_jump(c, 0x73fadeu); return;
}
__attribute__((noinline)) void fn_0073fade(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0073fade MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0073fae2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fae3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0073fae4 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0073fae6 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0073faee CALL 0x73f6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73faf3u);
        recomp_call(c, 0x73f6a0u);
    }
    c->eip = 0x73faeeu; recomp_jump(c, 0x73faf3u); return;
}
__attribute__((noinline)) void fn_0073faf3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0073faf3 MOV ECX,dword ptr [EDI + 0xc] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0073faf6 MOV dword ptr [ESI + 0xc],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0073faf9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0073fafd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0073fafe MOV EAX,ESI */
    {   /* 0073fb00 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0073fb01 MOV dword ptr FS:[0x0],ECX */
    {   /* 0073fb08 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fb0b RET 0x4 */
}
__attribute__((noinline)) void fn_0073fb10(X86 *RECOMP_CTX c) {
    {   /* 0073fb10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fb11 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0073fb12 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0073fb16 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fb17 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0073fb18 MOV EBX,ECX */
    {   /* 0073fb1a CALL 0x73f940 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fb1fu);
        recomp_call(c, 0x73f940u);
    }
    c->eip = 0x73fb1au; recomp_jump(c, 0x73fb1fu); return;
}
__attribute__((noinline)) void fn_0073fb1f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4939cu);  /* 0073fb1f MOV EAX,dword ptr [0xb4939c] */
    {   /* 0073fb24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fb25 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fb2au);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x73fb25u; recomp_jump(c, 0x73fb2au); return;
}
__attribute__((noinline)) void fn_0073fb2a(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0073fb2a MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0073fb2e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0073fb32 ADD ESP,0x4 */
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
    {   /* 0073fb35 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0073fb37 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x73fb3bu; recomp_jump(c, 0x73fb4bu); return; }  /* 0073fb3b JB 0x73fb4b */
    c->eip = 0x73fb3bu; recomp_jump(c, 0x73fb3du); return;
}
__attribute__((noinline)) void fn_0073fb3d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0073fb3d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0073fb41 ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 0073fb43 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073fb44 MOV ECX,ESI */
    {   /* 0073fb46 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fb4bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x73fb46u; recomp_jump(c, 0x73fb4bu); return;
}
__attribute__((noinline)) void fn_0073fb4b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0073fb4b LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0073fb4f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fb50 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073fb51 MOV ECX,ESI */
    {   /* 0073fb53 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fb58u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x73fb53u; recomp_jump(c, 0x73fb58u); return;
}
__attribute__((noinline)) void fn_0073fb58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xcu));  /* 0073fb58 MOV ECX,dword ptr [EBX + 0xc] */
    {   /* 0073fb5b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fb5c PUSH 0xa3f2a8 */
        uint32_t v_ = 0xa3f2a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fb61 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fb66u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x73fb61u; recomp_jump(c, 0x73fb66u); return;
}
__attribute__((noinline)) void fn_0073fb66(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0073fb66 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0073fb6a MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0073fb6e ADD ESP,0x8 */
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
    {   /* 0073fb71 CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0073fb73 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x73fb77u; recomp_jump(c, 0x73fb87u); return; }  /* 0073fb77 JB 0x73fb87 */
    c->eip = 0x73fb77u; recomp_jump(c, 0x73fb79u); return;
}
__attribute__((noinline)) void fn_0073fb79(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0073fb79 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0073fb7d ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    {   /* 0073fb7f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073fb80 MOV ECX,ESI */
    {   /* 0073fb82 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fb87u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x73fb82u; recomp_jump(c, 0x73fb87u); return;
}
__attribute__((noinline)) void fn_0073fb87(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0073fb87 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0073fb8b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fb8c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0073fb8d MOV ECX,ESI */
    {   /* 0073fb8f CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fb94u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x73fb8fu; recomp_jump(c, 0x73fb94u); return;
}
__attribute__((noinline)) void fn_0073fb94(X86 *RECOMP_CTX c) {
    {   /* 0073fb94 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073fb95 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0073fb96 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fb97 RET 0x4 */
}
__attribute__((noinline)) void fn_0073fba0(X86 *RECOMP_CTX c) {
    {   /* 0073fba0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0073fba1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0073fba5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073fba7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0073fba8 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x73fbaau; recomp_jump(c, 0x73fbb7u); return; }  /* 0073fbaa JE 0x73fbb7 */
    c->eip = 0x73fbaau; recomp_jump(c, 0x73fbacu); return;
}
__attribute__((noinline)) void fn_0073fbac(X86 *RECOMP_CTX c) {
    {   /* 0073fbac CMP word ptr [ESI + 0x4],0x0 */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x73fbb1u; recomp_jump(c, 0x73fbb7u); return; }  /* 0073fbb1 JE 0x73fbb7 */
    c->eip = 0x73fbb1u; recomp_jump(c, 0x73fbb3u); return;
}
__attribute__((noinline)) void fn_0073fbb3(X86 *RECOMP_CTX c) {
    {   /* 0073fbb3 INC word ptr [ESI + 0x6] */
        uint32_t ad_ = (c->r[6] + 0x6u);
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
    c->eip = 0x73fbb3u; recomp_jump(c, 0x73fbb7u); return;
}
__attribute__((noinline)) void fn_0073fbb7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x64u));  /* 0073fbb7 MOV ECX,dword ptr [EDI + 0x64] */
    {   /* 0073fbba TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73fbbcu; recomp_jump(c, 0x73fbd6u); return; }  /* 0073fbbc JE 0x73fbd6 */
    c->eip = 0x73fbbcu; recomp_jump(c, 0x73fbbeu); return;
}
__attribute__((noinline)) void fn_0073fbbe(X86 *RECOMP_CTX c) {
    {   /* 0073fbbe CMP word ptr [ECX + 0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x73fbc3u; recomp_jump(c, 0x73fbd6u); return; }  /* 0073fbc3 JE 0x73fbd6 */
    c->eip = 0x73fbc3u; recomp_jump(c, 0x73fbc5u); return;
}
__attribute__((noinline)) void fn_0073fbc5(X86 *RECOMP_CTX c) {
    {   /* 0073fbc5 DEC word ptr [ECX + 0x6] */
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
    {   /* 0073fbc9 CMP word ptr [ECX + 0x6],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x73fbceu; recomp_jump(c, 0x73fbd6u); return; }  /* 0073fbce JNE 0x73fbd6 */
    c->eip = 0x73fbceu; recomp_jump(c, 0x73fbd0u); return;
}
__attribute__((noinline)) void fn_0073fbd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0073fbd0 MOV EAX,dword ptr [ECX] */
    {   /* 0073fbd2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fbd4 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73fbd6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73fbd4u; recomp_jump(c, 0x73fbd6u); return;
}
__attribute__((noinline)) void fn_0073fbd6(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x64u), (uint32_t)(c->r[6]));  /* 0073fbd6 MOV dword ptr [EDI + 0x64],ESI */
    {   /* 0073fbd9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073fbda POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fbdb RET 0x4 */
}
__attribute__((noinline)) void fn_0073fbe0(X86 *RECOMP_CTX c) {
    {   /* 0073fbe0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0xb0u));  /* 0073fbe1 MOV ESI,dword ptr [ECX + 0xb0] */
    {   /* 0073fbe7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073fbe9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073fbeb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x73fbecu; recomp_jump(c, 0x73fc04u); return; }  /* 0073fbec JLE 0x73fc04 */
    c->eip = 0x73fbecu; recomp_jump(c, 0x73fbeeu); return;
}
__attribute__((noinline)) void fn_0073fbee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xacu));  /* 0073fbee MOV EDX,dword ptr [ECX + 0xac] */
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0073fbf4 MOV EDI,dword ptr [ESP + 0xc] */
    c->eip = 0x73fbf4u; recomp_jump(c, 0x73fbf8u); return;
}
__attribute__((noinline)) void fn_0073fbf8(X86 *RECOMP_CTX c) {
    {   /* 0073fbf8 CMP dword ptr [EDX],EDI */
        uint32_t ad_ = c->r[2];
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
    if (c->eflags_zf) { c->eip = 0x73fbfau; recomp_jump(c, 0x73fc19u); return; }  /* 0073fbfa JE 0x73fc19 */
    c->eip = 0x73fbfau; recomp_jump(c, 0x73fbfcu); return;
}
__attribute__((noinline)) void fn_0073fbfc(X86 *RECOMP_CTX c) {
    {   /* 0073fbfc INC EAX */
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
    {   /* 0073fbfd ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 0073fc00 CMP EAX,ESI */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x73fc02u; recomp_jump(c, 0x73fbf8u); return; }  /* 0073fc02 JL 0x73fbf8 */
    c->eip = 0x73fc02u; recomp_jump(c, 0x73fc04u); return;
}
__attribute__((noinline)) void fn_0073fc04(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xacu));  /* 0073fc04 MOV EDX,dword ptr [ECX + 0xac] */
    {   /* 0073fc0a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073fc0b OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073fc0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[2] + c->r[0] * 4u), (uint32_t)(0x0u));  /* 0073fc0f MOV dword ptr [EDX + EAX*0x4],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fc16 RET 0x4 */
}
__attribute__((noinline)) void fn_0073fc19(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xacu));  /* 0073fc19 MOV ECX,dword ptr [ECX + 0xac] */
    {   /* 0073fc1f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0073fc20 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(0x0u));  /* 0073fc21 MOV dword ptr [ECX + EAX*0x4],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fc28 RET 0x4 */
}
__attribute__((noinline)) void fn_0073fcd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x54u));  /* 0073fcd0 MOV EAX,dword ptr [ECX + 0x54] */
    {   /* 0073fcd3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73fcd5u; recomp_jump(c, 0x73fce1u); return; }  /* 0073fcd5 JNE 0x73fce1 */
    c->eip = 0x73fcd5u; recomp_jump(c, 0x73fcd7u); return;
}
__attribute__((noinline)) void fn_0073fcd7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0073fcd7 MOV EAX,dword ptr [ESP + 0x4] */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 0073fcdb MOV byte ptr [EAX],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fcde RET 0x4 */
}
__attribute__((noinline)) void fn_0073fce1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x28u))) & 0xffu);  /* 0073fce1 MOV CL,byte ptr [EAX + 0x28] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0073fce4 MOV EAX,dword ptr [ESP + 0x4] */
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 0073fce8 MOV byte ptr [EAX],CL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fcea RET 0x4 */
}
__attribute__((noinline)) void fn_0073fcf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x54u));  /* 0073fcf0 MOV EAX,dword ptr [ECX + 0x54] */
    {   /* 0073fcf3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73fcf5u; recomp_jump(c, 0x73fcfeu); return; }  /* 0073fcf5 JE 0x73fcfe */
    c->eip = 0x73fcf5u; recomp_jump(c, 0x73fcf7u); return;
}
__attribute__((noinline)) void fn_0073fcf7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x28u))) & 0xffu);  /* 0073fcf7 MOV DL,byte ptr [EAX + 0x28] */
    {   /* 0073fcfa TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73fcfcu; recomp_jump(c, 0x73fd19u); return; }  /* 0073fcfc JNE 0x73fd19 */
    c->eip = 0x73fcfcu; recomp_jump(c, 0x73fcfeu); return;
}
__attribute__((noinline)) void fn_0073fcfe(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x91u))) & 0xffu);  /* 0073fcfe MOV DL,byte ptr [ECX + 0x91] */
    {   /* 0073fd04 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73fd06u; recomp_jump(c, 0x73fd19u); return; }  /* 0073fd06 JNE 0x73fd19 */
    c->eip = 0x73fd06u; recomp_jump(c, 0x73fd08u); return;
}
__attribute__((noinline)) void fn_0073fd08(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0073fd08 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0073fd0b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73fd0du; recomp_jump(c, 0x73fd19u); return; }  /* 0073fd0d JE 0x73fd19 */
    c->eip = 0x73fd0du; recomp_jump(c, 0x73fd0fu); return;
}
__attribute__((noinline)) void fn_0073fd0f(X86 *RECOMP_CTX c) {
    {   /* 0073fd0f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fd10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fd11 CALL 0x79caf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fd16u);
        recomp_call(c, 0x79caf0u);
    }
    c->eip = 0x73fd11u; recomp_jump(c, 0x73fd16u); return;
}
__attribute__((noinline)) void fn_0073fd16(X86 *RECOMP_CTX c) {
    {   /* 0073fd16 ADD ESP,0x8 */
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
    c->eip = 0x73fd16u; recomp_jump(c, 0x73fd19u); return;
}
__attribute__((noinline)) void fn_0073fd19(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073fd19 RET */
}
__attribute__((noinline)) void fn_0073fd20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x54u));  /* 0073fd20 MOV EAX,dword ptr [ECX + 0x54] */
    {   /* 0073fd23 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73fd25u; recomp_jump(c, 0x73fd3bu); return; }  /* 0073fd25 JE 0x73fd3b */
    c->eip = 0x73fd25u; recomp_jump(c, 0x73fd27u); return;
}
__attribute__((noinline)) void fn_0073fd27(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x28u))) & 0xffu);  /* 0073fd27 MOV DL,byte ptr [EAX + 0x28] */
    {   /* 0073fd2a TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x73fd2cu; recomp_jump(c, 0x73fd3bu); return; }  /* 0073fd2c JE 0x73fd3b */
    c->eip = 0x73fd2cu; recomp_jump(c, 0x73fd2eu); return;
}
__attribute__((noinline)) void fn_0073fd2e(X86 *RECOMP_CTX c) {
    {   /* 0073fd2e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0073fd2f MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0073fd32 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fd33 CALL 0x79caa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fd38u);
        recomp_call(c, 0x79caa0u);
    }
    c->eip = 0x73fd33u; recomp_jump(c, 0x73fd38u); return;
}
__attribute__((noinline)) void fn_0073fd38(X86 *RECOMP_CTX c) {
    {   /* 0073fd38 ADD ESP,0x8 */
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
    c->eip = 0x73fd38u; recomp_jump(c, 0x73fd3bu); return;
}
__attribute__((noinline)) void fn_0073fd3b(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0073fd3b RET */
}
__attribute__((noinline)) void fn_0073fe30(X86 *RECOMP_CTX c) {
    {   /* 0073fe30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + 0xacu);  /* 0073fe31 LEA ESI,dword ptr [ECX + 0xac] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0073fe37 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0073fe3a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073fe3c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x73fe3eu; recomp_jump(c, 0x73fe4fu); return; }  /* 0073fe3e JLE 0x73fe4f */
    c->eip = 0x73fe3eu; recomp_jump(c, 0x73fe40u); return;
}
__attribute__((noinline)) void fn_0073fe40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0073fe40 MOV EDX,dword ptr [ESI] */
    c->eip = 0x73fe40u; recomp_jump(c, 0x73fe42u); return;
}
__attribute__((noinline)) void fn_0073fe42(X86 *RECOMP_CTX c) {
    {   /* 0073fe42 CMP dword ptr [EDX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x73fe45u; recomp_jump(c, 0x73fe80u); return; }  /* 0073fe45 JE 0x73fe80 */
    c->eip = 0x73fe45u; recomp_jump(c, 0x73fe47u); return;
}
__attribute__((noinline)) void fn_0073fe47(X86 *RECOMP_CTX c) {
    {   /* 0073fe47 INC EAX */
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
    {   /* 0073fe48 ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 0073fe4b CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x73fe4du; recomp_jump(c, 0x73fe42u); return; }  /* 0073fe4d JL 0x73fe42 */
    c->eip = 0x73fe4du; recomp_jump(c, 0x73fe4fu); return;
}
__attribute__((noinline)) void fn_0073fe4f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0073fe4f MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0073fe52 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0073fe55 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073fe5a CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x73fe5cu; recomp_jump(c, 0x73fe69u); return; }  /* 0073fe5c JNE 0x73fe69 */
    c->eip = 0x73fe5cu; recomp_jump(c, 0x73fe5eu); return;
}
__attribute__((noinline)) void fn_0073fe5e(X86 *RECOMP_CTX c) {
    {   /* 0073fe5e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fe60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073fe61 CALL 0x749690 */
        c->r[4] -= 4; wr32(c->r[4], 0x73fe66u);
        recomp_call(c, 0x749690u);
    }
    c->eip = 0x73fe61u; recomp_jump(c, 0x73fe66u); return;
}
__attribute__((noinline)) void fn_0073fe66(X86 *RECOMP_CTX c) {
    {   /* 0073fe66 ADD ESP,0x8 */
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
    c->eip = 0x73fe66u; recomp_jump(c, 0x73fe69u); return;
}
__attribute__((noinline)) void fn_0073fe69(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0073fe69 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 0073fe6c MOV EDX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0073fe6e MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[2] + c->r[1] * 4u), (uint32_t)(c->r[0]));  /* 0073fe72 MOV dword ptr [EDX + ECX*0x4],EAX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0073fe75 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0073fe78 INC EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0073fe79 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0073fe7c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fe7d RET 0x4 */
}
__attribute__((noinline)) void fn_0073fe80(X86 *RECOMP_CTX c) {
    {   /* 0073fe80 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x73fe82u; recomp_jump(c, 0x73fe4fu); return; }  /* 0073fe82 JL 0x73fe4f */
    c->eip = 0x73fe82u; recomp_jump(c, 0x73fe84u); return;
}
__attribute__((noinline)) void fn_0073fe84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0073fe84 MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0073fe86 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[2]));  /* 0073fe8a MOV dword ptr [ECX + EAX*0x4],EDX */
    {   /* 0073fe8d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0073fe8e RET 0x4 */
}
__attribute__((noinline)) void fn_0073ff80(X86 *RECOMP_CTX c) {
    {   /* 0073ff80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ff81 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0073ff82 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0073ff84 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0073ff87 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073ff89 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa3f314u));  /* 0073ff8a MOV dword ptr [ESI],0xa3f314 */
    if (c->eflags_zf) { c->eip = 0x73ff90u; recomp_jump(c, 0x73ffaau); return; }  /* 0073ff90 JE 0x73ffaa */
    c->eip = 0x73ff90u; recomp_jump(c, 0x73ff92u); return;
}
__attribute__((noinline)) void fn_0073ff92(X86 *RECOMP_CTX c) {
    {   /* 0073ff92 CMP word ptr [ECX + 0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x73ff97u; recomp_jump(c, 0x73ffaau); return; }  /* 0073ff97 JE 0x73ffaa */
    c->eip = 0x73ff97u; recomp_jump(c, 0x73ff99u); return;
}
__attribute__((noinline)) void fn_0073ff99(X86 *RECOMP_CTX c) {
    {   /* 0073ff99 DEC word ptr [ECX + 0x6] */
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
    {   /* 0073ff9d CMP word ptr [ECX + 0x6],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x73ffa2u; recomp_jump(c, 0x73ffaau); return; }  /* 0073ffa2 JNE 0x73ffaa */
    c->eip = 0x73ffa2u; recomp_jump(c, 0x73ffa4u); return;
}
__attribute__((noinline)) void fn_0073ffa4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0073ffa4 MOV EAX,dword ptr [ECX] */
    {   /* 0073ffa6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ffa8 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x73ffaau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x73ffa8u; recomp_jump(c, 0x73ffaau); return;
}
__attribute__((noinline)) void fn_0073ffaa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4cu));  /* 0073ffaa MOV EAX,dword ptr [ESI + 0x4c] */
    {   /* 0073ffad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(0xb54440u);  /* 0073ffaf MOV EDI,dword ptr [0xb54440] */
    c->r[3] = rd32((c->fs_base + 0x2cu));  /* 0073ffb5 MOV EBX,dword ptr FS:[0x2c] */
    if (c->eflags_sf) { c->eip = 0x73ffbcu; recomp_jump(c, 0x73ffe5u); return; }  /* 0073ffbc JS 0x73ffe5 */
    c->eip = 0x73ffbcu; recomp_jump(c, 0x73ffbeu); return;
}
__attribute__((noinline)) void fn_0073ffbe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + c->r[7] * 4u));  /* 0073ffbe MOV ECX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0073ffc1 MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0073ffc7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73ffc9u; recomp_jump(c, 0x73ffd1u); return; }  /* 0073ffc9 JNE 0x73ffd1 */
    c->eip = 0x73ffc9u; recomp_jump(c, 0x73ffcbu); return;
}
__attribute__((noinline)) void fn_0073ffcb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0073ffcb MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x73ffcbu; recomp_jump(c, 0x73ffd1u); return;
}
__attribute__((noinline)) void fn_0073ffd1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 0073ffd1 MOV EDX,dword ptr [ESI + 0x44] */
    {   /* 0073ffd4 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0073ffd9 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0073ffdb SHL EAX,0x4 */
    {   /* 0073ffde PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ffdf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0073ffe0 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x73ffe5u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x73ffe0u; recomp_jump(c, 0x73ffe5u); return;
}
__attribute__((noinline)) void fn_0073ffe5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0073ffe5 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 0073ffe8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x73ffeau; recomp_jump(c, 0x740013u); return; }  /* 0073ffea JS 0x740013 */
    c->eip = 0x73ffeau; recomp_jump(c, 0x73ffecu); return;
}
__attribute__((noinline)) void fn_0073ffec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + c->r[7] * 4u));  /* 0073ffec MOV ECX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[1] + 0x19cu));  /* 0073ffef MOV ECX,dword ptr [ECX + 0x19c] */
    {   /* 0073fff5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x73fff7u; recomp_jump(c, 0x73ffffu); return; }  /* 0073fff7 JNE 0x73ffff */
    c->eip = 0x73fff7u; recomp_jump(c, 0x73fff9u); return;
}
__attribute__((noinline)) void fn_0073fff9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0073fff9 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x73fff9u; recomp_jump(c, 0x73ffffu); return;
}
__attribute__((noinline)) void fn_0073ffff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0073ffff MOV EDX,dword ptr [ESI + 0x38] */
    {   /* 00740002 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00740007 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 00740009 SHL EAX,0x3 */
    {   /* 0074000c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074000d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074000e CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x740013u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x74000eu; recomp_jump(c, 0x740013u); return;
}
bool unit_0073e1cd(X86* c, uint32_t va) {
    switch (va) {
    case 0x73e1cd: fn_0073e1cd(c); return true;
    case 0x73e1d3: fn_0073e1d3(c); return true;
    case 0x73e1d8: fn_0073e1d8(c); return true;
    case 0x73e1f0: fn_0073e1f0(c); return true;
    case 0x73e223: fn_0073e223(c); return true;
    case 0x73e237: fn_0073e237(c); return true;
    case 0x73e24b: fn_0073e24b(c); return true;
    case 0x73e251: fn_0073e251(c); return true;
    case 0x73e254: fn_0073e254(c); return true;
    case 0x73e263: fn_0073e263(c); return true;
    case 0x73e280: fn_0073e280(c); return true;
    case 0x73e290: fn_0073e290(c); return true;
    case 0x73e2b6: fn_0073e2b6(c); return true;
    case 0x73e2c2: fn_0073e2c2(c); return true;
    case 0x73e2ce: fn_0073e2ce(c); return true;
    case 0x73e2d8: fn_0073e2d8(c); return true;
    case 0x73e2eb: fn_0073e2eb(c); return true;
    case 0x73e2f9: fn_0073e2f9(c); return true;
    case 0x73e306: fn_0073e306(c); return true;
    case 0x73e312: fn_0073e312(c); return true;
    case 0x73e31c: fn_0073e31c(c); return true;
    case 0x73e320: fn_0073e320(c); return true;
    case 0x73e328: fn_0073e328(c); return true;
    case 0x73e340: fn_0073e340(c); return true;
    case 0x73e354: fn_0073e354(c); return true;
    case 0x73e364: fn_0073e364(c); return true;
    case 0x73e368: fn_0073e368(c); return true;
    case 0x73e370: fn_0073e370(c); return true;
    case 0x73e372: fn_0073e372(c); return true;
    case 0x73e37b: fn_0073e37b(c); return true;
    case 0x73e384: fn_0073e384(c); return true;
    case 0x73e390: fn_0073e390(c); return true;
    case 0x73e3b7: fn_0073e3b7(c); return true;
    case 0x73e3d6: fn_0073e3d6(c); return true;
    case 0x73e3ea: fn_0073e3ea(c); return true;
    case 0x73e406: fn_0073e406(c); return true;
    case 0x73e421: fn_0073e421(c); return true;
    case 0x73e42b: fn_0073e42b(c); return true;
    case 0x73e434: fn_0073e434(c); return true;
    case 0x73e447: fn_0073e447(c); return true;
    case 0x73e44e: fn_0073e44e(c); return true;
    case 0x73e467: fn_0073e467(c); return true;
    case 0x73e46b: fn_0073e46b(c); return true;
    case 0x73e47a: fn_0073e47a(c); return true;
    case 0x73e48a: fn_0073e48a(c); return true;
    case 0x73e49d: fn_0073e49d(c); return true;
    case 0x73e4b5: fn_0073e4b5(c); return true;
    case 0x73e4bc: fn_0073e4bc(c); return true;
    case 0x73e4be: fn_0073e4be(c); return true;
    case 0x73e4d0: fn_0073e4d0(c); return true;
    case 0x73e4df: fn_0073e4df(c); return true;
    case 0x73e4e5: fn_0073e4e5(c); return true;
    case 0x73e4f2: fn_0073e4f2(c); return true;
    case 0x73e4f6: fn_0073e4f6(c); return true;
    case 0x73e508: fn_0073e508(c); return true;
    case 0x73e50e: fn_0073e50e(c); return true;
    case 0x73e51f: fn_0073e51f(c); return true;
    case 0x73e52f: fn_0073e52f(c); return true;
    case 0x73e536: fn_0073e536(c); return true;
    case 0x73e549: fn_0073e549(c); return true;
    case 0x73e555: fn_0073e555(c); return true;
    case 0x73e559: fn_0073e559(c); return true;
    case 0x73e55b: fn_0073e55b(c); return true;
    case 0x73e566: fn_0073e566(c); return true;
    case 0x73e56a: fn_0073e56a(c); return true;
    case 0x73e574: fn_0073e574(c); return true;
    case 0x73e578: fn_0073e578(c); return true;
    case 0x73e57c: fn_0073e57c(c); return true;
    case 0x73e584: fn_0073e584(c); return true;
    case 0x73e58b: fn_0073e58b(c); return true;
    case 0x73e595: fn_0073e595(c); return true;
    case 0x73e59d: fn_0073e59d(c); return true;
    case 0x73e5b2: fn_0073e5b2(c); return true;
    case 0x73e5b9: fn_0073e5b9(c); return true;
    case 0x73e5d0: fn_0073e5d0(c); return true;
    case 0x73e5f4: fn_0073e5f4(c); return true;
    case 0x73e5fb: fn_0073e5fb(c); return true;
    case 0x73e604: fn_0073e604(c); return true;
    case 0x73e611: fn_0073e611(c); return true;
    case 0x73e617: fn_0073e617(c); return true;
    case 0x73e620: fn_0073e620(c); return true;
    case 0x73e62a: fn_0073e62a(c); return true;
    case 0x73e634: fn_0073e634(c); return true;
    case 0x73e649: fn_0073e649(c); return true;
    case 0x73e655: fn_0073e655(c); return true;
    case 0x73e65f: fn_0073e65f(c); return true;
    case 0x73e663: fn_0073e663(c); return true;
    case 0x73e66b: fn_0073e66b(c); return true;
    case 0x73e670: fn_0073e670(c); return true;
    case 0x73e672: fn_0073e672(c); return true;
    case 0x73e690: fn_0073e690(c); return true;
    case 0x73e6a0: fn_0073e6a0(c); return true;
    case 0x73e6bf: fn_0073e6bf(c); return true;
    case 0x73e6e2: fn_0073e6e2(c); return true;
    case 0x73e6ef: fn_0073e6ef(c); return true;
    case 0x73e6f0: fn_0073e6f0(c); return true;
    case 0x73e6fe: fn_0073e6fe(c); return true;
    case 0x73e707: fn_0073e707(c); return true;
    case 0x73e710: fn_0073e710(c); return true;
    case 0x73e733: fn_0073e733(c); return true;
    case 0x73e74b: fn_0073e74b(c); return true;
    case 0x73e770: fn_0073e770(c); return true;
    case 0x73e778: fn_0073e778(c); return true;
    case 0x73e77f: fn_0073e77f(c); return true;
    case 0x73e785: fn_0073e785(c); return true;
    case 0x73e788: fn_0073e788(c); return true;
    case 0x73e790: fn_0073e790(c); return true;
    case 0x73e7b1: fn_0073e7b1(c); return true;
    case 0x73e7c2: fn_0073e7c2(c); return true;
    case 0x73e7c9: fn_0073e7c9(c); return true;
    case 0x73e7cb: fn_0073e7cb(c); return true;
    case 0x73e7e0: fn_0073e7e0(c); return true;
    case 0x73e800: fn_0073e800(c); return true;
    case 0x73e81d: fn_0073e81d(c); return true;
    case 0x73e82f: fn_0073e82f(c); return true;
    case 0x73e836: fn_0073e836(c); return true;
    case 0x73e845: fn_0073e845(c); return true;
    case 0x73e860: fn_0073e860(c); return true;
    case 0x73e869: fn_0073e869(c); return true;
    case 0x73e874: fn_0073e874(c); return true;
    case 0x73e878: fn_0073e878(c); return true;
    case 0x73e879: fn_0073e879(c); return true;
    case 0x73e880: fn_0073e880(c); return true;
    case 0x73e88a: fn_0073e88a(c); return true;
    case 0x73e8a0: fn_0073e8a0(c); return true;
    case 0x73e8b0: fn_0073e8b0(c); return true;
    case 0x73e8be: fn_0073e8be(c); return true;
    case 0x73e8c2: fn_0073e8c2(c); return true;
    case 0x73e8d0: fn_0073e8d0(c); return true;
    case 0x73e8de: fn_0073e8de(c); return true;
    case 0x73e8ec: fn_0073e8ec(c); return true;
    case 0x73e8fa: fn_0073e8fa(c); return true;
    case 0x73e901: fn_0073e901(c); return true;
    case 0x73e910: fn_0073e910(c); return true;
    case 0x73e924: fn_0073e924(c); return true;
    case 0x73e92e: fn_0073e92e(c); return true;
    case 0x73e933: fn_0073e933(c); return true;
    case 0x73e943: fn_0073e943(c); return true;
    case 0x73e94b: fn_0073e94b(c); return true;
    case 0x73e950: fn_0073e950(c); return true;
    case 0x73e960: fn_0073e960(c); return true;
    case 0x73e996: fn_0073e996(c); return true;
    case 0x73e9a0: fn_0073e9a0(c); return true;
    case 0x73e9a4: fn_0073e9a4(c); return true;
    case 0x73e9a8: fn_0073e9a8(c); return true;
    case 0x73e9b0: fn_0073e9b0(c); return true;
    case 0x73e9ba: fn_0073e9ba(c); return true;
    case 0x73e9c9: fn_0073e9c9(c); return true;
    case 0x73e9e0: fn_0073e9e0(c); return true;
    case 0x73ea09: fn_0073ea09(c); return true;
    case 0x73ea1e: fn_0073ea1e(c); return true;
    case 0x73ea3b: fn_0073ea3b(c); return true;
    case 0x73ea3d: fn_0073ea3d(c); return true;
    case 0x73ea4f: fn_0073ea4f(c); return true;
    case 0x73ea53: fn_0073ea53(c); return true;
    case 0x73ea5d: fn_0073ea5d(c); return true;
    case 0x73ea61: fn_0073ea61(c); return true;
    case 0x73ea65: fn_0073ea65(c); return true;
    case 0x73ea6d: fn_0073ea6d(c); return true;
    case 0x73ea77: fn_0073ea77(c); return true;
    case 0x73ea83: fn_0073ea83(c); return true;
    case 0x73ea85: fn_0073ea85(c); return true;
    case 0x73ea8b: fn_0073ea8b(c); return true;
    case 0x73eaa3: fn_0073eaa3(c); return true;
    case 0x73eab9: fn_0073eab9(c); return true;
    case 0x73eabd: fn_0073eabd(c); return true;
    case 0x73eac5: fn_0073eac5(c); return true;
    case 0x73eac9: fn_0073eac9(c); return true;
    case 0x73eacd: fn_0073eacd(c); return true;
    case 0x73ead5: fn_0073ead5(c); return true;
    case 0x73eadd: fn_0073eadd(c); return true;
    case 0x73eae3: fn_0073eae3(c); return true;
    case 0x73eaef: fn_0073eaef(c); return true;
    case 0x73eaf3: fn_0073eaf3(c); return true;
    case 0x73eafb: fn_0073eafb(c); return true;
    case 0x73eaff: fn_0073eaff(c); return true;
    case 0x73eb03: fn_0073eb03(c); return true;
    case 0x73eb0b: fn_0073eb0b(c); return true;
    case 0x73eb13: fn_0073eb13(c); return true;
    case 0x73eb19: fn_0073eb19(c); return true;
    case 0x73eb25: fn_0073eb25(c); return true;
    case 0x73eb29: fn_0073eb29(c); return true;
    case 0x73eb31: fn_0073eb31(c); return true;
    case 0x73eb35: fn_0073eb35(c); return true;
    case 0x73eb39: fn_0073eb39(c); return true;
    case 0x73eb41: fn_0073eb41(c); return true;
    case 0x73eb49: fn_0073eb49(c); return true;
    case 0x73eb4f: fn_0073eb4f(c); return true;
    case 0x73eb5b: fn_0073eb5b(c); return true;
    case 0x73eb5f: fn_0073eb5f(c); return true;
    case 0x73eb67: fn_0073eb67(c); return true;
    case 0x73eb6b: fn_0073eb6b(c); return true;
    case 0x73eb6f: fn_0073eb6f(c); return true;
    case 0x73eb77: fn_0073eb77(c); return true;
    case 0x73eb7f: fn_0073eb7f(c); return true;
    case 0x73eb85: fn_0073eb85(c); return true;
    case 0x73eb91: fn_0073eb91(c); return true;
    case 0x73eb95: fn_0073eb95(c); return true;
    case 0x73eb9d: fn_0073eb9d(c); return true;
    case 0x73eba1: fn_0073eba1(c); return true;
    case 0x73eba5: fn_0073eba5(c); return true;
    case 0x73ebad: fn_0073ebad(c); return true;
    case 0x73ebb5: fn_0073ebb5(c); return true;
    case 0x73ebbb: fn_0073ebbb(c); return true;
    case 0x73ebc7: fn_0073ebc7(c); return true;
    case 0x73ebcb: fn_0073ebcb(c); return true;
    case 0x73ebd3: fn_0073ebd3(c); return true;
    case 0x73ebd7: fn_0073ebd7(c); return true;
    case 0x73ebdb: fn_0073ebdb(c); return true;
    case 0x73ebe3: fn_0073ebe3(c); return true;
    case 0x73ebeb: fn_0073ebeb(c); return true;
    case 0x73ebf1: fn_0073ebf1(c); return true;
    case 0x73ec00: fn_0073ec00(c); return true;
    case 0x73ec0c: fn_0073ec0c(c); return true;
    case 0x73ec10: fn_0073ec10(c); return true;
    case 0x73ec5c: fn_0073ec5c(c); return true;
    case 0x73ec6a: fn_0073ec6a(c); return true;
    case 0x73ec75: fn_0073ec75(c); return true;
    case 0x73ec8a: fn_0073ec8a(c); return true;
    case 0x73eca5: fn_0073eca5(c); return true;
    case 0x73ed40: fn_0073ed40(c); return true;
    case 0x73ed74: fn_0073ed74(c); return true;
    case 0x73ed7b: fn_0073ed7b(c); return true;
    case 0x73ed93: fn_0073ed93(c); return true;
    case 0x73eda0: fn_0073eda0(c); return true;
    case 0x73eda5: fn_0073eda5(c); return true;
    case 0x73eda6: fn_0073eda6(c); return true;
    case 0x73edad: fn_0073edad(c); return true;
    case 0x73edb7: fn_0073edb7(c); return true;
    case 0x73edbb: fn_0073edbb(c); return true;
    case 0x73edc5: fn_0073edc5(c); return true;
    case 0x73edc9: fn_0073edc9(c); return true;
    case 0x73edcd: fn_0073edcd(c); return true;
    case 0x73edd5: fn_0073edd5(c); return true;
    case 0x73eddd: fn_0073eddd(c); return true;
    case 0x73ede7: fn_0073ede7(c); return true;
    case 0x73eded: fn_0073eded(c); return true;
    case 0x73edf2: fn_0073edf2(c); return true;
    case 0x73edfd: fn_0073edfd(c); return true;
    case 0x73ee22: fn_0073ee22(c); return true;
    case 0x73ee3d: fn_0073ee3d(c); return true;
    case 0x73ee50: fn_0073ee50(c); return true;
    case 0x73ee56: fn_0073ee56(c); return true;
    case 0x73ee70: fn_0073ee70(c); return true;
    case 0x73ee91: fn_0073ee91(c); return true;
    case 0x73eea6: fn_0073eea6(c); return true;
    case 0x73eead: fn_0073eead(c); return true;
    case 0x73eebf: fn_0073eebf(c); return true;
    case 0x73eec1: fn_0073eec1(c); return true;
    case 0x73ef08: fn_0073ef08(c); return true;
    case 0x73ef12: fn_0073ef12(c); return true;
    case 0x73ef1c: fn_0073ef1c(c); return true;
    case 0x73ef24: fn_0073ef24(c); return true;
    case 0x73ef2d: fn_0073ef2d(c); return true;
    case 0x73ef31: fn_0073ef31(c); return true;
    case 0x73ef39: fn_0073ef39(c); return true;
    case 0x73ef4b: fn_0073ef4b(c); return true;
    case 0x73ef60: fn_0073ef60(c); return true;
    case 0x73ef68: fn_0073ef68(c); return true;
    case 0x73ef6f: fn_0073ef6f(c); return true;
    case 0x73ef75: fn_0073ef75(c); return true;
    case 0x73ef78: fn_0073ef78(c); return true;
    case 0x73ef80: fn_0073ef80(c); return true;
    case 0x73efbb: fn_0073efbb(c); return true;
    case 0x73f00b: fn_0073f00b(c); return true;
    case 0x73f020: fn_0073f020(c); return true;
    case 0x73f030: fn_0073f030(c); return true;
    case 0x73f037: fn_0073f037(c); return true;
    case 0x73f042: fn_0073f042(c); return true;
    case 0x73f050: fn_0073f050(c); return true;
    case 0x73f057: fn_0073f057(c); return true;
    case 0x73f05d: fn_0073f05d(c); return true;
    case 0x73f061: fn_0073f061(c); return true;
    case 0x73f062: fn_0073f062(c); return true;
    case 0x73f06a: fn_0073f06a(c); return true;
    case 0x73f075: fn_0073f075(c); return true;
    case 0x73f07b: fn_0073f07b(c); return true;
    case 0x73f08a: fn_0073f08a(c); return true;
    case 0x73f091: fn_0073f091(c); return true;
    case 0x73f0a2: fn_0073f0a2(c); return true;
    case 0x73f0aa: fn_0073f0aa(c); return true;
    case 0x73f0b0: fn_0073f0b0(c); return true;
    case 0x73f0bc: fn_0073f0bc(c); return true;
    case 0x73f0c3: fn_0073f0c3(c); return true;
    case 0x73f0d4: fn_0073f0d4(c); return true;
    case 0x73f0d8: fn_0073f0d8(c); return true;
    case 0x73f0da: fn_0073f0da(c); return true;
    case 0x73f0ea: fn_0073f0ea(c); return true;
    case 0x73f0f8: fn_0073f0f8(c); return true;
    case 0x73f0fc: fn_0073f0fc(c); return true;
    case 0x73f106: fn_0073f106(c); return true;
    case 0x73f10a: fn_0073f10a(c); return true;
    case 0x73f10e: fn_0073f10e(c); return true;
    case 0x73f116: fn_0073f116(c); return true;
    case 0x73f122: fn_0073f122(c); return true;
    case 0x73f12c: fn_0073f12c(c); return true;
    case 0x73f136: fn_0073f136(c); return true;
    case 0x73f13c: fn_0073f13c(c); return true;
    case 0x73f13f: fn_0073f13f(c); return true;
    case 0x73f14b: fn_0073f14b(c); return true;
    case 0x73f15b: fn_0073f15b(c); return true;
    case 0x73f182: fn_0073f182(c); return true;
    case 0x73f190: fn_0073f190(c); return true;
    case 0x73f1a0: fn_0073f1a0(c); return true;
    case 0x73f1bb: fn_0073f1bb(c); return true;
    case 0x73f1d0: fn_0073f1d0(c); return true;
    case 0x73f1eb: fn_0073f1eb(c); return true;
    case 0x73f1f3: fn_0073f1f3(c); return true;
    case 0x73f1fd: fn_0073f1fd(c); return true;
    case 0x73f222: fn_0073f222(c); return true;
    case 0x73f248: fn_0073f248(c); return true;
    case 0x73f250: fn_0073f250(c); return true;
    case 0x73f256: fn_0073f256(c); return true;
    case 0x73f25f: fn_0073f25f(c); return true;
    case 0x73f264: fn_0073f264(c); return true;
    case 0x73f26b: fn_0073f26b(c); return true;
    case 0x73f26e: fn_0073f26e(c); return true;
    case 0x73f276: fn_0073f276(c); return true;
    case 0x73f2a2: fn_0073f2a2(c); return true;
    case 0x73f2a4: fn_0073f2a4(c); return true;
    case 0x73f2ae: fn_0073f2ae(c); return true;
    case 0x73f2b7: fn_0073f2b7(c); return true;
    case 0x73f2d7: fn_0073f2d7(c); return true;
    case 0x73f2fc: fn_0073f2fc(c); return true;
    case 0x73f321: fn_0073f321(c); return true;
    case 0x73f355: fn_0073f355(c); return true;
    case 0x73f371: fn_0073f371(c); return true;
    case 0x73f377: fn_0073f377(c); return true;
    case 0x73f37f: fn_0073f37f(c); return true;
    case 0x73f387: fn_0073f387(c); return true;
    case 0x73f38d: fn_0073f38d(c); return true;
    case 0x73f3a0: fn_0073f3a0(c); return true;
    case 0x73f3c6: fn_0073f3c6(c); return true;
    case 0x73f3de: fn_0073f3de(c); return true;
    case 0x73f3e5: fn_0073f3e5(c); return true;
    case 0x73f3f7: fn_0073f3f7(c); return true;
    case 0x73f3f9: fn_0073f3f9(c); return true;
    case 0x73f42a: fn_0073f42a(c); return true;
    case 0x73f471: fn_0073f471(c); return true;
    case 0x73f47b: fn_0073f47b(c); return true;
    case 0x73f485: fn_0073f485(c); return true;
    case 0x73f490: fn_0073f490(c); return true;
    case 0x73f49a: fn_0073f49a(c); return true;
    case 0x73f4a3: fn_0073f4a3(c); return true;
    case 0x73f4a7: fn_0073f4a7(c); return true;
    case 0x73f4af: fn_0073f4af(c); return true;
    case 0x73f4c3: fn_0073f4c3(c); return true;
    case 0x73f4db: fn_0073f4db(c); return true;
    case 0x73f4ef: fn_0073f4ef(c); return true;
    case 0x73f510: fn_0073f510(c); return true;
    case 0x73f51c: fn_0073f51c(c); return true;
    case 0x73f527: fn_0073f527(c); return true;
    case 0x73f53a: fn_0073f53a(c); return true;
    case 0x73f548: fn_0073f548(c); return true;
    case 0x73f555: fn_0073f555(c); return true;
    case 0x73f560: fn_0073f560(c); return true;
    case 0x73f568: fn_0073f568(c); return true;
    case 0x73f580: fn_0073f580(c); return true;
    case 0x73f5a3: fn_0073f5a3(c); return true;
    case 0x73f5b9: fn_0073f5b9(c); return true;
    case 0x73f5c0: fn_0073f5c0(c); return true;
    case 0x73f5c7: fn_0073f5c7(c); return true;
    case 0x73f5cf: fn_0073f5cf(c); return true;
    case 0x73f5d4: fn_0073f5d4(c); return true;
    case 0x73f5db: fn_0073f5db(c); return true;
    case 0x73f5e7: fn_0073f5e7(c); return true;
    case 0x73f5f2: fn_0073f5f2(c); return true;
    case 0x73f5f6: fn_0073f5f6(c); return true;
    case 0x73f610: fn_0073f610(c); return true;
    case 0x73f622: fn_0073f622(c); return true;
    case 0x73f640: fn_0073f640(c); return true;
    case 0x73f64b: fn_0073f64b(c); return true;
    case 0x73f651: fn_0073f651(c); return true;
    case 0x73f65b: fn_0073f65b(c); return true;
    case 0x73f663: fn_0073f663(c); return true;
    case 0x73f668: fn_0073f668(c); return true;
    case 0x73f670: fn_0073f670(c); return true;
    case 0x73f677: fn_0073f677(c); return true;
    case 0x73f683: fn_0073f683(c); return true;
    case 0x73f68e: fn_0073f68e(c); return true;
    case 0x73f692: fn_0073f692(c); return true;
    case 0x73f6a0: fn_0073f6a0(c); return true;
    case 0x73f6b3: fn_0073f6b3(c); return true;
    case 0x73f6be: fn_0073f6be(c); return true;
    case 0x73f740: fn_0073f740(c); return true;
    case 0x73f753: fn_0073f753(c); return true;
    case 0x73f758: fn_0073f758(c); return true;
    case 0x73f75b: fn_0073f75b(c); return true;
    case 0x73f760: fn_0073f760(c); return true;
    case 0x73f76e: fn_0073f76e(c); return true;
    case 0x73f779: fn_0073f779(c); return true;
    case 0x73f780: fn_0073f780(c); return true;
    case 0x73f78e: fn_0073f78e(c); return true;
    case 0x73f792: fn_0073f792(c); return true;
    case 0x73f797: fn_0073f797(c); return true;
    case 0x73f7a0: fn_0073f7a0(c); return true;
    case 0x73f7aa: fn_0073f7aa(c); return true;
    case 0x73f7ae: fn_0073f7ae(c); return true;
    case 0x73f7ba: fn_0073f7ba(c); return true;
    case 0x73f7c4: fn_0073f7c4(c); return true;
    case 0x73f7d1: fn_0073f7d1(c); return true;
    case 0x73f7f0: fn_0073f7f0(c); return true;
    case 0x73f7f8: fn_0073f7f8(c); return true;
    case 0x73f7ff: fn_0073f7ff(c); return true;
    case 0x73f805: fn_0073f805(c); return true;
    case 0x73f808: fn_0073f808(c); return true;
    case 0x73f810: fn_0073f810(c); return true;
    case 0x73f836: fn_0073f836(c); return true;
    case 0x73f848: fn_0073f848(c); return true;
    case 0x73f84d: fn_0073f84d(c); return true;
    case 0x73f86d: fn_0073f86d(c); return true;
    case 0x73f87c: fn_0073f87c(c); return true;
    case 0x73f884: fn_0073f884(c); return true;
    case 0x73f88b: fn_0073f88b(c); return true;
    case 0x73f89b: fn_0073f89b(c); return true;
    case 0x73f8a5: fn_0073f8a5(c); return true;
    case 0x73f8c6: fn_0073f8c6(c); return true;
    case 0x73f8cd: fn_0073f8cd(c); return true;
    case 0x73f8e0: fn_0073f8e0(c); return true;
    case 0x73f8ed: fn_0073f8ed(c); return true;
    case 0x73f8ef: fn_0073f8ef(c); return true;
    case 0x73f8f1: fn_0073f8f1(c); return true;
    case 0x73f8fd: fn_0073f8fd(c); return true;
    case 0x73f905: fn_0073f905(c); return true;
    case 0x73f918: fn_0073f918(c); return true;
    case 0x73f921: fn_0073f921(c); return true;
    case 0x73f940: fn_0073f940(c); return true;
    case 0x73f951: fn_0073f951(c); return true;
    case 0x73f968: fn_0073f968(c); return true;
    case 0x73f976: fn_0073f976(c); return true;
    case 0x73f983: fn_0073f983(c); return true;
    case 0x73f991: fn_0073f991(c); return true;
    case 0x73f9a4: fn_0073f9a4(c); return true;
    case 0x73f9b2: fn_0073f9b2(c); return true;
    case 0x73f9bf: fn_0073f9bf(c); return true;
    case 0x73f9d0: fn_0073f9d0(c); return true;
    case 0x73f9e3: fn_0073f9e3(c); return true;
    case 0x73fa60: fn_0073fa60(c); return true;
    case 0x73fa68: fn_0073fa68(c); return true;
    case 0x73fa77: fn_0073fa77(c); return true;
    case 0x73fa7c: fn_0073fa7c(c); return true;
    case 0x73fa90: fn_0073fa90(c); return true;
    case 0x73fab1: fn_0073fab1(c); return true;
    case 0x73fac6: fn_0073fac6(c); return true;
    case 0x73facd: fn_0073facd(c); return true;
    case 0x73fadc: fn_0073fadc(c); return true;
    case 0x73fade: fn_0073fade(c); return true;
    case 0x73faf3: fn_0073faf3(c); return true;
    case 0x73fb10: fn_0073fb10(c); return true;
    case 0x73fb1f: fn_0073fb1f(c); return true;
    case 0x73fb2a: fn_0073fb2a(c); return true;
    case 0x73fb3d: fn_0073fb3d(c); return true;
    case 0x73fb4b: fn_0073fb4b(c); return true;
    case 0x73fb58: fn_0073fb58(c); return true;
    case 0x73fb66: fn_0073fb66(c); return true;
    case 0x73fb79: fn_0073fb79(c); return true;
    case 0x73fb87: fn_0073fb87(c); return true;
    case 0x73fb94: fn_0073fb94(c); return true;
    case 0x73fba0: fn_0073fba0(c); return true;
    case 0x73fbac: fn_0073fbac(c); return true;
    case 0x73fbb3: fn_0073fbb3(c); return true;
    case 0x73fbb7: fn_0073fbb7(c); return true;
    case 0x73fbbe: fn_0073fbbe(c); return true;
    case 0x73fbc5: fn_0073fbc5(c); return true;
    case 0x73fbd0: fn_0073fbd0(c); return true;
    case 0x73fbd6: fn_0073fbd6(c); return true;
    case 0x73fbe0: fn_0073fbe0(c); return true;
    case 0x73fbee: fn_0073fbee(c); return true;
    case 0x73fbf8: fn_0073fbf8(c); return true;
    case 0x73fbfc: fn_0073fbfc(c); return true;
    case 0x73fc04: fn_0073fc04(c); return true;
    case 0x73fc19: fn_0073fc19(c); return true;
    case 0x73fcd0: fn_0073fcd0(c); return true;
    case 0x73fcd7: fn_0073fcd7(c); return true;
    case 0x73fce1: fn_0073fce1(c); return true;
    case 0x73fcf0: fn_0073fcf0(c); return true;
    case 0x73fcf7: fn_0073fcf7(c); return true;
    case 0x73fcfe: fn_0073fcfe(c); return true;
    case 0x73fd08: fn_0073fd08(c); return true;
    case 0x73fd0f: fn_0073fd0f(c); return true;
    case 0x73fd16: fn_0073fd16(c); return true;
    case 0x73fd19: fn_0073fd19(c); return true;
    case 0x73fd20: fn_0073fd20(c); return true;
    case 0x73fd27: fn_0073fd27(c); return true;
    case 0x73fd2e: fn_0073fd2e(c); return true;
    case 0x73fd38: fn_0073fd38(c); return true;
    case 0x73fd3b: fn_0073fd3b(c); return true;
    case 0x73fe30: fn_0073fe30(c); return true;
    case 0x73fe40: fn_0073fe40(c); return true;
    case 0x73fe42: fn_0073fe42(c); return true;
    case 0x73fe47: fn_0073fe47(c); return true;
    case 0x73fe4f: fn_0073fe4f(c); return true;
    case 0x73fe5e: fn_0073fe5e(c); return true;
    case 0x73fe66: fn_0073fe66(c); return true;
    case 0x73fe69: fn_0073fe69(c); return true;
    case 0x73fe80: fn_0073fe80(c); return true;
    case 0x73fe84: fn_0073fe84(c); return true;
    case 0x73ff80: fn_0073ff80(c); return true;
    case 0x73ff92: fn_0073ff92(c); return true;
    case 0x73ff99: fn_0073ff99(c); return true;
    case 0x73ffa4: fn_0073ffa4(c); return true;
    case 0x73ffaa: fn_0073ffaa(c); return true;
    case 0x73ffbe: fn_0073ffbe(c); return true;
    case 0x73ffcb: fn_0073ffcb(c); return true;
    case 0x73ffd1: fn_0073ffd1(c); return true;
    case 0x73ffe5: fn_0073ffe5(c); return true;
    case 0x73ffec: fn_0073ffec(c); return true;
    case 0x73fff9: fn_0073fff9(c); return true;
    case 0x73ffff: fn_0073ffff(c); return true;
    default: return false;
    }
}
