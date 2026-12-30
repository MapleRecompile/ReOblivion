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
__attribute__((noinline)) void fn_004c5098(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004c5098 MOV EAX,dword ptr [EDI] */
    {   /* 004c509a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004c509c MOV ECX,EDI */
    {   /* 004c509e CALL dword ptr [EAX + 0x194] */
        uint32_t t_ = rd32((c->r[0] + 0x194u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c50a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c509eu; recomp_jump(c, 0x4c50a4u); return;
}
__attribute__((noinline)) void fn_004c50a4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x44u);  /* 004c50a4 LEA ECX,dword ptr [EDI + 0x44] */
    {   /* 004c50a7 CALL 0x41ec20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c50acu);
        recomp_call(c, 0x41ec20u);
    }
    c->eip = 0x4c50a7u; recomp_jump(c, 0x4c50acu); return;
}
__attribute__((noinline)) void fn_004c50ac(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004c50ac MOV ESI,EAX */
    {   /* 004c50ae TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c50b0u; recomp_jump(c, 0x4c50f5u); return; }  /* 004c50b0 JE 0x4c50f5 */
    c->eip = 0x4c50b0u; recomp_jump(c, 0x4c50b2u); return;
}
__attribute__((noinline)) void fn_004c50b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004c50b2 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004c50b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c50b7u; recomp_jump(c, 0x4c50beu); return; }  /* 004c50b7 JNE 0x4c50be */
    c->eip = 0x4c50b7u; recomp_jump(c, 0x4c50b9u); return;
}
__attribute__((noinline)) void fn_004c50b9(X86 *RECOMP_CTX c) {
    {   /* 004c50b9 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4c50bcu; recomp_jump(c, 0x4c50f5u); return; }  /* 004c50bc JE 0x4c50f5 */
    c->eip = 0x4c50bcu; recomp_jump(c, 0x4c50beu); return;
}
__attribute__((noinline)) void fn_004c50be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004c50be MOV ECX,dword ptr [ESI] */
    {   /* 004c50c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c50c2 ADD ECX,0x44 */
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
    {   /* 004c50c5 CALL 0x41eb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c50cau);
        recomp_call(c, 0x41eb80u);
    }
    c->eip = 0x4c50c5u; recomp_jump(c, 0x4c50cau); return;
}
__attribute__((noinline)) void fn_004c50ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004c50ca MOV ECX,dword ptr [ESI] */
    {   /* 004c50cc CALL 0x4ce480 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c50d1u);
        recomp_call(c, 0x4ce480u);
    }
    c->eip = 0x4c50ccu; recomp_jump(c, 0x4c50d1u); return;
}
__attribute__((noinline)) void fn_004c50d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004c50d1 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004c50d4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c50d6u; recomp_jump(c, 0x4c50edu); return; }  /* 004c50d6 JE 0x4c50ed */
    c->eip = 0x4c50d6u; recomp_jump(c, 0x4c50d8u); return;
}
__attribute__((noinline)) void fn_004c50d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 004c50d8 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 004c50db MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 004c50de MOV EDX,dword ptr [EAX] */
    {   /* 004c50e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 004c50e1 MOV dword ptr [ESI],EDX */
    {   /* 004c50e3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c50e8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4c50e3u; recomp_jump(c, 0x4c50e8u); return;
}
__attribute__((noinline)) void fn_004c50e8(X86 *RECOMP_CTX c) {
    {   /* 004c50e8 ADD ESP,0x4 */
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
    c->eip = 0x4c50ebu; recomp_jump(c, 0x4c50b2u); return;  /* 004c50eb JMP 0x4c50b2 */
}
__attribute__((noinline)) void fn_004c50ed(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 004c50ed MOV dword ptr [ESI],0x0 */
    c->eip = 0x4c50f3u; recomp_jump(c, 0x4c50b2u); return;  /* 004c50f3 JMP 0x4c50b2 */
}
__attribute__((noinline)) void fn_004c50f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004c50f5 MOV EAX,dword ptr [EDI] */
    {   /* 004c50f7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004c50f9 MOV ECX,EDI */
    {   /* 004c50fb CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c50feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c50fbu; recomp_jump(c, 0x4c50feu); return;
}
__attribute__((noinline)) void fn_004c50fe(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004c50fe MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x4c5102u; recomp_jump(c, 0x4c5030u); return;  /* 004c5102 JMP 0x4c5030 */
}
__attribute__((noinline)) void fn_004c5110(X86 *RECOMP_CTX c) {
    {   /* 004c5110 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5112 PUSH 0x97aeb3 */
        uint32_t v_ = 0x97aeb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004c5117 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004c511d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004c511e MOV dword ptr FS:[0x0],ESP */
    {   /* 004c5125 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[1];  /* 004c5126 MOV EAX,ECX */
    {   /* 004c5128 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = 0x1u;  /* 004c512a MOV EDX,0x1 */
    wr32(c->r[0], (uint32_t)(0xa01980u));  /* 004c512f MOV dword ptr [EAX],0xa01980 */
    wr16((c->r[0] + 0x8u), (uint16_t)((uint16_t)c->r[1]));  /* 004c5135 MOV word ptr [EAX + 0x8],CX */
    wr16((c->r[0] + 0xeu), (uint16_t)((uint16_t)c->r[2]));  /* 004c5139 MOV word ptr [EAX + 0xe],DX */
    wr16((c->r[0] + 0xau), (uint16_t)((uint16_t)c->r[1]));  /* 004c513d MOV word ptr [EAX + 0xa],CX */
    wr16((c->r[0] + 0xcu), (uint16_t)((uint16_t)c->r[1]));  /* 004c5141 MOV word ptr [EAX + 0xc],CX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 004c5145 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(0xa01980u));  /* 004c5148 MOV dword ptr [EAX + 0x10],0xa01980 */
    wr16((c->r[0] + 0x18u), (uint16_t)((uint16_t)c->r[1]));  /* 004c514f MOV word ptr [EAX + 0x18],CX */
    wr16((c->r[0] + 0x1eu), (uint16_t)((uint16_t)c->r[2]));  /* 004c5153 MOV word ptr [EAX + 0x1e],DX */
    wr16((c->r[0] + 0x1au), (uint16_t)((uint16_t)c->r[1]));  /* 004c5157 MOV word ptr [EAX + 0x1a],CX */
    wr16((c->r[0] + 0x1cu), (uint16_t)((uint16_t)c->r[1]));  /* 004c515b MOV word ptr [EAX + 0x1c],CX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 004c515f MOV dword ptr [EAX + 0x14],ECX */
    wr16((c->r[0] + 0x28u), (uint16_t)((uint16_t)c->r[1]));  /* 004c5162 MOV word ptr [EAX + 0x28],CX */
    wr16((c->r[0] + 0x2au), (uint16_t)((uint16_t)c->r[1]));  /* 004c5166 MOV word ptr [EAX + 0x2a],CX */
    wr16((c->r[0] + 0x2cu), (uint16_t)((uint16_t)c->r[1]));  /* 004c516a MOV word ptr [EAX + 0x2c],CX */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[1]));  /* 004c516e MOV dword ptr [EAX + 0x24],ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 004c5171 MOV ECX,dword ptr [ESP + 0x4] */
    wr32((c->r[0] + 0x20u), (uint32_t)(0xa01980u));  /* 004c5175 MOV dword ptr [EAX + 0x20],0xa01980 */
    wr16((c->r[0] + 0x2eu), (uint16_t)((uint16_t)c->r[2]));  /* 004c517c MOV word ptr [EAX + 0x2e],DX */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004c5180 MOV dword ptr FS:[0x0],ECX */
    {   /* 004c5187 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004c518a RET */
}
__attribute__((noinline)) void fn_004c5190(X86 *RECOMP_CTX c) {
    {   /* 004c5190 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5191 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004c5192 MOV EBX,ECX */
    {   /* 004c5194 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5195 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c5196 MOV ECX,0xadb200 */
    {   /* 004c519b XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004c519d CALL 0x48f9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c51a2u);
        recomp_call(c, 0x48f9d0u);
    }
    c->eip = 0x4c519du; recomp_jump(c, 0x4c51a2u); return;
}
__attribute__((noinline)) void fn_004c51a2(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x48u);  /* 004c51a2 LEA ESI,dword ptr [EBX + 0x48] */
    {   /* 004c51a5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c51a7u; recomp_jump(c, 0x4c51e4u); return; }  /* 004c51a7 JE 0x4c51e4 */
    c->eip = 0x4c51a7u; recomp_jump(c, 0x4c51a9u); return;
}
__attribute__((noinline)) void fn_004c51a9(X86 *RECOMP_CTX c) {
    {   /* 004c51a9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[3];  /* 004c51aa LEA EBX,dword ptr [EBX] */
    c->eip = 0x4c51aau; recomp_jump(c, 0x4c51b0u); return;
}
__attribute__((noinline)) void fn_004c51b0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 004c51b0 MOV EDI,dword ptr [ESI] */
    {   /* 004c51b2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c51b4u; recomp_jump(c, 0x4c51c8u); return; }  /* 004c51b4 JE 0x4c51c8 */
    c->eip = 0x4c51b4u; recomp_jump(c, 0x4c51b6u); return;
}
__attribute__((noinline)) void fn_004c51b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004c51b6 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004c51b8 MOV ECX,EDI */
    {   /* 004c51ba CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c51c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c51bau; recomp_jump(c, 0x4c51c0u); return;
}
__attribute__((noinline)) void fn_004c51c0(X86 *RECOMP_CTX c) {
    {   /* 004c51c0 CMP EAX,dword ptr [0xad76c4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad76c4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c51c6u; recomp_jump(c, 0x4c51e1u); return; }  /* 004c51c6 JE 0x4c51e1 */
    c->eip = 0x4c51c6u; recomp_jump(c, 0x4c51c8u); return;
}
__attribute__((noinline)) void fn_004c51c8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004c51c8 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 004c51cb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c51cdu; recomp_jump(c, 0x4c51b0u); return; }  /* 004c51cd JNE 0x4c51b0 */
    c->eip = 0x4c51cdu; recomp_jump(c, 0x4c51cfu); return;
}
__attribute__((noinline)) void fn_004c51cf(X86 *RECOMP_CTX c) {
    {   /* 004c51cf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004c51d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c51d1 MOV ECX,0xadb200 */
    {   /* 004c51d6 CALL 0x48fa80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c51dbu);
        recomp_call(c, 0x48fa80u);
    }
    c->eip = 0x4c51d6u; recomp_jump(c, 0x4c51dbu); return;
}
__attribute__((noinline)) void fn_004c51db(X86 *RECOMP_CTX c) {
    {   /* 004c51db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 004c51dc MOV EAX,EBP */
    {   /* 004c51de POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004c51df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004c51e0 RET */
}
__attribute__((noinline)) void fn_004c51e1(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[7];  /* 004c51e1 MOV EBP,EDI */
    {   /* 004c51e3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4c51e3u; recomp_jump(c, 0x4c51e4u); return;
}
__attribute__((noinline)) void fn_004c51e4(X86 *RECOMP_CTX c) {
    {   /* 004c51e4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c51e5 MOV ECX,0xadb200 */
    {   /* 004c51ea CALL 0x48fa80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c51efu);
        recomp_call(c, 0x48fa80u);
    }
    c->eip = 0x4c51eau; recomp_jump(c, 0x4c51efu); return;
}
__attribute__((noinline)) void fn_004c51ef(X86 *RECOMP_CTX c) {
    {   /* 004c51ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 004c51f0 MOV EAX,EBP */
    {   /* 004c51f2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004c51f3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004c51f4 RET */
}
__attribute__((noinline)) void fn_004c5200(X86 *RECOMP_CTX c) {
    {   /* 004c5200 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5201 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 004c5202 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 004c5206 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 004c5208 MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x4c520au; recomp_jump(c, 0x4c52b3u); return; }  /* 004c520a JE 0x4c52b3 */
    c->eip = 0x4c520au; recomp_jump(c, 0x4c5210u); return;
}
__attribute__((noinline)) void fn_004c5210(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 004c5210 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 004c5213 MOV ECX,EBP */
    {   /* 004c5215 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c521bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c5215u; recomp_jump(c, 0x4c521bu); return;
}
__attribute__((noinline)) void fn_004c521b(X86 *RECOMP_CTX c) {
    {   /* 004c521b CMP EAX,dword ptr [0xad76c4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad76c4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c5221u; recomp_jump(c, 0x4c52b3u); return; }  /* 004c5221 JNE 0x4c52b3 */
    c->eip = 0x4c5221u; recomp_jump(c, 0x4c5227u); return;
}
__attribute__((noinline)) void fn_004c5227(X86 *RECOMP_CTX c) {
    {   /* 004c5227 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5228 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c5229 MOV ECX,0xadb200 */
    {   /* 004c522e CALL 0x48f9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5233u);
        recomp_call(c, 0x48f9d0u);
    }
    c->eip = 0x4c522eu; recomp_jump(c, 0x4c5233u); return;
}
__attribute__((noinline)) void fn_004c5233(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[3] + 0x48u);  /* 004c5233 LEA EDI,dword ptr [EBX + 0x48] */
    {   /* 004c5236 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5238u; recomp_jump(c, 0x4c52a7u); return; }  /* 004c5238 JE 0x4c52a7 */
    c->eip = 0x4c5238u; recomp_jump(c, 0x4c523au); return;
}
__attribute__((noinline)) void fn_004c523a(X86 *RECOMP_CTX c) {
    {   /* 004c523a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4c523bu; recomp_jump(c, 0x4c5240u); return;  /* 004c523b JMP 0x4c5240 */
}
__attribute__((noinline)) void fn_004c5240(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 004c5240 MOV ESI,dword ptr [EDI] */
    {   /* 004c5242 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5244u; recomp_jump(c, 0x4c529fu); return; }  /* 004c5244 JE 0x4c529f */
    c->eip = 0x4c5244u; recomp_jump(c, 0x4c5246u); return;
}
__attribute__((noinline)) void fn_004c5246(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004c5246 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = c->r[0];  /* 004c5249 MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x5u);  /* 004c524b SHR ECX,0x5 */
    {   /* 004c524e TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c5251u; recomp_jump(c, 0x4c529fu); return; }  /* 004c5251 JNE 0x4c529f */
    c->eip = 0x4c5251u; recomp_jump(c, 0x4c5253u); return;
}
__attribute__((noinline)) void fn_004c5253(X86 *RECOMP_CTX c) {
    c->r[0] = shr32_f(c, c->r[0], 0xbu);  /* 004c5253 SHR EAX,0xb */
    {   /* 004c5256 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c5258u; recomp_jump(c, 0x4c529fu); return; }  /* 004c5258 JNE 0x4c529f */
    c->eip = 0x4c5258u; recomp_jump(c, 0x4c525au); return;
}
__attribute__((noinline)) void fn_004c525a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004c525a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004c525c MOV ECX,ESI */
    {   /* 004c525e CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c5264u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c525eu; recomp_jump(c, 0x4c5264u); return;
}
__attribute__((noinline)) void fn_004c5264(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x4u))) & 0xffu);  /* 004c5264 MOV AL,byte ptr [EAX + 0x4] */
    {   /* 004c5267 CMP AL,0x1a */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)((uint8_t)c->r[0]));  /* 004c5269 MOV byte ptr [ESP + 0x14],AL */
    if (c->eflags_zf) { c->eip = 0x4c526du; recomp_jump(c, 0x4c52b8u); return; }  /* 004c526d JE 0x4c52b8 */
    c->eip = 0x4c526du; recomp_jump(c, 0x4c526fu); return;
}
__attribute__((noinline)) void fn_004c526f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004c526f MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004c5273 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5274 CALL 0x463240 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5279u);
        recomp_call(c, 0x463240u);
    }
    c->eip = 0x4c5274u; recomp_jump(c, 0x4c5279u); return;
}
__attribute__((noinline)) void fn_004c5279(X86 *RECOMP_CTX c) {
    {   /* 004c5279 ADD ESP,0x4 */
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
    {   /* 004c527c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4c527cu; recomp_jump(c, 0x4c527eu); return;
}
__attribute__((noinline)) void fn_004c527e(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4c527eu; recomp_jump(c, 0x4c529fu); return; }  /* 004c527e JE 0x4c529f */
    c->eip = 0x4c527eu; recomp_jump(c, 0x4c5280u); return;
}
__attribute__((noinline)) void fn_004c5280(X86 *RECOMP_CTX c) {
    {   /* 004c5280 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5282 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 004c5284 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 004c5287 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c528cu);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x4c5287u; recomp_jump(c, 0x4c528cu); return;
}
__attribute__((noinline)) void fn_004c528c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 004c528c MOVSX ECX,AX */
    {   /* 004c528f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5290 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004c5291 MOV ECX,EBP */
    {   /* 004c5293 CALL 0x4d2c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5298u);
        recomp_call(c, 0x4d2c60u);
    }
    c->eip = 0x4c5293u; recomp_jump(c, 0x4c5298u); return;
}
__attribute__((noinline)) void fn_004c5298(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004c5298 MOV ECX,ESI */
    {   /* 004c529a CALL 0x4d2110 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c529fu);
        recomp_call(c, 0x4d2110u);
    }
    c->eip = 0x4c529au; recomp_jump(c, 0x4c529fu); return;
}
__attribute__((noinline)) void fn_004c529f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 004c529f MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 004c52a2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c52a4u; recomp_jump(c, 0x4c5240u); return; }  /* 004c52a4 JNE 0x4c5240 */
    c->eip = 0x4c52a4u; recomp_jump(c, 0x4c52a6u); return;
}
__attribute__((noinline)) void fn_004c52a6(X86 *RECOMP_CTX c) {
    {   /* 004c52a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4c52a6u; recomp_jump(c, 0x4c52a7u); return;
}
__attribute__((noinline)) void fn_004c52a7(X86 *RECOMP_CTX c) {
    {   /* 004c52a7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c52a8 MOV ECX,0xadb200 */
    {   /* 004c52ad CALL 0x48fa80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c52b2u);
        recomp_call(c, 0x48fa80u);
    }
    c->eip = 0x4c52adu; recomp_jump(c, 0x4c52b2u); return;
}
__attribute__((noinline)) void fn_004c52b2(X86 *RECOMP_CTX c) {
    {   /* 004c52b2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4c52b2u; recomp_jump(c, 0x4c52b3u); return;
}
__attribute__((noinline)) void fn_004c52b3(X86 *RECOMP_CTX c) {
    {   /* 004c52b3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004c52b4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004c52b5 RET 0x4 */
}
__attribute__((noinline)) void fn_004c52b8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004c52b8 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004c52ba MOV ECX,ESI */
    {   /* 004c52bc CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c52c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c52bcu; recomp_jump(c, 0x4c52c2u); return;
}
__attribute__((noinline)) void fn_004c52c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x7cu));  /* 004c52c2 MOV EAX,dword ptr [EAX + 0x7c] */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 004c52c5 SHR EAX,0x1 */
    {   /* 004c52c7 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4c52c9u; recomp_jump(c, 0x4c527eu); return;  /* 004c52c9 JMP 0x4c527e */
}
__attribute__((noinline)) void fn_004c52d0(X86 *RECOMP_CTX c) {
    {   /* 004c52d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c52d2 PUSH 0x97aecb */
        uint32_t v_ = 0x97aecbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004c52d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004c52dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004c52de MOV dword ptr FS:[0x0],ESP */
    {   /* 004c52e5 SUB ESP,0x8 */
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
    {   /* 004c52e8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c52e9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c52ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 004c52eb MOV EBP,ECX */
    {   /* 004c52ed PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[5] + 0x28u);  /* 004c52ee LEA ESI,dword ptr [EBP + 0x28] */
    {   /* 004c52f1 PUSH 0xd */
        uint32_t v_ = 0xdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004c52f3 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 004c52f5 MOV dword ptr [ESP + 0x18],ESI */
    {   /* 004c52f9 CALL 0x41cd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c52feu);
        recomp_call(c, 0x41cd10u);
    }
    c->eip = 0x4c52f9u; recomp_jump(c, 0x4c52feu); return;
}
__attribute__((noinline)) void fn_004c52fe(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004c52fe MOV EBX,EAX */
    {   /* 004c5300 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004c5302 CMP EBX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x4c5304u; recomp_jump(c, 0x4c53cbu); return; }  /* 004c5304 JNE 0x4c53cb */
    c->eip = 0x4c5304u; recomp_jump(c, 0x4c530au); return;
}
__attribute__((noinline)) void fn_004c530a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 004c530a MOV AL,byte ptr [ESP + 0x28] */
    {   /* 004c530e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5310u; recomp_jump(c, 0x4c53ebu); return; }  /* 004c5310 JE 0x4c53eb */
    c->eip = 0x4c5310u; recomp_jump(c, 0x4c5316u); return;
}
__attribute__((noinline)) void fn_004c5316(X86 *RECOMP_CTX c) {
    {   /* 004c5316 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5318 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c531du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4c5318u; recomp_jump(c, 0x4c531du); return;
}
__attribute__((noinline)) void fn_004c531d(X86 *RECOMP_CTX c) {
    {   /* 004c531d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004c5320 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 004c5324 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 004c5326 MOV dword ptr [ESP + 0x20],EDI */
    if (c->eflags_zf) { c->eip = 0x4c532au; recomp_jump(c, 0x4c5339u); return; }  /* 004c532a JE 0x4c5339 */
    c->eip = 0x4c532au; recomp_jump(c, 0x4c532cu); return;
}
__attribute__((noinline)) void fn_004c532c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004c532c MOV ECX,EAX */
    {   /* 004c532e CALL 0x41c4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5333u);
        recomp_call(c, 0x41c4c0u);
    }
    c->eip = 0x4c532eu; recomp_jump(c, 0x4c5333u); return;
}
__attribute__((noinline)) void fn_004c5333(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004c5333 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x4c5337u; recomp_jump(c, 0x4c533fu); return;  /* 004c5337 JMP 0x4c533f */
}
__attribute__((noinline)) void fn_004c5339(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 004c5339 MOV dword ptr [ESP + 0x10],EDI */
    c->r[0] = c->r[7];  /* 004c533d MOV EAX,EDI */
    c->eip = 0x4c533du; recomp_jump(c, 0x4c533fu); return;
}
__attribute__((noinline)) void fn_004c533f(X86 *RECOMP_CTX c) {
    {   /* 004c533f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004c5340 MOV ECX,ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 004c5342 MOV dword ptr [ESP + 0x24],0xffffffff */
    c->r[3] = c->r[0];  /* 004c534a MOV EBX,EAX */
    {   /* 004c534c CALL 0x41cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5351u);
        recomp_call(c, 0x41cba0u);
    }
    c->eip = 0x4c534cu; recomp_jump(c, 0x4c5351u); return;
}
__attribute__((noinline)) void fn_004c5351(X86 *RECOMP_CTX c) {
    {   /* 004c5351 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c5352 MOV ECX,0xadb200 */
    {   /* 004c5357 CALL 0x48f9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c535cu);
        recomp_call(c, 0x48f9d0u);
    }
    c->eip = 0x4c5357u; recomp_jump(c, 0x4c535cu); return;
}
__attribute__((noinline)) void fn_004c535c(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[5] + 0x48u);  /* 004c535c LEA EDI,dword ptr [EBP + 0x48] */
    {   /* 004c535f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5361u; recomp_jump(c, 0x4c53b4u); return; }  /* 004c5361 JE 0x4c53b4 */
    c->eip = 0x4c5361u; recomp_jump(c, 0x4c5363u); return;
}
__attribute__((noinline)) void fn_004c5363(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004c5363 MOV EAX,dword ptr [EDI] */
    {   /* 004c5365 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5367u; recomp_jump(c, 0x4c53b4u); return; }  /* 004c5367 JE 0x4c53b4 */
    c->eip = 0x4c5367u; recomp_jump(c, 0x4c5369u); return;
}
__attribute__((noinline)) void fn_004c5369(X86 *RECOMP_CTX c) {
    {   /* 004c5369 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c536b PUSH 0xab1ba0 */
        uint32_t v_ = 0xab1ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5370 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5375 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5377 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5378 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4c537du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4c5378u; recomp_jump(c, 0x4c537du); return;
}
__attribute__((noinline)) void fn_004c537d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 004c537d MOV EDI,dword ptr [EDI + 0x4] */
    c->r[6] = c->r[0];  /* 004c5380 MOV ESI,EAX */
    {   /* 004c5382 ADD ESP,0x14 */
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
    {   /* 004c5385 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5387u; recomp_jump(c, 0x4c53b0u); return; }  /* 004c5387 JE 0x4c53b0 */
    c->eip = 0x4c5387u; recomp_jump(c, 0x4c5389u); return;
}
__attribute__((noinline)) void fn_004c5389(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004c5389 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0xbu);  /* 004c538c SHR EAX,0xb */
    {   /* 004c538f TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c5391u; recomp_jump(c, 0x4c53b0u); return; }  /* 004c5391 JNE 0x4c53b0 */
    c->eip = 0x4c5391u; recomp_jump(c, 0x4c5393u); return;
}
__attribute__((noinline)) void fn_004c5393(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 004c5393 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 004c5396 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5398u; recomp_jump(c, 0x4c53b0u); return; }  /* 004c5398 JE 0x4c53b0 */
    c->eip = 0x4c5398u; recomp_jump(c, 0x4c539au); return;
}
__attribute__((noinline)) void fn_004c539a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004c539a MOV ECX,ESI */
    {   /* 004c539c CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c53a1u);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x4c539cu; recomp_jump(c, 0x4c53a1u); return;
}
__attribute__((noinline)) void fn_004c53a1(X86 *RECOMP_CTX c) {
    {   /* 004c53a1 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x4c53a4u; recomp_jump(c, 0x4c53b0u); return; }  /* 004c53a4 JNE 0x4c53b0 */
    c->eip = 0x4c53a4u; recomp_jump(c, 0x4c53a6u); return;
}
__attribute__((noinline)) void fn_004c53a6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004c53a6 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004c53a8 MOV ECX,ESI */
    {   /* 004c53aa CALL dword ptr [EDX + 0x1ac] */
        uint32_t t_ = rd32((c->r[2] + 0x1acu));
        c->r[4] -= 4; wr32(c->r[4], 0x4c53b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c53aau; recomp_jump(c, 0x4c53b0u); return;
}
__attribute__((noinline)) void fn_004c53b0(X86 *RECOMP_CTX c) {
    {   /* 004c53b0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c53b2u; recomp_jump(c, 0x4c5363u); return; }  /* 004c53b2 JNE 0x4c5363 */
    c->eip = 0x4c53b2u; recomp_jump(c, 0x4c53b4u); return;
}
__attribute__((noinline)) void fn_004c53b4(X86 *RECOMP_CTX c) {
    {   /* 004c53b4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c53b5 MOV ECX,0xadb200 */
    {   /* 004c53ba CALL 0x48fa80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c53bfu);
        recomp_call(c, 0x48fa80u);
    }
    c->eip = 0x4c53bau; recomp_jump(c, 0x4c53bfu); return;
}
__attribute__((noinline)) void fn_004c53bf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004c53bf MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004c53c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c53c5u; recomp_jump(c, 0x4c53ebu); return; }  /* 004c53c5 JE 0x4c53eb */
    c->eip = 0x4c53c5u; recomp_jump(c, 0x4c53c7u); return;
}
__attribute__((noinline)) void fn_004c53c7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004c53c7 MOV ESI,dword ptr [ESP + 0x14] */
    c->eip = 0x4c53c7u; recomp_jump(c, 0x4c53cbu); return;
}
__attribute__((noinline)) void fn_004c53cb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 004c53cb MOV AL,byte ptr [ESP + 0x28] */
    {   /* 004c53cf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 004c53d1 MOV EAX,dword ptr [EBX + 0xc] */
    if (c->eflags_zf) { c->eip = 0x4c53d4u; recomp_jump(c, 0x4c53d9u); return; }  /* 004c53d4 JE 0x4c53d9 */
    c->eip = 0x4c53d4u; recomp_jump(c, 0x4c53d6u); return;
}
__attribute__((noinline)) void fn_004c53d6(X86 *RECOMP_CTX c) {
    {   /* 004c53d6 INC EAX */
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
    c->eip = 0x4c53d7u; recomp_jump(c, 0x4c53dau); return;  /* 004c53d7 JMP 0x4c53da */
}
__attribute__((noinline)) void fn_004c53d9(X86 *RECOMP_CTX c) {
    {   /* 004c53d9 DEC EAX */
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
    c->eip = 0x4c53d9u; recomp_jump(c, 0x4c53dau); return;
}
__attribute__((noinline)) void fn_004c53da(X86 *RECOMP_CTX c) {
    {   /* 004c53da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0xcu), (uint32_t)(c->r[0]));  /* 004c53dc MOV dword ptr [EBX + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x4c53dfu; recomp_jump(c, 0x4c53ebu); return; }  /* 004c53df JNE 0x4c53eb */
    c->eip = 0x4c53dfu; recomp_jump(c, 0x4c53e1u); return;
}
__attribute__((noinline)) void fn_004c53e1(X86 *RECOMP_CTX c) {
    {   /* 004c53e1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c53e3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004c53e4 MOV ECX,ESI */
    {   /* 004c53e6 CALL 0x41fcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c53ebu);
        recomp_call(c, 0x41fcb0u);
    }
    c->eip = 0x4c53e6u; recomp_jump(c, 0x4c53ebu); return;
}
__attribute__((noinline)) void fn_004c53eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 004c53eb MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 004c53ef POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004c53f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004c53f1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004c53f2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004c53f3 MOV dword ptr FS:[0x0],ECX */
    {   /* 004c53fa ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004c53fd RET 0x4 */
}
__attribute__((noinline)) void fn_004c5400(X86 *RECOMP_CTX c) {
    {   /* 004c5400 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004c5401 MOV EBX,ECX */
    {   /* 004c5403 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5404 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c5405 MOV ECX,0xadb200 */
    {   /* 004c540a CALL 0x48f9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c540fu);
        recomp_call(c, 0x48f9d0u);
    }
    c->eip = 0x4c540au; recomp_jump(c, 0x4c540fu); return;
}
__attribute__((noinline)) void fn_004c540f(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[3] + 0x48u);  /* 004c540f LEA EBP,dword ptr [EBX + 0x48] */
    {   /* 004c5412 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5414u; recomp_jump(c, 0x4c54e5u); return; }  /* 004c5414 JE 0x4c54e5 */
    c->eip = 0x4c5414u; recomp_jump(c, 0x4c541au); return;
}
__attribute__((noinline)) void fn_004c541a(X86 *RECOMP_CTX c) {
    {   /* 004c541a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c541b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 004c541c LEA ESP,dword ptr [ESP] */
    c->eip = 0x4c541cu; recomp_jump(c, 0x4c5420u); return;
}
__attribute__((noinline)) void fn_004c5420(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 004c5420 MOV EDI,dword ptr [EBP] */
    {   /* 004c5423 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5425u; recomp_jump(c, 0x4c54d8u); return; }  /* 004c5425 JE 0x4c54d8 */
    c->eip = 0x4c5425u; recomp_jump(c, 0x4c542bu); return;
}
__attribute__((noinline)) void fn_004c542b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004c542b MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004c542d MOV ECX,EDI */
    {   /* 004c542f CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c5435u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c542fu; recomp_jump(c, 0x4c5435u); return;
}
__attribute__((noinline)) void fn_004c5435(X86 *RECOMP_CTX c) {
    {   /* 004c5435 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5437u; recomp_jump(c, 0x4c54d8u); return; }  /* 004c5437 JE 0x4c54d8 */
    c->eip = 0x4c5437u; recomp_jump(c, 0x4c543du); return;
}
__attribute__((noinline)) void fn_004c543d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004c543d MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004c543f MOV ECX,EDI */
    {   /* 004c5441 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c5447u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c5441u; recomp_jump(c, 0x4c5447u); return;
}
__attribute__((noinline)) void fn_004c5447(X86 *RECOMP_CTX c) {
    {   /* 004c5447 CMP byte ptr [EAX + 0x4],0x1e */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x1eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c544bu; recomp_jump(c, 0x4c54d8u); return; }  /* 004c544b JNE 0x4c54d8 */
    c->eip = 0x4c544bu; recomp_jump(c, 0x4c5451u); return;
}
__attribute__((noinline)) void fn_004c5451(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004c5451 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004c5453 MOV ECX,EDI */
    {   /* 004c5455 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c545bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c5455u; recomp_jump(c, 0x4c545bu); return;
}
__attribute__((noinline)) void fn_004c545b(X86 *RECOMP_CTX c) {
    {   /* 004c545b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c545du; recomp_jump(c, 0x4c54ccu); return; }  /* 004c545d JE 0x4c54cc */
    c->eip = 0x4c545du; recomp_jump(c, 0x4c545fu); return;
}
__attribute__((noinline)) void fn_004c545f(X86 *RECOMP_CTX c) {
    {   /* 004c545f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5460 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5465 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c546au);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x4c5465u; recomp_jump(c, 0x4c546au); return;
}
__attribute__((noinline)) void fn_004c546a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004c546a MOV ESI,EAX */
    {   /* 004c546c ADD ESP,0x8 */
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
    {   /* 004c546f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5471u; recomp_jump(c, 0x4c54ccu); return; }  /* 004c5471 JE 0x4c54cc */
    c->eip = 0x4c5471u; recomp_jump(c, 0x4c5473u); return;
}
__attribute__((noinline)) void fn_004c5473(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004c5473 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004c5475 MOV ECX,ESI */
    {   /* 004c5477 CALL dword ptr [EDX + 0x9c] */
        uint32_t t_ = rd32((c->r[2] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4c547du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c5477u; recomp_jump(c, 0x4c547du); return;
}
__attribute__((noinline)) void fn_004c547d(X86 *RECOMP_CTX c) {
    {   /* 004c547d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c547fu; recomp_jump(c, 0x4c54ccu); return; }  /* 004c547f JE 0x4c54cc */
    c->eip = 0x4c547fu; recomp_jump(c, 0x4c5481u); return;
}
__attribute__((noinline)) void fn_004c5481(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004c5481 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004c5483 MOV ECX,ESI */
    {   /* 004c5485 CALL dword ptr [EAX + 0x9c] */
        uint32_t t_ = rd32((c->r[0] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4c548bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c5485u; recomp_jump(c, 0x4c548bu); return;
}
__attribute__((noinline)) void fn_004c548b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004c548b MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 004c548e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5490u; recomp_jump(c, 0x4c54ccu); return; }  /* 004c5490 JE 0x4c54cc */
    c->eip = 0x4c5490u; recomp_jump(c, 0x4c5492u); return;
}
__attribute__((noinline)) void fn_004c5492(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004c5492 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004c5494 MOV ECX,ESI */
    {   /* 004c5496 CALL dword ptr [EDX + 0x9c] */
        uint32_t t_ = rd32((c->r[2] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4c549cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c5496u; recomp_jump(c, 0x4c549cu); return;
}
__attribute__((noinline)) void fn_004c549c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004c549c MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 004c549f CALL 0x937af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c54a4u);
        recomp_call(c, 0x937af0u);
    }
    c->eip = 0x4c549fu; recomp_jump(c, 0x4c54a4u); return;
}
__attribute__((noinline)) void fn_004c54a4(X86 *RECOMP_CTX c) {
    {   /* 004c54a4 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004c54a8 FNSTSW AX */
    {   /* 004c54aa TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4c54adu; recomp_jump(c, 0x4c54d8u); return; }  /* 004c54ad JNP 0x4c54d8 */
    c->eip = 0x4c54adu; recomp_jump(c, 0x4c54afu); return;
}
__attribute__((noinline)) void fn_004c54af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004c54af MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004c54b1 MOV ECX,ESI */
    {   /* 004c54b3 CALL dword ptr [EAX + 0x9c] */
        uint32_t t_ = rd32((c->r[0] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4c54b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c54b3u; recomp_jump(c, 0x4c54b9u); return;
}
__attribute__((noinline)) void fn_004c54b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004c54b9 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 004c54bc CALL 0x937af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c54c1u);
        recomp_call(c, 0x937af0u);
    }
    c->eip = 0x4c54bcu; recomp_jump(c, 0x4c54c1u); return;
}
__attribute__((noinline)) void fn_004c54c1(X86 *RECOMP_CTX c) {
    {   /* 004c54c1 FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004c54c5 FNSTSW AX */
    {   /* 004c54c7 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c54cau; recomp_jump(c, 0x4c54d8u); return; }  /* 004c54ca JE 0x4c54d8 */
    c->eip = 0x4c54cau; recomp_jump(c, 0x4c54ccu); return;
}
__attribute__((noinline)) void fn_004c54cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004c54cc MOV EDX,dword ptr [EDI] */
    {   /* 004c54ce PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004c54d0 MOV ECX,EDI */
    {   /* 004c54d2 CALL dword ptr [EDX + 0x150] */
        uint32_t t_ = rd32((c->r[2] + 0x150u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c54d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c54d2u; recomp_jump(c, 0x4c54d8u); return;
}
__attribute__((noinline)) void fn_004c54d8(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 004c54d8 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 004c54db TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c54ddu; recomp_jump(c, 0x4c5420u); return; }  /* 004c54dd JNE 0x4c5420 */
    c->eip = 0x4c54ddu; recomp_jump(c, 0x4c54e3u); return;
}
__attribute__((noinline)) void fn_004c54e3(X86 *RECOMP_CTX c) {
    {   /* 004c54e3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004c54e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4c54e4u; recomp_jump(c, 0x4c54e5u); return;
}
__attribute__((noinline)) void fn_004c54e5(X86 *RECOMP_CTX c) {
    {   /* 004c54e5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c54e6 MOV ECX,0xadb200 */
    {   /* 004c54eb CALL 0x48fa80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c54f0u);
        recomp_call(c, 0x48fa80u);
    }
    c->eip = 0x4c54ebu; recomp_jump(c, 0x4c54f0u); return;
}
__attribute__((noinline)) void fn_004c54f0(X86 *RECOMP_CTX c) {
    {   /* 004c54f0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004c54f1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004c54f2 RET 0x8 */
}
__attribute__((noinline)) void fn_004c5500(X86 *RECOMP_CTX c) {
    {   /* 004c5500 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004c5501 MOV EBX,ECX */
    {   /* 004c5503 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c5504 MOV ECX,0xadb200 */
    {   /* 004c5509 CALL 0x48f9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c550eu);
        recomp_call(c, 0x48f9d0u);
    }
    c->eip = 0x4c5509u; recomp_jump(c, 0x4c550eu); return;
}
__attribute__((noinline)) void fn_004c550e(X86 *RECOMP_CTX c) {
    {   /* 004c550e CMP byte ptr [EBX + 0x26],0x6 */
        uint32_t ad_ = (c->r[3] + 0x26u);
        uint32_t a_ = rd8(ad_), b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c5512u; recomp_jump(c, 0x4c554eu); return; }  /* 004c5512 JNE 0x4c554e */
    c->eip = 0x4c5512u; recomp_jump(c, 0x4c5514u); return;
}
__attribute__((noinline)) void fn_004c5514(X86 *RECOMP_CTX c) {
    {   /* 004c5514 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[3] + 0x48u);  /* 004c5515 LEA EDI,dword ptr [EBX + 0x48] */
    {   /* 004c5518 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c551au; recomp_jump(c, 0x4c554du); return; }  /* 004c551a JE 0x4c554d */
    c->eip = 0x4c551au; recomp_jump(c, 0x4c551cu); return;
}
__attribute__((noinline)) void fn_004c551c(X86 *RECOMP_CTX c) {
    {   /* 004c551c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 004c551d LEA ECX,dword ptr [ECX] */
    c->eip = 0x4c551du; recomp_jump(c, 0x4c5520u); return;
}
__attribute__((noinline)) void fn_004c5520(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 004c5520 MOV ESI,dword ptr [EDI] */
    {   /* 004c5522 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 004c5524 MOV EDI,dword ptr [EDI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x4c5527u; recomp_jump(c, 0x4c5548u); return; }  /* 004c5527 JE 0x4c5548 */
    c->eip = 0x4c5527u; recomp_jump(c, 0x4c5529u); return;
}
__attribute__((noinline)) void fn_004c5529(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004c5529 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004c552b MOV ECX,ESI */
    {   /* 004c552d CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c5533u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c552du; recomp_jump(c, 0x4c5533u); return;
}
__attribute__((noinline)) void fn_004c5533(X86 *RECOMP_CTX c) {
    {   /* 004c5533 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5535u; recomp_jump(c, 0x4c553eu); return; }  /* 004c5535 JE 0x4c553e */
    c->eip = 0x4c5535u; recomp_jump(c, 0x4c5537u); return;
}
__attribute__((noinline)) void fn_004c5537(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x78u))) & 0xffu);  /* 004c5537 MOV AL,byte ptr [ESI + 0x78] */
    {   /* 004c553a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c553cu; recomp_jump(c, 0x4c5548u); return; }  /* 004c553c JE 0x4c5548 */
    c->eip = 0x4c553cu; recomp_jump(c, 0x4c553eu); return;
}
__attribute__((noinline)) void fn_004c553e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004c553e MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004c5540 MOV ECX,ESI */
    {   /* 004c5542 CALL dword ptr [EDX + 0x160] */
        uint32_t t_ = rd32((c->r[2] + 0x160u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c5548u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c5542u; recomp_jump(c, 0x4c5548u); return;
}
__attribute__((noinline)) void fn_004c5548(X86 *RECOMP_CTX c) {
    {   /* 004c5548 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c554au; recomp_jump(c, 0x4c5520u); return; }  /* 004c554a JNE 0x4c5520 */
    c->eip = 0x4c554au; recomp_jump(c, 0x4c554cu); return;
}
__attribute__((noinline)) void fn_004c554c(X86 *RECOMP_CTX c) {
    {   /* 004c554c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4c554cu; recomp_jump(c, 0x4c554du); return;
}
__attribute__((noinline)) void fn_004c554d(X86 *RECOMP_CTX c) {
    {   /* 004c554d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4c554du; recomp_jump(c, 0x4c554eu); return;
}
__attribute__((noinline)) void fn_004c554e(X86 *RECOMP_CTX c) {
    {   /* 004c554e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xadb200u;  /* 004c554f MOV ECX,0xadb200 */
    {   /* 004c5554 CALL 0x48fa80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5559u);
        recomp_call(c, 0x48fa80u);
    }
    c->eip = 0x4c5554u; recomp_jump(c, 0x4c5559u); return;
}
__attribute__((noinline)) void fn_004c5559(X86 *RECOMP_CTX c) {
    {   /* 004c5559 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004c555a RET */
}
__attribute__((noinline)) void fn_004c5560(X86 *RECOMP_CTX c) {
    {   /* 004c5560 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004c5561 MOV EBP,ESP */
    {   /* 004c5563 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004c5566 SUB ESP,0x10 */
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 004c5569 MOV EAX,dword ptr [EBP + 0x8] */
    fpush(c, (double)rdf32(c->r[0]));  /* 004c556c FLD float ptr [EAX] */
    c->r[1] = rd32(0xadb194u);  /* 004c556e MOV ECX,dword ptr [0xadb194] */
    {   /* 004c5574 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004c557a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004c5586 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 004c558a FLD float ptr [EAX + 0x8] */
    c->r[0] = c->r[4];  /* 004c558d LEA EAX,dword ptr [ESP] */
    {   /* 004c5590 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004c5596 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5597 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004c559b CALL 0x74a0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c55a0u);
        recomp_call(c, 0x74a0b0u);
    }
    c->eip = 0x4c559bu; recomp_jump(c, 0x4c55a0u); return;
}
__attribute__((noinline)) void fn_004c55a0(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5];  /* 004c55a0 MOV ESP,EBP */
    {   /* 004c55a2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004c55a3 RET */
}
__attribute__((noinline)) void fn_004c55b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadb194u);  /* 004c55b0 MOV ECX,dword ptr [0xadb194] */
    {   /* 004c55b6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c55b8u; recomp_jump(c, 0x4c55c2u); return; }  /* 004c55b8 JE 0x4c55c2 */
    c->eip = 0x4c55b8u; recomp_jump(c, 0x4c55bau); return;
}
__attribute__((noinline)) void fn_004c55ba(X86 *RECOMP_CTX c) {
L_004c55ba: ;
    c->r[0] = rd32(c->r[1]);  /* 004c55ba MOV EAX,dword ptr [ECX] */
L_004c55bc: ;
    {   /* 004c55bc JMP dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004c55c2(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004c55c2 RET */
}
__attribute__((noinline)) void fn_004c55d0(X86 *RECOMP_CTX c) {
    {   /* 004c55d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c55d1 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004c55d3 CALL 0x4c2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c55d8u);
        recomp_call(c, 0x4c2450u);
    }
    c->eip = 0x4c55d3u; recomp_jump(c, 0x4c55d8u); return;
}
__attribute__((noinline)) void fn_004c55d8(X86 *RECOMP_CTX c) {
    {   /* 004c55d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c55dau; recomp_jump(c, 0x4c55e4u); return; }  /* 004c55da JE 0x4c55e4 */
    c->eip = 0x4c55dau; recomp_jump(c, 0x4c55dcu); return;
}
__attribute__((noinline)) void fn_004c55dc(X86 *RECOMP_CTX c) {
    {   /* 004c55dc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = c->r[0];  /* 004c55dd MOV ECX,EAX */
    c->eip = 0x4c55dfu; recomp_jump(c, 0x4bbf80u); return;  /* 004c55df JMP 0x4bbf80 */
}
__attribute__((noinline)) void fn_004c55e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 004c55e4 MOV EAX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 004c55e8 MOV dword ptr [EAX],0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004c55ee MOV AL,BL */
    {   /* 004c55f0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004c55f1 RET 0x8 */
}
__attribute__((noinline)) void fn_004c5600(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 004c5600 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 004c5604 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004c5606 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c5608u; recomp_jump(c, 0x4c5640u); return; }  /* 004c5608 JE 0x4c5640 */
    c->eip = 0x4c5608u; recomp_jump(c, 0x4c560au); return;
}
__attribute__((noinline)) void fn_004c560a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004c560a MOV EDX,dword ptr [ECX] */
    {   /* 004c560c CMP EDX,dword ptr [0xab2408] */
        uint32_t a_ = c->r[2], b_ = rd32(0xab2408u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c5612u; recomp_jump(c, 0x4c5629u); return; }  /* 004c5612 JNE 0x4c5629 */
    c->eip = 0x4c5612u; recomp_jump(c, 0x4c5614u); return;
}
__attribute__((noinline)) void fn_004c5614(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 004c5614 MOV ECX,dword ptr [ECX + 0xc] */
    {   /* 004c5617 CMP ECX,0x6 */
        uint32_t a_ = c->r[1], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c561au; recomp_jump(c, 0x4c5626u); return; }  /* 004c561a JE 0x4c5626 */
    c->eip = 0x4c561au; recomp_jump(c, 0x4c561cu); return;
}
__attribute__((noinline)) void fn_004c561c(X86 *RECOMP_CTX c) {
    {   /* 004c561c CMP ECX,0x7 */
        uint32_t a_ = c->r[1], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4c561fu; recomp_jump(c, 0x4c5640u); return; }  /* 004c561f JBE 0x4c5640 */
    c->eip = 0x4c561fu; recomp_jump(c, 0x4c5621u); return;
}
__attribute__((noinline)) void fn_004c5621(X86 *RECOMP_CTX c) {
    {   /* 004c5621 CMP ECX,0xa */
        uint32_t a_ = c->r[1], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4c5624u; recomp_jump(c, 0x4c5640u); return; }  /* 004c5624 JA 0x4c5640 */
    c->eip = 0x4c5624u; recomp_jump(c, 0x4c5626u); return;
}
__attribute__((noinline)) void fn_004c5626(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004c5626 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004c5628 RET */
}
__attribute__((noinline)) void fn_004c5629(X86 *RECOMP_CTX c) {
    {   /* 004c5629 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c562a CALL 0x4657c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c562fu);
        recomp_call(c, 0x4657c0u);
    }
    c->eip = 0x4c562au; recomp_jump(c, 0x4c562fu); return;
}
__attribute__((noinline)) void fn_004c562f(X86 *RECOMP_CTX c) {
    {   /* 004c562f ADD ESP,0x4 */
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
    {   /* 004c5632 CMP AL,0x31 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x4c5634u; recomp_jump(c, 0x4c563eu); return; }  /* 004c5634 JB 0x4c563e */
    c->eip = 0x4c5634u; recomp_jump(c, 0x4c5636u); return;
}
__attribute__((noinline)) void fn_004c5636(X86 *RECOMP_CTX c) {
    {   /* 004c5636 CMP AL,0x34 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4c5638u; recomp_jump(c, 0x4c5626u); return; }  /* 004c5638 JBE 0x4c5626 */
    c->eip = 0x4c5638u; recomp_jump(c, 0x4c563au); return;
}
__attribute__((noinline)) void fn_004c563a(X86 *RECOMP_CTX c) {
    {   /* 004c563a CMP AL,0x36 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x36u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c563cu; recomp_jump(c, 0x4c5626u); return; }  /* 004c563c JE 0x4c5626 */
    c->eip = 0x4c563cu; recomp_jump(c, 0x4c563eu); return;
}
__attribute__((noinline)) void fn_004c563e(X86 *RECOMP_CTX c) {
    {   /* 004c563e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4c563eu; recomp_jump(c, 0x4c5640u); return;
}
__attribute__((noinline)) void fn_004c5640(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004c5640 RET */
}
__attribute__((noinline)) void fn_004c5650(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 004c5650 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 004c5654 CMP AL,0x31 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x4c5656u; recomp_jump(c, 0x4c5665u); return; }  /* 004c5656 JB 0x4c5665 */
    c->eip = 0x4c5656u; recomp_jump(c, 0x4c5658u); return;
}
__attribute__((noinline)) void fn_004c5658(X86 *RECOMP_CTX c) {
    {   /* 004c5658 CMP AL,0x34 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4c565au; recomp_jump(c, 0x4c5660u); return; }  /* 004c565a JBE 0x4c5660 */
    c->eip = 0x4c565au; recomp_jump(c, 0x4c565cu); return;
}
__attribute__((noinline)) void fn_004c565c(X86 *RECOMP_CTX c) {
    {   /* 004c565c CMP AL,0x36 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x36u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c565eu; recomp_jump(c, 0x4c5665u); return; }  /* 004c565e JNE 0x4c5665 */
    c->eip = 0x4c565eu; recomp_jump(c, 0x4c5660u); return;
}
__attribute__((noinline)) void fn_004c5660(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004c5660 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004c5662 RET 0x4 */
}
__attribute__((noinline)) void fn_004c5665(X86 *RECOMP_CTX c) {
    {   /* 004c5665 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004c5667 RET 0x4 */
}
__attribute__((noinline)) void fn_004c5670(X86 *RECOMP_CTX c) {
    {   /* 004c5670 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 004c5671 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 004c5675 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5676 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5677 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004c5679 TEST EBX,0x8000000 */
        uint32_t r_ = (c->r[3] & 0x8000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004c567f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004c5680 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x4c5682u; recomp_jump(c, 0x4c5689u); return; }  /* 004c5682 JE 0x4c5689 */
    c->eip = 0x4c5682u; recomp_jump(c, 0x4c5684u); return;
}
__attribute__((noinline)) void fn_004c5684(X86 *RECOMP_CTX c) {
    c->r[6] = 0x4u;  /* 004c5684 MOV ESI,0x4 */
    c->eip = 0x4c5684u; recomp_jump(c, 0x4c5689u); return;
}
__attribute__((noinline)) void fn_004c5689(X86 *RECOMP_CTX c) {
    {   /* 004c5689 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004c568a MOV ECX,EDI */
    {   /* 004c568c CALL 0x464c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5691u);
        recomp_call(c, 0x464c00u);
    }
    c->eip = 0x4c568cu; recomp_jump(c, 0x4c5691u); return;
}
__attribute__((noinline)) void fn_004c5691(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004c5691 MOV ECX,dword ptr [0xad7800] */
    {   /* 004c5697 ADD ESI,EAX */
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
    c->r[5] = c->r[6];  /* 004c5699 MOV EBP,ESI */
    {   /* 004c569b CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c56a0u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x4c569bu; recomp_jump(c, 0x4c56a0u); return;
}
__attribute__((noinline)) void fn_004c56a0(X86 *RECOMP_CTX c) {
    {   /* 004c56a0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c56a2u; recomp_jump(c, 0x4c56a7u); return; }  /* 004c56a2 JE 0x4c56a7 */
    c->eip = 0x4c56a2u; recomp_jump(c, 0x4c56a4u); return;
}
__attribute__((noinline)) void fn_004c56a4(X86 *RECOMP_CTX c) {
    {   /* 004c56a4 ADD ESI,0x6 */
        uint32_t a_ = c->r[6], b_ = 0x6u;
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
    c->eip = 0x4c56a4u; recomp_jump(c, 0x4c56a7u); return;
}
__attribute__((noinline)) void fn_004c56a7(X86 *RECOMP_CTX c) {
    {   /* 004c56a7 TEST BL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c56aau; recomp_jump(c, 0x4c56adu); return; }  /* 004c56aa JE 0x4c56ad */
    c->eip = 0x4c56aau; recomp_jump(c, 0x4c56acu); return;
}
__attribute__((noinline)) void fn_004c56ac(X86 *RECOMP_CTX c) {
    {   /* 004c56ac INC ESI */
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
    c->eip = 0x4c56acu; recomp_jump(c, 0x4c56adu); return;
}
__attribute__((noinline)) void fn_004c56ad(X86 *RECOMP_CTX c) {
    {   /* 004c56ad TEST EBX,0x10000000 */
        uint32_t r_ = (c->r[3] & 0x10000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c56b3u; recomp_jump(c, 0x4c56c8u); return; }  /* 004c56b3 JE 0x4c56c8 */
    c->eip = 0x4c56b3u; recomp_jump(c, 0x4c56b5u); return;
}
__attribute__((noinline)) void fn_004c56b5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x28u);  /* 004c56b5 LEA ECX,dword ptr [EDI + 0x28] */
    {   /* 004c56b8 CALL 0x41f280 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c56bdu);
        recomp_call(c, 0x41f280u);
    }
    c->eip = 0x4c56b8u; recomp_jump(c, 0x4c56bdu); return;
}
__attribute__((noinline)) void fn_004c56bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004c56bd MOV EDX,dword ptr [EAX] */
    {   /* 004c56bf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004c56c1 MOV ECX,EAX */
    {   /* 004c56c3 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c56c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c56c3u; recomp_jump(c, 0x4c56c6u); return;
}
__attribute__((noinline)) void fn_004c56c6(X86 *RECOMP_CTX c) {
    {   /* 004c56c6 ADD ESI,EAX */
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
    c->eip = 0x4c56c6u; recomp_jump(c, 0x4c56c8u); return;
}
__attribute__((noinline)) void fn_004c56c8(X86 *RECOMP_CTX c) {
    {   /* 004c56c8 TEST BL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c56cbu; recomp_jump(c, 0x4c56ebu); return; }  /* 004c56cb JE 0x4c56eb */
    c->eip = 0x4c56cbu; recomp_jump(c, 0x4c56cdu); return;
}
__attribute__((noinline)) void fn_004c56cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 004c56cd MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 004c56d0 INC ESI */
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
    {   /* 004c56d1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4c56d3u; recomp_jump(c, 0x4c56dau); return; }  /* 004c56d3 JNE 0x4c56da */
    c->eip = 0x4c56d3u; recomp_jump(c, 0x4c56d5u); return;
}
__attribute__((noinline)) void fn_004c56d5(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004c56d5 MOV EAX,0x9eb416 */
    c->eip = 0x4c56d5u; recomp_jump(c, 0x4c56dau); return;
}
__attribute__((noinline)) void fn_004c56da(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 004c56da LEA EDX,dword ptr [EAX + 0x1] */
    c->r[1] = c->r[1];  /* 004c56dd LEA ECX,dword ptr [ECX] */
    c->eip = 0x4c56ddu; recomp_jump(c, 0x4c56e0u); return;
}
__attribute__((noinline)) void fn_004c56e0(X86 *RECOMP_CTX c) {
L_004c56e0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 004c56e0 MOV CL,byte ptr [EAX] */
    {   /* 004c56e2 INC EAX */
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
    {   /* 004c56e3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x004c56e0u); }  /* 004c56e5 JNE 0x4c56e0 */
    c->eip = 0x4c56e5u; recomp_jump(c, 0x4c56e7u); return;
}
__attribute__((noinline)) void fn_004c56e7(X86 *RECOMP_CTX c) {
    {   /* 004c56e7 SUB EAX,EDX */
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
    {   /* 004c56e9 ADD ESI,EAX */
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
    c->eip = 0x4c56e9u; recomp_jump(c, 0x4c56ebu); return;
}
__attribute__((noinline)) void fn_004c56eb(X86 *RECOMP_CTX c) {
    {   /* 004c56eb TEST BL,0x20 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c56eeu; recomp_jump(c, 0x4c56f3u); return; }  /* 004c56ee JE 0x4c56f3 */
    c->eip = 0x4c56eeu; recomp_jump(c, 0x4c56f0u); return;
}
__attribute__((noinline)) void fn_004c56f0(X86 *RECOMP_CTX c) {
    {   /* 004c56f0 ADD ESI,0x4 */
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
    c->eip = 0x4c56f0u; recomp_jump(c, 0x4c56f3u); return;
}
__attribute__((noinline)) void fn_004c56f3(X86 *RECOMP_CTX c) {
    {   /* 004c56f3 TEST EBX,0x1000000 */
        uint32_t r_ = (c->r[3] & 0x1000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c56f9u; recomp_jump(c, 0x4c5705u); return; }  /* 004c56f9 JE 0x4c5705 */
    c->eip = 0x4c56f9u; recomp_jump(c, 0x4c56fbu); return;
}
__attribute__((noinline)) void fn_004c56fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x44u));  /* 004c56fb MOV ECX,dword ptr [EDI + 0x44] */
    {   /* 004c56fe CALL 0x4dbb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5703u);
        recomp_call(c, 0x4dbb20u);
    }
    c->eip = 0x4c56feu; recomp_jump(c, 0x4c5703u); return;
}
__attribute__((noinline)) void fn_004c5703(X86 *RECOMP_CTX c) {
    {   /* 004c5703 ADD ESI,EAX */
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
    c->eip = 0x4c5703u; recomp_jump(c, 0x4c5705u); return;
}
__attribute__((noinline)) void fn_004c5705(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 004c5705 MOV AL,byte ptr [0xad7838] */
    {   /* 004c570a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c570cu; recomp_jump(c, 0x4c5784u); return; }  /* 004c570c JE 0x4c5784 */
    c->eip = 0x4c570cu; recomp_jump(c, 0x4c570eu); return;
}
__attribute__((noinline)) void fn_004c570e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 004c570e MOV EAX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[0] + 0x88u));  /* 004c5713 MOV EDI,dword ptr [EAX + 0x88] */
    {   /* 004c5719 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c571bu; recomp_jump(c, 0x4c5764u); return; }  /* 004c571b JE 0x4c5764 */
    c->eip = 0x4c571bu; recomp_jump(c, 0x4c571du); return;
}
__attribute__((noinline)) void fn_004c571d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 004c571d MOV ECX,dword ptr [EDI] */
    {   /* 004c571f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5720 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5725u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4c5720u; recomp_jump(c, 0x4c5725u); return;
}
__attribute__((noinline)) void fn_004c5725(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x5u));  /* 004c5725 MOV EDX,dword ptr [EDI + 0x5] */
    {   /* 004c5728 ADD ESP,0x4 */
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
    {   /* 004c572b PUSH 0xa02500 */
        uint32_t v_ = 0xa02500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5730 PUSH 0x317d */
        uint32_t v_ = 0x317du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5735 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 004c5736 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 004c5738 MOV ECX,EAX */
    {   /* 004c573a CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4c5740u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4c573au; recomp_jump(c, 0x4c5740u); return;
}
__attribute__((noinline)) void fn_004c5740(X86 *RECOMP_CTX c) {
    {   /* 004c5740 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 004c5741 MOV EAX,dword ptr [EDI] */
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 004c5743 MOVZX ECX,BP */
    c->r[2] = (uint32_t)((uint16_t)c->r[6]);  /* 004c5746 MOVZX EDX,SI */
    {   /* 004c5749 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c574a SUB EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    {   /* 004c574c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c574d PUSH 0x9eec60 */
        uint32_t v_ = 0x9eec60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5752 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5757u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x4c5752u; recomp_jump(c, 0x4c5757u); return;
}
__attribute__((noinline)) void fn_004c5757(X86 *RECOMP_CTX c) {
    {   /* 004c5757 ADD ESP,0x1c */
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
    {   /* 004c575a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 004c575b MOV AX,SI */
    {   /* 004c575e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004c575f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004c5760 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004c5761 RET 0x4 */
}
__attribute__((noinline)) void fn_004c5764(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 004c5764 MOVZX EAX,BP */
    {   /* 004c5767 PUSH 0xa02500 */
        uint32_t v_ = 0xa02500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (uint32_t)((uint16_t)c->r[6]);  /* 004c576c MOVZX ECX,SI */
    {   /* 004c576f PUSH 0x317d */
        uint32_t v_ = 0x317du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5774 SUB ECX,EAX */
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
    {   /* 004c5776 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c5777 PUSH 0x9eec2c */
        uint32_t v_ = 0x9eec2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c577c CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5781u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x4c577cu; recomp_jump(c, 0x4c5781u); return;
}
__attribute__((noinline)) void fn_004c5781(X86 *RECOMP_CTX c) {
    {   /* 004c5781 ADD ESP,0x10 */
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
    c->eip = 0x4c5781u; recomp_jump(c, 0x4c5784u); return;
}
__attribute__((noinline)) void fn_004c5784(X86 *RECOMP_CTX c) {
    {   /* 004c5784 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 004c5785 MOV AX,SI */
    {   /* 004c5788 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004c5789 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004c578a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004c578b RET 0x4 */
}
__attribute__((noinline)) void fn_004c5790(X86 *RECOMP_CTX c) {
    {   /* 004c5790 SUB ESP,0x8 */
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
    {   /* 004c5793 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 004c5794 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 004c5798 TEST EBX,0x8000000 */
        uint32_t r_ = (c->r[3] & 0x8000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004c579e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c579f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004c57a0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004c57a1 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x4c57a3u; recomp_jump(c, 0x4c57bfu); return; }  /* 004c57a3 JE 0x4c57bf */
    c->eip = 0x4c57a3u; recomp_jump(c, 0x4c57a5u); return;
}
__attribute__((noinline)) void fn_004c57a5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x28u);  /* 004c57a5 LEA ECX,dword ptr [ESI + 0x28] */
    {   /* 004c57a8 CALL 0x41f1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c57adu);
        recomp_call(c, 0x41f1b0u);
    }
    c->eip = 0x4c57a8u; recomp_jump(c, 0x4c57adu); return;
}
__attribute__((noinline)) void fn_004c57ad(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 004c57ad MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 004c57b1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 004c57b3 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 004c57b7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004c57b8 MOV ECX,ESI */
    {   /* 004c57ba CALL 0x464c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c57bfu);
        recomp_call(c, 0x464c20u);
    }
    c->eip = 0x4c57bau; recomp_jump(c, 0x4c57bfu); return;
}
__attribute__((noinline)) void fn_004c57bf(X86 *RECOMP_CTX c) {
    {   /* 004c57bf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004c57c0 MOV ECX,ESI */
    {   /* 004c57c2 CALL 0x465a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c57c7u);
        recomp_call(c, 0x465a00u);
    }
    c->eip = 0x4c57c2u; recomp_jump(c, 0x4c57c7u); return;
}
__attribute__((noinline)) void fn_004c57c7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004c57c7 MOV ECX,dword ptr [0xad7800] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 004c57cd MOV AL,byte ptr [0xad7838] */
    {   /* 004c57d2 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 004c57d4 MOV dword ptr [ESP + 0x14],EDI */
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 004c57d8 MOV EBP,dword ptr [ECX + 0x14] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 004c57db MOV dword ptr [ESP + 0x10],EDI */
    {   /* 004c57df CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c57e4u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x4c57dfu; recomp_jump(c, 0x4c57e4u); return;
}
__attribute__((noinline)) void fn_004c57e4(X86 *RECOMP_CTX c) {
    {   /* 004c57e4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4c57e6u; recomp_jump(c, 0x4c581bu); return; }  /* 004c57e6 JE 0x4c581b */
    c->eip = 0x4c57e6u; recomp_jump(c, 0x4c57e8u); return;
}
__attribute__((noinline)) void fn_004c57e8(X86 *RECOMP_CTX c) {
    {   /* 004c57e8 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 004c57ea LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 004c57ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 004c57ef MOV ECX,dword ptr [0xad7800] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4b4f4c42u));  /* 004c57f5 MOV dword ptr [ESP + 0x24],0x4b4f4c42 */
    {   /* 004c57fd CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c5802u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x4c57fdu; recomp_jump(c, 0x4c5802u); return;
}
__attribute__((noinline)) void fn_004c5802(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004c5802 MOV ECX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 004c5808 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 004c580b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 004c580d LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 004c5811 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 004c5812 MOV dword ptr [ESP + 0x18],EDX */
    {   /* 004c5816 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4c581bu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x4c5816u; recomp_jump(c, 0x4c581bu); return;
}
bool unit_004c5098(X86* c, uint32_t va) {
    switch (va) {
    case 0x4c5098: fn_004c5098(c); return true;
    case 0x4c50a4: fn_004c50a4(c); return true;
    case 0x4c50ac: fn_004c50ac(c); return true;
    case 0x4c50b2: fn_004c50b2(c); return true;
    case 0x4c50b9: fn_004c50b9(c); return true;
    case 0x4c50be: fn_004c50be(c); return true;
    case 0x4c50ca: fn_004c50ca(c); return true;
    case 0x4c50d1: fn_004c50d1(c); return true;
    case 0x4c50d8: fn_004c50d8(c); return true;
    case 0x4c50e8: fn_004c50e8(c); return true;
    case 0x4c50ed: fn_004c50ed(c); return true;
    case 0x4c50f5: fn_004c50f5(c); return true;
    case 0x4c50fe: fn_004c50fe(c); return true;
    case 0x4c5110: fn_004c5110(c); return true;
    case 0x4c5190: fn_004c5190(c); return true;
    case 0x4c51a2: fn_004c51a2(c); return true;
    case 0x4c51a9: fn_004c51a9(c); return true;
    case 0x4c51b0: fn_004c51b0(c); return true;
    case 0x4c51b6: fn_004c51b6(c); return true;
    case 0x4c51c0: fn_004c51c0(c); return true;
    case 0x4c51c8: fn_004c51c8(c); return true;
    case 0x4c51cf: fn_004c51cf(c); return true;
    case 0x4c51db: fn_004c51db(c); return true;
    case 0x4c51e1: fn_004c51e1(c); return true;
    case 0x4c51e4: fn_004c51e4(c); return true;
    case 0x4c51ef: fn_004c51ef(c); return true;
    case 0x4c5200: fn_004c5200(c); return true;
    case 0x4c5210: fn_004c5210(c); return true;
    case 0x4c521b: fn_004c521b(c); return true;
    case 0x4c5227: fn_004c5227(c); return true;
    case 0x4c5233: fn_004c5233(c); return true;
    case 0x4c523a: fn_004c523a(c); return true;
    case 0x4c5240: fn_004c5240(c); return true;
    case 0x4c5246: fn_004c5246(c); return true;
    case 0x4c5253: fn_004c5253(c); return true;
    case 0x4c525a: fn_004c525a(c); return true;
    case 0x4c5264: fn_004c5264(c); return true;
    case 0x4c526f: fn_004c526f(c); return true;
    case 0x4c5279: fn_004c5279(c); return true;
    case 0x4c527e: fn_004c527e(c); return true;
    case 0x4c5280: fn_004c5280(c); return true;
    case 0x4c528c: fn_004c528c(c); return true;
    case 0x4c5298: fn_004c5298(c); return true;
    case 0x4c529f: fn_004c529f(c); return true;
    case 0x4c52a6: fn_004c52a6(c); return true;
    case 0x4c52a7: fn_004c52a7(c); return true;
    case 0x4c52b2: fn_004c52b2(c); return true;
    case 0x4c52b3: fn_004c52b3(c); return true;
    case 0x4c52b8: fn_004c52b8(c); return true;
    case 0x4c52c2: fn_004c52c2(c); return true;
    case 0x4c52d0: fn_004c52d0(c); return true;
    case 0x4c52fe: fn_004c52fe(c); return true;
    case 0x4c530a: fn_004c530a(c); return true;
    case 0x4c5316: fn_004c5316(c); return true;
    case 0x4c531d: fn_004c531d(c); return true;
    case 0x4c532c: fn_004c532c(c); return true;
    case 0x4c5333: fn_004c5333(c); return true;
    case 0x4c5339: fn_004c5339(c); return true;
    case 0x4c533f: fn_004c533f(c); return true;
    case 0x4c5351: fn_004c5351(c); return true;
    case 0x4c535c: fn_004c535c(c); return true;
    case 0x4c5363: fn_004c5363(c); return true;
    case 0x4c5369: fn_004c5369(c); return true;
    case 0x4c537d: fn_004c537d(c); return true;
    case 0x4c5389: fn_004c5389(c); return true;
    case 0x4c5393: fn_004c5393(c); return true;
    case 0x4c539a: fn_004c539a(c); return true;
    case 0x4c53a1: fn_004c53a1(c); return true;
    case 0x4c53a6: fn_004c53a6(c); return true;
    case 0x4c53b0: fn_004c53b0(c); return true;
    case 0x4c53b4: fn_004c53b4(c); return true;
    case 0x4c53bf: fn_004c53bf(c); return true;
    case 0x4c53c7: fn_004c53c7(c); return true;
    case 0x4c53cb: fn_004c53cb(c); return true;
    case 0x4c53d6: fn_004c53d6(c); return true;
    case 0x4c53d9: fn_004c53d9(c); return true;
    case 0x4c53da: fn_004c53da(c); return true;
    case 0x4c53e1: fn_004c53e1(c); return true;
    case 0x4c53eb: fn_004c53eb(c); return true;
    case 0x4c5400: fn_004c5400(c); return true;
    case 0x4c540f: fn_004c540f(c); return true;
    case 0x4c541a: fn_004c541a(c); return true;
    case 0x4c5420: fn_004c5420(c); return true;
    case 0x4c542b: fn_004c542b(c); return true;
    case 0x4c5435: fn_004c5435(c); return true;
    case 0x4c543d: fn_004c543d(c); return true;
    case 0x4c5447: fn_004c5447(c); return true;
    case 0x4c5451: fn_004c5451(c); return true;
    case 0x4c545b: fn_004c545b(c); return true;
    case 0x4c545f: fn_004c545f(c); return true;
    case 0x4c546a: fn_004c546a(c); return true;
    case 0x4c5473: fn_004c5473(c); return true;
    case 0x4c547d: fn_004c547d(c); return true;
    case 0x4c5481: fn_004c5481(c); return true;
    case 0x4c548b: fn_004c548b(c); return true;
    case 0x4c5492: fn_004c5492(c); return true;
    case 0x4c549c: fn_004c549c(c); return true;
    case 0x4c54a4: fn_004c54a4(c); return true;
    case 0x4c54af: fn_004c54af(c); return true;
    case 0x4c54b9: fn_004c54b9(c); return true;
    case 0x4c54c1: fn_004c54c1(c); return true;
    case 0x4c54cc: fn_004c54cc(c); return true;
    case 0x4c54d8: fn_004c54d8(c); return true;
    case 0x4c54e3: fn_004c54e3(c); return true;
    case 0x4c54e5: fn_004c54e5(c); return true;
    case 0x4c54f0: fn_004c54f0(c); return true;
    case 0x4c5500: fn_004c5500(c); return true;
    case 0x4c550e: fn_004c550e(c); return true;
    case 0x4c5514: fn_004c5514(c); return true;
    case 0x4c551c: fn_004c551c(c); return true;
    case 0x4c5520: fn_004c5520(c); return true;
    case 0x4c5529: fn_004c5529(c); return true;
    case 0x4c5533: fn_004c5533(c); return true;
    case 0x4c5537: fn_004c5537(c); return true;
    case 0x4c553e: fn_004c553e(c); return true;
    case 0x4c5548: fn_004c5548(c); return true;
    case 0x4c554c: fn_004c554c(c); return true;
    case 0x4c554d: fn_004c554d(c); return true;
    case 0x4c554e: fn_004c554e(c); return true;
    case 0x4c5559: fn_004c5559(c); return true;
    case 0x4c5560: fn_004c5560(c); return true;
    case 0x4c55a0: fn_004c55a0(c); return true;
    case 0x4c55b0: fn_004c55b0(c); return true;
    case 0x4c55ba: fn_004c55ba(c); return true;
    case 0x4c55c2: fn_004c55c2(c); return true;
    case 0x4c55d0: fn_004c55d0(c); return true;
    case 0x4c55d8: fn_004c55d8(c); return true;
    case 0x4c55dc: fn_004c55dc(c); return true;
    case 0x4c55e4: fn_004c55e4(c); return true;
    case 0x4c5600: fn_004c5600(c); return true;
    case 0x4c560a: fn_004c560a(c); return true;
    case 0x4c5614: fn_004c5614(c); return true;
    case 0x4c561c: fn_004c561c(c); return true;
    case 0x4c5621: fn_004c5621(c); return true;
    case 0x4c5626: fn_004c5626(c); return true;
    case 0x4c5629: fn_004c5629(c); return true;
    case 0x4c562f: fn_004c562f(c); return true;
    case 0x4c5636: fn_004c5636(c); return true;
    case 0x4c563a: fn_004c563a(c); return true;
    case 0x4c563e: fn_004c563e(c); return true;
    case 0x4c5640: fn_004c5640(c); return true;
    case 0x4c5650: fn_004c5650(c); return true;
    case 0x4c5658: fn_004c5658(c); return true;
    case 0x4c565c: fn_004c565c(c); return true;
    case 0x4c5660: fn_004c5660(c); return true;
    case 0x4c5665: fn_004c5665(c); return true;
    case 0x4c5670: fn_004c5670(c); return true;
    case 0x4c5684: fn_004c5684(c); return true;
    case 0x4c5689: fn_004c5689(c); return true;
    case 0x4c5691: fn_004c5691(c); return true;
    case 0x4c56a0: fn_004c56a0(c); return true;
    case 0x4c56a4: fn_004c56a4(c); return true;
    case 0x4c56a7: fn_004c56a7(c); return true;
    case 0x4c56ac: fn_004c56ac(c); return true;
    case 0x4c56ad: fn_004c56ad(c); return true;
    case 0x4c56b5: fn_004c56b5(c); return true;
    case 0x4c56bd: fn_004c56bd(c); return true;
    case 0x4c56c6: fn_004c56c6(c); return true;
    case 0x4c56c8: fn_004c56c8(c); return true;
    case 0x4c56cd: fn_004c56cd(c); return true;
    case 0x4c56d5: fn_004c56d5(c); return true;
    case 0x4c56da: fn_004c56da(c); return true;
    case 0x4c56e0: fn_004c56e0(c); return true;
    case 0x4c56e7: fn_004c56e7(c); return true;
    case 0x4c56eb: fn_004c56eb(c); return true;
    case 0x4c56f0: fn_004c56f0(c); return true;
    case 0x4c56f3: fn_004c56f3(c); return true;
    case 0x4c56fb: fn_004c56fb(c); return true;
    case 0x4c5703: fn_004c5703(c); return true;
    case 0x4c5705: fn_004c5705(c); return true;
    case 0x4c570e: fn_004c570e(c); return true;
    case 0x4c571d: fn_004c571d(c); return true;
    case 0x4c5725: fn_004c5725(c); return true;
    case 0x4c5740: fn_004c5740(c); return true;
    case 0x4c5757: fn_004c5757(c); return true;
    case 0x4c5764: fn_004c5764(c); return true;
    case 0x4c5781: fn_004c5781(c); return true;
    case 0x4c5784: fn_004c5784(c); return true;
    case 0x4c5790: fn_004c5790(c); return true;
    case 0x4c57a5: fn_004c57a5(c); return true;
    case 0x4c57ad: fn_004c57ad(c); return true;
    case 0x4c57bf: fn_004c57bf(c); return true;
    case 0x4c57c7: fn_004c57c7(c); return true;
    case 0x4c57e4: fn_004c57e4(c); return true;
    case 0x4c57e8: fn_004c57e8(c); return true;
    case 0x4c5802: fn_004c5802(c); return true;
    default: return false;
    }
}
