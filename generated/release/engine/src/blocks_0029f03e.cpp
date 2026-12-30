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
__attribute__((noinline)) void fn_0069f03e(X86 *RECOMP_CTX c) {
    {   /* 0069f03e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x12u);  /* 0069f040 LEA ECX,dword ptr [ESP + 0x12] */
    {   /* 0069f044 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069f045 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f04b CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f050u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f04bu; recomp_jump(c, 0x69f050u); return;
}
__attribute__((noinline)) void fn_0069f050(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0xeu))) & 0xffu);  /* 0069f050 MOV DL,byte ptr [ESP + 0xe] */
    {   /* 0069f054 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f056u; recomp_jump(c, 0x69f082u); return; }  /* 0069f056 JE 0x69f082 */
    c->eip = 0x69f056u; recomp_jump(c, 0x69f058u); return;
}
__attribute__((noinline)) void fn_0069f058(X86 *RECOMP_CTX c) {
    {   /* 0069f058 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (uint32_t)((uint8_t)c->r[2]);  /* 0069f05a MOVZX EDX,DL */
    c->r[1] = 0x41u;  /* 0069f05d MOV ECX,0x41 */
    c->r[7] = (c->r[4] + 0x10u);  /* 0069f062 LEA EDI,dword ptr [ESP + 0x10] */
    rep_stosd(c);  /* 0069f066 STOSD.REP */
    c->r[1] = rd32(0xad7800u);  /* 0069f068 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f06e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 0069f06f LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0069f073 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f074 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f079u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f074u; recomp_jump(c, 0x69f079u); return;
}
__attribute__((noinline)) void fn_0069f079(X86 *RECOMP_CTX c) {
    {   /* 0069f079 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0069f07b LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0069f07f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69f080u; recomp_jump(c, 0x69f089u); return;  /* 0069f080 JMP 0x69f089 */
}
__attribute__((noinline)) void fn_0069f082(X86 *RECOMP_CTX c) {
    {   /* 0069f082 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f084 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69f084u; recomp_jump(c, 0x69f089u); return;
}
__attribute__((noinline)) void fn_0069f089(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x10u);  /* 0069f089 LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 0069f08c CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f091u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x69f08cu; recomp_jump(c, 0x69f091u); return;
}
__attribute__((noinline)) void fn_0069f091(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f091 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f097 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x8u);  /* 0069f099 LEA EDX,dword ptr [ESI + 0x8] */
    {   /* 0069f09c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f09d CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f0a2u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f09du; recomp_jump(c, 0x69f0a2u); return;
}
__attribute__((noinline)) void fn_0069f0a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f0a2 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f0a8 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f0aa ADD ESI,0xc */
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
    {   /* 0069f0ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f0ae CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f0b3u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f0aeu; recomp_jump(c, 0x69f0b3u); return;
}
__attribute__((noinline)) void fn_0069f0b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 0069f0b3 MOV ECX,dword ptr [ESP + 0x11c] */
    {   /* 0069f0ba CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x69f0bfu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x69f0bau; recomp_jump(c, 0x69f0bfu); return;
}
__attribute__((noinline)) void fn_0069f0bf(X86 *RECOMP_CTX c) {
    {   /* 0069f0bf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069f0c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0069f0c1 MOV ESP,EBP */
    {   /* 0069f0c3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f0c4 RET */
}
__attribute__((noinline)) void fn_0069f0d0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0069f0d0 MOV EAX,ECX */
    {   /* 0069f0d2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0069f0d4 MOV dword ptr [EAX],ECX */
    wr16((c->r[0] + 0x4u), (uint16_t)((uint16_t)c->r[1]));  /* 0069f0d6 MOV word ptr [EAX + 0x4],CX */
    wr16((c->r[0] + 0x6u), (uint16_t)((uint16_t)c->r[1]));  /* 0069f0da MOV word ptr [EAX + 0x6],CX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0069f0de MOV dword ptr [EAX + 0x10],ECX */
    wr16((c->r[0] + 0x14u), (uint16_t)((uint16_t)c->r[1]));  /* 0069f0e1 MOV word ptr [EAX + 0x14],CX */
    wr16((c->r[0] + 0x16u), (uint16_t)((uint16_t)c->r[1]));  /* 0069f0e5 MOV word ptr [EAX + 0x16],CX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f0e9 RET */
}
__attribute__((noinline)) void fn_0069f0f0(X86 *RECOMP_CTX c) {
    {   /* 0069f0f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f0f2 PUSH 0x986ac3 */
        uint32_t v_ = 0x986ac3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0069f0f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0069f0fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069f0fe MOV dword ptr FS:[0x0],ESP */
    {   /* 0069f105 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f106 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f107 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069f108 MOV ESI,ECX */
    {   /* 0069f10a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069f10c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0069f10d MOV dword ptr [ESP + 0xc],ESI */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0069f111 MOV dword ptr [ESI],EAX */
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0069f113 MOV word ptr [ESI + 0x4],AX */
    wr16((c->r[6] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0069f117 MOV word ptr [ESI + 0x6],AX */
    c->r[7] = (c->r[6] + 0x10u);  /* 0069f11b LEA EDI,dword ptr [ESI + 0x10] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0069f11e MOV dword ptr [ESP + 0x18],EAX */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0069f122 MOV dword ptr [EDI],EAX */
    wr16((c->r[7] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0069f124 MOV word ptr [EDI + 0x4],AX */
    wr16((c->r[7] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0069f128 MOV word ptr [EDI + 0x6],AX */
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 0069f12c MOV EBX,dword ptr [ESP + 0x30] */
    {   /* 0069f130 CMP EBX,EAX */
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
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 0069f132 MOV byte ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x69f137u; recomp_jump(c, 0x69f170u); return; }  /* 0069f137 JE 0x69f170 */
    c->eip = 0x69f137u; recomp_jump(c, 0x69f139u); return;
}
__attribute__((noinline)) void fn_0069f139(X86 *RECOMP_CTX c) {
    {   /* 0069f139 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0069f13a MOV ECX,EBX */
    {   /* 0069f13c CALL 0x523110 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f141u);
        recomp_call(c, 0x523110u);
    }
    c->eip = 0x69f13cu; recomp_jump(c, 0x69f141u); return;
}
__attribute__((noinline)) void fn_0069f141(X86 *RECOMP_CTX c) {
    {   /* 0069f141 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0069f142 MOV ECX,ESI */
    {   /* 0069f144 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f149u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x69f144u; recomp_jump(c, 0x69f149u); return;
}
__attribute__((noinline)) void fn_0069f149(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0069f149 MOV EAX,dword ptr [EBX] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0069f14b MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0069f14f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0069f150 MOV dword ptr [ESI + 0x8],EAX */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0069f153 MOV ECX,dword ptr [EBX + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0069f156 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0069f15a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0069f15b MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0069f15f MOV dword ptr [ESI + 0xc],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0069f162 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0069f166 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f167 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f168 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0069f169 MOV ECX,EBX */
    {   /* 0069f16b CALL 0x5233f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f170u);
        recomp_call(c, 0x5233f0u);
    }
    c->eip = 0x69f16bu; recomp_jump(c, 0x69f170u); return;
}
__attribute__((noinline)) void fn_0069f170(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0069f170 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0069f174 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0069f175 MOV EAX,ESI */
    {   /* 0069f177 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069f178 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069f179 MOV dword ptr FS:[0x0],ECX */
    {   /* 0069f180 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0069f183 RET 0x14 */
}
__attribute__((noinline)) void fn_0069f190(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0xcu);  /* 0069f190 LEA EAX,dword ptr [ECX + 0xc] */
    {   /* 0069f193 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 0069f195 MOV dword ptr [ECX + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x69f198u; recomp_jump(c, 0x69f1a5u); return; }  /* 0069f198 JE 0x69f1a5 */
    c->eip = 0x69f198u; recomp_jump(c, 0x69f19au); return;
}
__attribute__((noinline)) void fn_0069f19a(X86 *RECOMP_CTX c) {
    {   /* 0069f19a CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69f19du; recomp_jump(c, 0x69f1a5u); return; }  /* 0069f19d JE 0x69f1a5 */
    c->eip = 0x69f19du; recomp_jump(c, 0x69f19fu); return;
}
__attribute__((noinline)) void fn_0069f19f(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0069f19f MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f1a4 RET */
}
__attribute__((noinline)) void fn_0069f1a5(X86 *RECOMP_CTX c) {
    {   /* 0069f1a5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f1a7 RET */
}
__attribute__((noinline)) void fn_0069f1b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 0069f1b0 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 0069f1b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f1b5u; recomp_jump(c, 0x69f1bdu); return; }  /* 0069f1b5 JE 0x69f1bd */
    c->eip = 0x69f1b5u; recomp_jump(c, 0x69f1b7u); return;
}
__attribute__((noinline)) void fn_0069f1b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0069f1b7 MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[0]));  /* 0069f1ba MOV dword ptr [ECX + 0x1c],EAX */
    c->eip = 0x69f1bau; recomp_jump(c, 0x69f1bdu); return;
}
__attribute__((noinline)) void fn_0069f1bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x1cu));  /* 0069f1bd MOV ECX,dword ptr [ECX + 0x1c] */
    {   /* 0069f1c0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f1c2u; recomp_jump(c, 0x69f1cfu); return; }  /* 0069f1c2 JE 0x69f1cf */
    c->eip = 0x69f1c2u; recomp_jump(c, 0x69f1c4u); return;
}
__attribute__((noinline)) void fn_0069f1c4(X86 *RECOMP_CTX c) {
    {   /* 0069f1c4 CMP dword ptr [ECX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69f1c7u; recomp_jump(c, 0x69f1cfu); return; }  /* 0069f1c7 JE 0x69f1cf */
    c->eip = 0x69f1c7u; recomp_jump(c, 0x69f1c9u); return;
}
__attribute__((noinline)) void fn_0069f1c9(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0069f1c9 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f1ce RET */
}
__attribute__((noinline)) void fn_0069f1cf(X86 *RECOMP_CTX c) {
    {   /* 0069f1cf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f1d1 RET */
}
__attribute__((noinline)) void fn_0069f1e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 0069f1e0 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 0069f1e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f1e5u; recomp_jump(c, 0x69f1eau); return; }  /* 0069f1e5 JE 0x69f1ea */
    c->eip = 0x69f1e5u; recomp_jump(c, 0x69f1e7u); return;
}
__attribute__((noinline)) void fn_0069f1e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0069f1e7 MOV EAX,dword ptr [EAX] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f1e9 RET */
}
__attribute__((noinline)) void fn_0069f1ea(X86 *RECOMP_CTX c) {
    {   /* 0069f1ea XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f1ec RET */
}
__attribute__((noinline)) void fn_0069f1f0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0069f1f0 MOV DL,byte ptr [ESP + 0x4] */
    {   /* 0069f1f4 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + 0x4u);  /* 0069f1f6 LEA EAX,dword ptr [ECX + 0x4] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0069f1f9 MOV dword ptr [ECX],EAX */
    if (c->eflags_zf) { c->eip = 0x69f1fbu; recomp_jump(c, 0x69f206u); return; }  /* 0069f1fb JE 0x69f206 */
    c->eip = 0x69f1fbu; recomp_jump(c, 0x69f1fdu); return;
}
__attribute__((noinline)) void fn_0069f1fd(X86 *RECOMP_CTX c) {
    {   /* 0069f1fd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f1ffu; recomp_jump(c, 0x69f219u); return; }  /* 0069f1ff JE 0x69f219 */
    c->eip = 0x69f1ffu; recomp_jump(c, 0x69f201u); return;
}
__attribute__((noinline)) void fn_0069f201(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0069f201 MOV EAX,dword ptr [EAX + 0x4] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0069f204 MOV dword ptr [ECX],EAX */
    c->eip = 0x69f204u; recomp_jump(c, 0x69f206u); return;
}
__attribute__((noinline)) void fn_0069f206(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 0069f206 MOV ECX,dword ptr [ECX] */
    {   /* 0069f208 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f20au; recomp_jump(c, 0x69f219u); return; }  /* 0069f20a JE 0x69f219 */
    c->eip = 0x69f20au; recomp_jump(c, 0x69f20cu); return;
}
__attribute__((noinline)) void fn_0069f20c(X86 *RECOMP_CTX c) {
    {   /* 0069f20c CMP dword ptr [ECX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69f20fu; recomp_jump(c, 0x69f219u); return; }  /* 0069f20f JE 0x69f219 */
    c->eip = 0x69f20fu; recomp_jump(c, 0x69f211u); return;
}
__attribute__((noinline)) void fn_0069f211(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0069f211 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069f216 RET 0x4 */
}
__attribute__((noinline)) void fn_0069f219(X86 *RECOMP_CTX c) {
    {   /* 0069f219 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069f21b RET 0x4 */
}
__attribute__((noinline)) void fn_0069f220(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0069f220 MOV EAX,dword ptr [ECX] */
    {   /* 0069f222 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f224u; recomp_jump(c, 0x69f23au); return; }  /* 0069f224 JE 0x69f23a */
    c->eip = 0x69f224u; recomp_jump(c, 0x69f226u); return;
}
__attribute__((noinline)) void fn_0069f226(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0069f226 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0069f229 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0069f22b MOV dword ptr [ECX],EAX */
    if (c->eflags_zf) { c->eip = 0x69f22du; recomp_jump(c, 0x69f23au); return; }  /* 0069f22d JE 0x69f23a */
    c->eip = 0x69f22du; recomp_jump(c, 0x69f22fu); return;
}
__attribute__((noinline)) void fn_0069f22f(X86 *RECOMP_CTX c) {
    {   /* 0069f22f CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69f232u; recomp_jump(c, 0x69f23au); return; }  /* 0069f232 JE 0x69f23a */
    c->eip = 0x69f232u; recomp_jump(c, 0x69f234u); return;
}
__attribute__((noinline)) void fn_0069f234(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0069f234 MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f239 RET */
}
__attribute__((noinline)) void fn_0069f23a(X86 *RECOMP_CTX c) {
    {   /* 0069f23a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f23c RET */
}
__attribute__((noinline)) void fn_0069f240(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[1] + 0x4u);  /* 0069f240 LEA EAX,dword ptr [ECX + 0x4] */
    {   /* 0069f243 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069f245 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069f247 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x69f248u; recomp_jump(c, 0x69f261u); return; }  /* 0069f248 JE 0x69f261 */
    c->eip = 0x69f248u; recomp_jump(c, 0x69f24au); return;
}
__attribute__((noinline)) void fn_0069f24a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0069f24a MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0069f24d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f24fu; recomp_jump(c, 0x69f261u); return; }  /* 0069f24f JE 0x69f261 */
    c->eip = 0x69f24fu; recomp_jump(c, 0x69f251u); return;
}
__attribute__((noinline)) void fn_0069f251(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0069f251 MOV ESI,dword ptr [ESP + 0x8] */
    c->eip = 0x69f251u; recomp_jump(c, 0x69f255u); return;
}
__attribute__((noinline)) void fn_0069f255(X86 *RECOMP_CTX c) {
    {   /* 0069f255 CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x69f257u; recomp_jump(c, 0x69f267u); return; }  /* 0069f257 JGE 0x69f267 */
    c->eip = 0x69f257u; recomp_jump(c, 0x69f259u); return;
}
__attribute__((noinline)) void fn_0069f259(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0069f259 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0069f25c INC EDX */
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
    {   /* 0069f25d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69f25fu; recomp_jump(c, 0x69f255u); return; }  /* 0069f25f JNE 0x69f255 */
    c->eip = 0x69f25fu; recomp_jump(c, 0x69f261u); return;
}
__attribute__((noinline)) void fn_0069f261(X86 *RECOMP_CTX c) {
    {   /* 0069f261 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069f263 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069f264 RET 0x4 */
}
__attribute__((noinline)) void fn_0069f267(X86 *RECOMP_CTX c) {
    {   /* 0069f267 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f269u; recomp_jump(c, 0x69f261u); return; }  /* 0069f269 JE 0x69f261 */
    c->eip = 0x69f269u; recomp_jump(c, 0x69f26bu); return;
}
__attribute__((noinline)) void fn_0069f26b(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0069f26b MOV dword ptr [ECX],EAX */
    {   /* 0069f26d CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69f270u; recomp_jump(c, 0x69f261u); return; }  /* 0069f270 JE 0x69f261 */
    c->eip = 0x69f270u; recomp_jump(c, 0x69f272u); return;
}
__attribute__((noinline)) void fn_0069f272(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0069f272 MOV EAX,0x1 */
    {   /* 0069f277 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069f278 RET 0x4 */
}
__attribute__((noinline)) void fn_0069f280(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0069f280 MOV EAX,dword ptr [ECX] */
    {   /* 0069f282 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f284u; recomp_jump(c, 0x69f289u); return; }  /* 0069f284 JE 0x69f289 */
    c->eip = 0x69f284u; recomp_jump(c, 0x69f286u); return;
}
__attribute__((noinline)) void fn_0069f286(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0069f286 MOV EAX,dword ptr [EAX] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f288 RET */
}
__attribute__((noinline)) void fn_0069f289(X86 *RECOMP_CTX c) {
    {   /* 0069f289 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f28b RET */
}
__attribute__((noinline)) void fn_0069f290(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae6888u);  /* 0069f290 MOV EAX,dword ptr [0xae6888] */
    {   /* 0069f295 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69f297u; recomp_jump(c, 0x69f2cfu); return; }  /* 0069f297 JNE 0x69f2cf */
    c->eip = 0x69f297u; recomp_jump(c, 0x69f299u); return;
}
__attribute__((noinline)) void fn_0069f299(X86 *RECOMP_CTX c) {
    {   /* 0069f299 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f29b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f2a0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x69f29bu; recomp_jump(c, 0x69f2a0u); return;
}
__attribute__((noinline)) void fn_0069f2a0(X86 *RECOMP_CTX c) {
    {   /* 0069f2a0 ADD ESP,0x4 */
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
    {   /* 0069f2a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f2a5u; recomp_jump(c, 0x69f2c8u); return; }  /* 0069f2a5 JE 0x69f2c8 */
    c->eip = 0x69f2a5u; recomp_jump(c, 0x69f2a7u); return;
}
__attribute__((noinline)) void fn_0069f2a7(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0069f2a7 MOV dword ptr [EAX + 0x4],0x0 */
    wr32((c->r[0] + 0x8u), (uint32_t)(0x0u));  /* 0069f2ae MOV dword ptr [EAX + 0x8],0x0 */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 0069f2b5 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0xcu), (uint32_t)(0x0u));  /* 0069f2bb MOV dword ptr [EAX + 0xc],0x0 */
    wr32(0xae6888u, (uint32_t)(c->r[0]));  /* 0069f2c2 MOV dword ptr [0xae6888],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f2c7 RET */
}
__attribute__((noinline)) void fn_0069f2c8(X86 *RECOMP_CTX c) {
    {   /* 0069f2c8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae6888u, (uint32_t)(c->r[0]));  /* 0069f2ca MOV dword ptr [0xae6888],EAX */
    c->eip = 0x69f2cau; recomp_jump(c, 0x69f2cfu); return;
}
__attribute__((noinline)) void fn_0069f2cf(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f2cf RET */
}
__attribute__((noinline)) void fn_0069f2d0(X86 *RECOMP_CTX c) {
    {   /* 0069f2d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f2d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0069f2d2 MOV EDI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0069f2d4 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f2da XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069f2dc CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f2e1u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x69f2dcu; recomp_jump(c, 0x69f2e1u); return;
}
__attribute__((noinline)) void fn_0069f2e1(X86 *RECOMP_CTX c) {
    {   /* 0069f2e1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f2e3u; recomp_jump(c, 0x69f2eau); return; }  /* 0069f2e3 JE 0x69f2ea */
    c->eip = 0x69f2e3u; recomp_jump(c, 0x69f2e5u); return;
}
__attribute__((noinline)) void fn_0069f2e5(X86 *RECOMP_CTX c) {
    c->r[6] = 0x6u;  /* 0069f2e5 MOV ESI,0x6 */
    c->eip = 0x69f2e5u; recomp_jump(c, 0x69f2eau); return;
}
__attribute__((noinline)) void fn_0069f2ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0069f2ea MOV EAX,dword ptr [EDI] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0069f2ec LEA EDX,dword ptr [EAX + 0x1] */
    ;  /* 0069f2ef NOP */
    c->eip = 0x69f2efu; recomp_jump(c, 0x69f2f0u); return;
}
__attribute__((noinline)) void fn_0069f2f0(X86 *RECOMP_CTX c) {
L_0069f2f0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0069f2f0 MOV CL,byte ptr [EAX] */
    {   /* 0069f2f2 INC EAX */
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
    {   /* 0069f2f3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0069f2f0u); }  /* 0069f2f5 JNE 0x69f2f0 */
    c->eip = 0x69f2f5u; recomp_jump(c, 0x69f2f7u); return;
}
__attribute__((noinline)) void fn_0069f2f7(X86 *RECOMP_CTX c) {
    {   /* 0069f2f7 SUB EAX,EDX */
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
    c->r[6] = (c->r[6] + c->r[0] + 0x10u);  /* 0069f2f9 LEA ESI,dword ptr [ESI + EAX*0x1 + 0x10] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0069f2fd MOV AL,byte ptr [0xad7838] */
    {   /* 0069f302 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f304u; recomp_jump(c, 0x69f36eu); return; }  /* 0069f304 JE 0x69f36e */
    c->eip = 0x69f304u; recomp_jump(c, 0x69f306u); return;
}
__attribute__((noinline)) void fn_0069f306(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0069f306 MOV EAX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[0] + 0x88u));  /* 0069f30b MOV EDI,dword ptr [EAX + 0x88] */
    {   /* 0069f311 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f313u; recomp_jump(c, 0x69f353u); return; }  /* 0069f313 JE 0x69f353 */
    c->eip = 0x69f313u; recomp_jump(c, 0x69f315u); return;
}
__attribute__((noinline)) void fn_0069f315(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0069f315 MOV ECX,dword ptr [EDI] */
    {   /* 0069f317 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f318 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f31du);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69f318u; recomp_jump(c, 0x69f31du); return;
}
__attribute__((noinline)) void fn_0069f31d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x5u));  /* 0069f31d MOV EDX,dword ptr [EDI + 0x5] */
    {   /* 0069f320 ADD ESP,0x4 */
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
    {   /* 0069f323 PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f328 PUSH 0x209 */
        uint32_t v_ = 0x209u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f32d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 0069f32e MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0069f330 MOV ECX,EAX */
    {   /* 0069f332 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x69f338u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x69f332u; recomp_jump(c, 0x69f338u); return;
}
__attribute__((noinline)) void fn_0069f338(X86 *RECOMP_CTX c) {
    {   /* 0069f338 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0069f339 MOV EAX,dword ptr [EDI] */
    c->r[1] = (uint32_t)((uint16_t)c->r[6]);  /* 0069f33b MOVZX ECX,SI */
    {   /* 0069f33e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f33f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f340 PUSH 0x9eec60 */
        uint32_t v_ = 0x9eec60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f345 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f34au);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x69f345u; recomp_jump(c, 0x69f34au); return;
}
__attribute__((noinline)) void fn_0069f34a(X86 *RECOMP_CTX c) {
    {   /* 0069f34a ADD ESP,0x1c */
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
    {   /* 0069f34d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 0069f34e MOV AX,SI */
    {   /* 0069f351 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f352 RET */
}
__attribute__((noinline)) void fn_0069f353(X86 *RECOMP_CTX c) {
    {   /* 0069f353 PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((uint16_t)c->r[6]);  /* 0069f358 MOVZX EDX,SI */
    {   /* 0069f35b PUSH 0x209 */
        uint32_t v_ = 0x209u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f360 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f361 PUSH 0x9eec2c */
        uint32_t v_ = 0x9eec2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f366 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f36bu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x69f366u; recomp_jump(c, 0x69f36bu); return;
}
__attribute__((noinline)) void fn_0069f36b(X86 *RECOMP_CTX c) {
    {   /* 0069f36b ADD ESP,0x10 */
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
    c->eip = 0x69f36bu; recomp_jump(c, 0x69f36eu); return;
}
__attribute__((noinline)) void fn_0069f36e(X86 *RECOMP_CTX c) {
    {   /* 0069f36e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[6]) & 0xffffu);  /* 0069f36f MOV AX,SI */
    {   /* 0069f372 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f373 RET */
}
__attribute__((noinline)) void fn_0069f380(X86 *RECOMP_CTX c) {
    {   /* 0069f380 SUB ESP,0x1c */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0069f383 MOV AL,byte ptr [0xad7838] */
    {   /* 0069f388 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f389 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f38a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069f38b MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0069f38d MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f393 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0069f395 MOV dword ptr [ESP + 0x24],EBX */
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 0069f399 MOV EBP,dword ptr [ECX + 0x14] */
    {   /* 0069f39c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0069f39d MOV dword ptr [ESP + 0x20],EBX */
    {   /* 0069f3a1 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f3a6u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x69f3a1u; recomp_jump(c, 0x69f3a6u); return;
}
__attribute__((noinline)) void fn_0069f3a6(X86 *RECOMP_CTX c) {
    {   /* 0069f3a6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f3a8u; recomp_jump(c, 0x69f3ddu); return; }  /* 0069f3a8 JE 0x69f3dd */
    c->eip = 0x69f3a8u; recomp_jump(c, 0x69f3aau); return;
}
__attribute__((noinline)) void fn_0069f3aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f3aa MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f3b0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0069f3b2 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0069f3b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x4b4f4c42u));  /* 0069f3b7 MOV dword ptr [ESP + 0x2c],0x4b4f4c42 */
    {   /* 0069f3bf CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f3c4u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69f3bfu; recomp_jump(c, 0x69f3c4u); return;
}
__attribute__((noinline)) void fn_0069f3c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f3c4 MOV ECX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0069f3ca MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0069f3cd PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 0069f3cf LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 0069f3d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0069f3d4 MOV dword ptr [ESP + 0x28],EDX */
    {   /* 0069f3d8 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f3ddu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69f3d8u; recomp_jump(c, 0x69f3ddu); return;
}
__attribute__((noinline)) void fn_0069f3dd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0069f3dd MOV EDI,dword ptr [ESI] */
    c->r[0] = c->r[7];  /* 0069f3df MOV EAX,EDI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0069f3e1 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x69f3e1u; recomp_jump(c, 0x69f3e4u); return;
}
__attribute__((noinline)) void fn_0069f3e4(X86 *RECOMP_CTX c) {
L_0069f3e4: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0069f3e4 MOV CL,byte ptr [EAX] */
    {   /* 0069f3e6 INC EAX */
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
    {   /* 0069f3e7 CMP CL,BL */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0069f3e4u); }  /* 0069f3e9 JNE 0x69f3e4 */
    c->eip = 0x69f3e9u; recomp_jump(c, 0x69f3ebu); return;
}
__attribute__((noinline)) void fn_0069f3eb(X86 *RECOMP_CTX c) {
    {   /* 0069f3eb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x17u);  /* 0069f3ed LEA ECX,dword ptr [ESP + 0x17] */
    {   /* 0069f3f1 SUB EAX,EDX */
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
    {   /* 0069f3f3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069f3f4 MOV ECX,dword ptr [0xad7800] */
    wr8((c->r[4] + 0x1bu), (uint8_t)((uint8_t)c->r[0]));  /* 0069f3fa MOV byte ptr [ESP + 0x1b],AL */
    {   /* 0069f3fe CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f403u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69f3feu; recomp_jump(c, 0x69f403u); return;
}
__attribute__((noinline)) void fn_0069f403(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0069f403 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0069f407 CMP AL,BL */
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
    if (c->eflags_zf) { c->eip = 0x69f409u; recomp_jump(c, 0x69f41bu); return; }  /* 0069f409 JE 0x69f41b */
    c->eip = 0x69f409u; recomp_jump(c, 0x69f40bu); return;
}
__attribute__((noinline)) void fn_0069f40b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f40b MOV ECX,dword ptr [0xad7800] */
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 0069f411 MOVZX EDX,AL */
    {   /* 0069f414 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f415 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f416 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f41bu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69f416u; recomp_jump(c, 0x69f41bu); return;
}
__attribute__((noinline)) void fn_0069f41b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f41b MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f421 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 0069f423 LEA EAX,dword ptr [ESI + 0x8] */
    {   /* 0069f426 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f427 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f42cu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69f427u; recomp_jump(c, 0x69f42cu); return;
}
__attribute__((noinline)) void fn_0069f42c(X86 *RECOMP_CTX c) {
    {   /* 0069f42c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x20u);  /* 0069f42e LEA ECX,dword ptr [ESI + 0x20] */
    {   /* 0069f431 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069f432 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f438 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f43du);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69f438u; recomp_jump(c, 0x69f43du); return;
}
__attribute__((noinline)) void fn_0069f43d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f43d MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f443 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x21u);  /* 0069f445 LEA EDX,dword ptr [ESI + 0x21] */
    {   /* 0069f448 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f449 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f44eu);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x69f449u; recomp_jump(c, 0x69f44eu); return;
}
__attribute__((noinline)) void fn_0069f44e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0069f44e MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0069f451 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0069f453 MOV dword ptr [ESP + 0x14],EBX */
    if (c->eflags_zf) { c->eip = 0x69f457u; recomp_jump(c, 0x69f460u); return; }  /* 0069f457 JE 0x69f460 */
    c->eip = 0x69f457u; recomp_jump(c, 0x69f459u); return;
}
__attribute__((noinline)) void fn_0069f459(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0069f459 MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0069f45c MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x69f45cu; recomp_jump(c, 0x69f460u); return;
}
__attribute__((noinline)) void fn_0069f460(X86 *RECOMP_CTX c) {
    {   /* 0069f460 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0069f462 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0069f466 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069f467 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f46d CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f472u);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x69f46du; recomp_jump(c, 0x69f472u); return;
}
__attribute__((noinline)) void fn_0069f472(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0069f472 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0069f475 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0069f477 MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x69f47bu; recomp_jump(c, 0x69f484u); return; }  /* 0069f47b JE 0x69f484 */
    c->eip = 0x69f47bu; recomp_jump(c, 0x69f47du); return;
}
__attribute__((noinline)) void fn_0069f47d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0069f47d MOV EDX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0069f480 MOV dword ptr [ESP + 0x18],EDX */
    c->eip = 0x69f480u; recomp_jump(c, 0x69f484u); return;
}
__attribute__((noinline)) void fn_0069f484(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f484 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f48a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0069f48c LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0069f490 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f491 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f496u);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x69f491u; recomp_jump(c, 0x69f496u); return;
}
__attribute__((noinline)) void fn_0069f496(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x18u));  /* 0069f496 MOV ESI,dword ptr [ESI + 0x18] */
    {   /* 0069f499 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0069f49b MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x69f49fu; recomp_jump(c, 0x69f4a8u); return; }  /* 0069f49f JE 0x69f4a8 */
    c->eip = 0x69f49fu; recomp_jump(c, 0x69f4a1u); return;
}
__attribute__((noinline)) void fn_0069f4a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0069f4a1 MOV ECX,dword ptr [ESI + 0xc] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0069f4a4 MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x69f4a4u; recomp_jump(c, 0x69f4a8u); return;
}
__attribute__((noinline)) void fn_0069f4a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f4a8 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f4ae PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0069f4b0 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0069f4b4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f4b5 CALL 0x45a020 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f4bau);
        recomp_call(c, 0x45a020u);
    }
    c->eip = 0x69f4b5u; recomp_jump(c, 0x69f4bau); return;
}
__attribute__((noinline)) void fn_0069f4ba(X86 *RECOMP_CTX c) {
    {   /* 0069f4ba CMP byte ptr [0xad7838],BL */
        uint32_t ad_ = 0xad7838u;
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
    if (c->eflags_zf) { c->eip = 0x69f4c0u; recomp_jump(c, 0x69f527u); return; }  /* 0069f4c0 JE 0x69f527 */
    c->eip = 0x69f4c0u; recomp_jump(c, 0x69f4c2u); return;
}
__attribute__((noinline)) void fn_0069f4c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0069f4c2 MOV EAX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[0] + 0x88u));  /* 0069f4c7 MOV EDI,dword ptr [EAX + 0x88] */
    {   /* 0069f4cd CMP EDI,EBX */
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
    c->r[6] = rd32((c->r[0] + 0x14u));  /* 0069f4cf MOV ESI,dword ptr [EAX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x69f4d2u; recomp_jump(c, 0x69f50du); return; }  /* 0069f4d2 JE 0x69f50d */
    c->eip = 0x69f4d2u; recomp_jump(c, 0x69f4d4u); return;
}
__attribute__((noinline)) void fn_0069f4d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0069f4d4 MOV EAX,dword ptr [EDI] */
    {   /* 0069f4d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f4d7 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f4dcu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69f4d7u; recomp_jump(c, 0x69f4dcu); return;
}
__attribute__((noinline)) void fn_0069f4dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x5u));  /* 0069f4dc MOV ECX,dword ptr [EDI + 0x5] */
    c->r[2] = rd32(c->r[0]);  /* 0069f4df MOV EDX,dword ptr [EAX] */
    {   /* 0069f4e1 ADD ESP,0x4 */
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
    {   /* 0069f4e4 PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f4e9 PUSH 0x22f */
        uint32_t v_ = 0x22fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f4ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0069f4ef MOV ECX,EAX */
    {   /* 0069f4f1 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x69f4f7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x69f4f1u; recomp_jump(c, 0x69f4f7u); return;
}
__attribute__((noinline)) void fn_0069f4f7(X86 *RECOMP_CTX c) {
    {   /* 0069f4f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0069f4f8 MOV EAX,dword ptr [EDI] */
    {   /* 0069f4fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f4fb SUB ESI,EBP */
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
    {   /* 0069f4fd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f4fe PUSH 0x9eed78 */
        uint32_t v_ = 0x9eed78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f503 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f508u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x69f503u; recomp_jump(c, 0x69f508u); return;
}
__attribute__((noinline)) void fn_0069f508(X86 *RECOMP_CTX c) {
    {   /* 0069f508 ADD ESP,0x1c */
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
    c->eip = 0x69f50bu; recomp_jump(c, 0x69f527u); return;  /* 0069f50b JMP 0x69f527 */
}
__attribute__((noinline)) void fn_0069f50d(X86 *RECOMP_CTX c) {
    {   /* 0069f50d PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f512 PUSH 0x22f */
        uint32_t v_ = 0x22fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f517 SUB ESI,EBP */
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
    {   /* 0069f519 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f51a PUSH 0x9eed44 */
        uint32_t v_ = 0x9eed44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f51f CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f524u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x69f51fu; recomp_jump(c, 0x69f524u); return;
}
__attribute__((noinline)) void fn_0069f524(X86 *RECOMP_CTX c) {
    {   /* 0069f524 ADD ESP,0x10 */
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
    c->eip = 0x69f524u; recomp_jump(c, 0x69f527u); return;
}
__attribute__((noinline)) void fn_0069f527(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f527 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f52d CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f532u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x69f52du; recomp_jump(c, 0x69f532u); return;
}
__attribute__((noinline)) void fn_0069f532(X86 *RECOMP_CTX c) {
    {   /* 0069f532 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f534u; recomp_jump(c, 0x69f569u); return; }  /* 0069f534 JE 0x69f569 */
    c->eip = 0x69f534u; recomp_jump(c, 0x69f536u); return;
}
__attribute__((noinline)) void fn_0069f536(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f536 MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0069f53c MOV EDI,dword ptr [ESP + 0x20] */
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0069f540 MOV ESI,dword ptr [ECX + 0x14] */
    c->r[2] = (c->r[7] + 0xffffu);  /* 0069f543 LEA EDX,dword ptr [EDI + 0xffff] */
    {   /* 0069f549 CMP ESI,EDX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x69f54bu; recomp_jump(c, 0x69f564u); return; }  /* 0069f54b JBE 0x69f564 */
    c->eip = 0x69f54bu; recomp_jump(c, 0x69f54du); return;
}
__attribute__((noinline)) void fn_0069f54d(X86 *RECOMP_CTX c) {
    {   /* 0069f54d PUSH 0x22f */
        uint32_t v_ = 0x22fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f552 PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f557 PUSH 0x9eecf8 */
        uint32_t v_ = 0x9eecf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f55c CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f561u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69f55cu; recomp_jump(c, 0x69f561u); return;
}
__attribute__((noinline)) void fn_0069f561(X86 *RECOMP_CTX c) {
    {   /* 0069f561 ADD ESP,0xc */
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
    c->eip = 0x69f561u; recomp_jump(c, 0x69f564u); return;
}
__attribute__((noinline)) void fn_0069f564(X86 *RECOMP_CTX c) {
    {   /* 0069f564 SUB ESI,EDI */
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
    wr16(c->r[7], (uint16_t)((uint16_t)c->r[6]));  /* 0069f566 MOV word ptr [EDI],SI */
    c->eip = 0x69f566u; recomp_jump(c, 0x69f569u); return;
}
__attribute__((noinline)) void fn_0069f569(X86 *RECOMP_CTX c) {
    {   /* 0069f569 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069f56a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069f56b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069f56c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0069f56d ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069f570 RET */
}
__attribute__((noinline)) void fn_0069f580(X86 *RECOMP_CTX c) {
    {   /* 0069f580 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f582 PUSH 0x986ae3 */
        uint32_t v_ = 0x986ae3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0069f587 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0069f58d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069f58e MOV dword ptr FS:[0x0],ESP */
    {   /* 0069f595 SUB ESP,0x10 */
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
    {   /* 0069f598 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f599 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f59a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069f59c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f59d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0069f59e MOV EBP,ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0069f5a0 MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0069f5a4 MOV dword ptr [ESP + 0x1c],EBX */
    c->r[1] = rd32((c->r[5] + 0x18u));  /* 0069f5a8 MOV ECX,dword ptr [EBP + 0x18] */
    c->r[0] = (c->r[4] + 0x18u);  /* 0069f5ab LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0069f5af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 0069f5b0 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 0069f5b4 CALL 0x526130 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f5b9u);
        recomp_call(c, 0x526130u);
    }
    c->eip = 0x69f5b4u; recomp_jump(c, 0x69f5b9u); return;
}
__attribute__((noinline)) void fn_0069f5b9(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0x18u);  /* 0069f5b9 LEA EDI,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0069f5bd MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x69f5bdu; recomp_jump(c, 0x69f5c1u); return;
}
__attribute__((noinline)) void fn_0069f5c1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0069f5c1 MOV ESI,dword ptr [EDI] */
    {   /* 0069f5c3 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69f5c5u; recomp_jump(c, 0x69f64du); return; }  /* 0069f5c5 JE 0x69f64d */
    c->eip = 0x69f5c5u; recomp_jump(c, 0x69f5cbu); return;
}
__attribute__((noinline)) void fn_0069f5cb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x14u))) & 0xffffu);  /* 0069f5cb MOV AX,word ptr [ESI + 0x14] */
    {   /* 0069f5cf CMP AX,0xffff */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0069f5d3 MOV EDI,dword ptr [EDI + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x69f5d6u; recomp_jump(c, 0x69f5ebu); return; }  /* 0069f5d6 JNE 0x69f5eb */
    c->eip = 0x69f5d6u; recomp_jump(c, 0x69f5d8u); return;
}
__attribute__((noinline)) void fn_0069f5d8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0069f5d8 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0069f5db LEA EDX,dword ptr [EAX + 0x1] */
    c->r[7] = c->r[7];  /* 0069f5de MOV EDI,EDI */
    c->eip = 0x69f5deu; recomp_jump(c, 0x69f5e0u); return;
}
__attribute__((noinline)) void fn_0069f5e0(X86 *RECOMP_CTX c) {
L_0069f5e0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0069f5e0 MOV CL,byte ptr [EAX] */
    {   /* 0069f5e2 INC EAX */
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
    {   /* 0069f5e3 CMP CL,BL */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0069f5e0u); }  /* 0069f5e5 JNE 0x69f5e0 */
    c->eip = 0x69f5e5u; recomp_jump(c, 0x69f5e7u); return;
}
__attribute__((noinline)) void fn_0069f5e7(X86 *RECOMP_CTX c) {
    {   /* 0069f5e7 SUB EAX,EDX */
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
    c->eip = 0x69f5e9u; recomp_jump(c, 0x69f5eeu); return;  /* 0069f5e9 JMP 0x69f5ee */
}
__attribute__((noinline)) void fn_0069f5eb(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0069f5eb MOVZX EAX,AX */
    c->eip = 0x69f5ebu; recomp_jump(c, 0x69f5eeu); return;
}
__attribute__((noinline)) void fn_0069f5ee(X86 *RECOMP_CTX c) {
    {   /* 0069f5ee CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69f5f0u; recomp_jump(c, 0x69f645u); return; }  /* 0069f5f0 JE 0x69f645 */
    c->eip = 0x69f5f0u; recomp_jump(c, 0x69f5f2u); return;
}
__attribute__((noinline)) void fn_0069f5f2(X86 *RECOMP_CTX c) {
    {   /* 0069f5f2 CMP byte ptr [EBP + 0x20],BL */
        uint32_t ad_ = (c->r[5] + 0x20u);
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
    if (c->eflags_zf) { c->eip = 0x69f5f5u; recomp_jump(c, 0x69f5fdu); return; }  /* 0069f5f5 JE 0x69f5fd */
    c->eip = 0x69f5f5u; recomp_jump(c, 0x69f5f7u); return;
}
__attribute__((noinline)) void fn_0069f5f7(X86 *RECOMP_CTX c) {
    {   /* 0069f5f7 CMP dword ptr [ESP + 0x10],EBX */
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
    if (!c->eflags_zf) { c->eip = 0x69f5fbu; recomp_jump(c, 0x69f645u); return; }  /* 0069f5fb JNE 0x69f645 */
    c->eip = 0x69f5fbu; recomp_jump(c, 0x69f5fdu); return;
}
__attribute__((noinline)) void fn_0069f5fd(X86 *RECOMP_CTX c) {
    {   /* 0069f5fd PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f5ff CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f604u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x69f5ffu; recomp_jump(c, 0x69f604u); return;
}
__attribute__((noinline)) void fn_0069f604(X86 *RECOMP_CTX c) {
    {   /* 0069f604 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0069f607 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0069f60b CMP EAX,EBX */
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
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0069f60d MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x69f612u; recomp_jump(c, 0x69f632u); return; }  /* 0069f612 JE 0x69f632 */
    c->eip = 0x69f612u; recomp_jump(c, 0x69f614u); return;
}
__attribute__((noinline)) void fn_0069f614(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0069f614 MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0069f618 MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 0069f61c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f61d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0069f61e MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0069f622 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0069f623 MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 0069f627 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f628 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0069f629 MOV ECX,EAX */
    {   /* 0069f62b CALL 0x69f0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f630u);
        recomp_call(c, 0x69f0f0u);
    }
    c->eip = 0x69f62bu; recomp_jump(c, 0x69f630u); return;
}
__attribute__((noinline)) void fn_0069f630(X86 *RECOMP_CTX c) {
    c->eip = 0x69f630u; recomp_jump(c, 0x69f634u); return;  /* 0069f630 JMP 0x69f634 */
}
__attribute__((noinline)) void fn_0069f632(X86 *RECOMP_CTX c) {
    {   /* 0069f632 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x69f632u; recomp_jump(c, 0x69f634u); return;
}
__attribute__((noinline)) void fn_0069f634(X86 *RECOMP_CTX c) {
    {   /* 0069f634 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xcu);  /* 0069f635 LEA ECX,dword ptr [EBP + 0xc] */
    wr8((c->r[4] + 0x2cu), (uint8_t)((uint8_t)c->r[3]));  /* 0069f638 MOV byte ptr [ESP + 0x2c],BL */
    {   /* 0069f63c CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f641u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x69f63cu; recomp_jump(c, 0x69f641u); return;
}
__attribute__((noinline)) void fn_0069f641(X86 *RECOMP_CTX c) {
    {   /* 0069f641 INC dword ptr [ESP + 0x10] */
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
    c->eip = 0x69f641u; recomp_jump(c, 0x69f645u); return;
}
__attribute__((noinline)) void fn_0069f645(X86 *RECOMP_CTX c) {
    {   /* 0069f645 CMP EDI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x69f647u; recomp_jump(c, 0x69f5c1u); return; }  /* 0069f647 JNE 0x69f5c1 */
    c->eip = 0x69f647u; recomp_jump(c, 0x69f64du); return;
}
__attribute__((noinline)) void fn_0069f64d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0069f64d LEA ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 0069f651 MOV dword ptr [ESP + 0x28],0xffffffff */
    {   /* 0069f659 CALL 0x525620 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f65eu);
        recomp_call(c, 0x525620u);
    }
    c->eip = 0x69f659u; recomp_jump(c, 0x69f65eu); return;
}
__attribute__((noinline)) void fn_0069f65e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0069f65e MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0069f662 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069f663 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069f664 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069f665 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069f666 MOV dword ptr FS:[0x0],ECX */
    {   /* 0069f66d ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0069f670 RET 0x10 */
}
__attribute__((noinline)) void fn_0069f680(X86 *RECOMP_CTX c) {
    {   /* 0069f680 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0069f681 MOV EBP,ESP */
    {   /* 0069f683 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069f686 SUB ESP,0x12c */
        uint32_t a_ = c->r[4], b_ = 0x12cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad3404u);  /* 0069f68c MOV EAX,dword ptr [0xad3404] */
    {   /* 0069f691 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f692 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069f693 MOV ESI,ECX */
    c->r[1] = rd32(0xad7800u);  /* 0069f695 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f69b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069f69d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x134u), (uint32_t)(c->r[0]));  /* 0069f69e MOV dword ptr [ESP + 0x134],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0069f6a5 MOV dword ptr [ESP + 0x14],EBX */
    {   /* 0069f6a9 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f6aeu);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x69f6a9u; recomp_jump(c, 0x69f6aeu); return;
}
__attribute__((noinline)) void fn_0069f6ae(X86 *RECOMP_CTX c) {
    {   /* 0069f6ae TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f6b0u; recomp_jump(c, 0x69f750u); return; }  /* 0069f6b0 JE 0x69f750 */
    c->eip = 0x69f6b0u; recomp_jump(c, 0x69f6b6u); return;
}
__attribute__((noinline)) void fn_0069f6b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f6b6 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f6bc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0069f6be LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0069f6c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f6c3 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f6c8u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f6c3u; recomp_jump(c, 0x69f6c8u); return;
}
__attribute__((noinline)) void fn_0069f6c8(X86 *RECOMP_CTX c) {
    {   /* 0069f6c8 CMP dword ptr [ESP + 0x24],0x4b4f4c42 */
        uint32_t ad_ = (c->r[4] + 0x24u);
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
    if (c->eflags_zf) { c->eip = 0x69f6d0u; recomp_jump(c, 0x69f73bu); return; }  /* 0069f6d0 JE 0x69f73b */
    c->eip = 0x69f6d0u; recomp_jump(c, 0x69f6d2u); return;
}
__attribute__((noinline)) void fn_0069f6d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0069f6d2 MOV EAX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[0] + 0x84u));  /* 0069f6d7 MOV EDI,dword ptr [EAX + 0x84] */
    {   /* 0069f6dd CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69f6dfu; recomp_jump(c, 0x69f71cu); return; }  /* 0069f6df JE 0x69f71c */
    c->eip = 0x69f6dfu; recomp_jump(c, 0x69f6e1u); return;
}
__attribute__((noinline)) void fn_0069f6e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0069f6e1 MOV ECX,dword ptr [EDI] */
    {   /* 0069f6e3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f6e4 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f6e9u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69f6e4u; recomp_jump(c, 0x69f6e9u); return;
}
__attribute__((noinline)) void fn_0069f6e9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x5u));  /* 0069f6e9 MOV EDX,dword ptr [EDI + 0x5] */
    c->r[1] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 0069f6ec MOVZX ECX,byte ptr [EDI + 0x9] */
    {   /* 0069f6f0 ADD ESP,0x4 */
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
    {   /* 0069f6f3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 0069f6f4 MOV EDX,dword ptr [EAX] */
    {   /* 0069f6f6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0069f6f7 MOV ECX,EAX */
    {   /* 0069f6f9 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x69f6ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x69f6f9u; recomp_jump(c, 0x69f6ffu); return;
}
__attribute__((noinline)) void fn_0069f6ff(X86 *RECOMP_CTX c) {
    {   /* 0069f6ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0069f700 MOV EAX,dword ptr [EDI] */
    {   /* 0069f702 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f703 PUSH 0x235 */
        uint32_t v_ = 0x235u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f708 PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f70d PUSH 0x9ef058 */
        uint32_t v_ = 0x9ef058u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f712 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f717u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69f712u; recomp_jump(c, 0x69f717u); return;
}
__attribute__((noinline)) void fn_0069f717(X86 *RECOMP_CTX c) {
    {   /* 0069f717 ADD ESP,0x1c */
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
    c->eip = 0x69f71au; recomp_jump(c, 0x69f73bu); return;  /* 0069f71a JMP 0x69f73b */
}
__attribute__((noinline)) void fn_0069f71c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x80u)));  /* 0069f71c MOVZX ECX,byte ptr [EAX + 0x80] */
    {   /* 0069f723 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f724 PUSH 0x235 */
        uint32_t v_ = 0x235u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f729 PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f72e PUSH 0x9eeff8 */
        uint32_t v_ = 0x9eeff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f733 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f738u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69f733u; recomp_jump(c, 0x69f738u); return;
}
__attribute__((noinline)) void fn_0069f738(X86 *RECOMP_CTX c) {
    {   /* 0069f738 ADD ESP,0x10 */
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
    c->eip = 0x69f738u; recomp_jump(c, 0x69f73bu); return;
}
__attribute__((noinline)) void fn_0069f73b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f73b MOV ECX,dword ptr [0xad7800] */
    c->r[3] = rd32((c->r[1] + 0x14u));  /* 0069f741 MOV EBX,dword ptr [ECX + 0x14] */
    {   /* 0069f744 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0069f746 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0069f74a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f74b CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f750u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f74bu; recomp_jump(c, 0x69f750u); return;
}
__attribute__((noinline)) void fn_0069f750(X86 *RECOMP_CTX c) {
    {   /* 0069f750 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x41u;  /* 0069f752 MOV ECX,0x41 */
    c->r[7] = (c->r[4] + 0x28u);  /* 0069f757 LEA EDI,dword ptr [ESP + 0x28] */
    rep_stosd(c);  /* 0069f75b STOSD.REP */
    c->r[1] = rd32(0xad7800u);  /* 0069f75d MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f763 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x17u);  /* 0069f765 LEA EAX,dword ptr [ESP + 0x17] */
    {   /* 0069f769 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f76a CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f76fu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f76au; recomp_jump(c, 0x69f76fu); return;
}
__attribute__((noinline)) void fn_0069f76f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0069f76f MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0069f773 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f775u; recomp_jump(c, 0x69f799u); return; }  /* 0069f775 JE 0x69f799 */
    c->eip = 0x69f775u; recomp_jump(c, 0x69f777u); return;
}
__attribute__((noinline)) void fn_0069f777(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 0069f777 MOVZX ECX,AL */
    {   /* 0069f77a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069f77b MOV ECX,dword ptr [0xad7800] */
    c->r[2] = (c->r[4] + 0x2cu);  /* 0069f781 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0069f785 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f786 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f78bu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f786u; recomp_jump(c, 0x69f78bu); return;
}
__attribute__((noinline)) void fn_0069f78b(X86 *RECOMP_CTX c) {
    {   /* 0069f78b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 0069f78d LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 0069f791 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0069f792 MOV ECX,ESI */
    {   /* 0069f794 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f799u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x69f794u; recomp_jump(c, 0x69f799u); return;
}
__attribute__((noinline)) void fn_0069f799(X86 *RECOMP_CTX c) {
    {   /* 0069f799 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 0069f79b LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0069f79e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069f79f MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f7a5 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f7aau);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f7a5u; recomp_jump(c, 0x69f7aau); return;
}
__attribute__((noinline)) void fn_0069f7aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f7aa MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f7b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x20u);  /* 0069f7b2 LEA EDX,dword ptr [ESI + 0x20] */
    {   /* 0069f7b5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f7b6 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f7bbu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f7b6u; recomp_jump(c, 0x69f7bbu); return;
}
__attribute__((noinline)) void fn_0069f7bb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f7bb MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f7c1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x21u);  /* 0069f7c3 LEA EAX,dword ptr [ESI + 0x21] */
    {   /* 0069f7c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f7c7 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f7ccu);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x69f7c7u; recomp_jump(c, 0x69f7ccu); return;
}
__attribute__((noinline)) void fn_0069f7cc(X86 *RECOMP_CTX c) {
    {   /* 0069f7cc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0069f7ce LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0069f7d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0069f7d3 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f7d9 CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f7deu);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x69f7d9u; recomp_jump(c, 0x69f7deu); return;
}
__attribute__((noinline)) void fn_0069f7de(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0069f7de MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0069f7e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f7e4 PUSH 0xab1b00 */
        uint32_t v_ = 0xab1b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f7e9 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f7ee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f7f0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f7f1 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f7f6u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69f7f1u; recomp_jump(c, 0x69f7f6u); return;
}
__attribute__((noinline)) void fn_0069f7f6(X86 *RECOMP_CTX c) {
    {   /* 0069f7f6 ADD ESP,0x4 */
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
    {   /* 0069f7f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f7fa CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x69f7ffu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x69f7fau; recomp_jump(c, 0x69f7ffu); return;
}
__attribute__((noinline)) void fn_0069f7ff(X86 *RECOMP_CTX c) {
    {   /* 0069f7ff ADD ESP,0x14 */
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
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0069f802 MOV dword ptr [ESI + 0x14],EAX */
    c->r[1] = rd32(0xad7800u);  /* 0069f805 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f80b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0069f80d LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0069f811 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f812 CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f817u);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x69f812u; recomp_jump(c, 0x69f817u); return;
}
__attribute__((noinline)) void fn_0069f817(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0069f817 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0069f81b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f81d PUSH 0xab19f8 */
        uint32_t v_ = 0xab19f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f822 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f827 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f829 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f82a CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f82fu);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69f82au; recomp_jump(c, 0x69f82fu); return;
}
__attribute__((noinline)) void fn_0069f82f(X86 *RECOMP_CTX c) {
    {   /* 0069f82f ADD ESP,0x4 */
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
    {   /* 0069f832 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f833 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x69f838u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x69f833u; recomp_jump(c, 0x69f838u); return;
}
__attribute__((noinline)) void fn_0069f838(X86 *RECOMP_CTX c) {
    {   /* 0069f838 ADD ESP,0x14 */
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
    {   /* 0069f83b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0069f83d LEA EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 0069f841 MOV dword ptr [ESI + 0x24],EAX */
    c->r[1] = rd32(0xad7800u);  /* 0069f844 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f84a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f84b CALL 0x457560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f850u);
        recomp_call(c, 0x457560u);
    }
    c->eip = 0x69f84bu; recomp_jump(c, 0x69f850u); return;
}
__attribute__((noinline)) void fn_0069f850(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0069f850 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0069f854 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f856 PUSH 0xab1ae4 */
        uint32_t v_ = 0xab1ae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f85b PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f860 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f862 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f863 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f868u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69f863u; recomp_jump(c, 0x69f868u); return;
}
__attribute__((noinline)) void fn_0069f868(X86 *RECOMP_CTX c) {
    {   /* 0069f868 ADD ESP,0x4 */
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
    {   /* 0069f86b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f86c CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x69f871u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x69f86cu; recomp_jump(c, 0x69f871u); return;
}
__attribute__((noinline)) void fn_0069f871(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0069f871 MOV dword ptr [ESI + 0x18],EAX */
    c->r[1] = rd32(0xad7800u);  /* 0069f874 MOV ECX,dword ptr [0xad7800] */
    {   /* 0069f87a ADD ESP,0x14 */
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
    {   /* 0069f87d CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f882u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x69f87du; recomp_jump(c, 0x69f882u); return;
}
__attribute__((noinline)) void fn_0069f882(X86 *RECOMP_CTX c) {
    {   /* 0069f882 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69f884u; recomp_jump(c, 0x69f9a6u); return; }  /* 0069f884 JE 0x69f9a6 */
    c->eip = 0x69f884u; recomp_jump(c, 0x69f88au); return;
}
__attribute__((noinline)) void fn_0069f88a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0069f88a MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[1] + 0x84u));  /* 0069f890 MOV EDI,dword ptr [ECX + 0x84] */
    {   /* 0069f896 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0069f898 MOV ESI,dword ptr [ECX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x69f89bu; recomp_jump(c, 0x69f956u); return; }  /* 0069f89b JE 0x69f956 */
    c->eip = 0x69f89bu; recomp_jump(c, 0x69f8a1u); return;
}
__attribute__((noinline)) void fn_0069f8a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0069f8a1 MOV ECX,dword ptr [EDI] */
    {   /* 0069f8a3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f8a4 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f8a9u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x69f8a4u; recomp_jump(c, 0x69f8a9u); return;
}
__attribute__((noinline)) void fn_0069f8a9(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 0069f8a9 MOVZX EDX,word ptr [ESP + 0x18] */
    c->r[1] = c->r[0];  /* 0069f8ae MOV ECX,EAX */
    c->r[0] = (c->r[2] + c->r[3]);  /* 0069f8b0 LEA EAX,dword ptr [EDX + EBX*0x1] */
    {   /* 0069f8b3 ADD ESP,0x4 */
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
    {   /* 0069f8b6 CMP ESI,EAX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x69f8b8u; recomp_jump(c, 0x69f905u); return; }  /* 0069f8b8 JBE 0x69f905 */
    c->eip = 0x69f8b8u; recomp_jump(c, 0x69f8bau); return;
}
__attribute__((noinline)) void fn_0069f8ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x5u));  /* 0069f8ba MOV EAX,dword ptr [EDI + 0x5] */
    c->r[2] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 0069f8bd MOVZX EDX,byte ptr [EDI + 0x9] */
    {   /* 0069f8c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 0069f8c2 MOV EAX,dword ptr [ECX] */
    {   /* 0069f8c4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f8c5 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x69f8cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x69f8c5u; recomp_jump(c, 0x69f8cbu); return;
}
__attribute__((noinline)) void fn_0069f8cb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0069f8cb MOV ECX,dword ptr [EDI] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 0069f8cd MOVZX EDX,word ptr [ESP + 0x1c] */
    {   /* 0069f8d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f8d3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f8d4 PUSH 0x259 */
        uint32_t v_ = 0x259u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f8d9 SUB ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    {   /* 0069f8db PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f8e0 SUB ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    {   /* 0069f8e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f8e3 PUSH 0x9eef38 */
        uint32_t v_ = 0x9eef38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f8e8 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f8edu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69f8e8u; recomp_jump(c, 0x69f8edu); return;
}
__attribute__((noinline)) void fn_0069f8ed(X86 *RECOMP_CTX c) {
    {   /* 0069f8ed ADD ESP,0x20 */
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
    c->r[1] = rd32((c->r[4] + 0x134u));  /* 0069f8f0 MOV ECX,dword ptr [ESP + 0x134] */
    {   /* 0069f8f7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x69f8fcu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x69f8f7u; recomp_jump(c, 0x69f8fcu); return;
}
__attribute__((noinline)) void fn_0069f8fc(X86 *RECOMP_CTX c) {
    {   /* 0069f8fc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069f8fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069f8fe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0069f8ff MOV ESP,EBP */
    {   /* 0069f901 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069f902 RET 0x4 */
}
__attribute__((noinline)) void fn_0069f905(X86 *RECOMP_CTX c) {
    if (!c->eflags_cf) { c->eip = 0x69f905u; recomp_jump(c, 0x69f9a6u); return; }  /* 0069f905 JAE 0x69f9a6 */
    c->eip = 0x69f905u; recomp_jump(c, 0x69f90bu); return;
}
__attribute__((noinline)) void fn_0069f90b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x5u));  /* 0069f90b MOV EAX,dword ptr [EDI + 0x5] */
    c->r[2] = (uint32_t)(rd8((c->r[7] + 0x9u)));  /* 0069f90e MOVZX EDX,byte ptr [EDI + 0x9] */
    {   /* 0069f912 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[1]);  /* 0069f913 MOV EAX,dword ptr [ECX] */
    {   /* 0069f915 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f916 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x69f91cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x69f916u; recomp_jump(c, 0x69f91cu); return;
}
__attribute__((noinline)) void fn_0069f91c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0069f91c MOV ECX,dword ptr [EDI] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 0069f91e MOVZX EDX,word ptr [ESP + 0x1c] */
    {   /* 0069f923 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f924 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f925 PUSH 0x259 */
        uint32_t v_ = 0x259u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f92a SUB EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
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
    {   /* 0069f92c PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f931 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 0069f933 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f934 PUSH 0x9eeeb8 */
        uint32_t v_ = 0x9eeeb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f939 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f93eu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69f939u; recomp_jump(c, 0x69f93eu); return;
}
__attribute__((noinline)) void fn_0069f93e(X86 *RECOMP_CTX c) {
    {   /* 0069f93e ADD ESP,0x20 */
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
    c->r[1] = rd32((c->r[4] + 0x134u));  /* 0069f941 MOV ECX,dword ptr [ESP + 0x134] */
    {   /* 0069f948 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x69f94du);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x69f948u; recomp_jump(c, 0x69f94du); return;
}
__attribute__((noinline)) void fn_0069f94d(X86 *RECOMP_CTX c) {
    {   /* 0069f94d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069f94e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069f94f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0069f950 MOV ESP,EBP */
    {   /* 0069f952 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069f953 RET 0x4 */
}
__attribute__((noinline)) void fn_0069f956(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 0069f956 MOVZX EAX,word ptr [ESP + 0x14] */
    c->r[2] = (c->r[0] + c->r[3]);  /* 0069f95b LEA EDX,dword ptr [EAX + EBX*0x1] */
    {   /* 0069f95e CMP ESI,EDX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x69f960u; recomp_jump(c, 0x69f980u); return; }  /* 0069f960 JBE 0x69f980 */
    c->eip = 0x69f960u; recomp_jump(c, 0x69f962u); return;
}
__attribute__((noinline)) void fn_0069f962(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 0069f962 MOVZX ECX,byte ptr [ECX + 0x80] */
    {   /* 0069f969 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f96a PUSH 0x259 */
        uint32_t v_ = 0x259u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f96f SUB ESI,EAX */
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
    {   /* 0069f971 PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f976 SUB ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    {   /* 0069f978 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f979 PUSH 0x9eee60 */
        uint32_t v_ = 0x9eee60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69f97eu; recomp_jump(c, 0x69f99eu); return;  /* 0069f97e JMP 0x69f99e */
}
__attribute__((noinline)) void fn_0069f980(X86 *RECOMP_CTX c) {
    if (!c->eflags_cf) { c->eip = 0x69f980u; recomp_jump(c, 0x69f9a6u); return; }  /* 0069f980 JAE 0x69f9a6 */
    c->eip = 0x69f980u; recomp_jump(c, 0x69f982u); return;
}
__attribute__((noinline)) void fn_0069f982(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[1] + 0x80u)));  /* 0069f982 MOVZX EDX,byte ptr [ECX + 0x80] */
    {   /* 0069f989 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f98a PUSH 0x259 */
        uint32_t v_ = 0x259u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f98f SUB EAX,ESI */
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
    {   /* 0069f991 PUSH 0xa3546c */
        uint32_t v_ = 0xa3546cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f996 ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 0069f998 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f999 PUSH 0x9eee08 */
        uint32_t v_ = 0x9eee08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69f999u; recomp_jump(c, 0x69f99eu); return;
}
__attribute__((noinline)) void fn_0069f99e(X86 *RECOMP_CTX c) {
    {   /* 0069f99e CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69f9a3u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x69f99eu; recomp_jump(c, 0x69f9a3u); return;
}
__attribute__((noinline)) void fn_0069f9a3(X86 *RECOMP_CTX c) {
    {   /* 0069f9a3 ADD ESP,0x14 */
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
    c->eip = 0x69f9a3u; recomp_jump(c, 0x69f9a6u); return;
}
__attribute__((noinline)) void fn_0069f9a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x134u));  /* 0069f9a6 MOV ECX,dword ptr [ESP + 0x134] */
    {   /* 0069f9ad CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x69f9b2u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x69f9adu; recomp_jump(c, 0x69f9b2u); return;
}
__attribute__((noinline)) void fn_0069f9b2(X86 *RECOMP_CTX c) {
    {   /* 0069f9b2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069f9b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069f9b4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0069f9b5 MOV ESP,EBP */
    {   /* 0069f9b7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069f9b8 RET 0x4 */
}
__attribute__((noinline)) void fn_0069f9c0(X86 *RECOMP_CTX c) {
    {   /* 0069f9c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f9c2 PUSH 0x986af8 */
        uint32_t v_ = 0x986af8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0069f9c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0069f9cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069f9ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0069f9d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f9d6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069f9d8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069f9d9 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0069f9db MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0069f9df MOV dword ptr [ESI],EAX */
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[0]));  /* 0069f9e1 MOV word ptr [ESI + 0x4],AX */
    wr16((c->r[6] + 0x6u), (uint16_t)((uint16_t)c->r[0]));  /* 0069f9e5 MOV word ptr [ESI + 0x6],AX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0069f9e9 MOV dword ptr [ESI + 0xc],EAX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0069f9ec MOV dword ptr [ESI + 0x10],EAX */
    {   /* 0069f9ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069f9f0 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0069f9f5 MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0069f9f9 MOV dword ptr [ESI + 0x1c],EAX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0069f9fc MOV dword ptr [ESI + 0x14],EAX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 0069f9ff MOV dword ptr [ESI + 0x24],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0069fa02 MOV dword ptr [ESI + 0x18],EAX */
    {   /* 0069fa05 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fa0au);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x69fa05u; recomp_jump(c, 0x69fa0au); return;
}
__attribute__((noinline)) void fn_0069fa0a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0069fa0a MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0069fa0e MOV EAX,ESI */
    {   /* 0069fa10 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069fa11 MOV dword ptr FS:[0x0],ECX */
    {   /* 0069fa18 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069fa1b RET */
}
__attribute__((noinline)) void fn_0069fa20(X86 *RECOMP_CTX c) {
    {   /* 0069fa20 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fa22 PUSH 0x986af8 */
        uint32_t v_ = 0x986af8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0069fa27 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0069fa2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069fa2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0069fa35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fa36 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fa37 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fa38 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069fa39 MOV ESI,ECX */
    {   /* 0069fa3b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069fa3d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0069fa3e MOV dword ptr [ESP + 0x10],ESI */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0069fa42 MOV dword ptr [ESI],EBX */
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 0069fa44 MOV word ptr [ESI + 0x4],BX */
    wr16((c->r[6] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 0069fa48 MOV word ptr [ESI + 0x6],BX */
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 0069fa4c MOV EBP,dword ptr [ESP + 0x28] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0069fa50 MOV dword ptr [ESI + 0xc],EBX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 0069fa53 MOV dword ptr [ESI + 0x10],EBX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 0069fa56 MOV dword ptr [ESI + 0x1c],EBX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 0069fa59 MOV dword ptr [ESI + 0x14],EBX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 0069fa5c MOV dword ptr [ESI + 0x24],EBX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[3]));  /* 0069fa5f MOV dword ptr [ESI + 0x18],EBX */
    {   /* 0069fa62 CMP dword ptr [EBP + 0xc],0xd7 */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0xd7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0069fa69 MOV dword ptr [ESP + 0x1c],EBX */
    if (!c->eflags_zf) { c->eip = 0x69fa6du; recomp_jump(c, 0x69fa78u); return; }  /* 0069fa6d JNE 0x69fa78 */
    c->eip = 0x69fa6du; recomp_jump(c, 0x69fa6fu); return;
}
__attribute__((noinline)) void fn_0069fa6f(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x20u), (uint8_t)(0x1u));  /* 0069fa6f MOV byte ptr [ESI + 0x20],0x1 */
    wr8((c->r[6] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 0069fa73 MOV byte ptr [ESI + 0x8],BL */
    c->eip = 0x69fa76u; recomp_jump(c, 0x69fa7bu); return;  /* 0069fa76 JMP 0x69fa7b */
}
__attribute__((noinline)) void fn_0069fa78(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 0069fa78 MOV byte ptr [ESI + 0x20],BL */
    c->eip = 0x69fa78u; recomp_jump(c, 0x69fa7bu); return;
}
__attribute__((noinline)) void fn_0069fa7b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0069fa7b MOV EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0069fa7f MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0069fa83 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0069fa87 CMP EAX,EBX */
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
    c->r[7] = c->r[5];  /* 0069fa89 MOV EDI,EBP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 0069fa8b MOV dword ptr [ESP + 0x24],EDI */
    if (c->eflags_zf) { c->eip = 0x69fa8fu; recomp_jump(c, 0x69fb3au); return; }  /* 0069fa8f JE 0x69fb3a */
    c->eip = 0x69fa8fu; recomp_jump(c, 0x69fa95u); return;
}
__attribute__((noinline)) void fn_0069fa95(X86 *RECOMP_CTX c) {
    {   /* 0069fa95 CMP byte ptr [EAX + 0x22],BL */
        uint32_t ad_ = (c->r[0] + 0x22u);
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0069fa98 SETE CL */
    wr8((c->r[6] + 0x21u), (uint8_t)((uint8_t)c->r[1]));  /* 0069fa9b MOV byte ptr [ESI + 0x21],CL */
    {   /* 0069fa9e CMP byte ptr [ESP + 0x34],BL */
        uint32_t ad_ = (c->r[4] + 0x34u);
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
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0069faa2 MOV dword ptr [ESI + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x69faa5u; recomp_jump(c, 0x69faeau); return; }  /* 0069faa5 JE 0x69faea */
    c->eip = 0x69faa5u; recomp_jump(c, 0x69faa7u); return;
}
__attribute__((noinline)) void fn_0069faa7(X86 *RECOMP_CTX c) {
    {   /* 0069faa7 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x25u))) & 0xffu);  /* 0069faa9 MOV DL,byte ptr [EAX + 0x25] */
    c->r[2] = shr32_f(c, c->r[2], 0x4u);  /* 0069faac SHR EDX,0x4 */
    {   /* 0069faaf TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fab2u; recomp_jump(c, 0x69faeau); return; }  /* 0069fab2 JNE 0x69faea */
    c->eip = 0x69fab2u; recomp_jump(c, 0x69fab4u); return;
}
__attribute__((noinline)) void fn_0069fab4(X86 *RECOMP_CTX c) {
    {   /* 0069fab4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fab5 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fab7 CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fabcu);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x69fab7u; recomp_jump(c, 0x69fabcu); return;
}
__attribute__((noinline)) void fn_0069fabc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0069fabc MOV ECX,dword ptr [ESP + 0x38] */
    c->r[7] = c->r[0];  /* 0069fac0 MOV EDI,EAX */
    c->r[0] = rd32(0xad51d4u);  /* 0069fac2 MOV EAX,dword ptr [0xad51d4] */
    {   /* 0069fac7 ADD ESP,0x8 */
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
    {   /* 0069faca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069facb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0069facc MOV ECX,EDI */
    {   /* 0069face CALL 0x524fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fad3u);
        recomp_call(c, 0x524fc0u);
    }
    c->eip = 0x69faceu; recomp_jump(c, 0x69fad3u); return;
}
__attribute__((noinline)) void fn_0069fad3(X86 *RECOMP_CTX c) {
    {   /* 0069fad3 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69fad5u; recomp_jump(c, 0x69faeau); return; }  /* 0069fad5 JE 0x69faea */
    c->eip = 0x69fad5u; recomp_jump(c, 0x69fad7u); return;
}
__attribute__((noinline)) void fn_0069fad7(X86 *RECOMP_CTX c) {
    {   /* 0069fad7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0069fad8 MOV ECX,EDI */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0069fada MOV dword ptr [ESI + 0x18],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 0069fadd MOV dword ptr [ESP + 0x28],EDI */
    {   /* 0069fae1 CALL 0x524560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fae6u);
        recomp_call(c, 0x524560u);
    }
    c->eip = 0x69fae1u; recomp_jump(c, 0x69fae6u); return;
}
__attribute__((noinline)) void fn_0069fae6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0069fae6 MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x69fae6u; recomp_jump(c, 0x69faeau); return;
}
__attribute__((noinline)) void fn_0069faea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 0069faea MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 0069faed CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x69faefu; recomp_jump(c, 0x69faf6u); return; }  /* 0069faef JNE 0x69faf6 */
    c->eip = 0x69faefu; recomp_jump(c, 0x69faf1u); return;
}
__attribute__((noinline)) void fn_0069faf1(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0069faf1 MOV EAX,0x9eb416 */
    c->eip = 0x69faf1u; recomp_jump(c, 0x69faf6u); return;
}
__attribute__((noinline)) void fn_0069faf6(X86 *RECOMP_CTX c) {
    {   /* 0069faf6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069faf7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0069faf8 MOV ECX,ESI */
    {   /* 0069fafa CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69faffu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x69fafau; recomp_jump(c, 0x69faffu); return;
}
__attribute__((noinline)) void fn_0069faff(X86 *RECOMP_CTX c) {
    {   /* 0069faff CMP byte ptr [ESI + 0x20],BL */
        uint32_t ad_ = (c->r[6] + 0x20u);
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
    if (!c->eflags_zf) { c->eip = 0x69fb02u; recomp_jump(c, 0x69fb20u); return; }  /* 0069fb02 JNE 0x69fb20 */
    c->eip = 0x69fb02u; recomp_jump(c, 0x69fb04u); return;
}
__attribute__((noinline)) void fn_0069fb04(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 0069fb04 MOV EDX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32((c->r[2] + 0x30u));  /* 0069fb07 MOV EAX,dword ptr [EDX + 0x30] */
    {   /* 0069fb0a CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69fb0cu; recomp_jump(c, 0x69fb1du); return; }  /* 0069fb0c JE 0x69fb1d */
    c->eip = 0x69fb0cu; recomp_jump(c, 0x69fb0eu); return;
}
__attribute__((noinline)) void fn_0069fb0e(X86 *RECOMP_CTX c) {
    {   /* 0069fb0e CMP dword ptr [EAX + 0xc],EBX */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x69fb11u; recomp_jump(c, 0x69fb18u); return; }  /* 0069fb11 JNE 0x69fb18 */
    c->eip = 0x69fb11u; recomp_jump(c, 0x69fb13u); return;
}
__attribute__((noinline)) void fn_0069fb13(X86 *RECOMP_CTX c) {
    {   /* 0069fb13 CMP dword ptr [EAX + 0x8],EBX */
        uint32_t ad_ = (c->r[0] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x69fb16u; recomp_jump(c, 0x69fb1du); return; }  /* 0069fb16 JE 0x69fb1d */
    c->eip = 0x69fb16u; recomp_jump(c, 0x69fb18u); return;
}
__attribute__((noinline)) void fn_0069fb18(X86 *RECOMP_CTX c) {
    c->r[3] = 0x1u;  /* 0069fb18 MOV EBX,0x1 */
    c->eip = 0x69fb18u; recomp_jump(c, 0x69fb1du); return;
}
__attribute__((noinline)) void fn_0069fb1d(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 0069fb1d MOV byte ptr [ESI + 0x8],BL */
    c->eip = 0x69fb1du; recomp_jump(c, 0x69fb20u); return;
}
__attribute__((noinline)) void fn_0069fb20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0069fb20 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 0069fb24 MOV ECX,dword ptr [ESI + 0x18] */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0069fb27 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0069fb2b MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0069fb2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fb30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fb31 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fb32 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0069fb33 MOV ECX,ESI */
    {   /* 0069fb35 CALL 0x69f580 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fb3au);
        recomp_call(c, 0x69f580u);
    }
    c->eip = 0x69fb35u; recomp_jump(c, 0x69fb3au); return;
}
__attribute__((noinline)) void fn_0069fb3a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0069fb3a MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0069fb3e MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[7]));  /* 0069fb42 MOV dword ptr [ESI + 0x24],EDI */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0069fb45 MOV dword ptr [ESI + 0x14],EAX */
    {   /* 0069fb48 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0069fb49 MOV EAX,ESI */
    {   /* 0069fb4b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069fb4c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069fb4d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069fb4e MOV dword ptr FS:[0x0],ECX */
    {   /* 0069fb55 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0069fb58 RET 0x14 */
}
__attribute__((noinline)) void fn_0069fb60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0069fb60 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0069fb66 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fb68 PUSH 0x986b20 */
        uint32_t v_ = 0x986b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fb6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069fb6e MOV dword ptr FS:[0x0],ESP */
    {   /* 0069fb75 SUB ESP,0x8 */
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
    {   /* 0069fb78 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fb79 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0069fb7a MOV EBP,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x20u))) & 0xffu);  /* 0069fb7c MOV AL,byte ptr [EBP + 0x20] */
    {   /* 0069fb7f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069fb81 CMP AL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x69fb83u; recomp_jump(c, 0x69fbf0u); return; }  /* 0069fb83 JNE 0x69fbf0 */
    c->eip = 0x69fb83u; recomp_jump(c, 0x69fb85u); return;
}
__attribute__((noinline)) void fn_0069fb85(X86 *RECOMP_CTX c) {
    {   /* 0069fb85 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[5] + 0xcu);  /* 0069fb86 LEA EDI,dword ptr [EBP + 0xc] */
    {   /* 0069fb89 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69fb8bu; recomp_jump(c, 0x69fbefu); return; }  /* 0069fb8b JE 0x69fbef */
    c->eip = 0x69fb8bu; recomp_jump(c, 0x69fb8du); return;
}
__attribute__((noinline)) void fn_0069fb8d(X86 *RECOMP_CTX c) {
    {   /* 0069fb8d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[7];  /* 0069fb8e MOV EDI,EDI */
    c->eip = 0x69fb8eu; recomp_jump(c, 0x69fb90u); return;
}
__attribute__((noinline)) void fn_0069fb90(X86 *RECOMP_CTX c) {
    {   /* 0069fb90 CMP dword ptr [EDI + 0x4],EBX */
        uint32_t ad_ = (c->r[7] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x69fb93u; recomp_jump(c, 0x69fb99u); return; }  /* 0069fb93 JNE 0x69fb99 */
    c->eip = 0x69fb93u; recomp_jump(c, 0x69fb95u); return;
}
__attribute__((noinline)) void fn_0069fb95(X86 *RECOMP_CTX c) {
    {   /* 0069fb95 CMP dword ptr [EDI],EBX */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x69fb97u; recomp_jump(c, 0x69fbeeu); return; }  /* 0069fb97 JE 0x69fbee */
    c->eip = 0x69fb97u; recomp_jump(c, 0x69fb99u); return;
}
__attribute__((noinline)) void fn_0069fb99(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0069fb99 MOV ESI,dword ptr [EDI] */
    {   /* 0069fb9b CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69fb9du; recomp_jump(c, 0x69fbceu); return; }  /* 0069fb9d JE 0x69fbce */
    c->eip = 0x69fb9du; recomp_jump(c, 0x69fb9fu); return;
}
__attribute__((noinline)) void fn_0069fb9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0069fb9f MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0069fba2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fba3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fba8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69fba3u; recomp_jump(c, 0x69fba8u); return;
}
__attribute__((noinline)) void fn_0069fba8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 0069fba8 MOV dword ptr [ESI + 0x10],EBX */
    wr16((c->r[6] + 0x16u), (uint16_t)((uint16_t)c->r[3]));  /* 0069fbab MOV word ptr [ESI + 0x16],BX */
    wr16((c->r[6] + 0x14u), (uint16_t)((uint16_t)c->r[3]));  /* 0069fbaf MOV word ptr [ESI + 0x14],BX */
    c->r[0] = rd32(c->r[6]);  /* 0069fbb3 MOV EAX,dword ptr [ESI] */
    {   /* 0069fbb5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fbb6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fbbbu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69fbb6u; recomp_jump(c, 0x69fbbbu); return;
}
__attribute__((noinline)) void fn_0069fbbb(X86 *RECOMP_CTX c) {
    {   /* 0069fbbb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0069fbbc MOV dword ptr [ESI],EBX */
    wr16((c->r[6] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 0069fbbe MOV word ptr [ESI + 0x6],BX */
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 0069fbc2 MOV word ptr [ESI + 0x4],BX */
    {   /* 0069fbc6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fbcbu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69fbc6u; recomp_jump(c, 0x69fbcbu); return;
}
__attribute__((noinline)) void fn_0069fbcb(X86 *RECOMP_CTX c) {
    {   /* 0069fbcb ADD ESP,0xc */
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
    c->eip = 0x69fbcbu; recomp_jump(c, 0x69fbceu); return;
}
__attribute__((noinline)) void fn_0069fbce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0069fbce MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0069fbd1 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x69fbd3u; recomp_jump(c, 0x69fbeau); return; }  /* 0069fbd3 JE 0x69fbea */
    c->eip = 0x69fbd3u; recomp_jump(c, 0x69fbd5u); return;
}
__attribute__((noinline)) void fn_0069fbd5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0069fbd5 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[1]));  /* 0069fbd8 MOV dword ptr [EDI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0069fbdb MOV EDX,dword ptr [EAX] */
    {   /* 0069fbdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[7], (uint32_t)(c->r[2]));  /* 0069fbde MOV dword ptr [EDI],EDX */
    {   /* 0069fbe0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fbe5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69fbe0u; recomp_jump(c, 0x69fbe5u); return;
}
__attribute__((noinline)) void fn_0069fbe5(X86 *RECOMP_CTX c) {
    {   /* 0069fbe5 ADD ESP,0x4 */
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
    c->eip = 0x69fbe8u; recomp_jump(c, 0x69fb90u); return;  /* 0069fbe8 JMP 0x69fb90 */
}
__attribute__((noinline)) void fn_0069fbea(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0069fbea MOV dword ptr [EDI],EBX */
    c->eip = 0x69fbecu; recomp_jump(c, 0x69fb90u); return;  /* 0069fbec JMP 0x69fb90 */
}
__attribute__((noinline)) void fn_0069fbee(X86 *RECOMP_CTX c) {
    {   /* 0069fbee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x69fbeeu; recomp_jump(c, 0x69fbefu); return;
}
__attribute__((noinline)) void fn_0069fbef(X86 *RECOMP_CTX c) {
    {   /* 0069fbef POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x69fbefu; recomp_jump(c, 0x69fbf0u); return;
}
__attribute__((noinline)) void fn_0069fbf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0069fbf0 MOV EAX,dword ptr [EBP] */
    {   /* 0069fbf3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fbf4 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fbf9u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69fbf4u; recomp_jump(c, 0x69fbf9u); return;
}
__attribute__((noinline)) void fn_0069fbf9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0069fbf9 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0069fbfd ADD ESP,0x4 */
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
    wr32(c->r[5], (uint32_t)(c->r[3]));  /* 0069fc00 MOV dword ptr [EBP],EBX */
    wr16((c->r[5] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 0069fc03 MOV word ptr [EBP + 0x6],BX */
    wr16((c->r[5] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 0069fc07 MOV word ptr [EBP + 0x4],BX */
    {   /* 0069fc0b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069fc0c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069fc0d MOV dword ptr FS:[0x0],ECX */
    {   /* 0069fc14 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0069fc17 RET */
}
__attribute__((noinline)) void fn_0069fc20(X86 *RECOMP_CTX c) {
    {   /* 0069fc20 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fc22 PUSH 0x986b3b */
        uint32_t v_ = 0x986b3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0069fc27 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0069fc2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069fc2e MOV dword ptr FS:[0x0],ESP */
    {   /* 0069fc35 SUB ESP,0x14 */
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
    {   /* 0069fc38 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fc39 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fc3b PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0069fc40 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0069fc42 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 0069fc45 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fc4a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fc4c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0069fc4d MOV dword ptr [ESP + 0x1c],EDI */
    wr8((c->r[4] + 0x19u), (uint8_t)(0x0u));  /* 0069fc51 MOV byte ptr [ESP + 0x19],0x0 */
    {   /* 0069fc56 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x69fc5bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x69fc56u; recomp_jump(c, 0x69fc5bu); return;
}
__attribute__((noinline)) void fn_0069fc5b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0069fc5b MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = (c->r[7] + 0x4u);  /* 0069fc5f LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0069fc62 ADD ESP,0x14 */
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
    {   /* 0069fc65 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069fc67 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fc69u; recomp_jump(c, 0x69fe41u); return; }  /* 0069fc69 JE 0x69fe41 */
    c->eip = 0x69fc69u; recomp_jump(c, 0x69fc6fu); return;
}
__attribute__((noinline)) void fn_0069fc6f(X86 *RECOMP_CTX c) {
    ;  /* 0069fc6f NOP */
    c->eip = 0x69fc6fu; recomp_jump(c, 0x69fc70u); return;
}
__attribute__((noinline)) void fn_0069fc70(X86 *RECOMP_CTX c) {
    {   /* 0069fc70 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69fc73u; recomp_jump(c, 0x69fc76u); return; }  /* 0069fc73 JE 0x69fc76 */
    c->eip = 0x69fc73u; recomp_jump(c, 0x69fc75u); return;
}
__attribute__((noinline)) void fn_0069fc75(X86 *RECOMP_CTX c) {
    {   /* 0069fc75 INC ECX */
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
    c->eip = 0x69fc75u; recomp_jump(c, 0x69fc76u); return;
}
__attribute__((noinline)) void fn_0069fc76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0069fc76 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0069fc79 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fc7bu; recomp_jump(c, 0x69fc70u); return; }  /* 0069fc7b JNE 0x69fc70 */
    c->eip = 0x69fc7bu; recomp_jump(c, 0x69fc7du); return;
}
__attribute__((noinline)) void fn_0069fc7d(X86 *RECOMP_CTX c) {
    {   /* 0069fc7d CMP ECX,0x1 */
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
    if (c->eflags_cf) { c->eip = 0x69fc80u; recomp_jump(c, 0x69fe41u); return; }  /* 0069fc80 JB 0x69fe41 */
    c->eip = 0x69fc80u; recomp_jump(c, 0x69fc86u); return;
}
__attribute__((noinline)) void fn_0069fc86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0069fc86 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0069fc8a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fc8cu; recomp_jump(c, 0x69fe41u); return; }  /* 0069fc8c JE 0x69fe41 */
    c->eip = 0x69fc8cu; recomp_jump(c, 0x69fc92u); return;
}
__attribute__((noinline)) void fn_0069fc92(X86 *RECOMP_CTX c) {
    {   /* 0069fc92 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fc93 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fc94 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69fc95u; recomp_jump(c, 0x69fca0u); return;  /* 0069fc95 JMP 0x69fca0 */
}
__attribute__((noinline)) void fn_0069fc97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0069fc97 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0069fc9b MOV EDI,dword ptr [ESP + 0x14] */
    ;  /* 0069fc9f NOP */
    c->eip = 0x69fc9fu; recomp_jump(c, 0x69fca0u); return;
}
__attribute__((noinline)) void fn_0069fca0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0069fca0 MOV ESI,dword ptr [EAX] */
    {   /* 0069fca2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fca4u; recomp_jump(c, 0x69fe3eu); return; }  /* 0069fca4 JE 0x69fe3e */
    c->eip = 0x69fca4u; recomp_jump(c, 0x69fcaau); return;
}
__attribute__((noinline)) void fn_0069fcaa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0069fcaa MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0069fcad CMP dword ptr [ESI + 0xc],0xd7 */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0xd7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 0069fcb4 MOV dword ptr [ESP + 0x34],ECX */
    if (!c->eflags_zf) { c->eip = 0x69fcb8u; recomp_jump(c, 0x69fd10u); return; }  /* 0069fcb8 JNE 0x69fd10 */
    c->eip = 0x69fcb8u; recomp_jump(c, 0x69fcbau); return;
}
__attribute__((noinline)) void fn_0069fcba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0069fcba MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0069fcbe CALL 0x5d68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fcc3u);
        recomp_call(c, 0x5d68c0u);
    }
    c->eip = 0x69fcbeu; recomp_jump(c, 0x69fcc3u); return;
}
__attribute__((noinline)) void fn_0069fcc3(X86 *RECOMP_CTX c) {
    {   /* 0069fcc3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fcc5u; recomp_jump(c, 0x69fd10u); return; }  /* 0069fcc5 JNE 0x69fd10 */
    c->eip = 0x69fcc5u; recomp_jump(c, 0x69fcc7u); return;
}
__attribute__((noinline)) void fn_0069fcc7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0069fcc7 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 0069fcca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x44u);  /* 0069fccb LEA ECX,dword ptr [EAX + 0x44] */
    {   /* 0069fcce CALL 0x426300 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fcd3u);
        recomp_call(c, 0x426300u);
    }
    c->eip = 0x69fcceu; recomp_jump(c, 0x69fcd3u); return;
}
__attribute__((noinline)) void fn_0069fcd3(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0069fcd3 MOV EDI,EAX */
    {   /* 0069fcd5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fcd7u; recomp_jump(c, 0x69fd10u); return; }  /* 0069fcd7 JE 0x69fd10 */
    c->eip = 0x69fcd7u; recomp_jump(c, 0x69fcd9u); return;
}
__attribute__((noinline)) void fn_0069fcd9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 0069fcd9 MOV AL,byte ptr [ESP + 0x11] */
    {   /* 0069fcdd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fcdfu; recomp_jump(c, 0x69fd10u); return; }  /* 0069fcdf JNE 0x69fd10 */
    c->eip = 0x69fcdfu; recomp_jump(c, 0x69fce1u); return;
}
__attribute__((noinline)) void fn_0069fce1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0xcu);  /* 0069fce1 LEA EAX,dword ptr [EDI + 0xc] */
    {   /* 0069fce4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x1cu), (uint32_t)(c->r[0]));  /* 0069fce6 MOV dword ptr [EDI + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x69fce9u; recomp_jump(c, 0x69fd0bu); return; }  /* 0069fce9 JE 0x69fd0b */
    c->eip = 0x69fce9u; recomp_jump(c, 0x69fcebu); return;
}
__attribute__((noinline)) void fn_0069fceb(X86 *RECOMP_CTX c) {
    {   /* 0069fceb CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69fceeu; recomp_jump(c, 0x69fd0bu); return; }  /* 0069fcee JE 0x69fd0b */
    c->eip = 0x69fceeu; recomp_jump(c, 0x69fcf0u); return;
}
__attribute__((noinline)) void fn_0069fcf0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0069fcf0 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0069fcf4 ADD EBX,0x4 */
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
    {   /* 0069fcf7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0069fcf8 MOV ECX,EBX */
    {   /* 0069fcfa CALL 0x468910 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fcffu);
        recomp_call(c, 0x468910u);
    }
    c->eip = 0x69fcfau; recomp_jump(c, 0x69fcffu); return;
}
__attribute__((noinline)) void fn_0069fcff(X86 *RECOMP_CTX c) {
    {   /* 0069fcff TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fd01u; recomp_jump(c, 0x69fd0bu); return; }  /* 0069fd01 JNE 0x69fd0b */
    c->eip = 0x69fd01u; recomp_jump(c, 0x69fd03u); return;
}
__attribute__((noinline)) void fn_0069fd03(X86 *RECOMP_CTX c) {
    {   /* 0069fd03 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0069fd04 MOV ECX,EBX */
    {   /* 0069fd06 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fd0bu);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x69fd06u; recomp_jump(c, 0x69fd0bu); return;
}
__attribute__((noinline)) void fn_0069fd0b(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x11u), (uint8_t)(0x1u));  /* 0069fd0b MOV byte ptr [ESP + 0x11],0x1 */
    c->eip = 0x69fd0bu; recomp_jump(c, 0x69fd10u); return;
}
__attribute__((noinline)) void fn_0069fd10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51d4u);  /* 0069fd10 MOV EDX,dword ptr [0xad51d4] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0069fd16 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0069fd1a MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0069fd1d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fd1e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0069fd1f LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0069fd23 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0069fd24 MOV ECX,ESI */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x0u));  /* 0069fd26 MOV byte ptr [ESP + 0x28],0x0 */
    {   /* 0069fd2b CALL 0x5246f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fd30u);
        recomp_call(c, 0x5246f0u);
    }
    c->eip = 0x69fd2bu; recomp_jump(c, 0x69fd30u); return;
}
__attribute__((noinline)) void fn_0069fd30(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0069fd30 MOV EBP,EAX */
    {   /* 0069fd32 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fd34u; recomp_jump(c, 0x69fe32u); return; }  /* 0069fd34 JE 0x69fe32 */
    c->eip = 0x69fd34u; recomp_jump(c, 0x69fd3au); return;
}
__attribute__((noinline)) void fn_0069fd3a(X86 *RECOMP_CTX c) {
    {   /* 0069fd3a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0069fd3b MOV ECX,ESI */
    {   /* 0069fd3d CALL 0x524560 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fd42u);
        recomp_call(c, 0x524560u);
    }
    c->eip = 0x69fd3du; recomp_jump(c, 0x69fd42u); return;
}
__attribute__((noinline)) void fn_0069fd42(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0069fd42 MOV EBX,EAX */
    {   /* 0069fd44 CMP dword ptr [ESI + 0xc],0xd7 */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0xd7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0069fd4b MOV byte ptr [ESP + 0x13],0x0 */
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 0069fd50 MOV byte ptr [ESP + 0x12],0x1 */
    if (!c->eflags_zf) { c->eip = 0x69fd55u; recomp_jump(c, 0x69fd78u); return; }  /* 0069fd55 JNE 0x69fd78 */
    c->eip = 0x69fd55u; recomp_jump(c, 0x69fd57u); return;
}
__attribute__((noinline)) void fn_0069fd57(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 0069fd57 MOV AL,byte ptr [ESP + 0x11] */
    {   /* 0069fd5b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fd5du; recomp_jump(c, 0x69fd73u); return; }  /* 0069fd5d JNE 0x69fd73 */
    c->eip = 0x69fd5du; recomp_jump(c, 0x69fd5fu); return;
}
__attribute__((noinline)) void fn_0069fd5f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0069fd5f MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0069fd63 CALL 0x5d68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fd68u);
        recomp_call(c, 0x5d68c0u);
    }
    c->eip = 0x69fd63u; recomp_jump(c, 0x69fd68u); return;
}
__attribute__((noinline)) void fn_0069fd68(X86 *RECOMP_CTX c) {
    {   /* 0069fd68 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fd6au; recomp_jump(c, 0x69fd73u); return; }  /* 0069fd6a JNE 0x69fd73 */
    c->eip = 0x69fd6au; recomp_jump(c, 0x69fd6cu); return;
}
__attribute__((noinline)) void fn_0069fd6c(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0069fd6c MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x69fd71u; recomp_jump(c, 0x69fd78u); return;  /* 0069fd71 JMP 0x69fd78 */
}
__attribute__((noinline)) void fn_0069fd73(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x0u));  /* 0069fd73 MOV byte ptr [ESP + 0x12],0x0 */
    c->eip = 0x69fd73u; recomp_jump(c, 0x69fd78u); return;
}
__attribute__((noinline)) void fn_0069fd78(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0069fd78 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0069fd7c XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069fd7e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fd80u; recomp_jump(c, 0x69fdbdu); return; }  /* 0069fd80 JE 0x69fdbd */
    c->eip = 0x69fd80u; recomp_jump(c, 0x69fd82u); return;
}
__attribute__((noinline)) void fn_0069fd82(X86 *RECOMP_CTX c) {
    {   /* 0069fd82 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fd84 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fd89u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x69fd84u; recomp_jump(c, 0x69fd89u); return;
}
__attribute__((noinline)) void fn_0069fd89(X86 *RECOMP_CTX c) {
    {   /* 0069fd89 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0069fd8c MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0069fd90 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0069fd92 MOV dword ptr [ESP + 0x2c],EDI */
    if (c->eflags_zf) { c->eip = 0x69fd96u; recomp_jump(c, 0x69fdb1u); return; }  /* 0069fd96 JE 0x69fdb1 */
    c->eip = 0x69fd96u; recomp_jump(c, 0x69fd98u); return;
}
__attribute__((noinline)) void fn_0069fd98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0069fd98 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0069fd9c MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0069fda0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 0069fda1 MOV ECX,dword ptr [EDX + 0xc] */
    {   /* 0069fda4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fda5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fda6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fda7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0069fda8 MOV ECX,EAX */
    {   /* 0069fdaa CALL 0x69fa20 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fdafu);
        recomp_call(c, 0x69fa20u);
    }
    c->eip = 0x69fdaau; recomp_jump(c, 0x69fdafu); return;
}
__attribute__((noinline)) void fn_0069fdaf(X86 *RECOMP_CTX c) {
    c->eip = 0x69fdafu; recomp_jump(c, 0x69fdb3u); return;  /* 0069fdaf JMP 0x69fdb3 */
}
__attribute__((noinline)) void fn_0069fdb1(X86 *RECOMP_CTX c) {
    {   /* 0069fdb1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x69fdb1u; recomp_jump(c, 0x69fdb3u); return;
}
__attribute__((noinline)) void fn_0069fdb3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 0069fdb3 MOV dword ptr [ESP + 0x2c],0xffffffff */
    c->r[7] = c->r[0];  /* 0069fdbb MOV EDI,EAX */
    c->eip = 0x69fdbbu; recomp_jump(c, 0x69fdbdu); return;
}
__attribute__((noinline)) void fn_0069fdbd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0069fdbd MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0069fdc1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fdc3u; recomp_jump(c, 0x69fde6u); return; }  /* 0069fdc3 JE 0x69fde6 */
    c->eip = 0x69fdc3u; recomp_jump(c, 0x69fdc5u); return;
}
__attribute__((noinline)) void fn_0069fdc5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x18u));  /* 0069fdc5 MOV EDX,dword ptr [EDI + 0x18] */
    {   /* 0069fdc8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[2] + 0x25u))) & 0xffu);  /* 0069fdca MOV AL,byte ptr [EDX + 0x25] */
    c->r[0] = shr32_f(c, c->r[0], 0x2u);  /* 0069fdcd SHR EAX,0x2 */
    {   /* 0069fdd0 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fdd2u; recomp_jump(c, 0x69fde6u); return; }  /* 0069fdd2 JNE 0x69fde6 */
    c->eip = 0x69fdd2u; recomp_jump(c, 0x69fdd4u); return;
}
__attribute__((noinline)) void fn_0069fdd4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0069fdd4 MOV ESI,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0069fdd8 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0069fddb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fddc ADD ECX,0x44 */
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
    {   /* 0069fddf CALL 0x41fb50 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fde4u);
        recomp_call(c, 0x41fb50u);
    }
    c->eip = 0x69fddfu; recomp_jump(c, 0x69fde4u); return;
}
__attribute__((noinline)) void fn_0069fde4(X86 *RECOMP_CTX c) {
    c->eip = 0x69fde4u; recomp_jump(c, 0x69fdeau); return;  /* 0069fde4 JMP 0x69fdea */
}
__attribute__((noinline)) void fn_0069fde6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0069fde6 MOV ESI,dword ptr [ESP + 0x14] */
    c->eip = 0x69fde6u; recomp_jump(c, 0x69fdeau); return;
}
__attribute__((noinline)) void fn_0069fdea(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0069fdea MOV AL,byte ptr [ESP + 0x12] */
    {   /* 0069fdee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fdf0u; recomp_jump(c, 0x69fe1eu); return; }  /* 0069fdf0 JE 0x69fe1e */
    c->eip = 0x69fdf0u; recomp_jump(c, 0x69fdf2u); return;
}
__attribute__((noinline)) void fn_0069fdf2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0xcu);  /* 0069fdf2 LEA EAX,dword ptr [EDI + 0xc] */
    {   /* 0069fdf5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x1cu), (uint32_t)(c->r[0]));  /* 0069fdf7 MOV dword ptr [EDI + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x69fdfau; recomp_jump(c, 0x69fe1eu); return; }  /* 0069fdfa JE 0x69fe1e */
    c->eip = 0x69fdfau; recomp_jump(c, 0x69fdfcu); return;
}
__attribute__((noinline)) void fn_0069fdfc(X86 *RECOMP_CTX c) {
    {   /* 0069fdfc CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69fdffu; recomp_jump(c, 0x69fe1eu); return; }  /* 0069fdff JE 0x69fe1e */
    c->eip = 0x69fdffu; recomp_jump(c, 0x69fe01u); return;
}
__attribute__((noinline)) void fn_0069fe01(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0069fe01 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0069fe04 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fe06u; recomp_jump(c, 0x69fe13u); return; }  /* 0069fe06 JE 0x69fe13 */
    c->eip = 0x69fe06u; recomp_jump(c, 0x69fe08u); return;
}
__attribute__((noinline)) void fn_0069fe08(X86 *RECOMP_CTX c) {
    {   /* 0069fe08 CMP dword ptr [EAX],EDI */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x69fe0au; recomp_jump(c, 0x69fe1eu); return; }  /* 0069fe0a JE 0x69fe1e */
    c->eip = 0x69fe0au; recomp_jump(c, 0x69fe0cu); return;
}
__attribute__((noinline)) void fn_0069fe0c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0069fe0c MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0069fe0f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fe11u; recomp_jump(c, 0x69fe08u); return; }  /* 0069fe11 JNE 0x69fe08 */
    c->eip = 0x69fe11u; recomp_jump(c, 0x69fe13u); return;
}
__attribute__((noinline)) void fn_0069fe13(X86 *RECOMP_CTX c) {
    {   /* 0069fe13 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0069fe14 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0069fe17 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fe1cu);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x69fe17u; recomp_jump(c, 0x69fe1cu); return;
}
__attribute__((noinline)) void fn_0069fe1c(X86 *RECOMP_CTX c) {
    c->eip = 0x69fe1cu; recomp_jump(c, 0x69fe32u); return;  /* 0069fe1c JMP 0x69fe32 */
}
__attribute__((noinline)) void fn_0069fe1e(X86 *RECOMP_CTX c) {
    {   /* 0069fe1e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fe20u; recomp_jump(c, 0x69fe32u); return; }  /* 0069fe20 JE 0x69fe32 */
    c->eip = 0x69fe20u; recomp_jump(c, 0x69fe22u); return;
}
__attribute__((noinline)) void fn_0069fe22(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0069fe22 MOV ECX,EDI */
    {   /* 0069fe24 CALL 0x69fb60 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fe29u);
        recomp_call(c, 0x69fb60u);
    }
    c->eip = 0x69fe24u; recomp_jump(c, 0x69fe29u); return;
}
__attribute__((noinline)) void fn_0069fe29(X86 *RECOMP_CTX c) {
    {   /* 0069fe29 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fe2a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fe2fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69fe2au; recomp_jump(c, 0x69fe2fu); return;
}
__attribute__((noinline)) void fn_0069fe2f(X86 *RECOMP_CTX c) {
    {   /* 0069fe2f ADD ESP,0x4 */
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
    c->eip = 0x69fe2fu; recomp_jump(c, 0x69fe32u); return;
}
__attribute__((noinline)) void fn_0069fe32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0069fe32 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0069fe36 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fe38u; recomp_jump(c, 0x69fc97u); return; }  /* 0069fe38 JNE 0x69fc97 */
    c->eip = 0x69fe38u; recomp_jump(c, 0x69fe3eu); return;
}
__attribute__((noinline)) void fn_0069fe3e(X86 *RECOMP_CTX c) {
    {   /* 0069fe3e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069fe3f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0069fe40 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x69fe40u; recomp_jump(c, 0x69fe41u); return;
}
__attribute__((noinline)) void fn_0069fe41(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0069fe41 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0069fe45 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0069fe46 MOV dword ptr FS:[0x0],ECX */
    {   /* 0069fe4d ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069fe50 RET 0x4 */
}
__attribute__((noinline)) void fn_0069fe60(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0069fe60 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0069fe64 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069fe66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(0x0u));  /* 0069fe67 MOV dword ptr [ECX],0x0 */
    c->r[6] = (c->r[1] + 0x4u);  /* 0069fe6d LEA ESI,dword ptr [ECX + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x69fe70u; recomp_jump(c, 0x69fe79u); return; }  /* 0069fe70 JNE 0x69fe79 */
    c->eip = 0x69fe70u; recomp_jump(c, 0x69fe72u); return;
}
__attribute__((noinline)) void fn_0069fe72(X86 *RECOMP_CTX c) {
    {   /* 0069fe72 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fe74u; recomp_jump(c, 0x69feceu); return; }  /* 0069fe74 JE 0x69fece */
    c->eip = 0x69fe74u; recomp_jump(c, 0x69fe76u); return;
}
__attribute__((noinline)) void fn_0069fe76(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0069fe76 MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x69fe76u; recomp_jump(c, 0x69fe79u); return;
}
__attribute__((noinline)) void fn_0069fe79(X86 *RECOMP_CTX c) {
    {   /* 0069fe79 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fe7bu; recomp_jump(c, 0x69feceu); return; }  /* 0069fe7b JE 0x69fece */
    c->eip = 0x69fe7bu; recomp_jump(c, 0x69fe7du); return;
}
__attribute__((noinline)) void fn_0069fe7d(X86 *RECOMP_CTX c) {
    {   /* 0069fe7d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[7];  /* 0069fe7e MOV EDI,EDI */
    c->eip = 0x69fe7eu; recomp_jump(c, 0x69fe80u); return;
}
__attribute__((noinline)) void fn_0069fe80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0069fe80 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0069fe83 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fe85u; recomp_jump(c, 0x69fe8cu); return; }  /* 0069fe85 JNE 0x69fe8c */
    c->eip = 0x69fe85u; recomp_jump(c, 0x69fe87u); return;
}
__attribute__((noinline)) void fn_0069fe87(X86 *RECOMP_CTX c) {
    {   /* 0069fe87 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x69fe8au; recomp_jump(c, 0x69fecdu); return; }  /* 0069fe8a JE 0x69fecd */
    c->eip = 0x69fe8au; recomp_jump(c, 0x69fe8cu); return;
}
__attribute__((noinline)) void fn_0069fe8c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0069fe8c MOV EDI,dword ptr [ESI] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x20u))) & 0xffu);  /* 0069fe8e MOV AL,byte ptr [EDI + 0x20] */
    {   /* 0069fe91 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69fe93u; recomp_jump(c, 0x69fea9u); return; }  /* 0069fe93 JNE 0x69fea9 */
    c->eip = 0x69fe93u; recomp_jump(c, 0x69fe95u); return;
}
__attribute__((noinline)) void fn_0069fe95(X86 *RECOMP_CTX c) {
    {   /* 0069fe95 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fe97u; recomp_jump(c, 0x69fea9u); return; }  /* 0069fe97 JE 0x69fea9 */
    c->eip = 0x69fe97u; recomp_jump(c, 0x69fe99u); return;
}
__attribute__((noinline)) void fn_0069fe99(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0069fe99 MOV ECX,EDI */
    {   /* 0069fe9b CALL 0x69fb60 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fea0u);
        recomp_call(c, 0x69fb60u);
    }
    c->eip = 0x69fe9bu; recomp_jump(c, 0x69fea0u); return;
}
__attribute__((noinline)) void fn_0069fea0(X86 *RECOMP_CTX c) {
    {   /* 0069fea0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fea1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fea6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69fea1u; recomp_jump(c, 0x69fea6u); return;
}
__attribute__((noinline)) void fn_0069fea6(X86 *RECOMP_CTX c) {
    {   /* 0069fea6 ADD ESP,0x4 */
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
    c->eip = 0x69fea6u; recomp_jump(c, 0x69fea9u); return;
}
__attribute__((noinline)) void fn_0069fea9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0069fea9 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0069feac TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69feaeu; recomp_jump(c, 0x69fec5u); return; }  /* 0069feae JE 0x69fec5 */
    c->eip = 0x69feaeu; recomp_jump(c, 0x69feb0u); return;
}
__attribute__((noinline)) void fn_0069feb0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0069feb0 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0069feb3 MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32(c->r[0]);  /* 0069feb6 MOV EDX,dword ptr [EAX] */
    {   /* 0069feb8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0069feb9 MOV dword ptr [ESI],EDX */
    {   /* 0069febb CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fec0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x69febbu; recomp_jump(c, 0x69fec0u); return;
}
__attribute__((noinline)) void fn_0069fec0(X86 *RECOMP_CTX c) {
    {   /* 0069fec0 ADD ESP,0x4 */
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
    c->eip = 0x69fec3u; recomp_jump(c, 0x69fe80u); return;  /* 0069fec3 JMP 0x69fe80 */
}
__attribute__((noinline)) void fn_0069fec5(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0069fec5 MOV dword ptr [ESI],0x0 */
    c->eip = 0x69fecbu; recomp_jump(c, 0x69fe80u); return;  /* 0069fecb JMP 0x69fe80 */
}
__attribute__((noinline)) void fn_0069fecd(X86 *RECOMP_CTX c) {
    {   /* 0069fecd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x69fecdu; recomp_jump(c, 0x69feceu); return;
}
__attribute__((noinline)) void fn_0069fece(X86 *RECOMP_CTX c) {
    {   /* 0069fece POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0069fecf RET 0x4 */
}
__attribute__((noinline)) void fn_0069fee0(X86 *RECOMP_CTX c) {
    {   /* 0069fee0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fee1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fee2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069fee3 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0069fee5 MOV EAX,dword ptr [ESI] */
    {   /* 0069fee7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069fee8 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069feea XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069feec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xeu), (uint8_t)(0x0u));  /* 0069feee MOV byte ptr [ESP + 0xe],0x0 */
    wr8((c->r[4] + 0xfu), (uint8_t)(0x0u));  /* 0069fef3 MOV byte ptr [ESP + 0xf],0x0 */
    if (c->eflags_zf) { c->eip = 0x69fef8u; recomp_jump(c, 0x69ff19u); return; }  /* 0069fef8 JE 0x69ff19 */
    c->eip = 0x69fef8u; recomp_jump(c, 0x69fefau); return;
}
__attribute__((noinline)) void fn_0069fefa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0069fefa MOV ECX,dword ptr [EAX] */
    {   /* 0069fefc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69fefeu; recomp_jump(c, 0x69ff19u); return; }  /* 0069fefe JE 0x69ff19 */
    c->eip = 0x69fefeu; recomp_jump(c, 0x69ff00u); return;
}
__attribute__((noinline)) void fn_0069ff00(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x20u))) & 0xffu);  /* 0069ff00 MOV DL,byte ptr [ECX + 0x20] */
    {   /* 0069ff03 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff05u; recomp_jump(c, 0x69ff19u); return; }  /* 0069ff05 JE 0x69ff19 */
    c->eip = 0x69ff05u; recomp_jump(c, 0x69ff07u); return;
}
__attribute__((noinline)) void fn_0069ff07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x18u));  /* 0069ff07 MOV ECX,dword ptr [ECX + 0x18] */
    {   /* 0069ff0a XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x25u))) & 0xffu);  /* 0069ff0c MOV DL,byte ptr [ECX + 0x25] */
    c->r[2] = shr32_f(c, c->r[2], 0x6u);  /* 0069ff0f SHR EDX,0x6 */
    {   /* 0069ff12 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69ff15u; recomp_jump(c, 0x69ff19u); return; }  /* 0069ff15 JNE 0x69ff19 */
    c->eip = 0x69ff15u; recomp_jump(c, 0x69ff17u); return;
}
__attribute__((noinline)) void fn_0069ff17(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0069ff17 MOV BL,0x1 */
    c->eip = 0x69ff17u; recomp_jump(c, 0x69ff19u); return;
}
__attribute__((noinline)) void fn_0069ff19(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 0069ff19 MOV CL,byte ptr [ESP + 0x14] */
    {   /* 0069ff1d TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff1fu; recomp_jump(c, 0x69ff35u); return; }  /* 0069ff1f JE 0x69ff35 */
    c->eip = 0x69ff1fu; recomp_jump(c, 0x69ff21u); return;
}
__attribute__((noinline)) void fn_0069ff21(X86 *RECOMP_CTX c) {
    {   /* 0069ff21 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff23u; recomp_jump(c, 0x69ff4bu); return; }  /* 0069ff23 JE 0x69ff4b */
    c->eip = 0x69ff23u; recomp_jump(c, 0x69ff25u); return;
}
__attribute__((noinline)) void fn_0069ff25(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0069ff25 MOV ECX,dword ptr [EAX] */
    {   /* 0069ff27 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff29u; recomp_jump(c, 0x69ff35u); return; }  /* 0069ff29 JE 0x69ff35 */
    c->eip = 0x69ff29u; recomp_jump(c, 0x69ff2bu); return;
}
__attribute__((noinline)) void fn_0069ff2b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x18u));  /* 0069ff2b MOV EDI,dword ptr [ECX + 0x18] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[1] + 0x8u))) & 0xffu);  /* 0069ff2e MOV CL,byte ptr [ECX + 0x8] */
    wr8((c->r[4] + 0xeu), (uint8_t)((uint8_t)c->r[1]));  /* 0069ff31 MOV byte ptr [ESP + 0xe],CL */
    c->eip = 0x69ff31u; recomp_jump(c, 0x69ff35u); return;
}
__attribute__((noinline)) void fn_0069ff35(X86 *RECOMP_CTX c) {
    {   /* 0069ff35 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff37u; recomp_jump(c, 0x69ff4bu); return; }  /* 0069ff37 JE 0x69ff4b */
    c->eip = 0x69ff37u; recomp_jump(c, 0x69ff39u); return;
}
__attribute__((noinline)) void fn_0069ff39(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0069ff39 MOV EAX,dword ptr [EAX] */
    {   /* 0069ff3b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff3du; recomp_jump(c, 0x69ff4bu); return; }  /* 0069ff3d JE 0x69ff4b */
    c->eip = 0x69ff3du; recomp_jump(c, 0x69ff3fu); return;
}
__attribute__((noinline)) void fn_0069ff3f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x20u))) & 0xffu);  /* 0069ff3f MOV CL,byte ptr [EAX + 0x20] */
    {   /* 0069ff42 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff44u; recomp_jump(c, 0x69ff4bu); return; }  /* 0069ff44 JE 0x69ff4b */
    c->eip = 0x69ff44u; recomp_jump(c, 0x69ff46u); return;
}
__attribute__((noinline)) void fn_0069ff46(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0xfu), (uint8_t)(0x1u));  /* 0069ff46 MOV byte ptr [ESP + 0xf],0x1 */
    c->eip = 0x69ff46u; recomp_jump(c, 0x69ff4bu); return;
}
__attribute__((noinline)) void fn_0069ff4b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0069ff4b MOV AL,byte ptr [ESP + 0x18] */
    {   /* 0069ff4f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0069ff51 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x69ff53u; recomp_jump(c, 0x69ff59u); return; }  /* 0069ff53 JE 0x69ff59 */
    c->eip = 0x69ff53u; recomp_jump(c, 0x69ff55u); return;
}
__attribute__((noinline)) void fn_0069ff55(X86 *RECOMP_CTX c) {
    {   /* 0069ff55 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69ff57u; recomp_jump(c, 0x69ff5bu); return;  /* 0069ff57 JMP 0x69ff5b */
}
__attribute__((noinline)) void fn_0069ff59(X86 *RECOMP_CTX c) {
    {   /* 0069ff59 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x69ff59u; recomp_jump(c, 0x69ff5bu); return;
}
__attribute__((noinline)) void fn_0069ff5b(X86 *RECOMP_CTX c) {
    {   /* 0069ff5b CALL 0x69fe60 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ff60u);
        recomp_call(c, 0x69fe60u);
    }
    c->eip = 0x69ff5bu; recomp_jump(c, 0x69ff60u); return;
}
__attribute__((noinline)) void fn_0069ff60(X86 *RECOMP_CTX c) {
    {   /* 0069ff60 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff62u; recomp_jump(c, 0x69ff8fu); return; }  /* 0069ff62 JE 0x69ff8f */
    c->eip = 0x69ff62u; recomp_jump(c, 0x69ff64u); return;
}
__attribute__((noinline)) void fn_0069ff64(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0069ff64 MOV ECX,EDI */
    {   /* 0069ff66 CALL 0x5255d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ff6bu);
        recomp_call(c, 0x5255d0u);
    }
    c->eip = 0x69ff66u; recomp_jump(c, 0x69ff6bu); return;
}
__attribute__((noinline)) void fn_0069ff6b(X86 *RECOMP_CTX c) {
    {   /* 0069ff6b TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69ff6du; recomp_jump(c, 0x69ff8fu); return; }  /* 0069ff6d JNE 0x69ff8f */
    c->eip = 0x69ff6du; recomp_jump(c, 0x69ff6fu); return;
}
__attribute__((noinline)) void fn_0069ff6f(X86 *RECOMP_CTX c) {
    {   /* 0069ff6f TEST byte ptr [EDI + 0x25],0x1 */
        uint32_t r_ = (rd8((c->r[7] + 0x25u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69ff73u; recomp_jump(c, 0x69ff86u); return; }  /* 0069ff73 JNE 0x69ff86 */
    c->eip = 0x69ff73u; recomp_jump(c, 0x69ff75u); return;
}
__attribute__((noinline)) void fn_0069ff75(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0069ff75 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0069ff78 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0069ff79 MOV ECX,EDI */
    {   /* 0069ff7b CALL 0x526350 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ff80u);
        recomp_call(c, 0x526350u);
    }
    c->eip = 0x69ff7bu; recomp_jump(c, 0x69ff80u); return;
}
__attribute__((noinline)) void fn_0069ff80(X86 *RECOMP_CTX c) {
    {   /* 0069ff80 TEST byte ptr [EDI + 0x25],0x1 */
        uint32_t r_ = (rd8((c->r[7] + 0x25u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff84u; recomp_jump(c, 0x69ff8fu); return; }  /* 0069ff84 JE 0x69ff8f */
    c->eip = 0x69ff84u; recomp_jump(c, 0x69ff86u); return;
}
__attribute__((noinline)) void fn_0069ff86(X86 *RECOMP_CTX c) {
    {   /* 0069ff86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069ff87 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0069ff88 MOV AL,0x1 */
    {   /* 0069ff8a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0069ff8b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0069ff8c RET 0x8 */
}
__attribute__((noinline)) void fn_0069ff8f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xeu))) & 0xffu);  /* 0069ff8f MOV AL,byte ptr [ESP + 0xe] */
    {   /* 0069ff93 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x69ff95u; recomp_jump(c, 0x69ffa7u); return; }  /* 0069ff95 JE 0x69ffa7 */
    c->eip = 0x69ff95u; recomp_jump(c, 0x69ff97u); return;
}
__attribute__((noinline)) void fn_0069ff97(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xfu))) & 0xffu);  /* 0069ff97 MOV AL,byte ptr [ESP + 0xf] */
    {   /* 0069ff9b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x69ff9du; recomp_jump(c, 0x69ffa7u); return; }  /* 0069ff9d JNE 0x69ffa7 */
    c->eip = 0x69ff9du; recomp_jump(c, 0x69ff9fu); return;
}
__attribute__((noinline)) void fn_0069ff9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0069ff9f MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0069ffa2 ADD EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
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
    c->eip = 0x69ffa5u; recomp_jump(c, 0x69ffb1u); return;  /* 0069ffa5 JMP 0x69ffb1 */
}
__attribute__((noinline)) void fn_0069ffa7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0069ffa7 MOV EAX,dword ptr [0xad51d4] */
    {   /* 0069ffac ADD EAX,0x5e4 */
        uint32_t a_ = c->r[0], b_ = 0x5e4u;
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
    c->eip = 0x69ffacu; recomp_jump(c, 0x69ffb1u); return;
}
__attribute__((noinline)) void fn_0069ffb1(X86 *RECOMP_CTX c) {
    {   /* 0069ffb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0069ffb2 MOV ECX,ESI */
    {   /* 0069ffb4 CALL 0x69fc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x69ffb9u);
        recomp_call(c, 0x69fc20u);
    }
    c->eip = 0x69ffb4u; recomp_jump(c, 0x69ffb9u); return;
}
__attribute__((noinline)) void fn_0069ffb9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0069ffb9 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0069ffbc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0069ffbe MOV dword ptr [ESI],EAX */
    if (c->eflags_zf) { c->eip = 0x69ffc0u; recomp_jump(c, 0x69ffc7u); return; }  /* 0069ffc0 JE 0x69ffc7 */
    c->eip = 0x69ffc0u; recomp_jump(c, 0x69ffc2u); return;
}
__attribute__((noinline)) void fn_0069ffc2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0069ffc2 MOV EAX,dword ptr [EAX + 0x4] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0069ffc5 MOV dword ptr [ESI],EAX */
    c->eip = 0x69ffc5u; recomp_jump(c, 0x69ffc7u); return;
}
__attribute__((noinline)) void fn_0069ffc7(X86 *RECOMP_CTX c) {
    {   /* 0069ffc7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0069ffc8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0069ffc9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0069ffcb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0069ffcc POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0069ffcd RET 0x8 */
}
__attribute__((noinline)) void fn_0069ffd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0069ffd0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0069ffd6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ffd8 PUSH 0x986b5b */
        uint32_t v_ = 0x986b5bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ffdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0069ffde MOV dword ptr FS:[0x0],ESP */
    {   /* 0069ffe5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ffe6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ffe7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0069ffe8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0069ffe9 MOV ESI,ECX */
    {   /* 0069ffeb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0069ffed MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 0069fff4 CALL 0x69fe60 */
        c->r[4] -= 4; wr32(c->r[4], 0x69fff9u);
        recomp_call(c, 0x69fe60u);
    }
    c->eip = 0x69fff4u; recomp_jump(c, 0x69fff9u); return;
}
__attribute__((noinline)) void fn_0069fff9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0069fff9 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 0069fffd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0069ffff MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 006a0003 MOV dword ptr [ESI + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x6a0006u; recomp_jump(c, 0x6a001cu); return; }  /* 006a0006 JNE 0x6a001c */
    c->eip = 0x6a0006u; recomp_jump(c, 0x6a0008u); return;
}
bool unit_0069f03e(X86* c, uint32_t va) {
    switch (va) {
    case 0x69f03e: fn_0069f03e(c); return true;
    case 0x69f050: fn_0069f050(c); return true;
    case 0x69f058: fn_0069f058(c); return true;
    case 0x69f079: fn_0069f079(c); return true;
    case 0x69f082: fn_0069f082(c); return true;
    case 0x69f089: fn_0069f089(c); return true;
    case 0x69f091: fn_0069f091(c); return true;
    case 0x69f0a2: fn_0069f0a2(c); return true;
    case 0x69f0b3: fn_0069f0b3(c); return true;
    case 0x69f0bf: fn_0069f0bf(c); return true;
    case 0x69f0d0: fn_0069f0d0(c); return true;
    case 0x69f0f0: fn_0069f0f0(c); return true;
    case 0x69f139: fn_0069f139(c); return true;
    case 0x69f141: fn_0069f141(c); return true;
    case 0x69f149: fn_0069f149(c); return true;
    case 0x69f170: fn_0069f170(c); return true;
    case 0x69f190: fn_0069f190(c); return true;
    case 0x69f19a: fn_0069f19a(c); return true;
    case 0x69f19f: fn_0069f19f(c); return true;
    case 0x69f1a5: fn_0069f1a5(c); return true;
    case 0x69f1b0: fn_0069f1b0(c); return true;
    case 0x69f1b7: fn_0069f1b7(c); return true;
    case 0x69f1bd: fn_0069f1bd(c); return true;
    case 0x69f1c4: fn_0069f1c4(c); return true;
    case 0x69f1c9: fn_0069f1c9(c); return true;
    case 0x69f1cf: fn_0069f1cf(c); return true;
    case 0x69f1e0: fn_0069f1e0(c); return true;
    case 0x69f1e7: fn_0069f1e7(c); return true;
    case 0x69f1ea: fn_0069f1ea(c); return true;
    case 0x69f1f0: fn_0069f1f0(c); return true;
    case 0x69f1fd: fn_0069f1fd(c); return true;
    case 0x69f201: fn_0069f201(c); return true;
    case 0x69f206: fn_0069f206(c); return true;
    case 0x69f20c: fn_0069f20c(c); return true;
    case 0x69f211: fn_0069f211(c); return true;
    case 0x69f219: fn_0069f219(c); return true;
    case 0x69f220: fn_0069f220(c); return true;
    case 0x69f226: fn_0069f226(c); return true;
    case 0x69f22f: fn_0069f22f(c); return true;
    case 0x69f234: fn_0069f234(c); return true;
    case 0x69f23a: fn_0069f23a(c); return true;
    case 0x69f240: fn_0069f240(c); return true;
    case 0x69f24a: fn_0069f24a(c); return true;
    case 0x69f251: fn_0069f251(c); return true;
    case 0x69f255: fn_0069f255(c); return true;
    case 0x69f259: fn_0069f259(c); return true;
    case 0x69f261: fn_0069f261(c); return true;
    case 0x69f267: fn_0069f267(c); return true;
    case 0x69f26b: fn_0069f26b(c); return true;
    case 0x69f272: fn_0069f272(c); return true;
    case 0x69f280: fn_0069f280(c); return true;
    case 0x69f286: fn_0069f286(c); return true;
    case 0x69f289: fn_0069f289(c); return true;
    case 0x69f290: fn_0069f290(c); return true;
    case 0x69f299: fn_0069f299(c); return true;
    case 0x69f2a0: fn_0069f2a0(c); return true;
    case 0x69f2a7: fn_0069f2a7(c); return true;
    case 0x69f2c8: fn_0069f2c8(c); return true;
    case 0x69f2cf: fn_0069f2cf(c); return true;
    case 0x69f2d0: fn_0069f2d0(c); return true;
    case 0x69f2e1: fn_0069f2e1(c); return true;
    case 0x69f2e5: fn_0069f2e5(c); return true;
    case 0x69f2ea: fn_0069f2ea(c); return true;
    case 0x69f2f0: fn_0069f2f0(c); return true;
    case 0x69f2f7: fn_0069f2f7(c); return true;
    case 0x69f306: fn_0069f306(c); return true;
    case 0x69f315: fn_0069f315(c); return true;
    case 0x69f31d: fn_0069f31d(c); return true;
    case 0x69f338: fn_0069f338(c); return true;
    case 0x69f34a: fn_0069f34a(c); return true;
    case 0x69f353: fn_0069f353(c); return true;
    case 0x69f36b: fn_0069f36b(c); return true;
    case 0x69f36e: fn_0069f36e(c); return true;
    case 0x69f380: fn_0069f380(c); return true;
    case 0x69f3a6: fn_0069f3a6(c); return true;
    case 0x69f3aa: fn_0069f3aa(c); return true;
    case 0x69f3c4: fn_0069f3c4(c); return true;
    case 0x69f3dd: fn_0069f3dd(c); return true;
    case 0x69f3e4: fn_0069f3e4(c); return true;
    case 0x69f3eb: fn_0069f3eb(c); return true;
    case 0x69f403: fn_0069f403(c); return true;
    case 0x69f40b: fn_0069f40b(c); return true;
    case 0x69f41b: fn_0069f41b(c); return true;
    case 0x69f42c: fn_0069f42c(c); return true;
    case 0x69f43d: fn_0069f43d(c); return true;
    case 0x69f44e: fn_0069f44e(c); return true;
    case 0x69f459: fn_0069f459(c); return true;
    case 0x69f460: fn_0069f460(c); return true;
    case 0x69f472: fn_0069f472(c); return true;
    case 0x69f47d: fn_0069f47d(c); return true;
    case 0x69f484: fn_0069f484(c); return true;
    case 0x69f496: fn_0069f496(c); return true;
    case 0x69f4a1: fn_0069f4a1(c); return true;
    case 0x69f4a8: fn_0069f4a8(c); return true;
    case 0x69f4ba: fn_0069f4ba(c); return true;
    case 0x69f4c2: fn_0069f4c2(c); return true;
    case 0x69f4d4: fn_0069f4d4(c); return true;
    case 0x69f4dc: fn_0069f4dc(c); return true;
    case 0x69f4f7: fn_0069f4f7(c); return true;
    case 0x69f508: fn_0069f508(c); return true;
    case 0x69f50d: fn_0069f50d(c); return true;
    case 0x69f524: fn_0069f524(c); return true;
    case 0x69f527: fn_0069f527(c); return true;
    case 0x69f532: fn_0069f532(c); return true;
    case 0x69f536: fn_0069f536(c); return true;
    case 0x69f54d: fn_0069f54d(c); return true;
    case 0x69f561: fn_0069f561(c); return true;
    case 0x69f564: fn_0069f564(c); return true;
    case 0x69f569: fn_0069f569(c); return true;
    case 0x69f580: fn_0069f580(c); return true;
    case 0x69f5b9: fn_0069f5b9(c); return true;
    case 0x69f5c1: fn_0069f5c1(c); return true;
    case 0x69f5cb: fn_0069f5cb(c); return true;
    case 0x69f5d8: fn_0069f5d8(c); return true;
    case 0x69f5e0: fn_0069f5e0(c); return true;
    case 0x69f5e7: fn_0069f5e7(c); return true;
    case 0x69f5eb: fn_0069f5eb(c); return true;
    case 0x69f5ee: fn_0069f5ee(c); return true;
    case 0x69f5f2: fn_0069f5f2(c); return true;
    case 0x69f5f7: fn_0069f5f7(c); return true;
    case 0x69f5fd: fn_0069f5fd(c); return true;
    case 0x69f604: fn_0069f604(c); return true;
    case 0x69f614: fn_0069f614(c); return true;
    case 0x69f630: fn_0069f630(c); return true;
    case 0x69f632: fn_0069f632(c); return true;
    case 0x69f634: fn_0069f634(c); return true;
    case 0x69f641: fn_0069f641(c); return true;
    case 0x69f645: fn_0069f645(c); return true;
    case 0x69f64d: fn_0069f64d(c); return true;
    case 0x69f65e: fn_0069f65e(c); return true;
    case 0x69f680: fn_0069f680(c); return true;
    case 0x69f6ae: fn_0069f6ae(c); return true;
    case 0x69f6b6: fn_0069f6b6(c); return true;
    case 0x69f6c8: fn_0069f6c8(c); return true;
    case 0x69f6d2: fn_0069f6d2(c); return true;
    case 0x69f6e1: fn_0069f6e1(c); return true;
    case 0x69f6e9: fn_0069f6e9(c); return true;
    case 0x69f6ff: fn_0069f6ff(c); return true;
    case 0x69f717: fn_0069f717(c); return true;
    case 0x69f71c: fn_0069f71c(c); return true;
    case 0x69f738: fn_0069f738(c); return true;
    case 0x69f73b: fn_0069f73b(c); return true;
    case 0x69f750: fn_0069f750(c); return true;
    case 0x69f76f: fn_0069f76f(c); return true;
    case 0x69f777: fn_0069f777(c); return true;
    case 0x69f78b: fn_0069f78b(c); return true;
    case 0x69f799: fn_0069f799(c); return true;
    case 0x69f7aa: fn_0069f7aa(c); return true;
    case 0x69f7bb: fn_0069f7bb(c); return true;
    case 0x69f7cc: fn_0069f7cc(c); return true;
    case 0x69f7de: fn_0069f7de(c); return true;
    case 0x69f7f6: fn_0069f7f6(c); return true;
    case 0x69f7ff: fn_0069f7ff(c); return true;
    case 0x69f817: fn_0069f817(c); return true;
    case 0x69f82f: fn_0069f82f(c); return true;
    case 0x69f838: fn_0069f838(c); return true;
    case 0x69f850: fn_0069f850(c); return true;
    case 0x69f868: fn_0069f868(c); return true;
    case 0x69f871: fn_0069f871(c); return true;
    case 0x69f882: fn_0069f882(c); return true;
    case 0x69f88a: fn_0069f88a(c); return true;
    case 0x69f8a1: fn_0069f8a1(c); return true;
    case 0x69f8a9: fn_0069f8a9(c); return true;
    case 0x69f8ba: fn_0069f8ba(c); return true;
    case 0x69f8cb: fn_0069f8cb(c); return true;
    case 0x69f8ed: fn_0069f8ed(c); return true;
    case 0x69f8fc: fn_0069f8fc(c); return true;
    case 0x69f905: fn_0069f905(c); return true;
    case 0x69f90b: fn_0069f90b(c); return true;
    case 0x69f91c: fn_0069f91c(c); return true;
    case 0x69f93e: fn_0069f93e(c); return true;
    case 0x69f94d: fn_0069f94d(c); return true;
    case 0x69f956: fn_0069f956(c); return true;
    case 0x69f962: fn_0069f962(c); return true;
    case 0x69f980: fn_0069f980(c); return true;
    case 0x69f982: fn_0069f982(c); return true;
    case 0x69f99e: fn_0069f99e(c); return true;
    case 0x69f9a3: fn_0069f9a3(c); return true;
    case 0x69f9a6: fn_0069f9a6(c); return true;
    case 0x69f9b2: fn_0069f9b2(c); return true;
    case 0x69f9c0: fn_0069f9c0(c); return true;
    case 0x69fa0a: fn_0069fa0a(c); return true;
    case 0x69fa20: fn_0069fa20(c); return true;
    case 0x69fa6f: fn_0069fa6f(c); return true;
    case 0x69fa78: fn_0069fa78(c); return true;
    case 0x69fa7b: fn_0069fa7b(c); return true;
    case 0x69fa95: fn_0069fa95(c); return true;
    case 0x69faa7: fn_0069faa7(c); return true;
    case 0x69fab4: fn_0069fab4(c); return true;
    case 0x69fabc: fn_0069fabc(c); return true;
    case 0x69fad3: fn_0069fad3(c); return true;
    case 0x69fad7: fn_0069fad7(c); return true;
    case 0x69fae6: fn_0069fae6(c); return true;
    case 0x69faea: fn_0069faea(c); return true;
    case 0x69faf1: fn_0069faf1(c); return true;
    case 0x69faf6: fn_0069faf6(c); return true;
    case 0x69faff: fn_0069faff(c); return true;
    case 0x69fb04: fn_0069fb04(c); return true;
    case 0x69fb0e: fn_0069fb0e(c); return true;
    case 0x69fb13: fn_0069fb13(c); return true;
    case 0x69fb18: fn_0069fb18(c); return true;
    case 0x69fb1d: fn_0069fb1d(c); return true;
    case 0x69fb20: fn_0069fb20(c); return true;
    case 0x69fb3a: fn_0069fb3a(c); return true;
    case 0x69fb60: fn_0069fb60(c); return true;
    case 0x69fb85: fn_0069fb85(c); return true;
    case 0x69fb8d: fn_0069fb8d(c); return true;
    case 0x69fb90: fn_0069fb90(c); return true;
    case 0x69fb95: fn_0069fb95(c); return true;
    case 0x69fb99: fn_0069fb99(c); return true;
    case 0x69fb9f: fn_0069fb9f(c); return true;
    case 0x69fba8: fn_0069fba8(c); return true;
    case 0x69fbbb: fn_0069fbbb(c); return true;
    case 0x69fbcb: fn_0069fbcb(c); return true;
    case 0x69fbce: fn_0069fbce(c); return true;
    case 0x69fbd5: fn_0069fbd5(c); return true;
    case 0x69fbe5: fn_0069fbe5(c); return true;
    case 0x69fbea: fn_0069fbea(c); return true;
    case 0x69fbee: fn_0069fbee(c); return true;
    case 0x69fbef: fn_0069fbef(c); return true;
    case 0x69fbf0: fn_0069fbf0(c); return true;
    case 0x69fbf9: fn_0069fbf9(c); return true;
    case 0x69fc20: fn_0069fc20(c); return true;
    case 0x69fc5b: fn_0069fc5b(c); return true;
    case 0x69fc6f: fn_0069fc6f(c); return true;
    case 0x69fc70: fn_0069fc70(c); return true;
    case 0x69fc75: fn_0069fc75(c); return true;
    case 0x69fc76: fn_0069fc76(c); return true;
    case 0x69fc7d: fn_0069fc7d(c); return true;
    case 0x69fc86: fn_0069fc86(c); return true;
    case 0x69fc92: fn_0069fc92(c); return true;
    case 0x69fc97: fn_0069fc97(c); return true;
    case 0x69fca0: fn_0069fca0(c); return true;
    case 0x69fcaa: fn_0069fcaa(c); return true;
    case 0x69fcba: fn_0069fcba(c); return true;
    case 0x69fcc3: fn_0069fcc3(c); return true;
    case 0x69fcc7: fn_0069fcc7(c); return true;
    case 0x69fcd3: fn_0069fcd3(c); return true;
    case 0x69fcd9: fn_0069fcd9(c); return true;
    case 0x69fce1: fn_0069fce1(c); return true;
    case 0x69fceb: fn_0069fceb(c); return true;
    case 0x69fcf0: fn_0069fcf0(c); return true;
    case 0x69fcff: fn_0069fcff(c); return true;
    case 0x69fd03: fn_0069fd03(c); return true;
    case 0x69fd0b: fn_0069fd0b(c); return true;
    case 0x69fd10: fn_0069fd10(c); return true;
    case 0x69fd30: fn_0069fd30(c); return true;
    case 0x69fd3a: fn_0069fd3a(c); return true;
    case 0x69fd42: fn_0069fd42(c); return true;
    case 0x69fd57: fn_0069fd57(c); return true;
    case 0x69fd5f: fn_0069fd5f(c); return true;
    case 0x69fd68: fn_0069fd68(c); return true;
    case 0x69fd6c: fn_0069fd6c(c); return true;
    case 0x69fd73: fn_0069fd73(c); return true;
    case 0x69fd78: fn_0069fd78(c); return true;
    case 0x69fd82: fn_0069fd82(c); return true;
    case 0x69fd89: fn_0069fd89(c); return true;
    case 0x69fd98: fn_0069fd98(c); return true;
    case 0x69fdaf: fn_0069fdaf(c); return true;
    case 0x69fdb1: fn_0069fdb1(c); return true;
    case 0x69fdb3: fn_0069fdb3(c); return true;
    case 0x69fdbd: fn_0069fdbd(c); return true;
    case 0x69fdc5: fn_0069fdc5(c); return true;
    case 0x69fdd4: fn_0069fdd4(c); return true;
    case 0x69fde4: fn_0069fde4(c); return true;
    case 0x69fde6: fn_0069fde6(c); return true;
    case 0x69fdea: fn_0069fdea(c); return true;
    case 0x69fdf2: fn_0069fdf2(c); return true;
    case 0x69fdfc: fn_0069fdfc(c); return true;
    case 0x69fe01: fn_0069fe01(c); return true;
    case 0x69fe08: fn_0069fe08(c); return true;
    case 0x69fe0c: fn_0069fe0c(c); return true;
    case 0x69fe13: fn_0069fe13(c); return true;
    case 0x69fe1c: fn_0069fe1c(c); return true;
    case 0x69fe1e: fn_0069fe1e(c); return true;
    case 0x69fe22: fn_0069fe22(c); return true;
    case 0x69fe29: fn_0069fe29(c); return true;
    case 0x69fe2f: fn_0069fe2f(c); return true;
    case 0x69fe32: fn_0069fe32(c); return true;
    case 0x69fe3e: fn_0069fe3e(c); return true;
    case 0x69fe41: fn_0069fe41(c); return true;
    case 0x69fe60: fn_0069fe60(c); return true;
    case 0x69fe72: fn_0069fe72(c); return true;
    case 0x69fe76: fn_0069fe76(c); return true;
    case 0x69fe79: fn_0069fe79(c); return true;
    case 0x69fe7d: fn_0069fe7d(c); return true;
    case 0x69fe80: fn_0069fe80(c); return true;
    case 0x69fe87: fn_0069fe87(c); return true;
    case 0x69fe8c: fn_0069fe8c(c); return true;
    case 0x69fe95: fn_0069fe95(c); return true;
    case 0x69fe99: fn_0069fe99(c); return true;
    case 0x69fea0: fn_0069fea0(c); return true;
    case 0x69fea6: fn_0069fea6(c); return true;
    case 0x69fea9: fn_0069fea9(c); return true;
    case 0x69feb0: fn_0069feb0(c); return true;
    case 0x69fec0: fn_0069fec0(c); return true;
    case 0x69fec5: fn_0069fec5(c); return true;
    case 0x69fecd: fn_0069fecd(c); return true;
    case 0x69fece: fn_0069fece(c); return true;
    case 0x69fee0: fn_0069fee0(c); return true;
    case 0x69fefa: fn_0069fefa(c); return true;
    case 0x69ff00: fn_0069ff00(c); return true;
    case 0x69ff07: fn_0069ff07(c); return true;
    case 0x69ff17: fn_0069ff17(c); return true;
    case 0x69ff19: fn_0069ff19(c); return true;
    case 0x69ff21: fn_0069ff21(c); return true;
    case 0x69ff25: fn_0069ff25(c); return true;
    case 0x69ff2b: fn_0069ff2b(c); return true;
    case 0x69ff35: fn_0069ff35(c); return true;
    case 0x69ff39: fn_0069ff39(c); return true;
    case 0x69ff3f: fn_0069ff3f(c); return true;
    case 0x69ff46: fn_0069ff46(c); return true;
    case 0x69ff4b: fn_0069ff4b(c); return true;
    case 0x69ff55: fn_0069ff55(c); return true;
    case 0x69ff59: fn_0069ff59(c); return true;
    case 0x69ff5b: fn_0069ff5b(c); return true;
    case 0x69ff60: fn_0069ff60(c); return true;
    case 0x69ff64: fn_0069ff64(c); return true;
    case 0x69ff6b: fn_0069ff6b(c); return true;
    case 0x69ff6f: fn_0069ff6f(c); return true;
    case 0x69ff75: fn_0069ff75(c); return true;
    case 0x69ff80: fn_0069ff80(c); return true;
    case 0x69ff86: fn_0069ff86(c); return true;
    case 0x69ff8f: fn_0069ff8f(c); return true;
    case 0x69ff97: fn_0069ff97(c); return true;
    case 0x69ff9f: fn_0069ff9f(c); return true;
    case 0x69ffa7: fn_0069ffa7(c); return true;
    case 0x69ffb1: fn_0069ffb1(c); return true;
    case 0x69ffb9: fn_0069ffb9(c); return true;
    case 0x69ffc2: fn_0069ffc2(c); return true;
    case 0x69ffc7: fn_0069ffc7(c); return true;
    case 0x69ffd0: fn_0069ffd0(c); return true;
    case 0x69fff9: fn_0069fff9(c); return true;
    default: return false;
    }
}
