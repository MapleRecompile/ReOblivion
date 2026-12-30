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
__attribute__((noinline)) void fn_006a0008(X86 *RECOMP_CTX c) {
    {   /* 006a0008 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0009 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a000a CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a000fu);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x6a000au; recomp_jump(c, 0x6a000fu); return;
}
__attribute__((noinline)) void fn_006a000f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006a000f MOV EDI,EAX */
    {   /* 006a0011 ADD ESP,0x8 */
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
    {   /* 006a0014 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a0016u; recomp_jump(c, 0x6a00d5u); return; }  /* 006a0016 JE 0x6a00d5 */
    c->eip = 0x6a0016u; recomp_jump(c, 0x6a001cu); return;
}
__attribute__((noinline)) void fn_006a001c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 006a001c MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 006a0022 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 006a0025 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0026 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 006a0027 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 006a002b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a002c MOV ECX,EDI */
    {   /* 006a002e CALL 0x5246f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0033u);
        recomp_call(c, 0x5246f0u);
    }
    c->eip = 0x6a002eu; recomp_jump(c, 0x6a0033u); return;
}
__attribute__((noinline)) void fn_006a0033(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 006a0033 MOV EBP,EAX */
    {   /* 006a0035 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a0037u; recomp_jump(c, 0x6a00d5u); return; }  /* 006a0037 JE 0x6a00d5 */
    c->eip = 0x6a0037u; recomp_jump(c, 0x6a003du); return;
}
__attribute__((noinline)) void fn_006a003d(X86 *RECOMP_CTX c) {
    {   /* 006a003d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a003e MOV ECX,EDI */
    {   /* 006a0040 CALL 0x524560 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0045u);
        recomp_call(c, 0x524560u);
    }
    c->eip = 0x6a0040u; recomp_jump(c, 0x6a0045u); return;
}
__attribute__((noinline)) void fn_006a0045(X86 *RECOMP_CTX c) {
    {   /* 006a0045 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 006a0047 MOV EBX,EAX */
    {   /* 006a0049 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a004eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a0049u; recomp_jump(c, 0x6a004eu); return;
}
__attribute__((noinline)) void fn_006a004e(X86 *RECOMP_CTX c) {
    {   /* 006a004e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006a0051 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006a0055 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006a0057 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6a005fu; recomp_jump(c, 0x6a0075u); return; }  /* 006a005f JE 0x6a0075 */
    c->eip = 0x6a005fu; recomp_jump(c, 0x6a0061u); return;
}
__attribute__((noinline)) void fn_006a0061(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 006a0061 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 006a0064 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0066 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0067 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0068 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0069 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a006a MOV ECX,EAX */
    {   /* 006a006c CALL 0x69fa20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0071u);
        recomp_call(c, 0x69fa20u);
    }
    c->eip = 0x6a006cu; recomp_jump(c, 0x6a0071u); return;
}
__attribute__((noinline)) void fn_006a0071(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006a0071 MOV EDI,EAX */
    c->eip = 0x6a0073u; recomp_jump(c, 0x6a0077u); return;  /* 006a0073 JMP 0x6a0077 */
}
__attribute__((noinline)) void fn_006a0075(X86 *RECOMP_CTX c) {
    {   /* 006a0075 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a0075u; recomp_jump(c, 0x6a0077u); return;
}
__attribute__((noinline)) void fn_006a0077(X86 *RECOMP_CTX c) {
    {   /* 006a0077 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 006a0078 LEA ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 006a007b MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 006a0083 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0088u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x6a0083u; recomp_jump(c, 0x6a0088u); return;
}
__attribute__((noinline)) void fn_006a0088(X86 *RECOMP_CTX c) {
    {   /* 006a0088 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a008au; recomp_jump(c, 0x6a00d5u); return; }  /* 006a008a JE 0x6a00d5 */
    c->eip = 0x6a008au; recomp_jump(c, 0x6a008cu); return;
}
__attribute__((noinline)) void fn_006a008c(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x18u));  /* 006a008c MOV EBP,dword ptr [EDI + 0x18] */
    {   /* 006a008f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a0091u; recomp_jump(c, 0x6a00d5u); return; }  /* 006a0091 JE 0x6a00d5 */
    c->eip = 0x6a0091u; recomp_jump(c, 0x6a0093u); return;
}
__attribute__((noinline)) void fn_006a0093(X86 *RECOMP_CTX c) {
    {   /* 006a0093 TEST byte ptr [EBP + 0x25],0x1 */
        uint32_t r_ = (rd8((c->r[5] + 0x25u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a0097u; recomp_jump(c, 0x6a00c2u); return; }  /* 006a0097 JE 0x6a00c2 */
    c->eip = 0x6a0097u; recomp_jump(c, 0x6a0099u); return;
}
__attribute__((noinline)) void fn_006a0099(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006a0099 MOV ECX,EBP */
    {   /* 006a009b CALL 0x5255d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a00a0u);
        recomp_call(c, 0x5255d0u);
    }
    c->eip = 0x6a009bu; recomp_jump(c, 0x6a00a0u); return;
}
__attribute__((noinline)) void fn_006a00a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 006a00a0 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 006a00a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 006a00a4 MOV ECX,EBP */
    {   /* 006a00a6 CALL 0x526350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a00abu);
        recomp_call(c, 0x526350u);
    }
    c->eip = 0x6a00a6u; recomp_jump(c, 0x6a00abu); return;
}
__attribute__((noinline)) void fn_006a00ab(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a00ab MOV AL,0x1 */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006a00ad MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a00b1 MOV dword ptr FS:[0x0],ECX */
    {   /* 006a00b8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a00b9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a00ba POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a00bb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a00bc ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006a00bf RET 0x8 */
}
__attribute__((noinline)) void fn_006a00c2(X86 *RECOMP_CTX c) {
    {   /* 006a00c2 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a00c4u; recomp_jump(c, 0x6a00d5u); return; }  /* 006a00c4 JE 0x6a00d5 */
    c->eip = 0x6a00c4u; recomp_jump(c, 0x6a00c6u); return;
}
__attribute__((noinline)) void fn_006a00c6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x8u))) & 0xffu);  /* 006a00c6 MOV AL,byte ptr [EDI + 0x8] */
    {   /* 006a00c9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a00cbu; recomp_jump(c, 0x6a00d5u); return; }  /* 006a00cb JE 0x6a00d5 */
    c->eip = 0x6a00cbu; recomp_jump(c, 0x6a00cdu); return;
}
__attribute__((noinline)) void fn_006a00cd(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x30u));  /* 006a00cd MOV EBP,dword ptr [EBP + 0x30] */
    {   /* 006a00d0 ADD EBP,0x8 */
        uint32_t a_ = c->r[5], b_ = 0x8u;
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
    c->eip = 0x6a00d3u; recomp_jump(c, 0x6a00e1u); return;  /* 006a00d3 JMP 0x6a00e1 */
}
__attribute__((noinline)) void fn_006a00d5(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(0xad51d4u);  /* 006a00d5 MOV EBP,dword ptr [0xad51d4] */
    {   /* 006a00db ADD EBP,0x5e4 */
        uint32_t a_ = c->r[5], b_ = 0x5e4u;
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
    c->eip = 0x6a00dbu; recomp_jump(c, 0x6a00e1u); return;
}
__attribute__((noinline)) void fn_006a00e1(X86 *RECOMP_CTX c) {
    {   /* 006a00e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a00e2 MOV ECX,ESI */
    {   /* 006a00e4 CALL 0x69fc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a00e9u);
        recomp_call(c, 0x69fc20u);
    }
    c->eip = 0x6a00e4u; recomp_jump(c, 0x6a00e9u); return;
}
__attribute__((noinline)) void fn_006a00e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006a00e9 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = (c->r[6] + 0x4u);  /* 006a00ed LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a00f0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 006a00f1 MOV dword ptr [ESI],EAX */
    {   /* 006a00f3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a00f4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a00f5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a00f7 MOV dword ptr FS:[0x0],ECX */
    {   /* 006a00fe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a00ff ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006a0102 RET 0x8 */
}
__attribute__((noinline)) void fn_006a0110(X86 *RECOMP_CTX c) {
    {   /* 006a0110 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xae6888u);  /* 006a0111 MOV ESI,dword ptr [0xae6888] */
    {   /* 006a0117 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a0119u; recomp_jump(c, 0x6a013eu); return; }  /* 006a0119 JE 0x6a013e */
    c->eip = 0x6a0119u; recomp_jump(c, 0x6a011bu); return;
}
__attribute__((noinline)) void fn_006a011b(X86 *RECOMP_CTX c) {
    {   /* 006a011b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a011d MOV ECX,ESI */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 006a011f MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 006a0126 CALL 0x69fe60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a012bu);
        recomp_call(c, 0x69fe60u);
    }
    c->eip = 0x6a0126u; recomp_jump(c, 0x6a012bu); return;
}
__attribute__((noinline)) void fn_006a012b(X86 *RECOMP_CTX c) {
    {   /* 006a012b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a012c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0131u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a012cu; recomp_jump(c, 0x6a0131u); return;
}
__attribute__((noinline)) void fn_006a0131(X86 *RECOMP_CTX c) {
    {   /* 006a0131 ADD ESP,0x4 */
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
    wr32(0xae6888u, (uint32_t)(0x0u));  /* 006a0134 MOV dword ptr [0xae6888],0x0 */
    c->eip = 0x6a0134u; recomp_jump(c, 0x6a013eu); return;
}
__attribute__((noinline)) void fn_006a013e(X86 *RECOMP_CTX c) {
    {   /* 006a013e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a013f RET */
}
__attribute__((noinline)) void fn_006a0140(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xfcu));  /* 006a0140 MOV EAX,dword ptr [ECX + 0xfc] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a0146 RET */
}
__attribute__((noinline)) void fn_006a0150(X86 *RECOMP_CTX c) {
    {   /* 006a0150 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0152 PUSH 0x986b7b */
        uint32_t v_ = 0x986b7bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006a0157 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006a015d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006a015e MOV dword ptr FS:[0x0],ESP */
    {   /* 006a0165 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae68e8u)) & 0xffu);  /* 006a0166 MOV AL,byte ptr [0xae68e8] */
    {   /* 006a016b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a016d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006a016e MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x6a0170u; recomp_jump(c, 0x6a0221u); return; }  /* 006a0170 JE 0x6a0221 */
    c->eip = 0x6a0170u; recomp_jump(c, 0x6a0176u); return;
}
__attribute__((noinline)) void fn_006a0176(X86 *RECOMP_CTX c) {
    {   /* 006a0176 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0177 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0178 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a017a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a017fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a017au; recomp_jump(c, 0x6a017fu); return;
}
__attribute__((noinline)) void fn_006a017f(X86 *RECOMP_CTX c) {
    {   /* 006a017f ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 006a0182 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 006a0186 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006a0188 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6a0190u; recomp_jump(c, 0x6a01a4u); return; }  /* 006a0190 JE 0x6a01a4 */
    c->eip = 0x6a0190u; recomp_jump(c, 0x6a0192u); return;
}
__attribute__((noinline)) void fn_006a0192(X86 *RECOMP_CTX c) {
    {   /* 006a0192 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0194 PUSH 0x9ec2d4 */
        uint32_t v_ = 0x9ec2d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a0199 MOV ECX,EAX */
    {   /* 006a019b CALL 0x6a0610 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a01a0u);
        recomp_call(c, 0x6a0610u);
    }
    c->eip = 0x6a019bu; recomp_jump(c, 0x6a01a0u); return;
}
__attribute__((noinline)) void fn_006a01a0(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006a01a0 MOV EDI,EAX */
    c->eip = 0x6a01a2u; recomp_jump(c, 0x6a01a6u); return;  /* 006a01a2 JMP 0x6a01a6 */
}
__attribute__((noinline)) void fn_006a01a4(X86 *RECOMP_CTX c) {
    {   /* 006a01a4 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a01a4u; recomp_jump(c, 0x6a01a6u); return;
}
__attribute__((noinline)) void fn_006a01a6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 006a01a6 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 006a01a9 CMP ESI,EDI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006a01ab MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6a01b3u; recomp_jump(c, 0x6a01e4u); return; }  /* 006a01b3 JE 0x6a01e4 */
    c->eip = 0x6a01b3u; recomp_jump(c, 0x6a01b5u); return;
}
__attribute__((noinline)) void fn_006a01b5(X86 *RECOMP_CTX c) {
    {   /* 006a01b5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a01b7u; recomp_jump(c, 0x6a01d3u); return; }  /* 006a01b7 JE 0x6a01d3 */
    c->eip = 0x6a01b7u; recomp_jump(c, 0x6a01b9u); return;
}
__attribute__((noinline)) void fn_006a01b9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006a01b9 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a01bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a01bd CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a01c3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a01bdu; recomp_jump(c, 0x6a01c3u); return;
}
__attribute__((noinline)) void fn_006a01c3(X86 *RECOMP_CTX c) {
    {   /* 006a01c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a01c5u; recomp_jump(c, 0x6a01d3u); return; }  /* 006a01c5 JNE 0x6a01d3 */
    c->eip = 0x6a01c5u; recomp_jump(c, 0x6a01c7u); return;
}
__attribute__((noinline)) void fn_006a01c7(X86 *RECOMP_CTX c) {
    {   /* 006a01c7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a01c9u; recomp_jump(c, 0x6a01d3u); return; }  /* 006a01c9 JE 0x6a01d3 */
    c->eip = 0x6a01c9u; recomp_jump(c, 0x6a01cbu); return;
}
__attribute__((noinline)) void fn_006a01cb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a01cb MOV EDX,dword ptr [ESI] */
    {   /* 006a01cd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a01cf MOV ECX,ESI */
    {   /* 006a01d1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a01d3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a01d1u; recomp_jump(c, 0x6a01d3u); return;
}
__attribute__((noinline)) void fn_006a01d3(X86 *RECOMP_CTX c) {
    {   /* 006a01d3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[7]));  /* 006a01d5 MOV dword ptr [EBX + 0x4],EDI */
    if (c->eflags_zf) { c->eip = 0x6a01d8u; recomp_jump(c, 0x6a01e4u); return; }  /* 006a01d8 JE 0x6a01e4 */
    c->eip = 0x6a01d8u; recomp_jump(c, 0x6a01dau); return;
}
__attribute__((noinline)) void fn_006a01da(X86 *RECOMP_CTX c) {
    {   /* 006a01da ADD EDI,0x4 */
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
    {   /* 006a01dd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a01de CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6a01e4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a01deu; recomp_jump(c, 0x6a01e4u); return;
}
__attribute__((noinline)) void fn_006a01e4(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x8u);  /* 006a01e4 LEA ESI,dword ptr [EBX + 0x8] */
    c->r[7] = 0x3cu;  /* 006a01e7 MOV EDI,0x3c */
    c->r[4] = c->r[4];  /* 006a01ec LEA ESP,dword ptr [ESP] */
    c->eip = 0x6a01ecu; recomp_jump(c, 0x6a01f0u); return;
}
__attribute__((noinline)) void fn_006a01f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006a01f0 MOV EAX,dword ptr [ESI] */
    {   /* 006a01f2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a01f4u; recomp_jump(c, 0x6a01ffu); return; }  /* 006a01f4 JE 0x6a01ff */
    c->eip = 0x6a01f4u; recomp_jump(c, 0x6a01f6u); return;
}
__attribute__((noinline)) void fn_006a01f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 006a01f6 MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 006a01f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a01fa CALL 0x6a06a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a01ffu);
        recomp_call(c, 0x6a06a0u);
    }
    c->eip = 0x6a01fau; recomp_jump(c, 0x6a01ffu); return;
}
__attribute__((noinline)) void fn_006a01ff(X86 *RECOMP_CTX c) {
    {   /* 006a01ff ADD ESI,0x4 */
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
    {   /* 006a0202 DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6a0203u; recomp_jump(c, 0x6a01f0u); return; }  /* 006a0203 JNE 0x6a01f0 */
    c->eip = 0x6a0203u; recomp_jump(c, 0x6a0205u); return;
}
__attribute__((noinline)) void fn_006a0205(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 006a0205 MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 006a0208 PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a020a CALL 0x6a02e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a020fu);
        recomp_call(c, 0x6a02e0u);
    }
    c->eip = 0x6a020au; recomp_jump(c, 0x6a020fu); return;
}
__attribute__((noinline)) void fn_006a020f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 006a020f MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 006a0212 CALL 0x6a0420 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0217u);
        recomp_call(c, 0x6a0420u);
    }
    c->eip = 0x6a0212u; recomp_jump(c, 0x6a0217u); return;
}
__attribute__((noinline)) void fn_006a0217(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 006a0217 MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 006a021a CALL 0x6a0950 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a021fu);
        recomp_call(c, 0x6a0950u);
    }
    c->eip = 0x6a021au; recomp_jump(c, 0x6a021fu); return;
}
__attribute__((noinline)) void fn_006a021f(X86 *RECOMP_CTX c) {
    {   /* 006a021f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a0220 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6a0220u; recomp_jump(c, 0x6a0221u); return;
}
__attribute__((noinline)) void fn_006a0221(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006a0221 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006a0225 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a0226 MOV dword ptr FS:[0x0],ECX */
    {   /* 006a022d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a0230 RET */
}
__attribute__((noinline)) void fn_006a0240(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006a0240 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32(c->r[0]);  /* 006a0244 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006a0246 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[2]);  /* 006a024a MOV EAX,dword ptr [EDX] */
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 006a024c MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 006a024f SUB EAX,dword ptr [ECX + 0x24] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[1] + 0x24u));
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a0252 RET */
}
__attribute__((noinline)) void fn_006a0270(X86 *RECOMP_CTX c) {
    {   /* 006a0270 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a0275 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a0276 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa354c8u));  /* 006a0278 MOV dword ptr [ESI],0xa354c8 */
    if (c->eflags_zf) { c->eip = 0x6a027eu; recomp_jump(c, 0x6a0289u); return; }  /* 006a027e JE 0x6a0289 */
    c->eip = 0x6a027eu; recomp_jump(c, 0x6a0280u); return;
}
__attribute__((noinline)) void fn_006a0280(X86 *RECOMP_CTX c) {
    {   /* 006a0280 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0281 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0286u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a0281u; recomp_jump(c, 0x6a0286u); return;
}
__attribute__((noinline)) void fn_006a0286(X86 *RECOMP_CTX c) {
    {   /* 006a0286 ADD ESP,0x4 */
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
    c->eip = 0x6a0286u; recomp_jump(c, 0x6a0289u); return;
}
__attribute__((noinline)) void fn_006a0289(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006a0289 MOV EAX,ESI */
    {   /* 006a028b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a028c RET 0x4 */
}
__attribute__((noinline)) void fn_006a0290(X86 *RECOMP_CTX c) {
    {   /* 006a0290 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0292 PUSH 0x986b98 */
        uint32_t v_ = 0x986b98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006a0297 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006a029d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006a029e MOV dword ptr FS:[0x0],ESP */
    {   /* 006a02a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a02a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a02a7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 006a02a9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa354d8u));  /* 006a02ad MOV dword ptr [ESI],0xa354d8 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 006a02b3 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 006a02bb CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a02c0u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x6a02bbu; recomp_jump(c, 0x6a02c0u); return;
}
__attribute__((noinline)) void fn_006a02c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006a02c0 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa354c8u));  /* 006a02c4 MOV dword ptr [ESI],0xa354c8 */
    {   /* 006a02ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a02cb MOV dword ptr FS:[0x0],ECX */
    {   /* 006a02d2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a02d5 RET */
}
__attribute__((noinline)) void fn_006a02e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 006a02e0 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 006a02e3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a02e4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006a02e5 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006a02e9 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a02eb DIV EDI */
        div32(c, (uint32_t)(c->r[7]), 0x6a02ebu);
        if (reob_fault) return;
    }
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 006a02ed MOV ESI,dword ptr [ECX + 0x14] */
    {   /* 006a02f0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x24u), (uint32_t)(c->r[0]));  /* 006a02f2 MOV dword ptr [ECX + 0x24],EAX */
    if (c->eflags_zf) { c->eip = 0x6a02f5u; recomp_jump(c, 0x6a0306u); return; }  /* 006a02f5 JE 0x6a0306 */
    c->eip = 0x6a02f5u; recomp_jump(c, 0x6a02f7u); return;
}
__attribute__((noinline)) void fn_006a02f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 006a02f7 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 006a02fa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a02fb CALL 0x6a02e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0300u);
        recomp_call(c, 0x6a02e0u);
    }
    c->eip = 0x6a02fbu; recomp_jump(c, 0x6a0300u); return;
}
__attribute__((noinline)) void fn_006a0300(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 006a0300 MOV ESI,dword ptr [ESI] */
    {   /* 006a0302 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a0304u; recomp_jump(c, 0x6a02f7u); return; }  /* 006a0304 JNE 0x6a02f7 */
    c->eip = 0x6a0304u; recomp_jump(c, 0x6a0306u); return;
}
__attribute__((noinline)) void fn_006a0306(X86 *RECOMP_CTX c) {
    {   /* 006a0306 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a0307 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a0308 RET 0x4 */
}
__attribute__((noinline)) void fn_006a0310(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 006a0310 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 006a0313 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0314 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0315 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0316 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a0318 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a031a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 006a031b MOV EDI,dword ptr [ECX + 0x14] */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a031eu; recomp_jump(c, 0x6a0364u); return; }  /* 006a031e JBE 0x6a0364 */
    c->eip = 0x6a031eu; recomp_jump(c, 0x6a0320u); return;
}
__attribute__((noinline)) void fn_006a0320(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 006a0320 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 006a0323 MOV ESI,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006a0327 MOV ECX,dword ptr [ECX + 0x8] */
    c->r[3] = c->r[3];  /* 006a032a LEA EBX,dword ptr [EBX] */
    c->eip = 0x6a032au; recomp_jump(c, 0x6a0330u); return;
}
__attribute__((noinline)) void fn_006a0330(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 006a0330 MOV BL,byte ptr [ECX] */
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 006a0332 MOV DL,BL */
    {   /* 006a0334 CMP BL,byte ptr [ESI] */
        uint32_t a_ = (uint8_t)c->r[3], b_ = rd8(c->r[6]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a0336u; recomp_jump(c, 0x6a0354u); return; }  /* 006a0336 JNE 0x6a0354 */
    c->eip = 0x6a0336u; recomp_jump(c, 0x6a0338u); return;
}
__attribute__((noinline)) void fn_006a0338(X86 *RECOMP_CTX c) {
    {   /* 006a0338 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a033au; recomp_jump(c, 0x6a0350u); return; }  /* 006a033a JE 0x6a0350 */
    c->eip = 0x6a033au; recomp_jump(c, 0x6a033cu); return;
}
__attribute__((noinline)) void fn_006a033c(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[1] + 0x1u))) & 0xffu);  /* 006a033c MOV BL,byte ptr [ECX + 0x1] */
    c->r[2] = (c->r[2] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 006a033f MOV DL,BL */
    {   /* 006a0341 CMP BL,byte ptr [ESI + 0x1] */
        uint32_t a_ = (uint8_t)c->r[3], b_ = rd8((c->r[6] + 0x1u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a0344u; recomp_jump(c, 0x6a0354u); return; }  /* 006a0344 JNE 0x6a0354 */
    c->eip = 0x6a0344u; recomp_jump(c, 0x6a0346u); return;
}
__attribute__((noinline)) void fn_006a0346(X86 *RECOMP_CTX c) {
    {   /* 006a0346 ADD ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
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
    {   /* 006a0349 ADD ESI,0x2 */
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
    {   /* 006a034c TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a034eu; recomp_jump(c, 0x6a0330u); return; }  /* 006a034e JNE 0x6a0330 */
    c->eip = 0x6a034eu; recomp_jump(c, 0x6a0350u); return;
}
__attribute__((noinline)) void fn_006a0350(X86 *RECOMP_CTX c) {
    {   /* 006a0350 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a0352u; recomp_jump(c, 0x6a0359u); return;  /* 006a0352 JMP 0x6a0359 */
}
__attribute__((noinline)) void fn_006a0354(X86 *RECOMP_CTX c) {
    {   /* 006a0354 SBB ECX,ECX */
        uint32_t a_ = c->r[1], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a0356 SBB ECX,-0x1 */
        uint32_t a_ = c->r[1], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a0356u; recomp_jump(c, 0x6a0359u); return;
}
__attribute__((noinline)) void fn_006a0359(X86 *RECOMP_CTX c) {
    {   /* 006a0359 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a035bu; recomp_jump(c, 0x6a036eu); return; }  /* 006a035b JE 0x6a036e */
    c->eip = 0x6a035bu; recomp_jump(c, 0x6a035du); return;
}
__attribute__((noinline)) void fn_006a035d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 006a035d MOV EDI,dword ptr [EDI] */
    {   /* 006a035f INC EBP */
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
    {   /* 006a0360 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6a0362u; recomp_jump(c, 0x6a0320u); return; }  /* 006a0362 JB 0x6a0320 */
    c->eip = 0x6a0362u; recomp_jump(c, 0x6a0364u); return;
}
__attribute__((noinline)) void fn_006a0364(X86 *RECOMP_CTX c) {
    {   /* 006a0364 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a0365 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a0366 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a0367 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a036a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a036b RET 0x4 */
}
__attribute__((noinline)) void fn_006a036e(X86 *RECOMP_CTX c) {
    {   /* 006a036e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a036f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006a0370 MOV EAX,EBP */
    {   /* 006a0372 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a0373 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a0374 RET 0x4 */
}
__attribute__((noinline)) void fn_006a0380(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 006a0380 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006a0386 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0388 PUSH 0x986bb8 */
        uint32_t v_ = 0x986bb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a038d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006a038e MOV dword ptr FS:[0x0],ESP */
    {   /* 006a0395 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 006a0396 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 006a039a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a039c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006a039d MOV EDI,ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 006a039f MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x6a03a3u; recomp_jump(c, 0x6a03afu); return; }  /* 006a03a3 JE 0x6a03af */
    c->eip = 0x6a03a3u; recomp_jump(c, 0x6a03a5u); return;
}
__attribute__((noinline)) void fn_006a03a5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006a03a5 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a03a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a03a9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6a03afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a03a9u; recomp_jump(c, 0x6a03afu); return;
}
__attribute__((noinline)) void fn_006a03af(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 006a03af LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 006a03b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x10u);  /* 006a03b4 LEA ECX,dword ptr [EDI + 0x10] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 006a03b7 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 006a03bf CALL 0x6cd4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a03c4u);
        recomp_call(c, 0x6cd4c0u);
    }
    c->eip = 0x6a03bfu; recomp_jump(c, 0x6a03c4u); return;
}
__attribute__((noinline)) void fn_006a03c4(X86 *RECOMP_CTX c) {
    {   /* 006a03c4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 006a03c6 MOV dword ptr [ESP + 0x10],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x6a03ceu; recomp_jump(c, 0x6a03e6u); return; }  /* 006a03ce JE 0x6a03e6 */
    c->eip = 0x6a03ceu; recomp_jump(c, 0x6a03d0u); return;
}
__attribute__((noinline)) void fn_006a03d0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 006a03d0 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 006a03d3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a03d4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a03dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a03d4u; recomp_jump(c, 0x6a03dau); return;
}
__attribute__((noinline)) void fn_006a03da(X86 *RECOMP_CTX c) {
    {   /* 006a03da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a03dcu; recomp_jump(c, 0x6a03e6u); return; }  /* 006a03dc JNE 0x6a03e6 */
    c->eip = 0x6a03dcu; recomp_jump(c, 0x6a03deu); return;
}
__attribute__((noinline)) void fn_006a03de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006a03de MOV EAX,dword ptr [ESI] */
    {   /* 006a03e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a03e2 MOV ECX,ESI */
    {   /* 006a03e4 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a03e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a03e4u; recomp_jump(c, 0x6a03e6u); return;
}
__attribute__((noinline)) void fn_006a03e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006a03e6 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006a03ea POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a03eb MOV dword ptr FS:[0x0],ECX */
    {   /* 006a03f2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a03f3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a03f6 RET 0x4 */
}
__attribute__((noinline)) void fn_006a0400(X86 *RECOMP_CTX c) {
    {   /* 006a0400 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a0401 MOV ESI,ECX */
    {   /* 006a0403 CALL 0x6a0290 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0408u);
        recomp_call(c, 0x6a0290u);
    }
    c->eip = 0x6a0403u; recomp_jump(c, 0x6a0408u); return;
}
__attribute__((noinline)) void fn_006a0408(X86 *RECOMP_CTX c) {
    {   /* 006a0408 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a040du; recomp_jump(c, 0x6a0418u); return; }  /* 006a040d JE 0x6a0418 */
    c->eip = 0x6a040du; recomp_jump(c, 0x6a040fu); return;
}
__attribute__((noinline)) void fn_006a040f(X86 *RECOMP_CTX c) {
    {   /* 006a040f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0410 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0415u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a0410u; recomp_jump(c, 0x6a0415u); return;
}
__attribute__((noinline)) void fn_006a0415(X86 *RECOMP_CTX c) {
    {   /* 006a0415 ADD ESP,0x4 */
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
    c->eip = 0x6a0415u; recomp_jump(c, 0x6a0418u); return;
}
__attribute__((noinline)) void fn_006a0418(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006a0418 MOV EAX,ESI */
    {   /* 006a041a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a041b RET 0x4 */
}
__attribute__((noinline)) void fn_006a0420(X86 *RECOMP_CTX c) {
    {   /* 006a0420 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0422 PUSH 0x986bf0 */
        uint32_t v_ = 0x986bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006a0427 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006a042d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006a042e MOV dword ptr FS:[0x0],ESP */
    {   /* 006a0435 SUB ESP,0x18 */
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
    {   /* 006a0438 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0439 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a043a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a043b MOV ESI,ECX */
    c->r[5] = rd32((c->r[6] + 0x1cu));  /* 006a043d MOV EBP,dword ptr [ESI + 0x1c] */
    {   /* 006a0440 CMP EBP,0x1 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 006a0443 MOV dword ptr [ESP + 0xc],ESI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a0447u; recomp_jump(c, 0x6a05dbu); return; }  /* 006a0447 JBE 0x6a05db */
    c->eip = 0x6a0447u; recomp_jump(c, 0x6a044du); return;
}
__attribute__((noinline)) void fn_006a044d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5] * 4u;  /* 006a044d LEA EAX,dword ptr [EBP*0x4] */
    {   /* 006a0454 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0455 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0456 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a045bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a0456u; recomp_jump(c, 0x6a045bu); return;
}
__attribute__((noinline)) void fn_006a045b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 006a045b MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 006a045d MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 006a0460 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a0462 ADD ESP,0x4 */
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
    {   /* 006a0465 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6a0467u; recomp_jump(c, 0x6a047eu); return; }  /* 006a0467 JE 0x6a047e */
    c->eip = 0x6a0467u; recomp_jump(c, 0x6a0469u); return;
}
__attribute__((noinline)) void fn_006a0469(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 006a0469 MOV ECX,EBX */
    c->eip = 0x6a046bu; recomp_jump(c, 0x6a0470u); return;  /* 006a046b JMP 0x6a0470 */
}
__attribute__((noinline)) void fn_006a0470(X86 *RECOMP_CTX c) {
L_006a0470: ;
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 006a0470 MOV EDX,dword ptr [EAX + 0x8] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006a0473 MOV dword ptr [ECX],EDX */
    c->r[0] = rd32(c->r[0]);  /* 006a0475 MOV EAX,dword ptr [EAX] */
    {   /* 006a0477 ADD ECX,0x4 */
        uint32_t a_ = c->r[1], b_ = 0x4u;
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
    {   /* 006a047a CMP EAX,EDI */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x006a0470u); }  /* 006a047c JNE 0x6a0470 */
    c->eip = 0x6a047cu; recomp_jump(c, 0x6a047eu); return;
}
__attribute__((noinline)) void fn_006a047e(X86 *RECOMP_CTX c) {
    {   /* 006a047e PUSH 0x6a0240 */
        uint32_t v_ = 0x6a0240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0483 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0485 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0486 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0487 CALL 0x963ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a048cu);
        recomp_call(c, 0x963ef0u);
    }
    c->eip = 0x6a0487u; recomp_jump(c, 0x6a048cu); return;
}
__attribute__((noinline)) void fn_006a048c(X86 *RECOMP_CTX c) {
    {   /* 006a048c ADD ESP,0x10 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 006a048f MOV dword ptr [ESP + 0x24],EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 006a0493 MOV dword ptr [ESP + 0x1c],EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 006a0497 MOV dword ptr [ESP + 0x20],EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xa354e8u));  /* 006a049b MOV dword ptr [ESP + 0x18],0xa354e8 */
    {   /* 006a04a3 CMP EBP,EDI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 006a04a5 MOV dword ptr [ESP + 0x30],EDI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a04a9u; recomp_jump(c, 0x6a04fcu); return; }  /* 006a04a9 JBE 0x6a04fc */
    c->eip = 0x6a04a9u; recomp_jump(c, 0x6a04abu); return;
}
__attribute__((noinline)) void fn_006a04ab(X86 *RECOMP_CTX c) {
    c->eip = 0x6a04abu; recomp_jump(c, 0x6a04b0u); return;  /* 006a04ab JMP 0x6a04b0 */
}
__attribute__((noinline)) void fn_006a04b0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + c->r[7] * 4u));  /* 006a04b0 MOV ESI,dword ptr [EBX + EDI*0x4] */
    {   /* 006a04b3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 006a04b5 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x6a04b9u; recomp_jump(c, 0x6a04c5u); return; }  /* 006a04b9 JE 0x6a04c5 */
    c->eip = 0x6a04b9u; recomp_jump(c, 0x6a04bbu); return;
}
__attribute__((noinline)) void fn_006a04bb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006a04bb LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a04be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a04bf CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6a04c5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a04bfu; recomp_jump(c, 0x6a04c5u); return;
}
__attribute__((noinline)) void fn_006a04c5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 006a04c5 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006a04c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 006a04ca LEA ECX,dword ptr [ESP + 0x1c] */
    wr8((c->r[4] + 0x34u), (uint8_t)(0x1u));  /* 006a04ce MOV byte ptr [ESP + 0x34],0x1 */
    {   /* 006a04d3 CALL 0x86a3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a04d8u);
        recomp_call(c, 0x86a3a0u);
    }
    c->eip = 0x6a04d3u; recomp_jump(c, 0x6a04d8u); return;
}
__attribute__((noinline)) void fn_006a04d8(X86 *RECOMP_CTX c) {
    {   /* 006a04d8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)(0x0u));  /* 006a04da MOV byte ptr [ESP + 0x30],0x0 */
    if (c->eflags_zf) { c->eip = 0x6a04dfu; recomp_jump(c, 0x6a04f7u); return; }  /* 006a04df JE 0x6a04f7 */
    c->eip = 0x6a04dfu; recomp_jump(c, 0x6a04e1u); return;
}
__attribute__((noinline)) void fn_006a04e1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 006a04e1 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 006a04e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a04e5 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a04ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a04e5u; recomp_jump(c, 0x6a04ebu); return;
}
__attribute__((noinline)) void fn_006a04eb(X86 *RECOMP_CTX c) {
    {   /* 006a04eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a04edu; recomp_jump(c, 0x6a04f7u); return; }  /* 006a04ed JNE 0x6a04f7 */
    c->eip = 0x6a04edu; recomp_jump(c, 0x6a04efu); return;
}
__attribute__((noinline)) void fn_006a04ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006a04ef MOV EAX,dword ptr [ESI] */
    {   /* 006a04f1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a04f3 MOV ECX,ESI */
    {   /* 006a04f5 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a04f7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a04f5u; recomp_jump(c, 0x6a04f7u); return;
}
__attribute__((noinline)) void fn_006a04f7(X86 *RECOMP_CTX c) {
    {   /* 006a04f7 INC EDI */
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
    {   /* 006a04f8 CMP EDI,EBP */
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
    if (c->eflags_cf) { c->eip = 0x6a04fau; recomp_jump(c, 0x6a04b0u); return; }  /* 006a04fa JB 0x6a04b0 */
    c->eip = 0x6a04fau; recomp_jump(c, 0x6a04fcu); return;
}
__attribute__((noinline)) void fn_006a04fc(X86 *RECOMP_CTX c) {
    {   /* 006a04fc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a04fd CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0502u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a04fdu; recomp_jump(c, 0x6a0502u); return;
}
__attribute__((noinline)) void fn_006a0502(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 006a0502 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[7] + 0x14u));  /* 006a0506 MOV ESI,dword ptr [EDI + 0x14] */
    {   /* 006a0509 ADD EDI,0x10 */
        uint32_t a_ = c->r[7], b_ = 0x10u;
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
    {   /* 006a050c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a050e ADD ESP,0x4 */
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
    {   /* 006a0511 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6a0513u; recomp_jump(c, 0x6a0525u); return; }  /* 006a0513 JE 0x6a0525 */
    c->eip = 0x6a0513u; recomp_jump(c, 0x6a0515u); return;
}
__attribute__((noinline)) void fn_006a0515(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006a0515 MOV EDX,dword ptr [EDI] */
    c->r[0] = c->r[6];  /* 006a0517 MOV EAX,ESI */
    c->r[6] = rd32(c->r[6]);  /* 006a0519 MOV ESI,dword ptr [ESI] */
    {   /* 006a051b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a051c MOV ECX,EDI */
    {   /* 006a051e CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6a0521u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a051eu; recomp_jump(c, 0x6a0521u); return;
}
__attribute__((noinline)) void fn_006a0521(X86 *RECOMP_CTX c) {
    {   /* 006a0521 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x6a0523u; recomp_jump(c, 0x6a0515u); return; }  /* 006a0523 JNE 0x6a0515 */
    c->eip = 0x6a0523u; recomp_jump(c, 0x6a0525u); return;
}
__attribute__((noinline)) void fn_006a0525(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 006a0525 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 006a0529 CMP ESI,EBX */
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
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[3]));  /* 006a052b MOV dword ptr [EDI + 0xc],EBX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 006a052e MOV dword ptr [EDI + 0x4],EBX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 006a0531 MOV dword ptr [EDI + 0x8],EBX */
    c->r[5] = c->r[6];  /* 006a0534 MOV EBP,ESI */
    if (c->eflags_zf) { c->eip = 0x6a0536u; recomp_jump(c, 0x6a0590u); return; }  /* 006a0536 JE 0x6a0590 */
    c->eip = 0x6a0536u; recomp_jump(c, 0x6a0538u); return;
}
__attribute__((noinline)) void fn_006a0538(X86 *RECOMP_CTX c) {
    c->eip = 0x6a0538u; recomp_jump(c, 0x6a0540u); return;  /* 006a0538 JMP 0x6a0540 */
}
__attribute__((noinline)) void fn_006a0540(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 006a0540 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 006a0543 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 006a0545 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x6a0549u; recomp_jump(c, 0x6a0555u); return; }  /* 006a0549 JE 0x6a0555 */
    c->eip = 0x6a0549u; recomp_jump(c, 0x6a054bu); return;
}
__attribute__((noinline)) void fn_006a054b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006a054b LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a054e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a054f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6a0555u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a054fu; recomp_jump(c, 0x6a0555u); return;
}
__attribute__((noinline)) void fn_006a0555(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 006a0555 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006a0559 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a055a MOV ECX,EDI */
    wr8((c->r[4] + 0x34u), (uint8_t)(0x2u));  /* 006a055c MOV byte ptr [ESP + 0x34],0x2 */
    {   /* 006a0561 CALL 0x86a3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0566u);
        recomp_call(c, 0x86a3a0u);
    }
    c->eip = 0x6a0561u; recomp_jump(c, 0x6a0566u); return;
}
__attribute__((noinline)) void fn_006a0566(X86 *RECOMP_CTX c) {
    {   /* 006a0566 CMP ESI,EBX */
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
    wr8((c->r[4] + 0x30u), (uint8_t)(0x0u));  /* 006a0568 MOV byte ptr [ESP + 0x30],0x0 */
    if (c->eflags_zf) { c->eip = 0x6a056du; recomp_jump(c, 0x6a0585u); return; }  /* 006a056d JE 0x6a0585 */
    c->eip = 0x6a056du; recomp_jump(c, 0x6a056fu); return;
}
__attribute__((noinline)) void fn_006a056f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 006a056f LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 006a0572 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0573 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a0579u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a0573u; recomp_jump(c, 0x6a0579u); return;
}
__attribute__((noinline)) void fn_006a0579(X86 *RECOMP_CTX c) {
    {   /* 006a0579 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a057bu; recomp_jump(c, 0x6a0585u); return; }  /* 006a057b JNE 0x6a0585 */
    c->eip = 0x6a057bu; recomp_jump(c, 0x6a057du); return;
}
__attribute__((noinline)) void fn_006a057d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006a057d MOV EAX,dword ptr [ESI] */
    {   /* 006a057f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a0581 MOV ECX,ESI */
    {   /* 006a0583 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a0585u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a0583u; recomp_jump(c, 0x6a0585u); return;
}
__attribute__((noinline)) void fn_006a0585(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[5]);  /* 006a0585 MOV EBP,dword ptr [EBP] */
    {   /* 006a0588 CMP EBP,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x6a058au; recomp_jump(c, 0x6a0540u); return; }  /* 006a058a JNE 0x6a0540 */
    c->eip = 0x6a058au; recomp_jump(c, 0x6a058cu); return;
}
__attribute__((noinline)) void fn_006a058c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 006a058c MOV ESI,dword ptr [ESP + 0x1c] */
    c->eip = 0x6a058cu; recomp_jump(c, 0x6a0590u); return;
}
__attribute__((noinline)) void fn_006a0590(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0xa354d8u));  /* 006a0590 MOV dword ptr [ESP + 0x18],0xa354d8 */
    {   /* 006a0598 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3u));  /* 006a059a MOV dword ptr [ESP + 0x30],0x3 */
    {   /* 006a05a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x6a05a3u; recomp_jump(c, 0x6a05b9u); return; }  /* 006a05a3 JE 0x6a05b9 */
    c->eip = 0x6a05a3u; recomp_jump(c, 0x6a05a5u); return;
}
__attribute__((noinline)) void fn_006a05a5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 006a05a5 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = c->r[6];  /* 006a05a9 MOV EAX,ESI */
    c->r[6] = rd32(c->r[6]);  /* 006a05ab MOV ESI,dword ptr [ESI] */
    {   /* 006a05ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 006a05ae LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 006a05b2 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6a05b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a05b2u; recomp_jump(c, 0x6a05b5u); return;
}
__attribute__((noinline)) void fn_006a05b5(X86 *RECOMP_CTX c) {
    {   /* 006a05b5 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x6a05b7u; recomp_jump(c, 0x6a05a5u); return; }  /* 006a05b7 JNE 0x6a05a5 */
    c->eip = 0x6a05b7u; recomp_jump(c, 0x6a05b9u); return;
}
__attribute__((noinline)) void fn_006a05b9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 006a05b9 MOV ESI,dword ptr [ESP + 0xc] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 006a05bd MOV dword ptr [ESP + 0x20],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 006a05c1 MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 006a05c5 MOV dword ptr [ESP + 0x1c],EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 006a05c9 MOV dword ptr [ESP + 0x2c],0xffffffff */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xa354c8u));  /* 006a05d1 MOV dword ptr [ESP + 0x14],0xa354c8 */
    c->eip = 0x6a05d9u; recomp_jump(c, 0x6a05ddu); return;  /* 006a05d9 JMP 0x6a05dd */
}
__attribute__((noinline)) void fn_006a05db(X86 *RECOMP_CTX c) {
    {   /* 006a05db XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a05dbu; recomp_jump(c, 0x6a05ddu); return;
}
__attribute__((noinline)) void fn_006a05dd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x14u));  /* 006a05dd MOV ESI,dword ptr [ESI + 0x14] */
    {   /* 006a05e0 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6a05e2u; recomp_jump(c, 0x6a05f2u); return; }  /* 006a05e2 JE 0x6a05f2 */
    c->eip = 0x6a05e2u; recomp_jump(c, 0x6a05e4u); return;
}
__attribute__((noinline)) void fn_006a05e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 006a05e4 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 006a05e7 CALL 0x6a0420 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a05ecu);
        recomp_call(c, 0x6a0420u);
    }
    c->eip = 0x6a05e7u; recomp_jump(c, 0x6a05ecu); return;
}
__attribute__((noinline)) void fn_006a05ec(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 006a05ec MOV ESI,dword ptr [ESI] */
    {   /* 006a05ee CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x6a05f0u; recomp_jump(c, 0x6a05e4u); return; }  /* 006a05f0 JNE 0x6a05e4 */
    c->eip = 0x6a05f0u; recomp_jump(c, 0x6a05f2u); return;
}
__attribute__((noinline)) void fn_006a05f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 006a05f2 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 006a05f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a05f7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a05f8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a05f9 MOV dword ptr FS:[0x0],ECX */
    {   /* 006a0600 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a0603 RET */
}
__attribute__((noinline)) void fn_006a0610(X86 *RECOMP_CTX c) {
    {   /* 006a0610 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0612 PUSH 0x986c1e */
        uint32_t v_ = 0x986c1eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006a0617 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006a061d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006a061e MOV dword ptr FS:[0x0],ESP */
    {   /* 006a0625 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0626 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0627 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a0628 MOV ESI,ECX */
    {   /* 006a062a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a062c PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 006a0631 MOV dword ptr [ESP + 0xc],ESI */
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 006a0635 MOV dword ptr [ESI],0x9fba10 */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 006a063b MOV dword ptr [ESI + 0x4],EDI */
    {   /* 006a063e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6a0644u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a063eu; recomp_jump(c, 0x6a0644u); return;
}
__attribute__((noinline)) void fn_006a0644(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x8u);  /* 006a0644 LEA ECX,dword ptr [ESI + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa354f8u));  /* 006a0647 MOV dword ptr [ESI],0xa354f8 */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 006a064d MOV dword ptr [ESP + 0x14],EDI */
    wr32(c->r[1], (uint32_t)(c->r[7]));  /* 006a0651 MOV dword ptr [ECX],EDI */
    wr16((c->r[1] + 0x4u), (uint16_t)((uint16_t)c->r[7]));  /* 006a0653 MOV word ptr [ECX + 0x4],DI */
    wr16((c->r[1] + 0x6u), (uint16_t)((uint16_t)c->r[7]));  /* 006a0657 MOV word ptr [ECX + 0x6],DI */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[7]));  /* 006a065b MOV dword ptr [ESI + 0x1c],EDI */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[7]));  /* 006a065e MOV dword ptr [ESI + 0x14],EDI */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[7]));  /* 006a0661 MOV dword ptr [ESI + 0x18],EDI */
    wr32((c->r[6] + 0x10u), (uint32_t)(0xa354e8u));  /* 006a0664 MOV dword ptr [ESI + 0x10],0xa354e8 */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006a066b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 006a066f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0670 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x2u));  /* 006a0671 MOV byte ptr [ESP + 0x1c],0x2 */
    {   /* 006a0676 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a067bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x6a0676u; recomp_jump(c, 0x6a067bu); return;
}
__attribute__((noinline)) void fn_006a067b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 006a067b MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 006a067f MOV dword ptr [ESI + 0x20],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006a0682 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[7]));  /* 006a0686 MOV dword ptr [ESI + 0x24],EDI */
    {   /* 006a0689 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 006a068a MOV EAX,ESI */
    {   /* 006a068c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a068d MOV dword ptr FS:[0x0],ECX */
    {   /* 006a0694 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006a0697 RET 0x8 */
}
__attribute__((noinline)) void fn_006a06a0(X86 *RECOMP_CTX c) {
    {   /* 006a06a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a06a2 PUSH 0x986c3b */
        uint32_t v_ = 0x986c3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006a06a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006a06ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006a06ae MOV dword ptr FS:[0x0],ESP */
    {   /* 006a06b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a06b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006a06b7 MOV EBX,ECX */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006a06b9 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[1] + 0x38u));  /* 006a06bd MOV EAX,dword ptr [ECX + 0x38] */
    {   /* 006a06c0 ADD dword ptr [EBX + 0x24],EAX */
        uint32_t ad_ = (c->r[3] + 0x24u);
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 006a06c3 MOV EAX,dword ptr [ECX + 0x30] */
    {   /* 006a06c6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a06c7 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a06c9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a06cbu; recomp_jump(c, 0x6a077fu); return; }  /* 006a06cb JBE 0x6a077f */
    c->eip = 0x6a06cbu; recomp_jump(c, 0x6a06d1u); return;
}
__attribute__((noinline)) void fn_006a06d1(X86 *RECOMP_CTX c) {
    {   /* 006a06d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a06d2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6a06d3u; recomp_jump(c, 0x6a06e0u); return;  /* 006a06d3 JMP 0x6a06e0 */
}
__attribute__((noinline)) void fn_006a06d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 006a06d5 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[4] = c->r[4];  /* 006a06d9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6a06d9u; recomp_jump(c, 0x6a06e0u); return;
}
__attribute__((noinline)) void fn_006a06e0(X86 *RECOMP_CTX c) {
    {   /* 006a06e0 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 006a06e2 MOV EAX,dword ptr [ECX + 0x28] */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a06e5u; recomp_jump(c, 0x6a06fdu); return; }  /* 006a06e5 JBE 0x6a06fd */
    c->eip = 0x6a06e5u; recomp_jump(c, 0x6a06e7u); return;
}
__attribute__((noinline)) void fn_006a06e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006a06e7 MOV ECX,EBP */
    c->r[4] = c->r[4];  /* 006a06e9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6a06e9u; recomp_jump(c, 0x6a06f0u); return;
}
__attribute__((noinline)) void fn_006a06f0(X86 *RECOMP_CTX c) {
    {   /* 006a06f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a06f2u; recomp_jump(c, 0x6a06f8u); return; }  /* 006a06f2 JE 0x6a06f8 */
    c->eip = 0x6a06f2u; recomp_jump(c, 0x6a06f4u); return;
}
__attribute__((noinline)) void fn_006a06f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 006a06f4 MOV EAX,dword ptr [EAX] */
    c->eip = 0x6a06f6u; recomp_jump(c, 0x6a06fau); return;  /* 006a06f6 JMP 0x6a06fa */
}
__attribute__((noinline)) void fn_006a06f8(X86 *RECOMP_CTX c) {
    {   /* 006a06f8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a06f8u; recomp_jump(c, 0x6a06fau); return;
}
__attribute__((noinline)) void fn_006a06fa(X86 *RECOMP_CTX c) {
    {   /* 006a06fa DEC ECX */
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
    if (!c->eflags_zf) { c->eip = 0x6a06fbu; recomp_jump(c, 0x6a06f0u); return; }  /* 006a06fb JNE 0x6a06f0 */
    c->eip = 0x6a06fbu; recomp_jump(c, 0x6a06fdu); return;
}
__attribute__((noinline)) void fn_006a06fd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 006a06fd MOV EDI,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 006a0700 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 006a0703 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006a0704 MOV ECX,EBX */
    {   /* 006a0706 CALL 0x6a0310 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a070bu);
        recomp_call(c, 0x6a0310u);
    }
    c->eip = 0x6a0706u; recomp_jump(c, 0x6a070bu); return;
}
__attribute__((noinline)) void fn_006a070b(X86 *RECOMP_CTX c) {
    {   /* 006a070b CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x6a070eu; recomp_jump(c, 0x6a074eu); return; }  /* 006a070e JNE 0x6a074e */
    c->eip = 0x6a070eu; recomp_jump(c, 0x6a0710u); return;
}
__attribute__((noinline)) void fn_006a0710(X86 *RECOMP_CTX c) {
    {   /* 006a0710 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0712 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0717u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a0712u; recomp_jump(c, 0x6a0717u); return;
}
__attribute__((noinline)) void fn_006a0717(X86 *RECOMP_CTX c) {
    {   /* 006a0717 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006a071a MOV dword ptr [ESP + 0x10],EAX */
    {   /* 006a071e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 006a0720 MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x6a0728u; recomp_jump(c, 0x6a0738u); return; }  /* 006a0728 JE 0x6a0738 */
    c->eip = 0x6a0728u; recomp_jump(c, 0x6a072au); return;
}
__attribute__((noinline)) void fn_006a072a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 006a072a MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 006a072d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a072e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a072f MOV ECX,EAX */
    {   /* 006a0731 CALL 0x6a0610 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0736u);
        recomp_call(c, 0x6a0610u);
    }
    c->eip = 0x6a0731u; recomp_jump(c, 0x6a0736u); return;
}
__attribute__((noinline)) void fn_006a0736(X86 *RECOMP_CTX c) {
    c->eip = 0x6a0736u; recomp_jump(c, 0x6a073au); return;  /* 006a0736 JMP 0x6a073a */
}
__attribute__((noinline)) void fn_006a0738(X86 *RECOMP_CTX c) {
    {   /* 006a0738 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a0738u; recomp_jump(c, 0x6a073au); return;
}
__attribute__((noinline)) void fn_006a073a(X86 *RECOMP_CTX c) {
    {   /* 006a073a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006a073b MOV ECX,EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 006a073d MOV dword ptr [ESP + 0x20],0xffffffff */
    c->r[6] = c->r[0];  /* 006a0745 MOV ESI,EAX */
    {   /* 006a0747 CALL 0x6a0380 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a074cu);
        recomp_call(c, 0x6a0380u);
    }
    c->eip = 0x6a0747u; recomp_jump(c, 0x6a074cu); return;
}
__attribute__((noinline)) void fn_006a074c(X86 *RECOMP_CTX c) {
    c->eip = 0x6a074cu; recomp_jump(c, 0x6a0765u); return;  /* 006a074c JMP 0x6a0765 */
}
__attribute__((noinline)) void fn_006a074e(X86 *RECOMP_CTX c) {
    {   /* 006a074e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[3] + 0x14u));  /* 006a0750 MOV ECX,dword ptr [EBX + 0x14] */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a0753u; recomp_jump(c, 0x6a0762u); return; }  /* 006a0753 JBE 0x6a0762 */
    c->eip = 0x6a0753u; recomp_jump(c, 0x6a0755u); return;
}
__attribute__((noinline)) void fn_006a0755(X86 *RECOMP_CTX c) {
    {   /* 006a0755 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a0757u; recomp_jump(c, 0x6a075du); return; }  /* 006a0757 JE 0x6a075d */
    c->eip = 0x6a0757u; recomp_jump(c, 0x6a0759u); return;
}
__attribute__((noinline)) void fn_006a0759(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 006a0759 MOV ECX,dword ptr [ECX] */
    c->eip = 0x6a075bu; recomp_jump(c, 0x6a075fu); return;  /* 006a075b JMP 0x6a075f */
}
__attribute__((noinline)) void fn_006a075d(X86 *RECOMP_CTX c) {
    {   /* 006a075d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a075du; recomp_jump(c, 0x6a075fu); return;
}
__attribute__((noinline)) void fn_006a075f(X86 *RECOMP_CTX c) {
    {   /* 006a075f DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x6a0760u; recomp_jump(c, 0x6a0755u); return; }  /* 006a0760 JNE 0x6a0755 */
    c->eip = 0x6a0760u; recomp_jump(c, 0x6a0762u); return;
}
__attribute__((noinline)) void fn_006a0762(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 006a0762 MOV ESI,dword ptr [ECX + 0x8] */
    c->eip = 0x6a0762u; recomp_jump(c, 0x6a0765u); return;
}
__attribute__((noinline)) void fn_006a0765(X86 *RECOMP_CTX c) {
    {   /* 006a0765 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a0766 MOV ECX,ESI */
    {   /* 006a0768 CALL 0x6a06a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a076du);
        recomp_call(c, 0x6a06a0u);
    }
    c->eip = 0x6a0768u; recomp_jump(c, 0x6a076du); return;
}
__attribute__((noinline)) void fn_006a076d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 006a076d MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[0] + 0x30u));  /* 006a0771 MOV ECX,dword ptr [EAX + 0x30] */
    {   /* 006a0774 INC EBP */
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
    {   /* 006a0775 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6a0777u; recomp_jump(c, 0x6a06d5u); return; }  /* 006a0777 JB 0x6a06d5 */
    c->eip = 0x6a0777u; recomp_jump(c, 0x6a077du); return;
}
__attribute__((noinline)) void fn_006a077d(X86 *RECOMP_CTX c) {
    {   /* 006a077d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a077e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6a077eu; recomp_jump(c, 0x6a077fu); return;
}
__attribute__((noinline)) void fn_006a077f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006a077f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 006a0783 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a0784 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a0785 MOV dword ptr FS:[0x0],ECX */
    {   /* 006a078c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a078f RET 0x4 */
}
__attribute__((noinline)) void fn_006a07a0(X86 *RECOMP_CTX c) {
    {   /* 006a07a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a07a2 PUSH 0x986c5b */
        uint32_t v_ = 0x986c5bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006a07a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006a07ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006a07ae MOV dword ptr FS:[0x0],ESP */
    {   /* 006a07b5 SUB ESP,0x110 */
        uint32_t a_ = c->r[4], b_ = 0x110u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad3404u);  /* 006a07bb MOV EAX,dword ptr [0xad3404] */
    {   /* 006a07c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a07c1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a07c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x138u));  /* 006a07c3 MOV ESI,dword ptr [ESP + 0x138] */
    {   /* 006a07ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a07cb XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a07cd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006a07ce MOV EDI,ECX */
    {   /* 006a07d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 006a07d1 LEA ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x124u), (uint32_t)(c->r[0]));  /* 006a07d5 MOV dword ptr [ESP + 0x124],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 006a07dc MOV dword ptr [ESP + 0x18],EBP */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[5]));  /* 006a07e0 MOV word ptr [ESP + 0x1c],BP */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[5]));  /* 006a07e5 MOV word ptr [ESP + 0x1e],BP */
    {   /* 006a07ea CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a07efu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x6a07eau; recomp_jump(c, 0x6a07efu); return;
}
__attribute__((noinline)) void fn_006a07ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 006a07ef MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 006a07f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a07f3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 006a07f4 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 006a07f8 PUSH 0x9eb48c */
        uint32_t v_ = 0x9eb48cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a07fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x138u), (uint32_t)(c->r[5]));  /* 006a07fe MOV dword ptr [ESP + 0x138],EBP */
    {   /* 006a0805 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a080au);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x6a0805u; recomp_jump(c, 0x6a080au); return;
}
__attribute__((noinline)) void fn_006a080a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x140u));  /* 006a080a MOV ESI,dword ptr [ESP + 0x140] */
    fpush_int(c, (int32_t)rd32(c->r[6]));  /* 006a0811 FILD dword ptr [ESI] */
    {   /* 006a0813 ADD ESP,0x10 */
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
    {   /* 006a0816 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0818 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a081a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a081b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 006a081e LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 006a0822 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0823 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0824 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0829u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x6a0824u; recomp_jump(c, 0x6a0829u); return;
}
__attribute__((noinline)) void fn_006a0829(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 006a0829 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[0] = 0x51eb851fu;  /* 006a082c MOV EAX,0x51eb851f */
    mul32(c, (uint32_t)(c->r[1]));  /* 006a0831 MUL ECX */
    c->r[2] = shr32_f(c, c->r[2], 0x5u);  /* 006a0833 SHR EDX,0x5 */
    {   /* 006a0836 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x34u);  /* 006a0837 LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 006a083b PUSH 0x9fc3b4 */
        uint32_t v_ = 0x9fc3b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0840 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0841 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0846u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x6a0841u; recomp_jump(c, 0x6a0846u); return;
}
__attribute__((noinline)) void fn_006a0846(X86 *RECOMP_CTX c) {
    {   /* 006a0846 ADD ESP,0x20 */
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
    fpush_int(c, (int32_t)rd32(c->r[6]));  /* 006a0849 FILD dword ptr [ESI] */
    {   /* 006a084b PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a084d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a084f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0850 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a0853 CALL 0x570b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0858u);
        recomp_call(c, 0x570b20u);
    }
    c->eip = 0x6a0853u; recomp_jump(c, 0x6a0858u); return;
}
__attribute__((noinline)) void fn_006a0858(X86 *RECOMP_CTX c) {
    {   /* 006a0858 FMUL float ptr [0xa0298c] */
        double v_ = (double)rdf32(0xa0298cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a085e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 006a085f LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 006a0863 FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a0869 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a086c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a086d CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0872u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x6a086du; recomp_jump(c, 0x6a0872u); return;
}
__attribute__((noinline)) void fn_006a0872(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 006a0872 MOV EAX,dword ptr [EDI + 0x24] */
    c->r[3] = rd32((c->r[4] + 0x14cu));  /* 006a0875 MOV EBX,dword ptr [ESP + 0x14c] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x64u);  /* 006a087c IMUL EAX,EAX,0x64 */
    {   /* 006a087f XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a0881 DIV EBX */
        div32(c, (uint32_t)(c->r[3]), 0x6a0881u);
        if (reob_fault) return;
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 006a0883 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 006a0887 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0888 PUSH 0x9fc3b4 */
        uint32_t v_ = 0x9fc3b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a088d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a088e CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0893u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x6a088eu; recomp_jump(c, 0x6a0893u); return;
}
__attribute__((noinline)) void fn_006a0893(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(c->r[6]));  /* 006a0893 FILD dword ptr [ESI] */
    {   /* 006a0895 ADD ESP,0x20 */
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
    {   /* 006a0898 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a089a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a089c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a089d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a08a0 CALL 0x570b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a08a5u);
        recomp_call(c, 0x570b20u);
    }
    c->eip = 0x6a08a0u; recomp_jump(c, 0x6a08a5u); return;
}
__attribute__((noinline)) void fn_006a08a5(X86 *RECOMP_CTX c) {
    {   /* 006a08a5 FMUL float ptr [0xa354fc] */
        double v_ = (double)rdf32(0xa354fcu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a08ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a08ac FMUL float ptr [0x9f2a94] */
        double v_ = (double)rdf32(0x9f2a94u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 006a08b2 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 006a08b6 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a08b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a08ba CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a08bfu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x6a08bau; recomp_jump(c, 0x6a08bfu); return;
}
__attribute__((noinline)) void fn_006a08bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a08bf MOV EDX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[4] + 0x148u));  /* 006a08c1 MOV EAX,dword ptr [ESP + 0x148] */
    {   /* 006a08c8 ADD ESP,0x14 */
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
    {   /* 006a08cb ADD EDX,EAX */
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
    {   /* 006a08cd PUSH 0x9fc288 */
        uint32_t v_ = 0x9fc288u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006a08d2 LEA ECX,dword ptr [ESP + 0x14] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 006a08d6 MOV dword ptr [ESI],EDX */
    {   /* 006a08d8 CALL 0x412a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a08ddu);
        recomp_call(c, 0x412a80u);
    }
    c->eip = 0x6a08d8u; recomp_jump(c, 0x6a08ddu); return;
}
__attribute__((noinline)) void fn_006a08dd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x14u));  /* 006a08dd MOV EDI,dword ptr [EDI + 0x14] */
    {   /* 006a08e0 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x6a08e2u; recomp_jump(c, 0x6a0918u); return; }  /* 006a08e2 JE 0x6a0918 */
    c->eip = 0x6a08e2u; recomp_jump(c, 0x6a08e4u); return;
}
__attribute__((noinline)) void fn_006a08e4(X86 *RECOMP_CTX c) {
    c->r[0] = 0x51eb851fu;  /* 006a08e4 MOV EAX,0x51eb851f */
    mul32(c, (uint32_t)(c->r[3]));  /* 006a08e9 MUL EBX */
    c->r[2] = shr32_f(c, c->r[2], 0x5u);  /* 006a08eb SHR EDX,0x5 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 006a08ee MOV dword ptr [ESP + 0x18],EDX */
    c->eip = 0x6a08eeu; recomp_jump(c, 0x6a08f2u); return;
}
__attribute__((noinline)) void fn_006a08f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 006a08f2 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 006a08f5 CMP dword ptr [ECX + 0x24],EDX */
        uint32_t ad_ = (c->r[1] + 0x24u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a08f8u; recomp_jump(c, 0x6a0912u); return; }  /* 006a08f8 JBE 0x6a0912 */
    c->eip = 0x6a08f8u; recomp_jump(c, 0x6a08fau); return;
}
__attribute__((noinline)) void fn_006a08fa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006a08fa MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0x134u));  /* 006a08fe MOV EAX,dword ptr [ESP + 0x134] */
    {   /* 006a0905 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0906 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0907 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0908 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0909 CALL 0x6a07a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a090eu);
        recomp_call(c, 0x6a07a0u);
    }
    c->eip = 0x6a0909u; recomp_jump(c, 0x6a090eu); return;
}
__attribute__((noinline)) void fn_006a090e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 006a090e MOV EDX,dword ptr [ESP + 0x18] */
    c->eip = 0x6a090eu; recomp_jump(c, 0x6a0912u); return;
}
__attribute__((noinline)) void fn_006a0912(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 006a0912 MOV EDI,dword ptr [EDI] */
    {   /* 006a0914 CMP EDI,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x6a0916u; recomp_jump(c, 0x6a08f2u); return; }  /* 006a0916 JNE 0x6a08f2 */
    c->eip = 0x6a0916u; recomp_jump(c, 0x6a0918u); return;
}
__attribute__((noinline)) void fn_006a0918(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006a0918 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006a091c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a091d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0922u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a091du; recomp_jump(c, 0x6a0922u); return;
}
__attribute__((noinline)) void fn_006a0922(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x124u));  /* 006a0922 MOV ECX,dword ptr [ESP + 0x124] */
    {   /* 006a0929 ADD ESP,0x4 */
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
    {   /* 006a092c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a092d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a092e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a092f MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x110u));  /* 006a0936 MOV ECX,dword ptr [ESP + 0x110] */
    {   /* 006a093d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a093e CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0943u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x6a093eu; recomp_jump(c, 0x6a0943u); return;
}
__attribute__((noinline)) void fn_006a0943(X86 *RECOMP_CTX c) {
    {   /* 006a0943 ADD ESP,0x11c */
        uint32_t a_ = c->r[4], b_ = 0x11cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006a0949 RET 0x10 */
}
__attribute__((noinline)) void fn_006a0950(X86 *RECOMP_CTX c) {
    {   /* 006a0950 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0952 PUSH 0x986c83 */
        uint32_t v_ = 0x986c83u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006a0957 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006a095d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006a095e MOV dword ptr FS:[0x0],ESP */
    {   /* 006a0965 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0966 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006a0967 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x1cu));  /* 006a0969 MOV EAX,dword ptr [EBX + 0x1c] */
    {   /* 006a096c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a096eu; recomp_jump(c, 0x6a0a03u); return; }  /* 006a096e JBE 0x6a0a03 */
    c->eip = 0x6a096eu; recomp_jump(c, 0x6a0974u); return;
}
__attribute__((noinline)) void fn_006a0974(X86 *RECOMP_CTX c) {
    {   /* 006a0974 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x14u));  /* 006a0975 MOV ESI,dword ptr [EBX + 0x14] */
    {   /* 006a0978 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a097a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x24u));  /* 006a097b MOV EDI,dword ptr [EBX + 0x24] */
    if (c->eflags_zf) { c->eip = 0x6a097eu; recomp_jump(c, 0x6a0991u); return; }  /* 006a097e JE 0x6a0991 */
    c->eip = 0x6a097eu; recomp_jump(c, 0x6a0980u); return;
}
__attribute__((noinline)) void fn_006a0980(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 006a0980 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 006a0983 SUB EDI,dword ptr [ECX + 0x24] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[1] + 0x24u));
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
    {   /* 006a0986 CALL 0x6a0950 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a098bu);
        recomp_call(c, 0x6a0950u);
    }
    c->eip = 0x6a0986u; recomp_jump(c, 0x6a098bu); return;
}
__attribute__((noinline)) void fn_006a098b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 006a098b MOV ESI,dword ptr [ESI] */
    {   /* 006a098d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a098fu; recomp_jump(c, 0x6a0980u); return; }  /* 006a098f JNE 0x6a0980 */
    c->eip = 0x6a098fu; recomp_jump(c, 0x6a0991u); return;
}
__attribute__((noinline)) void fn_006a0991(X86 *RECOMP_CTX c) {
    {   /* 006a0991 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0993 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0998u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a0993u; recomp_jump(c, 0x6a0998u); return;
}
__attribute__((noinline)) void fn_006a0998(X86 *RECOMP_CTX c) {
    {   /* 006a0998 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 006a099b MOV dword ptr [ESP + 0xc],EAX */
    {   /* 006a099f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006a09a1 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6a09a9u; recomp_jump(c, 0x6a09bcu); return; }  /* 006a09a9 JE 0x6a09bc */
    c->eip = 0x6a09a9u; recomp_jump(c, 0x6a09abu); return;
}
__attribute__((noinline)) void fn_006a09ab(X86 *RECOMP_CTX c) {
    {   /* 006a09ab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a09ac PUSH 0xa08d7c */
        uint32_t v_ = 0xa08d7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a09b1 MOV ECX,EAX */
    {   /* 006a09b3 CALL 0x6a0610 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a09b8u);
        recomp_call(c, 0x6a0610u);
    }
    c->eip = 0x6a09b3u; recomp_jump(c, 0x6a09b8u); return;
}
__attribute__((noinline)) void fn_006a09b8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006a09b8 MOV ESI,EAX */
    c->eip = 0x6a09bau; recomp_jump(c, 0x6a09beu); return;  /* 006a09ba JMP 0x6a09be */
}
__attribute__((noinline)) void fn_006a09bc(X86 *RECOMP_CTX c) {
    {   /* 006a09bc XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a09bcu; recomp_jump(c, 0x6a09beu); return;
}
__attribute__((noinline)) void fn_006a09be(X86 *RECOMP_CTX c) {
    {   /* 006a09be TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 006a09c0 MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_zf) { c->eip = 0x6a09c4u; recomp_jump(c, 0x6a09d0u); return; }  /* 006a09c4 JE 0x6a09d0 */
    c->eip = 0x6a09c4u; recomp_jump(c, 0x6a09c6u); return;
}
__attribute__((noinline)) void fn_006a09c6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006a09c6 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a09c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a09ca CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6a09d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a09cau; recomp_jump(c, 0x6a09d0u); return;
}
__attribute__((noinline)) void fn_006a09d0(X86 *RECOMP_CTX c) {
    {   /* 006a09d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006a09d1 MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 006a09d3 MOV dword ptr [ESP + 0x1c],0x1 */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[7]));  /* 006a09db MOV dword ptr [ESI + 0x24],EDI */
    {   /* 006a09de CALL 0x6a0380 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a09e3u);
        recomp_call(c, 0x6a0380u);
    }
    c->eip = 0x6a09deu; recomp_jump(c, 0x6a09e3u); return;
}
__attribute__((noinline)) void fn_006a09e3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006a09e3 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006a09e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 006a09e7 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 006a09ef CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a09f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a09efu; recomp_jump(c, 0x6a09f5u); return;
}
__attribute__((noinline)) void fn_006a09f5(X86 *RECOMP_CTX c) {
    {   /* 006a09f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a09f7u; recomp_jump(c, 0x6a0a01u); return; }  /* 006a09f7 JNE 0x6a0a01 */
    c->eip = 0x6a09f7u; recomp_jump(c, 0x6a09f9u); return;
}
__attribute__((noinline)) void fn_006a09f9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a09f9 MOV EDX,dword ptr [ESI] */
    {   /* 006a09fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a09fd MOV ECX,ESI */
    {   /* 006a09ff CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a0a01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a09ffu; recomp_jump(c, 0x6a0a01u); return;
}
__attribute__((noinline)) void fn_006a0a01(X86 *RECOMP_CTX c) {
    {   /* 006a0a01 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a0a02 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6a0a02u; recomp_jump(c, 0x6a0a03u); return;
}
__attribute__((noinline)) void fn_006a0a03(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006a0a03 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006a0a07 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a0a08 MOV dword ptr FS:[0x0],ECX */
    {   /* 006a0a0f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a0a12 RET */
}
__attribute__((noinline)) void fn_006a0a20(X86 *RECOMP_CTX c) {
    {   /* 006a0a20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a0a21 MOV ESI,ECX */
    {   /* 006a0a23 CALL 0x6a0a40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0a28u);
        recomp_call(c, 0x6a0a40u);
    }
    c->eip = 0x6a0a23u; recomp_jump(c, 0x6a0a28u); return;
}
__attribute__((noinline)) void fn_006a0a28(X86 *RECOMP_CTX c) {
    {   /* 006a0a28 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a0a2du; recomp_jump(c, 0x6a0a38u); return; }  /* 006a0a2d JE 0x6a0a38 */
    c->eip = 0x6a0a2du; recomp_jump(c, 0x6a0a2fu); return;
}
__attribute__((noinline)) void fn_006a0a2f(X86 *RECOMP_CTX c) {
    {   /* 006a0a2f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0a30 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0a35u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a0a30u; recomp_jump(c, 0x6a0a35u); return;
}
__attribute__((noinline)) void fn_006a0a35(X86 *RECOMP_CTX c) {
    {   /* 006a0a35 ADD ESP,0x4 */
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
    c->eip = 0x6a0a35u; recomp_jump(c, 0x6a0a38u); return;
}
__attribute__((noinline)) void fn_006a0a38(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006a0a38 MOV EAX,ESI */
    {   /* 006a0a3a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a0a3b RET 0x4 */
}
__attribute__((noinline)) void fn_006a0a40(X86 *RECOMP_CTX c) {
    {   /* 006a0a40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0a42 PUSH 0x986cab */
        uint32_t v_ = 0x986cabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 006a0a47 MOV EAX,dword ptr FS:[0x0] */
    {   /* 006a0a4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 006a0a4e MOV dword ptr FS:[0x0],ESP */
    {   /* 006a0a55 SUB ESP,0x8 */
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
    {   /* 006a0a58 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0a59 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a0a5a MOV ESI,ECX */
    {   /* 006a0a5c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 006a0a5d MOV dword ptr [ESP + 0xc],ESI */
    {   /* 006a0a61 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 006a0a63 MOV dword ptr [ESP + 0x1c],EBX */
    c->r[7] = (c->r[6] + 0x10u);  /* 006a0a67 LEA EDI,dword ptr [ESI + 0x10] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 006a0a6a MOV dword ptr [ESP + 0x10],EDI */
    wr32(c->r[7], (uint32_t)(0xa354d8u));  /* 006a0a6e MOV dword ptr [EDI],0xa354d8 */
    c->r[1] = c->r[7];  /* 006a0a74 MOV ECX,EDI */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x2u));  /* 006a0a76 MOV byte ptr [ESP + 0x1c],0x2 */
    {   /* 006a0a7b CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0a80u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x6a0a7bu; recomp_jump(c, 0x6a0a80u); return;
}
__attribute__((noinline)) void fn_006a0a80(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0xa354c8u));  /* 006a0a80 MOV dword ptr [EDI],0xa354c8 */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 006a0a86 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 006a0a89 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a0a8a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a0a8fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a0a8au; recomp_jump(c, 0x6a0a8fu); return;
}
__attribute__((noinline)) void fn_006a0a8f(X86 *RECOMP_CTX c) {
    {   /* 006a0a8f ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 006a0a92 MOV dword ptr [ESI + 0x8],EBX */
    wr16((c->r[6] + 0xeu), (uint16_t)((uint16_t)c->r[3]));  /* 006a0a95 MOV word ptr [ESI + 0xe],BX */
    wr16((c->r[6] + 0xcu), (uint16_t)((uint16_t)c->r[3]));  /* 006a0a99 MOV word ptr [ESI + 0xc],BX */
    {   /* 006a0a9d PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 006a0aa2 MOV dword ptr [ESI],0x9fba10 */
    {   /* 006a0aa8 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a0aaeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a0aa8u; recomp_jump(c, 0x6a0aaeu); return;
}
__attribute__((noinline)) void fn_006a0aae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006a0aae MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006a0ab2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a0ab3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a0ab4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006a0ab5 MOV dword ptr FS:[0x0],ECX */
    {   /* 006a0abc ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a0abf RET */
}
__attribute__((noinline)) void fn_006a1e30(X86 *RECOMP_CTX c) {
L_006a1e30: ;
    {   /* 006a1e30 JMP dword ptr [0x9eb02c] */
        uint32_t t_ = rd32(0x9eb02cu);
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_006a1e36(X86 *RECOMP_CTX c) {
L_006a1e36: ;
    {   /* 006a1e36 JMP dword ptr [0x9eb034] */
        uint32_t t_ = rd32(0x9eb034u);
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_006a1e70(X86 *RECOMP_CTX c) {
    {   /* 006a1e70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1e71 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a1e73 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a1e74 MOV ESI,ECX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 006a1e76 MOV dword ptr [ESI + 0x14],EBX */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa35c74u));  /* 006a1e79 MOV dword ptr [ESI + 0x18],0xa35c74 */
    wr16((c->r[6] + 0x20u), (uint16_t)((uint16_t)c->r[3]));  /* 006a1e80 MOV word ptr [ESI + 0x20],BX */
    wr16((c->r[6] + 0x26u), (uint16_t)(0x1u));  /* 006a1e84 MOV word ptr [ESI + 0x26],0x1 */
    wr16((c->r[6] + 0x22u), (uint16_t)((uint16_t)c->r[3]));  /* 006a1e8a MOV word ptr [ESI + 0x22],BX */
    wr16((c->r[6] + 0x24u), (uint16_t)((uint16_t)c->r[3]));  /* 006a1e8e MOV word ptr [ESI + 0x24],BX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 006a1e92 MOV dword ptr [ESI + 0x1c],EBX */
    {   /* 006a1e95 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 006a1e96 MOV dword ptr [ESI],EBX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 006a1e98 MOV dword ptr [ESI + 0x4],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(0x1u));  /* 006a1e9b MOV dword ptr [ESI + 0x8],0x1 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x1u));  /* 006a1ea2 MOV dword ptr [ESI + 0xc],0x1 */
    wr8((c->r[6] + 0x10u), (uint8_t)(0x1u));  /* 006a1ea9 MOV byte ptr [ESI + 0x10],0x1 */
    wr8((c->r[6] + 0x11u), (uint8_t)((uint8_t)c->r[3]));  /* 006a1ead MOV byte ptr [ESI + 0x11],BL */
    c->r[7] = rd32((c->r[6] + 0x14u));  /* 006a1eb0 MOV EDI,dword ptr [ESI + 0x14] */
    {   /* 006a1eb3 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6a1eb5u; recomp_jump(c, 0x6a1ed4u); return; }  /* 006a1eb5 JE 0x6a1ed4 */
    c->eip = 0x6a1eb5u; recomp_jump(c, 0x6a1eb7u); return;
}
__attribute__((noinline)) void fn_006a1eb7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 006a1eb7 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 006a1eba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1ebb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a1ec1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1ebbu; recomp_jump(c, 0x6a1ec1u); return;
}
__attribute__((noinline)) void fn_006a1ec1(X86 *RECOMP_CTX c) {
    {   /* 006a1ec1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a1ec3u; recomp_jump(c, 0x6a1ed1u); return; }  /* 006a1ec3 JNE 0x6a1ed1 */
    c->eip = 0x6a1ec3u; recomp_jump(c, 0x6a1ec5u); return;
}
__attribute__((noinline)) void fn_006a1ec5(X86 *RECOMP_CTX c) {
    {   /* 006a1ec5 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6a1ec7u; recomp_jump(c, 0x6a1ed1u); return; }  /* 006a1ec7 JE 0x6a1ed1 */
    c->eip = 0x6a1ec7u; recomp_jump(c, 0x6a1ec9u); return;
}
__attribute__((noinline)) void fn_006a1ec9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006a1ec9 MOV EDX,dword ptr [EDI] */
    {   /* 006a1ecb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a1ecd MOV ECX,EDI */
    {   /* 006a1ecf CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a1ed1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1ecfu; recomp_jump(c, 0x6a1ed1u); return;
}
__attribute__((noinline)) void fn_006a1ed1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 006a1ed1 MOV dword ptr [ESI + 0x14],EBX */
    c->eip = 0x6a1ed1u; recomp_jump(c, 0x6a1ed4u); return;
}
__attribute__((noinline)) void fn_006a1ed4(X86 *RECOMP_CTX c) {
    {   /* 006a1ed4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x2cu), (uint8_t)((uint8_t)c->r[3]));  /* 006a1ed5 MOV byte ptr [ESI + 0x2c],BL */
    wr8((c->r[6] + 0x2du), (uint8_t)((uint8_t)c->r[3]));  /* 006a1ed8 MOV byte ptr [ESI + 0x2d],BL */
    wr8((c->r[6] + 0x2eu), (uint8_t)((uint8_t)c->r[3]));  /* 006a1edb MOV byte ptr [ESI + 0x2e],BL */
    wr8((c->r[6] + 0x2fu), (uint8_t)((uint8_t)c->r[3]));  /* 006a1ede MOV byte ptr [ESI + 0x2f],BL */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 006a1ee1 MOV dword ptr [ESI + 0x28],EBX */
    c->r[0] = c->r[6];  /* 006a1ee4 MOV EAX,ESI */
    {   /* 006a1ee6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a1ee7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a1ee8 RET */
}
__attribute__((noinline)) void fn_006a1ef0(X86 *RECOMP_CTX c) {
    {   /* 006a1ef0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0x9eb07cu);  /* 006a1ef1 MOV EBX,dword ptr [0x9eb07c] */
    {   /* 006a1ef7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1ef8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006a1ef9 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 006a1efb MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 006a1efe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1f00u; recomp_jump(c, 0x6a1f18u); return; }  /* 006a1f00 JE 0x6a1f18 */
    c->eip = 0x6a1f00u; recomp_jump(c, 0x6a1f02u); return;
}
__attribute__((noinline)) void fn_006a1f02(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006a1f02 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a1f05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1f06 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x6a1f08u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1f06u; recomp_jump(c, 0x6a1f08u); return;
}
__attribute__((noinline)) void fn_006a1f08(X86 *RECOMP_CTX c) {
    {   /* 006a1f08 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a1f0au; recomp_jump(c, 0x6a1f18u); return; }  /* 006a1f0a JNE 0x6a1f18 */
    c->eip = 0x6a1f0au; recomp_jump(c, 0x6a1f0cu); return;
}
__attribute__((noinline)) void fn_006a1f0c(X86 *RECOMP_CTX c) {
    {   /* 006a1f0c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1f0eu; recomp_jump(c, 0x6a1f18u); return; }  /* 006a1f0e JE 0x6a1f18 */
    c->eip = 0x6a1f0eu; recomp_jump(c, 0x6a1f10u); return;
}
__attribute__((noinline)) void fn_006a1f10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a1f10 MOV EDX,dword ptr [ESI] */
    {   /* 006a1f12 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a1f14 MOV ECX,ESI */
    {   /* 006a1f16 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a1f18u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1f16u; recomp_jump(c, 0x6a1f18u); return;
}
__attribute__((noinline)) void fn_006a1f18(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 006a1f18 MOV ESI,dword ptr [EDI] */
    {   /* 006a1f1a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1f1cu; recomp_jump(c, 0x6a1f34u); return; }  /* 006a1f1c JE 0x6a1f34 */
    c->eip = 0x6a1f1cu; recomp_jump(c, 0x6a1f1eu); return;
}
__attribute__((noinline)) void fn_006a1f1e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006a1f1e LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a1f21 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1f22 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x6a1f24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1f22u; recomp_jump(c, 0x6a1f24u); return;
}
__attribute__((noinline)) void fn_006a1f24(X86 *RECOMP_CTX c) {
    {   /* 006a1f24 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a1f26u; recomp_jump(c, 0x6a1f34u); return; }  /* 006a1f26 JNE 0x6a1f34 */
    c->eip = 0x6a1f26u; recomp_jump(c, 0x6a1f28u); return;
}
__attribute__((noinline)) void fn_006a1f28(X86 *RECOMP_CTX c) {
    {   /* 006a1f28 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1f2au; recomp_jump(c, 0x6a1f34u); return; }  /* 006a1f2a JE 0x6a1f34 */
    c->eip = 0x6a1f2au; recomp_jump(c, 0x6a1f2cu); return;
}
__attribute__((noinline)) void fn_006a1f2c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a1f2c MOV EDX,dword ptr [ESI] */
    {   /* 006a1f2e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a1f30 MOV ECX,ESI */
    {   /* 006a1f32 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a1f34u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1f32u; recomp_jump(c, 0x6a1f34u); return;
}
__attribute__((noinline)) void fn_006a1f34(X86 *RECOMP_CTX c) {
    {   /* 006a1f34 TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1f39u; recomp_jump(c, 0x6a1f44u); return; }  /* 006a1f39 JE 0x6a1f44 */
    c->eip = 0x6a1f39u; recomp_jump(c, 0x6a1f3bu); return;
}
__attribute__((noinline)) void fn_006a1f3b(X86 *RECOMP_CTX c) {
    {   /* 006a1f3b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1f3c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a1f41u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a1f3cu; recomp_jump(c, 0x6a1f41u); return;
}
__attribute__((noinline)) void fn_006a1f41(X86 *RECOMP_CTX c) {
    {   /* 006a1f41 ADD ESP,0x4 */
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
    c->eip = 0x6a1f41u; recomp_jump(c, 0x6a1f44u); return;
}
__attribute__((noinline)) void fn_006a1f44(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 006a1f44 MOV EAX,EDI */
    {   /* 006a1f46 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a1f47 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a1f48 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a1f49 RET 0x4 */
}
__attribute__((noinline)) void fn_006a1f50(X86 *RECOMP_CTX c) {
    {   /* 006a1f50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006a1f51 MOV EBX,ECX */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[3] + 0x22u))) & 0xffffu);  /* 006a1f53 MOV AX,word ptr [EBX + 0x22] */
    {   /* 006a1f57 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1f5au; recomp_jump(c, 0x6a2000u); return; }  /* 006a1f5a JE 0x6a2000 */
    c->eip = 0x6a1f5au; recomp_jump(c, 0x6a1f60u); return;
}
__attribute__((noinline)) void fn_006a1f60(X86 *RECOMP_CTX c) {
    {   /* 006a1f60 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1f61 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a1f63 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a1f66u; recomp_jump(c, 0x6a1fffu); return; }  /* 006a1f66 JBE 0x6a1fff */
    c->eip = 0x6a1f66u; recomp_jump(c, 0x6a1f6cu); return;
}
__attribute__((noinline)) void fn_006a1f6c(X86 *RECOMP_CTX c) {
    {   /* 006a1f6c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1f6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[7];  /* 006a1f6e MOV EDI,EDI */
    c->eip = 0x6a1f6eu; recomp_jump(c, 0x6a1f70u); return;
}
__attribute__((noinline)) void fn_006a1f70(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x22u)));  /* 006a1f70 MOVZX EAX,word ptr [EBX + 0x22] */
    {   /* 006a1f74 CMP EBP,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x6a1f76u; recomp_jump(c, 0x6a1ff0u); return; }  /* 006a1f76 JAE 0x6a1ff0 */
    c->eip = 0x6a1f76u; recomp_jump(c, 0x6a1f78u); return;
}
__attribute__((noinline)) void fn_006a1f78(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x1cu));  /* 006a1f78 MOV ECX,dword ptr [EBX + 0x1c] */
    c->r[7] = rd32((c->r[1] + c->r[5] * 4u));  /* 006a1f7b MOV EDI,dword ptr [ECX + EBP*0x4] */
    {   /* 006a1f7e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + c->r[5] * 4u);  /* 006a1f80 LEA EAX,dword ptr [ECX + EBP*0x4] */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 006a1f83 MOV dword ptr [EAX],0x0 */
    if (c->eflags_zf) { c->eip = 0x6a1f89u; recomp_jump(c, 0x6a1f8fu); return; }  /* 006a1f89 JE 0x6a1f8f */
    c->eip = 0x6a1f89u; recomp_jump(c, 0x6a1f8bu); return;
}
__attribute__((noinline)) void fn_006a1f8b(X86 *RECOMP_CTX c) {
    {   /* 006a1f8b DEC word ptr [EBX + 0x24] */
        uint32_t ad_ = (c->r[3] + 0x24u);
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
    c->eip = 0x6a1f8bu; recomp_jump(c, 0x6a1f8fu); return;
}
__attribute__((noinline)) void fn_006a1f8f(X86 *RECOMP_CTX c) {
    {   /* 006a1f8f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[3] + 0x22u))) & 0xffffu);  /* 006a1f91 MOV AX,word ptr [EBX + 0x22] */
    c->r[2] = (uint32_t)((uint16_t)c->r[0]);  /* 006a1f95 MOVZX EDX,AX */
    {   /* 006a1f98 DEC EDX */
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
    {   /* 006a1f99 CMP EBP,EDX */
        uint32_t a_ = c->r[5], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a1f9bu; recomp_jump(c, 0x6a1fa2u); return; }  /* 006a1f9b JNE 0x6a1fa2 */
    c->eip = 0x6a1f9bu; recomp_jump(c, 0x6a1f9du); return;
}
__attribute__((noinline)) void fn_006a1f9d(X86 *RECOMP_CTX c) {
    {   /* 006a1f9d DEC EAX */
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
    wr16((c->r[3] + 0x22u), (uint16_t)((uint16_t)c->r[0]));  /* 006a1f9e MOV word ptr [EBX + 0x22],AX */
    c->eip = 0x6a1f9eu; recomp_jump(c, 0x6a1fa2u); return;
}
__attribute__((noinline)) void fn_006a1fa2(X86 *RECOMP_CTX c) {
    {   /* 006a1fa2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1fa4u; recomp_jump(c, 0x6a1ff0u); return; }  /* 006a1fa4 JE 0x6a1ff0 */
    c->eip = 0x6a1fa4u; recomp_jump(c, 0x6a1fa6u); return;
}
__attribute__((noinline)) void fn_006a1fa6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 006a1fa6 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 006a1fa9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1fabu; recomp_jump(c, 0x6a1fc7u); return; }  /* 006a1fab JE 0x6a1fc7 */
    c->eip = 0x6a1fabu; recomp_jump(c, 0x6a1fadu); return;
}
__attribute__((noinline)) void fn_006a1fad(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006a1fad LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a1fb0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1fb1 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a1fb7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1fb1u; recomp_jump(c, 0x6a1fb7u); return;
}
__attribute__((noinline)) void fn_006a1fb7(X86 *RECOMP_CTX c) {
    {   /* 006a1fb7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a1fb9u; recomp_jump(c, 0x6a1fc7u); return; }  /* 006a1fb9 JNE 0x6a1fc7 */
    c->eip = 0x6a1fb9u; recomp_jump(c, 0x6a1fbbu); return;
}
__attribute__((noinline)) void fn_006a1fbb(X86 *RECOMP_CTX c) {
    {   /* 006a1fbb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1fbdu; recomp_jump(c, 0x6a1fc7u); return; }  /* 006a1fbd JE 0x6a1fc7 */
    c->eip = 0x6a1fbdu; recomp_jump(c, 0x6a1fbfu); return;
}
__attribute__((noinline)) void fn_006a1fbf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a1fbf MOV EDX,dword ptr [ESI] */
    {   /* 006a1fc1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a1fc3 MOV ECX,ESI */
    {   /* 006a1fc5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a1fc7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1fc5u; recomp_jump(c, 0x6a1fc7u); return;
}
__attribute__((noinline)) void fn_006a1fc7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 006a1fc7 MOV ESI,dword ptr [EDI] */
    {   /* 006a1fc9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1fcbu; recomp_jump(c, 0x6a1fe7u); return; }  /* 006a1fcb JE 0x6a1fe7 */
    c->eip = 0x6a1fcbu; recomp_jump(c, 0x6a1fcdu); return;
}
__attribute__((noinline)) void fn_006a1fcd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006a1fcd LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006a1fd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1fd1 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a1fd7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1fd1u; recomp_jump(c, 0x6a1fd7u); return;
}
__attribute__((noinline)) void fn_006a1fd7(X86 *RECOMP_CTX c) {
    {   /* 006a1fd7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a1fd9u; recomp_jump(c, 0x6a1fe7u); return; }  /* 006a1fd9 JNE 0x6a1fe7 */
    c->eip = 0x6a1fd9u; recomp_jump(c, 0x6a1fdbu); return;
}
__attribute__((noinline)) void fn_006a1fdb(X86 *RECOMP_CTX c) {
    {   /* 006a1fdb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a1fddu; recomp_jump(c, 0x6a1fe7u); return; }  /* 006a1fdd JE 0x6a1fe7 */
    c->eip = 0x6a1fddu; recomp_jump(c, 0x6a1fdfu); return;
}
__attribute__((noinline)) void fn_006a1fdf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a1fdf MOV EDX,dword ptr [ESI] */
    {   /* 006a1fe1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a1fe3 MOV ECX,ESI */
    {   /* 006a1fe5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a1fe7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a1fe5u; recomp_jump(c, 0x6a1fe7u); return;
}
__attribute__((noinline)) void fn_006a1fe7(X86 *RECOMP_CTX c) {
    {   /* 006a1fe7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a1fe8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a1fedu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a1fe8u; recomp_jump(c, 0x6a1fedu); return;
}
__attribute__((noinline)) void fn_006a1fed(X86 *RECOMP_CTX c) {
    {   /* 006a1fed ADD ESP,0x4 */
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
    c->eip = 0x6a1fedu; recomp_jump(c, 0x6a1ff0u); return;
}
__attribute__((noinline)) void fn_006a1ff0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x22u)));  /* 006a1ff0 MOVZX EAX,word ptr [EBX + 0x22] */
    {   /* 006a1ff4 INC EBP */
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
    {   /* 006a1ff5 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6a1ff7u; recomp_jump(c, 0x6a1f70u); return; }  /* 006a1ff7 JB 0x6a1f70 */
    c->eip = 0x6a1ff7u; recomp_jump(c, 0x6a1ffdu); return;
}
__attribute__((noinline)) void fn_006a1ffd(X86 *RECOMP_CTX c) {
    {   /* 006a1ffd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a1ffe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6a1ffeu; recomp_jump(c, 0x6a1fffu); return;
}
__attribute__((noinline)) void fn_006a1fff(X86 *RECOMP_CTX c) {
    {   /* 006a1fff POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6a1fffu; recomp_jump(c, 0x6a2000u); return;
}
__attribute__((noinline)) void fn_006a2000(X86 *RECOMP_CTX c) {
    {   /* 006a2000 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a2001 RET */
}
__attribute__((noinline)) void fn_006a2010(X86 *RECOMP_CTX c) {
    {   /* 006a2010 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 006a2011 MOV AL,byte ptr [ESP + 0x10] */
    {   /* 006a2015 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a2017 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 006a2018 MOV EBP,ECX */
    if (!c->eflags_zf) { c->eip = 0x6a201au; recomp_jump(c, 0x6a2021u); return; }  /* 006a201a JNE 0x6a2021 */
    c->eip = 0x6a201au; recomp_jump(c, 0x6a201cu); return;
}
__attribute__((noinline)) void fn_006a201c(X86 *RECOMP_CTX c) {
    {   /* 006a201c CALL 0x6a1f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2021u);
        recomp_call(c, 0x6a1f50u);
    }
    c->eip = 0x6a201cu; recomp_jump(c, 0x6a2021u); return;
}
__attribute__((noinline)) void fn_006a2021(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 006a2021 MOV EAX,dword ptr [EBP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006a2024 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 006a2028 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006a2029 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006a202d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a202e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a202f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2030 CALL 0x6a51f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2035u);
        recomp_call(c, 0x6a51f0u);
    }
    c->eip = 0x6a2030u; recomp_jump(c, 0x6a2035u); return;
}
__attribute__((noinline)) void fn_006a2035(X86 *RECOMP_CTX c) {
    {   /* 006a2035 ADD ESP,0x10 */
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
    {   /* 006a2038 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a203au; recomp_jump(c, 0x6a2045u); return; }  /* 006a203a JE 0x6a2045 */
    c->eip = 0x6a203au; recomp_jump(c, 0x6a203cu); return;
}
__attribute__((noinline)) void fn_006a203c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[5] + 0x24u))) & 0xffffu);  /* 006a203c MOV AX,word ptr [EBP + 0x24] */
    {   /* 006a2040 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a2043u; recomp_jump(c, 0x6a204cu); return; }  /* 006a2043 JNE 0x6a204c */
    c->eip = 0x6a2043u; recomp_jump(c, 0x6a2045u); return;
}
__attribute__((noinline)) void fn_006a2045(X86 *RECOMP_CTX c) {
    {   /* 006a2045 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a2047 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a2048 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006a2049 RET 0xc */
}
__attribute__((noinline)) void fn_006a204c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 006a204c MOV ECX,dword ptr [EBP + 0x4] */
    {   /* 006a204f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x1u;  /* 006a2050 MOV EBX,0x1 */
    {   /* 006a2055 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6a2057u; recomp_jump(c, 0x6a2158u); return; }  /* 006a2057 JE 0x6a2158 */
    c->eip = 0x6a2057u; recomp_jump(c, 0x6a205du); return;
}
__attribute__((noinline)) void fn_006a205d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 006a205d MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 006a2060 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2062u; recomp_jump(c, 0x6a2158u); return; }  /* 006a2062 JE 0x6a2158 */
    c->eip = 0x6a2062u; recomp_jump(c, 0x6a2068u); return;
}
__attribute__((noinline)) void fn_006a2068(X86 *RECOMP_CTX c) {
    {   /* 006a2068 CMP AX,BX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a206bu; recomp_jump(c, 0x6a2158u); return; }  /* 006a206b JBE 0x6a2158 */
    c->eip = 0x6a206bu; recomp_jump(c, 0x6a2071u); return;
}
__attribute__((noinline)) void fn_006a2071(X86 *RECOMP_CTX c) {
    {   /* 006a2071 CMP dword ptr [EBP],0x0 */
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
    {   /* 006a2075 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd16((c->r[5] + 0x22u)));  /* 006a2076 MOVZX ESI,word ptr [EBP + 0x22] */
    {   /* 006a207a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 006a207b MOV dword ptr [ESP + 0x10],ESI */
    if (!c->eflags_zf) { c->eip = 0x6a207fu; recomp_jump(c, 0x6a2104u); return; }  /* 006a207f JNE 0x6a2104 */
    c->eip = 0x6a207fu; recomp_jump(c, 0x6a2085u); return;
}
__attribute__((noinline)) void fn_006a2085(X86 *RECOMP_CTX c) {
    {   /* 006a2085 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a2087 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 006a2089 MOV dword ptr [ESP + 0x1c],EDX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a208du; recomp_jump(c, 0x6a2156u); return; }  /* 006a208d JBE 0x6a2156 */
    c->eip = 0x6a208du; recomp_jump(c, 0x6a2093u); return;
}
__attribute__((noinline)) void fn_006a2093(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 006a2093 MOV EAX,dword ptr [EBP + 0x1c] */
    c->r[3] = rd32((c->r[0] + c->r[2] * 4u));  /* 006a2096 MOV EBX,dword ptr [EAX + EDX*0x4] */
    {   /* 006a2099 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a209bu; recomp_jump(c, 0x6a20f1u); return; }  /* 006a209b JE 0x6a20f1 */
    c->eip = 0x6a209bu; recomp_jump(c, 0x6a209du); return;
}
__attribute__((noinline)) void fn_006a209d(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[2] + 0x1u);  /* 006a209d LEA EDI,dword ptr [EDX + 0x1] */
    {   /* 006a20a0 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6a20a2u; recomp_jump(c, 0x6a20f1u); return; }  /* 006a20a2 JAE 0x6a20f1 */
    c->eip = 0x6a20a2u; recomp_jump(c, 0x6a20a4u); return;
}
__attribute__((noinline)) void fn_006a20a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 006a20a4 MOV ECX,dword ptr [EBP + 0x1c] */
    c->r[1] = rd32((c->r[1] + c->r[7] * 4u));  /* 006a20a7 MOV ECX,dword ptr [ECX + EDI*0x4] */
    {   /* 006a20aa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a20acu; recomp_jump(c, 0x6a20ecu); return; }  /* 006a20ac JE 0x6a20ec */
    c->eip = 0x6a20acu; recomp_jump(c, 0x6a20aeu); return;
}
__attribute__((noinline)) void fn_006a20ae(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 006a20ae FLD float ptr [ECX + 0x14] */
    {   /* 006a20b1 FCOMP float ptr [EBX + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[3] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006a20b4 FNSTSW AX */
    {   /* 006a20b6 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6a20b9u; recomp_jump(c, 0x6a20ecu); return; }  /* 006a20b9 JP 0x6a20ec */
    c->eip = 0x6a20b9u; recomp_jump(c, 0x6a20bbu); return;
}
__attribute__((noinline)) void fn_006a20bb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 006a20bb MOV EAX,EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 006a20bd MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (c->r[4] + 0x20u);  /* 006a20c1 LEA EAX,dword ptr [ESP + 0x20] */
    c->r[3] = c->r[1];  /* 006a20c5 MOV EBX,ECX */
    {   /* 006a20c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[5] + 0x18u);  /* 006a20c8 LEA ESI,dword ptr [EBP + 0x18] */
    {   /* 006a20cb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a20cc MOV ECX,ESI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 006a20ce MOV dword ptr [ESP + 0x28],EBX */
    {   /* 006a20d2 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a20d7u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6a20d2u; recomp_jump(c, 0x6a20d7u); return;
}
__attribute__((noinline)) void fn_006a20d7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 006a20d7 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 006a20db PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a20dc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a20dd MOV ECX,ESI */
    {   /* 006a20df CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a20e4u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6a20dfu; recomp_jump(c, 0x6a20e4u); return;
}
__attribute__((noinline)) void fn_006a20e4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 006a20e4 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 006a20e8 MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x6a20e8u; recomp_jump(c, 0x6a20ecu); return;
}
__attribute__((noinline)) void fn_006a20ec(X86 *RECOMP_CTX c) {
    {   /* 006a20ec INC EDI */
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
    {   /* 006a20ed CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6a20efu; recomp_jump(c, 0x6a20a4u); return; }  /* 006a20ef JB 0x6a20a4 */
    c->eip = 0x6a20efu; recomp_jump(c, 0x6a20f1u); return;
}
__attribute__((noinline)) void fn_006a20f1(X86 *RECOMP_CTX c) {
    {   /* 006a20f1 INC EDX */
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
    {   /* 006a20f2 CMP EDX,ESI */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 006a20f4 MOV dword ptr [ESP + 0x1c],EDX */
    if (c->eflags_cf) { c->eip = 0x6a20f8u; recomp_jump(c, 0x6a2093u); return; }  /* 006a20f8 JB 0x6a2093 */
    c->eip = 0x6a20f8u; recomp_jump(c, 0x6a20fau); return;
}
__attribute__((noinline)) void fn_006a20fa(X86 *RECOMP_CTX c) {
    {   /* 006a20fa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a20fb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a20fc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a20fd MOV AL,0x1 */
    {   /* 006a20ff POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a2100 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006a2101 RET 0xc */
}
__attribute__((noinline)) void fn_006a2104(X86 *RECOMP_CTX c) {
    {   /* 006a2104 CMP ESI,EBX */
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
    c->r[2] = rd32((c->r[5] + 0x1cu));  /* 006a2106 MOV EDX,dword ptr [EBP + 0x1c] */
    c->r[7] = rd32(c->r[2]);  /* 006a2109 MOV EDI,dword ptr [EDX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 006a210b MOV dword ptr [ESP + 0x20],EDI */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a210fu; recomp_jump(c, 0x6a2147u); return; }  /* 006a210f JBE 0x6a2147 */
    c->eip = 0x6a210fu; recomp_jump(c, 0x6a2111u); return;
}
__attribute__((noinline)) void fn_006a2111(X86 *RECOMP_CTX c) {
    {   /* 006a2111 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x18u);  /* 006a2112 LEA ECX,dword ptr [EBP + 0x18] */
    {   /* 006a2115 CALL 0x6e2110 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a211au);
        recomp_call(c, 0x6e2110u);
    }
    c->eip = 0x6a2115u; recomp_jump(c, 0x6a211au); return;
}
__attribute__((noinline)) void fn_006a211a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a211a MOV ECX,EAX */
    {   /* 006a211c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a211eu; recomp_jump(c, 0x6a213eu); return; }  /* 006a211e JE 0x6a213e */
    c->eip = 0x6a211eu; recomp_jump(c, 0x6a2120u); return;
}
__attribute__((noinline)) void fn_006a2120(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 006a2120 FLD float ptr [ECX + 0x14] */
    {   /* 006a2123 FCOMP float ptr [EDI + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[7] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006a2126 FNSTSW AX */
    {   /* 006a2128 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6a212bu; recomp_jump(c, 0x6a2137u); return; }  /* 006a212b JP 0x6a2137 */
    c->eip = 0x6a212bu; recomp_jump(c, 0x6a212du); return;
}
__attribute__((noinline)) void fn_006a212d(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 006a212d MOV EAX,EDI */
    {   /* 006a212f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[1];  /* 006a2131 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x6a2133u; recomp_jump(c, 0x6a213eu); return; }  /* 006a2133 JE 0x6a213e */
    c->eip = 0x6a2133u; recomp_jump(c, 0x6a2135u); return;
}
__attribute__((noinline)) void fn_006a2135(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a2135 MOV ECX,EAX */
    c->eip = 0x6a2135u; recomp_jump(c, 0x6a2137u); return;
}
__attribute__((noinline)) void fn_006a2137(X86 *RECOMP_CTX c) {
    {   /* 006a2137 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2139 CALL 0x6a1ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a213eu);
        recomp_call(c, 0x6a1ef0u);
    }
    c->eip = 0x6a2139u; recomp_jump(c, 0x6a213eu); return;
}
__attribute__((noinline)) void fn_006a213e(X86 *RECOMP_CTX c) {
    {   /* 006a213e INC EBX */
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
    {   /* 006a213f CMP EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6a2141u; recomp_jump(c, 0x6a2111u); return; }  /* 006a2141 JB 0x6a2111 */
    c->eip = 0x6a2141u; recomp_jump(c, 0x6a2143u); return;
}
__attribute__((noinline)) void fn_006a2143(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 006a2143 MOV dword ptr [ESP + 0x20],EDI */
    c->eip = 0x6a2143u; recomp_jump(c, 0x6a2147u); return;
}
__attribute__((noinline)) void fn_006a2147(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 006a2147 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 006a214b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a214c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x18u);  /* 006a214e LEA ECX,dword ptr [EBP + 0x18] */
    {   /* 006a2151 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2156u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x6a2151u; recomp_jump(c, 0x6a2156u); return;
}
__attribute__((noinline)) void fn_006a2156(X86 *RECOMP_CTX c) {
    {   /* 006a2156 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a2157 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6a2157u; recomp_jump(c, 0x6a2158u); return;
}
__attribute__((noinline)) void fn_006a2158(X86 *RECOMP_CTX c) {
    {   /* 006a2158 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a2159 MOV AL,0x1 */
    {   /* 006a215b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a215c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006a215d RET 0xc */
}
__attribute__((noinline)) void fn_006a2160(X86 *RECOMP_CTX c) {
    {   /* 006a2160 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a2161 MOV ESI,ECX */
    {   /* 006a2163 CALL 0x6a1f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2168u);
        recomp_call(c, 0x6a1f50u);
    }
    c->eip = 0x6a2163u; recomp_jump(c, 0x6a2168u); return;
}
__attribute__((noinline)) void fn_006a2168(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 006a2168 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 006a216b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(0xa35c74u));  /* 006a216c MOV dword ptr [ESI + 0x18],0xa35c74 */
    {   /* 006a2173 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2178u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6a2173u; recomp_jump(c, 0x6a2178u); return;
}
__attribute__((noinline)) void fn_006a2178(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x14u));  /* 006a2178 MOV ESI,dword ptr [ESI + 0x14] */
    {   /* 006a217b ADD ESP,0x4 */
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
    {   /* 006a217e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2180u; recomp_jump(c, 0x6a219cu); return; }  /* 006a2180 JE 0x6a219c */
    c->eip = 0x6a2180u; recomp_jump(c, 0x6a2182u); return;
}
__attribute__((noinline)) void fn_006a2182(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006a2182 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006a2185 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2186 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a218cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a2186u; recomp_jump(c, 0x6a218cu); return;
}
__attribute__((noinline)) void fn_006a218c(X86 *RECOMP_CTX c) {
    {   /* 006a218c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a218eu; recomp_jump(c, 0x6a219cu); return; }  /* 006a218e JNE 0x6a219c */
    c->eip = 0x6a218eu; recomp_jump(c, 0x6a2190u); return;
}
__attribute__((noinline)) void fn_006a2190(X86 *RECOMP_CTX c) {
    {   /* 006a2190 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2192u; recomp_jump(c, 0x6a219cu); return; }  /* 006a2192 JE 0x6a219c */
    c->eip = 0x6a2192u; recomp_jump(c, 0x6a2194u); return;
}
__attribute__((noinline)) void fn_006a2194(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a2194 MOV EDX,dword ptr [ESI] */
    {   /* 006a2196 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a2198 MOV ECX,ESI */
    {   /* 006a219a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a219cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a219au; recomp_jump(c, 0x6a219cu); return;
}
__attribute__((noinline)) void fn_006a219c(X86 *RECOMP_CTX c) {
    {   /* 006a219c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a219d RET */
}
__attribute__((noinline)) void fn_006a21a0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae6949u)) & 0xffu);  /* 006a21a0 MOV AL,byte ptr [0xae6949] */
    {   /* 006a21a5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a21a6 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a21a8 CMP AL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x6a21aau; recomp_jump(c, 0x6a2403u); return; }  /* 006a21aa JNE 0x6a2403 */
    c->eip = 0x6a21aau; recomp_jump(c, 0x6a21b0u); return;
}
__attribute__((noinline)) void fn_006a21b0(X86 *RECOMP_CTX c) {
    {   /* 006a21b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a21b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a21b2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a21b3 PUSH 0x6b4500 */
        uint32_t v_ = 0x6b4500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a21b8 PUSH 0xa35c78 */
        uint32_t v_ = 0xa35c78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xae6949u, (uint8_t)(0x1u));  /* 006a21bd MOV byte ptr [0xae6949],0x1 */
    {   /* 006a21c4 CALL 0x70da60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a21c9u);
        recomp_call(c, 0x70da60u);
    }
    c->eip = 0x6a21c4u; recomp_jump(c, 0x6a21c9u); return;
}
__attribute__((noinline)) void fn_006a21c9(X86 *RECOMP_CTX c) {
    {   /* 006a21c9 PUSH 0x90 */
        uint32_t v_ = 0x90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae6970u, (uint32_t)(0x6af2a0u));  /* 006a21ce MOV dword ptr [0xae6970],0x6af2a0 */
    wr32(0xae6974u, (uint32_t)(0x6a8cc0u));  /* 006a21d8 MOV dword ptr [0xae6974],0x6a8cc0 */
    wr32(0xae6980u, (uint32_t)(0x6a7180u));  /* 006a21e2 MOV dword ptr [0xae6980],0x6a7180 */
    wr32(0xae6978u, (uint32_t)(0x6b4010u));  /* 006a21ec MOV dword ptr [0xae6978],0x6b4010 */
    wr32(0xae696cu, (uint32_t)(0x6b3760u));  /* 006a21f6 MOV dword ptr [0xae696c],0x6b3760 */
    wr32(0xae697cu, (uint32_t)(0x6a78a0u));  /* 006a2200 MOV dword ptr [0xae697c],0x6a78a0 */
    {   /* 006a220a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a220fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a220au; recomp_jump(c, 0x6a220fu); return;
}
__attribute__((noinline)) void fn_006a220f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006a220f MOV ESI,EAX */
    c->r[0] = 0x6a7570u;  /* 006a2211 MOV EAX,0x6a7570 */
    {   /* 006a2216 PUSH 0x90 */
        uint32_t v_ = 0x90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x6b3090u));  /* 006a221b MOV dword ptr [ESI],0x6b3090 */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 006a2221 MOV dword ptr [ESI + 0x4],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 006a2224 MOV dword ptr [ESI + 0x8],EBX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 006a2227 MOV dword ptr [ESI + 0xc],EBX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 006a222a MOV dword ptr [ESI + 0x10],EBX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 006a222d MOV dword ptr [ESI + 0x14],EBX */
    wr32((c->r[6] + 0x18u), (uint32_t)(0x6af380u));  /* 006a2230 MOV dword ptr [ESI + 0x18],0x6af380 */
    wr32((c->r[6] + 0x1cu), (uint32_t)(0x6a9160u));  /* 006a2237 MOV dword ptr [ESI + 0x1c],0x6a9160 */
    wr32((c->r[6] + 0x20u), (uint32_t)(0x6aa240u));  /* 006a223e MOV dword ptr [ESI + 0x20],0x6aa240 */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 006a2245 MOV dword ptr [ESI + 0x24],EBX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 006a2248 MOV dword ptr [ESI + 0x28],EBX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[3]));  /* 006a224b MOV dword ptr [ESI + 0x2c],EBX */
    wr32((c->r[6] + 0x30u), (uint32_t)(0x6a7fc0u));  /* 006a224e MOV dword ptr [ESI + 0x30],0x6a7fc0 */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[3]));  /* 006a2255 MOV dword ptr [ESI + 0x34],EBX */
    wr32((c->r[6] + 0x38u), (uint32_t)(0x6a80e0u));  /* 006a2258 MOV dword ptr [ESI + 0x38],0x6a80e0 */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[3]));  /* 006a225f MOV dword ptr [ESI + 0x3c],EBX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[3]));  /* 006a2262 MOV dword ptr [ESI + 0x40],EBX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 006a2265 MOV dword ptr [ESI + 0x44],EBX */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[3]));  /* 006a2268 MOV dword ptr [ESI + 0x48],EBX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[3]));  /* 006a226b MOV dword ptr [ESI + 0x4c],EBX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[3]));  /* 006a226e MOV dword ptr [ESI + 0x50],EBX */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[3]));  /* 006a2271 MOV dword ptr [ESI + 0x54],EBX */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 006a2274 MOV dword ptr [ESI + 0x58],EBX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[3]));  /* 006a2277 MOV dword ptr [ESI + 0x5c],EBX */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 006a227a MOV dword ptr [ESI + 0x60],EAX */
    wr32((c->r[6] + 0x64u), (uint32_t)(c->r[0]));  /* 006a227d MOV dword ptr [ESI + 0x64],EAX */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[0]));  /* 006a2280 MOV dword ptr [ESI + 0x68],EAX */
    wr32((c->r[6] + 0x6cu), (uint32_t)(c->r[3]));  /* 006a2283 MOV dword ptr [ESI + 0x6c],EBX */
    wr32((c->r[6] + 0x70u), (uint32_t)(0x6a75d0u));  /* 006a2286 MOV dword ptr [ESI + 0x70],0x6a75d0 */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[0]));  /* 006a228d MOV dword ptr [ESI + 0x74],EAX */
    wr32((c->r[6] + 0x78u), (uint32_t)(0x6a5990u));  /* 006a2290 MOV dword ptr [ESI + 0x78],0x6a5990 */
    wr32((c->r[6] + 0x7cu), (uint32_t)(0x6a5a30u));  /* 006a2297 MOV dword ptr [ESI + 0x7c],0x6a5a30 */
    wr32((c->r[6] + 0x80u), (uint32_t)(0x6a5b40u));  /* 006a229e MOV dword ptr [ESI + 0x80],0x6a5b40 */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[3]));  /* 006a22a8 MOV dword ptr [ESI + 0x84],EBX */
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[3]));  /* 006a22ae MOV dword ptr [ESI + 0x88],EBX */
    wr32((c->r[6] + 0x8cu), (uint32_t)(0x6a5c20u));  /* 006a22b4 MOV dword ptr [ESI + 0x8c],0x6a5c20 */
    {   /* 006a22be CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a22c3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a22beu; recomp_jump(c, 0x6a22c3u); return;
}
__attribute__((noinline)) void fn_006a22c3(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006a22c3 MOV EDI,EAX */
    wr32(c->r[7], (uint32_t)(0x6b31c0u));  /* 006a22c5 MOV dword ptr [EDI],0x6b31c0 */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 006a22cb MOV dword ptr [EDI + 0x4],EBX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 006a22ce MOV dword ptr [EDI + 0x8],EBX */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[3]));  /* 006a22d1 MOV dword ptr [EDI + 0xc],EBX */
    wr32((c->r[7] + 0x10u), (uint32_t)(c->r[3]));  /* 006a22d4 MOV dword ptr [EDI + 0x10],EBX */
    wr32((c->r[7] + 0x14u), (uint32_t)(c->r[3]));  /* 006a22d7 MOV dword ptr [EDI + 0x14],EBX */
    wr32((c->r[7] + 0x18u), (uint32_t)(0x6ab800u));  /* 006a22da MOV dword ptr [EDI + 0x18],0x6ab800 */
    wr32((c->r[7] + 0x1cu), (uint32_t)(0x6af9b0u));  /* 006a22e1 MOV dword ptr [EDI + 0x1c],0x6af9b0 */
    wr32((c->r[7] + 0x20u), (uint32_t)(0x6abb00u));  /* 006a22e8 MOV dword ptr [EDI + 0x20],0x6abb00 */
    wr32((c->r[7] + 0x24u), (uint32_t)(c->r[3]));  /* 006a22ef MOV dword ptr [EDI + 0x24],EBX */
    wr32((c->r[7] + 0x28u), (uint32_t)(c->r[3]));  /* 006a22f2 MOV dword ptr [EDI + 0x28],EBX */
    wr32((c->r[7] + 0x2cu), (uint32_t)(c->r[3]));  /* 006a22f5 MOV dword ptr [EDI + 0x2c],EBX */
    wr32((c->r[7] + 0x30u), (uint32_t)(0x6a7d60u));  /* 006a22f8 MOV dword ptr [EDI + 0x30],0x6a7d60 */
    wr32((c->r[7] + 0x34u), (uint32_t)(c->r[3]));  /* 006a22ff MOV dword ptr [EDI + 0x34],EBX */
    wr32((c->r[7] + 0x38u), (uint32_t)(0x6a7e50u));  /* 006a2302 MOV dword ptr [EDI + 0x38],0x6a7e50 */
    wr32((c->r[7] + 0x3cu), (uint32_t)(c->r[3]));  /* 006a2309 MOV dword ptr [EDI + 0x3c],EBX */
    wr32((c->r[7] + 0x40u), (uint32_t)(c->r[3]));  /* 006a230c MOV dword ptr [EDI + 0x40],EBX */
    wr32((c->r[7] + 0x44u), (uint32_t)(c->r[3]));  /* 006a230f MOV dword ptr [EDI + 0x44],EBX */
    wr32((c->r[7] + 0x48u), (uint32_t)(c->r[3]));  /* 006a2312 MOV dword ptr [EDI + 0x48],EBX */
    wr32((c->r[7] + 0x4cu), (uint32_t)(c->r[3]));  /* 006a2315 MOV dword ptr [EDI + 0x4c],EBX */
    wr32((c->r[7] + 0x50u), (uint32_t)(c->r[3]));  /* 006a2318 MOV dword ptr [EDI + 0x50],EBX */
    wr32((c->r[7] + 0x54u), (uint32_t)(c->r[3]));  /* 006a231b MOV dword ptr [EDI + 0x54],EBX */
    wr32((c->r[7] + 0x58u), (uint32_t)(c->r[3]));  /* 006a231e MOV dword ptr [EDI + 0x58],EBX */
    wr32((c->r[7] + 0x5cu), (uint32_t)(c->r[3]));  /* 006a2321 MOV dword ptr [EDI + 0x5c],EBX */
    c->r[0] = 0x6a76d0u;  /* 006a2324 MOV EAX,0x6a76d0 */
    {   /* 006a2329 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[0]));  /* 006a232b MOV dword ptr [EDI + 0x60],EAX */
    wr32((c->r[7] + 0x64u), (uint32_t)(c->r[0]));  /* 006a232e MOV dword ptr [EDI + 0x64],EAX */
    wr32((c->r[7] + 0x68u), (uint32_t)(c->r[0]));  /* 006a2331 MOV dword ptr [EDI + 0x68],EAX */
    wr32((c->r[7] + 0x6cu), (uint32_t)(c->r[0]));  /* 006a2334 MOV dword ptr [EDI + 0x6c],EAX */
    wr32((c->r[7] + 0x70u), (uint32_t)(0x6a7750u));  /* 006a2337 MOV dword ptr [EDI + 0x70],0x6a7750 */
    wr32((c->r[7] + 0x74u), (uint32_t)(c->r[0]));  /* 006a233e MOV dword ptr [EDI + 0x74],EAX */
    wr32((c->r[7] + 0x78u), (uint32_t)(0x6a5de0u));  /* 006a2341 MOV dword ptr [EDI + 0x78],0x6a5de0 */
    wr32((c->r[7] + 0x7cu), (uint32_t)(0x6a6040u));  /* 006a2348 MOV dword ptr [EDI + 0x7c],0x6a6040 */
    wr32((c->r[7] + 0x80u), (uint32_t)(0x6a6470u));  /* 006a234f MOV dword ptr [EDI + 0x80],0x6a6470 */
    wr32((c->r[7] + 0x84u), (uint32_t)(c->r[3]));  /* 006a2359 MOV dword ptr [EDI + 0x84],EBX */
    wr32((c->r[7] + 0x88u), (uint32_t)(c->r[3]));  /* 006a235f MOV dword ptr [EDI + 0x88],EBX */
    wr32((c->r[7] + 0x8cu), (uint32_t)(0x6a6a20u));  /* 006a2365 MOV dword ptr [EDI + 0x8c],0x6a6a20 */
    {   /* 006a236f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2374u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a236fu; recomp_jump(c, 0x6a2374u); return;
}
__attribute__((noinline)) void fn_006a2374(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 006a2374 MOV EBP,EAX */
    {   /* 006a2376 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[5], (uint32_t)(0x6b3840u));  /* 006a2378 MOV dword ptr [EBP],0x6b3840 */
    wr32((c->r[5] + 0x4u), (uint32_t)(0x6aa330u));  /* 006a237f MOV dword ptr [EBP + 0x4],0x6aa330 */
    wr32((c->r[5] + 0x8u), (uint32_t)(0x6a8220u));  /* 006a2386 MOV dword ptr [EBP + 0x8],0x6a8220 */
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[3]));  /* 006a238d MOV dword ptr [EBP + 0xc],EBX */
    wr32((c->r[5] + 0x10u), (uint32_t)(0x6a7660u));  /* 006a2390 MOV dword ptr [EBP + 0x10],0x6a7660 */
    wr32((c->r[5] + 0x14u), (uint32_t)(0x6a5cc0u));  /* 006a2397 MOV dword ptr [EBP + 0x14],0x6a5cc0 */
    {   /* 006a239e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a23a3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a239eu; recomp_jump(c, 0x6a23a3u); return;
}
__attribute__((noinline)) void fn_006a23a3(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x6b39f0u));  /* 006a23a3 MOV dword ptr [EAX],0x6b39f0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x6abbf0u));  /* 006a23a9 MOV dword ptr [EAX + 0x4],0x6abbf0 */
    wr32((c->r[0] + 0x8u), (uint32_t)(0x6a86a0u));  /* 006a23b0 MOV dword ptr [EAX + 0x8],0x6a86a0 */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[3]));  /* 006a23b7 MOV dword ptr [EAX + 0xc],EBX */
    wr32((c->r[0] + 0x10u), (uint32_t)(0x6a7800u));  /* 006a23ba MOV dword ptr [EAX + 0x10],0x6a7800 */
    wr32((c->r[0] + 0x14u), (uint32_t)(0x6a6cd0u));  /* 006a23c1 MOV dword ptr [EAX + 0x14],0x6a6cd0 */
    {   /* 006a23c8 ADD ESP,0x18 */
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
    wr32(0xae6988u, (uint32_t)(c->r[7]));  /* 006a23cb MOV dword ptr [0xae6988],EDI */
    {   /* 006a23d1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(0xae6984u, (uint32_t)(c->r[6]));  /* 006a23d2 MOV dword ptr [0xae6984],ESI */
    {   /* 006a23d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(0xae698cu, (uint32_t)(c->r[5]));  /* 006a23d9 MOV dword ptr [0xae698c],EBP */
    wr32(0xae6990u, (uint32_t)(c->r[0]));  /* 006a23df MOV dword ptr [0xae6990],EAX */
    wr32(0xae6994u, (uint32_t)(0x6a54e0u));  /* 006a23e4 MOV dword ptr [0xae6994],0x6a54e0 */
    wr32(0xae6998u, (uint32_t)(0x6a5510u));  /* 006a23ee MOV dword ptr [0xae6998],0x6a5510 */
    wr32(0xae699cu, (uint32_t)(0x6a5560u));  /* 006a23f8 MOV dword ptr [0xae699c],0x6a5560 */
    {   /* 006a2402 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6a2402u; recomp_jump(c, 0x6a2403u); return;
}
__attribute__((noinline)) void fn_006a2403(X86 *RECOMP_CTX c) {
    {   /* 006a2403 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a2404 RET */
}
__attribute__((noinline)) void fn_006a24c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae694cu);  /* 006a24c0 MOV EAX,dword ptr [0xae694c] */
    {   /* 006a24c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a24c6 MOV ESI,ECX */
    c->r[1] = c->r[0];  /* 006a24c8 MOV ECX,EAX */
    {   /* 006a24ca INC EAX */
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
    {   /* 006a24cb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae694cu, (uint32_t)(c->r[0]));  /* 006a24cd MOV dword ptr [0xae694c],EAX */
    if (!c->eflags_zf) { c->eip = 0x6a24d2u; recomp_jump(c, 0x6a24e6u); return; }  /* 006a24d2 JNE 0x6a24e6 */
    c->eip = 0x6a24d2u; recomp_jump(c, 0x6a24d4u); return;
}
__attribute__((noinline)) void fn_006a24d4(X86 *RECOMP_CTX c) {
    {   /* 006a24d4 PUSH 0x6a2410 */
        uint32_t v_ = 0x6a2410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a24d9 PUSH 0x6a21a0 */
        uint32_t v_ = 0x6a21a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a24de CALL 0x705fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a24e3u);
        recomp_call(c, 0x705fe0u);
    }
    c->eip = 0x6a24deu; recomp_jump(c, 0x6a24e3u); return;
}
__attribute__((noinline)) void fn_006a24e3(X86 *RECOMP_CTX c) {
    {   /* 006a24e3 ADD ESP,0x8 */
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
    c->eip = 0x6a24e3u; recomp_jump(c, 0x6a24e6u); return;
}
__attribute__((noinline)) void fn_006a24e6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006a24e6 MOV EAX,ESI */
    {   /* 006a24e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a24e9 RET */
}
__attribute__((noinline)) void fn_006a24f0(X86 *RECOMP_CTX c) {
    {   /* 006a24f0 SUB ESP,0x8 */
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
    c->r[0] = rd32(c->r[1]);  /* 006a24f3 MOV EAX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 006a24f5 MOV ECX,dword ptr [ECX + 0x4] */
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 006a24f8 MOV dword ptr [ESP],EAX */
    fpush(c, (double)rdf32(c->r[4]));  /* 006a24fb FLD float ptr [ESP] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006a24fe MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 006a2502 FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 006a2504 MOV dword ptr [ESP + 0x4],ECX */
    {   /* 006a2508 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[4]);  /* 006a250b MOV EDX,dword ptr [ESP] */
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006a2515 MOV EAX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 006a2519 MOV dword ptr [EAX],EDX */
    {   /* 006a251b FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006a251f MOV ECX,dword ptr [ESP + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 006a2523 MOV dword ptr [EAX + 0x4],ECX */
    {   /* 006a2526 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006a2529 RET 0x8 */
}
__attribute__((noinline)) void fn_006a2530(X86 *RECOMP_CTX c) {
    {   /* 006a2530 SUB ESP,0x8 */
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
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006a2533 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32(c->r[0]);  /* 006a2537 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a2539 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006a253c MOV EAX,dword ptr [ESP + 0xc] */
    wr32(c->r[4], (uint32_t)(c->r[1]));  /* 006a2540 MOV dword ptr [ESP],ECX */
    { const uint32_t left_ = rd32(c->r[4]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 006a254a MOV dword ptr [ESP + 0x4],EDX */
    {   /* 006a254e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(c->r[4]);  /* 006a2551 MOV ECX,dword ptr [ESP] */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006a2554 FLD float ptr [ESP + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006a2558 MOV dword ptr [EAX],ECX */
    {   /* 006a255a FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a255e FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006a2562 MOV EDX,dword ptr [ESP + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006a2566 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 006a2569 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a256c RET */
}
__attribute__((noinline)) void fn_006a2570(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x284u));  /* 006a2570 MOV EAX,dword ptr [ECX + 0x284] */
    {   /* 006a2576 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6a2578u; recomp_jump(c, 0x6a258fu); return; }  /* 006a2578 JL 0x6a258f */
    c->eip = 0x6a2578u; recomp_jump(c, 0x6a257au); return;
}
__attribute__((noinline)) void fn_006a257a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x20au)));  /* 006a257a MOVZX EDX,word ptr [ECX + 0x20a] */
    {   /* 006a2581 CMP EAX,EDX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x6a2583u; recomp_jump(c, 0x6a258fu); return; }  /* 006a2583 JGE 0x6a258f */
    c->eip = 0x6a2583u; recomp_jump(c, 0x6a2585u); return;
}
__attribute__((noinline)) void fn_006a2585(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x204u));  /* 006a2585 MOV ECX,dword ptr [ECX + 0x204] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 006a258b MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a258e RET */
}
__attribute__((noinline)) void fn_006a258f(X86 *RECOMP_CTX c) {
    {   /* 006a258f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a2591 RET */
}
__attribute__((noinline)) void fn_006a25a0(X86 *RECOMP_CTX c) {
    {   /* 006a25a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a25a1 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a25a3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 006a25a4 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 006a25a8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006a25a9 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 006a25ab MOV dword ptr [ESI],EBX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 006a25ad MOV dword ptr [ESI + 0x4],EBX */
    {   /* 006a25b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[3]));  /* 006a25b1 MOV dword ptr [ESI + 0x34],EBX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[3]));  /* 006a25b4 MOV dword ptr [ESI + 0x38],EBX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[3]));  /* 006a25b7 MOV dword ptr [ESI + 0x3c],EBX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[3]));  /* 006a25ba MOV dword ptr [ESI + 0x40],EBX */
    c->r[7] = rd32(c->r[6]);  /* 006a25bd MOV EDI,dword ptr [ESI] */
    {   /* 006a25bf CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x6a25c1u; recomp_jump(c, 0x6a25f1u); return; }  /* 006a25c1 JE 0x6a25f1 */
    c->eip = 0x6a25c1u; recomp_jump(c, 0x6a25c3u); return;
}
__attribute__((noinline)) void fn_006a25c3(X86 *RECOMP_CTX c) {
    {   /* 006a25c3 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6a25c5u; recomp_jump(c, 0x6a25e1u); return; }  /* 006a25c5 JE 0x6a25e1 */
    c->eip = 0x6a25c5u; recomp_jump(c, 0x6a25c7u); return;
}
__attribute__((noinline)) void fn_006a25c7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 006a25c7 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 006a25ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a25cb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a25d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a25cbu; recomp_jump(c, 0x6a25d1u); return;
}
__attribute__((noinline)) void fn_006a25d1(X86 *RECOMP_CTX c) {
    {   /* 006a25d1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a25d3u; recomp_jump(c, 0x6a25e1u); return; }  /* 006a25d3 JNE 0x6a25e1 */
    c->eip = 0x6a25d3u; recomp_jump(c, 0x6a25d5u); return;
}
__attribute__((noinline)) void fn_006a25d5(X86 *RECOMP_CTX c) {
    {   /* 006a25d5 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6a25d7u; recomp_jump(c, 0x6a25e1u); return; }  /* 006a25d7 JE 0x6a25e1 */
    c->eip = 0x6a25d7u; recomp_jump(c, 0x6a25d9u); return;
}
__attribute__((noinline)) void fn_006a25d9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006a25d9 MOV EDX,dword ptr [EDI] */
    {   /* 006a25db PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a25dd MOV ECX,EDI */
    {   /* 006a25df CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a25e1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a25dfu; recomp_jump(c, 0x6a25e1u); return;
}
__attribute__((noinline)) void fn_006a25e1(X86 *RECOMP_CTX c) {
    {   /* 006a25e1 CMP EBP,EBX */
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
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 006a25e3 MOV dword ptr [ESI],EBP */
    if (c->eflags_zf) { c->eip = 0x6a25e5u; recomp_jump(c, 0x6a25f1u); return; }  /* 006a25e5 JE 0x6a25f1 */
    c->eip = 0x6a25e5u; recomp_jump(c, 0x6a25e7u); return;
}
__attribute__((noinline)) void fn_006a25e7(X86 *RECOMP_CTX c) {
    {   /* 006a25e7 ADD EBP,0x4 */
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
    {   /* 006a25ea PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a25eb CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6a25f1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a25ebu; recomp_jump(c, 0x6a25f1u); return;
}
__attribute__((noinline)) void fn_006a25f1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 006a25f1 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 006a25f4 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6a25f6u; recomp_jump(c, 0x6a2615u); return; }  /* 006a25f6 JE 0x6a2615 */
    c->eip = 0x6a25f6u; recomp_jump(c, 0x6a25f8u); return;
}
__attribute__((noinline)) void fn_006a25f8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 006a25f8 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 006a25fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a25fc CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6a2602u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a25fcu; recomp_jump(c, 0x6a2602u); return;
}
__attribute__((noinline)) void fn_006a2602(X86 *RECOMP_CTX c) {
    {   /* 006a2602 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a2604u; recomp_jump(c, 0x6a2612u); return; }  /* 006a2604 JNE 0x6a2612 */
    c->eip = 0x6a2604u; recomp_jump(c, 0x6a2606u); return;
}
__attribute__((noinline)) void fn_006a2606(X86 *RECOMP_CTX c) {
    {   /* 006a2606 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6a2608u; recomp_jump(c, 0x6a2612u); return; }  /* 006a2608 JE 0x6a2612 */
    c->eip = 0x6a2608u; recomp_jump(c, 0x6a260au); return;
}
__attribute__((noinline)) void fn_006a260a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006a260a MOV EDX,dword ptr [EDI] */
    {   /* 006a260c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a260e MOV ECX,EDI */
    {   /* 006a2610 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6a2612u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a2610u; recomp_jump(c, 0x6a2612u); return;
}
__attribute__((noinline)) void fn_006a2612(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 006a2612 MOV dword ptr [ESI + 0x4],EBX */
    c->eip = 0x6a2612u; recomp_jump(c, 0x6a2615u); return;
}
__attribute__((noinline)) void fn_006a2615(X86 *RECOMP_CTX c) {
    {   /* 006a2615 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 006a2616 MOV EAX,ESI */
    {   /* 006a2618 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a2619 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a261a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a261b RET 0x4 */
}
__attribute__((noinline)) void fn_006a2620(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006a2620 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = (c->r[4] + 0x4u);  /* 006a2624 LEA EDX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 006a2628 MOV dword ptr [ECX + 0x28],EAX */
    {   /* 006a262b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a262c ADD ECX,0x18 */
        uint32_t a_ = c->r[1], b_ = 0x18u;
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
    {   /* 006a262f CALL 0x6e2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2634u);
        recomp_call(c, 0x6e2480u);
    }
    c->eip = 0x6a262fu; recomp_jump(c, 0x6a2634u); return;
}
__attribute__((noinline)) void fn_006a2634(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006a2634 RET 0x4 */
}
__attribute__((noinline)) void fn_006a2640(X86 *RECOMP_CTX c) {
    {   /* 006a2640 SUB ESP,0x300 */
        uint32_t a_ = c->r[4], b_ = 0x300u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x304u));  /* 006a2646 MOV EAX,dword ptr [ESP + 0x304] */
    fpush(c, (double)rdf32(c->r[0]));  /* 006a264d FLD float ptr [EAX] */
    {   /* 006a264f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2650 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2651 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x31cu));  /* 006a2652 MOV ESI,dword ptr [ESP + 0x31c] */
    {   /* 006a2659 FSUB float ptr [ESI + 0x170] */
        double v_ = (double)rdf32((c->r[6] + 0x170u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a265f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x14cu);  /* 006a2660 LEA EDI,dword ptr [ESI + 0x14c] */
    {   /* 006a2666 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2667 FSTP float ptr [ESP + 0x1b8] */
        wrf32((c->r[4] + 0x1b8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x1dcu);  /* 006a266e LEA ECX,dword ptr [ESP + 0x1dc] */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 006a2675 FLD float ptr [EAX + 0x4] */
    {   /* 006a2678 FSUB float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a267b FSTP float ptr [ESP + 0x1bc] */
        wrf32((c->r[4] + 0x1bcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 006a2682 FLD float ptr [EAX + 0x8] */
    c->r[0] = (c->r[4] + 0x1b8u);  /* 006a2685 LEA EAX,dword ptr [ESP + 0x1b8] */
    {   /* 006a268c FSUB float ptr [EDI + 0x2c] */
        double v_ = (double)rdf32((c->r[7] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a268f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2690 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2691 FSTP float ptr [ESP + 0x1c8] */
        wrf32((c->r[4] + 0x1c8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006a2698 FLD float ptr [0x9eb4e0] */
    {   /* 006a269e FDIV float ptr [EDI + 0x30] */
        double v_ = (double)rdf32((c->r[7] + 0x30u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 006a26a1 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a26a5 CALL 0x717120 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a26aau);
        recomp_call(c, 0x717120u);
    }
    c->eip = 0x6a26a5u; recomp_jump(c, 0x6a26aau); return;
}
__attribute__((noinline)) void fn_006a26aa(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = rd32((c->r[4] + 0x324u));  /* 006a26b1 MOV EDX,dword ptr [ESP + 0x324] */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 006a26b8 FLD float ptr [ESP + 0x1c] */
    {   /* 006a26bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a26bd FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a26c0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = (c->r[4] + 0x1ecu);  /* 006a26c7 LEA EAX,dword ptr [ESP + 0x1ec] */
    {   /* 006a26ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a26cf FSTP float ptr [ESP + 0x208] */
        wrf32((c->r[4] + 0x208u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a26d6 FSTP float ptr [ESP + 0x20c] */
        wrf32((c->r[4] + 0x20cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a26dd FSTP float ptr [ESP + 0x210] */
        wrf32((c->r[4] + 0x210u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a26e4 CALL 0x717120 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a26e9u);
        recomp_call(c, 0x717120u);
    }
    c->eip = 0x6a26e4u; recomp_jump(c, 0x6a26e9u); return;
}
__attribute__((noinline)) void fn_006a26e9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 006a26e9 FLD float ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 006a26ed MOV ECX,dword ptr [ESI + 0x208] */
    {   /* 006a26f3 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a26f6 ADD ESP,0x18 */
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
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 006a26f9 FLD float ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x17u), (uint8_t)(0x0u));  /* 006a26fd MOV byte ptr [ESP + 0x17],0x0 */
    {   /* 006a2702 FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a270b FSTP float ptr [ESP + 0x1e4] */
        wrf32((c->r[4] + 0x1e4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a2712 FSTP float ptr [ESP + 0x1e8] */
        wrf32((c->r[4] + 0x1e8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a2719 FSTP float ptr [ESP + 0x1ec] */
        wrf32((c->r[4] + 0x1ecu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[1]);  /* 006a2720 MOV EDX,dword ptr [ECX] */
    {   /* 006a2722 CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6a2725u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a2722u; recomp_jump(c, 0x6a2725u); return;
}
__attribute__((noinline)) void fn_006a2725(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x208u));  /* 006a2725 MOV EDI,dword ptr [ESI + 0x208] */
    {   /* 006a272b XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a272d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[6]));  /* 006a272f MOV dword ptr [ESP + 0x80],ESI */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[2]));  /* 006a2736 MOV dword ptr [ESP + 0x84],EDX */
    c->r[3] = c->r[0];  /* 006a273d MOV EBX,EAX */
    wr8((c->r[4] + 0x88u), (uint8_t)((uint8_t)c->r[2]));  /* 006a273f MOV byte ptr [ESP + 0x88],DL */
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 006a2746 MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 006a2749 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x130u), (uint32_t)(c->r[3]));  /* 006a274b MOV dword ptr [ESP + 0x130],EBX */
    wr8((c->r[4] + 0x16u), (uint8_t)(0x0u));  /* 006a2752 MOV byte ptr [ESP + 0x16],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 006a2757 MOV dword ptr [ESP + 0x28],EDI */
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[0]));  /* 006a275b MOV dword ptr [ESP + 0x98],EAX */
    if (!c->eflags_zf) { c->eip = 0x6a2762u; recomp_jump(c, 0x6a279eu); return; }  /* 006a2762 JNE 0x6a279e */
    c->eip = 0x6a2762u; recomp_jump(c, 0x6a2764u); return;
}
__attribute__((noinline)) void fn_006a2764(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x34u));  /* 006a2764 MOV ECX,dword ptr [EDI + 0x34] */
    {   /* 006a2767 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2769u; recomp_jump(c, 0x6a279eu); return; }  /* 006a2769 JE 0x6a279e */
    c->eip = 0x6a2769u; recomp_jump(c, 0x6a276bu); return;
}
__attribute__((noinline)) void fn_006a276b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006a276b MOV EAX,dword ptr [ECX] */
    {   /* 006a276d CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6a2770u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a276du; recomp_jump(c, 0x6a2770u); return;
}
__attribute__((noinline)) void fn_006a2770(X86 *RECOMP_CTX c) {
    {   /* 006a2770 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2772u; recomp_jump(c, 0x6a2790u); return; }  /* 006a2772 JE 0x6a2790 */
    c->eip = 0x6a2772u; recomp_jump(c, 0x6a2774u); return;
}
__attribute__((noinline)) void fn_006a2774(X86 *RECOMP_CTX c) {
    {   /* 006a2774 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a2776 MOV ECX,EDI */
    {   /* 006a2778 CALL 0x747fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a277du);
        recomp_call(c, 0x747fe0u);
    }
    c->eip = 0x6a2778u; recomp_jump(c, 0x6a277du); return;
}
__attribute__((noinline)) void fn_006a277d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x80u);  /* 006a277d LEA ECX,dword ptr [ESP + 0x80] */
    {   /* 006a2784 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a2785 MOV ECX,EDI */
    wr8((c->r[4] + 0x1au), (uint8_t)((uint8_t)c->r[0]));  /* 006a2787 MOV byte ptr [ESP + 0x1a],AL */
    {   /* 006a278b CALL 0x748090 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2790u);
        recomp_call(c, 0x748090u);
    }
    c->eip = 0x6a278bu; recomp_jump(c, 0x6a2790u); return;
}
__attribute__((noinline)) void fn_006a2790(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x84u));  /* 006a2790 MOV EDX,dword ptr [ESP + 0x84] */
    c->r[6] = rd32((c->r[4] + 0x80u));  /* 006a2797 MOV ESI,dword ptr [ESP + 0x80] */
    c->eip = 0x6a2797u; recomp_jump(c, 0x6a279eu); return;
}
__attribute__((noinline)) void fn_006a279e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x4cu));  /* 006a279e MOV EBP,dword ptr [EDI + 0x4c] */
    {   /* 006a27a1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a27a3 TEST BX,BX */
        uint32_t r_ = ((uint16_t)c->r[3] & (uint16_t)c->r[3]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x160u), (uint32_t)(c->r[5]));  /* 006a27a6 MOV dword ptr [ESP + 0x160],EBP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 006a27ad MOV dword ptr [ESP + 0x38],EAX */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x6a27b1u; recomp_jump(c, 0x6a27d5u); return; }  /* 006a27b1 JA 0x6a27d5 */
    c->eip = 0x6a27b1u; recomp_jump(c, 0x6a27b3u); return;
}
__attribute__((noinline)) void fn_006a27b3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x16u))) & 0xffu);  /* 006a27b3 MOV AL,byte ptr [ESP + 0x16] */
    {   /* 006a27b7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a27b9u; recomp_jump(c, 0x6a27c2u); return; }  /* 006a27b9 JE 0x6a27c2 */
    c->eip = 0x6a27b9u; recomp_jump(c, 0x6a27bbu); return;
}
__attribute__((noinline)) void fn_006a27bb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 006a27bb MOV ECX,EDI */
    {   /* 006a27bd CALL 0x748050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a27c2u);
        recomp_call(c, 0x748050u);
    }
    c->eip = 0x6a27bdu; recomp_jump(c, 0x6a27c2u); return;
}
__attribute__((noinline)) void fn_006a27c2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x17u))) & 0xffu);  /* 006a27c2 MOV AL,byte ptr [ESP + 0x17] */
    {   /* 006a27c6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a27c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a27c8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a27c9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a27ca ADD ESP,0x300 */
        uint32_t a_ = c->r[4], b_ = 0x300u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a27d0 RET */
}
__attribute__((noinline)) void fn_006a27d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 006a27d1 MOV EAX,dword ptr [ESP + 0x38] */
    c->eip = 0x6a27d1u; recomp_jump(c, 0x6a27d5u); return;
}
__attribute__((noinline)) void fn_006a27d5(X86 *RECOMP_CTX c) {
    {   /* 006a27d5 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 006a27d7 MOVZX EAX,AX */
    if (c->eflags_zf) { c->eip = 0x6a27dau; recomp_jump(c, 0x6a27f4u); return; }  /* 006a27da JE 0x6a27f4 */
    c->eip = 0x6a27dau; recomp_jump(c, 0x6a27dcu); return;
}
__attribute__((noinline)) void fn_006a27dc(X86 *RECOMP_CTX c) {
    {   /* 006a27dc XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[5] + c->r[0] * 2u + 0x2u))) & 0xffffu);  /* 006a27de MOV DI,word ptr [EBP + EAX*0x2 + 0x2] */
    {   /* 006a27e3 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[5] + c->r[0] * 2u))) & 0xffffu);  /* 006a27e5 MOV CX,word ptr [EBP + EAX*0x2] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 006a27ea MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[1]));  /* 006a27ee MOV dword ptr [ESP + 0x50],ECX */
    c->eip = 0x6a27f2u; recomp_jump(c, 0x6a2810u); return;  /* 006a27f2 JMP 0x6a2810 */
}
__attribute__((noinline)) void fn_006a27f4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[5] + c->r[0] * 2u))) & 0xffffu);  /* 006a27f4 MOV CX,word ptr [EBP + EAX*0x2] */
    wr16((c->r[4] + 0x10u), (uint16_t)((uint16_t)c->r[1]));  /* 006a27f9 MOV word ptr [ESP + 0x10],CX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[5] + c->r[0] * 2u + 0x2u))) & 0xffffu);  /* 006a27fe MOV CX,word ptr [EBP + EAX*0x2 + 0x2] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006a2803 MOV EDI,dword ptr [ESP + 0x10] */
    wr16((c->r[4] + 0x50u), (uint16_t)((uint16_t)c->r[1]));  /* 006a2807 MOV word ptr [ESP + 0x50],CX */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 006a280c MOV ECX,dword ptr [ESP + 0x50] */
    c->eip = 0x6a280cu; recomp_jump(c, 0x6a2810u); return;
}
__attribute__((noinline)) void fn_006a2810(X86 *RECOMP_CTX c) {
    {   /* 006a2810 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a2812 CMP DI,CX */
        uint32_t a_ = (uint16_t)c->r[7], b_ = (uint16_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16((c->r[5] + c->r[0] * 2u + 0x4u))) & 0xffffu);  /* 006a2815 MOV BX,word ptr [EBP + EAX*0x2 + 0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 006a281a MOV dword ptr [ESP + 0x24],EBX */
    if (c->eflags_zf) { c->eip = 0x6a281eu; recomp_jump(c, 0x6a345eu); return; }  /* 006a281e JE 0x6a345e */
    c->eip = 0x6a281eu; recomp_jump(c, 0x6a2824u); return;
}
__attribute__((noinline)) void fn_006a2824(X86 *RECOMP_CTX c) {
    {   /* 006a2824 CMP CX,BX */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2827u; recomp_jump(c, 0x6a345eu); return; }  /* 006a2827 JE 0x6a345e */
    c->eip = 0x6a2827u; recomp_jump(c, 0x6a282du); return;
}
__attribute__((noinline)) void fn_006a282d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x98u));  /* 006a282d MOV EAX,dword ptr [ESP + 0x98] */
    {   /* 006a2834 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (uint32_t)((uint16_t)c->r[3]);  /* 006a2836 MOVZX EBX,BX */
    c->r[7] = (uint32_t)((uint16_t)c->r[7]);  /* 006a2839 MOVZX EDI,DI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 006a283c MOV dword ptr [ESP + 0x20],EBX */
    if (!c->eflags_zf) { c->eip = 0x6a2840u; recomp_jump(c, 0x6a28a1u); return; }  /* 006a2840 JNE 0x6a28a1 */
    c->eip = 0x6a2840u; recomp_jump(c, 0x6a2842u); return;
}
__attribute__((noinline)) void fn_006a2842(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 006a2842 MOV EAX,EDX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 006a2844 IMUL EAX,EDI */
    c->r[5] = rd32((c->r[0] + c->r[6]));  /* 006a2847 MOV EBP,dword ptr [EAX + ESI*0x1] */
    {   /* 006a284a ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[5]));  /* 006a284c MOV dword ptr [ESP + 0x3c],EBP */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 006a2850 MOV EBP,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 006a2853 MOV dword ptr [ESP + 0x40],EBP */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a2857 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 006a285a MOV dword ptr [ESP + 0x44],EAX */
    c->r[5] = (uint32_t)((uint16_t)c->r[1]);  /* 006a285e MOVZX EBP,CX */
    c->r[0] = c->r[2];  /* 006a2861 MOV EAX,EDX */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[3]);  /* 006a2863 IMUL EDX,EBX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[5]);  /* 006a2866 IMUL EAX,EBP */
    c->r[1] = rd32((c->r[0] + c->r[6]));  /* 006a2869 MOV ECX,dword ptr [EAX + ESI*0x1] */
    {   /* 006a286c ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[1]));  /* 006a286e MOV dword ptr [ESP + 0x74],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006a2872 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[1]));  /* 006a2875 MOV dword ptr [ESP + 0x78],ECX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a2879 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 006a287c ADD EDX,ESI */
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
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 006a287e MOV dword ptr [ESP + 0x7c],EAX */
    c->r[1] = rd32(c->r[2]);  /* 006a2882 MOV ECX,dword ptr [EDX] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[1]));  /* 006a2884 MOV dword ptr [ESP + 0x8c],ECX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 006a288b MOV EAX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[0]));  /* 006a288e MOV dword ptr [ESP + 0x90],EAX */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 006a2895 MOV ECX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[1]));  /* 006a2898 MOV dword ptr [ESP + 0x94],ECX */
    c->eip = 0x6a289fu; recomp_jump(c, 0x6a2903u); return;  /* 006a289f JMP 0x6a2903 */
}
__attribute__((noinline)) void fn_006a28a1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + c->r[7] * 2u);  /* 006a28a1 LEA EDX,dword ptr [EDI + EDI*0x2] */
    c->r[2] = (c->r[0] + c->r[2] * 4u);  /* 006a28a4 LEA EDX,dword ptr [EAX + EDX*0x4] */
    c->r[6] = rd32(c->r[2]);  /* 006a28a7 MOV ESI,dword ptr [EDX] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[6]));  /* 006a28a9 MOV dword ptr [ESP + 0x3c],ESI */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 006a28ad MOV ESI,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[6]));  /* 006a28b0 MOV dword ptr [ESP + 0x40],ESI */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 006a28b4 MOV EDX,dword ptr [EDX + 0x8] */
    c->r[5] = (uint32_t)((uint16_t)c->r[1]);  /* 006a28b7 MOVZX EBP,CX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 006a28ba MOV dword ptr [ESP + 0x44],EDX */
    c->r[1] = (c->r[5] + c->r[5] * 2u);  /* 006a28be LEA ECX,dword ptr [EBP + EBP*0x2] */
    c->r[2] = (c->r[0] + c->r[1] * 4u);  /* 006a28c2 LEA EDX,dword ptr [EAX + ECX*0x4] */
    c->r[0] = rd32(c->r[2]);  /* 006a28c5 MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[0]));  /* 006a28c7 MOV dword ptr [ESP + 0x74],EAX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 006a28cb MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[1]));  /* 006a28ce MOV dword ptr [ESP + 0x78],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 006a28d2 MOV EDX,dword ptr [EDX + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x98u));  /* 006a28d5 MOV ECX,dword ptr [ESP + 0x98] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 006a28dc MOV dword ptr [ESP + 0x7c],EDX */
    c->r[0] = (c->r[3] + c->r[3] * 2u);  /* 006a28e0 LEA EAX,dword ptr [EBX + EBX*0x2] */
    c->r[2] = (c->r[1] + c->r[0] * 4u);  /* 006a28e3 LEA EDX,dword ptr [ECX + EAX*0x4] */
    c->r[0] = rd32(c->r[2]);  /* 006a28e6 MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[0]));  /* 006a28e8 MOV dword ptr [ESP + 0x8c],EAX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 006a28ef MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[1]));  /* 006a28f2 MOV dword ptr [ESP + 0x90],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 006a28f9 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[2]));  /* 006a28fc MOV dword ptr [ESP + 0x94],EDX */
    c->eip = 0x6a28fcu; recomp_jump(c, 0x6a2903u); return;
}
__attribute__((noinline)) void fn_006a2903(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x31cu));  /* 006a2903 MOV EAX,dword ptr [ESP + 0x31c] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x10u))) & 0xffu);  /* 006a290a MOV CL,byte ptr [EAX + 0x10] */
    wr8((c->r[4] + 0x120u), (uint8_t)((uint8_t)c->r[1]));  /* 006a290d MOV byte ptr [ESP + 0x120],CL */
    c->r[2] = (c->r[4] + 0x1cu);  /* 006a2914 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 006a2918 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 006a2919 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 006a291d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x128u));  /* 006a291e MOV EAX,dword ptr [ESP + 0x128] */
    c->r[1] = (c->r[4] + 0x104u);  /* 006a2925 LEA ECX,dword ptr [ESP + 0x104] */
    {   /* 006a292c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xccu);  /* 006a292d LEA EDX,dword ptr [ESP + 0xcc] */
    {   /* 006a2934 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2935 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xa0u);  /* 006a2936 LEA ECX,dword ptr [ESP + 0xa0] */
    {   /* 006a293d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x8cu);  /* 006a293e LEA EDX,dword ptr [ESP + 0x8c] */
    {   /* 006a2945 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x58u);  /* 006a2946 LEA EAX,dword ptr [ESP + 0x58] */
    {   /* 006a294a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x204u);  /* 006a294b LEA ECX,dword ptr [ESP + 0x204] */
    {   /* 006a2952 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x214u);  /* 006a2953 LEA EDX,dword ptr [ESP + 0x214] */
    {   /* 006a295a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a295b CALL 0x6b5080 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2960u);
        recomp_call(c, 0x6b5080u);
    }
    c->eip = 0x6a295bu; recomp_jump(c, 0x6a2960u); return;
}
__attribute__((noinline)) void fn_006a2960(X86 *RECOMP_CTX c) {
    {   /* 006a2960 ADD ESP,0x28 */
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
    {   /* 006a2963 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2965u; recomp_jump(c, 0x6a3449u); return; }  /* 006a2965 JE 0x6a3449 */
    c->eip = 0x6a2965u; recomp_jump(c, 0x6a296bu); return;
}
__attribute__((noinline)) void fn_006a296b(X86 *RECOMP_CTX c) {
    {   /* 006a296b PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1bu), (uint8_t)(0x1u));  /* 006a296d MOV byte ptr [ESP + 0x1b],0x1 */
    {   /* 006a2972 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2977u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a2972u; recomp_jump(c, 0x6a2977u); return;
}
__attribute__((noinline)) void fn_006a2977(X86 *RECOMP_CTX c) {
    {   /* 006a2977 ADD ESP,0x4 */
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
    {   /* 006a297a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a297cu; recomp_jump(c, 0x6a2991u); return; }  /* 006a297c JE 0x6a2991 */
    c->eip = 0x6a297cu; recomp_jump(c, 0x6a297eu); return;
}
__attribute__((noinline)) void fn_006a297e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x320u));  /* 006a297e MOV ECX,dword ptr [ESP + 0x320] */
    {   /* 006a2985 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a2986 MOV ECX,EAX */
    {   /* 006a2988 CALL 0x6a25a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a298du);
        recomp_call(c, 0x6a25a0u);
    }
    c->eip = 0x6a2988u; recomp_jump(c, 0x6a298du); return;
}
__attribute__((noinline)) void fn_006a298d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006a298d MOV ESI,EAX */
    c->eip = 0x6a298fu; recomp_jump(c, 0x6a2993u); return;  /* 006a298f JMP 0x6a2993 */
}
__attribute__((noinline)) void fn_006a2991(X86 *RECOMP_CTX c) {
    {   /* 006a2991 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a2991u; recomp_jump(c, 0x6a2993u); return;
}
__attribute__((noinline)) void fn_006a2993(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x31cu));  /* 006a2993 MOV EDX,dword ptr [ESP + 0x31c] */
    {   /* 006a299a CMP dword ptr [EDX + 0xc],0x1 */
        uint32_t ad_ = (c->r[2] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x6a299eu; recomp_jump(c, 0x6a2a4bu); return; }  /* 006a299e JNE 0x6a2a4b */
    c->eip = 0x6a299eu; recomp_jump(c, 0x6a29a4u); return;
}
__attribute__((noinline)) void fn_006a29a4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xc0u);  /* 006a29a4 LEA EAX,dword ptr [ESP + 0xc0] */
    {   /* 006a29ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2e8u);  /* 006a29ac LEA ECX,dword ptr [ESP + 0x2e8] */
    {   /* 006a29b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x328u));  /* 006a29b4 MOV ECX,dword ptr [ESP + 0x328] */
    {   /* 006a29bb ADD ECX,0x14c */
        uint32_t a_ = c->r[1], b_ = 0x14cu;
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
    {   /* 006a29c1 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a29c6u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x6a29c1u; recomp_jump(c, 0x6a29c6u); return;
}
__attribute__((noinline)) void fn_006a29c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x320u));  /* 006a29c6 MOV ECX,dword ptr [ESP + 0x320] */
    fpush(c, (double)rdf32((c->r[1] + 0x17cu)));  /* 006a29cd FLD float ptr [ECX + 0x17c] */
    {   /* 006a29d3 ADD ECX,0x14c */
        uint32_t a_ = c->r[1], b_ = 0x14cu;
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
    fpush_st(c, 0);  /* 006a29d9 FLD ST0 */
    {   /* 006a29db FMUL float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 006a29dd FLD ST1 */
    {   /* 006a29df FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a29e2 FSTP float ptr [ESP + 0x1d0] */
        wrf32((c->r[4] + 0x1d0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006a29e9 FXCH ST0,ST1 */
    {   /* 006a29eb FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a29ee FSTP float ptr [ESP + 0x1d4] */
        wrf32((c->r[4] + 0x1d4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a29f5 FADD float ptr [ECX + 0x24] */
        double v_ = (double)rdf32((c->r[1] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a29f8 FSTP float ptr [ESP + 0xe4] */
        wrf32((c->r[4] + 0xe4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0xe4u));  /* 006a29ff MOV EDX,dword ptr [ESP + 0xe4] */
    fpush(c, (double)rdf32((c->r[4] + 0x1d0u)));  /* 006a2a06 FLD float ptr [ESP + 0x1d0] */
    wr32((c->r[4] + 0xc0u), (uint32_t)(c->r[2]));  /* 006a2a0d MOV dword ptr [ESP + 0xc0],EDX */
    {   /* 006a2a14 FADD float ptr [ECX + 0x28] */
        double v_ = (double)rdf32((c->r[1] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a2a17 FSTP float ptr [ESP + 0xe8] */
        wrf32((c->r[4] + 0xe8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0xe8u));  /* 006a2a1e MOV EAX,dword ptr [ESP + 0xe8] */
    fpush(c, (double)rdf32((c->r[4] + 0x1d4u)));  /* 006a2a25 FLD float ptr [ESP + 0x1d4] */
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[0]));  /* 006a2a2c MOV dword ptr [ESP + 0xc4],EAX */
    {   /* 006a2a33 FADD float ptr [ECX + 0x2c] */
        double v_ = (double)rdf32((c->r[1] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a2a36 FSTP float ptr [ESP + 0xec] */
        wrf32((c->r[4] + 0xecu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xecu));  /* 006a2a3d MOV ECX,dword ptr [ESP + 0xec] */
    wr32((c->r[4] + 0xc8u), (uint32_t)(c->r[1]));  /* 006a2a44 MOV dword ptr [ESP + 0xc8],ECX */
    c->eip = 0x6a2a44u; recomp_jump(c, 0x6a2a4bu); return;
}
__attribute__((noinline)) void fn_006a2a4b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xc0u));  /* 006a2a4b MOV EAX,dword ptr [ESP + 0xc0] */
    c->r[2] = (c->r[6] + 0x8u);  /* 006a2a52 LEA EDX,dword ptr [ESI + 0x8] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006a2a55 MOV dword ptr [EDX],EAX */
    c->r[1] = rd32((c->r[4] + 0xc4u));  /* 006a2a57 MOV ECX,dword ptr [ESP + 0xc4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006a2a5e MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32((c->r[4] + 0xc8u));  /* 006a2a61 MOV EAX,dword ptr [ESP + 0xc8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006a2a68 MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = rd32((c->r[4] + 0xfcu));  /* 006a2a6b MOV ECX,dword ptr [ESP + 0xfc] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[4] + 0x38u))) & 0xffffu);  /* 006a2a72 MOV DX,word ptr [ESP + 0x38] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x10u))) & 0xffffu);  /* 006a2a77 MOV AX,word ptr [ESP + 0x10] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[1]));  /* 006a2a7c MOV dword ptr [ESI + 0x14],ECX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[4] + 0x50u))) & 0xffffu);  /* 006a2a7f MOV CX,word ptr [ESP + 0x50] */
    wr16((c->r[6] + 0x18u), (uint16_t)((uint16_t)c->r[2]));  /* 006a2a84 MOV word ptr [ESI + 0x18],DX */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[4] + 0x24u))) & 0xffffu);  /* 006a2a88 MOV DX,word ptr [ESP + 0x24] */
    wr16((c->r[6] + 0x1au), (uint16_t)((uint16_t)c->r[0]));  /* 006a2a8d MOV word ptr [ESI + 0x1a],AX */
    c->r[0] = rd32((c->r[4] + 0x31cu));  /* 006a2a91 MOV EAX,dword ptr [ESP + 0x31c] */
    wr16((c->r[6] + 0x1cu), (uint16_t)((uint16_t)c->r[1]));  /* 006a2a98 MOV word ptr [ESI + 0x1c],CX */
    wr16((c->r[6] + 0x1eu), (uint16_t)((uint16_t)c->r[2]));  /* 006a2a9c MOV word ptr [ESI + 0x1e],DX */
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x2cu))) & 0xffu);  /* 006a2aa8 MOV CL,byte ptr [EAX + 0x2c] */
    {   /* 006a2aab TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a2aad FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 006a2ab3 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x6a2ab7u; recomp_jump(c, 0x6a2cdcu); return; }  /* 006a2ab7 JE 0x6a2cdc */
    c->eip = 0x6a2ab7u; recomp_jump(c, 0x6a2abdu); return;
}
__attribute__((noinline)) void fn_006a2abd(X86 *RECOMP_CTX c) {
    {   /* 006a2abd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0xd8u);  /* 006a2abf LEA ECX,dword ptr [ESP + 0xd8] */
    {   /* 006a2ac6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006a2ac7 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 006a2acb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xe0u), (uint32_t)(c->r[0]));  /* 006a2acc MOV dword ptr [ESP + 0xe0],EAX */
    wr32((c->r[4] + 0xe4u), (uint32_t)(c->r[0]));  /* 006a2ad3 MOV dword ptr [ESP + 0xe4],EAX */
    wr8((c->r[4] + 0xe8u), (uint8_t)((uint8_t)c->r[0]));  /* 006a2ada MOV byte ptr [ESP + 0xe8],AL */
    {   /* 006a2ae1 CALL 0x7483a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2ae6u);
        recomp_call(c, 0x7483a0u);
    }
    c->eip = 0x6a2ae1u; recomp_jump(c, 0x6a2ae6u); return;
}
__attribute__((noinline)) void fn_006a2ae6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xd8u));  /* 006a2ae6 MOV EDX,dword ptr [ESP + 0xd8] */
    {   /* 006a2aed TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2aefu; recomp_jump(c, 0x6a2c24u); return; }  /* 006a2aef JE 0x6a2c24 */
    c->eip = 0x6a2aefu; recomp_jump(c, 0x6a2af5u); return;
}
__attribute__((noinline)) void fn_006a2af5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xdcu));  /* 006a2af5 MOV ECX,dword ptr [ESP + 0xdc] */
    c->r[0] = c->r[1];  /* 006a2afc MOV EAX,ECX */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[5]);  /* 006a2afe IMUL ECX,EBP */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 006a2b01 IMUL EAX,EDI */
    {   /* 006a2b04 ADD ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 006a2b06 ADD EAX,EDX */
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
    c->r[2] = rd32((c->r[4] + 0xdcu));  /* 006a2b08 MOV EDX,dword ptr [ESP + 0xdc] */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[3]);  /* 006a2b0f IMUL EDX,EBX */
    {   /* 006a2b12 ADD EDX,dword ptr [ESP + 0xd8] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[4] + 0xd8u));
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
    c->r[3] = rd32(c->r[2]);  /* 006a2b19 MOV EBX,dword ptr [EDX] */
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 006a2b1b MOV EDX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 006a2b1e MOV dword ptr [ESP + 0x48],EBX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 006a2b22 MOV dword ptr [ESP + 0x4c],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 006a2b26 FLD float ptr [ESP + 0x48] */
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006a2b2a MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 006a2b2e FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a2b32 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 006a2b36 MOV EDX,dword ptr [ESP + 0x48] */
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 006a2b3a FLD float ptr [ESP + 0x4c] */
    wr32((c->r[4] + 0x10cu), (uint32_t)(c->r[2]));  /* 006a2b3e MOV dword ptr [ESP + 0x10c],EDX */
    {   /* 006a2b45 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a2b49 FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 006a2b4d MOV EDX,dword ptr [ESP + 0x4c] */
    wr32((c->r[4] + 0x110u), (uint32_t)(c->r[2]));  /* 006a2b51 MOV dword ptr [ESP + 0x110],EDX */
    c->r[2] = rd32(c->r[1]);  /* 006a2b58 MOV EDX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 006a2b5a MOV ECX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[2]));  /* 006a2b5d MOV dword ptr [ESP + 0x54],EDX */
    { const uint32_t left_ = rd32((c->r[4] + 0x54u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[1]));  /* 006a2b69 MOV dword ptr [ESP + 0x58],ECX */
    {   /* 006a2b6d FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x54u));  /* 006a2b71 MOV EDX,dword ptr [ESP + 0x54] */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 006a2b75 FLD float ptr [ESP + 0x58] */
    wr32((c->r[4] + 0x158u), (uint32_t)(c->r[2]));  /* 006a2b79 MOV dword ptr [ESP + 0x158],EDX */
    {   /* 006a2b80 FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32(c->r[0]);  /* 006a2b84 MOV EDX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 006a2b86 MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[2]));  /* 006a2b89 MOV dword ptr [ESP + 0x6c],EDX */
    {   /* 006a2b8d FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 006a2b91 MOV ECX,dword ptr [ESP + 0x58] */
    fpush(c, (double)rdf32((c->r[4] + 0x6cu)));  /* 006a2b95 FLD float ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[0]));  /* 006a2b99 MOV dword ptr [ESP + 0x70],EAX */
    {   /* 006a2b9d FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x15cu), (uint32_t)(c->r[1]));  /* 006a2ba1 MOV dword ptr [ESP + 0x15c],ECX */
    {   /* 006a2ba8 FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 006a2bac MOV ECX,dword ptr [ESP + 0x6c] */
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 006a2bb0 FLD float ptr [ESP + 0x70] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[1]));  /* 006a2bb4 MOV dword ptr [ESP + 0x64],ECX */
    {   /* 006a2bb8 FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a2bbc FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x70u));  /* 006a2bc0 MOV EDX,dword ptr [ESP + 0x70] */
    fpush(c, (double)rdf32((c->r[4] + 0x158u)));  /* 006a2bc4 FLD float ptr [ESP + 0x158] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[2]));  /* 006a2bcb MOV dword ptr [ESP + 0x68],EDX */
    {   /* 006a2bcf FADD float ptr [ESP + 0x64] */
        double v_ = (double)rdf32((c->r[4] + 0x64u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a2bd3 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 006a2bd7 MOV EAX,dword ptr [ESP + 0x64] */
    fpush(c, (double)rdf32((c->r[4] + 0x15cu)));  /* 006a2bdb FLD float ptr [ESP + 0x15c] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 006a2be2 MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 006a2be6 FADD float ptr [ESP + 0x68] */
        double v_ = (double)rdf32((c->r[4] + 0x68u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a2bea FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x68u));  /* 006a2bee MOV ECX,dword ptr [ESP + 0x68] */
    fpush(c, (double)rdf32((c->r[4] + 0x10cu)));  /* 006a2bf2 FLD float ptr [ESP + 0x10c] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 006a2bf9 MOV dword ptr [ESP + 0x60],ECX */
    {   /* 006a2bfd FADD float ptr [ESP + 0x5c] */
        double v_ = (double)rdf32((c->r[4] + 0x5cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a2c01 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x5cu));  /* 006a2c05 MOV EDX,dword ptr [ESP + 0x5c] */
    fpush(c, (double)rdf32((c->r[4] + 0x110u)));  /* 006a2c09 FLD float ptr [ESP + 0x110] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 006a2c10 MOV dword ptr [ESI + 0x20],EDX */
    {   /* 006a2c13 FADD float ptr [ESP + 0x60] */
        double v_ = (double)rdf32((c->r[4] + 0x60u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a2c17 FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 006a2c1b MOV EAX,dword ptr [ESP + 0x60] */
    c->eip = 0x6a2c1fu; recomp_jump(c, 0x6a2ceau); return;  /* 006a2c1f JMP 0x6a2cea */
}
__attribute__((noinline)) void fn_006a2c24(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x320u));  /* 006a2c24 MOV ECX,dword ptr [ESP + 0x320] */
    c->r[2] = rd32((c->r[1] + 0x208u));  /* 006a2c2b MOV EDX,dword ptr [ECX + 0x208] */
    c->r[0] = rd32((c->r[2] + 0x28u));  /* 006a2c31 MOV EAX,dword ptr [EDX + 0x28] */
    {   /* 006a2c34 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 006a2c36 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x6a2c3au; recomp_jump(c, 0x6a2cc9u); return; }  /* 006a2c3a JE 0x6a2cc9 */
    c->eip = 0x6a2c3au; recomp_jump(c, 0x6a2c40u); return;
}
__attribute__((noinline)) void fn_006a2c40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 006a2c40 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[0] = (c->r[0] + c->r[3] * 8u);  /* 006a2c44 LEA EAX,dword ptr [EAX + EBX*0x8] */
    {   /* 006a2c47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2c48 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x23cu);  /* 006a2c49 LEA EDX,dword ptr [ESP + 0x23c] */
    {   /* 006a2c50 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2c51 CALL 0x6a2530 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2c56u);
        recomp_call(c, 0x6a2530u);
    }
    c->eip = 0x6a2c51u; recomp_jump(c, 0x6a2c56u); return;
}
__attribute__((noinline)) void fn_006a2c56(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006a2c56 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 006a2c5a ADD ESP,0xc */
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
    {   /* 006a2c5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x180u);  /* 006a2c5e LEA EAX,dword ptr [ESP + 0x180] */
    {   /* 006a2c65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006a2c66 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = (c->r[1] + c->r[5] * 8u);  /* 006a2c6a LEA EDX,dword ptr [ECX + EBP*0x8] */
    {   /* 006a2c6d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2c6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x274u);  /* 006a2c6f LEA ECX,dword ptr [ESP + 0x274] */
    {   /* 006a2c76 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2c77 CALL 0x6a2530 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2c7cu);
        recomp_call(c, 0x6a2530u);
    }
    c->eip = 0x6a2c77u; recomp_jump(c, 0x6a2c7cu); return;
}
__attribute__((noinline)) void fn_006a2c7c(X86 *RECOMP_CTX c) {
    {   /* 006a2c7c ADD ESP,0xc */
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
    {   /* 006a2c7f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 006a2c80 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[2] = (c->r[4] + 0x288u);  /* 006a2c84 LEA EDX,dword ptr [ESP + 0x288] */
    {   /* 006a2c8b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006a2c8c MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[0] + c->r[7] * 8u);  /* 006a2c90 LEA ECX,dword ptr [EAX + EDI*0x8] */
    {   /* 006a2c93 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2c94 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x264u);  /* 006a2c95 LEA EAX,dword ptr [ESP + 0x264] */
    {   /* 006a2c9c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2c9d CALL 0x6a2530 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2ca2u);
        recomp_call(c, 0x6a2530u);
    }
    c->eip = 0x6a2c9du; recomp_jump(c, 0x6a2ca2u); return;
}
__attribute__((noinline)) void fn_006a2ca2(X86 *RECOMP_CTX c) {
    {   /* 006a2ca2 ADD ESP,0xc */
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
    c->r[1] = c->r[0];  /* 006a2ca5 MOV ECX,EAX */
    {   /* 006a2ca7 CALL 0x6a24f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2cacu);
        recomp_call(c, 0x6a24f0u);
    }
    c->eip = 0x6a2ca7u; recomp_jump(c, 0x6a2cacu); return;
}
__attribute__((noinline)) void fn_006a2cac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a2cac MOV ECX,EAX */
    {   /* 006a2cae CALL 0x6a24f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2cb3u);
        recomp_call(c, 0x6a24f0u);
    }
    c->eip = 0x6a2caeu; recomp_jump(c, 0x6a2cb3u); return;
}
__attribute__((noinline)) void fn_006a2cb3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x17cu));  /* 006a2cb3 MOV ECX,dword ptr [ESP + 0x17c] */
    c->r[2] = rd32((c->r[4] + 0x180u));  /* 006a2cba MOV EDX,dword ptr [ESP + 0x180] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 006a2cc1 MOV dword ptr [ESI + 0x20],ECX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[2]));  /* 006a2cc4 MOV dword ptr [ESI + 0x24],EDX */
    c->eip = 0x6a2cc7u; recomp_jump(c, 0x6a2cedu); return;  /* 006a2cc7 JMP 0x6a2ced */
}
__attribute__((noinline)) void fn_006a2cc9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4931cu);  /* 006a2cc9 MOV EAX,dword ptr [0xb4931c] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 006a2cce MOV dword ptr [ESI + 0x20],EAX */
    c->r[1] = rd32(0xb49320u);  /* 006a2cd1 MOV ECX,dword ptr [0xb49320] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[1]));  /* 006a2cd7 MOV dword ptr [ESI + 0x24],ECX */
    c->eip = 0x6a2cdau; recomp_jump(c, 0x6a2cedu); return;  /* 006a2cda JMP 0x6a2ced */
}
__attribute__((noinline)) void fn_006a2cdc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4931cu);  /* 006a2cdc MOV EDX,dword ptr [0xb4931c] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 006a2ce2 MOV dword ptr [ESI + 0x20],EDX */
    c->r[0] = rd32(0xb49320u);  /* 006a2ce5 MOV EAX,dword ptr [0xb49320] */
    c->eip = 0x6a2ce5u; recomp_jump(c, 0x6a2ceau); return;
}
__attribute__((noinline)) void fn_006a2cea(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 006a2cea MOV dword ptr [ESI + 0x24],EAX */
    c->eip = 0x6a2ceau; recomp_jump(c, 0x6a2cedu); return;
}
__attribute__((noinline)) void fn_006a2ced(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x31cu));  /* 006a2ced MOV ECX,dword ptr [ESP + 0x31c] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x2du))) & 0xffu);  /* 006a2cf4 MOV AL,byte ptr [ECX + 0x2d] */
    {   /* 006a2cf7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2cf9u; recomp_jump(c, 0x6a315cu); return; }  /* 006a2cf9 JE 0x6a315c */
    c->eip = 0x6a2cf9u; recomp_jump(c, 0x6a2cffu); return;
}
__attribute__((noinline)) void fn_006a2cff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 006a2cff MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 006a2d03 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[4] + 0xb4u);  /* 006a2d05 LEA EDX,dword ptr [ESP + 0xb4] */
    {   /* 006a2d0c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb8u), (uint32_t)(c->r[0]));  /* 006a2d0d MOV dword ptr [ESP + 0xb8],EAX */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[0]));  /* 006a2d14 MOV dword ptr [ESP + 0xbc],EAX */
    wr8((c->r[4] + 0xc0u), (uint8_t)((uint8_t)c->r[0]));  /* 006a2d1b MOV byte ptr [ESP + 0xc0],AL */
    {   /* 006a2d22 CALL 0x748230 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2d27u);
        recomp_call(c, 0x748230u);
    }
    c->eip = 0x6a2d22u; recomp_jump(c, 0x6a2d27u); return;
}
__attribute__((noinline)) void fn_006a2d27(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xb4u));  /* 006a2d27 MOV EDX,dword ptr [ESP + 0xb4] */
    {   /* 006a2d2e TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2d30u; recomp_jump(c, 0x6a2eb3u); return; }  /* 006a2d30 JE 0x6a2eb3 */
    c->eip = 0x6a2d30u; recomp_jump(c, 0x6a2d36u); return;
}
__attribute__((noinline)) void fn_006a2d36(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xb8u));  /* 006a2d36 MOV ECX,dword ptr [ESP + 0xb8] */
    c->r[0] = c->r[1];  /* 006a2d3d MOV EAX,ECX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 006a2d3f IMUL EAX,EDI */
    {   /* 006a2d42 ADD EAX,EDX */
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
    c->r[2] = rd32(c->r[0]);  /* 006a2d44 MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0x100u), (uint32_t)(c->r[2]));  /* 006a2d46 MOV dword ptr [ESP + 0x100],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a2d4d MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a2d50 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[0]));  /* 006a2d53 MOV dword ptr [ESP + 0x108],EAX */
    c->r[0] = c->r[1];  /* 006a2d5a MOV EAX,ECX */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[3]);  /* 006a2d5c IMUL ECX,EBX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[5]);  /* 006a2d5f IMUL EAX,EBP */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[2]));  /* 006a2d62 MOV dword ptr [ESP + 0x104],EDX */
    {   /* 006a2d69 ADD EAX,dword ptr [ESP + 0xb4] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0xb4u));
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
    c->r[2] = rd32(c->r[0]);  /* 006a2d70 MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0xf0u), (uint32_t)(c->r[2]));  /* 006a2d72 MOV dword ptr [ESP + 0xf0],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a2d79 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a2d7c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0xf8u), (uint32_t)(c->r[0]));  /* 006a2d7f MOV dword ptr [ESP + 0xf8],EAX */
    {   /* 006a2d86 ADD ECX,dword ptr [ESP + 0xb4] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[4] + 0xb4u));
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
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006a2d8d MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0xf4u), (uint32_t)(c->r[2]));  /* 006a2d90 MOV dword ptr [ESP + 0xf4],EDX */
    c->r[2] = rd32(c->r[1]);  /* 006a2d97 MOV EDX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006a2d99 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x140u), (uint32_t)(c->r[2]));  /* 006a2d9c MOV dword ptr [ESP + 0x140],EDX */
    wr32((c->r[4] + 0x144u), (uint32_t)(c->r[0]));  /* 006a2da3 MOV dword ptr [ESP + 0x144],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x140u)));  /* 006a2daa FLD float ptr [ESP + 0x140] */
    wr32((c->r[4] + 0x148u), (uint32_t)(c->r[1]));  /* 006a2db1 MOV dword ptr [ESP + 0x148],ECX */
    {   /* 006a2db8 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x144u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x148u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a2dd2 FSTP float ptr [ESP + 0x1e0] */
        wrf32((c->r[4] + 0x1e0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xf0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xf4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xf8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a2dfa FSTP float ptr [ESP + 0x230] */
        wrf32((c->r[4] + 0x230u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x100u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x104u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a2e17 FSTP float ptr [ESP + 0x1c4] */
        wrf32((c->r[4] + 0x1c4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x108u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a2e29 FSTP float ptr [ESP + 0x1c8] */
        wrf32((c->r[4] + 0x1c8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 006a2e30 FADD ST2 */
    {   /* 006a2e32 FSTP float ptr [ESP + 0x1fc] */
        wrf32((c->r[4] + 0x1fcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1c4u)));  /* 006a2e39 FLD float ptr [ESP + 0x1c4] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006a2e40 FADD ST1 */
    {   /* 006a2e42 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 006a2e44 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1c8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x230u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a2e54 FSTP float ptr [ESP + 0x204] */
        wrf32((c->r[4] + 0x204u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1fcu)));  /* 006a2e5b FLD float ptr [ESP + 0x1fc] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 3)));  /* 006a2e62 FADD ST3 */
    {   /* 006a2e64 FSTP float ptr [ESP + 0x114] */
        wrf32((c->r[4] + 0x114u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x114u));  /* 006a2e6b MOV EDX,dword ptr [ESP + 0x114] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 006a2e72 MOV dword ptr [ESP + 0x2c],EDX */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006a2e76 FADD ST1 */
    {   /* 006a2e78 FSTP float ptr [ESP + 0x118] */
        wrf32((c->r[4] + 0x118u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x118u));  /* 006a2e7f MOV EAX,dword ptr [ESP + 0x118] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 006a2e86 MOV dword ptr [ESP + 0x30],EAX */
    fdrop(c);  /* 006a2e8a FSTP ST0 */
    fdrop(c);  /* 006a2e8c FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x204u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1e0u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a2e9c FSTP float ptr [ESP + 0x11c] */
        wrf32((c->r[4] + 0x11cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x11cu));  /* 006a2ea3 MOV ECX,dword ptr [ESP + 0x11c] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 006a2eaa MOV dword ptr [ESP + 0x34],ECX */
    c->eip = 0x6a2eaeu; recomp_jump(c, 0x6a30f8u); return;  /* 006a2eae JMP 0x6a30f8 */
}
__attribute__((noinline)) void fn_006a2eb3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x31cu));  /* 006a2eb3 MOV EDX,dword ptr [ESP + 0x31c] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[2] + 0x2eu))) & 0xffu);  /* 006a2eba MOV AL,byte ptr [EDX + 0x2e] */
    {   /* 006a2ebd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a2ebfu; recomp_jump(c, 0x6a2fb1u); return; }  /* 006a2ebf JE 0x6a2fb1 */
    c->eip = 0x6a2ebfu; recomp_jump(c, 0x6a2ec5u); return;
}
__attribute__((noinline)) void fn_006a2ec5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x320u));  /* 006a2ec5 MOV EAX,dword ptr [ESP + 0x320] */
    c->r[1] = rd32((c->r[0] + 0x208u));  /* 006a2ecc MOV ECX,dword ptr [EAX + 0x208] */
    c->r[0] = rd32((c->r[1] + 0x20u));  /* 006a2ed2 MOV EAX,dword ptr [ECX + 0x20] */
    {   /* 006a2ed5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 006a2ed7 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x6a2edbu; recomp_jump(c, 0x6a2fb1u); return; }  /* 006a2edb JE 0x6a2fb1 */
    c->eip = 0x6a2edbu; recomp_jump(c, 0x6a2ee1u); return;
}
__attribute__((noinline)) void fn_006a2ee1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006a2ee1 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = (c->r[5] + c->r[5] * 2u);  /* 006a2ee5 LEA EDX,dword ptr [EBP + EBP*0x2] */
    c->r[0] = (c->r[0] + c->r[2] * 4u);  /* 006a2ee9 LEA EAX,dword ptr [EAX + EDX*0x4] */
    {   /* 006a2eec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2eed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2e0u);  /* 006a2eee LEA EDX,dword ptr [ESP + 0x2e0] */
    {   /* 006a2ef5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2ef6 CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2efbu);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x6a2ef6u; recomp_jump(c, 0x6a2efbu); return;
}
__attribute__((noinline)) void fn_006a2efb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006a2efb MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 006a2eff MOV dword ptr [ESP + 0x30],EAX */
    c->r[0] = (c->r[7] + c->r[7] * 2u);  /* 006a2f03 LEA EAX,dword ptr [EDI + EDI*0x2] */
    c->r[2] = (c->r[1] + c->r[0] * 4u);  /* 006a2f06 LEA EDX,dword ptr [ECX + EAX*0x4] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006a2f09 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 006a2f0d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2f0e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2d4u);  /* 006a2f0f LEA ECX,dword ptr [ESP + 0x2d4] */
    {   /* 006a2f16 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2f17 CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2f1cu);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x6a2f17u; recomp_jump(c, 0x6a2f1cu); return;
}
__attribute__((noinline)) void fn_006a2f1c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[0]));  /* 006a2f1c FLD float ptr [EAX] */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 006a2f1e MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 006a2f22 FADD float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[2] = (c->r[3] + c->r[3] * 2u);  /* 006a2f24 LEA EDX,dword ptr [EBX + EBX*0x2] */
    {   /* 006a2f27 FSTP float ptr [ESP + 0x13c] */
        wrf32((c->r[4] + 0x13cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a2f34 FSTP float ptr [ESP + 0x140] */
        wrf32((c->r[4] + 0x140u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 006a2f41 MOV EAX,dword ptr [ESP + 0x38] */
    c->r[1] = (c->r[0] + c->r[2] * 4u);  /* 006a2f45 LEA ECX,dword ptr [EAX + EDX*0x4] */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 006a2f48 MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 006a2f4c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2f4d FSTP float ptr [ESP + 0x148] */
        wrf32((c->r[4] + 0x148u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a2f54 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2ecu);  /* 006a2f55 LEA EAX,dword ptr [ESP + 0x2ec] */
    {   /* 006a2f5c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a2f5d CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a2f62u);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x6a2f5du; recomp_jump(c, 0x6a2f62u); return;
}
__attribute__((noinline)) void fn_006a2f62(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x148u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a2f6b ADD ESP,0x24 */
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
    {   /* 006a2f6e FSTP float ptr [ESP + 0x134] */
        wrf32((c->r[4] + 0x134u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x134u));  /* 006a2f75 MOV ECX,dword ptr [ESP + 0x134] */
    { const uint32_t left_ = rd32((c->r[4] + 0x128u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a2f86 FSTP float ptr [ESP + 0x138] */
        wrf32((c->r[4] + 0x138u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x138u));  /* 006a2f8d MOV EDX,dword ptr [ESP + 0x138] */
    { const uint32_t left_ = rd32((c->r[4] + 0x12cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a2f9e FSTP float ptr [ESP + 0x13c] */
        wrf32((c->r[4] + 0x13cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x13cu));  /* 006a2fa5 MOV EAX,dword ptr [ESP + 0x13c] */
    c->eip = 0x6a2facu; recomp_jump(c, 0x6a30ecu); return;  /* 006a2fac JMP 0x6a30ec */
}
__attribute__((noinline)) void fn_006a2fb1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x74u)));  /* 006a2fb1 FLD float ptr [ESP + 0x74] */
    {   /* 006a2fb5 FSUB float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a2fb9 FSTP float ptr [ESP + 0x14c] */
        wrf32((c->r[4] + 0x14cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x14cu));  /* 006a2fc0 MOV ECX,dword ptr [ESP + 0x14c] */
    fpush(c, (double)rdf32((c->r[4] + 0x78u)));  /* 006a2fc7 FLD float ptr [ESP + 0x78] */
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[1]));  /* 006a2fcb MOV dword ptr [ESP + 0x9c],ECX */
    {   /* 006a2fd2 FSUB float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a2fd6 FSTP float ptr [ESP + 0x150] */
        wrf32((c->r[4] + 0x150u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x150u));  /* 006a2fdd MOV EDX,dword ptr [ESP + 0x150] */
    fpush(c, (double)rdf32((c->r[4] + 0x7cu)));  /* 006a2fe4 FLD float ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[2]));  /* 006a2fe8 MOV dword ptr [ESP + 0xa0],EDX */
    {   /* 006a2fef FSUB float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a2ff3 FSTP float ptr [ESP + 0x154] */
        wrf32((c->r[4] + 0x154u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x154u));  /* 006a2ffa MOV EAX,dword ptr [ESP + 0x154] */
    fpush(c, (double)rdf32((c->r[4] + 0x8cu)));  /* 006a3001 FLD float ptr [ESP + 0x8c] */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 006a3008 MOV dword ptr [ESP + 0xa4],EAX */
    {   /* 006a300f FSUB float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a3013 FSTP float ptr [ESP + 0x170] */
        wrf32((c->r[4] + 0x170u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x170u));  /* 006a301a MOV ECX,dword ptr [ESP + 0x170] */
    fpush(c, (double)rdf32((c->r[4] + 0x90u)));  /* 006a3021 FLD float ptr [ESP + 0x90] */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[1]));  /* 006a3028 MOV dword ptr [ESP + 0xa8],ECX */
    {   /* 006a302f FSUB float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a3033 FSTP float ptr [ESP + 0x174] */
        wrf32((c->r[4] + 0x174u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x174u));  /* 006a303a MOV EDX,dword ptr [ESP + 0x174] */
    fpush(c, (double)rdf32((c->r[4] + 0x94u)));  /* 006a3041 FLD float ptr [ESP + 0x94] */
    wr32((c->r[4] + 0xacu), (uint32_t)(c->r[2]));  /* 006a3048 MOV dword ptr [ESP + 0xac],EDX */
    {   /* 006a304f FSUB float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a3053 FSTP float ptr [ESP + 0x178] */
        wrf32((c->r[4] + 0x178u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x178u));  /* 006a305a MOV EAX,dword ptr [ESP + 0x178] */
    wr32((c->r[4] + 0xb0u), (uint32_t)(c->r[0]));  /* 006a3061 MOV dword ptr [ESP + 0xb0],EAX */
    { const uint32_t left_ = rd32((c->r[4] + 0xb0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xa0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xacu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a3084 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a3086 FSTP float ptr [ESP + 0x164] */
        wrf32((c->r[4] + 0x164u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x164u));  /* 006a308d MOV ECX,dword ptr [ESP + 0x164] */
    { const uint32_t left_ = rd32((c->r[4] + 0xa4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xa8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xb0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x9cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a30b0 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a30b2 FSTP float ptr [ESP + 0x168] */
        wrf32((c->r[4] + 0x168u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x168u));  /* 006a30b9 MOV EDX,dword ptr [ESP + 0x168] */
    { const uint32_t left_ = rd32((c->r[4] + 0xacu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x9cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xa0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xa8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a30dc FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a30de FSTP float ptr [ESP + 0x16c] */
        wrf32((c->r[4] + 0x16cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x16cu));  /* 006a30e5 MOV EAX,dword ptr [ESP + 0x16c] */
    c->eip = 0x6a30e5u; recomp_jump(c, 0x6a30ecu); return;
}
__attribute__((noinline)) void fn_006a30ec(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 006a30ec MOV dword ptr [ESP + 0x2c],ECX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 006a30f0 MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 006a30f4 MOV dword ptr [ESP + 0x34],EAX */
    c->eip = 0x6a30f4u; recomp_jump(c, 0x6a30f8u); return;
}
__attribute__((noinline)) void fn_006a30f8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2cu);  /* 006a30f8 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 006a30fc CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3101u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x6a30fcu; recomp_jump(c, 0x6a3101u); return;
}
__attribute__((noinline)) void fn_006a3101(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006a3101 FSTP ST0 */
    c->r[1] = rd32((c->r[4] + 0x31cu));  /* 006a3103 MOV ECX,dword ptr [ESP + 0x31c] */
    {   /* 006a310a CMP dword ptr [ECX + 0xc],0x1 */
        uint32_t ad_ = (c->r[1] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x6a310eu; recomp_jump(c, 0x6a3143u); return; }  /* 006a310e JNE 0x6a3143 */
    c->eip = 0x6a310eu; recomp_jump(c, 0x6a3110u); return;
}
__attribute__((noinline)) void fn_006a3110(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x320u));  /* 006a3110 MOV ECX,dword ptr [ESP + 0x320] */
    c->r[2] = (c->r[4] + 0x2cu);  /* 006a3117 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 006a311b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2b8u);  /* 006a311c LEA EAX,dword ptr [ESP + 0x2b8] */
    {   /* 006a3123 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a3124 ADD ECX,0x14c */
        uint32_t a_ = c->r[1], b_ = 0x14cu;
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
    {   /* 006a312a CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a312fu);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x6a312au; recomp_jump(c, 0x6a312fu); return;
}
__attribute__((noinline)) void fn_006a312f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006a312f MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 006a3131 MOV dword ptr [ESP + 0x2c],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a3135 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 006a3138 MOV dword ptr [ESP + 0x30],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a313c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 006a313f MOV dword ptr [ESP + 0x34],EAX */
    c->eip = 0x6a313fu; recomp_jump(c, 0x6a3143u); return;
}
__attribute__((noinline)) void fn_006a3143(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 006a3143 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 006a3147 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = (c->r[6] + 0x28u);  /* 006a314b LEA ECX,dword ptr [ESI + 0x28] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006a314e MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 006a3150 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 006a3154 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006a3157 MOV dword ptr [ECX + 0x8],EDX */
    c->eip = 0x6a315au; recomp_jump(c, 0x6a3179u); return;  /* 006a315a JMP 0x6a3179 */
}
__attribute__((noinline)) void fn_006a315c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb482d0u);  /* 006a315c MOV ECX,dword ptr [0xb482d0] */
    c->r[0] = (c->r[6] + 0x28u);  /* 006a3162 LEA EAX,dword ptr [ESI + 0x28] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006a3165 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb482d4u);  /* 006a3167 MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006a316d MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb482d8u);  /* 006a3170 MOV ECX,dword ptr [0xb482d8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006a3176 MOV dword ptr [EAX + 0x8],ECX */
    c->eip = 0x6a3176u; recomp_jump(c, 0x6a3179u); return;
}
__attribute__((noinline)) void fn_006a3179(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x31cu));  /* 006a3179 MOV EDX,dword ptr [ESP + 0x31c] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[2] + 0x2fu))) & 0xffu);  /* 006a3180 MOV AL,byte ptr [EDX + 0x2f] */
    {   /* 006a3183 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a3185u; recomp_jump(c, 0x6a33f6u); return; }  /* 006a3185 JE 0x6a33f6 */
    c->eip = 0x6a3185u; recomp_jump(c, 0x6a318bu); return;
}
__attribute__((noinline)) void fn_006a318b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 006a318b MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 006a318f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xccu), (uint32_t)(c->r[0]));  /* 006a3191 MOV dword ptr [ESP + 0xcc],EAX */
    wr32((c->r[4] + 0xd0u), (uint32_t)(c->r[0]));  /* 006a3198 MOV dword ptr [ESP + 0xd0],EAX */
    wr8((c->r[4] + 0xd4u), (uint8_t)((uint8_t)c->r[0]));  /* 006a319f MOV byte ptr [ESP + 0xd4],AL */
    c->r[0] = (c->r[4] + 0xccu);  /* 006a31a6 LEA EAX,dword ptr [ESP + 0xcc] */
    {   /* 006a31ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a31ae CALL 0x7482e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a31b3u);
        recomp_call(c, 0x7482e0u);
    }
    c->eip = 0x6a31aeu; recomp_jump(c, 0x6a31b3u); return;
}
__attribute__((noinline)) void fn_006a31b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xccu));  /* 006a31b3 MOV EAX,dword ptr [ESP + 0xcc] */
    {   /* 006a31ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a31bcu; recomp_jump(c, 0x6a332fu); return; }  /* 006a31bc JE 0x6a332f */
    c->eip = 0x6a31bcu; recomp_jump(c, 0x6a31c2u); return;
}
__attribute__((noinline)) void fn_006a31c2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x194u);  /* 006a31c2 LEA ECX,dword ptr [ESP + 0x194] */
    {   /* 006a31c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a31ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xd4u);  /* 006a31cb LEA ECX,dword ptr [ESP + 0xd4] */
    wr32((c->r[4] + 0x19cu), (uint32_t)(0x0u));  /* 006a31d2 MOV dword ptr [ESP + 0x19c],0x0 */
    wr32((c->r[4] + 0x1a0u), (uint32_t)(0x0u));  /* 006a31dd MOV dword ptr [ESP + 0x1a0],0x0 */
    wr32((c->r[4] + 0x1a4u), (uint32_t)(0x0u));  /* 006a31e8 MOV dword ptr [ESP + 0x1a4],0x0 */
    wr32((c->r[4] + 0x1a8u), (uint32_t)(0x0u));  /* 006a31f3 MOV dword ptr [ESP + 0x1a8],0x0 */
    wr32((c->r[4] + 0x1acu), (uint32_t)(0x0u));  /* 006a31fe MOV dword ptr [ESP + 0x1ac],0x0 */
    wr32((c->r[4] + 0x1b0u), (uint32_t)(0x0u));  /* 006a3209 MOV dword ptr [ESP + 0x1b0],0x0 */
    wr32((c->r[4] + 0x1b4u), (uint32_t)(0x0u));  /* 006a3214 MOV dword ptr [ESP + 0x1b4],0x0 */
    wr32((c->r[4] + 0x1b8u), (uint32_t)(0x0u));  /* 006a321f MOV dword ptr [ESP + 0x1b8],0x0 */
    wr32((c->r[4] + 0x18cu), (uint32_t)(0x0u));  /* 006a322a MOV dword ptr [ESP + 0x18c],0x0 */
    wr32((c->r[4] + 0x190u), (uint32_t)(0x0u));  /* 006a3235 MOV dword ptr [ESP + 0x190],0x0 */
    wr32((c->r[4] + 0x194u), (uint32_t)(0x0u));  /* 006a3240 MOV dword ptr [ESP + 0x194],0x0 */
    wr32((c->r[4] + 0x198u), (uint32_t)(0x0u));  /* 006a324b MOV dword ptr [ESP + 0x198],0x0 */
    {   /* 006a3256 CALL 0x4b7510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a325bu);
        recomp_call(c, 0x4b7510u);
    }
    c->eip = 0x6a3256u; recomp_jump(c, 0x6a325bu); return;
}
__attribute__((noinline)) void fn_006a325b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1a4u);  /* 006a325b LEA EDX,dword ptr [ESP + 0x1a4] */
    {   /* 006a3262 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a3263 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xd4u);  /* 006a3264 LEA ECX,dword ptr [ESP + 0xd4] */
    {   /* 006a326b CALL 0x4b7510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3270u);
        recomp_call(c, 0x4b7510u);
    }
    c->eip = 0x6a326bu; recomp_jump(c, 0x6a3270u); return;
}
__attribute__((noinline)) void fn_006a3270(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x184u);  /* 006a3270 LEA EAX,dword ptr [ESP + 0x184] */
    {   /* 006a3277 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a3278 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xd4u);  /* 006a3279 LEA ECX,dword ptr [ESP + 0xd4] */
    {   /* 006a3280 CALL 0x4b7510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3285u);
        recomp_call(c, 0x4b7510u);
    }
    c->eip = 0x6a3280u; recomp_jump(c, 0x6a3285u); return;
}
__attribute__((noinline)) void fn_006a3285(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 006a3285 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 006a3289 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x240u);  /* 006a328a LEA EDX,dword ptr [ESP + 0x240] */
    {   /* 006a3291 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18cu);  /* 006a3292 LEA ECX,dword ptr [ESP + 0x18c] */
    {   /* 006a3299 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a329eu);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a3299u; recomp_jump(c, 0x6a329eu); return;
}
__attribute__((noinline)) void fn_006a329e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006a329e MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 006a32a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x258u);  /* 006a32a3 LEA ECX,dword ptr [ESP + 0x258] */
    {   /* 006a32aa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1acu);  /* 006a32ab LEA ECX,dword ptr [ESP + 0x1ac] */
    {   /* 006a32b2 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a32b7u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a32b2u; recomp_jump(c, 0x6a32b7u); return;
}
__attribute__((noinline)) void fn_006a32b7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006a32b7 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 006a32bb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x270u);  /* 006a32bc LEA EAX,dword ptr [ESP + 0x270] */
    {   /* 006a32c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x19cu);  /* 006a32c4 LEA ECX,dword ptr [ESP + 0x19c] */
    {   /* 006a32cb CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a32d0u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a32cbu; recomp_jump(c, 0x6a32d0u); return;
}
__attribute__((noinline)) void fn_006a32d0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x23cu);  /* 006a32d0 LEA ECX,dword ptr [ESP + 0x23c] */
    {   /* 006a32d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x21cu);  /* 006a32d8 LEA EDX,dword ptr [ESP + 0x21c] */
    {   /* 006a32df PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x25cu);  /* 006a32e0 LEA EAX,dword ptr [ESP + 0x25c] */
    {   /* 006a32e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2fcu);  /* 006a32e8 LEA ECX,dword ptr [ESP + 0x2fc] */
    {   /* 006a32ef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x27cu);  /* 006a32f0 LEA ECX,dword ptr [ESP + 0x27c] */
    {   /* 006a32f7 CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a32fcu);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a32f7u; recomp_jump(c, 0x6a32fcu); return;
}
__attribute__((noinline)) void fn_006a32fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a32fc MOV ECX,EAX */
    {   /* 006a32fe CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3303u);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a32feu; recomp_jump(c, 0x6a3303u); return;
}
__attribute__((noinline)) void fn_006a3303(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x218u));  /* 006a3303 MOV EAX,dword ptr [ESP + 0x218] */
    c->r[1] = rd32((c->r[4] + 0x21cu));  /* 006a330a MOV ECX,dword ptr [ESP + 0x21c] */
    c->r[2] = (c->r[6] + 0x34u);  /* 006a3311 LEA EDX,dword ptr [ESI + 0x34] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006a3314 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x220u));  /* 006a3316 MOV EAX,dword ptr [ESP + 0x220] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006a331d MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x224u));  /* 006a3320 MOV ECX,dword ptr [ESP + 0x224] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006a3327 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x6a332au; recomp_jump(c, 0x6a3417u); return;  /* 006a332a JMP 0x6a3417 */
}
__attribute__((noinline)) void fn_006a332f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x320u));  /* 006a332f MOV EDX,dword ptr [ESP + 0x320] */
    c->r[0] = rd32((c->r[2] + 0x208u));  /* 006a3336 MOV EAX,dword ptr [EDX + 0x208] */
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 006a333c MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 006a333f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006a3341 MOV dword ptr [ESP + 0x24],EAX */
    if (c->eflags_zf) { c->eip = 0x6a3345u; recomp_jump(c, 0x6a33f6u); return; }  /* 006a3345 JE 0x6a33f6 */
    c->eip = 0x6a3345u; recomp_jump(c, 0x6a334bu); return;
}
__attribute__((noinline)) void fn_006a334b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 006a334b MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 006a334f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006a3350 MOV ECX,EBX */
    c->r[2] = (c->r[4] + 0x288u);  /* 006a3352 LEA EDX,dword ptr [ESP + 0x288] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006a3359 SHL ECX,0x4 */
    {   /* 006a335c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a335d ADD ECX,EAX */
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
    {   /* 006a335f CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3364u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a335fu; recomp_jump(c, 0x6a3364u); return;
}
__attribute__((noinline)) void fn_006a3364(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006a3364 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 006a3368 MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 006a336c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2a8u);  /* 006a336d LEA ECX,dword ptr [ESP + 0x2a8] */
    {   /* 006a3374 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 006a3375 MOV ECX,EBP */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006a3377 SHL ECX,0x4 */
    {   /* 006a337a ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 006a337c CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3381u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a337cu; recomp_jump(c, 0x6a3381u); return;
}
__attribute__((noinline)) void fn_006a3381(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006a3381 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = c->r[7];  /* 006a3385 MOV ECX,EDI */
    {   /* 006a3387 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x298u);  /* 006a3388 LEA EAX,dword ptr [ESP + 0x298] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006a338f SHL ECX,0x4 */
    {   /* 006a3392 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a3393 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 006a3395 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a339au);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a3395u; recomp_jump(c, 0x6a339au); return;
}
__attribute__((noinline)) void fn_006a339a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x284u);  /* 006a339a LEA ECX,dword ptr [ESP + 0x284] */
    {   /* 006a33a1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20cu);  /* 006a33a2 LEA EDX,dword ptr [ESP + 0x20c] */
    {   /* 006a33a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2acu);  /* 006a33aa LEA EAX,dword ptr [ESP + 0x2ac] */
    {   /* 006a33b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30cu);  /* 006a33b2 LEA ECX,dword ptr [ESP + 0x30c] */
    {   /* 006a33b9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2a4u);  /* 006a33ba LEA ECX,dword ptr [ESP + 0x2a4] */
    {   /* 006a33c1 CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a33c6u);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a33c1u; recomp_jump(c, 0x6a33c6u); return;
}
__attribute__((noinline)) void fn_006a33c6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a33c6 MOV ECX,EAX */
    {   /* 006a33c8 CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a33cdu);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a33c8u; recomp_jump(c, 0x6a33cdu); return;
}
__attribute__((noinline)) void fn_006a33cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x208u));  /* 006a33cd MOV EAX,dword ptr [ESP + 0x208] */
    c->r[1] = rd32((c->r[4] + 0x20cu));  /* 006a33d4 MOV ECX,dword ptr [ESP + 0x20c] */
    c->r[2] = (c->r[6] + 0x34u);  /* 006a33db LEA EDX,dword ptr [ESI + 0x34] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006a33de MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x210u));  /* 006a33e0 MOV EAX,dword ptr [ESP + 0x210] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006a33e7 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x214u));  /* 006a33ea MOV ECX,dword ptr [ESP + 0x214] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006a33f1 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x6a33f4u; recomp_jump(c, 0x6a3417u); return;  /* 006a33f4 JMP 0x6a3417 */
}
__attribute__((noinline)) void fn_006a33f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacf830u);  /* 006a33f6 MOV EAX,dword ptr [0xacf830] */
    c->r[2] = (c->r[6] + 0x34u);  /* 006a33fb LEA EDX,dword ptr [ESI + 0x34] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006a33fe MOV dword ptr [EDX],EAX */
    c->r[1] = rd32(0xacf834u);  /* 006a3400 MOV ECX,dword ptr [0xacf834] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006a3406 MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32(0xacf838u);  /* 006a3409 MOV EAX,dword ptr [0xacf838] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006a340e MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = rd32(0xacf83cu);  /* 006a3411 MOV ECX,dword ptr [0xacf83c] */
    c->eip = 0x6a3411u; recomp_jump(c, 0x6a3417u); return;
}
__attribute__((noinline)) void fn_006a3417(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x31cu));  /* 006a3417 MOV EAX,dword ptr [ESP + 0x31c] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 006a341e MOV dword ptr [EDX + 0xc],ECX */
    c->r[2] = (c->r[4] + 0x24u);  /* 006a3421 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 006a3425 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x18u);  /* 006a3426 LEA ECX,dword ptr [EAX + 0x18] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 006a3429 MOV dword ptr [ESP + 0x28],ESI */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[6]));  /* 006a342d MOV dword ptr [EAX + 0x28],ESI */
    {   /* 006a3430 CALL 0x6e2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3435u);
        recomp_call(c, 0x6e2480u);
    }
    c->eip = 0x6a3430u; recomp_jump(c, 0x6a3435u); return;
}
__attribute__((noinline)) void fn_006a3435(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x31cu));  /* 006a3435 MOV EAX,dword ptr [ESP + 0x31c] */
    {   /* 006a343c CMP dword ptr [EAX],0x1 */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x6a343fu; recomp_jump(c, 0x6a3449u); return; }  /* 006a343f JNE 0x6a3449 */
    c->eip = 0x6a343fu; recomp_jump(c, 0x6a3441u); return;
}
__attribute__((noinline)) void fn_006a3441(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a3441 MOV ECX,EAX */
    {   /* 006a3443 CMP dword ptr [ECX + 0x4],0x1 */
        uint32_t ad_ = (c->r[1] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x6a3447u; recomp_jump(c, 0x6a347eu); return; }  /* 006a3447 JE 0x6a347e */
    c->eip = 0x6a3447u; recomp_jump(c, 0x6a3449u); return;
}
__attribute__((noinline)) void fn_006a3449(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x84u));  /* 006a3449 MOV EDX,dword ptr [ESP + 0x84] */
    c->r[6] = rd32((c->r[4] + 0x80u));  /* 006a3450 MOV ESI,dword ptr [ESP + 0x80] */
    c->r[5] = rd32((c->r[4] + 0x160u));  /* 006a3457 MOV EBP,dword ptr [ESP + 0x160] */
    c->eip = 0x6a3457u; recomp_jump(c, 0x6a345eu); return;
}
__attribute__((noinline)) void fn_006a345e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 006a345e MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 006a3462 INC EAX */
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
    {   /* 006a3463 CMP AX,word ptr [ESP + 0x130] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[4] + 0x130u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 006a346b MOV dword ptr [ESP + 0x38],EAX */
    if (c->eflags_cf) { c->eip = 0x6a346fu; recomp_jump(c, 0x6a27d1u); return; }  /* 006a346f JB 0x6a27d1 */
    c->eip = 0x6a346fu; recomp_jump(c, 0x6a3475u); return;
}
__attribute__((noinline)) void fn_006a3475(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 006a3475 MOV EDI,dword ptr [ESP + 0x28] */
    c->eip = 0x6a3479u; recomp_jump(c, 0x6a27b3u); return;  /* 006a3479 JMP 0x6a27b3 */
}
__attribute__((noinline)) void fn_006a347e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x16u))) & 0xffu);  /* 006a347e MOV AL,byte ptr [ESP + 0x16] */
    {   /* 006a3482 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a3484u; recomp_jump(c, 0x6a348fu); return; }  /* 006a3484 JE 0x6a348f */
    c->eip = 0x6a3484u; recomp_jump(c, 0x6a3486u); return;
}
__attribute__((noinline)) void fn_006a3486(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 006a3486 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 006a348a CALL 0x748050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a348fu);
        recomp_call(c, 0x748050u);
    }
    c->eip = 0x6a348au; recomp_jump(c, 0x6a348fu); return;
}
__attribute__((noinline)) void fn_006a348f(X86 *RECOMP_CTX c) {
    {   /* 006a348f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a3490 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a3491 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a3492 MOV AL,0x1 */
    {   /* 006a3494 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a3495 ADD ESP,0x300 */
        uint32_t a_ = c->r[4], b_ = 0x300u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a349b RET */
}
__attribute__((noinline)) void fn_006a34a0(X86 *RECOMP_CTX c) {
    {   /* 006a34a0 SUB ESP,0x314 */
        uint32_t a_ = c->r[4], b_ = 0x314u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x318u));  /* 006a34a6 MOV EAX,dword ptr [ESP + 0x318] */
    fpush(c, (double)rdf32(c->r[0]));  /* 006a34ad FLD float ptr [EAX] */
    {   /* 006a34af PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a34b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a34b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x330u));  /* 006a34b2 MOV ESI,dword ptr [ESP + 0x330] */
    {   /* 006a34b9 FSUB float ptr [ESI + 0x170] */
        double v_ = (double)rdf32((c->r[6] + 0x170u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a34bf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x14cu);  /* 006a34c0 LEA EDI,dword ptr [ESI + 0x14c] */
    {   /* 006a34c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a34c7 FSTP float ptr [ESP + 0x1ec] */
        wrf32((c->r[4] + 0x1ecu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x21cu);  /* 006a34ce LEA ECX,dword ptr [ESP + 0x21c] */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 006a34d5 FLD float ptr [EAX + 0x4] */
    {   /* 006a34d8 FSUB float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a34db FSTP float ptr [ESP + 0x1f0] */
        wrf32((c->r[4] + 0x1f0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 006a34e2 FLD float ptr [EAX + 0x8] */
    c->r[0] = (c->r[4] + 0x1ecu);  /* 006a34e5 LEA EAX,dword ptr [ESP + 0x1ec] */
    {   /* 006a34ec FSUB float ptr [EDI + 0x2c] */
        double v_ = (double)rdf32((c->r[7] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a34ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a34f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a34f1 FSTP float ptr [ESP + 0x1fc] */
        wrf32((c->r[4] + 0x1fcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006a34f8 FLD float ptr [0x9eb4e0] */
    {   /* 006a34fe FDIV float ptr [EDI + 0x30] */
        double v_ = (double)rdf32((c->r[7] + 0x30u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 006a3501 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a3505 CALL 0x717120 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a350au);
        recomp_call(c, 0x717120u);
    }
    c->eip = 0x6a3505u; recomp_jump(c, 0x6a350au); return;
}
__attribute__((noinline)) void fn_006a350a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = rd32((c->r[4] + 0x338u));  /* 006a3511 MOV EDX,dword ptr [ESP + 0x338] */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 006a3518 FLD float ptr [ESP + 0x1c] */
    {   /* 006a351c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a351d FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a3520 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = (c->r[4] + 0x22cu);  /* 006a3527 LEA EAX,dword ptr [ESP + 0x22c] */
    {   /* 006a352e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a352f FSTP float ptr [ESP + 0x1f4] */
        wrf32((c->r[4] + 0x1f4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a3536 FSTP float ptr [ESP + 0x1f8] */
        wrf32((c->r[4] + 0x1f8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a353d FSTP float ptr [ESP + 0x1fc] */
        wrf32((c->r[4] + 0x1fcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a3544 CALL 0x717120 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3549u);
        recomp_call(c, 0x717120u);
    }
    c->eip = 0x6a3544u; recomp_jump(c, 0x6a3549u); return;
}
__attribute__((noinline)) void fn_006a3549(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 006a3549 FLD float ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 006a354d MOV ECX,dword ptr [ESI + 0x208] */
    {   /* 006a3553 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a3556 ADD ESP,0x18 */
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
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 006a3559 FLD float ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x23u), (uint8_t)(0x0u));  /* 006a355d MOV byte ptr [ESP + 0x23],0x0 */
    {   /* 006a3562 FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a356b FSTP float ptr [ESP + 0x224] */
        wrf32((c->r[4] + 0x224u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a3572 FSTP float ptr [ESP + 0x228] */
        wrf32((c->r[4] + 0x228u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a3579 FSTP float ptr [ESP + 0x22c] */
        wrf32((c->r[4] + 0x22cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[1]);  /* 006a3580 MOV EDX,dword ptr [ECX] */
    {   /* 006a3582 CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6a3585u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a3582u; recomp_jump(c, 0x6a3585u); return;
}
__attribute__((noinline)) void fn_006a3585(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x208u));  /* 006a3585 MOV EDI,dword ptr [ESI + 0x208] */
    {   /* 006a358b XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a358d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[1]));  /* 006a358f MOV dword ptr [ESP + 0xa4],ECX */
    wr32((c->r[4] + 0xa8u), (uint32_t)(c->r[2]));  /* 006a3596 MOV dword ptr [ESP + 0xa8],EDX */
    wr8((c->r[4] + 0xacu), (uint8_t)((uint8_t)c->r[2]));  /* 006a359d MOV byte ptr [ESP + 0xac],DL */
    c->r[3] = rd32((c->r[7] + 0x1cu));  /* 006a35a4 MOV EBX,dword ptr [EDI + 0x1c] */
    {   /* 006a35a7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[0];  /* 006a35a9 MOV EBP,EAX */
    wr32((c->r[4] + 0x130u), (uint32_t)(c->r[5]));  /* 006a35ab MOV dword ptr [ESP + 0x130],EBP */
    wr8((c->r[4] + 0x17u), (uint8_t)(0x0u));  /* 006a35b2 MOV byte ptr [ESP + 0x17],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 006a35b7 MOV dword ptr [ESP + 0x24],EDI */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[3]));  /* 006a35bb MOV dword ptr [ESP + 0xbc],EBX */
    if (!c->eflags_zf) { c->eip = 0x6a35c2u; recomp_jump(c, 0x6a3600u); return; }  /* 006a35c2 JNE 0x6a3600 */
    c->eip = 0x6a35c2u; recomp_jump(c, 0x6a35c4u); return;
}
__attribute__((noinline)) void fn_006a35c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x34u));  /* 006a35c4 MOV EAX,dword ptr [EDI + 0x34] */
    {   /* 006a35c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a35c9u; recomp_jump(c, 0x6a3600u); return; }  /* 006a35c9 JE 0x6a3600 */
    c->eip = 0x6a35c9u; recomp_jump(c, 0x6a35cbu); return;
}
__attribute__((noinline)) void fn_006a35cb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006a35cb MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 006a35cd MOV ECX,EAX */
    {   /* 006a35cf CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6a35d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a35cfu; recomp_jump(c, 0x6a35d2u); return;
}
__attribute__((noinline)) void fn_006a35d2(X86 *RECOMP_CTX c) {
    {   /* 006a35d2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a35d4u; recomp_jump(c, 0x6a35f2u); return; }  /* 006a35d4 JE 0x6a35f2 */
    c->eip = 0x6a35d4u; recomp_jump(c, 0x6a35d6u); return;
}
__attribute__((noinline)) void fn_006a35d6(X86 *RECOMP_CTX c) {
    {   /* 006a35d6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a35d8 MOV ECX,EDI */
    {   /* 006a35da CALL 0x747fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a35dfu);
        recomp_call(c, 0x747fe0u);
    }
    c->eip = 0x6a35dau; recomp_jump(c, 0x6a35dfu); return;
}
__attribute__((noinline)) void fn_006a35df(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x17u), (uint8_t)((uint8_t)c->r[0]));  /* 006a35df MOV byte ptr [ESP + 0x17],AL */
    c->r[0] = (c->r[4] + 0xa4u);  /* 006a35e3 LEA EAX,dword ptr [ESP + 0xa4] */
    {   /* 006a35ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a35eb MOV ECX,EDI */
    {   /* 006a35ed CALL 0x748090 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a35f2u);
        recomp_call(c, 0x748090u);
    }
    c->eip = 0x6a35edu; recomp_jump(c, 0x6a35f2u); return;
}
__attribute__((noinline)) void fn_006a35f2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xa8u));  /* 006a35f2 MOV EDX,dword ptr [ESP + 0xa8] */
    c->r[1] = rd32((c->r[4] + 0xa4u));  /* 006a35f9 MOV ECX,dword ptr [ESP + 0xa4] */
    c->eip = 0x6a35f9u; recomp_jump(c, 0x6a3600u); return;
}
__attribute__((noinline)) void fn_006a3600(X86 *RECOMP_CTX c) {
    {   /* 006a3600 TEST BP,BP */
        uint32_t r_ = ((uint16_t)c->r[5] & (uint16_t)c->r[5]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[7] + 0x48u));  /* 006a3603 MOV ESI,dword ptr [EDI + 0x48] */
    wr32((c->r[4] + 0x18cu), (uint32_t)(c->r[6]));  /* 006a3606 MOV dword ptr [ESP + 0x18c],ESI */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 006a360d MOV dword ptr [ESP + 0x38],0x0 */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x6a3615u; recomp_jump(c, 0x6a3651u); return; }  /* 006a3615 JA 0x6a3651 */
    c->eip = 0x6a3615u; recomp_jump(c, 0x6a3617u); return;
}
__attribute__((noinline)) void fn_006a3617(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x17u))) & 0xffu);  /* 006a3617 MOV AL,byte ptr [ESP + 0x17] */
    {   /* 006a361b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a361du; recomp_jump(c, 0x6a3626u); return; }  /* 006a361d JE 0x6a3626 */
    c->eip = 0x6a361du; recomp_jump(c, 0x6a361fu); return;
}
__attribute__((noinline)) void fn_006a361f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 006a361f MOV ECX,EDI */
    {   /* 006a3621 CALL 0x748050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3626u);
        recomp_call(c, 0x748050u);
    }
    c->eip = 0x6a3621u; recomp_jump(c, 0x6a3626u); return;
}
__attribute__((noinline)) void fn_006a3626(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x23u))) & 0xffu);  /* 006a3626 MOV AL,byte ptr [ESP + 0x23] */
    {   /* 006a362a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a362b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a362c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a362d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a362e ADD ESP,0x314 */
        uint32_t a_ = c->r[4], b_ = 0x314u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a3634 RET */
}
__attribute__((noinline)) void fn_006a3635(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xa8u));  /* 006a3635 MOV EDX,dword ptr [ESP + 0xa8] */
    c->r[1] = rd32((c->r[4] + 0xa4u));  /* 006a363c MOV ECX,dword ptr [ESP + 0xa4] */
    c->r[6] = rd32((c->r[4] + 0x18cu));  /* 006a3643 MOV ESI,dword ptr [ESP + 0x18c] */
    c->r[3] = rd32((c->r[4] + 0xbcu));  /* 006a364a MOV EBX,dword ptr [ESP + 0xbc] */
    c->eip = 0x6a364au; recomp_jump(c, 0x6a3651u); return;
}
__attribute__((noinline)) void fn_006a3651(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x38u)));  /* 006a3651 MOVZX EAX,word ptr [ESP + 0x38] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 006a3656 LEA EAX,dword ptr [EAX + EAX*0x2] */
    {   /* 006a3659 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[6] + c->r[0] * 2u))) & 0xffffu);  /* 006a365b MOV DI,word ptr [ESI + EAX*0x2] */
    {   /* 006a365f XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[5] & 0xffff0000u) | ((rd16((c->r[6] + c->r[0] * 2u + 0x2u))) & 0xffffu);  /* 006a3661 MOV BP,word ptr [ESI + EAX*0x2 + 0x2] */
    c->r[6] = (uint32_t)(rd16((c->r[6] + c->r[0] * 2u + 0x4u)));  /* 006a3666 MOVZX ESI,word ptr [ESI + EAX*0x2 + 0x4] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x17u))) & 0xffu);  /* 006a366b MOV AL,byte ptr [ESP + 0x17] */
    {   /* 006a366f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 006a3671 MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[4] + 0x168u), (uint32_t)(c->r[5]));  /* 006a3675 MOV dword ptr [ESP + 0x168],EBP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 006a367c MOV dword ptr [ESP + 0x28],ESI */
    c->r[5] = (uint32_t)((uint16_t)c->r[5]);  /* 006a3680 MOVZX EBP,BP */
    c->r[7] = (uint32_t)((uint16_t)c->r[7]);  /* 006a3683 MOVZX EDI,DI */
    if (c->eflags_zf) { c->eip = 0x6a3686u; recomp_jump(c, 0x6a36f0u); return; }  /* 006a3686 JE 0x6a36f0 */
    c->eip = 0x6a3686u; recomp_jump(c, 0x6a3688u); return;
}
__attribute__((noinline)) void fn_006a3688(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 006a3688 MOV EAX,EDX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 006a368a IMUL EAX,EDI */
    c->r[3] = rd32((c->r[0] + c->r[1]));  /* 006a368d MOV EBX,dword ptr [EAX + ECX*0x1] */
    {   /* 006a3690 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 006a3692 MOV dword ptr [ESP + 0x3c],EBX */
    c->r[3] = rd32((c->r[0] + 0x4u));  /* 006a3696 MOV EBX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 006a3699 MOV dword ptr [ESP + 0x40],EBX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a369d MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 006a36a0 MOV dword ptr [ESP + 0x44],EAX */
    c->r[0] = c->r[2];  /* 006a36a4 MOV EAX,EDX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[5]);  /* 006a36a6 IMUL EAX,EBP */
    c->r[3] = rd32((c->r[0] + c->r[1]));  /* 006a36a9 MOV EBX,dword ptr [EAX + ECX*0x1] */
    {   /* 006a36ac ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    wr32((c->r[4] + 0xb0u), (uint32_t)(c->r[3]));  /* 006a36ae MOV dword ptr [ESP + 0xb0],EBX */
    c->r[3] = rd32((c->r[0] + 0x4u));  /* 006a36b5 MOV EBX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[3]));  /* 006a36b8 MOV dword ptr [ESP + 0xb4],EBX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a36bf MOV EAX,dword ptr [EAX + 0x8] */
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 006a36c2 MOVZX EBX,SI */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[3]);  /* 006a36c5 IMUL EDX,EBX */
    {   /* 006a36c8 ADD EDX,ECX */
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
    wr32((c->r[4] + 0xb8u), (uint32_t)(c->r[0]));  /* 006a36ca MOV dword ptr [ESP + 0xb8],EAX */
    c->r[1] = rd32(c->r[2]);  /* 006a36d1 MOV ECX,dword ptr [EDX] */
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[1]));  /* 006a36d3 MOV dword ptr [ESP + 0x98],ECX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 006a36da MOV EAX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[0]));  /* 006a36dd MOV dword ptr [ESP + 0x9c],EAX */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 006a36e4 MOV ECX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[1]));  /* 006a36e7 MOV dword ptr [ESP + 0xa0],ECX */
    c->eip = 0x6a36eeu; recomp_jump(c, 0x6a375bu); return;  /* 006a36ee JMP 0x6a375b */
}
__attribute__((noinline)) void fn_006a36f0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + c->r[7] * 2u);  /* 006a36f0 LEA EDX,dword ptr [EDI + EDI*0x2] */
    c->r[0] = (c->r[3] + c->r[2] * 4u);  /* 006a36f3 LEA EAX,dword ptr [EBX + EDX*0x4] */
    c->r[1] = rd32(c->r[0]);  /* 006a36f6 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 006a36f8 MOV dword ptr [ESP + 0x3c],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a36fc MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 006a36ff MOV dword ptr [ESP + 0x40],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a3703 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 006a3706 MOV dword ptr [ESP + 0x44],EAX */
    c->r[1] = (c->r[5] + c->r[5] * 2u);  /* 006a370a LEA ECX,dword ptr [EBP + EBP*0x2] */
    c->r[2] = (c->r[3] + c->r[1] * 4u);  /* 006a370e LEA EDX,dword ptr [EBX + ECX*0x4] */
    c->r[0] = rd32(c->r[2]);  /* 006a3711 MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0xb0u), (uint32_t)(c->r[0]));  /* 006a3713 MOV dword ptr [ESP + 0xb0],EAX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 006a371a MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[1]));  /* 006a371d MOV dword ptr [ESP + 0xb4],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 006a3724 MOV EDX,dword ptr [EDX + 0x8] */
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 006a3727 MOV ECX,dword ptr [ESP + 0xbc] */
    c->r[3] = (uint32_t)((uint16_t)c->r[6]);  /* 006a372e MOVZX EBX,SI */
    wr32((c->r[4] + 0xb8u), (uint32_t)(c->r[2]));  /* 006a3731 MOV dword ptr [ESP + 0xb8],EDX */
    c->r[0] = (c->r[3] + c->r[3] * 2u);  /* 006a3738 LEA EAX,dword ptr [EBX + EBX*0x2] */
    c->r[2] = (c->r[1] + c->r[0] * 4u);  /* 006a373b LEA EDX,dword ptr [ECX + EAX*0x4] */
    c->r[0] = rd32(c->r[2]);  /* 006a373e MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[0]));  /* 006a3740 MOV dword ptr [ESP + 0x98],EAX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 006a3747 MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[1]));  /* 006a374a MOV dword ptr [ESP + 0x9c],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 006a3751 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[2]));  /* 006a3754 MOV dword ptr [ESP + 0xa0],EDX */
    c->eip = 0x6a3754u; recomp_jump(c, 0x6a375bu); return;
}
__attribute__((noinline)) void fn_006a375b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x330u));  /* 006a375b MOV EAX,dword ptr [ESP + 0x330] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x10u))) & 0xffu);  /* 006a3762 MOV CL,byte ptr [EAX + 0x10] */
    wr8((c->r[4] + 0x174u), (uint8_t)((uint8_t)c->r[1]));  /* 006a3765 MOV byte ptr [ESP + 0x174],CL */
    c->r[2] = (c->r[4] + 0x18u);  /* 006a376c LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 006a3770 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 006a3771 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 006a3775 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x17cu));  /* 006a3776 MOV EAX,dword ptr [ESP + 0x17c] */
    c->r[1] = (c->r[4] + 0x1a4u);  /* 006a377d LEA ECX,dword ptr [ESP + 0x1a4] */
    {   /* 006a3784 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10cu);  /* 006a3785 LEA EDX,dword ptr [ESP + 0x10c] */
    {   /* 006a378c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a378d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xacu);  /* 006a378e LEA ECX,dword ptr [ESP + 0xac] */
    {   /* 006a3795 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xc8u);  /* 006a3796 LEA EDX,dword ptr [ESP + 0xc8] */
    {   /* 006a379d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x58u);  /* 006a379e LEA EAX,dword ptr [ESP + 0x58] */
    {   /* 006a37a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x244u);  /* 006a37a3 LEA ECX,dword ptr [ESP + 0x244] */
    {   /* 006a37aa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x200u);  /* 006a37ab LEA EDX,dword ptr [ESP + 0x200] */
    {   /* 006a37b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xf4u), (uint32_t)(c->r[3]));  /* 006a37b3 MOV dword ptr [ESP + 0xf4],EBX */
    {   /* 006a37ba CALL 0x6b5080 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a37bfu);
        recomp_call(c, 0x6b5080u);
    }
    c->eip = 0x6a37bau; recomp_jump(c, 0x6a37bfu); return;
}
__attribute__((noinline)) void fn_006a37bf(X86 *RECOMP_CTX c) {
    {   /* 006a37bf ADD ESP,0x28 */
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
    {   /* 006a37c2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a37c4u; recomp_jump(c, 0x6a438eu); return; }  /* 006a37c4 JE 0x6a438e */
    c->eip = 0x6a37c4u; recomp_jump(c, 0x6a37cau); return;
}
__attribute__((noinline)) void fn_006a37ca(X86 *RECOMP_CTX c) {
    {   /* 006a37ca PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x27u), (uint8_t)(0x1u));  /* 006a37cc MOV byte ptr [ESP + 0x27],0x1 */
    {   /* 006a37d1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a37d6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a37d1u; recomp_jump(c, 0x6a37d6u); return;
}
__attribute__((noinline)) void fn_006a37d6(X86 *RECOMP_CTX c) {
    {   /* 006a37d6 ADD ESP,0x4 */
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
    {   /* 006a37d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a37dbu; recomp_jump(c, 0x6a37f0u); return; }  /* 006a37db JE 0x6a37f0 */
    c->eip = 0x6a37dbu; recomp_jump(c, 0x6a37ddu); return;
}
__attribute__((noinline)) void fn_006a37dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x334u));  /* 006a37dd MOV ECX,dword ptr [ESP + 0x334] */
    {   /* 006a37e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a37e5 MOV ECX,EAX */
    {   /* 006a37e7 CALL 0x6a25a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a37ecu);
        recomp_call(c, 0x6a25a0u);
    }
    c->eip = 0x6a37e7u; recomp_jump(c, 0x6a37ecu); return;
}
__attribute__((noinline)) void fn_006a37ec(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006a37ec MOV ESI,EAX */
    c->eip = 0x6a37eeu; recomp_jump(c, 0x6a37f2u); return;  /* 006a37ee JMP 0x6a37f2 */
}
__attribute__((noinline)) void fn_006a37f0(X86 *RECOMP_CTX c) {
    {   /* 006a37f0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a37f0u; recomp_jump(c, 0x6a37f2u); return;
}
__attribute__((noinline)) void fn_006a37f2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x330u));  /* 006a37f2 MOV EDX,dword ptr [ESP + 0x330] */
    {   /* 006a37f9 CMP dword ptr [EDX + 0xc],0x1 */
        uint32_t ad_ = (c->r[2] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x6a37fdu; recomp_jump(c, 0x6a38aau); return; }  /* 006a37fd JNE 0x6a38aa */
    c->eip = 0x6a37fdu; recomp_jump(c, 0x6a3803u); return;
}
__attribute__((noinline)) void fn_006a3803(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x100u);  /* 006a3803 LEA EAX,dword ptr [ESP + 0x100] */
    {   /* 006a380a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2f0u);  /* 006a380b LEA ECX,dword ptr [ESP + 0x2f0] */
    {   /* 006a3812 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x33cu));  /* 006a3813 MOV ECX,dword ptr [ESP + 0x33c] */
    {   /* 006a381a ADD ECX,0x14c */
        uint32_t a_ = c->r[1], b_ = 0x14cu;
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
    {   /* 006a3820 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3825u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x6a3820u; recomp_jump(c, 0x6a3825u); return;
}
__attribute__((noinline)) void fn_006a3825(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x334u));  /* 006a3825 MOV ECX,dword ptr [ESP + 0x334] */
    fpush(c, (double)rdf32((c->r[1] + 0x17cu)));  /* 006a382c FLD float ptr [ECX + 0x17c] */
    {   /* 006a3832 ADD ECX,0x14c */
        uint32_t a_ = c->r[1], b_ = 0x14cu;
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
    fpush_st(c, 0);  /* 006a3838 FLD ST0 */
    {   /* 006a383a FMUL float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 006a383c FLD ST1 */
    {   /* 006a383e FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a3841 FSTP float ptr [ESP + 0x204] */
        wrf32((c->r[4] + 0x204u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006a3848 FXCH ST0,ST1 */
    {   /* 006a384a FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a384d FSTP float ptr [ESP + 0x208] */
        wrf32((c->r[4] + 0x208u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a3854 FADD float ptr [ECX + 0x24] */
        double v_ = (double)rdf32((c->r[1] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3857 FSTP float ptr [ESP + 0x10c] */
        wrf32((c->r[4] + 0x10cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x10cu));  /* 006a385e MOV EDX,dword ptr [ESP + 0x10c] */
    fpush(c, (double)rdf32((c->r[4] + 0x204u)));  /* 006a3865 FLD float ptr [ESP + 0x204] */
    wr32((c->r[4] + 0x100u), (uint32_t)(c->r[2]));  /* 006a386c MOV dword ptr [ESP + 0x100],EDX */
    {   /* 006a3873 FADD float ptr [ECX + 0x28] */
        double v_ = (double)rdf32((c->r[1] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3876 FSTP float ptr [ESP + 0x110] */
        wrf32((c->r[4] + 0x110u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x110u));  /* 006a387d MOV EAX,dword ptr [ESP + 0x110] */
    fpush(c, (double)rdf32((c->r[4] + 0x208u)));  /* 006a3884 FLD float ptr [ESP + 0x208] */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[0]));  /* 006a388b MOV dword ptr [ESP + 0x104],EAX */
    {   /* 006a3892 FADD float ptr [ECX + 0x2c] */
        double v_ = (double)rdf32((c->r[1] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3895 FSTP float ptr [ESP + 0x114] */
        wrf32((c->r[4] + 0x114u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x114u));  /* 006a389c MOV ECX,dword ptr [ESP + 0x114] */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[1]));  /* 006a38a3 MOV dword ptr [ESP + 0x108],ECX */
    c->eip = 0x6a38a3u; recomp_jump(c, 0x6a38aau); return;
}
__attribute__((noinline)) void fn_006a38aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x100u));  /* 006a38aa MOV EAX,dword ptr [ESP + 0x100] */
    c->r[2] = (c->r[6] + 0x8u);  /* 006a38b1 LEA EDX,dword ptr [ESI + 0x8] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006a38b4 MOV dword ptr [EDX],EAX */
    c->r[1] = rd32((c->r[4] + 0x104u));  /* 006a38b6 MOV ECX,dword ptr [ESP + 0x104] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006a38bd MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32((c->r[4] + 0x108u));  /* 006a38c0 MOV EAX,dword ptr [ESP + 0x108] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006a38c7 MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = rd32((c->r[4] + 0x19cu));  /* 006a38ca MOV ECX,dword ptr [ESP + 0x19c] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[4] + 0x38u))) & 0xffffu);  /* 006a38d1 MOV DX,word ptr [ESP + 0x38] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x10u))) & 0xffffu);  /* 006a38d6 MOV AX,word ptr [ESP + 0x10] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[1]));  /* 006a38db MOV dword ptr [ESI + 0x14],ECX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[4] + 0x168u))) & 0xffffu);  /* 006a38de MOV CX,word ptr [ESP + 0x168] */
    wr16((c->r[6] + 0x18u), (uint16_t)((uint16_t)c->r[2]));  /* 006a38e6 MOV word ptr [ESI + 0x18],DX */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[4] + 0x28u))) & 0xffffu);  /* 006a38ea MOV DX,word ptr [ESP + 0x28] */
    wr16((c->r[6] + 0x1au), (uint16_t)((uint16_t)c->r[0]));  /* 006a38ef MOV word ptr [ESI + 0x1a],AX */
    c->r[0] = rd32((c->r[4] + 0x330u));  /* 006a38f3 MOV EAX,dword ptr [ESP + 0x330] */
    wr16((c->r[6] + 0x1cu), (uint16_t)((uint16_t)c->r[1]));  /* 006a38fa MOV word ptr [ESI + 0x1c],CX */
    wr16((c->r[6] + 0x1eu), (uint16_t)((uint16_t)c->r[2]));  /* 006a38fe MOV word ptr [ESI + 0x1e],DX */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x2cu))) & 0xffu);  /* 006a390a MOV CL,byte ptr [EAX + 0x2c] */
    {   /* 006a390d TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a390f FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 006a3915 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x6a3919u; recomp_jump(c, 0x6a3c09u); return; }  /* 006a3919 JE 0x6a3c09 */
    c->eip = 0x6a3919u; recomp_jump(c, 0x6a391fu); return;
}
__attribute__((noinline)) void fn_006a391f(X86 *RECOMP_CTX c) {
    {   /* 006a391f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0xdcu);  /* 006a3921 LEA ECX,dword ptr [ESP + 0xdc] */
    {   /* 006a3928 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 006a3929 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 006a392d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xe4u), (uint32_t)(c->r[0]));  /* 006a392e MOV dword ptr [ESP + 0xe4],EAX */
    wr32((c->r[4] + 0xe8u), (uint32_t)(c->r[0]));  /* 006a3935 MOV dword ptr [ESP + 0xe8],EAX */
    wr8((c->r[4] + 0xecu), (uint8_t)((uint8_t)c->r[0]));  /* 006a393c MOV byte ptr [ESP + 0xec],AL */
    {   /* 006a3943 CALL 0x7483a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3948u);
        recomp_call(c, 0x7483a0u);
    }
    c->eip = 0x6a3943u; recomp_jump(c, 0x6a3948u); return;
}
__attribute__((noinline)) void fn_006a3948(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xdcu));  /* 006a3948 MOV EDX,dword ptr [ESP + 0xdc] */
    {   /* 006a394f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a3951u; recomp_jump(c, 0x6a3aa1u); return; }  /* 006a3951 JE 0x6a3aa1 */
    c->eip = 0x6a3951u; recomp_jump(c, 0x6a3957u); return;
}
__attribute__((noinline)) void fn_006a3957(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xe0u));  /* 006a3957 MOV ECX,dword ptr [ESP + 0xe0] */
    c->r[0] = c->r[1];  /* 006a395e MOV EAX,ECX */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[5]);  /* 006a3960 IMUL ECX,EBP */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 006a3963 IMUL EAX,EDI */
    {   /* 006a3966 ADD ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 006a3968 ADD EAX,EDX */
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
    c->r[2] = rd32((c->r[4] + 0xe0u));  /* 006a396a MOV EDX,dword ptr [ESP + 0xe0] */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[3]);  /* 006a3971 IMUL EDX,EBX */
    {   /* 006a3974 ADD EDX,dword ptr [ESP + 0xdc] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[4] + 0xdcu));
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
    c->r[3] = rd32(c->r[2]);  /* 006a397b MOV EBX,dword ptr [EDX] */
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 006a397d MOV EDX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[3]));  /* 006a3980 MOV dword ptr [ESP + 0x78],EBX */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 006a3984 MOV dword ptr [ESP + 0x7c],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x78u)));  /* 006a3988 FLD float ptr [ESP + 0x78] */
    c->r[3] = rd32((c->r[4] + 0xccu));  /* 006a398c MOV EBX,dword ptr [ESP + 0xcc] */
    {   /* 006a3993 FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a3997 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x78u));  /* 006a399b MOV EDX,dword ptr [ESP + 0x78] */
    fpush(c, (double)rdf32((c->r[4] + 0x7cu)));  /* 006a399f FLD float ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x140u), (uint32_t)(c->r[2]));  /* 006a39a3 MOV dword ptr [ESP + 0x140],EDX */
    {   /* 006a39aa FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a39ae FSTP float ptr [ESP + 0x7c] */
        wrf32((c->r[4] + 0x7cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x7cu));  /* 006a39b2 MOV EDX,dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x144u), (uint32_t)(c->r[2]));  /* 006a39b6 MOV dword ptr [ESP + 0x144],EDX */
    c->r[2] = rd32(c->r[1]);  /* 006a39bd MOV EDX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 006a39bf MOV ECX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[2]));  /* 006a39c2 MOV dword ptr [ESP + 0x68],EDX */
    { const uint32_t left_ = rd32((c->r[4] + 0x68u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[1]));  /* 006a39ce MOV dword ptr [ESP + 0x6c],ECX */
    {   /* 006a39d2 FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x68u));  /* 006a39d6 MOV EDX,dword ptr [ESP + 0x68] */
    fpush(c, (double)rdf32((c->r[4] + 0x6cu)));  /* 006a39da FLD float ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x178u), (uint32_t)(c->r[2]));  /* 006a39de MOV dword ptr [ESP + 0x178],EDX */
    {   /* 006a39e5 FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32(c->r[0]);  /* 006a39e9 MOV EDX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 006a39eb MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 006a39ee MOV dword ptr [ESP + 0x60],EDX */
    {   /* 006a39f2 FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 006a39f6 MOV ECX,dword ptr [ESP + 0x6c] */
    fpush(c, (double)rdf32((c->r[4] + 0x60u)));  /* 006a39fa FLD float ptr [ESP + 0x60] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 006a39fe MOV dword ptr [ESP + 0x64],EAX */
    {   /* 006a3a02 FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x17cu), (uint32_t)(c->r[1]));  /* 006a3a06 MOV dword ptr [ESP + 0x17c],ECX */
    {   /* 006a3a0d FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 006a3a11 MOV ECX,dword ptr [ESP + 0x60] */
    fpush(c, (double)rdf32((c->r[4] + 0x64u)));  /* 006a3a15 FLD float ptr [ESP + 0x64] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[1]));  /* 006a3a19 MOV dword ptr [ESP + 0x48],ECX */
    {   /* 006a3a1d FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a3a21 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 006a3a25 MOV EDX,dword ptr [ESP + 0x64] */
    fpush(c, (double)rdf32((c->r[4] + 0x178u)));  /* 006a3a29 FLD float ptr [ESP + 0x178] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[2]));  /* 006a3a30 MOV dword ptr [ESP + 0x4c],EDX */
    {   /* 006a3a34 FADD float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3a38 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 006a3a3c MOV EAX,dword ptr [ESP + 0x48] */
    fpush(c, (double)rdf32((c->r[4] + 0x17cu)));  /* 006a3a40 FLD float ptr [ESP + 0x17c] */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[0]));  /* 006a3a47 MOV dword ptr [ESP + 0x90],EAX */
    {   /* 006a3a4e FADD float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3a52 FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 006a3a56 MOV ECX,dword ptr [ESP + 0x4c] */
    fpush(c, (double)rdf32((c->r[4] + 0x140u)));  /* 006a3a5a FLD float ptr [ESP + 0x140] */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[1]));  /* 006a3a61 MOV dword ptr [ESP + 0x94],ECX */
    {   /* 006a3a68 FADD float ptr [ESP + 0x90] */
        double v_ = (double)rdf32((c->r[4] + 0x90u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3a6f FSTP float ptr [ESP + 0x90] */
        wrf32((c->r[4] + 0x90u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x90u));  /* 006a3a76 MOV EDX,dword ptr [ESP + 0x90] */
    fpush(c, (double)rdf32((c->r[4] + 0x144u)));  /* 006a3a7d FLD float ptr [ESP + 0x144] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 006a3a84 MOV dword ptr [ESI + 0x20],EDX */
    {   /* 006a3a87 FADD float ptr [ESP + 0x94] */
        double v_ = (double)rdf32((c->r[4] + 0x94u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3a8e FSTP float ptr [ESP + 0x94] */
        wrf32((c->r[4] + 0x94u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x94u));  /* 006a3a95 MOV EAX,dword ptr [ESP + 0x94] */
    c->eip = 0x6a3a9cu; recomp_jump(c, 0x6a3c17u); return;  /* 006a3a9c JMP 0x6a3c17 */
}
__attribute__((noinline)) void fn_006a3aa1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x334u));  /* 006a3aa1 MOV ECX,dword ptr [ESP + 0x334] */
    c->r[2] = rd32((c->r[1] + 0x208u));  /* 006a3aa8 MOV EDX,dword ptr [ECX + 0x208] */
    c->r[0] = rd32((c->r[2] + 0x28u));  /* 006a3aae MOV EAX,dword ptr [EDX + 0x28] */
    {   /* 006a3ab1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a3ab3u; recomp_jump(c, 0x6a3bf6u); return; }  /* 006a3ab3 JE 0x6a3bf6 */
    c->eip = 0x6a3ab3u; recomp_jump(c, 0x6a3ab9u); return;
}
__attribute__((noinline)) void fn_006a3ab9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + c->r[3] * 8u));  /* 006a3ab9 MOV ECX,dword ptr [EAX + EBX*0x8] */
    c->r[2] = rd32((c->r[0] + c->r[3] * 8u + 0x4u));  /* 006a3abc MOV EDX,dword ptr [EAX + EBX*0x8 + 0x4] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[1]));  /* 006a3ac0 MOV dword ptr [ESP + 0x80],ECX */
    { const uint32_t left_ = rd32((c->r[4] + 0x80u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[2]));  /* 006a3ad2 MOV dword ptr [ESP + 0x84],EDX */
    {   /* 006a3ad9 FSTP float ptr [ESP + 0x80] */
        wrf32((c->r[4] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x80u));  /* 006a3ae0 MOV ECX,dword ptr [ESP + 0x80] */
    fpush(c, (double)rdf32((c->r[4] + 0x84u)));  /* 006a3ae7 FLD float ptr [ESP + 0x84] */
    wr32((c->r[4] + 0x16cu), (uint32_t)(c->r[1]));  /* 006a3aee MOV dword ptr [ESP + 0x16c],ECX */
    {   /* 006a3af5 FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[0] + c->r[5] * 8u));  /* 006a3af9 MOV ECX,dword ptr [EAX + EBP*0x8] */
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[1]));  /* 006a3afc MOV dword ptr [ESP + 0x88],ECX */
    {   /* 006a3b03 FSTP float ptr [ESP + 0x84] */
        wrf32((c->r[4] + 0x84u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x84u));  /* 006a3b0a MOV EDX,dword ptr [ESP + 0x84] */
    fpush(c, (double)rdf32((c->r[4] + 0x88u)));  /* 006a3b11 FLD float ptr [ESP + 0x88] */
    wr32((c->r[4] + 0x170u), (uint32_t)(c->r[2]));  /* 006a3b18 MOV dword ptr [ESP + 0x170],EDX */
    {   /* 006a3b1f FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32((c->r[0] + c->r[5] * 8u + 0x4u));  /* 006a3b23 MOV EDX,dword ptr [EAX + EBP*0x8 + 0x4] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[2]));  /* 006a3b27 MOV dword ptr [ESP + 0x8c],EDX */
    {   /* 006a3b2e FSTP float ptr [ESP + 0x88] */
        wrf32((c->r[4] + 0x88u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x88u));  /* 006a3b35 MOV ECX,dword ptr [ESP + 0x88] */
    fpush(c, (double)rdf32((c->r[4] + 0x8cu)));  /* 006a3b3c FLD float ptr [ESP + 0x8c] */
    wr32((c->r[4] + 0x154u), (uint32_t)(c->r[1]));  /* 006a3b43 MOV dword ptr [ESP + 0x154],ECX */
    {   /* 006a3b4a FMUL float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[0] + c->r[7] * 8u));  /* 006a3b4e MOV ECX,dword ptr [EAX + EDI*0x8] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[1]));  /* 006a3b51 MOV dword ptr [ESP + 0x70],ECX */
    {   /* 006a3b55 FSTP float ptr [ESP + 0x8c] */
        wrf32((c->r[4] + 0x8cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x8cu));  /* 006a3b5c MOV EDX,dword ptr [ESP + 0x8c] */
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 006a3b63 FLD float ptr [ESP + 0x70] */
    wr32((c->r[4] + 0x158u), (uint32_t)(c->r[2]));  /* 006a3b67 MOV dword ptr [ESP + 0x158],EDX */
    {   /* 006a3b6e FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = rd32((c->r[0] + c->r[7] * 8u + 0x4u));  /* 006a3b72 MOV EDX,dword ptr [EAX + EDI*0x8 + 0x4] */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[2]));  /* 006a3b76 MOV dword ptr [ESP + 0x74],EDX */
    {   /* 006a3b7a FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x70u));  /* 006a3b7e MOV EAX,dword ptr [ESP + 0x70] */
    fpush(c, (double)rdf32((c->r[4] + 0x74u)));  /* 006a3b82 FLD float ptr [ESP + 0x74] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 006a3b86 MOV dword ptr [ESP + 0x50],EAX */
    {   /* 006a3b8a FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a3b8e FSTP float ptr [ESP + 0x74] */
        wrf32((c->r[4] + 0x74u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x74u));  /* 006a3b92 MOV ECX,dword ptr [ESP + 0x74] */
    fpush(c, (double)rdf32((c->r[4] + 0x154u)));  /* 006a3b96 FLD float ptr [ESP + 0x154] */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[1]));  /* 006a3b9d MOV dword ptr [ESP + 0x54],ECX */
    {   /* 006a3ba1 FADD float ptr [ESP + 0x50] */
        double v_ = (double)rdf32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3ba5 FSTP float ptr [ESP + 0x50] */
        wrf32((c->r[4] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x50u));  /* 006a3ba9 MOV EDX,dword ptr [ESP + 0x50] */
    fpush(c, (double)rdf32((c->r[4] + 0x158u)));  /* 006a3bad FLD float ptr [ESP + 0x158] */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[2]));  /* 006a3bb4 MOV dword ptr [ESP + 0x58],EDX */
    {   /* 006a3bb8 FADD float ptr [ESP + 0x54] */
        double v_ = (double)rdf32((c->r[4] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3bbc FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 006a3bc0 MOV EAX,dword ptr [ESP + 0x54] */
    fpush(c, (double)rdf32((c->r[4] + 0x16cu)));  /* 006a3bc4 FLD float ptr [ESP + 0x16c] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 006a3bcb MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 006a3bcf FADD float ptr [ESP + 0x58] */
        double v_ = (double)rdf32((c->r[4] + 0x58u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3bd3 FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 006a3bd7 MOV ECX,dword ptr [ESP + 0x58] */
    fpush(c, (double)rdf32((c->r[4] + 0x170u)));  /* 006a3bdb FLD float ptr [ESP + 0x170] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 006a3be2 MOV dword ptr [ESI + 0x20],ECX */
    {   /* 006a3be5 FADD float ptr [ESP + 0x5c] */
        double v_ = (double)rdf32((c->r[4] + 0x5cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a3be9 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x5cu));  /* 006a3bed MOV EDX,dword ptr [ESP + 0x5c] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[2]));  /* 006a3bf1 MOV dword ptr [ESI + 0x24],EDX */
    c->eip = 0x6a3bf4u; recomp_jump(c, 0x6a3c1au); return;  /* 006a3bf4 JMP 0x6a3c1a */
}
__attribute__((noinline)) void fn_006a3bf6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4931cu);  /* 006a3bf6 MOV EAX,dword ptr [0xb4931c] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 006a3bfb MOV dword ptr [ESI + 0x20],EAX */
    c->r[1] = rd32(0xb49320u);  /* 006a3bfe MOV ECX,dword ptr [0xb49320] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[1]));  /* 006a3c04 MOV dword ptr [ESI + 0x24],ECX */
    c->eip = 0x6a3c07u; recomp_jump(c, 0x6a3c1au); return;  /* 006a3c07 JMP 0x6a3c1a */
}
__attribute__((noinline)) void fn_006a3c09(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4931cu);  /* 006a3c09 MOV EDX,dword ptr [0xb4931c] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 006a3c0f MOV dword ptr [ESI + 0x20],EDX */
    c->r[0] = rd32(0xb49320u);  /* 006a3c12 MOV EAX,dword ptr [0xb49320] */
    c->eip = 0x6a3c12u; recomp_jump(c, 0x6a3c17u); return;
}
__attribute__((noinline)) void fn_006a3c17(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 006a3c17 MOV dword ptr [ESI + 0x24],EAX */
    c->eip = 0x6a3c17u; recomp_jump(c, 0x6a3c1au); return;
}
__attribute__((noinline)) void fn_006a3c1a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x330u));  /* 006a3c1a MOV ECX,dword ptr [ESP + 0x330] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x2du))) & 0xffu);  /* 006a3c21 MOV AL,byte ptr [ECX + 0x2d] */
    {   /* 006a3c24 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a3c26u; recomp_jump(c, 0x6a40a1u); return; }  /* 006a3c26 JE 0x6a40a1 */
    c->eip = 0x6a3c26u; recomp_jump(c, 0x6a3c2cu); return;
}
__attribute__((noinline)) void fn_006a3c2c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 006a3c2c MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 006a3c30 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[4] + 0xf4u);  /* 006a3c32 LEA EDX,dword ptr [ESP + 0xf4] */
    {   /* 006a3c39 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xf8u), (uint32_t)(c->r[0]));  /* 006a3c3a MOV dword ptr [ESP + 0xf8],EAX */
    wr32((c->r[4] + 0xfcu), (uint32_t)(c->r[0]));  /* 006a3c41 MOV dword ptr [ESP + 0xfc],EAX */
    wr8((c->r[4] + 0x100u), (uint8_t)((uint8_t)c->r[0]));  /* 006a3c48 MOV byte ptr [ESP + 0x100],AL */
    {   /* 006a3c4f CALL 0x748230 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a3c54u);
        recomp_call(c, 0x748230u);
    }
    c->eip = 0x6a3c4fu; recomp_jump(c, 0x6a3c54u); return;
}
__attribute__((noinline)) void fn_006a3c54(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xf4u));  /* 006a3c54 MOV EDX,dword ptr [ESP + 0xf4] */
    {   /* 006a3c5b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a3c5du; recomp_jump(c, 0x6a3de0u); return; }  /* 006a3c5d JE 0x6a3de0 */
    c->eip = 0x6a3c5du; recomp_jump(c, 0x6a3c63u); return;
}
__attribute__((noinline)) void fn_006a3c63(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xf8u));  /* 006a3c63 MOV ECX,dword ptr [ESP + 0xf8] */
    c->r[0] = c->r[1];  /* 006a3c6a MOV EAX,ECX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 006a3c6c IMUL EAX,EDI */
    {   /* 006a3c6f ADD EAX,EDX */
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
    c->r[2] = rd32(c->r[0]);  /* 006a3c71 MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0x134u), (uint32_t)(c->r[2]));  /* 006a3c73 MOV dword ptr [ESP + 0x134],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a3c7a MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a3c7d MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x13cu), (uint32_t)(c->r[0]));  /* 006a3c80 MOV dword ptr [ESP + 0x13c],EAX */
    c->r[0] = c->r[1];  /* 006a3c87 MOV EAX,ECX */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[3]);  /* 006a3c89 IMUL ECX,EBX */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[5]);  /* 006a3c8c IMUL EAX,EBP */
    wr32((c->r[4] + 0x138u), (uint32_t)(c->r[2]));  /* 006a3c8f MOV dword ptr [ESP + 0x138],EDX */
    {   /* 006a3c96 ADD EAX,dword ptr [ESP + 0xf4] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0xf4u));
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
    c->r[2] = rd32(c->r[0]);  /* 006a3c9d MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0x124u), (uint32_t)(c->r[2]));  /* 006a3c9f MOV dword ptr [ESP + 0x124],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a3ca6 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a3ca9 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x12cu), (uint32_t)(c->r[0]));  /* 006a3cac MOV dword ptr [ESP + 0x12c],EAX */
    {   /* 006a3cb3 ADD ECX,dword ptr [ESP + 0xf4] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[4] + 0xf4u));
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
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006a3cba MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x128u), (uint32_t)(c->r[2]));  /* 006a3cbd MOV dword ptr [ESP + 0x128],EDX */
    c->r[2] = rd32(c->r[1]);  /* 006a3cc4 MOV EDX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006a3cc6 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x118u), (uint32_t)(c->r[2]));  /* 006a3cc9 MOV dword ptr [ESP + 0x118],EDX */
    wr32((c->r[4] + 0x11cu), (uint32_t)(c->r[0]));  /* 006a3cd0 MOV dword ptr [ESP + 0x11c],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x118u)));  /* 006a3cd7 FLD float ptr [ESP + 0x118] */
    wr32((c->r[4] + 0x120u), (uint32_t)(c->r[1]));  /* 006a3cde MOV dword ptr [ESP + 0x120],ECX */
    {   /* 006a3ce5 FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x11cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x120u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a3cff FSTP float ptr [ESP + 0x27c] */
        wrf32((c->r[4] + 0x27cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x124u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x128u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x12cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a3d27 FSTP float ptr [ESP + 0x288] */
        wrf32((c->r[4] + 0x288u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x134u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x138u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a3d44 FSTP float ptr [ESP + 0x1f8] */
        wrf32((c->r[4] + 0x1f8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x13cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a3d56 FSTP float ptr [ESP + 0x1fc] */
        wrf32((c->r[4] + 0x1fcu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 006a3d5d FADD ST2 */
    {   /* 006a3d5f FSTP float ptr [ESP + 0x23c] */
        wrf32((c->r[4] + 0x23cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1f8u)));  /* 006a3d66 FLD float ptr [ESP + 0x1f8] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006a3d6d FADD ST1 */
    {   /* 006a3d6f FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 006a3d71 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1fcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x288u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a3d81 FSTP float ptr [ESP + 0x244] */
        wrf32((c->r[4] + 0x244u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x23cu)));  /* 006a3d88 FLD float ptr [ESP + 0x23c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 3)));  /* 006a3d8f FADD ST3 */
    {   /* 006a3d91 FSTP float ptr [ESP + 0x148] */
        wrf32((c->r[4] + 0x148u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x148u));  /* 006a3d98 MOV EDX,dword ptr [ESP + 0x148] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 006a3d9f MOV dword ptr [ESP + 0x2c],EDX */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006a3da3 FADD ST1 */
    {   /* 006a3da5 FSTP float ptr [ESP + 0x14c] */
        wrf32((c->r[4] + 0x14cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x14cu));  /* 006a3dac MOV EAX,dword ptr [ESP + 0x14c] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 006a3db3 MOV dword ptr [ESP + 0x30],EAX */
    fdrop(c);  /* 006a3db7 FSTP ST0 */
    fdrop(c);  /* 006a3db9 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x244u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x27cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a3dc9 FSTP float ptr [ESP + 0x150] */
        wrf32((c->r[4] + 0x150u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x150u));  /* 006a3dd0 MOV ECX,dword ptr [ESP + 0x150] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 006a3dd7 MOV dword ptr [ESP + 0x34],ECX */
    c->eip = 0x6a3ddbu; recomp_jump(c, 0x6a403du); return;  /* 006a3ddb JMP 0x6a403d */
}
__attribute__((noinline)) void fn_006a3de0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x330u));  /* 006a3de0 MOV EDX,dword ptr [ESP + 0x330] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[2] + 0x2eu))) & 0xffu);  /* 006a3de7 MOV AL,byte ptr [EDX + 0x2e] */
    {   /* 006a3dea TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a3decu; recomp_jump(c, 0x6a3eedu); return; }  /* 006a3dec JE 0x6a3eed */
    c->eip = 0x6a3decu; recomp_jump(c, 0x6a3df2u); return;
}
__attribute__((noinline)) void fn_006a3df2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x334u));  /* 006a3df2 MOV EAX,dword ptr [ESP + 0x334] */
    c->r[1] = rd32((c->r[0] + 0x208u));  /* 006a3df9 MOV ECX,dword ptr [EAX + 0x208] */
    c->r[1] = rd32((c->r[1] + 0x20u));  /* 006a3dff MOV ECX,dword ptr [ECX + 0x20] */
    {   /* 006a3e02 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a3e04u; recomp_jump(c, 0x6a3eedu); return; }  /* 006a3e04 JE 0x6a3eed */
    c->eip = 0x6a3e04u; recomp_jump(c, 0x6a3e0au); return;
}
__attribute__((noinline)) void fn_006a3e0a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 006a3e0a FLD float ptr [ESP + 0x18] */
    c->r[2] = (c->r[3] + c->r[3] * 2u);  /* 006a3e0e LEA EDX,dword ptr [EBX + EBX*0x2] */
    {   /* 006a3e11 FMUL float ptr [ECX + EDX*0x4] */
        double v_ = (double)rdf32((c->r[1] + c->r[2] * 4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = (c->r[1] + c->r[2] * 4u);  /* 006a3e14 LEA EAX,dword ptr [ECX + EDX*0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 006a3e17 FLD float ptr [ESP + 0x18] */
    c->r[2] = (c->r[7] + c->r[7] * 2u);  /* 006a3e1b LEA EDX,dword ptr [EDI + EDI*0x2] */
    {   /* 006a3e1e FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = (c->r[5] + c->r[5] * 2u);  /* 006a3e28 LEA EAX,dword ptr [EBP + EBP*0x2] */
    c->r[0] = (c->r[1] + c->r[0] * 4u);  /* 006a3e2c LEA EAX,dword ptr [ECX + EAX*0x4] */
    {   /* 006a3e2f FSTP float ptr [ESP + 0x220] */
        wrf32((c->r[4] + 0x220u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = (c->r[1] + c->r[2] * 4u);  /* 006a3e4a LEA EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 006a3e4d FSTP float ptr [ESP + 0x270] */
        wrf32((c->r[4] + 0x270u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a3e61 FSTP float ptr [ESP + 0x210] */
        wrf32((c->r[4] + 0x210u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a3e6f FSTP float ptr [ESP + 0x214] */
        wrf32((c->r[4] + 0x214u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 006a3e76 FADD ST2 */
    {   /* 006a3e78 FSTP float ptr [ESP + 0x230] */
        wrf32((c->r[4] + 0x230u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x210u)));  /* 006a3e7f FLD float ptr [ESP + 0x210] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006a3e86 FADD ST1 */
    {   /* 006a3e88 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 006a3e8a FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x214u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x270u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a3e9a FSTP float ptr [ESP + 0x238] */
        wrf32((c->r[4] + 0x238u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x230u)));  /* 006a3ea1 FLD float ptr [ESP + 0x230] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 3)));  /* 006a3ea8 FADD ST3 */
    {   /* 006a3eaa FSTP float ptr [ESP + 0x15c] */
        wrf32((c->r[4] + 0x15cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x15cu));  /* 006a3eb1 MOV EAX,dword ptr [ESP + 0x15c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006a3eb8 FADD ST1 */
    {   /* 006a3eba FSTP float ptr [ESP + 0x160] */
        wrf32((c->r[4] + 0x160u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x160u));  /* 006a3ec1 MOV ECX,dword ptr [ESP + 0x160] */
    fdrop(c);  /* 006a3ec8 FSTP ST0 */
    fdrop(c);  /* 006a3eca FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x238u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x220u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a3eda FSTP float ptr [ESP + 0x164] */
        wrf32((c->r[4] + 0x164u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x164u));  /* 006a3ee1 MOV EDX,dword ptr [ESP + 0x164] */
    c->eip = 0x6a3ee8u; recomp_jump(c, 0x6a4031u); return;  /* 006a3ee8 JMP 0x6a4031 */
}
__attribute__((noinline)) void fn_006a3eed(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xb0u)));  /* 006a3eed FLD float ptr [ESP + 0xb0] */
    {   /* 006a3ef4 FSUB float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a3ef8 FSTP float ptr [ESP + 0x180] */
        wrf32((c->r[4] + 0x180u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x180u));  /* 006a3eff MOV EAX,dword ptr [ESP + 0x180] */
    fpush(c, (double)rdf32((c->r[4] + 0xb4u)));  /* 006a3f06 FLD float ptr [ESP + 0xb4] */
    wr32((c->r[4] + 0xc0u), (uint32_t)(c->r[0]));  /* 006a3f0d MOV dword ptr [ESP + 0xc0],EAX */
    {   /* 006a3f14 FSUB float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a3f18 FSTP float ptr [ESP + 0x184] */
        wrf32((c->r[4] + 0x184u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x184u));  /* 006a3f1f MOV ECX,dword ptr [ESP + 0x184] */
    fpush(c, (double)rdf32((c->r[4] + 0xb8u)));  /* 006a3f26 FLD float ptr [ESP + 0xb8] */
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[1]));  /* 006a3f2d MOV dword ptr [ESP + 0xc4],ECX */
    {   /* 006a3f34 FSUB float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a3f38 FSTP float ptr [ESP + 0x188] */
        wrf32((c->r[4] + 0x188u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x188u));  /* 006a3f3f MOV EDX,dword ptr [ESP + 0x188] */
    fpush(c, (double)rdf32((c->r[4] + 0x98u)));  /* 006a3f46 FLD float ptr [ESP + 0x98] */
    wr32((c->r[4] + 0xc8u), (uint32_t)(c->r[2]));  /* 006a3f4d MOV dword ptr [ESP + 0xc8],EDX */
    {   /* 006a3f54 FSUB float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a3f58 FSTP float ptr [ESP + 0x190] */
        wrf32((c->r[4] + 0x190u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x190u));  /* 006a3f5f MOV EAX,dword ptr [ESP + 0x190] */
    fpush(c, (double)rdf32((c->r[4] + 0x9cu)));  /* 006a3f66 FLD float ptr [ESP + 0x9c] */
    wr32((c->r[4] + 0xd0u), (uint32_t)(c->r[0]));  /* 006a3f6d MOV dword ptr [ESP + 0xd0],EAX */
    {   /* 006a3f74 FSUB float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a3f78 FSTP float ptr [ESP + 0x194] */
        wrf32((c->r[4] + 0x194u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x194u));  /* 006a3f7f MOV ECX,dword ptr [ESP + 0x194] */
    fpush(c, (double)rdf32((c->r[4] + 0xa0u)));  /* 006a3f86 FLD float ptr [ESP + 0xa0] */
    wr32((c->r[4] + 0xd4u), (uint32_t)(c->r[1]));  /* 006a3f8d MOV dword ptr [ESP + 0xd4],ECX */
    {   /* 006a3f94 FSUB float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a3f98 FSTP float ptr [ESP + 0x198] */
        wrf32((c->r[4] + 0x198u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x198u));  /* 006a3f9f MOV EDX,dword ptr [ESP + 0x198] */
    wr32((c->r[4] + 0xd8u), (uint32_t)(c->r[2]));  /* 006a3fa6 MOV dword ptr [ESP + 0xd8],EDX */
    { const uint32_t left_ = rd32((c->r[4] + 0xd8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xc4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xd4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a3fc9 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a3fcb FSTP float ptr [ESP + 0x1a0] */
        wrf32((c->r[4] + 0x1a0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x1a0u));  /* 006a3fd2 MOV EAX,dword ptr [ESP + 0x1a0] */
    { const uint32_t left_ = rd32((c->r[4] + 0xc8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xd0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xd8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xc0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a3ff5 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a3ff7 FSTP float ptr [ESP + 0x1a4] */
        wrf32((c->r[4] + 0x1a4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x1a4u));  /* 006a3ffe MOV ECX,dword ptr [ESP + 0x1a4] */
    { const uint32_t left_ = rd32((c->r[4] + 0xd4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xc0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xd0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a4021 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a4023 FSTP float ptr [ESP + 0x1a8] */
        wrf32((c->r[4] + 0x1a8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x1a8u));  /* 006a402a MOV EDX,dword ptr [ESP + 0x1a8] */
    c->eip = 0x6a402au; recomp_jump(c, 0x6a4031u); return;
}
__attribute__((noinline)) void fn_006a4031(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 006a4031 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 006a4035 MOV dword ptr [ESP + 0x30],ECX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 006a4039 MOV dword ptr [ESP + 0x34],EDX */
    c->eip = 0x6a4039u; recomp_jump(c, 0x6a403du); return;
}
__attribute__((noinline)) void fn_006a403d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2cu);  /* 006a403d LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 006a4041 CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4046u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x6a4041u; recomp_jump(c, 0x6a4046u); return;
}
__attribute__((noinline)) void fn_006a4046(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006a4046 FSTP ST0 */
    c->r[0] = rd32((c->r[4] + 0x330u));  /* 006a4048 MOV EAX,dword ptr [ESP + 0x330] */
    {   /* 006a404f CMP dword ptr [EAX + 0xc],0x1 */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x6a4053u; recomp_jump(c, 0x6a4088u); return; }  /* 006a4053 JNE 0x6a4088 */
    c->eip = 0x6a4053u; recomp_jump(c, 0x6a4055u); return;
}
__attribute__((noinline)) void fn_006a4055(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x2cu);  /* 006a4055 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 006a4059 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x338u));  /* 006a405a MOV ECX,dword ptr [ESP + 0x338] */
    c->r[2] = (c->r[4] + 0x2fcu);  /* 006a4061 LEA EDX,dword ptr [ESP + 0x2fc] */
    {   /* 006a4068 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4069 ADD ECX,0x14c */
        uint32_t a_ = c->r[1], b_ = 0x14cu;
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
    {   /* 006a406f CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4074u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x6a406fu; recomp_jump(c, 0x6a4074u); return;
}
__attribute__((noinline)) void fn_006a4074(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006a4074 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 006a4076 MOV dword ptr [ESP + 0x2c],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a407a MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 006a407d MOV dword ptr [ESP + 0x30],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a4081 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 006a4084 MOV dword ptr [ESP + 0x34],EAX */
    c->eip = 0x6a4084u; recomp_jump(c, 0x6a4088u); return;
}
__attribute__((noinline)) void fn_006a4088(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 006a4088 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 006a408c MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = (c->r[6] + 0x28u);  /* 006a4090 LEA ECX,dword ptr [ESI + 0x28] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 006a4093 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 006a4095 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 006a4099 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 006a409c MOV dword ptr [ECX + 0x8],EDX */
    c->eip = 0x6a409fu; recomp_jump(c, 0x6a40beu); return;  /* 006a409f JMP 0x6a40be */
}
__attribute__((noinline)) void fn_006a40a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb482d0u);  /* 006a40a1 MOV ECX,dword ptr [0xb482d0] */
    c->r[0] = (c->r[6] + 0x28u);  /* 006a40a7 LEA EAX,dword ptr [ESI + 0x28] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006a40aa MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb482d4u);  /* 006a40ac MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006a40b2 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb482d8u);  /* 006a40b5 MOV ECX,dword ptr [0xb482d8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006a40bb MOV dword ptr [EAX + 0x8],ECX */
    c->eip = 0x6a40bbu; recomp_jump(c, 0x6a40beu); return;
}
__attribute__((noinline)) void fn_006a40be(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x330u));  /* 006a40be MOV EDX,dword ptr [ESP + 0x330] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[2] + 0x2fu))) & 0xffu);  /* 006a40c5 MOV AL,byte ptr [EDX + 0x2f] */
    {   /* 006a40c8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a40cau; recomp_jump(c, 0x6a433bu); return; }  /* 006a40ca JE 0x6a433b */
    c->eip = 0x6a40cau; recomp_jump(c, 0x6a40d0u); return;
}
__attribute__((noinline)) void fn_006a40d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 006a40d0 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 006a40d4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xe8u), (uint32_t)(c->r[0]));  /* 006a40d6 MOV dword ptr [ESP + 0xe8],EAX */
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[0]));  /* 006a40dd MOV dword ptr [ESP + 0xec],EAX */
    wr8((c->r[4] + 0xf0u), (uint8_t)((uint8_t)c->r[0]));  /* 006a40e4 MOV byte ptr [ESP + 0xf0],AL */
    c->r[0] = (c->r[4] + 0xe8u);  /* 006a40eb LEA EAX,dword ptr [ESP + 0xe8] */
    {   /* 006a40f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a40f3 CALL 0x7482e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a40f8u);
        recomp_call(c, 0x7482e0u);
    }
    c->eip = 0x6a40f3u; recomp_jump(c, 0x6a40f8u); return;
}
__attribute__((noinline)) void fn_006a40f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xe8u));  /* 006a40f8 MOV EAX,dword ptr [ESP + 0xe8] */
    {   /* 006a40ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4101u; recomp_jump(c, 0x6a4274u); return; }  /* 006a4101 JE 0x6a4274 */
    c->eip = 0x6a4101u; recomp_jump(c, 0x6a4107u); return;
}
__attribute__((noinline)) void fn_006a4107(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1acu);  /* 006a4107 LEA ECX,dword ptr [ESP + 0x1ac] */
    {   /* 006a410e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a410f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xf0u);  /* 006a4110 LEA ECX,dword ptr [ESP + 0xf0] */
    wr32((c->r[4] + 0x1b4u), (uint32_t)(0x0u));  /* 006a4117 MOV dword ptr [ESP + 0x1b4],0x0 */
    wr32((c->r[4] + 0x1b8u), (uint32_t)(0x0u));  /* 006a4122 MOV dword ptr [ESP + 0x1b8],0x0 */
    wr32((c->r[4] + 0x1bcu), (uint32_t)(0x0u));  /* 006a412d MOV dword ptr [ESP + 0x1bc],0x0 */
    wr32((c->r[4] + 0x1c0u), (uint32_t)(0x0u));  /* 006a4138 MOV dword ptr [ESP + 0x1c0],0x0 */
    wr32((c->r[4] + 0x1d4u), (uint32_t)(0x0u));  /* 006a4143 MOV dword ptr [ESP + 0x1d4],0x0 */
    wr32((c->r[4] + 0x1d8u), (uint32_t)(0x0u));  /* 006a414e MOV dword ptr [ESP + 0x1d8],0x0 */
    wr32((c->r[4] + 0x1dcu), (uint32_t)(0x0u));  /* 006a4159 MOV dword ptr [ESP + 0x1dc],0x0 */
    wr32((c->r[4] + 0x1e0u), (uint32_t)(0x0u));  /* 006a4164 MOV dword ptr [ESP + 0x1e0],0x0 */
    wr32((c->r[4] + 0x1c4u), (uint32_t)(0x0u));  /* 006a416f MOV dword ptr [ESP + 0x1c4],0x0 */
    wr32((c->r[4] + 0x1c8u), (uint32_t)(0x0u));  /* 006a417a MOV dword ptr [ESP + 0x1c8],0x0 */
    wr32((c->r[4] + 0x1ccu), (uint32_t)(0x0u));  /* 006a4185 MOV dword ptr [ESP + 0x1cc],0x0 */
    wr32((c->r[4] + 0x1d0u), (uint32_t)(0x0u));  /* 006a4190 MOV dword ptr [ESP + 0x1d0],0x0 */
    {   /* 006a419b CALL 0x4b7510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a41a0u);
        recomp_call(c, 0x4b7510u);
    }
    c->eip = 0x6a419bu; recomp_jump(c, 0x6a41a0u); return;
}
__attribute__((noinline)) void fn_006a41a0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1ccu);  /* 006a41a0 LEA EDX,dword ptr [ESP + 0x1cc] */
    {   /* 006a41a7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a41a8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xf0u);  /* 006a41a9 LEA ECX,dword ptr [ESP + 0xf0] */
    {   /* 006a41b0 CALL 0x4b7510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a41b5u);
        recomp_call(c, 0x4b7510u);
    }
    c->eip = 0x6a41b0u; recomp_jump(c, 0x6a41b5u); return;
}
__attribute__((noinline)) void fn_006a41b5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1bcu);  /* 006a41b5 LEA EAX,dword ptr [ESP + 0x1bc] */
    {   /* 006a41bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a41bd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xf0u);  /* 006a41be LEA ECX,dword ptr [ESP + 0xf0] */
    {   /* 006a41c5 CALL 0x4b7510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a41cau);
        recomp_call(c, 0x4b7510u);
    }
    c->eip = 0x6a41c5u; recomp_jump(c, 0x6a41cau); return;
}
__attribute__((noinline)) void fn_006a41ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006a41ca MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 006a41ce PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x290u);  /* 006a41cf LEA EDX,dword ptr [ESP + 0x290] */
    {   /* 006a41d6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1c4u);  /* 006a41d7 LEA ECX,dword ptr [ESP + 0x1c4] */
    {   /* 006a41de CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a41e3u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a41deu; recomp_jump(c, 0x6a41e3u); return;
}
__attribute__((noinline)) void fn_006a41e3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006a41e3 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 006a41e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2b0u);  /* 006a41e8 LEA ECX,dword ptr [ESP + 0x2b0] */
    {   /* 006a41ef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1d4u);  /* 006a41f0 LEA ECX,dword ptr [ESP + 0x1d4] */
    {   /* 006a41f7 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a41fcu);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a41f7u; recomp_jump(c, 0x6a41fcu); return;
}
__attribute__((noinline)) void fn_006a41fc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006a41fc MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 006a4200 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2c0u);  /* 006a4201 LEA EAX,dword ptr [ESP + 0x2c0] */
    {   /* 006a4208 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1b4u);  /* 006a4209 LEA ECX,dword ptr [ESP + 0x1b4] */
    {   /* 006a4210 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4215u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a4210u; recomp_jump(c, 0x6a4215u); return;
}
__attribute__((noinline)) void fn_006a4215(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x28cu);  /* 006a4215 LEA ECX,dword ptr [ESP + 0x28c] */
    {   /* 006a421c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24cu);  /* 006a421d LEA EDX,dword ptr [ESP + 0x24c] */
    {   /* 006a4224 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2b4u);  /* 006a4225 LEA EAX,dword ptr [ESP + 0x2b4] */
    {   /* 006a422c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x310u);  /* 006a422d LEA ECX,dword ptr [ESP + 0x310] */
    {   /* 006a4234 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2ccu);  /* 006a4235 LEA ECX,dword ptr [ESP + 0x2cc] */
    {   /* 006a423c CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4241u);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a423cu; recomp_jump(c, 0x6a4241u); return;
}
__attribute__((noinline)) void fn_006a4241(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a4241 MOV ECX,EAX */
    {   /* 006a4243 CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4248u);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a4243u; recomp_jump(c, 0x6a4248u); return;
}
__attribute__((noinline)) void fn_006a4248(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x248u));  /* 006a4248 MOV EAX,dword ptr [ESP + 0x248] */
    c->r[1] = rd32((c->r[4] + 0x24cu));  /* 006a424f MOV ECX,dword ptr [ESP + 0x24c] */
    c->r[2] = (c->r[6] + 0x34u);  /* 006a4256 LEA EDX,dword ptr [ESI + 0x34] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006a4259 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x250u));  /* 006a425b MOV EAX,dword ptr [ESP + 0x250] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006a4262 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x254u));  /* 006a4265 MOV ECX,dword ptr [ESP + 0x254] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006a426c MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x6a426fu; recomp_jump(c, 0x6a435cu); return;  /* 006a426f JMP 0x6a435c */
}
__attribute__((noinline)) void fn_006a4274(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x334u));  /* 006a4274 MOV EDX,dword ptr [ESP + 0x334] */
    c->r[0] = rd32((c->r[2] + 0x208u));  /* 006a427b MOV EAX,dword ptr [EDX + 0x208] */
    c->r[0] = rd32((c->r[0] + 0x24u));  /* 006a4281 MOV EAX,dword ptr [EAX + 0x24] */
    {   /* 006a4284 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 006a4286 MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x6a428au; recomp_jump(c, 0x6a433bu); return; }  /* 006a428a JE 0x6a433b */
    c->eip = 0x6a428au; recomp_jump(c, 0x6a4290u); return;
}
__attribute__((noinline)) void fn_006a4290(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006a4290 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 006a4294 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006a4295 MOV ECX,EBX */
    c->r[2] = (c->r[4] + 0x2a0u);  /* 006a4297 LEA EDX,dword ptr [ESP + 0x2a0] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006a429e SHL ECX,0x4 */
    {   /* 006a42a1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a42a2 ADD ECX,EAX */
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
    {   /* 006a42a4 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a42a9u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a42a4u; recomp_jump(c, 0x6a42a9u); return;
}
__attribute__((noinline)) void fn_006a42a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006a42a9 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 006a42ad MOV EBX,dword ptr [ESP + 0x28] */
    {   /* 006a42b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2e0u);  /* 006a42b2 LEA ECX,dword ptr [ESP + 0x2e0] */
    {   /* 006a42b9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 006a42ba MOV ECX,EBP */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006a42bc SHL ECX,0x4 */
    {   /* 006a42bf ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 006a42c1 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a42c6u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a42c1u; recomp_jump(c, 0x6a42c6u); return;
}
__attribute__((noinline)) void fn_006a42c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006a42c6 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = c->r[7];  /* 006a42ca MOV ECX,EDI */
    {   /* 006a42cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2d0u);  /* 006a42cd LEA EAX,dword ptr [ESP + 0x2d0] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006a42d4 SHL ECX,0x4 */
    {   /* 006a42d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a42d8 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 006a42da CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a42dfu);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a42dau; recomp_jump(c, 0x6a42dfu); return;
}
__attribute__((noinline)) void fn_006a42df(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x29cu);  /* 006a42df LEA ECX,dword ptr [ESP + 0x29c] */
    {   /* 006a42e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x25cu);  /* 006a42e7 LEA EDX,dword ptr [ESP + 0x25c] */
    {   /* 006a42ee PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2e4u);  /* 006a42ef LEA EAX,dword ptr [ESP + 0x2e4] */
    {   /* 006a42f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x320u);  /* 006a42f7 LEA ECX,dword ptr [ESP + 0x320] */
    {   /* 006a42fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2dcu);  /* 006a42ff LEA ECX,dword ptr [ESP + 0x2dc] */
    {   /* 006a4306 CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a430bu);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a4306u; recomp_jump(c, 0x6a430bu); return;
}
__attribute__((noinline)) void fn_006a430b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a430b MOV ECX,EAX */
    {   /* 006a430d CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4312u);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a430du; recomp_jump(c, 0x6a4312u); return;
}
__attribute__((noinline)) void fn_006a4312(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x258u));  /* 006a4312 MOV EAX,dword ptr [ESP + 0x258] */
    c->r[1] = rd32((c->r[4] + 0x25cu));  /* 006a4319 MOV ECX,dword ptr [ESP + 0x25c] */
    c->r[2] = (c->r[6] + 0x34u);  /* 006a4320 LEA EDX,dword ptr [ESI + 0x34] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006a4323 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x260u));  /* 006a4325 MOV EAX,dword ptr [ESP + 0x260] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006a432c MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x264u));  /* 006a432f MOV ECX,dword ptr [ESP + 0x264] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006a4336 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x6a4339u; recomp_jump(c, 0x6a435cu); return;  /* 006a4339 JMP 0x6a435c */
}
__attribute__((noinline)) void fn_006a433b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacf830u);  /* 006a433b MOV EAX,dword ptr [0xacf830] */
    c->r[2] = (c->r[6] + 0x34u);  /* 006a4340 LEA EDX,dword ptr [ESI + 0x34] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006a4343 MOV dword ptr [EDX],EAX */
    c->r[1] = rd32(0xacf834u);  /* 006a4345 MOV ECX,dword ptr [0xacf834] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006a434b MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32(0xacf838u);  /* 006a434e MOV EAX,dword ptr [0xacf838] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006a4353 MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = rd32(0xacf83cu);  /* 006a4356 MOV ECX,dword ptr [0xacf83c] */
    c->eip = 0x6a4356u; recomp_jump(c, 0x6a435cu); return;
}
__attribute__((noinline)) void fn_006a435c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x330u));  /* 006a435c MOV EAX,dword ptr [ESP + 0x330] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 006a4363 MOV dword ptr [EDX + 0xc],ECX */
    c->r[2] = (c->r[4] + 0x28u);  /* 006a4366 LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 006a436a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x18u);  /* 006a436b LEA ECX,dword ptr [EAX + 0x18] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 006a436e MOV dword ptr [ESP + 0x2c],ESI */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[6]));  /* 006a4372 MOV dword ptr [EAX + 0x28],ESI */
    {   /* 006a4375 CALL 0x6e2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a437au);
        recomp_call(c, 0x6e2480u);
    }
    c->eip = 0x6a4375u; recomp_jump(c, 0x6a437au); return;
}
__attribute__((noinline)) void fn_006a437a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x330u));  /* 006a437a MOV EAX,dword ptr [ESP + 0x330] */
    {   /* 006a4381 CMP dword ptr [EAX],0x1 */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x6a4384u; recomp_jump(c, 0x6a438eu); return; }  /* 006a4384 JNE 0x6a438e */
    c->eip = 0x6a4384u; recomp_jump(c, 0x6a4386u); return;
}
__attribute__((noinline)) void fn_006a4386(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a4386 MOV ECX,EAX */
    {   /* 006a4388 CMP dword ptr [ECX + 0x4],0x1 */
        uint32_t ad_ = (c->r[1] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x6a438cu; recomp_jump(c, 0x6a43aeu); return; }  /* 006a438c JE 0x6a43ae */
    c->eip = 0x6a438cu; recomp_jump(c, 0x6a438eu); return;
}
__attribute__((noinline)) void fn_006a438e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 006a438e MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 006a4392 INC EAX */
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
    {   /* 006a4393 CMP AX,word ptr [ESP + 0x130] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[4] + 0x130u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 006a439b MOV dword ptr [ESP + 0x38],EAX */
    if (c->eflags_cf) { c->eip = 0x6a439fu; recomp_jump(c, 0x6a3635u); return; }  /* 006a439f JB 0x6a3635 */
    c->eip = 0x6a439fu; recomp_jump(c, 0x6a43a5u); return;
}
__attribute__((noinline)) void fn_006a43a5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 006a43a5 MOV EDI,dword ptr [ESP + 0x24] */
    c->eip = 0x6a43a9u; recomp_jump(c, 0x6a3617u); return;  /* 006a43a9 JMP 0x6a3617 */
}
__attribute__((noinline)) void fn_006a43ae(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x17u))) & 0xffu);  /* 006a43ae MOV AL,byte ptr [ESP + 0x17] */
    {   /* 006a43b2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a43b4u; recomp_jump(c, 0x6a43bfu); return; }  /* 006a43b4 JE 0x6a43bf */
    c->eip = 0x6a43b4u; recomp_jump(c, 0x6a43b6u); return;
}
__attribute__((noinline)) void fn_006a43b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 006a43b6 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 006a43ba CALL 0x748050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a43bfu);
        recomp_call(c, 0x748050u);
    }
    c->eip = 0x6a43bau; recomp_jump(c, 0x6a43bfu); return;
}
__attribute__((noinline)) void fn_006a43bf(X86 *RECOMP_CTX c) {
    {   /* 006a43bf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a43c0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a43c1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a43c2 MOV AL,0x1 */
    {   /* 006a43c4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a43c5 ADD ESP,0x314 */
        uint32_t a_ = c->r[4], b_ = 0x314u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a43cb RET */
}
__attribute__((noinline)) void fn_006a43d0(X86 *RECOMP_CTX c) {
    {   /* 006a43d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 006a43d1 MOV EBP,ESP */
    {   /* 006a43d3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a43d6 SUB ESP,0x30c */
        uint32_t a_ = c->r[4], b_ = 0x30cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a43dc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x10u));  /* 006a43dd MOV EBX,dword ptr [EBP + 0x10] */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 006a43e0 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 006a43e3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x14u));  /* 006a43e4 MOV ESI,dword ptr [EBP + 0x14] */
    {   /* 006a43e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a43e8 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a43ea CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6a43ecu; recomp_jump(c, 0x6a5095u); return; }  /* 006a43ec JE 0x6a5095 */
    c->eip = 0x6a43ecu; recomp_jump(c, 0x6a43f2u); return;
}
__attribute__((noinline)) void fn_006a43f2(X86 *RECOMP_CTX c) {
    {   /* 006a43f2 CMP dword ptr [ESI + 0x20c],EDI */
        uint32_t ad_ = (c->r[6] + 0x20cu);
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
    if (!c->eflags_zf) { c->eip = 0x6a43f8u; recomp_jump(c, 0x6a5095u); return; }  /* 006a43f8 JNE 0x6a5095 */
    c->eip = 0x6a43f8u; recomp_jump(c, 0x6a43feu); return;
}
__attribute__((noinline)) void fn_006a43fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006a43fe MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006a4400 MOV ECX,ESI */
    {   /* 006a4402 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6a4405u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a4402u; recomp_jump(c, 0x6a4405u); return;
}
__attribute__((noinline)) void fn_006a4405(X86 *RECOMP_CTX c) {
    {   /* 006a4405 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6a4407u; recomp_jump(c, 0x6a441eu); return; }  /* 006a4407 JE 0x6a441e */
    c->eip = 0x6a4407u; recomp_jump(c, 0x6a4409u); return;
}
__attribute__((noinline)) void fn_006a4409(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 006a4409 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6a4409u; recomp_jump(c, 0x6a4410u); return;
}
__attribute__((noinline)) void fn_006a4410(X86 *RECOMP_CTX c) {
    {   /* 006a4410 CMP EAX,0xb48ec8 */
        uint32_t a_ = c->r[0], b_ = 0xb48ec8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4415u; recomp_jump(c, 0x6a4449u); return; }  /* 006a4415 JE 0x6a4449 */
    c->eip = 0x6a4415u; recomp_jump(c, 0x6a4417u); return;
}
__attribute__((noinline)) void fn_006a4417(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 006a4417 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 006a441a CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6a441cu; recomp_jump(c, 0x6a4410u); return; }  /* 006a441c JNE 0x6a4410 */
    c->eip = 0x6a441cu; recomp_jump(c, 0x6a441eu); return;
}
__attribute__((noinline)) void fn_006a441e(X86 *RECOMP_CTX c) {
    {   /* 006a441e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a441f PUSH 0xb48dac */
        uint32_t v_ = 0xb48dacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4424 CALL 0x405030 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4429u);
        recomp_call(c, 0x405030u);
    }
    c->eip = 0x6a4424u; recomp_jump(c, 0x6a4429u); return;
}
__attribute__((noinline)) void fn_006a4429(X86 *RECOMP_CTX c) {
    {   /* 006a4429 ADD ESP,0x8 */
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
    {   /* 006a442c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a442eu; recomp_jump(c, 0x6a446fu); return; }  /* 006a442e JE 0x6a446f */
    c->eip = 0x6a442eu; recomp_jump(c, 0x6a4430u); return;
}
__attribute__((noinline)) void fn_006a4430(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 006a4430 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 006a4433 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 006a4436 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4437 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4438 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4439 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a443a CALL 0x6a34a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a443fu);
        recomp_call(c, 0x6a34a0u);
    }
    c->eip = 0x6a443au; recomp_jump(c, 0x6a443fu); return;
}
__attribute__((noinline)) void fn_006a443f(X86 *RECOMP_CTX c) {
    {   /* 006a443f ADD ESP,0x10 */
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
    {   /* 006a4442 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a4443 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a4444 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 006a4445 MOV ESP,EBP */
    {   /* 006a4447 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a4448 RET */
}
__attribute__((noinline)) void fn_006a4449(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 006a4449 MOV ECX,dword ptr [ESI + 0x208] */
    {   /* 006a444f CMP word ptr [ECX + 0x44],0x1 */
        uint32_t ad_ = (c->r[1] + 0x44u);
        uint32_t a_ = rd16(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a4454u; recomp_jump(c, 0x6a446fu); return; }  /* 006a4454 JNE 0x6a446f */
    c->eip = 0x6a4454u; recomp_jump(c, 0x6a4456u); return;
}
__attribute__((noinline)) void fn_006a4456(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 006a4456 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 006a4459 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 006a445c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a445d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a445e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a445f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4460 CALL 0x6a2640 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4465u);
        recomp_call(c, 0x6a2640u);
    }
    c->eip = 0x6a4460u; recomp_jump(c, 0x6a4465u); return;
}
__attribute__((noinline)) void fn_006a4465(X86 *RECOMP_CTX c) {
    {   /* 006a4465 ADD ESP,0x10 */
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
    {   /* 006a4468 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a4469 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a446a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 006a446b MOV ESP,EBP */
    {   /* 006a446d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a446e RET */
}
__attribute__((noinline)) void fn_006a446f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 006a446f MOV EAX,dword ptr [EBP + 0x8] */
    fpush(c, (double)rdf32(c->r[0]));  /* 006a4472 FLD float ptr [EAX] */
    c->r[3] = (c->r[6] + 0x14cu);  /* 006a4474 LEA EBX,dword ptr [ESI + 0x14c] */
    {   /* 006a447a FSUB float ptr [EBX + 0x24] */
        double v_ = (double)rdf32((c->r[3] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a447d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x188u);  /* 006a447e LEA ECX,dword ptr [ESP + 0x188] */
    {   /* 006a4485 FSTP float ptr [ESP + 0x1b8] */
        wrf32((c->r[4] + 0x1b8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 006a448c FLD float ptr [EAX + 0x4] */
    {   /* 006a448f FSUB float ptr [EBX + 0x28] */
        double v_ = (double)rdf32((c->r[3] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a4492 FSTP float ptr [ESP + 0x1bc] */
        wrf32((c->r[4] + 0x1bcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 006a4499 FLD float ptr [EAX + 0x8] */
    c->r[0] = (c->r[4] + 0x1b8u);  /* 006a449c LEA EAX,dword ptr [ESP + 0x1b8] */
    {   /* 006a44a3 FSUB float ptr [EBX + 0x2c] */
        double v_ = (double)rdf32((c->r[3] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a44a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a44a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a44a8 FSTP float ptr [ESP + 0x1c8] */
        wrf32((c->r[4] + 0x1c8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006a44af FLD float ptr [0x9eb4e0] */
    {   /* 006a44b5 FDIV float ptr [EBX + 0x30] */
        double v_ = (double)rdf32((c->r[3] + 0x30u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 006a44b8 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a44bc CALL 0x717120 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a44c1u);
        recomp_call(c, 0x717120u);
    }
    c->eip = 0x6a44bcu; recomp_jump(c, 0x6a44c1u); return;
}
__attribute__((noinline)) void fn_006a44c1(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 006a44c8 MOV EDX,dword ptr [EBP + 0xc] */
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 006a44cb FLD float ptr [ESP + 0x20] */
    {   /* 006a44cf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a44d0 FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a44d3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = (c->r[4] + 0x198u);  /* 006a44da LEA EAX,dword ptr [ESP + 0x198] */
    {   /* 006a44e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a44e2 FSTP float ptr [ESP + 0x1b4] */
        wrf32((c->r[4] + 0x1b4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a44e9 FSTP float ptr [ESP + 0x1b8] */
        wrf32((c->r[4] + 0x1b8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a44f0 FSTP float ptr [ESP + 0x1bc] */
        wrf32((c->r[4] + 0x1bcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a44f7 CALL 0x717120 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a44fcu);
        recomp_call(c, 0x717120u);
    }
    c->eip = 0x6a44f7u; recomp_jump(c, 0x6a44fcu); return;
}
__attribute__((noinline)) void fn_006a44fc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 006a44fc FLD float ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 006a4500 MOV ECX,dword ptr [ESI + 0x208] */
    {   /* 006a4506 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a4509 ADD ESP,0x18 */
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
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 006a450c FLD float ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x1bu), (uint8_t)(0x0u));  /* 006a4510 MOV byte ptr [ESP + 0x1b],0x0 */
    {   /* 006a4515 FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a451e FSTP float ptr [ESP + 0x1c0] */
        wrf32((c->r[4] + 0x1c0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a4525 FSTP float ptr [ESP + 0x1c4] */
        wrf32((c->r[4] + 0x1c4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a452c FSTP float ptr [ESP + 0x1c8] */
        wrf32((c->r[4] + 0x1c8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[1]);  /* 006a4533 MOV EDX,dword ptr [ECX] */
    {   /* 006a4535 CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6a4538u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a4535u; recomp_jump(c, 0x6a4538u); return;
}
__attribute__((noinline)) void fn_006a4538(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xecu), (uint32_t)(c->r[7]));  /* 006a4538 MOV dword ptr [ESP + 0xec],EDI */
    wr32((c->r[4] + 0xf0u), (uint32_t)(c->r[7]));  /* 006a453f MOV dword ptr [ESP + 0xf0],EDI */
    wr8((c->r[4] + 0xf4u), (uint8_t)(0x0u));  /* 006a4546 MOV byte ptr [ESP + 0xf4],0x0 */
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 006a454e MOV byte ptr [ESP + 0x13],0x0 */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[0]));  /* 006a4553 MOV dword ptr [ESP + 0x74],EAX */
    c->r[0] = rd32((c->r[6] + 0x208u));  /* 006a4557 MOV EAX,dword ptr [ESI + 0x208] */
    c->r[7] = rd32((c->r[0] + 0x1cu));  /* 006a455d MOV EDI,dword ptr [EAX + 0x1c] */
    {   /* 006a4560 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[0];  /* 006a4562 MOV ECX,EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 006a4564 MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[7]));  /* 006a4568 MOV dword ptr [ESP + 0xc4],EDI */
    if (!c->eflags_zf) { c->eip = 0x6a456fu; recomp_jump(c, 0x6a45a1u); return; }  /* 006a456f JNE 0x6a45a1 */
    c->eip = 0x6a456fu; recomp_jump(c, 0x6a4571u); return;
}
__attribute__((noinline)) void fn_006a4571(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x34u));  /* 006a4571 MOV ECX,dword ptr [ECX + 0x34] */
    {   /* 006a4574 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4576u; recomp_jump(c, 0x6a45a1u); return; }  /* 006a4576 JE 0x6a45a1 */
    c->eip = 0x6a4576u; recomp_jump(c, 0x6a4578u); return;
}
__attribute__((noinline)) void fn_006a4578(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006a4578 MOV EAX,dword ptr [ECX] */
    {   /* 006a457a CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6a457du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a457au; recomp_jump(c, 0x6a457du); return;
}
__attribute__((noinline)) void fn_006a457d(X86 *RECOMP_CTX c) {
    {   /* 006a457d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a457fu; recomp_jump(c, 0x6a45a1u); return; }  /* 006a457f JE 0x6a45a1 */
    c->eip = 0x6a457fu; recomp_jump(c, 0x6a4581u); return;
}
__attribute__((noinline)) void fn_006a4581(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006a4581 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006a4585 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4587 CALL 0x747fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a458cu);
        recomp_call(c, 0x747fe0u);
    }
    c->eip = 0x6a4587u; recomp_jump(c, 0x6a458cu); return;
}
__attribute__((noinline)) void fn_006a458c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xecu);  /* 006a458c LEA ECX,dword ptr [ESP + 0xec] */
    {   /* 006a4593 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006a4594 MOV ECX,dword ptr [ESP + 0x18] */
    wr8((c->r[4] + 0x17u), (uint8_t)((uint8_t)c->r[0]));  /* 006a4598 MOV byte ptr [ESP + 0x17],AL */
    {   /* 006a459c CALL 0x748090 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a45a1u);
        recomp_call(c, 0x748090u);
    }
    c->eip = 0x6a459cu; recomp_jump(c, 0x6a45a1u); return;
}
__attribute__((noinline)) void fn_006a45a1(X86 *RECOMP_CTX c) {
    {   /* 006a45a1 CMP word ptr [ESP + 0x74],0x0 */
        uint32_t ad_ = (c->r[4] + 0x74u);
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 006a45a7 MOV dword ptr [ESP + 0x3c],0x0 */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x6a45afu; recomp_jump(c, 0x6a45d4u); return; }  /* 006a45af JA 0x6a45d4 */
    c->eip = 0x6a45afu; recomp_jump(c, 0x6a45b1u); return;
}
__attribute__((noinline)) void fn_006a45b1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 006a45b1 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 006a45b5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a45b7u; recomp_jump(c, 0x6a45c2u); return; }  /* 006a45b7 JE 0x6a45c2 */
    c->eip = 0x6a45b7u; recomp_jump(c, 0x6a45b9u); return;
}
__attribute__((noinline)) void fn_006a45b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006a45b9 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006a45bd CALL 0x748050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a45c2u);
        recomp_call(c, 0x748050u);
    }
    c->eip = 0x6a45bdu; recomp_jump(c, 0x6a45c2u); return;
}
__attribute__((noinline)) void fn_006a45c2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1bu))) & 0xffu);  /* 006a45c2 MOV AL,byte ptr [ESP + 0x1b] */
    {   /* 006a45c6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a45c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a45c8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 006a45c9 MOV ESP,EBP */
    {   /* 006a45cb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a45cc RET */
}
__attribute__((noinline)) void fn_006a45cd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xc4u));  /* 006a45cd MOV EDI,dword ptr [ESP + 0xc4] */
    c->eip = 0x6a45cdu; recomp_jump(c, 0x6a45d4u); return;
}
__attribute__((noinline)) void fn_006a45d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 006a45d4 MOV ECX,dword ptr [ESI + 0x208] */
    c->r[2] = rd32(c->r[1]);  /* 006a45da MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[4] + 0x20u);  /* 006a45dc LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 006a45e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x30u);  /* 006a45e1 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 006a45e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 006a45e6 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006a45ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 006a45eb MOV EAX,dword ptr [ESP + 0x48] */
    {   /* 006a45ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a45f0 CALL dword ptr [EDX + 0x60] */
        uint32_t t_ = rd32((c->r[2] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x6a45f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a45f0u; recomp_jump(c, 0x6a45f3u); return;
}
__attribute__((noinline)) void fn_006a45f3(X86 *RECOMP_CTX c) {
    {   /* 006a45f3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0xcu)));  /* 006a45f5 MOVZX EAX,word ptr [ESP + 0xc] */
    if (!c->eflags_zf) { c->eip = 0x6a45fau; recomp_jump(c, 0x6a4659u); return; }  /* 006a45fa JNE 0x6a4659 */
    c->eip = 0x6a45fau; recomp_jump(c, 0x6a45fcu); return;
}
__attribute__((noinline)) void fn_006a45fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xf0u));  /* 006a45fc MOV ECX,dword ptr [ESP + 0xf0] */
    c->r[2] = rd32((c->r[4] + 0xecu));  /* 006a4603 MOV EDX,dword ptr [ESP + 0xec] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 006a460a IMUL EAX,ECX */
    c->r[7] = rd32((c->r[0] + c->r[2]));  /* 006a460d MOV EDI,dword ptr [EAX + EDX*0x1] */
    {   /* 006a4610 ADD EAX,EDX */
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
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 006a4612 MOV dword ptr [ESP + 0x40],EDI */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 006a4616 MOV EDI,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 006a4619 MOV dword ptr [ESP + 0x44],EDI */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a461d MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 006a4620 MOV dword ptr [ESP + 0x48],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x2cu)));  /* 006a4624 MOVZX EAX,word ptr [ESP + 0x2c] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 006a4629 IMUL EAX,ECX */
    c->r[7] = rd32((c->r[0] + c->r[2]));  /* 006a462c MOV EDI,dword ptr [EAX + EDX*0x1] */
    {   /* 006a462f ADD EAX,EDX */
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
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[7]));  /* 006a4631 MOV dword ptr [ESP + 0x68],EDI */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 006a4635 MOV EDI,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[7]));  /* 006a4638 MOV dword ptr [ESP + 0x6c],EDI */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a463c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[0]));  /* 006a463f MOV dword ptr [ESP + 0x70],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x20u)));  /* 006a4643 MOVZX EAX,word ptr [ESP + 0x20] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 006a4648 IMUL EAX,ECX */
    c->r[1] = rd32((c->r[0] + c->r[2]));  /* 006a464b MOV ECX,dword ptr [EAX + EDX*0x1] */
    {   /* 006a464e ADD EAX,EDX */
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
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[1]));  /* 006a4650 MOV dword ptr [ESP + 0x5c],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a4654 MOV EDX,dword ptr [EAX + 0x4] */
    c->eip = 0x6a4657u; recomp_jump(c, 0x6a46a6u); return;  /* 006a4657 JMP 0x6a46a6 */
}
__attribute__((noinline)) void fn_006a4659(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 006a4659 LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[2] = (c->r[7] + c->r[1] * 4u);  /* 006a465c LEA EDX,dword ptr [EDI + ECX*0x4] */
    c->r[0] = rd32(c->r[2]);  /* 006a465f MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 006a4661 MOV dword ptr [ESP + 0x40],EAX */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 006a4665 MOV ECX,dword ptr [EDX + 0x4] */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x2cu)));  /* 006a4668 MOVZX EAX,word ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[1]));  /* 006a466d MOV dword ptr [ESP + 0x44],ECX */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 006a4671 MOV EDX,dword ptr [EDX + 0x8] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 006a4674 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[1] = (c->r[7] + c->r[0] * 4u);  /* 006a4677 LEA ECX,dword ptr [EDI + EAX*0x4] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[2]));  /* 006a467a MOV dword ptr [ESP + 0x48],EDX */
    c->r[2] = rd32(c->r[1]);  /* 006a467e MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[2]));  /* 006a4680 MOV dword ptr [ESP + 0x68],EDX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006a4684 MOV EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[0]));  /* 006a4687 MOV dword ptr [ESP + 0x6c],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x20u)));  /* 006a468b MOVZX EAX,word ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006a4690 MOV ECX,dword ptr [ECX + 0x8] */
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 006a4693 LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[7] + c->r[2] * 4u);  /* 006a4696 LEA EAX,dword ptr [EDI + EDX*0x4] */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[1]));  /* 006a4699 MOV dword ptr [ESP + 0x70],ECX */
    c->r[1] = rd32(c->r[0]);  /* 006a469d MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[1]));  /* 006a469f MOV dword ptr [ESP + 0x5c],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a46a3 MOV EDX,dword ptr [EAX + 0x4] */
    c->eip = 0x6a46a3u; recomp_jump(c, 0x6a46a6u); return;
}
__attribute__((noinline)) void fn_006a46a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 006a46a6 MOV ECX,dword ptr [EBP + 0x10] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 006a46a9 MOV dword ptr [ESP + 0x60],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a46ad MOV EAX,dword ptr [EAX + 0x8] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x10u))) & 0xffu);  /* 006a46b0 MOV DL,byte ptr [ECX + 0x10] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 006a46b3 MOV dword ptr [ESP + 0x64],EAX */
    wr8((c->r[4] + 0xb4u), (uint8_t)((uint8_t)c->r[2]));  /* 006a46b7 MOV byte ptr [ESP + 0xb4],DL */
    c->r[0] = (c->r[4] + 0x24u);  /* 006a46be LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 006a46c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 006a46c3 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 006a46c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0xbcu));  /* 006a46c8 MOV ECX,dword ptr [ESP + 0xbc] */
    c->r[2] = (c->r[4] + 0x60u);  /* 006a46cf LEA EDX,dword ptr [ESP + 0x60] */
    {   /* 006a46d3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x90u);  /* 006a46d4 LEA EAX,dword ptr [ESP + 0x90] */
    {   /* 006a46db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a46dc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x70u);  /* 006a46dd LEA EDX,dword ptr [ESP + 0x70] */
    {   /* 006a46e1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x80u);  /* 006a46e2 LEA EAX,dword ptr [ESP + 0x80] */
    {   /* 006a46e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 006a46ea LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 006a46ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1e0u);  /* 006a46ef LEA EDX,dword ptr [ESP + 0x1e0] */
    {   /* 006a46f6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1c0u);  /* 006a46f7 LEA EAX,dword ptr [ESP + 0x1c0] */
    {   /* 006a46fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a46ff CALL 0x6b5080 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4704u);
        recomp_call(c, 0x6b5080u);
    }
    c->eip = 0x6a46ffu; recomp_jump(c, 0x6a4704u); return;
}
__attribute__((noinline)) void fn_006a4704(X86 *RECOMP_CTX c) {
    {   /* 006a4704 ADD ESP,0x28 */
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
    {   /* 006a4707 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4709u; recomp_jump(c, 0x6a505eu); return; }  /* 006a4709 JE 0x6a505e */
    c->eip = 0x6a4709u; recomp_jump(c, 0x6a470fu); return;
}
__attribute__((noinline)) void fn_006a470f(X86 *RECOMP_CTX c) {
    {   /* 006a470f PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1fu), (uint8_t)(0x1u));  /* 006a4711 MOV byte ptr [ESP + 0x1f],0x1 */
    {   /* 006a4716 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a471bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a4716u; recomp_jump(c, 0x6a471bu); return;
}
__attribute__((noinline)) void fn_006a471b(X86 *RECOMP_CTX c) {
    {   /* 006a471b ADD ESP,0x4 */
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
    {   /* 006a471e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4720u; recomp_jump(c, 0x6a472eu); return; }  /* 006a4720 JE 0x6a472e */
    c->eip = 0x6a4720u; recomp_jump(c, 0x6a4722u); return;
}
__attribute__((noinline)) void fn_006a4722(X86 *RECOMP_CTX c) {
    {   /* 006a4722 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a4723 MOV ECX,EAX */
    {   /* 006a4725 CALL 0x6a25a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a472au);
        recomp_call(c, 0x6a25a0u);
    }
    c->eip = 0x6a4725u; recomp_jump(c, 0x6a472au); return;
}
__attribute__((noinline)) void fn_006a472a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006a472a MOV ESI,EAX */
    c->eip = 0x6a472cu; recomp_jump(c, 0x6a4730u); return;  /* 006a472c JMP 0x6a4730 */
}
__attribute__((noinline)) void fn_006a472e(X86 *RECOMP_CTX c) {
    {   /* 006a472e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a472eu; recomp_jump(c, 0x6a4730u); return;
}
__attribute__((noinline)) void fn_006a4730(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 006a4730 MOV EDI,dword ptr [EBP + 0x10] */
    {   /* 006a4733 CMP dword ptr [EDI + 0xc],0x1 */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x6a4737u; recomp_jump(c, 0x6a47c9u); return; }  /* 006a4737 JNE 0x6a47c9 */
    c->eip = 0x6a4737u; recomp_jump(c, 0x6a473du); return;
}
__attribute__((noinline)) void fn_006a473d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x84u);  /* 006a473d LEA ECX,dword ptr [ESP + 0x84] */
    {   /* 006a4744 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2b4u);  /* 006a4745 LEA EDX,dword ptr [ESP + 0x2b4] */
    {   /* 006a474c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006a474d MOV ECX,EBX */
    {   /* 006a474f CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4754u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x6a474fu; recomp_jump(c, 0x6a4754u); return;
}
__attribute__((noinline)) void fn_006a4754(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + 0x30u)));  /* 006a4754 FLD float ptr [EBX + 0x30] */
    fpush_st(c, 0);  /* 006a4757 FLD ST0 */
    {   /* 006a4759 FMUL float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 006a475b FLD ST1 */
    {   /* 006a475d FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a4760 FSTP float ptr [ESP + 0x194] */
        wrf32((c->r[4] + 0x194u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006a4767 FXCH ST0,ST1 */
    {   /* 006a4769 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a476c FSTP float ptr [ESP + 0x198] */
        wrf32((c->r[4] + 0x198u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a4773 FADD float ptr [EBX + 0x24] */
        double v_ = (double)rdf32((c->r[3] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a4776 FSTP float ptr [ESP + 0xd4] */
        wrf32((c->r[4] + 0xd4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0xd4u));  /* 006a477d MOV EAX,dword ptr [ESP + 0xd4] */
    fpush(c, (double)rdf32((c->r[4] + 0x194u)));  /* 006a4784 FLD float ptr [ESP + 0x194] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[0]));  /* 006a478b MOV dword ptr [ESP + 0x84],EAX */
    {   /* 006a4792 FADD float ptr [EBX + 0x28] */
        double v_ = (double)rdf32((c->r[3] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a4795 FSTP float ptr [ESP + 0xd8] */
        wrf32((c->r[4] + 0xd8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xd8u));  /* 006a479c MOV ECX,dword ptr [ESP + 0xd8] */
    fpush(c, (double)rdf32((c->r[4] + 0x198u)));  /* 006a47a3 FLD float ptr [ESP + 0x198] */
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[1]));  /* 006a47aa MOV dword ptr [ESP + 0x88],ECX */
    {   /* 006a47b1 FADD float ptr [EBX + 0x2c] */
        double v_ = (double)rdf32((c->r[3] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a47b4 FSTP float ptr [ESP + 0xdc] */
        wrf32((c->r[4] + 0xdcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0xdcu));  /* 006a47bb MOV EDX,dword ptr [ESP + 0xdc] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[2]));  /* 006a47c2 MOV dword ptr [ESP + 0x8c],EDX */
    c->eip = 0x6a47c2u; recomp_jump(c, 0x6a47c9u); return;
}
__attribute__((noinline)) void fn_006a47c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x84u));  /* 006a47c9 MOV ECX,dword ptr [ESP + 0x84] */
    c->r[0] = (c->r[6] + 0x8u);  /* 006a47d0 LEA EAX,dword ptr [ESI + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006a47d3 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32((c->r[4] + 0x88u));  /* 006a47d5 MOV EDX,dword ptr [ESP + 0x88] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006a47dc MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32((c->r[4] + 0x8cu));  /* 006a47df MOV ECX,dword ptr [ESP + 0x8c] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006a47e6 MOV dword ptr [EAX + 0x8],ECX */
    c->r[2] = rd32((c->r[4] + 0x58u));  /* 006a47e9 MOV EDX,dword ptr [ESP + 0x58] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x3cu))) & 0xffffu);  /* 006a47ed MOV AX,word ptr [ESP + 0x3c] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[2]));  /* 006a47f2 MOV dword ptr [ESI + 0x14],EDX */
    wr16((c->r[6] + 0x18u), (uint16_t)((uint16_t)c->r[0]));  /* 006a47f5 MOV word ptr [ESI + 0x18],AX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 006a47f9 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006a47fd MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[4] + 0xcu))) & 0xffffu);  /* 006a4801 MOV DX,word ptr [ESP + 0xc] */
    wr16((c->r[6] + 0x1au), (uint16_t)((uint16_t)c->r[2]));  /* 006a4806 MOV word ptr [ESI + 0x1a],DX */
    wr16((c->r[6] + 0x1cu), (uint16_t)((uint16_t)c->r[1]));  /* 006a480a MOV word ptr [ESI + 0x1c],CX */
    wr16((c->r[6] + 0x1eu), (uint16_t)((uint16_t)c->r[0]));  /* 006a480e MOV word ptr [ESI + 0x1e],AX */
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x2cu))) & 0xffu);  /* 006a481a MOV AL,byte ptr [EDI + 0x2c] */
    {   /* 006a481d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a481f FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 006a4825 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x6a4829u; recomp_jump(c, 0x6a4a10u); return; }  /* 006a4829 JE 0x6a4a10 */
    c->eip = 0x6a4829u; recomp_jump(c, 0x6a482fu); return;
}
__attribute__((noinline)) void fn_006a482f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006a482f MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0xa8u);  /* 006a4833 LEA EAX,dword ptr [ESP + 0xa8] */
    {   /* 006a483a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a483c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a483d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xb0u), (uint32_t)(c->r[7]));  /* 006a483e MOV dword ptr [ESP + 0xb0],EDI */
    wr32((c->r[4] + 0xb4u), (uint32_t)(c->r[7]));  /* 006a4845 MOV dword ptr [ESP + 0xb4],EDI */
    wr8((c->r[4] + 0xb8u), (uint8_t)(0x0u));  /* 006a484c MOV byte ptr [ESP + 0xb8],0x0 */
    {   /* 006a4854 CALL 0x7483a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4859u);
        recomp_call(c, 0x7483a0u);
    }
    c->eip = 0x6a4854u; recomp_jump(c, 0x6a4859u); return;
}
__attribute__((noinline)) void fn_006a4859(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xa8u));  /* 006a4859 MOV ECX,dword ptr [ESP + 0xa8] */
    {   /* 006a4860 CMP ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4862u; recomp_jump(c, 0x6a4958u); return; }  /* 006a4862 JE 0x6a4958 */
    c->eip = 0x6a4862u; recomp_jump(c, 0x6a4868u); return;
}
__attribute__((noinline)) void fn_006a4868(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xacu));  /* 006a4868 MOV EDX,dword ptr [ESP + 0xac] */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0xcu)));  /* 006a486f MOVZX EAX,word ptr [ESP + 0xc] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[2]);  /* 006a4874 IMUL EAX,EDX */
    c->r[7] = rd32((c->r[0] + c->r[1]));  /* 006a4877 MOV EDI,dword ptr [EAX + ECX*0x1] */
    {   /* 006a487a ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 006a487c MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x14cu), (uint32_t)(c->r[0]));  /* 006a487f MOV dword ptr [ESP + 0x14c],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x2cu)));  /* 006a4886 MOVZX EAX,word ptr [ESP + 0x2c] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[2]);  /* 006a488b IMUL EAX,EDX */
    {   /* 006a488e ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    wr32((c->r[4] + 0x148u), (uint32_t)(c->r[7]));  /* 006a4890 MOV dword ptr [ESP + 0x148],EDI */
    c->r[7] = rd32(c->r[0]);  /* 006a4897 MOV EDI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 006a4899 MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x164u), (uint32_t)(c->r[0]));  /* 006a489c MOV dword ptr [ESP + 0x164],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x20u)));  /* 006a48a3 MOVZX EAX,word ptr [ESP + 0x20] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[2]);  /* 006a48a8 IMUL EAX,EDX */
    c->r[2] = rd32((c->r[0] + c->r[1] + 0x4u));  /* 006a48ab MOV EDX,dword ptr [EAX + ECX*0x1 + 0x4] */
    {   /* 006a48af ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[1] = rd32(c->r[0]);  /* 006a48b1 MOV ECX,dword ptr [EAX] */
    c->r[0] = (c->r[4] + 0x138u);  /* 006a48b3 LEA EAX,dword ptr [ESP + 0x138] */
    wr32((c->r[4] + 0x138u), (uint32_t)(c->r[1]));  /* 006a48ba MOV dword ptr [ESP + 0x138],ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 006a48c1 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 006a48c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x140u), (uint32_t)(c->r[2]));  /* 006a48c6 MOV dword ptr [ESP + 0x140],EDX */
    {   /* 006a48cd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x264u);  /* 006a48ce LEA EDX,dword ptr [ESP + 0x264] */
    {   /* 006a48d5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x16cu), (uint32_t)(c->r[7]));  /* 006a48d6 MOV dword ptr [ESP + 0x16c],EDI */
    {   /* 006a48dd CALL 0x6a2530 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a48e2u);
        recomp_call(c, 0x6a2530u);
    }
    c->eip = 0x6a48ddu; recomp_jump(c, 0x6a48e2u); return;
}
__attribute__((noinline)) void fn_006a48e2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 006a48e2 MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 006a48e6 ADD ESP,0xc */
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
    {   /* 006a48e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x144u);  /* 006a48ea LEA EAX,dword ptr [ESP + 0x144] */
    {   /* 006a48f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x168u);  /* 006a48f2 LEA ECX,dword ptr [ESP + 0x168] */
    {   /* 006a48f9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a48fa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x21cu);  /* 006a48fb LEA EAX,dword ptr [ESP + 0x21c] */
    {   /* 006a4902 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4903 CALL 0x6a2530 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4908u);
        recomp_call(c, 0x6a2530u);
    }
    c->eip = 0x6a4903u; recomp_jump(c, 0x6a4908u); return;
}
__attribute__((noinline)) void fn_006a4908(X86 *RECOMP_CTX c) {
    {   /* 006a4908 ADD ESP,0xc */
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
    {   /* 006a490b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 006a490c MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = (c->r[4] + 0x230u);  /* 006a4910 LEA ECX,dword ptr [ESP + 0x230] */
    {   /* 006a4917 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x158u);  /* 006a4918 LEA EDX,dword ptr [ESP + 0x158] */
    {   /* 006a491f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4920 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x244u);  /* 006a4921 LEA ECX,dword ptr [ESP + 0x244] */
    {   /* 006a4928 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4929 CALL 0x6a2530 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a492eu);
        recomp_call(c, 0x6a2530u);
    }
    c->eip = 0x6a4929u; recomp_jump(c, 0x6a492eu); return;
}
__attribute__((noinline)) void fn_006a492e(X86 *RECOMP_CTX c) {
    {   /* 006a492e ADD ESP,0xc */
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
    c->r[1] = c->r[0];  /* 006a4931 MOV ECX,EAX */
    {   /* 006a4933 CALL 0x6a24f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4938u);
        recomp_call(c, 0x6a24f0u);
    }
    c->eip = 0x6a4933u; recomp_jump(c, 0x6a4938u); return;
}
__attribute__((noinline)) void fn_006a4938(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a4938 MOV ECX,EAX */
    {   /* 006a493a CALL 0x6a24f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a493fu);
        recomp_call(c, 0x6a24f0u);
    }
    c->eip = 0x6a493au; recomp_jump(c, 0x6a493fu); return;
}
__attribute__((noinline)) void fn_006a493f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x140u));  /* 006a493f MOV EDX,dword ptr [ESP + 0x140] */
    c->r[0] = rd32((c->r[4] + 0x144u));  /* 006a4946 MOV EAX,dword ptr [ESP + 0x144] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 006a494d MOV dword ptr [ESI + 0x20],EDX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 006a4950 MOV dword ptr [ESI + 0x24],EAX */
    c->eip = 0x6a4953u; recomp_jump(c, 0x6a4a21u); return;  /* 006a4953 JMP 0x6a4a21 */
}
__attribute__((noinline)) void fn_006a4958(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 006a4958 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32((c->r[1] + 0x208u));  /* 006a495b MOV EDX,dword ptr [ECX + 0x208] */
    c->r[7] = rd32((c->r[2] + 0x28u));  /* 006a4961 MOV EDI,dword ptr [EDX + 0x28] */
    {   /* 006a4964 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4966u; recomp_jump(c, 0x6a49fcu); return; }  /* 006a4966 JE 0x6a49fc */
    c->eip = 0x6a4966u; recomp_jump(c, 0x6a496cu); return;
}
__attribute__((noinline)) void fn_006a496c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x20u)));  /* 006a496c MOVZX EAX,word ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 006a4971 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[7] + c->r[0] * 8u);  /* 006a4975 LEA ECX,dword ptr [EDI + EAX*0x8] */
    {   /* 006a4978 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4979 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x294u);  /* 006a497a LEA EAX,dword ptr [ESP + 0x294] */
    {   /* 006a4981 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4982 CALL 0x6a2530 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4987u);
        recomp_call(c, 0x6a2530u);
    }
    c->eip = 0x6a4982u; recomp_jump(c, 0x6a4987u); return;
}
__attribute__((noinline)) void fn_006a4987(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x38u)));  /* 006a4987 MOVZX EDX,word ptr [ESP + 0x38] */
    {   /* 006a498c ADD ESP,0xc */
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
    {   /* 006a498f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x134u);  /* 006a4990 LEA ECX,dword ptr [ESP + 0x134] */
    {   /* 006a4997 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 006a4998 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[0] = (c->r[7] + c->r[2] * 8u);  /* 006a499c LEA EAX,dword ptr [EDI + EDX*0x8] */
    {   /* 006a499f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a49a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x254u);  /* 006a49a1 LEA EDX,dword ptr [ESP + 0x254] */
    {   /* 006a49a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a49a9 CALL 0x6a2530 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a49aeu);
        recomp_call(c, 0x6a2530u);
    }
    c->eip = 0x6a49a9u; recomp_jump(c, 0x6a49aeu); return;
}
__attribute__((noinline)) void fn_006a49ae(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x20u)));  /* 006a49ae MOVZX ECX,word ptr [ESP + 0x20] */
    {   /* 006a49b3 ADD ESP,0xc */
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
    {   /* 006a49b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x280u);  /* 006a49b7 LEA EAX,dword ptr [ESP + 0x280] */
    {   /* 006a49be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 006a49bf MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[2] = (c->r[7] + c->r[1] * 8u);  /* 006a49c3 LEA EDX,dword ptr [EDI + ECX*0x8] */
    {   /* 006a49c6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a49c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x21cu);  /* 006a49c8 LEA ECX,dword ptr [ESP + 0x21c] */
    {   /* 006a49cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a49d0 CALL 0x6a2530 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a49d5u);
        recomp_call(c, 0x6a2530u);
    }
    c->eip = 0x6a49d0u; recomp_jump(c, 0x6a49d5u); return;
}
__attribute__((noinline)) void fn_006a49d5(X86 *RECOMP_CTX c) {
    {   /* 006a49d5 ADD ESP,0xc */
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
    c->r[1] = c->r[0];  /* 006a49d8 MOV ECX,EAX */
    {   /* 006a49da CALL 0x6a24f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a49dfu);
        recomp_call(c, 0x6a24f0u);
    }
    c->eip = 0x6a49dau; recomp_jump(c, 0x6a49dfu); return;
}
__attribute__((noinline)) void fn_006a49df(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a49df MOV ECX,EAX */
    {   /* 006a49e1 CALL 0x6a24f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a49e6u);
        recomp_call(c, 0x6a24f0u);
    }
    c->eip = 0x6a49e1u; recomp_jump(c, 0x6a49e6u); return;
}
__attribute__((noinline)) void fn_006a49e6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x130u));  /* 006a49e6 MOV EDX,dword ptr [ESP + 0x130] */
    c->r[0] = rd32((c->r[4] + 0x134u));  /* 006a49ed MOV EAX,dword ptr [ESP + 0x134] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 006a49f4 MOV dword ptr [ESI + 0x20],EDX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 006a49f7 MOV dword ptr [ESI + 0x24],EAX */
    c->eip = 0x6a49fau; recomp_jump(c, 0x6a4a21u); return;  /* 006a49fa JMP 0x6a4a21 */
}
__attribute__((noinline)) void fn_006a49fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4931cu);  /* 006a49fc MOV ECX,dword ptr [0xb4931c] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 006a4a02 MOV dword ptr [ESI + 0x20],ECX */
    c->r[2] = rd32(0xb49320u);  /* 006a4a05 MOV EDX,dword ptr [0xb49320] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[2]));  /* 006a4a0b MOV dword ptr [ESI + 0x24],EDX */
    c->eip = 0x6a4a0eu; recomp_jump(c, 0x6a4a21u); return;  /* 006a4a0e JMP 0x6a4a21 */
}
__attribute__((noinline)) void fn_006a4a10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4931cu);  /* 006a4a10 MOV EAX,dword ptr [0xb4931c] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 006a4a15 MOV dword ptr [ESI + 0x20],EAX */
    c->r[1] = rd32(0xb49320u);  /* 006a4a18 MOV ECX,dword ptr [0xb49320] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[1]));  /* 006a4a1e MOV dword ptr [ESI + 0x24],ECX */
    c->eip = 0x6a4a1eu; recomp_jump(c, 0x6a4a21u); return;
}
__attribute__((noinline)) void fn_006a4a21(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 006a4a21 MOV EDI,dword ptr [EBP + 0x10] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x2du))) & 0xffu);  /* 006a4a24 MOV AL,byte ptr [EDI + 0x2d] */
    {   /* 006a4a27 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4a29u; recomp_jump(c, 0x6a4daeu); return; }  /* 006a4a29 JE 0x6a4dae */
    c->eip = 0x6a4a29u; recomp_jump(c, 0x6a4a2fu); return;
}
__attribute__((noinline)) void fn_006a4a2f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006a4a2f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006a4a33 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[4] + 0x9cu);  /* 006a4a35 LEA EDX,dword ptr [ESP + 0x9c] */
    {   /* 006a4a3c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[0]));  /* 006a4a3d MOV dword ptr [ESP + 0xa0],EAX */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 006a4a44 MOV dword ptr [ESP + 0xa4],EAX */
    wr8((c->r[4] + 0xa8u), (uint8_t)((uint8_t)c->r[0]));  /* 006a4a4b MOV byte ptr [ESP + 0xa8],AL */
    {   /* 006a4a52 CALL 0x748230 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4a57u);
        recomp_call(c, 0x748230u);
    }
    c->eip = 0x6a4a52u; recomp_jump(c, 0x6a4a57u); return;
}
__attribute__((noinline)) void fn_006a4a57(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x9cu));  /* 006a4a57 MOV ECX,dword ptr [ESP + 0x9c] */
    {   /* 006a4a5e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4a60u; recomp_jump(c, 0x6a4be6u); return; }  /* 006a4a60 JE 0x6a4be6 */
    c->eip = 0x6a4a60u; recomp_jump(c, 0x6a4a66u); return;
}
__attribute__((noinline)) void fn_006a4a66(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xa0u));  /* 006a4a66 MOV EDX,dword ptr [ESP + 0xa0] */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0xcu)));  /* 006a4a6d MOVZX EAX,word ptr [ESP + 0xc] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[2]);  /* 006a4a72 IMUL EAX,EDX */
    c->r[7] = rd32((c->r[0] + c->r[1]));  /* 006a4a75 MOV EDI,dword ptr [EAX + ECX*0x1] */
    {   /* 006a4a78 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    wr32((c->r[4] + 0xe0u), (uint32_t)(c->r[7]));  /* 006a4a7a MOV dword ptr [ESP + 0xe0],EDI */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 006a4a81 MOV EDI,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a4a84 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0xe8u), (uint32_t)(c->r[0]));  /* 006a4a87 MOV dword ptr [ESP + 0xe8],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x2cu)));  /* 006a4a8e MOVZX EAX,word ptr [ESP + 0x2c] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[2]);  /* 006a4a93 IMUL EAX,EDX */
    {   /* 006a4a96 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    wr32((c->r[4] + 0xe4u), (uint32_t)(c->r[7]));  /* 006a4a98 MOV dword ptr [ESP + 0xe4],EDI */
    c->r[7] = rd32(c->r[0]);  /* 006a4a9f MOV EDI,dword ptr [EAX] */
    wr32((c->r[4] + 0xc8u), (uint32_t)(c->r[7]));  /* 006a4aa1 MOV dword ptr [ESP + 0xc8],EDI */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 006a4aa8 MOV EDI,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a4aab MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0xd0u), (uint32_t)(c->r[0]));  /* 006a4aae MOV dword ptr [ESP + 0xd0],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x20u)));  /* 006a4ab5 MOVZX EAX,word ptr [ESP + 0x20] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[2]);  /* 006a4aba IMUL EAX,EDX */
    c->r[2] = rd32((c->r[0] + c->r[1] + 0x4u));  /* 006a4abd MOV EDX,dword ptr [EAX + ECX*0x1 + 0x4] */
    {   /* 006a4ac1 ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[1] = rd32(c->r[0]);  /* 006a4ac3 MOV ECX,dword ptr [EAX] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a4ac5 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0xb8u), (uint32_t)(c->r[1]));  /* 006a4ac8 MOV dword ptr [ESP + 0xb8],ECX */
    wr32((c->r[4] + 0xbcu), (uint32_t)(c->r[2]));  /* 006a4acf MOV dword ptr [ESP + 0xbc],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0xb8u)));  /* 006a4ad6 FLD float ptr [ESP + 0xb8] */
    wr32((c->r[4] + 0xc0u), (uint32_t)(c->r[0]));  /* 006a4add MOV dword ptr [ESP + 0xc0],EAX */
    {   /* 006a4ae4 FMUL float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0xccu), (uint32_t)(c->r[7]));  /* 006a4ae8 MOV dword ptr [ESP + 0xcc],EDI */
    { const uint32_t left_ = rd32((c->r[4] + 0xbcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a4b05 FSTP float ptr [ESP + 0x18c] */
        wrf32((c->r[4] + 0x18cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xc8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xccu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xd0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a4b2d FSTP float ptr [ESP + 0x200] */
        wrf32((c->r[4] + 0x200u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xe0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xe4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a4b4a FSTP float ptr [ESP + 0x17c] */
        wrf32((c->r[4] + 0x17cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xe8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a4b5c FSTP float ptr [ESP + 0x180] */
        wrf32((c->r[4] + 0x180u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 006a4b63 FADD ST2 */
    {   /* 006a4b65 FSTP float ptr [ESP + 0x1cc] */
        wrf32((c->r[4] + 0x1ccu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x17cu)));  /* 006a4b6c FLD float ptr [ESP + 0x17c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006a4b73 FADD ST1 */
    {   /* 006a4b75 FSTP ST2 */
        fcopy(c, 2, 0);
        fdrop(c);
    }
    fdrop(c);  /* 006a4b77 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x180u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x200u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a4b87 FSTP float ptr [ESP + 0x1d4] */
        wrf32((c->r[4] + 0x1d4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1ccu)));  /* 006a4b8e FLD float ptr [ESP + 0x1cc] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 3)));  /* 006a4b95 FADD ST3 */
    {   /* 006a4b97 FSTP float ptr [ESP + 0xf8] */
        wrf32((c->r[4] + 0xf8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xf8u));  /* 006a4b9e MOV ECX,dword ptr [ESP + 0xf8] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 006a4ba5 MOV dword ptr [ESP + 0x30],ECX */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 006a4ba9 FADD ST1 */
    {   /* 006a4bab FSTP float ptr [ESP + 0xfc] */
        wrf32((c->r[4] + 0xfcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0xfcu));  /* 006a4bb2 MOV EDX,dword ptr [ESP + 0xfc] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 006a4bb9 MOV dword ptr [ESP + 0x34],EDX */
    fdrop(c);  /* 006a4bbd FSTP ST0 */
    fdrop(c);  /* 006a4bbf FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1d4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a4bcf FSTP float ptr [ESP + 0x100] */
        wrf32((c->r[4] + 0x100u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x100u));  /* 006a4bd6 MOV EAX,dword ptr [ESP + 0x100] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 006a4bdd MOV dword ptr [ESP + 0x38],EAX */
    c->eip = 0x6a4be1u; recomp_jump(c, 0x6a4d59u); return;  /* 006a4be1 JMP 0x6a4d59 */
}
__attribute__((noinline)) void fn_006a4be6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x2eu))) & 0xffu);  /* 006a4be6 MOV AL,byte ptr [EDI + 0x2e] */
    {   /* 006a4be9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4bebu; recomp_jump(c, 0x6a4c8du); return; }  /* 006a4beb JE 0x6a4c8d */
    c->eip = 0x6a4bebu; recomp_jump(c, 0x6a4bf1u); return;
}
__attribute__((noinline)) void fn_006a4bf1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 006a4bf1 MOV ECX,dword ptr [EBP + 0x14] */
    c->r[2] = rd32((c->r[1] + 0x208u));  /* 006a4bf4 MOV EDX,dword ptr [ECX + 0x208] */
    c->r[7] = rd32((c->r[2] + 0x20u));  /* 006a4bfa MOV EDI,dword ptr [EDX + 0x20] */
    {   /* 006a4bfd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4bffu; recomp_jump(c, 0x6a4c8du); return; }  /* 006a4bff JE 0x6a4c8d */
    c->eip = 0x6a4bffu; recomp_jump(c, 0x6a4c05u); return;
}
__attribute__((noinline)) void fn_006a4c05(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x20u)));  /* 006a4c05 MOVZX EAX,word ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 006a4c0a MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 006a4c0e LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[1] = (c->r[7] + c->r[0] * 4u);  /* 006a4c11 LEA ECX,dword ptr [EDI + EAX*0x4] */
    {   /* 006a4c14 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4c15 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2e8u);  /* 006a4c16 LEA EAX,dword ptr [ESP + 0x2e8] */
    {   /* 006a4c1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4c1e CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4c23u);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x6a4c1eu; recomp_jump(c, 0x6a4c23u); return;
}
__attribute__((noinline)) void fn_006a4c23(X86 *RECOMP_CTX c) {
    {   /* 006a4c23 ADD ESP,0xc */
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
    {   /* 006a4c26 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x30u)));  /* 006a4c27 MOVZX EAX,word ptr [ESP + 0x30] */
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 006a4c2c LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[1] = (c->r[4] + 0x2ccu);  /* 006a4c2f LEA ECX,dword ptr [ESP + 0x2cc] */
    {   /* 006a4c36 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 006a4c37 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[0] = (c->r[7] + c->r[2] * 4u);  /* 006a4c3b LEA EAX,dword ptr [EDI + EDX*0x4] */
    {   /* 006a4c3e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4c3f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2fcu);  /* 006a4c40 LEA EDX,dword ptr [ESP + 0x2fc] */
    {   /* 006a4c47 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4c48 CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4c4du);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x6a4c48u; recomp_jump(c, 0x6a4c4du); return;
}
__attribute__((noinline)) void fn_006a4c4d(X86 *RECOMP_CTX c) {
    {   /* 006a4c4d ADD ESP,0xc */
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
    {   /* 006a4c50 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2b0u);  /* 006a4c51 LEA EAX,dword ptr [ESP + 0x2b0] */
    {   /* 006a4c58 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 006a4c59 MOVZX EAX,word ptr [ESP + 0x1c] */
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 006a4c5e LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 006a4c61 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[2] = (c->r[7] + c->r[1] * 4u);  /* 006a4c65 LEA EDX,dword ptr [EDI + ECX*0x4] */
    {   /* 006a4c68 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4c69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2d4u);  /* 006a4c6a LEA ECX,dword ptr [ESP + 0x2d4] */
    {   /* 006a4c71 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4c72 CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4c77u);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x6a4c72u; recomp_jump(c, 0x6a4c77u); return;
}
__attribute__((noinline)) void fn_006a4c77(X86 *RECOMP_CTX c) {
    {   /* 006a4c77 ADD ESP,0xc */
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
    c->r[1] = c->r[0];  /* 006a4c7a MOV ECX,EAX */
    {   /* 006a4c7c CALL 0x476320 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4c81u);
        recomp_call(c, 0x476320u);
    }
    c->eip = 0x6a4c7cu; recomp_jump(c, 0x6a4c81u); return;
}
__attribute__((noinline)) void fn_006a4c81(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a4c81 MOV ECX,EAX */
    {   /* 006a4c83 CALL 0x476320 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4c88u);
        recomp_call(c, 0x476320u);
    }
    c->eip = 0x6a4c83u; recomp_jump(c, 0x6a4c88u); return;
}
__attribute__((noinline)) void fn_006a4c88(X86 *RECOMP_CTX c) {
    c->eip = 0x6a4c88u; recomp_jump(c, 0x6a4d45u); return;  /* 006a4c88 JMP 0x6a4d45 */
}
__attribute__((noinline)) void fn_006a4c8d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x68u)));  /* 006a4c8d FLD float ptr [ESP + 0x68] */
    {   /* 006a4c91 FSUB float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a4c95 FSTP float ptr [ESP + 0x114] */
        wrf32((c->r[4] + 0x114u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x114u));  /* 006a4c9c MOV EAX,dword ptr [ESP + 0x114] */
    fpush(c, (double)rdf32((c->r[4] + 0x6cu)));  /* 006a4ca3 FLD float ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[0]));  /* 006a4ca7 MOV dword ptr [ESP + 0x90],EAX */
    {   /* 006a4cae FSUB float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a4cb2 FSTP float ptr [ESP + 0x118] */
        wrf32((c->r[4] + 0x118u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x118u));  /* 006a4cb9 MOV ECX,dword ptr [ESP + 0x118] */
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 006a4cc0 FLD float ptr [ESP + 0x70] */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[1]));  /* 006a4cc4 MOV dword ptr [ESP + 0x94],ECX */
    {   /* 006a4ccb FSUB float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a4ccf FSTP float ptr [ESP + 0x11c] */
        wrf32((c->r[4] + 0x11cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x11cu));  /* 006a4cd6 MOV EDX,dword ptr [ESP + 0x11c] */
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 006a4cdd FLD float ptr [ESP + 0x5c] */
    wr32((c->r[4] + 0x98u), (uint32_t)(c->r[2]));  /* 006a4ce1 MOV dword ptr [ESP + 0x98],EDX */
    {   /* 006a4ce8 FSUB float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a4cec FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 006a4cf0 MOV EAX,dword ptr [ESP + 0x4c] */
    fpush(c, (double)rdf32((c->r[4] + 0x60u)));  /* 006a4cf4 FLD float ptr [ESP + 0x60] */
    wr32((c->r[4] + 0x1a8u), (uint32_t)(c->r[0]));  /* 006a4cf8 MOV dword ptr [ESP + 0x1a8],EAX */
    {   /* 006a4cff FSUB float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = (c->r[4] + 0x1a8u);  /* 006a4d03 LEA EAX,dword ptr [ESP + 0x1a8] */
    {   /* 006a4d0a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4d0b FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 006a4d0f MOV ECX,dword ptr [ESP + 0x54] */
    fpush(c, (double)rdf32((c->r[4] + 0x68u)));  /* 006a4d13 FLD float ptr [ESP + 0x68] */
    wr32((c->r[4] + 0x1b0u), (uint32_t)(c->r[1]));  /* 006a4d17 MOV dword ptr [ESP + 0x1b0],ECX */
    {   /* 006a4d1e FSUB float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = (c->r[4] + 0x2d8u);  /* 006a4d22 LEA ECX,dword ptr [ESP + 0x2d8] */
    {   /* 006a4d29 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x98u);  /* 006a4d2a LEA ECX,dword ptr [ESP + 0x98] */
    {   /* 006a4d31 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x5cu));  /* 006a4d35 MOV EDX,dword ptr [ESP + 0x5c] */
    wr32((c->r[4] + 0x1b8u), (uint32_t)(c->r[2]));  /* 006a4d39 MOV dword ptr [ESP + 0x1b8],EDX */
    {   /* 006a4d40 CALL 0x491a50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4d45u);
        recomp_call(c, 0x491a50u);
    }
    c->eip = 0x6a4d40u; recomp_jump(c, 0x6a4d45u); return;
}
__attribute__((noinline)) void fn_006a4d45(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006a4d45 MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 006a4d47 MOV dword ptr [ESP + 0x30],EDX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006a4d4b MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 006a4d4e MOV dword ptr [ESP + 0x34],ECX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 006a4d52 MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 006a4d55 MOV dword ptr [ESP + 0x38],EDX */
    c->eip = 0x6a4d55u; recomp_jump(c, 0x6a4d59u); return;
}
__attribute__((noinline)) void fn_006a4d59(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x30u);  /* 006a4d59 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 006a4d5d CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4d62u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x6a4d5du; recomp_jump(c, 0x6a4d62u); return;
}
__attribute__((noinline)) void fn_006a4d62(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006a4d62 FSTP ST0 */
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 006a4d64 MOV EDI,dword ptr [EBP + 0x10] */
    {   /* 006a4d67 CMP dword ptr [EDI + 0xc],0x1 */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x6a4d6bu; recomp_jump(c, 0x6a4d95u); return; }  /* 006a4d6b JNE 0x6a4d95 */
    c->eip = 0x6a4d6bu; recomp_jump(c, 0x6a4d6du); return;
}
__attribute__((noinline)) void fn_006a4d6d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x30u);  /* 006a4d6d LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 006a4d71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x108u);  /* 006a4d72 LEA ECX,dword ptr [ESP + 0x108] */
    {   /* 006a4d79 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006a4d7a MOV ECX,EBX */
    {   /* 006a4d7c CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4d81u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x6a4d7cu; recomp_jump(c, 0x6a4d81u); return;
}
__attribute__((noinline)) void fn_006a4d81(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006a4d81 MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 006a4d83 MOV dword ptr [ESP + 0x30],EDX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006a4d87 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 006a4d8a MOV dword ptr [ESP + 0x34],ECX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 006a4d8e MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 006a4d91 MOV dword ptr [ESP + 0x38],EDX */
    c->eip = 0x6a4d91u; recomp_jump(c, 0x6a4d95u); return;
}
__attribute__((noinline)) void fn_006a4d95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 006a4d95 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 006a4d99 MOV EDX,dword ptr [ESP + 0x34] */
    c->r[0] = (c->r[6] + 0x28u);  /* 006a4d9d LEA EAX,dword ptr [ESI + 0x28] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006a4da0 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 006a4da2 MOV ECX,dword ptr [ESP + 0x38] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006a4da6 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006a4da9 MOV dword ptr [EAX + 0x8],ECX */
    c->eip = 0x6a4dacu; recomp_jump(c, 0x6a4dc9u); return;  /* 006a4dac JMP 0x6a4dc9 */
}
__attribute__((noinline)) void fn_006a4dae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 006a4dae MOV EAX,dword ptr [0xb482d0] */
    c->r[2] = (c->r[6] + 0x28u);  /* 006a4db3 LEA EDX,dword ptr [ESI + 0x28] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 006a4db6 MOV dword ptr [EDX],EAX */
    c->r[1] = rd32(0xb482d4u);  /* 006a4db8 MOV ECX,dword ptr [0xb482d4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 006a4dbe MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32(0xb482d8u);  /* 006a4dc1 MOV EAX,dword ptr [0xb482d8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 006a4dc6 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x6a4dc6u; recomp_jump(c, 0x6a4dc9u); return;
}
__attribute__((noinline)) void fn_006a4dc9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x2fu))) & 0xffu);  /* 006a4dc9 MOV AL,byte ptr [EDI + 0x2f] */
    {   /* 006a4dcc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4dceu; recomp_jump(c, 0x6a5011u); return; }  /* 006a4dce JE 0x6a5011 */
    c->eip = 0x6a4dceu; recomp_jump(c, 0x6a4dd4u); return;
}
__attribute__((noinline)) void fn_006a4dd4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x78u);  /* 006a4dd4 LEA ECX,dword ptr [ESP + 0x78] */
    {   /* 006a4dd8 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a4dda PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006a4ddb MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 006a4ddf MOV dword ptr [ESP + 0x7c],EDI */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[7]));  /* 006a4de3 MOV dword ptr [ESP + 0x80],EDI */
    wr8((c->r[4] + 0x84u), (uint8_t)(0x0u));  /* 006a4dea MOV byte ptr [ESP + 0x84],0x0 */
    {   /* 006a4df2 CALL 0x7482e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4df7u);
        recomp_call(c, 0x7482e0u);
    }
    c->eip = 0x6a4df2u; recomp_jump(c, 0x6a4df7u); return;
}
__attribute__((noinline)) void fn_006a4df7(X86 *RECOMP_CTX c) {
    {   /* 006a4df7 CMP dword ptr [ESP + 0x78],EDI */
        uint32_t ad_ = (c->r[4] + 0x78u);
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
    if (c->eflags_zf) { c->eip = 0x6a4dfbu; recomp_jump(c, 0x6a4f4du); return; }  /* 006a4dfb JE 0x6a4f4d */
    c->eip = 0x6a4dfbu; recomp_jump(c, 0x6a4e01u); return;
}
__attribute__((noinline)) void fn_006a4e01(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0xcu)));  /* 006a4e01 MOVZX EAX,word ptr [ESP + 0xc] */
    c->r[2] = (c->r[4] + 0x120u);  /* 006a4e06 LEA EDX,dword ptr [ESP + 0x120] */
    {   /* 006a4e0d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4e0e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x80u);  /* 006a4e0f LEA ECX,dword ptr [ESP + 0x80] */
    wr32((c->r[4] + 0x128u), (uint32_t)(c->r[7]));  /* 006a4e16 MOV dword ptr [ESP + 0x128],EDI */
    wr32((c->r[4] + 0x12cu), (uint32_t)(c->r[7]));  /* 006a4e1d MOV dword ptr [ESP + 0x12c],EDI */
    wr32((c->r[4] + 0x130u), (uint32_t)(c->r[7]));  /* 006a4e24 MOV dword ptr [ESP + 0x130],EDI */
    wr32((c->r[4] + 0x134u), (uint32_t)(c->r[7]));  /* 006a4e2b MOV dword ptr [ESP + 0x134],EDI */
    wr32((c->r[4] + 0x170u), (uint32_t)(c->r[7]));  /* 006a4e32 MOV dword ptr [ESP + 0x170],EDI */
    wr32((c->r[4] + 0x174u), (uint32_t)(c->r[7]));  /* 006a4e39 MOV dword ptr [ESP + 0x174],EDI */
    wr32((c->r[4] + 0x178u), (uint32_t)(c->r[7]));  /* 006a4e40 MOV dword ptr [ESP + 0x178],EDI */
    wr32((c->r[4] + 0x17cu), (uint32_t)(c->r[7]));  /* 006a4e47 MOV dword ptr [ESP + 0x17c],EDI */
    wr32((c->r[4] + 0x158u), (uint32_t)(c->r[7]));  /* 006a4e4e MOV dword ptr [ESP + 0x158],EDI */
    wr32((c->r[4] + 0x15cu), (uint32_t)(c->r[7]));  /* 006a4e55 MOV dword ptr [ESP + 0x15c],EDI */
    wr32((c->r[4] + 0x160u), (uint32_t)(c->r[7]));  /* 006a4e5c MOV dword ptr [ESP + 0x160],EDI */
    wr32((c->r[4] + 0x164u), (uint32_t)(c->r[7]));  /* 006a4e63 MOV dword ptr [ESP + 0x164],EDI */
    {   /* 006a4e6a CALL 0x4b7510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4e6fu);
        recomp_call(c, 0x4b7510u);
    }
    c->eip = 0x6a4e6au; recomp_jump(c, 0x6a4e6fu); return;
}
__attribute__((noinline)) void fn_006a4e6f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x2cu)));  /* 006a4e6f MOVZX EDX,word ptr [ESP + 0x2c] */
    c->r[1] = (c->r[4] + 0x168u);  /* 006a4e74 LEA ECX,dword ptr [ESP + 0x168] */
    {   /* 006a4e7b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4e7c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x80u);  /* 006a4e7d LEA ECX,dword ptr [ESP + 0x80] */
    {   /* 006a4e84 CALL 0x4b7510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4e89u);
        recomp_call(c, 0x4b7510u);
    }
    c->eip = 0x6a4e84u; recomp_jump(c, 0x6a4e89u); return;
}
__attribute__((noinline)) void fn_006a4e89(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x20u)));  /* 006a4e89 MOVZX ECX,word ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x150u);  /* 006a4e8e LEA EAX,dword ptr [ESP + 0x150] */
    {   /* 006a4e95 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4e96 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x80u);  /* 006a4e97 LEA ECX,dword ptr [ESP + 0x80] */
    {   /* 006a4e9e CALL 0x4b7510 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4ea3u);
        recomp_call(c, 0x4b7510u);
    }
    c->eip = 0x6a4e9eu; recomp_jump(c, 0x6a4ea3u); return;
}
__attribute__((noinline)) void fn_006a4ea3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 006a4ea3 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 006a4ea7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x238u);  /* 006a4ea8 LEA EAX,dword ptr [ESP + 0x238] */
    {   /* 006a4eaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x158u);  /* 006a4eb0 LEA ECX,dword ptr [ESP + 0x158] */
    {   /* 006a4eb7 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4ebcu);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a4eb7u; recomp_jump(c, 0x6a4ebcu); return;
}
__attribute__((noinline)) void fn_006a4ebc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 006a4ebc MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 006a4ec0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x250u);  /* 006a4ec1 LEA EDX,dword ptr [ESP + 0x250] */
    {   /* 006a4ec8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x170u);  /* 006a4ec9 LEA ECX,dword ptr [ESP + 0x170] */
    {   /* 006a4ed0 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4ed5u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a4ed0u; recomp_jump(c, 0x6a4ed5u); return;
}
__attribute__((noinline)) void fn_006a4ed5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006a4ed5 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 006a4ed9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x268u);  /* 006a4eda LEA ECX,dword ptr [ESP + 0x268] */
    {   /* 006a4ee1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x128u);  /* 006a4ee2 LEA ECX,dword ptr [ESP + 0x128] */
    {   /* 006a4ee9 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4eeeu);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a4ee9u; recomp_jump(c, 0x6a4eeeu); return;
}
__attribute__((noinline)) void fn_006a4eee(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x234u);  /* 006a4eee LEA EDX,dword ptr [ESP + 0x234] */
    {   /* 006a4ef5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1ecu);  /* 006a4ef6 LEA EAX,dword ptr [ESP + 0x1ec] */
    {   /* 006a4efd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x254u);  /* 006a4efe LEA ECX,dword ptr [ESP + 0x254] */
    {   /* 006a4f05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x304u);  /* 006a4f06 LEA EDX,dword ptr [ESP + 0x304] */
    {   /* 006a4f0d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x274u);  /* 006a4f0e LEA ECX,dword ptr [ESP + 0x274] */
    {   /* 006a4f15 CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4f1au);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a4f15u; recomp_jump(c, 0x6a4f1au); return;
}
__attribute__((noinline)) void fn_006a4f1a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a4f1a MOV ECX,EAX */
    {   /* 006a4f1c CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4f21u);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a4f1cu; recomp_jump(c, 0x6a4f21u); return;
}
__attribute__((noinline)) void fn_006a4f21(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1e8u));  /* 006a4f21 MOV ECX,dword ptr [ESP + 0x1e8] */
    c->r[2] = rd32((c->r[4] + 0x1ecu));  /* 006a4f28 MOV EDX,dword ptr [ESP + 0x1ec] */
    c->r[0] = (c->r[6] + 0x34u);  /* 006a4f2f LEA EAX,dword ptr [ESI + 0x34] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006a4f32 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x1f0u));  /* 006a4f34 MOV ECX,dword ptr [ESP + 0x1f0] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006a4f3b MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x1f4u));  /* 006a4f3e MOV EDX,dword ptr [ESP + 0x1f4] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006a4f45 MOV dword ptr [EAX + 0x8],ECX */
    c->eip = 0x6a4f48u; recomp_jump(c, 0x6a5034u); return;  /* 006a4f48 JMP 0x6a5034 */
}
__attribute__((noinline)) void fn_006a4f4d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 006a4f4d MOV EAX,dword ptr [EBP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x208u));  /* 006a4f50 MOV ECX,dword ptr [EAX + 0x208] */
    c->r[7] = rd32((c->r[1] + 0x24u));  /* 006a4f56 MOV EDI,dword ptr [ECX + 0x24] */
    {   /* 006a4f59 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a4f5bu; recomp_jump(c, 0x6a5011u); return; }  /* 006a4f5b JE 0x6a5011 */
    c->eip = 0x6a4f5bu; recomp_jump(c, 0x6a4f61u); return;
}
__attribute__((noinline)) void fn_006a4f61(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x20u)));  /* 006a4f61 MOVZX ECX,word ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 006a4f66 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 006a4f6a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x280u);  /* 006a4f6b LEA EAX,dword ptr [ESP + 0x280] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006a4f72 SHL ECX,0x4 */
    {   /* 006a4f75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4f76 ADD ECX,EDI */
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
    {   /* 006a4f78 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4f7du);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a4f78u; recomp_jump(c, 0x6a4f7du); return;
}
__attribute__((noinline)) void fn_006a4f7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 006a4f7d MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 006a4f81 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x30u)));  /* 006a4f82 MOVZX ECX,word ptr [ESP + 0x30] */
    c->r[2] = (c->r[4] + 0x298u);  /* 006a4f87 LEA EDX,dword ptr [ESP + 0x298] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006a4f8e SHL ECX,0x4 */
    {   /* 006a4f91 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a4f92 ADD ECX,EDI */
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
    {   /* 006a4f94 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4f99u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a4f94u; recomp_jump(c, 0x6a4f99u); return;
}
__attribute__((noinline)) void fn_006a4f99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006a4f99 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 006a4f9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x218u);  /* 006a4f9e LEA ECX,dword ptr [ESP + 0x218] */
    {   /* 006a4fa5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 006a4fa6 MOVZX ECX,word ptr [ESP + 0x14] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 006a4fab SHL ECX,0x4 */
    {   /* 006a4fae ADD ECX,EDI */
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
    {   /* 006a4fb0 CALL 0x4b5fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4fb5u);
        recomp_call(c, 0x4b5fc0u);
    }
    c->eip = 0x6a4fb0u; recomp_jump(c, 0x6a4fb5u); return;
}
__attribute__((noinline)) void fn_006a4fb5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x27cu);  /* 006a4fb5 LEA EDX,dword ptr [ESP + 0x27c] */
    {   /* 006a4fbc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1dcu);  /* 006a4fbd LEA EAX,dword ptr [ESP + 0x1dc] */
    {   /* 006a4fc4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x29cu);  /* 006a4fc5 LEA ECX,dword ptr [ESP + 0x29c] */
    {   /* 006a4fcc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x314u);  /* 006a4fcd LEA EDX,dword ptr [ESP + 0x314] */
    {   /* 006a4fd4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x224u);  /* 006a4fd5 LEA ECX,dword ptr [ESP + 0x224] */
    {   /* 006a4fdc CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4fe1u);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a4fdcu; recomp_jump(c, 0x6a4fe1u); return;
}
__attribute__((noinline)) void fn_006a4fe1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006a4fe1 MOV ECX,EAX */
    {   /* 006a4fe3 CALL 0x4b5f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a4fe8u);
        recomp_call(c, 0x4b5f50u);
    }
    c->eip = 0x6a4fe3u; recomp_jump(c, 0x6a4fe8u); return;
}
__attribute__((noinline)) void fn_006a4fe8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1d8u));  /* 006a4fe8 MOV ECX,dword ptr [ESP + 0x1d8] */
    c->r[2] = rd32((c->r[4] + 0x1dcu));  /* 006a4fef MOV EDX,dword ptr [ESP + 0x1dc] */
    c->r[0] = (c->r[6] + 0x34u);  /* 006a4ff6 LEA EAX,dword ptr [ESI + 0x34] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006a4ff9 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x1e0u));  /* 006a4ffb MOV ECX,dword ptr [ESP + 0x1e0] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006a5002 MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x1e4u));  /* 006a5005 MOV EDX,dword ptr [ESP + 0x1e4] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006a500c MOV dword ptr [EAX + 0x8],ECX */
    c->eip = 0x6a500fu; recomp_jump(c, 0x6a5034u); return;  /* 006a500f JMP 0x6a5034 */
}
__attribute__((noinline)) void fn_006a5011(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xacf830u);  /* 006a5011 MOV ECX,dword ptr [0xacf830] */
    c->r[0] = (c->r[6] + 0x34u);  /* 006a5017 LEA EAX,dword ptr [ESI + 0x34] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 006a501a MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xacf834u);  /* 006a501c MOV EDX,dword ptr [0xacf834] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 006a5022 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xacf838u);  /* 006a5025 MOV ECX,dword ptr [0xacf838] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 006a502b MOV dword ptr [EAX + 0x8],ECX */
    c->r[2] = rd32(0xacf83cu);  /* 006a502e MOV EDX,dword ptr [0xacf83c] */
    c->eip = 0x6a502eu; recomp_jump(c, 0x6a5034u); return;
}
__attribute__((noinline)) void fn_006a5034(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 006a5034 MOV EDI,dword ptr [EBP + 0x10] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 006a5037 MOV dword ptr [EAX + 0xc],EDX */
    c->r[0] = (c->r[4] + 0x1cu);  /* 006a503a LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 006a503e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x18u);  /* 006a503f LEA ECX,dword ptr [EDI + 0x18] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 006a5042 MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[7] + 0x28u), (uint32_t)(c->r[6]));  /* 006a5046 MOV dword ptr [EDI + 0x28],ESI */
    {   /* 006a5049 CALL 0x6e2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a504eu);
        recomp_call(c, 0x6e2480u);
    }
    c->eip = 0x6a5049u; recomp_jump(c, 0x6a504eu); return;
}
__attribute__((noinline)) void fn_006a504e(X86 *RECOMP_CTX c) {
    {   /* 006a504e CMP dword ptr [EDI],0x1 */
        uint32_t ad_ = c->r[7];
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
    if (!c->eflags_zf) { c->eip = 0x6a5051u; recomp_jump(c, 0x6a505bu); return; }  /* 006a5051 JNE 0x6a505b */
    c->eip = 0x6a5051u; recomp_jump(c, 0x6a5053u); return;
}
__attribute__((noinline)) void fn_006a5053(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 006a5053 MOV ECX,EDI */
    {   /* 006a5055 CMP dword ptr [ECX + 0x4],0x1 */
        uint32_t ad_ = (c->r[1] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x6a5059u; recomp_jump(c, 0x6a5077u); return; }  /* 006a5059 JE 0x6a5077 */
    c->eip = 0x6a5059u; recomp_jump(c, 0x6a505bu); return;
}
__attribute__((noinline)) void fn_006a505b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x14u));  /* 006a505b MOV ESI,dword ptr [EBP + 0x14] */
    c->eip = 0x6a505bu; recomp_jump(c, 0x6a505eu); return;
}
__attribute__((noinline)) void fn_006a505e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 006a505e MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 006a5062 INC EAX */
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
    {   /* 006a5063 CMP AX,word ptr [ESP + 0x74] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[4] + 0x74u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 006a5068 MOV dword ptr [ESP + 0x3c],EAX */
    if (c->eflags_cf) { c->eip = 0x6a506cu; recomp_jump(c, 0x6a45cdu); return; }  /* 006a506c JB 0x6a45cd */
    c->eip = 0x6a506cu; recomp_jump(c, 0x6a5072u); return;
}
__attribute__((noinline)) void fn_006a5072(X86 *RECOMP_CTX c) {
    c->eip = 0x6a5072u; recomp_jump(c, 0x6a45b1u); return;  /* 006a5072 JMP 0x6a45b1 */
}
__attribute__((noinline)) void fn_006a5077(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 006a5077 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 006a507b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a507du; recomp_jump(c, 0x6a51dcu); return; }  /* 006a507d JE 0x6a51dc */
    c->eip = 0x6a507du; recomp_jump(c, 0x6a5083u); return;
}
__attribute__((noinline)) void fn_006a5083(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006a5083 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006a5087 CALL 0x748050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a508cu);
        recomp_call(c, 0x748050u);
    }
    c->eip = 0x6a5087u; recomp_jump(c, 0x6a508cu); return;
}
__attribute__((noinline)) void fn_006a508c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a508c MOV AL,0x1 */
    {   /* 006a508e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a508f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a5090 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 006a5091 MOV ESP,EBP */
    {   /* 006a5093 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a5094 RET */
}
__attribute__((noinline)) void fn_006a5095(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 006a5095 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[7] = rd32((c->r[5] + 0xcu));  /* 006a5098 MOV EDI,dword ptr [EBP + 0xc] */
    c->r[2] = (c->r[6] + 0x108u);  /* 006a509b LEA EDX,dword ptr [ESI + 0x108] */
    c->r[0] = rd32(c->r[2]);  /* 006a50a1 MOV EAX,dword ptr [EDX] */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 006a50a3 MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x104u), (uint32_t)(c->r[0]));  /* 006a50a6 MOV dword ptr [ESP + 0x104],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x104u)));  /* 006a50ad FLD float ptr [ESP + 0x104] */
    {   /* 006a50b4 FSUB float ptr [EBX] */
        double v_ = (double)rdf32(c->r[3]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 006a50b6 MOV EAX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[1]));  /* 006a50b9 MOV dword ptr [ESP + 0x108],ECX */
    wr32((c->r[4] + 0x10cu), (uint32_t)(c->r[0]));  /* 006a50c0 MOV dword ptr [ESP + 0x10c],EAX */
    {   /* 006a50c7 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 006a50cb MOV ECX,dword ptr [EDX + 0xc] */
    fpush(c, (double)rdf32((c->r[4] + 0x108u)));  /* 006a50ce FLD float ptr [ESP + 0x108] */
    wr32((c->r[4] + 0x110u), (uint32_t)(c->r[1]));  /* 006a50d5 MOV dword ptr [ESP + 0x110],ECX */
    {   /* 006a50dc FSUB float ptr [EBX + 0x4] */
        double v_ = (double)rdf32((c->r[3] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a50df FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10cu)));  /* 006a50e3 FLD float ptr [ESP + 0x10c] */
    {   /* 006a50ea FSUB float ptr [EBX + 0x8] */
        double v_ = (double)rdf32((c->r[3] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006a50ed FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[7]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[7] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a50fe FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[7] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a5107 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a5109 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006a510f FNSTSW AX */
    {   /* 006a5111 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6a5114u; recomp_jump(c, 0x6a511fu); return; }  /* 006a5114 JP 0x6a511f */
    c->eip = 0x6a5114u; recomp_jump(c, 0x6a5116u); return;
}
__attribute__((noinline)) void fn_006a5116(X86 *RECOMP_CTX c) {
    {   /* 006a5116 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a5118 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a5119 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a511a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 006a511b MOV ESP,EBP */
    {   /* 006a511d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a511e RET */
}
__attribute__((noinline)) void fn_006a511f(X86 *RECOMP_CTX c) {
    {   /* 006a511f PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5121 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5126u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a5121u; recomp_jump(c, 0x6a5126u); return;
}
__attribute__((noinline)) void fn_006a5126(X86 *RECOMP_CTX c) {
    {   /* 006a5126 ADD ESP,0x4 */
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
    {   /* 006a5129 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a512bu; recomp_jump(c, 0x6a5139u); return; }  /* 006a512b JE 0x6a5139 */
    c->eip = 0x6a512bu; recomp_jump(c, 0x6a512du); return;
}
__attribute__((noinline)) void fn_006a512d(X86 *RECOMP_CTX c) {
    {   /* 006a512d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a512e MOV ECX,EAX */
    {   /* 006a5130 CALL 0x6a25a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5135u);
        recomp_call(c, 0x6a25a0u);
    }
    c->eip = 0x6a5130u; recomp_jump(c, 0x6a5135u); return;
}
__attribute__((noinline)) void fn_006a5135(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006a5135 MOV ESI,EAX */
    c->eip = 0x6a5137u; recomp_jump(c, 0x6a513bu); return;  /* 006a5137 JMP 0x6a513b */
}
__attribute__((noinline)) void fn_006a5139(X86 *RECOMP_CTX c) {
    {   /* 006a5139 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a5139u; recomp_jump(c, 0x6a513bu); return;
}
__attribute__((noinline)) void fn_006a513b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 006a513b MOV EAX,dword ptr [EBP + 0x10] */
    c->r[2] = (c->r[4] + 0x58u);  /* 006a513e LEA EDX,dword ptr [ESP + 0x58] */
    {   /* 006a5142 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x18u);  /* 006a5143 LEA ECX,dword ptr [EAX + 0x18] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[6]));  /* 006a5146 MOV dword ptr [ESP + 0x5c],ESI */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[6]));  /* 006a514a MOV dword ptr [EAX + 0x28],ESI */
    {   /* 006a514d CALL 0x6e2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5152u);
        recomp_call(c, 0x6e2480u);
    }
    c->eip = 0x6a514du; recomp_jump(c, 0x6a5152u); return;
}
__attribute__((noinline)) void fn_006a5152(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x38u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 006a515a MOV EAX,dword ptr [EBP + 0x10] */
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a5165 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a516f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 006a5171 FSQRT */
    wrf32((c->r[6] + 0x14u), fto_float(c, ST(c, 0)));  /* 006a5173 FST float ptr [ESI + 0x14] */
    {   /* 006a5176 CMP dword ptr [EAX + 0x8],0x1 */
        uint32_t ad_ = (c->r[0] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x6a517au; recomp_jump(c, 0x6a51dau); return; }  /* 006a517a JNE 0x6a51da */
    c->eip = 0x6a517au; recomp_jump(c, 0x6a517cu); return;
}
__attribute__((noinline)) void fn_006a517c(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 006a517c FLD ST0 */
    {   /* 006a517e ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 006a5181 FMUL float ptr [EDI] */
        double v_ = (double)rdf32(c->r[7]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 006a5183 FLD ST1 */
    {   /* 006a5185 FMUL float ptr [EDI + 0x4] */
        double v_ = (double)rdf32((c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a5188 FSTP float ptr [ESP + 0x94] */
        wrf32((c->r[4] + 0x94u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 006a518f FXCH ST0,ST1 */
    {   /* 006a5191 FMUL float ptr [EDI + 0x8] */
        double v_ = (double)rdf32((c->r[7] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 006a5194 FSTP float ptr [ESP + 0x98] */
        wrf32((c->r[4] + 0x98u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a519b FADD float ptr [EBX] */
        double v_ = (double)rdf32(c->r[3]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 006a519d FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 006a51a1 MOV ECX,dword ptr [ESP + 0x4c] */
    { const uint32_t left_ = rd32((c->r[4] + 0x94u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[3] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 006a51af FSTP float ptr [ESP + 0x50] */
        wrf32((c->r[4] + 0x50u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x50u));  /* 006a51b3 MOV EDX,dword ptr [ESP + 0x50] */
    { const uint32_t left_ = rd32((c->r[4] + 0x98u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[3] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 006a51c1 MOV dword ptr [ESI],ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 006a51c3 MOV dword ptr [ESI + 0x4],EDX */
    {   /* 006a51c6 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 006a51ca MOV EAX,dword ptr [ESP + 0x54] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 006a51ce MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a51d1 MOV AL,0x1 */
    {   /* 006a51d3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a51d4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a51d5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 006a51d6 MOV ESP,EBP */
    {   /* 006a51d8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a51d9 RET */
}
__attribute__((noinline)) void fn_006a51da(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 006a51da FSTP ST0 */
    c->eip = 0x6a51dau; recomp_jump(c, 0x6a51dcu); return;
}
__attribute__((noinline)) void fn_006a51dc(X86 *RECOMP_CTX c) {
    {   /* 006a51dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a51dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a51de MOV AL,0x1 */
    {   /* 006a51e0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 006a51e1 MOV ESP,EBP */
    {   /* 006a51e3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a51e4 RET */
}
__attribute__((noinline)) void fn_006a51f0(X86 *RECOMP_CTX c) {
    {   /* 006a51f0 SUB ESP,0x18 */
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
    {   /* 006a51f3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 006a51f4 MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 006a51f8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a51fau; recomp_jump(c, 0x6a5210u); return; }  /* 006a51fa JE 0x6a5210 */
    c->eip = 0x6a51fau; recomp_jump(c, 0x6a51fcu); return;
}
__attribute__((noinline)) void fn_006a51fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 006a51fc MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x11u))) & 0xffu);  /* 006a5200 MOV CL,byte ptr [EAX + 0x11] */
    {   /* 006a5203 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a5205u; recomp_jump(c, 0x6a5217u); return; }  /* 006a5205 JE 0x6a5217 */
    c->eip = 0x6a5205u; recomp_jump(c, 0x6a5207u); return;
}
__attribute__((noinline)) void fn_006a5207(X86 *RECOMP_CTX c) {
    {   /* 006a5207 TEST byte ptr [ESI + 0x100],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x100u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a520eu; recomp_jump(c, 0x6a5217u); return; }  /* 006a520e JE 0x6a5217 */
    c->eip = 0x6a520eu; recomp_jump(c, 0x6a5210u); return;
}
__attribute__((noinline)) void fn_006a5210(X86 *RECOMP_CTX c) {
    {   /* 006a5210 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a5212 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a5213 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a5216 RET */
}
__attribute__((noinline)) void fn_006a5217(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a5217 MOV EDX,dword ptr [ESI] */
    {   /* 006a5219 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006a521a MOV ECX,ESI */
    {   /* 006a521c CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6a521fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a521cu; recomp_jump(c, 0x6a521fu); return;
}
__attribute__((noinline)) void fn_006a521f(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 006a521f MOV EBX,EAX */
    {   /* 006a5221 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a5223u; recomp_jump(c, 0x6a523au); return; }  /* 006a5223 JE 0x6a523a */
    c->eip = 0x6a5223u; recomp_jump(c, 0x6a5225u); return;
}
__attribute__((noinline)) void fn_006a5225(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x100u))) & 0xffu);  /* 006a5225 MOV AL,byte ptr [EBX + 0x100] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((shr8_f(c, (uint8_t)c->r[0], 0x6u)) & 0xffu);  /* 006a522b SHR AL,0x6 */
    {   /* 006a522e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a5230u; recomp_jump(c, 0x6a523au); return; }  /* 006a5230 JE 0x6a523a */
    c->eip = 0x6a5230u; recomp_jump(c, 0x6a5232u); return;
}
__attribute__((noinline)) void fn_006a5232(X86 *RECOMP_CTX c) {
    {   /* 006a5232 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a5233 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a5235 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a5236 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a5239 RET */
}
__attribute__((noinline)) void fn_006a523a(X86 *RECOMP_CTX c) {
    {   /* 006a523a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 006a523b MOV EBP,dword ptr [ESP + 0x28] */
    {   /* 006a523f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 006a5240 MOV EDI,dword ptr [ESP + 0x30] */
    {   /* 006a5244 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5245 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5246 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5247 CALL 0x6b4fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a524cu);
        recomp_call(c, 0x6b4fa0u);
    }
    c->eip = 0x6a5247u; recomp_jump(c, 0x6a524cu); return;
}
__attribute__((noinline)) void fn_006a524c(X86 *RECOMP_CTX c) {
    {   /* 006a524c ADD ESP,0xc */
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
    {   /* 006a524f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a5251u; recomp_jump(c, 0x6a5362u); return; }  /* 006a5251 JE 0x6a5362 */
    c->eip = 0x6a5251u; recomp_jump(c, 0x6a5257u); return;
}
__attribute__((noinline)) void fn_006a5257(X86 *RECOMP_CTX c) {
    {   /* 006a5257 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a5259u; recomp_jump(c, 0x6a5273u); return; }  /* 006a5259 JE 0x6a5273 */
    c->eip = 0x6a5259u; recomp_jump(c, 0x6a525bu); return;
}
__attribute__((noinline)) void fn_006a525b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 006a525b MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 006a525f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5260 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5261 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5262 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5263 CALL 0x6a53e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5268u);
        recomp_call(c, 0x6a53e0u);
    }
    c->eip = 0x6a5263u; recomp_jump(c, 0x6a5268u); return;
}
__attribute__((noinline)) void fn_006a5268(X86 *RECOMP_CTX c) {
    {   /* 006a5268 ADD ESP,0x10 */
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
    {   /* 006a526b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a526c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a526d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a526e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a526f ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a5272 RET */
}
__attribute__((noinline)) void fn_006a5273(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006a5273 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006a5275 MOV ECX,ESI */
    {   /* 006a5277 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x6a527au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a5277u; recomp_jump(c, 0x6a527au); return;
}
__attribute__((noinline)) void fn_006a527a(X86 *RECOMP_CTX c) {
    {   /* 006a527a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a527cu; recomp_jump(c, 0x6a5296u); return; }  /* 006a527c JE 0x6a5296 */
    c->eip = 0x6a527cu; recomp_jump(c, 0x6a527eu); return;
}
__attribute__((noinline)) void fn_006a527e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 006a527e MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 006a5282 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5283 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5284 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5285 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5286 CALL 0x6a43d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a528bu);
        recomp_call(c, 0x6a43d0u);
    }
    c->eip = 0x6a5286u; recomp_jump(c, 0x6a528bu); return;
}
__attribute__((noinline)) void fn_006a528b(X86 *RECOMP_CTX c) {
    {   /* 006a528b ADD ESP,0x10 */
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
    {   /* 006a528e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a528f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a5290 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a5291 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a5292 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a5295 RET */
}
__attribute__((noinline)) void fn_006a5296(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae6950u)) & 0xffu);  /* 006a5296 MOV AL,byte ptr [0xae6950] */
    {   /* 006a529b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a529du; recomp_jump(c, 0x6a5362u); return; }  /* 006a529d JE 0x6a5362 */
    c->eip = 0x6a529du; recomp_jump(c, 0x6a52a3u); return;
}
__attribute__((noinline)) void fn_006a52a3(X86 *RECOMP_CTX c) {
    {   /* 006a52a3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a52a4 PUSH 0xb49e78 */
        uint32_t v_ = 0xb49e78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a52a9 CALL 0x405030 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a52aeu);
        recomp_call(c, 0x405030u);
    }
    c->eip = 0x6a52a9u; recomp_jump(c, 0x6a52aeu); return;
}
__attribute__((noinline)) void fn_006a52ae(X86 *RECOMP_CTX c) {
    {   /* 006a52ae ADD ESP,0x8 */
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
    {   /* 006a52b1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a52b3u; recomp_jump(c, 0x6a5362u); return; }  /* 006a52b3 JE 0x6a5362 */
    c->eip = 0x6a52b3u; recomp_jump(c, 0x6a52b9u); return;
}
__attribute__((noinline)) void fn_006a52b9(X86 *RECOMP_CTX c) {
    {   /* 006a52b9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 006a52ba LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 006a52be PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x170u);  /* 006a52bf LEA ECX,dword ptr [ESI + 0x170] */
    {   /* 006a52c5 CALL 0x411910 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a52cau);
        recomp_call(c, 0x411910u);
    }
    c->eip = 0x6a52c5u; recomp_jump(c, 0x6a52cau); return;
}
__attribute__((noinline)) void fn_006a52ca(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[7] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[7] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a52d8 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[7]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 006a52e0 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a52e2 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006a52e8 FNSTSW AX */
    {   /* 006a52ea TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x6a52edu; recomp_jump(c, 0x6a5362u); return; }  /* 006a52ed JNP 0x6a5362 */
    c->eip = 0x6a52edu; recomp_jump(c, 0x6a52efu); return;
}
__attribute__((noinline)) void fn_006a52ef(X86 *RECOMP_CTX c) {
    {   /* 006a52ef PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a52f1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a52f6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a52f1u; recomp_jump(c, 0x6a52f6u); return;
}
__attribute__((noinline)) void fn_006a52f6(X86 *RECOMP_CTX c) {
    {   /* 006a52f6 ADD ESP,0x4 */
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
    {   /* 006a52f9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a52fbu; recomp_jump(c, 0x6a5309u); return; }  /* 006a52fb JE 0x6a5309 */
    c->eip = 0x6a52fbu; recomp_jump(c, 0x6a52fdu); return;
}
__attribute__((noinline)) void fn_006a52fd(X86 *RECOMP_CTX c) {
    {   /* 006a52fd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a52fe MOV ECX,EAX */
    {   /* 006a5300 CALL 0x6a25a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5305u);
        recomp_call(c, 0x6a25a0u);
    }
    c->eip = 0x6a5300u; recomp_jump(c, 0x6a5305u); return;
}
__attribute__((noinline)) void fn_006a5305(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006a5305 MOV ESI,EAX */
    c->eip = 0x6a5307u; recomp_jump(c, 0x6a530bu); return;  /* 006a5307 JMP 0x6a530b */
}
__attribute__((noinline)) void fn_006a5309(X86 *RECOMP_CTX c) {
    {   /* 006a5309 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a5309u; recomp_jump(c, 0x6a530bu); return;
}
__attribute__((noinline)) void fn_006a530b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x34u));  /* 006a530b MOV EBX,dword ptr [ESP + 0x34] */
    {   /* 006a530f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006a5310 MOV ECX,EBX */
    {   /* 006a5312 CALL 0x6a2620 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5317u);
        recomp_call(c, 0x6a2620u);
    }
    c->eip = 0x6a5312u; recomp_jump(c, 0x6a5317u); return;
}
__attribute__((noinline)) void fn_006a5317(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 006a5317 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006a531b CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5320u);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x6a531bu; recomp_jump(c, 0x6a5320u); return;
}
__attribute__((noinline)) void fn_006a5320(X86 *RECOMP_CTX c) {
    {   /* 006a5320 FSTP float ptr [ESI + 0x14] */
        wrf32((c->r[6] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a5323 CMP dword ptr [EBX + 0x8],0x1 */
        uint32_t ad_ = (c->r[3] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x6a5327u; recomp_jump(c, 0x6a5362u); return; }  /* 006a5327 JNE 0x6a5362 */
    c->eip = 0x6a5327u; recomp_jump(c, 0x6a5329u); return;
}
__attribute__((noinline)) void fn_006a5329(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 006a5329 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 006a532d CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5332u);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x6a532du; recomp_jump(c, 0x6a5332u); return;
}
__attribute__((noinline)) void fn_006a5332(X86 *RECOMP_CTX c) {
    {   /* 006a5332 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 006a5333 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 006a5337 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 006a533a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006a533b MOV ECX,EDI */
    {   /* 006a533d CALL 0x469c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5342u);
        recomp_call(c, 0x469c50u);
    }
    c->eip = 0x6a533du; recomp_jump(c, 0x6a5342u); return;
}
__attribute__((noinline)) void fn_006a5342(X86 *RECOMP_CTX c) {
    {   /* 006a5342 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 006a5343 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 006a5347 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 006a5348 MOV ECX,EBP */
    {   /* 006a534a CALL 0x476320 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a534fu);
        recomp_call(c, 0x476320u);
    }
    c->eip = 0x6a534au; recomp_jump(c, 0x6a534fu); return;
}
__attribute__((noinline)) void fn_006a534f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006a534f MOV ECX,dword ptr [EAX] */
    {   /* 006a5351 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 006a5354 MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 006a5356 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 006a5359 MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006a535c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 006a535f MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x6a535fu; recomp_jump(c, 0x6a5362u); return;
}
__attribute__((noinline)) void fn_006a5362(X86 *RECOMP_CTX c) {
    {   /* 006a5362 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a5363 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006a5364 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a5365 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a5367 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a5368 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a536b RET */
}
__attribute__((noinline)) void fn_006a5370(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006a5370 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x284u));  /* 006a5374 MOV EAX,dword ptr [ECX + 0x284] */
    {   /* 006a537a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a537b XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a537d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a537f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6a5380u; recomp_jump(c, 0x6a53d3u); return; }  /* 006a5380 JL 0x6a53d3 */
    c->eip = 0x6a5380u; recomp_jump(c, 0x6a5382u); return;
}
__attribute__((noinline)) void fn_006a5382(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 006a5382 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 006a5386 CMP dword ptr [EDX],0x1 */
        uint32_t ad_ = c->r[2];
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
    if (!c->eflags_zf) { c->eip = 0x6a5389u; recomp_jump(c, 0x6a539du); return; }  /* 006a5389 JNE 0x6a539d */
    c->eip = 0x6a5389u; recomp_jump(c, 0x6a538bu); return;
}
__attribute__((noinline)) void fn_006a538b(X86 *RECOMP_CTX c) {
    {   /* 006a538b CMP dword ptr [EDX + 0x4],0x1 */
        uint32_t ad_ = (c->r[2] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x6a538fu; recomp_jump(c, 0x6a539du); return; }  /* 006a538f JNE 0x6a539d */
    c->eip = 0x6a538fu; recomp_jump(c, 0x6a5391u); return;
}
__attribute__((noinline)) void fn_006a5391(X86 *RECOMP_CTX c) {
    {   /* 006a5391 CMP word ptr [EDX + 0x24],0x0 */
        uint32_t ad_ = (c->r[2] + 0x24u);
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
    if (c->eflags_zf) { c->eip = 0x6a5396u; recomp_jump(c, 0x6a539du); return; }  /* 006a5396 JE 0x6a539d */
    c->eip = 0x6a5396u; recomp_jump(c, 0x6a5398u); return;
}
__attribute__((noinline)) void fn_006a5398(X86 *RECOMP_CTX c) {
    {   /* 006a5398 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a5399 MOV AL,0x1 */
    {   /* 006a539b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a539c RET */
}
__attribute__((noinline)) void fn_006a539d(X86 *RECOMP_CTX c) {
    {   /* 006a539d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6a539fu; recomp_jump(c, 0x6a53d3u); return; }  /* 006a539f JL 0x6a53d3 */
    c->eip = 0x6a539fu; recomp_jump(c, 0x6a53a1u); return;
}
__attribute__((noinline)) void fn_006a53a1(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd16((c->r[1] + 0x20au)));  /* 006a53a1 MOVZX ESI,word ptr [ECX + 0x20a] */
    {   /* 006a53a8 CMP EAX,ESI */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x6a53aau; recomp_jump(c, 0x6a53d3u); return; }  /* 006a53aa JGE 0x6a53d3 */
    c->eip = 0x6a53aau; recomp_jump(c, 0x6a53acu); return;
}
__attribute__((noinline)) void fn_006a53ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x204u));  /* 006a53ac MOV ECX,dword ptr [ECX + 0x204] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 006a53b2 MOV EAX,dword ptr [ECX + EAX*0x4] */
    {   /* 006a53b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a53b7u; recomp_jump(c, 0x6a53d3u); return; }  /* 006a53b7 JE 0x6a53d3 */
    c->eip = 0x6a53b7u; recomp_jump(c, 0x6a53b9u); return;
}
__attribute__((noinline)) void fn_006a53b9(X86 *RECOMP_CTX c) {
    {   /* 006a53b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006a53ba MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 006a53be PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 006a53bf MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 006a53c3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a53c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a53c5 CALL 0x6a51f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a53cau);
        recomp_call(c, 0x6a51f0u);
    }
    c->eip = 0x6a53c5u; recomp_jump(c, 0x6a53cau); return;
}
__attribute__((noinline)) void fn_006a53ca(X86 *RECOMP_CTX c) {
    {   /* 006a53ca ADD ESP,0x10 */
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
    {   /* 006a53cd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a53cfu; recomp_jump(c, 0x6a53d3u); return; }  /* 006a53cf JE 0x6a53d3 */
    c->eip = 0x6a53cfu; recomp_jump(c, 0x6a53d1u); return;
}
__attribute__((noinline)) void fn_006a53d1(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a53d1 MOV BL,0x1 */
    c->eip = 0x6a53d1u; recomp_jump(c, 0x6a53d3u); return;
}
__attribute__((noinline)) void fn_006a53d3(X86 *RECOMP_CTX c) {
    {   /* 006a53d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 006a53d4 MOV AL,BL */
    {   /* 006a53d6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a53d7 RET */
}
__attribute__((noinline)) void fn_006a53e0(X86 *RECOMP_CTX c) {
    {   /* 006a53e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 006a53e1 MOV EBP,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 006a53e5 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 006a53e8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a53eau; recomp_jump(c, 0x6a5428u); return; }  /* 006a53ea JNE 0x6a5428 */
    c->eip = 0x6a53eau; recomp_jump(c, 0x6a53ecu); return;
}
__attribute__((noinline)) void fn_006a53ec(X86 *RECOMP_CTX c) {
    {   /* 006a53ec CMP dword ptr [EBP],0x1 */
        uint32_t ad_ = c->r[5];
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
    if (!c->eflags_zf) { c->eip = 0x6a53f0u; recomp_jump(c, 0x6a5428u); return; }  /* 006a53f0 JNE 0x6a5428 */
    c->eip = 0x6a53f0u; recomp_jump(c, 0x6a53f2u); return;
}
__attribute__((noinline)) void fn_006a53f2(X86 *RECOMP_CTX c) {
    {   /* 006a53f2 PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a53f4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a53f9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6a53f4u; recomp_jump(c, 0x6a53f9u); return;
}
__attribute__((noinline)) void fn_006a53f9(X86 *RECOMP_CTX c) {
    {   /* 006a53f9 ADD ESP,0x4 */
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
    {   /* 006a53fc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a53feu; recomp_jump(c, 0x6a540eu); return; }  /* 006a53fe JE 0x6a540e */
    c->eip = 0x6a53feu; recomp_jump(c, 0x6a5400u); return;
}
__attribute__((noinline)) void fn_006a5400(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006a5400 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006a5404 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006a5405 MOV ECX,EAX */
    {   /* 006a5407 CALL 0x6a25a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a540cu);
        recomp_call(c, 0x6a25a0u);
    }
    c->eip = 0x6a5407u; recomp_jump(c, 0x6a540cu); return;
}
__attribute__((noinline)) void fn_006a540c(X86 *RECOMP_CTX c) {
    c->eip = 0x6a540cu; recomp_jump(c, 0x6a5410u); return;  /* 006a540c JMP 0x6a5410 */
}
__attribute__((noinline)) void fn_006a540e(X86 *RECOMP_CTX c) {
    {   /* 006a540e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a540eu; recomp_jump(c, 0x6a5410u); return;
}
__attribute__((noinline)) void fn_006a5410(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 006a5410 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 006a5414 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x18u);  /* 006a5415 LEA ECX,dword ptr [EBP + 0x18] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006a5418 MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[5] + 0x28u), (uint32_t)(c->r[0]));  /* 006a541c MOV dword ptr [EBP + 0x28],EAX */
    {   /* 006a541f CALL 0x6e2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5424u);
        recomp_call(c, 0x6e2480u);
    }
    c->eip = 0x6a541fu; recomp_jump(c, 0x6a5424u); return;
}
__attribute__((noinline)) void fn_006a5424(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a5424 MOV AL,0x1 */
    {   /* 006a5426 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a5427 RET */
}
__attribute__((noinline)) void fn_006a5428(X86 *RECOMP_CTX c) {
    {   /* 006a5428 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 006a5429 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 006a542d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a542fu; recomp_jump(c, 0x6a544eu); return; }  /* 006a542f JE 0x6a544e */
    c->eip = 0x6a542fu; recomp_jump(c, 0x6a5431u); return;
}
__attribute__((noinline)) void fn_006a5431(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006a5431 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 006a5433 MOV ECX,EDI */
    {   /* 006a5435 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6a5438u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a5435u; recomp_jump(c, 0x6a5438u); return;
}
__attribute__((noinline)) void fn_006a5438(X86 *RECOMP_CTX c) {
    {   /* 006a5438 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a543au; recomp_jump(c, 0x6a544eu); return; }  /* 006a543a JE 0x6a544e */
    c->eip = 0x6a543au; recomp_jump(c, 0x6a543cu); return;
}
__attribute__((noinline)) void fn_006a543c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 006a543c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6a543cu; recomp_jump(c, 0x6a5440u); return;
}
__attribute__((noinline)) void fn_006a5440(X86 *RECOMP_CTX c) {
    {   /* 006a5440 CMP EAX,0xb493d4 */
        uint32_t a_ = c->r[0], b_ = 0xb493d4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a5445u; recomp_jump(c, 0x6a54b8u); return; }  /* 006a5445 JE 0x6a54b8 */
    c->eip = 0x6a5445u; recomp_jump(c, 0x6a5447u); return;
}
__attribute__((noinline)) void fn_006a5447(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 006a5447 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 006a544a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a544cu; recomp_jump(c, 0x6a5440u); return; }  /* 006a544c JNE 0x6a5440 */
    c->eip = 0x6a544cu; recomp_jump(c, 0x6a544eu); return;
}
__attribute__((noinline)) void fn_006a544e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 006a544e MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 006a5455 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5456 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5457 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006a5459 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x0u));  /* 006a545b MOV byte ptr [ESP + 0x1c],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a5460u; recomp_jump(c, 0x6a54afu); return; }  /* 006a5460 JBE 0x6a54af */
    c->eip = 0x6a5460u; recomp_jump(c, 0x6a5462u); return;
}
__attribute__((noinline)) void fn_006a5462(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 006a5462 MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x6a5462u; recomp_jump(c, 0x6a5466u); return;
}
__attribute__((noinline)) void fn_006a5466(X86 *RECOMP_CTX c) {
    {   /* 006a5466 CMP dword ptr [EBP],0x1 */
        uint32_t ad_ = c->r[5];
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
    if (!c->eflags_zf) { c->eip = 0x6a546au; recomp_jump(c, 0x6a5479u); return; }  /* 006a546a JNE 0x6a5479 */
    c->eip = 0x6a546au; recomp_jump(c, 0x6a546cu); return;
}
__attribute__((noinline)) void fn_006a546c(X86 *RECOMP_CTX c) {
    {   /* 006a546c CMP dword ptr [EBP + 0x4],0x1 */
        uint32_t ad_ = (c->r[5] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x6a5470u; recomp_jump(c, 0x6a5479u); return; }  /* 006a5470 JNE 0x6a5479 */
    c->eip = 0x6a5470u; recomp_jump(c, 0x6a5472u); return;
}
__attribute__((noinline)) void fn_006a5472(X86 *RECOMP_CTX c) {
    {   /* 006a5472 CMP word ptr [EBP + 0x24],0x0 */
        uint32_t ad_ = (c->r[5] + 0x24u);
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
    if (!c->eflags_zf) { c->eip = 0x6a5477u; recomp_jump(c, 0x6a54cfu); return; }  /* 006a5477 JNE 0x6a54cf */
    c->eip = 0x6a5477u; recomp_jump(c, 0x6a5479u); return;
}
__attribute__((noinline)) void fn_006a5479(X86 *RECOMP_CTX c) {
    {   /* 006a5479 CMP EAX,ESI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6a547bu; recomp_jump(c, 0x6a54a3u); return; }  /* 006a547b JBE 0x6a54a3 */
    c->eip = 0x6a547bu; recomp_jump(c, 0x6a547du); return;
}
__attribute__((noinline)) void fn_006a547d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x204u));  /* 006a547d MOV EAX,dword ptr [EDI + 0x204] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 006a5483 MOV EAX,dword ptr [EAX + ESI*0x4] */
    {   /* 006a5486 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a5488u; recomp_jump(c, 0x6a54a3u); return; }  /* 006a5488 JE 0x6a54a3 */
    c->eip = 0x6a5488u; recomp_jump(c, 0x6a548au); return;
}
__attribute__((noinline)) void fn_006a548a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006a548a MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 006a548e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a548f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5490 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5491 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5492 CALL 0x6a51f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5497u);
        recomp_call(c, 0x6a51f0u);
    }
    c->eip = 0x6a5492u; recomp_jump(c, 0x6a5497u); return;
}
__attribute__((noinline)) void fn_006a5497(X86 *RECOMP_CTX c) {
    {   /* 006a5497 ADD ESP,0x10 */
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
    {   /* 006a549a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a549cu; recomp_jump(c, 0x6a54a3u); return; }  /* 006a549c JE 0x6a54a3 */
    c->eip = 0x6a549cu; recomp_jump(c, 0x6a549eu); return;
}
__attribute__((noinline)) void fn_006a549e(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 006a549e MOV byte ptr [ESP + 0x1c],0x1 */
    c->eip = 0x6a549eu; recomp_jump(c, 0x6a54a3u); return;
}
__attribute__((noinline)) void fn_006a54a3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 006a54a3 MOVZX EAX,word ptr [EDI + 0x20a] */
    {   /* 006a54aa INC ESI */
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
    {   /* 006a54ab CMP ESI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6a54adu; recomp_jump(c, 0x6a5466u); return; }  /* 006a54ad JB 0x6a5466 */
    c->eip = 0x6a54adu; recomp_jump(c, 0x6a54afu); return;
}
__attribute__((noinline)) void fn_006a54af(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 006a54af MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 006a54b3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a54b4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a54b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a54b6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a54b7 RET */
}
__attribute__((noinline)) void fn_006a54b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006a54b8 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 006a54bc MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 006a54c0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a54c1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a54c2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a54c3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a54c4 CALL 0x6a5370 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a54c9u);
        recomp_call(c, 0x6a5370u);
    }
    c->eip = 0x6a54c4u; recomp_jump(c, 0x6a54c9u); return;
}
__attribute__((noinline)) void fn_006a54c9(X86 *RECOMP_CTX c) {
    {   /* 006a54c9 ADD ESP,0x10 */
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
    {   /* 006a54cc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a54cd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a54ce RET */
}
__attribute__((noinline)) void fn_006a54cf(X86 *RECOMP_CTX c) {
    {   /* 006a54cf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006a54d0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006a54d1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006a54d2 MOV AL,0x1 */
    {   /* 006a54d4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a54d5 RET */
}
__attribute__((noinline)) void fn_006a5830(X86 *RECOMP_CTX c) {
    {   /* 006a5830 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 006a5831 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 006a5835 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6a5837u; recomp_jump(c, 0x6a5840u); return; }  /* 006a5837 JNE 0x6a5840 */
    c->eip = 0x6a5837u; recomp_jump(c, 0x6a5839u); return;
}
__attribute__((noinline)) void fn_006a5839(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 006a5839 MOV EAX,0x1 */
    {   /* 006a583e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a583f RET */
}
__attribute__((noinline)) void fn_006a5840(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006a5840 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006a5844 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006a5845 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = (c->r[4] + 0x18u);  /* 006a5849 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 006a584d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a584e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a584f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5850 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a5851 CALL 0x964391 */
        c->r[4] -= 4; wr32(c->r[4], 0x6a5856u);
        recomp_call(c, 0x964391u);
    }
    c->eip = 0x6a5851u; recomp_jump(c, 0x6a5856u); return;
}
__attribute__((noinline)) void fn_006a5856(X86 *RECOMP_CTX c) {
    {   /* 006a5856 ADD ESP,0x10 */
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
    {   /* 006a5859 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6a585bu; recomp_jump(c, 0x6a586fu); return; }  /* 006a585b JL 0x6a586f */
    c->eip = 0x6a585bu; recomp_jump(c, 0x6a585du); return;
}
__attribute__((noinline)) void fn_006a585d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0xffffffffu);  /* 006a585d LEA EDX,dword ptr [ESI + -0x1] */
    {   /* 006a5860 CMP EAX,EDX */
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
    if (!c->eflags_zf) { c->eip = 0x6a5862u; recomp_jump(c, 0x6a586fu); return; }  /* 006a5862 JNE 0x6a586f */
    c->eip = 0x6a5862u; recomp_jump(c, 0x6a5864u); return;
}
__attribute__((noinline)) void fn_006a5864(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + c->r[6] + 0xffffffffu))) & 0xffu);  /* 006a5864 MOV CL,byte ptr [EDI + ESI*0x1 + -0x1] */
    {   /* 006a5868 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6a586au; recomp_jump(c, 0x6a586fu); return; }  /* 006a586a JE 0x6a586f */
    c->eip = 0x6a586au; recomp_jump(c, 0x6a586cu); return;
}
__attribute__((noinline)) void fn_006a586c(X86 *RECOMP_CTX c) {
    {   /* 006a586c OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6a586cu; recomp_jump(c, 0x6a586fu); return;
}
__attribute__((noinline)) void fn_006a586f(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + c->r[6] + 0xffffffffu), (uint8_t)(0x0u));  /* 006a586f MOV byte ptr [EDI + ESI*0x1 + -0x1],0x0 */
    {   /* 006a5874 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006a5875 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a5876 RET */
}
__attribute__((noinline)) void fn_006a7910(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006a7910 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006a7914 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[0] + 0x21cu));  /* 006a7918 MOV EAX,dword ptr [EAX + 0x21c] */
    {   /* 006a791e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 006a7920 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 006a7924 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a7925 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a7927 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006a7928 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x4u));  /* 006a7929 MOV dword ptr [ESP + 0x18],0x4 */
    {   /* 006a7931 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6a7934u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6a7931u; recomp_jump(c, 0x6a7934u); return;
}
__attribute__((noinline)) void fn_006a7934(X86 *RECOMP_CTX c) {
    {   /* 006a7934 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006a7937 RET */
}
bool unit_006a0008(X86* c, uint32_t va) {
    switch (va) {
    case 0x6a0008: fn_006a0008(c); return true;
    case 0x6a000f: fn_006a000f(c); return true;
    case 0x6a001c: fn_006a001c(c); return true;
    case 0x6a0033: fn_006a0033(c); return true;
    case 0x6a003d: fn_006a003d(c); return true;
    case 0x6a0045: fn_006a0045(c); return true;
    case 0x6a004e: fn_006a004e(c); return true;
    case 0x6a0061: fn_006a0061(c); return true;
    case 0x6a0071: fn_006a0071(c); return true;
    case 0x6a0075: fn_006a0075(c); return true;
    case 0x6a0077: fn_006a0077(c); return true;
    case 0x6a0088: fn_006a0088(c); return true;
    case 0x6a008c: fn_006a008c(c); return true;
    case 0x6a0093: fn_006a0093(c); return true;
    case 0x6a0099: fn_006a0099(c); return true;
    case 0x6a00a0: fn_006a00a0(c); return true;
    case 0x6a00ab: fn_006a00ab(c); return true;
    case 0x6a00c2: fn_006a00c2(c); return true;
    case 0x6a00c6: fn_006a00c6(c); return true;
    case 0x6a00cd: fn_006a00cd(c); return true;
    case 0x6a00d5: fn_006a00d5(c); return true;
    case 0x6a00e1: fn_006a00e1(c); return true;
    case 0x6a00e9: fn_006a00e9(c); return true;
    case 0x6a0110: fn_006a0110(c); return true;
    case 0x6a011b: fn_006a011b(c); return true;
    case 0x6a012b: fn_006a012b(c); return true;
    case 0x6a0131: fn_006a0131(c); return true;
    case 0x6a013e: fn_006a013e(c); return true;
    case 0x6a0140: fn_006a0140(c); return true;
    case 0x6a0150: fn_006a0150(c); return true;
    case 0x6a0176: fn_006a0176(c); return true;
    case 0x6a017f: fn_006a017f(c); return true;
    case 0x6a0192: fn_006a0192(c); return true;
    case 0x6a01a0: fn_006a01a0(c); return true;
    case 0x6a01a4: fn_006a01a4(c); return true;
    case 0x6a01a6: fn_006a01a6(c); return true;
    case 0x6a01b5: fn_006a01b5(c); return true;
    case 0x6a01b9: fn_006a01b9(c); return true;
    case 0x6a01c3: fn_006a01c3(c); return true;
    case 0x6a01c7: fn_006a01c7(c); return true;
    case 0x6a01cb: fn_006a01cb(c); return true;
    case 0x6a01d3: fn_006a01d3(c); return true;
    case 0x6a01da: fn_006a01da(c); return true;
    case 0x6a01e4: fn_006a01e4(c); return true;
    case 0x6a01f0: fn_006a01f0(c); return true;
    case 0x6a01f6: fn_006a01f6(c); return true;
    case 0x6a01ff: fn_006a01ff(c); return true;
    case 0x6a0205: fn_006a0205(c); return true;
    case 0x6a020f: fn_006a020f(c); return true;
    case 0x6a0217: fn_006a0217(c); return true;
    case 0x6a021f: fn_006a021f(c); return true;
    case 0x6a0221: fn_006a0221(c); return true;
    case 0x6a0240: fn_006a0240(c); return true;
    case 0x6a0270: fn_006a0270(c); return true;
    case 0x6a0280: fn_006a0280(c); return true;
    case 0x6a0286: fn_006a0286(c); return true;
    case 0x6a0289: fn_006a0289(c); return true;
    case 0x6a0290: fn_006a0290(c); return true;
    case 0x6a02c0: fn_006a02c0(c); return true;
    case 0x6a02e0: fn_006a02e0(c); return true;
    case 0x6a02f7: fn_006a02f7(c); return true;
    case 0x6a0300: fn_006a0300(c); return true;
    case 0x6a0306: fn_006a0306(c); return true;
    case 0x6a0310: fn_006a0310(c); return true;
    case 0x6a0320: fn_006a0320(c); return true;
    case 0x6a0330: fn_006a0330(c); return true;
    case 0x6a0338: fn_006a0338(c); return true;
    case 0x6a033c: fn_006a033c(c); return true;
    case 0x6a0346: fn_006a0346(c); return true;
    case 0x6a0350: fn_006a0350(c); return true;
    case 0x6a0354: fn_006a0354(c); return true;
    case 0x6a0359: fn_006a0359(c); return true;
    case 0x6a035d: fn_006a035d(c); return true;
    case 0x6a0364: fn_006a0364(c); return true;
    case 0x6a036e: fn_006a036e(c); return true;
    case 0x6a0380: fn_006a0380(c); return true;
    case 0x6a03a5: fn_006a03a5(c); return true;
    case 0x6a03af: fn_006a03af(c); return true;
    case 0x6a03c4: fn_006a03c4(c); return true;
    case 0x6a03d0: fn_006a03d0(c); return true;
    case 0x6a03da: fn_006a03da(c); return true;
    case 0x6a03de: fn_006a03de(c); return true;
    case 0x6a03e6: fn_006a03e6(c); return true;
    case 0x6a0400: fn_006a0400(c); return true;
    case 0x6a0408: fn_006a0408(c); return true;
    case 0x6a040f: fn_006a040f(c); return true;
    case 0x6a0415: fn_006a0415(c); return true;
    case 0x6a0418: fn_006a0418(c); return true;
    case 0x6a0420: fn_006a0420(c); return true;
    case 0x6a044d: fn_006a044d(c); return true;
    case 0x6a045b: fn_006a045b(c); return true;
    case 0x6a0469: fn_006a0469(c); return true;
    case 0x6a0470: fn_006a0470(c); return true;
    case 0x6a047e: fn_006a047e(c); return true;
    case 0x6a048c: fn_006a048c(c); return true;
    case 0x6a04ab: fn_006a04ab(c); return true;
    case 0x6a04b0: fn_006a04b0(c); return true;
    case 0x6a04bb: fn_006a04bb(c); return true;
    case 0x6a04c5: fn_006a04c5(c); return true;
    case 0x6a04d8: fn_006a04d8(c); return true;
    case 0x6a04e1: fn_006a04e1(c); return true;
    case 0x6a04eb: fn_006a04eb(c); return true;
    case 0x6a04ef: fn_006a04ef(c); return true;
    case 0x6a04f7: fn_006a04f7(c); return true;
    case 0x6a04fc: fn_006a04fc(c); return true;
    case 0x6a0502: fn_006a0502(c); return true;
    case 0x6a0515: fn_006a0515(c); return true;
    case 0x6a0521: fn_006a0521(c); return true;
    case 0x6a0525: fn_006a0525(c); return true;
    case 0x6a0538: fn_006a0538(c); return true;
    case 0x6a0540: fn_006a0540(c); return true;
    case 0x6a054b: fn_006a054b(c); return true;
    case 0x6a0555: fn_006a0555(c); return true;
    case 0x6a0566: fn_006a0566(c); return true;
    case 0x6a056f: fn_006a056f(c); return true;
    case 0x6a0579: fn_006a0579(c); return true;
    case 0x6a057d: fn_006a057d(c); return true;
    case 0x6a0585: fn_006a0585(c); return true;
    case 0x6a058c: fn_006a058c(c); return true;
    case 0x6a0590: fn_006a0590(c); return true;
    case 0x6a05a5: fn_006a05a5(c); return true;
    case 0x6a05b5: fn_006a05b5(c); return true;
    case 0x6a05b9: fn_006a05b9(c); return true;
    case 0x6a05db: fn_006a05db(c); return true;
    case 0x6a05dd: fn_006a05dd(c); return true;
    case 0x6a05e4: fn_006a05e4(c); return true;
    case 0x6a05ec: fn_006a05ec(c); return true;
    case 0x6a05f2: fn_006a05f2(c); return true;
    case 0x6a0610: fn_006a0610(c); return true;
    case 0x6a0644: fn_006a0644(c); return true;
    case 0x6a067b: fn_006a067b(c); return true;
    case 0x6a06a0: fn_006a06a0(c); return true;
    case 0x6a06d1: fn_006a06d1(c); return true;
    case 0x6a06d5: fn_006a06d5(c); return true;
    case 0x6a06e0: fn_006a06e0(c); return true;
    case 0x6a06e7: fn_006a06e7(c); return true;
    case 0x6a06f0: fn_006a06f0(c); return true;
    case 0x6a06f4: fn_006a06f4(c); return true;
    case 0x6a06f8: fn_006a06f8(c); return true;
    case 0x6a06fa: fn_006a06fa(c); return true;
    case 0x6a06fd: fn_006a06fd(c); return true;
    case 0x6a070b: fn_006a070b(c); return true;
    case 0x6a0710: fn_006a0710(c); return true;
    case 0x6a0717: fn_006a0717(c); return true;
    case 0x6a072a: fn_006a072a(c); return true;
    case 0x6a0736: fn_006a0736(c); return true;
    case 0x6a0738: fn_006a0738(c); return true;
    case 0x6a073a: fn_006a073a(c); return true;
    case 0x6a074c: fn_006a074c(c); return true;
    case 0x6a074e: fn_006a074e(c); return true;
    case 0x6a0755: fn_006a0755(c); return true;
    case 0x6a0759: fn_006a0759(c); return true;
    case 0x6a075d: fn_006a075d(c); return true;
    case 0x6a075f: fn_006a075f(c); return true;
    case 0x6a0762: fn_006a0762(c); return true;
    case 0x6a0765: fn_006a0765(c); return true;
    case 0x6a076d: fn_006a076d(c); return true;
    case 0x6a077d: fn_006a077d(c); return true;
    case 0x6a077f: fn_006a077f(c); return true;
    case 0x6a07a0: fn_006a07a0(c); return true;
    case 0x6a07ef: fn_006a07ef(c); return true;
    case 0x6a080a: fn_006a080a(c); return true;
    case 0x6a0829: fn_006a0829(c); return true;
    case 0x6a0846: fn_006a0846(c); return true;
    case 0x6a0858: fn_006a0858(c); return true;
    case 0x6a0872: fn_006a0872(c); return true;
    case 0x6a0893: fn_006a0893(c); return true;
    case 0x6a08a5: fn_006a08a5(c); return true;
    case 0x6a08bf: fn_006a08bf(c); return true;
    case 0x6a08dd: fn_006a08dd(c); return true;
    case 0x6a08e4: fn_006a08e4(c); return true;
    case 0x6a08f2: fn_006a08f2(c); return true;
    case 0x6a08fa: fn_006a08fa(c); return true;
    case 0x6a090e: fn_006a090e(c); return true;
    case 0x6a0912: fn_006a0912(c); return true;
    case 0x6a0918: fn_006a0918(c); return true;
    case 0x6a0922: fn_006a0922(c); return true;
    case 0x6a0943: fn_006a0943(c); return true;
    case 0x6a0950: fn_006a0950(c); return true;
    case 0x6a0974: fn_006a0974(c); return true;
    case 0x6a0980: fn_006a0980(c); return true;
    case 0x6a098b: fn_006a098b(c); return true;
    case 0x6a0991: fn_006a0991(c); return true;
    case 0x6a0998: fn_006a0998(c); return true;
    case 0x6a09ab: fn_006a09ab(c); return true;
    case 0x6a09b8: fn_006a09b8(c); return true;
    case 0x6a09bc: fn_006a09bc(c); return true;
    case 0x6a09be: fn_006a09be(c); return true;
    case 0x6a09c6: fn_006a09c6(c); return true;
    case 0x6a09d0: fn_006a09d0(c); return true;
    case 0x6a09e3: fn_006a09e3(c); return true;
    case 0x6a09f5: fn_006a09f5(c); return true;
    case 0x6a09f9: fn_006a09f9(c); return true;
    case 0x6a0a01: fn_006a0a01(c); return true;
    case 0x6a0a03: fn_006a0a03(c); return true;
    case 0x6a0a20: fn_006a0a20(c); return true;
    case 0x6a0a28: fn_006a0a28(c); return true;
    case 0x6a0a2f: fn_006a0a2f(c); return true;
    case 0x6a0a35: fn_006a0a35(c); return true;
    case 0x6a0a38: fn_006a0a38(c); return true;
    case 0x6a0a40: fn_006a0a40(c); return true;
    case 0x6a0a80: fn_006a0a80(c); return true;
    case 0x6a0a8f: fn_006a0a8f(c); return true;
    case 0x6a0aae: fn_006a0aae(c); return true;
    case 0x6a1e30: fn_006a1e30(c); return true;
    case 0x6a1e36: fn_006a1e36(c); return true;
    case 0x6a1e70: fn_006a1e70(c); return true;
    case 0x6a1eb7: fn_006a1eb7(c); return true;
    case 0x6a1ec1: fn_006a1ec1(c); return true;
    case 0x6a1ec5: fn_006a1ec5(c); return true;
    case 0x6a1ec9: fn_006a1ec9(c); return true;
    case 0x6a1ed1: fn_006a1ed1(c); return true;
    case 0x6a1ed4: fn_006a1ed4(c); return true;
    case 0x6a1ef0: fn_006a1ef0(c); return true;
    case 0x6a1f02: fn_006a1f02(c); return true;
    case 0x6a1f08: fn_006a1f08(c); return true;
    case 0x6a1f0c: fn_006a1f0c(c); return true;
    case 0x6a1f10: fn_006a1f10(c); return true;
    case 0x6a1f18: fn_006a1f18(c); return true;
    case 0x6a1f1e: fn_006a1f1e(c); return true;
    case 0x6a1f24: fn_006a1f24(c); return true;
    case 0x6a1f28: fn_006a1f28(c); return true;
    case 0x6a1f2c: fn_006a1f2c(c); return true;
    case 0x6a1f34: fn_006a1f34(c); return true;
    case 0x6a1f3b: fn_006a1f3b(c); return true;
    case 0x6a1f41: fn_006a1f41(c); return true;
    case 0x6a1f44: fn_006a1f44(c); return true;
    case 0x6a1f50: fn_006a1f50(c); return true;
    case 0x6a1f60: fn_006a1f60(c); return true;
    case 0x6a1f6c: fn_006a1f6c(c); return true;
    case 0x6a1f70: fn_006a1f70(c); return true;
    case 0x6a1f78: fn_006a1f78(c); return true;
    case 0x6a1f8b: fn_006a1f8b(c); return true;
    case 0x6a1f8f: fn_006a1f8f(c); return true;
    case 0x6a1f9d: fn_006a1f9d(c); return true;
    case 0x6a1fa2: fn_006a1fa2(c); return true;
    case 0x6a1fa6: fn_006a1fa6(c); return true;
    case 0x6a1fad: fn_006a1fad(c); return true;
    case 0x6a1fb7: fn_006a1fb7(c); return true;
    case 0x6a1fbb: fn_006a1fbb(c); return true;
    case 0x6a1fbf: fn_006a1fbf(c); return true;
    case 0x6a1fc7: fn_006a1fc7(c); return true;
    case 0x6a1fcd: fn_006a1fcd(c); return true;
    case 0x6a1fd7: fn_006a1fd7(c); return true;
    case 0x6a1fdb: fn_006a1fdb(c); return true;
    case 0x6a1fdf: fn_006a1fdf(c); return true;
    case 0x6a1fe7: fn_006a1fe7(c); return true;
    case 0x6a1fed: fn_006a1fed(c); return true;
    case 0x6a1ff0: fn_006a1ff0(c); return true;
    case 0x6a1ffd: fn_006a1ffd(c); return true;
    case 0x6a1fff: fn_006a1fff(c); return true;
    case 0x6a2000: fn_006a2000(c); return true;
    case 0x6a2010: fn_006a2010(c); return true;
    case 0x6a201c: fn_006a201c(c); return true;
    case 0x6a2021: fn_006a2021(c); return true;
    case 0x6a2035: fn_006a2035(c); return true;
    case 0x6a203c: fn_006a203c(c); return true;
    case 0x6a2045: fn_006a2045(c); return true;
    case 0x6a204c: fn_006a204c(c); return true;
    case 0x6a205d: fn_006a205d(c); return true;
    case 0x6a2068: fn_006a2068(c); return true;
    case 0x6a2071: fn_006a2071(c); return true;
    case 0x6a2085: fn_006a2085(c); return true;
    case 0x6a2093: fn_006a2093(c); return true;
    case 0x6a209d: fn_006a209d(c); return true;
    case 0x6a20a4: fn_006a20a4(c); return true;
    case 0x6a20ae: fn_006a20ae(c); return true;
    case 0x6a20bb: fn_006a20bb(c); return true;
    case 0x6a20d7: fn_006a20d7(c); return true;
    case 0x6a20e4: fn_006a20e4(c); return true;
    case 0x6a20ec: fn_006a20ec(c); return true;
    case 0x6a20f1: fn_006a20f1(c); return true;
    case 0x6a20fa: fn_006a20fa(c); return true;
    case 0x6a2104: fn_006a2104(c); return true;
    case 0x6a2111: fn_006a2111(c); return true;
    case 0x6a211a: fn_006a211a(c); return true;
    case 0x6a2120: fn_006a2120(c); return true;
    case 0x6a212d: fn_006a212d(c); return true;
    case 0x6a2135: fn_006a2135(c); return true;
    case 0x6a2137: fn_006a2137(c); return true;
    case 0x6a213e: fn_006a213e(c); return true;
    case 0x6a2143: fn_006a2143(c); return true;
    case 0x6a2147: fn_006a2147(c); return true;
    case 0x6a2156: fn_006a2156(c); return true;
    case 0x6a2158: fn_006a2158(c); return true;
    case 0x6a2160: fn_006a2160(c); return true;
    case 0x6a2168: fn_006a2168(c); return true;
    case 0x6a2178: fn_006a2178(c); return true;
    case 0x6a2182: fn_006a2182(c); return true;
    case 0x6a218c: fn_006a218c(c); return true;
    case 0x6a2190: fn_006a2190(c); return true;
    case 0x6a2194: fn_006a2194(c); return true;
    case 0x6a219c: fn_006a219c(c); return true;
    case 0x6a21a0: fn_006a21a0(c); return true;
    case 0x6a21b0: fn_006a21b0(c); return true;
    case 0x6a21c9: fn_006a21c9(c); return true;
    case 0x6a220f: fn_006a220f(c); return true;
    case 0x6a22c3: fn_006a22c3(c); return true;
    case 0x6a2374: fn_006a2374(c); return true;
    case 0x6a23a3: fn_006a23a3(c); return true;
    case 0x6a2403: fn_006a2403(c); return true;
    case 0x6a24c0: fn_006a24c0(c); return true;
    case 0x6a24d4: fn_006a24d4(c); return true;
    case 0x6a24e3: fn_006a24e3(c); return true;
    case 0x6a24e6: fn_006a24e6(c); return true;
    case 0x6a24f0: fn_006a24f0(c); return true;
    case 0x6a2530: fn_006a2530(c); return true;
    case 0x6a2570: fn_006a2570(c); return true;
    case 0x6a257a: fn_006a257a(c); return true;
    case 0x6a2585: fn_006a2585(c); return true;
    case 0x6a258f: fn_006a258f(c); return true;
    case 0x6a25a0: fn_006a25a0(c); return true;
    case 0x6a25c3: fn_006a25c3(c); return true;
    case 0x6a25c7: fn_006a25c7(c); return true;
    case 0x6a25d1: fn_006a25d1(c); return true;
    case 0x6a25d5: fn_006a25d5(c); return true;
    case 0x6a25d9: fn_006a25d9(c); return true;
    case 0x6a25e1: fn_006a25e1(c); return true;
    case 0x6a25e7: fn_006a25e7(c); return true;
    case 0x6a25f1: fn_006a25f1(c); return true;
    case 0x6a25f8: fn_006a25f8(c); return true;
    case 0x6a2602: fn_006a2602(c); return true;
    case 0x6a2606: fn_006a2606(c); return true;
    case 0x6a260a: fn_006a260a(c); return true;
    case 0x6a2612: fn_006a2612(c); return true;
    case 0x6a2615: fn_006a2615(c); return true;
    case 0x6a2620: fn_006a2620(c); return true;
    case 0x6a2634: fn_006a2634(c); return true;
    case 0x6a2640: fn_006a2640(c); return true;
    case 0x6a26aa: fn_006a26aa(c); return true;
    case 0x6a26e9: fn_006a26e9(c); return true;
    case 0x6a2725: fn_006a2725(c); return true;
    case 0x6a2764: fn_006a2764(c); return true;
    case 0x6a276b: fn_006a276b(c); return true;
    case 0x6a2770: fn_006a2770(c); return true;
    case 0x6a2774: fn_006a2774(c); return true;
    case 0x6a277d: fn_006a277d(c); return true;
    case 0x6a2790: fn_006a2790(c); return true;
    case 0x6a279e: fn_006a279e(c); return true;
    case 0x6a27b3: fn_006a27b3(c); return true;
    case 0x6a27bb: fn_006a27bb(c); return true;
    case 0x6a27c2: fn_006a27c2(c); return true;
    case 0x6a27d1: fn_006a27d1(c); return true;
    case 0x6a27d5: fn_006a27d5(c); return true;
    case 0x6a27dc: fn_006a27dc(c); return true;
    case 0x6a27f4: fn_006a27f4(c); return true;
    case 0x6a2810: fn_006a2810(c); return true;
    case 0x6a2824: fn_006a2824(c); return true;
    case 0x6a282d: fn_006a282d(c); return true;
    case 0x6a2842: fn_006a2842(c); return true;
    case 0x6a28a1: fn_006a28a1(c); return true;
    case 0x6a2903: fn_006a2903(c); return true;
    case 0x6a2960: fn_006a2960(c); return true;
    case 0x6a296b: fn_006a296b(c); return true;
    case 0x6a2977: fn_006a2977(c); return true;
    case 0x6a297e: fn_006a297e(c); return true;
    case 0x6a298d: fn_006a298d(c); return true;
    case 0x6a2991: fn_006a2991(c); return true;
    case 0x6a2993: fn_006a2993(c); return true;
    case 0x6a29a4: fn_006a29a4(c); return true;
    case 0x6a29c6: fn_006a29c6(c); return true;
    case 0x6a2a4b: fn_006a2a4b(c); return true;
    case 0x6a2abd: fn_006a2abd(c); return true;
    case 0x6a2ae6: fn_006a2ae6(c); return true;
    case 0x6a2af5: fn_006a2af5(c); return true;
    case 0x6a2c24: fn_006a2c24(c); return true;
    case 0x6a2c40: fn_006a2c40(c); return true;
    case 0x6a2c56: fn_006a2c56(c); return true;
    case 0x6a2c7c: fn_006a2c7c(c); return true;
    case 0x6a2ca2: fn_006a2ca2(c); return true;
    case 0x6a2cac: fn_006a2cac(c); return true;
    case 0x6a2cb3: fn_006a2cb3(c); return true;
    case 0x6a2cc9: fn_006a2cc9(c); return true;
    case 0x6a2cdc: fn_006a2cdc(c); return true;
    case 0x6a2cea: fn_006a2cea(c); return true;
    case 0x6a2ced: fn_006a2ced(c); return true;
    case 0x6a2cff: fn_006a2cff(c); return true;
    case 0x6a2d27: fn_006a2d27(c); return true;
    case 0x6a2d36: fn_006a2d36(c); return true;
    case 0x6a2eb3: fn_006a2eb3(c); return true;
    case 0x6a2ec5: fn_006a2ec5(c); return true;
    case 0x6a2ee1: fn_006a2ee1(c); return true;
    case 0x6a2efb: fn_006a2efb(c); return true;
    case 0x6a2f1c: fn_006a2f1c(c); return true;
    case 0x6a2f62: fn_006a2f62(c); return true;
    case 0x6a2fb1: fn_006a2fb1(c); return true;
    case 0x6a30ec: fn_006a30ec(c); return true;
    case 0x6a30f8: fn_006a30f8(c); return true;
    case 0x6a3101: fn_006a3101(c); return true;
    case 0x6a3110: fn_006a3110(c); return true;
    case 0x6a312f: fn_006a312f(c); return true;
    case 0x6a3143: fn_006a3143(c); return true;
    case 0x6a315c: fn_006a315c(c); return true;
    case 0x6a3179: fn_006a3179(c); return true;
    case 0x6a318b: fn_006a318b(c); return true;
    case 0x6a31b3: fn_006a31b3(c); return true;
    case 0x6a31c2: fn_006a31c2(c); return true;
    case 0x6a325b: fn_006a325b(c); return true;
    case 0x6a3270: fn_006a3270(c); return true;
    case 0x6a3285: fn_006a3285(c); return true;
    case 0x6a329e: fn_006a329e(c); return true;
    case 0x6a32b7: fn_006a32b7(c); return true;
    case 0x6a32d0: fn_006a32d0(c); return true;
    case 0x6a32fc: fn_006a32fc(c); return true;
    case 0x6a3303: fn_006a3303(c); return true;
    case 0x6a332f: fn_006a332f(c); return true;
    case 0x6a334b: fn_006a334b(c); return true;
    case 0x6a3364: fn_006a3364(c); return true;
    case 0x6a3381: fn_006a3381(c); return true;
    case 0x6a339a: fn_006a339a(c); return true;
    case 0x6a33c6: fn_006a33c6(c); return true;
    case 0x6a33cd: fn_006a33cd(c); return true;
    case 0x6a33f6: fn_006a33f6(c); return true;
    case 0x6a3417: fn_006a3417(c); return true;
    case 0x6a3435: fn_006a3435(c); return true;
    case 0x6a3441: fn_006a3441(c); return true;
    case 0x6a3449: fn_006a3449(c); return true;
    case 0x6a345e: fn_006a345e(c); return true;
    case 0x6a3475: fn_006a3475(c); return true;
    case 0x6a347e: fn_006a347e(c); return true;
    case 0x6a3486: fn_006a3486(c); return true;
    case 0x6a348f: fn_006a348f(c); return true;
    case 0x6a34a0: fn_006a34a0(c); return true;
    case 0x6a350a: fn_006a350a(c); return true;
    case 0x6a3549: fn_006a3549(c); return true;
    case 0x6a3585: fn_006a3585(c); return true;
    case 0x6a35c4: fn_006a35c4(c); return true;
    case 0x6a35cb: fn_006a35cb(c); return true;
    case 0x6a35d2: fn_006a35d2(c); return true;
    case 0x6a35d6: fn_006a35d6(c); return true;
    case 0x6a35df: fn_006a35df(c); return true;
    case 0x6a35f2: fn_006a35f2(c); return true;
    case 0x6a3600: fn_006a3600(c); return true;
    case 0x6a3617: fn_006a3617(c); return true;
    case 0x6a361f: fn_006a361f(c); return true;
    case 0x6a3626: fn_006a3626(c); return true;
    case 0x6a3635: fn_006a3635(c); return true;
    case 0x6a3651: fn_006a3651(c); return true;
    case 0x6a3688: fn_006a3688(c); return true;
    case 0x6a36f0: fn_006a36f0(c); return true;
    case 0x6a375b: fn_006a375b(c); return true;
    case 0x6a37bf: fn_006a37bf(c); return true;
    case 0x6a37ca: fn_006a37ca(c); return true;
    case 0x6a37d6: fn_006a37d6(c); return true;
    case 0x6a37dd: fn_006a37dd(c); return true;
    case 0x6a37ec: fn_006a37ec(c); return true;
    case 0x6a37f0: fn_006a37f0(c); return true;
    case 0x6a37f2: fn_006a37f2(c); return true;
    case 0x6a3803: fn_006a3803(c); return true;
    case 0x6a3825: fn_006a3825(c); return true;
    case 0x6a38aa: fn_006a38aa(c); return true;
    case 0x6a391f: fn_006a391f(c); return true;
    case 0x6a3948: fn_006a3948(c); return true;
    case 0x6a3957: fn_006a3957(c); return true;
    case 0x6a3aa1: fn_006a3aa1(c); return true;
    case 0x6a3ab9: fn_006a3ab9(c); return true;
    case 0x6a3bf6: fn_006a3bf6(c); return true;
    case 0x6a3c09: fn_006a3c09(c); return true;
    case 0x6a3c17: fn_006a3c17(c); return true;
    case 0x6a3c1a: fn_006a3c1a(c); return true;
    case 0x6a3c2c: fn_006a3c2c(c); return true;
    case 0x6a3c54: fn_006a3c54(c); return true;
    case 0x6a3c63: fn_006a3c63(c); return true;
    case 0x6a3de0: fn_006a3de0(c); return true;
    case 0x6a3df2: fn_006a3df2(c); return true;
    case 0x6a3e0a: fn_006a3e0a(c); return true;
    case 0x6a3eed: fn_006a3eed(c); return true;
    case 0x6a4031: fn_006a4031(c); return true;
    case 0x6a403d: fn_006a403d(c); return true;
    case 0x6a4046: fn_006a4046(c); return true;
    case 0x6a4055: fn_006a4055(c); return true;
    case 0x6a4074: fn_006a4074(c); return true;
    case 0x6a4088: fn_006a4088(c); return true;
    case 0x6a40a1: fn_006a40a1(c); return true;
    case 0x6a40be: fn_006a40be(c); return true;
    case 0x6a40d0: fn_006a40d0(c); return true;
    case 0x6a40f8: fn_006a40f8(c); return true;
    case 0x6a4107: fn_006a4107(c); return true;
    case 0x6a41a0: fn_006a41a0(c); return true;
    case 0x6a41b5: fn_006a41b5(c); return true;
    case 0x6a41ca: fn_006a41ca(c); return true;
    case 0x6a41e3: fn_006a41e3(c); return true;
    case 0x6a41fc: fn_006a41fc(c); return true;
    case 0x6a4215: fn_006a4215(c); return true;
    case 0x6a4241: fn_006a4241(c); return true;
    case 0x6a4248: fn_006a4248(c); return true;
    case 0x6a4274: fn_006a4274(c); return true;
    case 0x6a4290: fn_006a4290(c); return true;
    case 0x6a42a9: fn_006a42a9(c); return true;
    case 0x6a42c6: fn_006a42c6(c); return true;
    case 0x6a42df: fn_006a42df(c); return true;
    case 0x6a430b: fn_006a430b(c); return true;
    case 0x6a4312: fn_006a4312(c); return true;
    case 0x6a433b: fn_006a433b(c); return true;
    case 0x6a435c: fn_006a435c(c); return true;
    case 0x6a437a: fn_006a437a(c); return true;
    case 0x6a4386: fn_006a4386(c); return true;
    case 0x6a438e: fn_006a438e(c); return true;
    case 0x6a43a5: fn_006a43a5(c); return true;
    case 0x6a43ae: fn_006a43ae(c); return true;
    case 0x6a43b6: fn_006a43b6(c); return true;
    case 0x6a43bf: fn_006a43bf(c); return true;
    case 0x6a43d0: fn_006a43d0(c); return true;
    case 0x6a43f2: fn_006a43f2(c); return true;
    case 0x6a43fe: fn_006a43fe(c); return true;
    case 0x6a4405: fn_006a4405(c); return true;
    case 0x6a4409: fn_006a4409(c); return true;
    case 0x6a4410: fn_006a4410(c); return true;
    case 0x6a4417: fn_006a4417(c); return true;
    case 0x6a441e: fn_006a441e(c); return true;
    case 0x6a4429: fn_006a4429(c); return true;
    case 0x6a4430: fn_006a4430(c); return true;
    case 0x6a443f: fn_006a443f(c); return true;
    case 0x6a4449: fn_006a4449(c); return true;
    case 0x6a4456: fn_006a4456(c); return true;
    case 0x6a4465: fn_006a4465(c); return true;
    case 0x6a446f: fn_006a446f(c); return true;
    case 0x6a44c1: fn_006a44c1(c); return true;
    case 0x6a44fc: fn_006a44fc(c); return true;
    case 0x6a4538: fn_006a4538(c); return true;
    case 0x6a4571: fn_006a4571(c); return true;
    case 0x6a4578: fn_006a4578(c); return true;
    case 0x6a457d: fn_006a457d(c); return true;
    case 0x6a4581: fn_006a4581(c); return true;
    case 0x6a458c: fn_006a458c(c); return true;
    case 0x6a45a1: fn_006a45a1(c); return true;
    case 0x6a45b1: fn_006a45b1(c); return true;
    case 0x6a45b9: fn_006a45b9(c); return true;
    case 0x6a45c2: fn_006a45c2(c); return true;
    case 0x6a45cd: fn_006a45cd(c); return true;
    case 0x6a45d4: fn_006a45d4(c); return true;
    case 0x6a45f3: fn_006a45f3(c); return true;
    case 0x6a45fc: fn_006a45fc(c); return true;
    case 0x6a4659: fn_006a4659(c); return true;
    case 0x6a46a6: fn_006a46a6(c); return true;
    case 0x6a4704: fn_006a4704(c); return true;
    case 0x6a470f: fn_006a470f(c); return true;
    case 0x6a471b: fn_006a471b(c); return true;
    case 0x6a4722: fn_006a4722(c); return true;
    case 0x6a472a: fn_006a472a(c); return true;
    case 0x6a472e: fn_006a472e(c); return true;
    case 0x6a4730: fn_006a4730(c); return true;
    case 0x6a473d: fn_006a473d(c); return true;
    case 0x6a4754: fn_006a4754(c); return true;
    case 0x6a47c9: fn_006a47c9(c); return true;
    case 0x6a482f: fn_006a482f(c); return true;
    case 0x6a4859: fn_006a4859(c); return true;
    case 0x6a4868: fn_006a4868(c); return true;
    case 0x6a48e2: fn_006a48e2(c); return true;
    case 0x6a4908: fn_006a4908(c); return true;
    case 0x6a492e: fn_006a492e(c); return true;
    case 0x6a4938: fn_006a4938(c); return true;
    case 0x6a493f: fn_006a493f(c); return true;
    case 0x6a4958: fn_006a4958(c); return true;
    case 0x6a496c: fn_006a496c(c); return true;
    case 0x6a4987: fn_006a4987(c); return true;
    case 0x6a49ae: fn_006a49ae(c); return true;
    case 0x6a49d5: fn_006a49d5(c); return true;
    case 0x6a49df: fn_006a49df(c); return true;
    case 0x6a49e6: fn_006a49e6(c); return true;
    case 0x6a49fc: fn_006a49fc(c); return true;
    case 0x6a4a10: fn_006a4a10(c); return true;
    case 0x6a4a21: fn_006a4a21(c); return true;
    case 0x6a4a2f: fn_006a4a2f(c); return true;
    case 0x6a4a57: fn_006a4a57(c); return true;
    case 0x6a4a66: fn_006a4a66(c); return true;
    case 0x6a4be6: fn_006a4be6(c); return true;
    case 0x6a4bf1: fn_006a4bf1(c); return true;
    case 0x6a4c05: fn_006a4c05(c); return true;
    case 0x6a4c23: fn_006a4c23(c); return true;
    case 0x6a4c4d: fn_006a4c4d(c); return true;
    case 0x6a4c77: fn_006a4c77(c); return true;
    case 0x6a4c81: fn_006a4c81(c); return true;
    case 0x6a4c88: fn_006a4c88(c); return true;
    case 0x6a4c8d: fn_006a4c8d(c); return true;
    case 0x6a4d45: fn_006a4d45(c); return true;
    case 0x6a4d59: fn_006a4d59(c); return true;
    case 0x6a4d62: fn_006a4d62(c); return true;
    case 0x6a4d6d: fn_006a4d6d(c); return true;
    case 0x6a4d81: fn_006a4d81(c); return true;
    case 0x6a4d95: fn_006a4d95(c); return true;
    case 0x6a4dae: fn_006a4dae(c); return true;
    case 0x6a4dc9: fn_006a4dc9(c); return true;
    case 0x6a4dd4: fn_006a4dd4(c); return true;
    case 0x6a4df7: fn_006a4df7(c); return true;
    case 0x6a4e01: fn_006a4e01(c); return true;
    case 0x6a4e6f: fn_006a4e6f(c); return true;
    case 0x6a4e89: fn_006a4e89(c); return true;
    case 0x6a4ea3: fn_006a4ea3(c); return true;
    case 0x6a4ebc: fn_006a4ebc(c); return true;
    case 0x6a4ed5: fn_006a4ed5(c); return true;
    case 0x6a4eee: fn_006a4eee(c); return true;
    case 0x6a4f1a: fn_006a4f1a(c); return true;
    case 0x6a4f21: fn_006a4f21(c); return true;
    case 0x6a4f4d: fn_006a4f4d(c); return true;
    case 0x6a4f61: fn_006a4f61(c); return true;
    case 0x6a4f7d: fn_006a4f7d(c); return true;
    case 0x6a4f99: fn_006a4f99(c); return true;
    case 0x6a4fb5: fn_006a4fb5(c); return true;
    case 0x6a4fe1: fn_006a4fe1(c); return true;
    case 0x6a4fe8: fn_006a4fe8(c); return true;
    case 0x6a5011: fn_006a5011(c); return true;
    case 0x6a5034: fn_006a5034(c); return true;
    case 0x6a504e: fn_006a504e(c); return true;
    case 0x6a5053: fn_006a5053(c); return true;
    case 0x6a505b: fn_006a505b(c); return true;
    case 0x6a505e: fn_006a505e(c); return true;
    case 0x6a5072: fn_006a5072(c); return true;
    case 0x6a5077: fn_006a5077(c); return true;
    case 0x6a5083: fn_006a5083(c); return true;
    case 0x6a508c: fn_006a508c(c); return true;
    case 0x6a5095: fn_006a5095(c); return true;
    case 0x6a5116: fn_006a5116(c); return true;
    case 0x6a511f: fn_006a511f(c); return true;
    case 0x6a5126: fn_006a5126(c); return true;
    case 0x6a512d: fn_006a512d(c); return true;
    case 0x6a5135: fn_006a5135(c); return true;
    case 0x6a5139: fn_006a5139(c); return true;
    case 0x6a513b: fn_006a513b(c); return true;
    case 0x6a5152: fn_006a5152(c); return true;
    case 0x6a517c: fn_006a517c(c); return true;
    case 0x6a51da: fn_006a51da(c); return true;
    case 0x6a51dc: fn_006a51dc(c); return true;
    case 0x6a51f0: fn_006a51f0(c); return true;
    case 0x6a51fc: fn_006a51fc(c); return true;
    case 0x6a5207: fn_006a5207(c); return true;
    case 0x6a5210: fn_006a5210(c); return true;
    case 0x6a5217: fn_006a5217(c); return true;
    case 0x6a521f: fn_006a521f(c); return true;
    case 0x6a5225: fn_006a5225(c); return true;
    case 0x6a5232: fn_006a5232(c); return true;
    case 0x6a523a: fn_006a523a(c); return true;
    case 0x6a524c: fn_006a524c(c); return true;
    case 0x6a5257: fn_006a5257(c); return true;
    case 0x6a525b: fn_006a525b(c); return true;
    case 0x6a5268: fn_006a5268(c); return true;
    case 0x6a5273: fn_006a5273(c); return true;
    case 0x6a527a: fn_006a527a(c); return true;
    case 0x6a527e: fn_006a527e(c); return true;
    case 0x6a528b: fn_006a528b(c); return true;
    case 0x6a5296: fn_006a5296(c); return true;
    case 0x6a52a3: fn_006a52a3(c); return true;
    case 0x6a52ae: fn_006a52ae(c); return true;
    case 0x6a52b9: fn_006a52b9(c); return true;
    case 0x6a52ca: fn_006a52ca(c); return true;
    case 0x6a52ef: fn_006a52ef(c); return true;
    case 0x6a52f6: fn_006a52f6(c); return true;
    case 0x6a52fd: fn_006a52fd(c); return true;
    case 0x6a5305: fn_006a5305(c); return true;
    case 0x6a5309: fn_006a5309(c); return true;
    case 0x6a530b: fn_006a530b(c); return true;
    case 0x6a5317: fn_006a5317(c); return true;
    case 0x6a5320: fn_006a5320(c); return true;
    case 0x6a5329: fn_006a5329(c); return true;
    case 0x6a5332: fn_006a5332(c); return true;
    case 0x6a5342: fn_006a5342(c); return true;
    case 0x6a534f: fn_006a534f(c); return true;
    case 0x6a5362: fn_006a5362(c); return true;
    case 0x6a5370: fn_006a5370(c); return true;
    case 0x6a5382: fn_006a5382(c); return true;
    case 0x6a538b: fn_006a538b(c); return true;
    case 0x6a5391: fn_006a5391(c); return true;
    case 0x6a5398: fn_006a5398(c); return true;
    case 0x6a539d: fn_006a539d(c); return true;
    case 0x6a53a1: fn_006a53a1(c); return true;
    case 0x6a53ac: fn_006a53ac(c); return true;
    case 0x6a53b9: fn_006a53b9(c); return true;
    case 0x6a53ca: fn_006a53ca(c); return true;
    case 0x6a53d1: fn_006a53d1(c); return true;
    case 0x6a53d3: fn_006a53d3(c); return true;
    case 0x6a53e0: fn_006a53e0(c); return true;
    case 0x6a53ec: fn_006a53ec(c); return true;
    case 0x6a53f2: fn_006a53f2(c); return true;
    case 0x6a53f9: fn_006a53f9(c); return true;
    case 0x6a5400: fn_006a5400(c); return true;
    case 0x6a540c: fn_006a540c(c); return true;
    case 0x6a540e: fn_006a540e(c); return true;
    case 0x6a5410: fn_006a5410(c); return true;
    case 0x6a5424: fn_006a5424(c); return true;
    case 0x6a5428: fn_006a5428(c); return true;
    case 0x6a5431: fn_006a5431(c); return true;
    case 0x6a5438: fn_006a5438(c); return true;
    case 0x6a543c: fn_006a543c(c); return true;
    case 0x6a5440: fn_006a5440(c); return true;
    case 0x6a5447: fn_006a5447(c); return true;
    case 0x6a544e: fn_006a544e(c); return true;
    case 0x6a5462: fn_006a5462(c); return true;
    case 0x6a5466: fn_006a5466(c); return true;
    case 0x6a546c: fn_006a546c(c); return true;
    case 0x6a5472: fn_006a5472(c); return true;
    case 0x6a5479: fn_006a5479(c); return true;
    case 0x6a547d: fn_006a547d(c); return true;
    case 0x6a548a: fn_006a548a(c); return true;
    case 0x6a5497: fn_006a5497(c); return true;
    case 0x6a549e: fn_006a549e(c); return true;
    case 0x6a54a3: fn_006a54a3(c); return true;
    case 0x6a54af: fn_006a54af(c); return true;
    case 0x6a54b8: fn_006a54b8(c); return true;
    case 0x6a54c9: fn_006a54c9(c); return true;
    case 0x6a54cf: fn_006a54cf(c); return true;
    case 0x6a5830: fn_006a5830(c); return true;
    case 0x6a5839: fn_006a5839(c); return true;
    case 0x6a5840: fn_006a5840(c); return true;
    case 0x6a5856: fn_006a5856(c); return true;
    case 0x6a585d: fn_006a585d(c); return true;
    case 0x6a5864: fn_006a5864(c); return true;
    case 0x6a586c: fn_006a586c(c); return true;
    case 0x6a586f: fn_006a586f(c); return true;
    case 0x6a7910: fn_006a7910(c); return true;
    case 0x6a7934: fn_006a7934(c); return true;
    default: return false;
    }
}
