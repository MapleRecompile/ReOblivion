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
__attribute__((noinline)) void fn_00515a20(X86 *RECOMP_CTX c) {
    {   /* 00515a20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00515a21 MOV ESI,ECX */
    {   /* 00515a23 CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x515a28u);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x515a23u; recomp_jump(c, 0x515a28u); return;
}
__attribute__((noinline)) void fn_00515a28(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x30u);  /* 00515a28 LEA ECX,dword ptr [ESI + 0x30] */
    {   /* 00515a2b CALL 0x55e530 */
        c->r[4] -= 4; wr32(c->r[4], 0x515a30u);
        recomp_call(c, 0x55e530u);
    }
    c->eip = 0x515a2bu; recomp_jump(c, 0x515a30u); return;
}
__attribute__((noinline)) void fn_00515a30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 00515a30 MOV EAX,dword ptr [0xad76b4] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xccdu))) & 0xffu);  /* 00515a35 MOV CL,byte ptr [EAX + 0xccd] */
    {   /* 00515a3b TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x515a3du; recomp_jump(c, 0x515aaau); return; }  /* 00515a3d JNE 0x515aaa */
    c->eip = 0x515a3du; recomp_jump(c, 0x515a3fu); return;
}
__attribute__((noinline)) void fn_00515a3f(X86 *RECOMP_CTX c) {
    {   /* 00515a3f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x40u));  /* 00515a40 MOV EDI,dword ptr [ESI + 0x40] */
    {   /* 00515a43 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x515a45u; recomp_jump(c, 0x515a5fu); return; }  /* 00515a45 JE 0x515a5f */
    c->eip = 0x515a45u; recomp_jump(c, 0x515a47u); return;
}
__attribute__((noinline)) void fn_00515a47(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 00515a47 MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 00515a4a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x515a4cu; recomp_jump(c, 0x515aa9u); return; }  /* 00515a4c JE 0x515aa9 */
    c->eip = 0x515a4cu; recomp_jump(c, 0x515a4eu); return;
}
__attribute__((noinline)) void fn_00515a4e(X86 *RECOMP_CTX c) {
    {   /* 00515a4e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00515a4f CALL 0x48daa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x515a54u);
        recomp_call(c, 0x48daa0u);
    }
    c->eip = 0x515a4fu; recomp_jump(c, 0x515a54u); return;
}
__attribute__((noinline)) void fn_00515a54(X86 *RECOMP_CTX c) {
    {   /* 00515a54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00515a55 MOV ECX,EDI */
    {   /* 00515a57 CALL 0x5158f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x515a5cu);
        recomp_call(c, 0x5158f0u);
    }
    c->eip = 0x515a57u; recomp_jump(c, 0x515a5cu); return;
}
__attribute__((noinline)) void fn_00515a5c(X86 *RECOMP_CTX c) {
    {   /* 00515a5c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00515a5d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00515a5e RET */
}
__attribute__((noinline)) void fn_00515a5f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadbc78u);  /* 00515a5f MOV ECX,dword ptr [0xadbc78] */
    {   /* 00515a65 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00515a66 CALL 0x516980 */
        c->r[4] -= 4; wr32(c->r[4], 0x515a6bu);
        recomp_call(c, 0x516980u);
    }
    c->eip = 0x515a66u; recomp_jump(c, 0x515a6bu); return;
}
__attribute__((noinline)) void fn_00515a6b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00515a6b MOV EDI,EAX */
    {   /* 00515a6d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x515a6fu; recomp_jump(c, 0x515aa9u); return; }  /* 00515a6f JE 0x515aa9 */
    c->eip = 0x515a6fu; recomp_jump(c, 0x515a71u); return;
}
__attribute__((noinline)) void fn_00515a71(X86 *RECOMP_CTX c) {
    {   /* 00515a71 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00515a72 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00515a73 MOV ECX,EDI */
    {   /* 00515a75 CALL 0x48daa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x515a7au);
        recomp_call(c, 0x48daa0u);
    }
    c->eip = 0x515a75u; recomp_jump(c, 0x515a7au); return;
}
__attribute__((noinline)) void fn_00515a7a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00515a7a MOV EBX,EAX */
    {   /* 00515a7c CMP EBX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x515a7fu; recomp_jump(c, 0x515aa8u); return; }  /* 00515a7f JE 0x515aa8 */
    c->eip = 0x515a7fu; recomp_jump(c, 0x515a81u); return;
}
__attribute__((noinline)) void fn_00515a81(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x1u);  /* 00515a81 LEA ECX,dword ptr [EBX + 0x1] */
    {   /* 00515a84 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00515a85 MOV ECX,EDI */
    {   /* 00515a87 CALL 0x48dae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x515a8cu);
        recomp_call(c, 0x48dae0u);
    }
    c->eip = 0x515a87u; recomp_jump(c, 0x515a8cu); return;
}
__attribute__((noinline)) void fn_00515a8c(X86 *RECOMP_CTX c) {
    {   /* 00515a8c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x515a8eu; recomp_jump(c, 0x515a96u); return; }  /* 00515a8e JE 0x515a96 */
    c->eip = 0x515a8eu; recomp_jump(c, 0x515a90u); return;
}
__attribute__((noinline)) void fn_00515a90(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 00515a90 MOV EDX,dword ptr [ESI + 0x44] */
    wr32((c->r[0] + 0x44u), (uint32_t)(c->r[2]));  /* 00515a93 MOV dword ptr [EAX + 0x44],EDX */
    c->eip = 0x515a93u; recomp_jump(c, 0x515a96u); return;
}
__attribute__((noinline)) void fn_00515a96(X86 *RECOMP_CTX c) {
    {   /* 00515a96 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00515a97 MOV ECX,EDI */
    {   /* 00515a99 CALL 0x5255e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x515a9eu);
        recomp_call(c, 0x5255e0u);
    }
    c->eip = 0x515a99u; recomp_jump(c, 0x515a9eu); return;
}
__attribute__((noinline)) void fn_00515a9e(X86 *RECOMP_CTX c) {
    {   /* 00515a9e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = c->r[7];  /* 00515a9f MOV ECX,EDI */
    {   /* 00515aa1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00515aa2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x515aa3u; recomp_jump(c, 0x48da00u); return;  /* 00515aa3 JMP 0x48da00 */
}
__attribute__((noinline)) void fn_00515aa8(X86 *RECOMP_CTX c) {
    {   /* 00515aa8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x515aa8u; recomp_jump(c, 0x515aa9u); return;
}
__attribute__((noinline)) void fn_00515aa9(X86 *RECOMP_CTX c) {
    {   /* 00515aa9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x515aa9u; recomp_jump(c, 0x515aaau); return;
}
__attribute__((noinline)) void fn_00515aaa(X86 *RECOMP_CTX c) {
    {   /* 00515aaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00515aab RET */
}
__attribute__((noinline)) void fn_00515ab0(X86 *RECOMP_CTX c) {
    {   /* 00515ab0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00515ab1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00515ab2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00515ab3 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00515ab5 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 00515ab8 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 00515aba SHR EAX,0x5 */
    {   /* 00515abd TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 00515abf MOV dword ptr [ESP + 0x8],ESI */
    if (!c->eflags_zf) { c->eip = 0x515ac3u; recomp_jump(c, 0x515b6eu); return; }  /* 00515ac3 JNE 0x515b6e */
    c->eip = 0x515ac3u; recomp_jump(c, 0x515ac9u); return;
}
__attribute__((noinline)) void fn_00515ac9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00515ac9 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00515acd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 00515ace MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 00515ad2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00515ad3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x30u);  /* 00515ad4 LEA ECX,dword ptr [EDI + 0x30] */
    {   /* 00515ad7 CALL 0x55e720 */
        c->r[4] -= 4; wr32(c->r[4], 0x515adcu);
        recomp_call(c, 0x55e720u);
    }
    c->eip = 0x515ad7u; recomp_jump(c, 0x515adcu); return;
}
__attribute__((noinline)) void fn_00515adc(X86 *RECOMP_CTX c) {
    {   /* 00515adc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x515adeu; recomp_jump(c, 0x515b65u); return; }  /* 00515ade JE 0x515b65 */
    c->eip = 0x515adeu; recomp_jump(c, 0x515ae4u); return;
}
__attribute__((noinline)) void fn_00515ae4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x38u))) & 0xffu);  /* 00515ae4 MOV AL,byte ptr [EDI + 0x38] */
    {   /* 00515ae7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x515ae9u; recomp_jump(c, 0x515af6u); return; }  /* 00515ae9 JS 0x515af6 */
    c->eip = 0x515ae9u; recomp_jump(c, 0x515aebu); return;
}
bool unit_00515a20(X86* c, uint32_t va) {
    switch (va) {
    case 0x515a20: fn_00515a20(c); return true;
    case 0x515a28: fn_00515a28(c); return true;
    case 0x515a30: fn_00515a30(c); return true;
    case 0x515a3f: fn_00515a3f(c); return true;
    case 0x515a47: fn_00515a47(c); return true;
    case 0x515a4e: fn_00515a4e(c); return true;
    case 0x515a54: fn_00515a54(c); return true;
    case 0x515a5c: fn_00515a5c(c); return true;
    case 0x515a5f: fn_00515a5f(c); return true;
    case 0x515a6b: fn_00515a6b(c); return true;
    case 0x515a71: fn_00515a71(c); return true;
    case 0x515a7a: fn_00515a7a(c); return true;
    case 0x515a81: fn_00515a81(c); return true;
    case 0x515a8c: fn_00515a8c(c); return true;
    case 0x515a90: fn_00515a90(c); return true;
    case 0x515a96: fn_00515a96(c); return true;
    case 0x515a9e: fn_00515a9e(c); return true;
    case 0x515aa8: fn_00515aa8(c); return true;
    case 0x515aa9: fn_00515aa9(c); return true;
    case 0x515aaa: fn_00515aaa(c); return true;
    case 0x515ab0: fn_00515ab0(c); return true;
    case 0x515ac9: fn_00515ac9(c); return true;
    case 0x515adc: fn_00515adc(c); return true;
    case 0x515ae4: fn_00515ae4(c); return true;
    default: return false;
    }
}
