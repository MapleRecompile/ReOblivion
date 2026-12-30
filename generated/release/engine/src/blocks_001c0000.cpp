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
__attribute__((noinline)) void fn_005c0000(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 005c0000 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[7];  /* 005c0003 MOV ECX,EDI */
    {   /* 005c0005 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c000au);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x5c0005u; recomp_jump(c, 0x5c000au); return;
}
__attribute__((noinline)) void fn_005c000a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005c000a MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005c000e FILD dword ptr [ESP + 0x24] */
    {   /* 005c0012 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0013 MOV ECX,ESI */
    {   /* 005c0015 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0018 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c001d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0022u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c001du; recomp_jump(c, 0x5c0022u); return;
}
__attribute__((noinline)) void fn_005c0022(X86 *RECOMP_CTX c) {
    {   /* 005c0022 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0024u; recomp_jump(c, 0x5c005du); return; }  /* 005c0024 JE 0x5c005d */
    c->eip = 0x5c0024u; recomp_jump(c, 0x5c0026u); return;
}
__attribute__((noinline)) void fn_005c0026(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 005c0026 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x4u))) & 0xffu);  /* 005c0029 MOV CL,byte ptr [EAX + 0x4] */
    {   /* 005c002c CMP CL,0x15 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c002fu; recomp_jump(c, 0x5c005du); return; }  /* 005c002f JE 0x5c005d */
    c->eip = 0x5c002fu; recomp_jump(c, 0x5c0031u); return;
}
__attribute__((noinline)) void fn_005c0031(X86 *RECOMP_CTX c) {
    {   /* 005c0031 CMP CL,0x16 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0034u; recomp_jump(c, 0x5c005du); return; }  /* 005c0034 JE 0x5c005d */
    c->eip = 0x5c0034u; recomp_jump(c, 0x5c0036u); return;
}
__attribute__((noinline)) void fn_005c0036(X86 *RECOMP_CTX c) {
    {   /* 005c0036 CMP CL,0x14 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0039u; recomp_jump(c, 0x5c005du); return; }  /* 005c0039 JE 0x5c005d */
    c->eip = 0x5c0039u; recomp_jump(c, 0x5c003bu); return;
}
__attribute__((noinline)) void fn_005c003b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 005c003b MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 005c003e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0040u; recomp_jump(c, 0x5c005du); return; }  /* 005c0040 JE 0x5c005d */
    c->eip = 0x5c0040u; recomp_jump(c, 0x5c0042u); return;
}
__attribute__((noinline)) void fn_005c0042(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c0042 MOV ECX,EDI */
    {   /* 005c0044 CALL 0x47d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0049u);
        recomp_call(c, 0x47d9f0u);
    }
    c->eip = 0x5c0044u; recomp_jump(c, 0x5c0049u); return;
}
__attribute__((noinline)) void fn_005c0049(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 005c0049 MOVZX EAX,BP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005c004c MOV dword ptr [ESP + 0x24],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005c0050 FILD dword ptr [ESP + 0x24] */
    {   /* 005c0054 FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c0056 FNSTSW AX */
    {   /* 005c0058 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5c005bu; recomp_jump(c, 0x5c0073u); return; }  /* 005c005b JP 0x5c0073 */
    c->eip = 0x5c005bu; recomp_jump(c, 0x5c005du); return;
}
__attribute__((noinline)) void fn_005c005d(X86 *RECOMP_CTX c) {
    {   /* 005c005d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c005fu; recomp_jump(c, 0x5c0071u); return; }  /* 005c005f JE 0x5c0071 */
    c->eip = 0x5c005fu; recomp_jump(c, 0x5c0061u); return;
}
__attribute__((noinline)) void fn_005c0061(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c0061 MOV ECX,EDI */
    {   /* 005c0063 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0068u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5c0063u; recomp_jump(c, 0x5c0068u); return;
}
__attribute__((noinline)) void fn_005c0068(X86 *RECOMP_CTX c) {
    {   /* 005c0068 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0069 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c006eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c0069u; recomp_jump(c, 0x5c006eu); return;
}
__attribute__((noinline)) void fn_005c006e(X86 *RECOMP_CTX c) {
    {   /* 005c006e ADD ESP,0x4 */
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
    c->eip = 0x5c006eu; recomp_jump(c, 0x5c0071u); return;
}
__attribute__((noinline)) void fn_005c0071(X86 *RECOMP_CTX c) {
    {   /* 005c0071 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c0071u; recomp_jump(c, 0x5c0073u); return;
}
__attribute__((noinline)) void fn_005c0073(X86 *RECOMP_CTX c) {
    {   /* 005c0073 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 005c0075 MOV ESI,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 005c0079 MOV dword ptr [ESP + 0x28],0x0 */
    if (c->eflags_zf) { c->eip = 0x5c0081u; recomp_jump(c, 0x5c008eu); return; }  /* 005c0081 JE 0x5c008e */
    c->eip = 0x5c0081u; recomp_jump(c, 0x5c0083u); return;
}
__attribute__((noinline)) void fn_005c0083(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c0083 MOV ECX,EDI */
    {   /* 005c0085 CALL 0x47d3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c008au);
        recomp_call(c, 0x47d3a0u);
    }
    c->eip = 0x5c0085u; recomp_jump(c, 0x5c008au); return;
}
__attribute__((noinline)) void fn_005c008a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 005c008a MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x5c008au; recomp_jump(c, 0x5c008eu); return;
}
__attribute__((noinline)) void fn_005c008e(X86 *RECOMP_CTX c) {
    {   /* 005c008e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0090u; recomp_jump(c, 0x5c00e0u); return; }  /* 005c0090 JE 0x5c00e0 */
    c->eip = 0x5c0090u; recomp_jump(c, 0x5c0092u); return;
}
__attribute__((noinline)) void fn_005c0092(X86 *RECOMP_CTX c) {
    {   /* 005c0092 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0094u; recomp_jump(c, 0x5c0182u); return; }  /* 005c0094 JE 0x5c0182 */
    c->eip = 0x5c0094u; recomp_jump(c, 0x5c009au); return;
}
__attribute__((noinline)) void fn_005c009a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x8u);  /* 005c009a LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 005c009d MOV EAX,dword ptr [EAX] */
    c->r[3] = rd32(c->r[0]);  /* 005c009f MOV EBX,dword ptr [EAX] */
    c->r[5] = c->r[6];  /* 005c00a1 MOV EBP,ESI */
    c->r[6] = rd32(c->r[6]);  /* 005c00a3 MOV ESI,dword ptr [ESI] */
    c->r[1] = c->r[3];  /* 005c00a5 MOV ECX,EBX */
    {   /* 005c00a7 CALL 0x47d3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c00acu);
        recomp_call(c, 0x47d3a0u);
    }
    c->eip = 0x5c00a7u; recomp_jump(c, 0x5c00acu); return;
}
__attribute__((noinline)) void fn_005c00ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005c00ac MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 005c00b0 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5c00b2u; recomp_jump(c, 0x5c0129u); return; }  /* 005c00b2 JL 0x5c0129 */
    c->eip = 0x5c00b2u; recomp_jump(c, 0x5c00b4u); return;
}
__attribute__((noinline)) void fn_005c00b4(X86 *RECOMP_CTX c) {
    {   /* 005c00b4 CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x5c00b6u; recomp_jump(c, 0x5c00dcu); return; }  /* 005c00b6 JNE 0x5c00dc */
    c->eip = 0x5c00b6u; recomp_jump(c, 0x5c00b8u); return;
}
__attribute__((noinline)) void fn_005c00b8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c00b8 MOV ECX,EDI */
    {   /* 005c00ba CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c00bfu);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x5c00bau; recomp_jump(c, 0x5c00bfu); return;
}
__attribute__((noinline)) void fn_005c00bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005c00bf MOV ECX,EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 005c00c1 MOV dword ptr [ESP + 0x24],EAX */
    {   /* 005c00c5 CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c00cau);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x5c00c5u; recomp_jump(c, 0x5c00cau); return;
}
__attribute__((noinline)) void fn_005c00ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005c00ca MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 005c00ce PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c00cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c00d0 CALL 0x961aad */
        c->r[4] -= 4; wr32(c->r[4], 0x5c00d5u);
        recomp_call(c, 0x961aadu);
    }
    c->eip = 0x5c00d0u; recomp_jump(c, 0x5c00d5u); return;
}
__attribute__((noinline)) void fn_005c00d5(X86 *RECOMP_CTX c) {
    {   /* 005c00d5 ADD ESP,0x8 */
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
    {   /* 005c00d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5c00dau; recomp_jump(c, 0x5c0129u); return; }  /* 005c00da JLE 0x5c0129 */
    c->eip = 0x5c00dau; recomp_jump(c, 0x5c00dcu); return;
}
__attribute__((noinline)) void fn_005c00dc(X86 *RECOMP_CTX c) {
    {   /* 005c00dc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c00deu; recomp_jump(c, 0x5c0092u); return; }  /* 005c00de JNE 0x5c0092 */
    c->eip = 0x5c00deu; recomp_jump(c, 0x5c00e0u); return;
}
__attribute__((noinline)) void fn_005c00e0(X86 *RECOMP_CTX c) {
    {   /* 005c00e0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c00e2u; recomp_jump(c, 0x5c0182u); return; }  /* 005c00e2 JE 0x5c0182 */
    c->eip = 0x5c00e2u; recomp_jump(c, 0x5c00e8u); return;
}
__attribute__((noinline)) void fn_005c00e8(X86 *RECOMP_CTX c) {
    {   /* 005c00e8 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c00ea CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c00efu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5c00eau; recomp_jump(c, 0x5c00efu); return;
}
__attribute__((noinline)) void fn_005c00ef(X86 *RECOMP_CTX c) {
    {   /* 005c00ef ADD ESP,0x4 */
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
    {   /* 005c00f2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c00f4u; recomp_jump(c, 0x5c014du); return; }  /* 005c00f4 JE 0x5c014d */
    c->eip = 0x5c00f4u; recomp_jump(c, 0x5c00f6u); return;
}
__attribute__((noinline)) void fn_005c00f6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005c00f6 MOV EDX,dword ptr [ESP + 0x10] */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 005c00fa MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 005c00fc MOV dword ptr [EAX + 0x4],EDX */
    c->r[6] = c->r[0];  /* 005c00ff MOV ESI,EAX */
    c->eip = 0x5c0101u; recomp_jump(c, 0x5c014fu); return;  /* 005c0101 JMP 0x5c014f */
}
__attribute__((noinline)) void fn_005c0103(X86 *RECOMP_CTX c) {
    {   /* 005c0103 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c0103u; recomp_jump(c, 0x5c0105u); return;
}
__attribute__((noinline)) void fn_005c0105(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005c0105 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = (c->r[4] + 0x14u);  /* 005c0109 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 005c010d CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5c0110u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c010du; recomp_jump(c, 0x5c0110u); return;
}
__attribute__((noinline)) void fn_005c0110(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 005c0110 MOV dword ptr [EAX + 0x8],ESI */
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 005c0113 MOV dword ptr [EAX],EBP */
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 005c0115 MOV ECX,dword ptr [EBP + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 005c0118 MOV dword ptr [EAX + 0x4],ECX */
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 005c011b MOV ECX,dword ptr [EBP + 0x4] */
    {   /* 005c011e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0120u; recomp_jump(c, 0x5c0144u); return; }  /* 005c0120 JE 0x5c0144 */
    c->eip = 0x5c0120u; recomp_jump(c, 0x5c0122u); return;
}
__attribute__((noinline)) void fn_005c0122(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 005c0122 MOV dword ptr [ECX],EAX */
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 005c0124 MOV dword ptr [EBP + 0x4],EAX */
    c->eip = 0x5c0127u; recomp_jump(c, 0x5c017eu); return;  /* 005c0127 JMP 0x5c017e */
}
__attribute__((noinline)) void fn_005c0129(X86 *RECOMP_CTX c) {
    {   /* 005c0129 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c012b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0130u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5c012bu; recomp_jump(c, 0x5c0130u); return;
}
__attribute__((noinline)) void fn_005c0130(X86 *RECOMP_CTX c) {
    {   /* 005c0130 ADD ESP,0x4 */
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
    {   /* 005c0133 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0135u; recomp_jump(c, 0x5c0103u); return; }  /* 005c0135 JE 0x5c0103 */
    c->eip = 0x5c0135u; recomp_jump(c, 0x5c0137u); return;
}
__attribute__((noinline)) void fn_005c0137(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005c0137 MOV EDX,dword ptr [ESP + 0x10] */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 005c013b MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 005c013d MOV dword ptr [EAX + 0x4],EDX */
    c->r[6] = c->r[0];  /* 005c0140 MOV ESI,EAX */
    c->eip = 0x5c0142u; recomp_jump(c, 0x5c0105u); return;  /* 005c0142 JMP 0x5c0105 */
}
__attribute__((noinline)) void fn_005c0144(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005c0144 MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 005c0148 MOV dword ptr [EBP + 0x4],EAX */
    c->eip = 0x5c014bu; recomp_jump(c, 0x5c017eu); return;  /* 005c014b JMP 0x5c017e */
}
__attribute__((noinline)) void fn_005c014d(X86 *RECOMP_CTX c) {
    {   /* 005c014d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c014du; recomp_jump(c, 0x5c014fu); return;
}
__attribute__((noinline)) void fn_005c014f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005c014f MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = (c->r[4] + 0x14u);  /* 005c0153 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 005c0157 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5c015au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c0157u; recomp_jump(c, 0x5c015au); return;
}
__attribute__((noinline)) void fn_005c015a(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 005c015a MOV dword ptr [EAX + 0x8],ESI */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 005c015d MOV dword ptr [EAX],0x0 */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005c0163 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 005c0167 MOV dword ptr [EAX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005c016a MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 005c016e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0170u; recomp_jump(c, 0x5c0176u); return; }  /* 005c0170 JE 0x5c0176 */
    c->eip = 0x5c0170u; recomp_jump(c, 0x5c0172u); return;
}
__attribute__((noinline)) void fn_005c0172(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 005c0172 MOV dword ptr [ECX],EAX */
    c->eip = 0x5c0174u; recomp_jump(c, 0x5c017au); return;  /* 005c0174 JMP 0x5c017a */
}
__attribute__((noinline)) void fn_005c0176(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005c0176 MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x5c0176u; recomp_jump(c, 0x5c017au); return;
}
__attribute__((noinline)) void fn_005c017a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005c017a MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x5c017au; recomp_jump(c, 0x5c017eu); return;
}
__attribute__((noinline)) void fn_005c017e(X86 *RECOMP_CTX c) {
    {   /* 005c017e INC dword ptr [ESP + 0x20] */
        uint32_t ad_ = (c->r[4] + 0x20u);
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
    c->eip = 0x5c017eu; recomp_jump(c, 0x5c0182u); return;
}
__attribute__((noinline)) void fn_005c0182(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005c0182 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005c0186 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 005c018a INC EAX */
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
    {   /* 005c018b CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005c018d MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5c0191u; recomp_jump(c, 0x5bff90u); return; }  /* 005c0191 JL 0x5bff90 */
    c->eip = 0x5c0191u; recomp_jump(c, 0x5c0197u); return;
}
__attribute__((noinline)) void fn_005c0197(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x168u))) & 0xffu);  /* 005c0197 MOV AL,byte ptr [ESP + 0x168] */
    {   /* 005c019e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c01a0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c01a2u; recomp_jump(c, 0x5c01bdu); return; }  /* 005c01a2 JE 0x5c01bd */
    c->eip = 0x5c01a2u; recomp_jump(c, 0x5c01a4u); return;
}
__attribute__((noinline)) void fn_005c01a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 005c01a4 MOV EAX,dword ptr [ESP + 0x38] */
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 005c01a8 MOV ECX,dword ptr [EAX + 0x28] */
    {   /* 005c01ab PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c01b0 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x3cu), (uint32_t)(c->r[3]));  /* 005c01b5 MOV dword ptr [EAX + 0x3c],EBX */
    {   /* 005c01b8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c01bdu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c01b8u; recomp_jump(c, 0x5c01bdu); return;
}
__attribute__((noinline)) void fn_005c01bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 005c01bd MOV EDX,dword ptr [ESP + 0x48] */
    c->r[6] = rd32((c->r[2] + 0x34u));  /* 005c01c1 MOV ESI,dword ptr [EDX + 0x34] */
    {   /* 005c01c4 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5c01c6u; recomp_jump(c, 0x5c01e4u); return; }  /* 005c01c6 JE 0x5c01e4 */
    c->eip = 0x5c01c6u; recomp_jump(c, 0x5c01c8u); return;
}
__attribute__((noinline)) void fn_005c01c8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x8u);  /* 005c01c8 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 005c01cb MOV EAX,dword ptr [EAX] */
    c->r[6] = rd32(c->r[6]);  /* 005c01cd MOV ESI,dword ptr [ESI] */
    {   /* 005c01cf PUSH 0xc2c60000 */
        uint32_t v_ = 0xc2c60000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c01d4 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005c01d9 MOV ECX,EAX */
    {   /* 005c01db CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c01e0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c01dbu; recomp_jump(c, 0x5c01e0u); return;
}
__attribute__((noinline)) void fn_005c01e0(X86 *RECOMP_CTX c) {
    {   /* 005c01e0 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5c01e2u; recomp_jump(c, 0x5c01c8u); return; }  /* 005c01e2 JNE 0x5c01c8 */
    c->eip = 0x5c01e2u; recomp_jump(c, 0x5c01e4u); return;
}
__attribute__((noinline)) void fn_005c01e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005c01e4 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005c01e8 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 005c01ea MOV dword ptr [ESP + 0x10],EBX */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[3]));  /* 005c01ee MOV dword ptr [ESP + 0x4c],EBX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 005c01f2 MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x5c01f6u; recomp_jump(c, 0x5c04f1u); return; }  /* 005c01f6 JE 0x5c04f1 */
    c->eip = 0x5c01f6u; recomp_jump(c, 0x5c01fcu); return;
}
__attribute__((noinline)) void fn_005c01fc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 005c01fc LEA ESP,dword ptr [ESP] */
    c->eip = 0x5c01fcu; recomp_jump(c, 0x5c0200u); return;
}
__attribute__((noinline)) void fn_005c0200(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 005c0200 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[0] = (c->r[1] + 0x8u);  /* 005c0204 LEA EAX,dword ptr [ECX + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 005c0207 MOV EAX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 005c0209 MOV ECX,dword ptr [ECX + 0x4] */
    c->r[7] = rd32(c->r[0]);  /* 005c020c MOV EDI,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 005c020e MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 005c0211 MOV dword ptr [ESP + 0x28],ECX */
    c->r[1] = c->r[7];  /* 005c0215 MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 005c0217 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 005c021b MOV dword ptr [ESP + 0x24],EDX */
    {   /* 005c021f CALL 0x47d3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0224u);
        recomp_call(c, 0x47d3a0u);
    }
    c->eip = 0x5c021fu; recomp_jump(c, 0x5c0224u); return;
}
__attribute__((noinline)) void fn_005c0224(X86 *RECOMP_CTX c) {
    {   /* 005c0224 CMP EAX,dword ptr [ESP + 0x4c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x4cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0228u; recomp_jump(c, 0x5c022eu); return; }  /* 005c0228 JE 0x5c022e */
    c->eip = 0x5c0228u; recomp_jump(c, 0x5c022au); return;
}
__attribute__((noinline)) void fn_005c022a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 005c022a MOV dword ptr [ESP + 0x4c],EAX */
    c->eip = 0x5c022au; recomp_jump(c, 0x5c022eu); return;
}
__attribute__((noinline)) void fn_005c022e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005c022e MOV EAX,dword ptr [0xad51d4] */
    {   /* 005c0233 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0234 MOV ECX,EDI */
    {   /* 005c0236 CALL 0x47e250 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c023bu);
        recomp_call(c, 0x47e250u);
    }
    c->eip = 0x5c0236u; recomp_jump(c, 0x5c023bu); return;
}
__attribute__((noinline)) void fn_005c023b(X86 *RECOMP_CTX c) {
    {   /* 005c023b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c023c PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x58u);  /* 005c0241 LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 005c0245 PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c024a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c024b CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0250u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5c024bu; recomp_jump(c, 0x5c0250u); return;
}
__attribute__((noinline)) void fn_005c0250(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x58u));  /* 005c0250 MOV EDX,dword ptr [ESP + 0x58] */
    c->r[5] = rd32((c->r[2] + 0x34u));  /* 005c0254 MOV EBP,dword ptr [EDX + 0x34] */
    {   /* 005c0257 ADD ESP,0x10 */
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
    {   /* 005c025a CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5c025cu; recomp_jump(c, 0x5c02d4u); return; }  /* 005c025c JE 0x5c02d4 */
    c->eip = 0x5c025cu; recomp_jump(c, 0x5c025eu); return;
}
__attribute__((noinline)) void fn_005c025e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 005c025e MOV EDI,EDI */
    c->eip = 0x5c025eu; recomp_jump(c, 0x5c0260u); return;
}
__attribute__((noinline)) void fn_005c0260(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 005c0260 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[0] = (c->r[5] + 0x8u);  /* 005c0263 LEA EAX,dword ptr [EBP + 0x8] */
    c->r[5] = rd32(c->r[5]);  /* 005c0266 MOV EBP,dword ptr [EBP] */
    {   /* 005c0269 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c026e MOV ECX,ESI */
    {   /* 005c0270 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0275u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5c0270u; recomp_jump(c, 0x5c0275u); return;
}
__attribute__((noinline)) void fn_005c0275(X86 *RECOMP_CTX c) {
    {   /* 005c0275 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0277u; recomp_jump(c, 0x5c02d0u); return; }  /* 005c0277 JE 0x5c02d0 */
    c->eip = 0x5c0277u; recomp_jump(c, 0x5c0279u); return;
}
__attribute__((noinline)) void fn_005c0279(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 005c0279 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32(c->r[0]);  /* 005c027d MOV ECX,dword ptr [EAX] */
    {   /* 005c027f CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0284u);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x5c027fu; recomp_jump(c, 0x5c0284u); return;
}
__attribute__((noinline)) void fn_005c0284(X86 *RECOMP_CTX c) {
    {   /* 005c0284 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0286u; recomp_jump(c, 0x5c02d0u); return; }  /* 005c0286 JE 0x5c02d0 */
    c->eip = 0x5c0286u; recomp_jump(c, 0x5c0288u); return;
}
__attribute__((noinline)) void fn_005c0288(X86 *RECOMP_CTX c) {
    {   /* 005c0288 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c028d MOV ECX,ESI */
    {   /* 005c028f CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0294u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c028fu; recomp_jump(c, 0x5c0294u); return;
}
__attribute__((noinline)) void fn_005c0294(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa256f0u));  /* 005c0294 FLD float ptr [0xa256f0] */
    {   /* 005c029a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c029c FNSTSW AX */
    {   /* 005c029e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5c02a1u; recomp_jump(c, 0x5c02d0u); return; }  /* 005c02a1 JP 0x5c02d0 */
    c->eip = 0x5c02a1u; recomp_jump(c, 0x5c02a3u); return;
}
__attribute__((noinline)) void fn_005c02a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 005c02a3 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32(c->r[1]);  /* 005c02a7 MOV ECX,dword ptr [ECX] */
    {   /* 005c02a9 CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c02aeu);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x5c02a9u; recomp_jump(c, 0x5c02aeu); return;
}
__attribute__((noinline)) void fn_005c02ae(X86 *RECOMP_CTX c) {
    {   /* 005c02ae PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c02b3 MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 005c02b5 MOV dword ptr [ESP + 0x48],EAX */
    {   /* 005c02b9 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c02beu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5c02b9u; recomp_jump(c, 0x5c02beu); return;
}
__attribute__((noinline)) void fn_005c02be(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 005c02be MOV EDX,dword ptr [ESP + 0x44] */
    {   /* 005c02c2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c02c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c02c4 CALL 0x963037 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c02c9u);
        recomp_call(c, 0x963037u);
    }
    c->eip = 0x5c02c4u; recomp_jump(c, 0x5c02c9u); return;
}
__attribute__((noinline)) void fn_005c02c9(X86 *RECOMP_CTX c) {
    {   /* 005c02c9 ADD ESP,0x8 */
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
    {   /* 005c02cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c02ceu; recomp_jump(c, 0x5c02fdu); return; }  /* 005c02ce JE 0x5c02fd */
    c->eip = 0x5c02ceu; recomp_jump(c, 0x5c02d0u); return;
}
__attribute__((noinline)) void fn_005c02d0(X86 *RECOMP_CTX c) {
    {   /* 005c02d0 CMP EBP,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5c02d2u; recomp_jump(c, 0x5c0260u); return; }  /* 005c02d2 JNE 0x5c0260 */
    c->eip = 0x5c02d2u; recomp_jump(c, 0x5c02d4u); return;
}
__attribute__((noinline)) void fn_005c02d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 005c02d4 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 005c02d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c02d8 PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c02dd PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c02e2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c02e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c02e4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c02e9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c02e4u; recomp_jump(c, 0x5c02e9u); return;
}
__attribute__((noinline)) void fn_005c02e9(X86 *RECOMP_CTX c) {
    {   /* 005c02e9 ADD ESP,0x14 */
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
    {   /* 005c02ec CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5c02eeu; recomp_jump(c, 0x5c043cu); return; }  /* 005c02ee JE 0x5c043c */
    c->eip = 0x5c02eeu; recomp_jump(c, 0x5c02f4u); return;
}
__attribute__((noinline)) void fn_005c02f4(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 005c02f4 MOVZX EBP,word ptr [EAX + 0x8] */
    c->eip = 0x5c02f8u; recomp_jump(c, 0x5c0441u); return;  /* 005c02f8 JMP 0x5c0441 */
}
__attribute__((noinline)) void fn_005c02fd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 005c02fd MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 005c0300 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0301 PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0306 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c030b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c030c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c030d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0312u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c030du; recomp_jump(c, 0x5c0312u); return;
}
__attribute__((noinline)) void fn_005c0312(X86 *RECOMP_CTX c) {
    {   /* 005c0312 ADD ESP,0x14 */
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
    {   /* 005c0315 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5c0317u; recomp_jump(c, 0x5c031fu); return; }  /* 005c0317 JE 0x5c031f */
    c->eip = 0x5c0317u; recomp_jump(c, 0x5c0319u); return;
}
__attribute__((noinline)) void fn_005c0319(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 005c0319 MOVZX EBP,word ptr [EAX + 0x8] */
    c->eip = 0x5c031du; recomp_jump(c, 0x5c0324u); return;  /* 005c031d JMP 0x5c0324 */
}
__attribute__((noinline)) void fn_005c031f(X86 *RECOMP_CTX c) {
    c->r[5] = 0x7fffffffu;  /* 005c031f MOV EBP,0x7fffffff */
    c->eip = 0x5c031fu; recomp_jump(c, 0x5c0324u); return;
}
__attribute__((noinline)) void fn_005c0324(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c0324 MOV ECX,EDI */
    {   /* 005c0326 CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c032bu);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x5c0326u; recomp_jump(c, 0x5c032bu); return;
}
__attribute__((noinline)) void fn_005c032b(X86 *RECOMP_CTX c) {
    {   /* 005c032b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c032c PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0331 MOV ECX,ESI */
    {   /* 005c0333 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0338u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5c0333u; recomp_jump(c, 0x5c0338u); return;
}
__attribute__((noinline)) void fn_005c0338(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x50u);  /* 005c0338 LEA EAX,dword ptr [ESP + 0x50] */
    {   /* 005c033c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c033d PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0342 MOV ECX,ESI */
    {   /* 005c0344 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0349u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5c0344u; recomp_jump(c, 0x5c0349u); return;
}
__attribute__((noinline)) void fn_005c0349(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005c0349 FILD dword ptr [ESP + 0x24] */
    {   /* 005c034d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c034e MOV ECX,ESI */
    {   /* 005c0350 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0353 PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0358 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c035du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c0358u; recomp_jump(c, 0x5c035du); return;
}
__attribute__((noinline)) void fn_005c035d(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005c035d FILD dword ptr [ESP + 0x10] */
    {   /* 005c0361 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0362 MOV ECX,ESI */
    {   /* 005c0364 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0367 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c036c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0371u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c036cu; recomp_jump(c, 0x5c0371u); return;
}
__attribute__((noinline)) void fn_005c0371(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 005c0371 MOV dword ptr [ESP + 0x30],EBX */
    wr16((c->r[4] + 0x34u), (uint16_t)((uint16_t)c->r[3]));  /* 005c0375 MOV word ptr [ESP + 0x34],BX */
    wr16((c->r[4] + 0x36u), (uint16_t)((uint16_t)c->r[3]));  /* 005c037a MOV word ptr [ESP + 0x36],BX */
    {   /* 005c037f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0380 MOV ECX,EDI */
    wr8((c->r[4] + 0x164u), (uint8_t)(0x1u));  /* 005c0382 MOV byte ptr [ESP + 0x164],0x1 */
    {   /* 005c038a CALL 0x47d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c038fu);
        recomp_call(c, 0x47d9f0u);
    }
    c->eip = 0x5c038au; recomp_jump(c, 0x5c038fu); return;
}
__attribute__((noinline)) void fn_005c038f(X86 *RECOMP_CTX c) {
    {   /* 005c038f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0394u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c038fu; recomp_jump(c, 0x5c0394u); return;
}
__attribute__((noinline)) void fn_005c0394(X86 *RECOMP_CTX c) {
    {   /* 005c0394 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 005c0395 LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 005c0399 PUSH 0xa29c80 */
        uint32_t v_ = 0xa29c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c039e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c039f CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c03a4u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5c039fu; recomp_jump(c, 0x5c03a4u); return;
}
__attribute__((noinline)) void fn_005c03a4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x40u));  /* 005c03a4 MOV EBP,dword ptr [ESP + 0x40] */
    {   /* 005c03a8 ADD ESP,0x10 */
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
    {   /* 005c03ab PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c03ac PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c03b1 MOV ECX,ESI */
    {   /* 005c03b3 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c03b8u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5c03b3u; recomp_jump(c, 0x5c03b8u); return;
}
__attribute__((noinline)) void fn_005c03b8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 005c03b8 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[1] = (c->r[0] + 0x30u);  /* 005c03bb LEA ECX,dword ptr [EAX + 0x30] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 005c03be MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 005c03c1 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5c03c3u; recomp_jump(c, 0x5c03d5u); return; }  /* 005c03c3 JE 0x5c03d5 */
    c->eip = 0x5c03c3u; recomp_jump(c, 0x5c03c5u); return;
}
__attribute__((noinline)) void fn_005c03c5(X86 *RECOMP_CTX c) {
    {   /* 005c03c5 CMP ESI,dword ptr [EAX + 0x8] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[0] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[0] + 0x8u);  /* 005c03c8 LEA EDX,dword ptr [EAX + 0x8] */
    c->r[7] = c->r[0];  /* 005c03cb MOV EDI,EAX */
    c->r[0] = rd32(c->r[0]);  /* 005c03cd MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x5c03cfu; recomp_jump(c, 0x5c03d7u); return; }  /* 005c03cf JE 0x5c03d7 */
    c->eip = 0x5c03cfu; recomp_jump(c, 0x5c03d1u); return;
}
__attribute__((noinline)) void fn_005c03d1(X86 *RECOMP_CTX c) {
    {   /* 005c03d1 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5c03d3u; recomp_jump(c, 0x5c03c5u); return; }  /* 005c03d3 JNE 0x5c03c5 */
    c->eip = 0x5c03d3u; recomp_jump(c, 0x5c03d5u); return;
}
__attribute__((noinline)) void fn_005c03d5(X86 *RECOMP_CTX c) {
    {   /* 005c03d5 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c03d5u; recomp_jump(c, 0x5c03d7u); return;
}
__attribute__((noinline)) void fn_005c03d7(X86 *RECOMP_CTX c) {
    {   /* 005c03d7 CMP EDI,EBX */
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 005c03d9 MOV dword ptr [ESP + 0x44],EDI */
    if (c->eflags_zf) { c->eip = 0x5c03ddu; recomp_jump(c, 0x5c03e9u); return; }  /* 005c03dd JE 0x5c03e9 */
    c->eip = 0x5c03ddu; recomp_jump(c, 0x5c03dfu); return;
}
__attribute__((noinline)) void fn_005c03df(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x44u);  /* 005c03df LEA EDX,dword ptr [ESP + 0x44] */
    {   /* 005c03e3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c03e4 CALL 0x6d28b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c03e9u);
        recomp_call(c, 0x6d28b0u);
    }
    c->eip = 0x5c03e4u; recomp_jump(c, 0x5c03e9u); return;
}
__attribute__((noinline)) void fn_005c03e9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x10u));  /* 005c03e9 MOV EDI,dword ptr [ESI + 0x10] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 005c03ec MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 005c03ef ADD EDI,0x30 */
        uint32_t a_ = c->r[7], b_ = 0x30u;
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
    c->r[1] = c->r[7];  /* 005c03f2 MOV ECX,EDI */
    {   /* 005c03f4 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x5c03f7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c03f4u; recomp_jump(c, 0x5c03f7u); return;
}
__attribute__((noinline)) void fn_005c03f7(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 005c03f7 MOV dword ptr [EAX + 0x8],ESI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 005c03fa MOV dword ptr [EAX + 0x4],EBX */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 005c03fd MOV ECX,dword ptr [EDI + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 005c0400 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 005c0402 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 005c0405 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5c0407u; recomp_jump(c, 0x5c040eu); return; }  /* 005c0407 JE 0x5c040e */
    c->eip = 0x5c0407u; recomp_jump(c, 0x5c0409u); return;
}
__attribute__((noinline)) void fn_005c0409(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 005c0409 MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x5c040cu; recomp_jump(c, 0x5c0411u); return;  /* 005c040c JMP 0x5c0411 */
}
__attribute__((noinline)) void fn_005c040e(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[0]));  /* 005c040e MOV dword ptr [EDI + 0x8],EAX */
    c->eip = 0x5c040eu; recomp_jump(c, 0x5c0411u); return;
}
__attribute__((noinline)) void fn_005c0411(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 005c0411 MOV EDX,dword ptr [EDI + 0xc] */
    {   /* 005c0414 INC EDX */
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
    {   /* 005c0415 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 005c0416 MOV dword ptr [EDI + 0x4],EAX */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[2]));  /* 005c0419 MOV dword ptr [EDI + 0xc],EDX */
    wr8((c->r[4] + 0x164u), (uint8_t)(0x0u));  /* 005c041c MOV byte ptr [ESP + 0x164],0x0 */
    {   /* 005c0424 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0429u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c0424u; recomp_jump(c, 0x5c0429u); return;
}
__attribute__((noinline)) void fn_005c0429(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 005c0429 MOV dword ptr [ESP + 0x34],EBX */
    wr16((c->r[4] + 0x3au), (uint16_t)((uint16_t)c->r[3]));  /* 005c042d MOV word ptr [ESP + 0x3a],BX */
    wr16((c->r[4] + 0x38u), (uint16_t)((uint16_t)c->r[3]));  /* 005c0432 MOV word ptr [ESP + 0x38],BX */
    c->eip = 0x5c0437u; recomp_jump(c, 0x5c04d9u); return;  /* 005c0437 JMP 0x5c04d9 */
}
__attribute__((noinline)) void fn_005c043c(X86 *RECOMP_CTX c) {
    c->r[5] = 0x7fffffffu;  /* 005c043c MOV EBP,0x7fffffff */
    c->eip = 0x5c043cu; recomp_jump(c, 0x5c0441u); return;
}
__attribute__((noinline)) void fn_005c0441(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005c0441 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[2] = (c->r[0] + 0x33u);  /* 005c0445 LEA EDX,dword ptr [EAX + 0x33] */
    {   /* 005c0448 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0449 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c044a MOV ECX,EDI */
    {   /* 005c044c CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0451u);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x5c044cu; recomp_jump(c, 0x5c0451u); return;
}
__attribute__((noinline)) void fn_005c0451(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 005c0451 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 005c0455 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x5cu);  /* 005c0456 LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 005c045a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c045b CALL 0x5bfd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0460u);
        recomp_call(c, 0x5bfd10u);
    }
    c->eip = 0x5c045bu; recomp_jump(c, 0x5c0460u); return;
}
__attribute__((noinline)) void fn_005c0460(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 005c0460 FILD dword ptr [ESP + 0x24] */
    {   /* 005c0464 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 005c0465 MOV ESI,EAX */
    {   /* 005c0467 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c046a PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c046f MOV ECX,ESI */
    {   /* 005c0471 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0476u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c0471u; recomp_jump(c, 0x5c0476u); return;
}
__attribute__((noinline)) void fn_005c0476(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 005c0476 MOV dword ptr [ESP + 0x3c],EBX */
    wr16((c->r[4] + 0x40u), (uint16_t)((uint16_t)c->r[3]));  /* 005c047a MOV word ptr [ESP + 0x40],BX */
    wr16((c->r[4] + 0x42u), (uint16_t)((uint16_t)c->r[3]));  /* 005c047f MOV word ptr [ESP + 0x42],BX */
    {   /* 005c0484 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0485 MOV ECX,EDI */
    wr8((c->r[4] + 0x164u), (uint8_t)(0x2u));  /* 005c0487 MOV byte ptr [ESP + 0x164],0x2 */
    {   /* 005c048f CALL 0x47d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0494u);
        recomp_call(c, 0x47d9f0u);
    }
    c->eip = 0x5c048fu; recomp_jump(c, 0x5c0494u); return;
}
__attribute__((noinline)) void fn_005c0494(X86 *RECOMP_CTX c) {
    {   /* 005c0494 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0499u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c0494u; recomp_jump(c, 0x5c0499u); return;
}
__attribute__((noinline)) void fn_005c0499(X86 *RECOMP_CTX c) {
    {   /* 005c0499 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 005c049a LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 005c049e PUSH 0xa29c80 */
        uint32_t v_ = 0xa29c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c04a3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c04a4 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c04a9u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5c04a4u; recomp_jump(c, 0x5c04a9u); return;
}
__attribute__((noinline)) void fn_005c04a9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x4cu));  /* 005c04a9 MOV EDI,dword ptr [ESP + 0x4c] */
    {   /* 005c04ad ADD ESP,0x10 */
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
    {   /* 005c04b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c04b1 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c04b6 MOV ECX,ESI */
    {   /* 005c04b8 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c04bdu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5c04b8u; recomp_jump(c, 0x5c04bdu); return;
}
__attribute__((noinline)) void fn_005c04bd(X86 *RECOMP_CTX c) {
    {   /* 005c04bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x164u), (uint8_t)(0x0u));  /* 005c04be MOV byte ptr [ESP + 0x164],0x0 */
    {   /* 005c04c6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c04cbu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c04c6u; recomp_jump(c, 0x5c04cbu); return;
}
__attribute__((noinline)) void fn_005c04cb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 005c04cb MOV dword ptr [ESP + 0x40],EBX */
    wr16((c->r[4] + 0x46u), (uint16_t)((uint16_t)c->r[3]));  /* 005c04cf MOV word ptr [ESP + 0x46],BX */
    wr16((c->r[4] + 0x44u), (uint16_t)((uint16_t)c->r[3]));  /* 005c04d4 MOV word ptr [ESP + 0x44],BX */
    c->eip = 0x5c04d4u; recomp_jump(c, 0x5c04d9u); return;
}
__attribute__((noinline)) void fn_005c04d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005c04d9 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 005c04dd MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 005c04e1 ADD ESP,0x4 */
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
    {   /* 005c04e4 INC ECX */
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
    {   /* 005c04e5 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 005c04e7 MOV dword ptr [ESP + 0x10],ECX */
    if (!c->eflags_zf) { c->eip = 0x5c04ebu; recomp_jump(c, 0x5c0200u); return; }  /* 005c04eb JNE 0x5c0200 */
    c->eip = 0x5c04ebu; recomp_jump(c, 0x5c04f1u); return;
}
__attribute__((noinline)) void fn_005c04f1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 005c04f1 MOV EDX,dword ptr [ESP + 0x48] */
    c->r[6] = rd32((c->r[2] + 0x34u));  /* 005c04f5 MOV ESI,dword ptr [EDX + 0x34] */
    {   /* 005c04f8 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5c04fau; recomp_jump(c, 0x5c0533u); return; }  /* 005c04fa JE 0x5c0533 */
    c->eip = 0x5c04fau; recomp_jump(c, 0x5c04fcu); return;
}
__attribute__((noinline)) void fn_005c04fc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 005c04fc LEA ESP,dword ptr [ESP] */
    c->eip = 0x5c04fcu; recomp_jump(c, 0x5c0500u); return;
}
__attribute__((noinline)) void fn_005c0500(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 005c0500 MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 005c0503 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 005c0506 MOV ESI,dword ptr [ESI] */
    {   /* 005c0508 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c050d MOV ECX,EDI */
    {   /* 005c050f CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0514u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c050fu; recomp_jump(c, 0x5c0514u); return;
}
__attribute__((noinline)) void fn_005c0514(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa256f0u));  /* 005c0514 FLD float ptr [0xa256f0] */
    {   /* 005c051a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c051c FNSTSW AX */
    {   /* 005c051e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5c0521u; recomp_jump(c, 0x5c052fu); return; }  /* 005c0521 JP 0x5c052f */
    c->eip = 0x5c0521u; recomp_jump(c, 0x5c0523u); return;
}
__attribute__((noinline)) void fn_005c0523(X86 *RECOMP_CTX c) {
    {   /* 005c0523 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5c0525u; recomp_jump(c, 0x5c052fu); return; }  /* 005c0525 JE 0x5c052f */
    c->eip = 0x5c0525u; recomp_jump(c, 0x5c0527u); return;
}
__attribute__((noinline)) void fn_005c0527(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 005c0527 MOV EAX,dword ptr [EDI] */
    {   /* 005c0529 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c052b MOV ECX,EDI */
    {   /* 005c052d CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x5c052fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c052du; recomp_jump(c, 0x5c052fu); return;
}
__attribute__((noinline)) void fn_005c052f(X86 *RECOMP_CTX c) {
    {   /* 005c052f CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x5c0531u; recomp_jump(c, 0x5c0500u); return; }  /* 005c0531 JNE 0x5c0500 */
    c->eip = 0x5c0531u; recomp_jump(c, 0x5c0533u); return;
}
__attribute__((noinline)) void fn_005c0533(X86 *RECOMP_CTX c) {
    {   /* 005c0533 CMP dword ptr [ESP + 0x20],EBX */
        uint32_t ad_ = (c->r[4] + 0x20u);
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
    if (c->eflags_zf) { c->eip = 0x5c0537u; recomp_jump(c, 0x5c0598u); return; }  /* 005c0537 JE 0x5c0598 */
    c->eip = 0x5c0537u; recomp_jump(c, 0x5c0539u); return;
}
__attribute__((noinline)) void fn_005c0539(X86 *RECOMP_CTX c) {
    {   /* 005c0539 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c053bu; recomp_jump(c, 0x5c0540u); return;  /* 005c053b JMP 0x5c0540 */
}
__attribute__((noinline)) void fn_005c0540(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005c0540 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[0]);  /* 005c0544 MOV ECX,dword ptr [EAX] */
    {   /* 005c0546 CMP ECX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 005c0548 MOV dword ptr [ESP + 0x18],ECX */
    if (c->eflags_zf) { c->eip = 0x5c054cu; recomp_jump(c, 0x5c0553u); return; }  /* 005c054c JE 0x5c0553 */
    c->eip = 0x5c054cu; recomp_jump(c, 0x5c054eu); return;
}
__attribute__((noinline)) void fn_005c054e(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 005c054e MOV dword ptr [ECX + 0x4],EBX */
    c->eip = 0x5c0551u; recomp_jump(c, 0x5c0557u); return;  /* 005c0551 JMP 0x5c0557 */
}
__attribute__((noinline)) void fn_005c0553(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 005c0553 MOV dword ptr [ESP + 0x1c],EBX */
    c->eip = 0x5c0553u; recomp_jump(c, 0x5c0557u); return;
}
__attribute__((noinline)) void fn_005c0557(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005c0557 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 005c055b MOV ESI,dword ptr [EAX + 0x8] */
    {   /* 005c055e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 005c055f LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005c0563 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5c0566u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c0563u; recomp_jump(c, 0x5c0566u); return;
}
__attribute__((noinline)) void fn_005c0566(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005c0566 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 005c056a DEC ECX */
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
    {   /* 005c056b CMP ESI,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 005c056d MOV dword ptr [ESP + 0x20],ECX */
    if (c->eflags_zf) { c->eip = 0x5c0571u; recomp_jump(c, 0x5c0592u); return; }  /* 005c0571 JE 0x5c0592 */
    c->eip = 0x5c0571u; recomp_jump(c, 0x5c0573u); return;
}
__attribute__((noinline)) void fn_005c0573(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 005c0573 MOV EDI,dword ptr [ESI] */
    {   /* 005c0575 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5c0577u; recomp_jump(c, 0x5c0589u); return; }  /* 005c0577 JE 0x5c0589 */
    c->eip = 0x5c0577u; recomp_jump(c, 0x5c0579u); return;
}
__attribute__((noinline)) void fn_005c0579(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c0579 MOV ECX,EDI */
    {   /* 005c057b CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0580u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5c057bu; recomp_jump(c, 0x5c0580u); return;
}
__attribute__((noinline)) void fn_005c0580(X86 *RECOMP_CTX c) {
    {   /* 005c0580 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0581 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0586u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c0581u; recomp_jump(c, 0x5c0586u); return;
}
__attribute__((noinline)) void fn_005c0586(X86 *RECOMP_CTX c) {
    {   /* 005c0586 ADD ESP,0x4 */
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
    c->eip = 0x5c0586u; recomp_jump(c, 0x5c0589u); return;
}
__attribute__((noinline)) void fn_005c0589(X86 *RECOMP_CTX c) {
    {   /* 005c0589 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c058a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c058fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c058au; recomp_jump(c, 0x5c058fu); return;
}
__attribute__((noinline)) void fn_005c058f(X86 *RECOMP_CTX c) {
    {   /* 005c058f ADD ESP,0x4 */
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
    c->eip = 0x5c058fu; recomp_jump(c, 0x5c0592u); return;
}
__attribute__((noinline)) void fn_005c0592(X86 *RECOMP_CTX c) {
    {   /* 005c0592 CMP dword ptr [ESP + 0x20],EBX */
        uint32_t ad_ = (c->r[4] + 0x20u);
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
    if (!c->eflags_zf) { c->eip = 0x5c0596u; recomp_jump(c, 0x5c0540u); return; }  /* 005c0596 JNE 0x5c0540 */
    c->eip = 0x5c0596u; recomp_jump(c, 0x5c0598u); return;
}
__attribute__((noinline)) void fn_005c0598(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0xa29c4cu));  /* 005c0598 MOV dword ptr [ESP + 0x14],0xa29c4c */
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 005c05a0 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 005c05a4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c05a6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005c05a7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32((c->r[4] + 0x158u), (uint32_t)(0x3u));  /* 005c05a8 MOV dword ptr [ESP + 0x158],0x3 */
    {   /* 005c05b3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x5c05b4u; recomp_jump(c, 0x5c05cau); return; }  /* 005c05b4 JE 0x5c05ca */
    c->eip = 0x5c05b4u; recomp_jump(c, 0x5c05b6u); return;
}
__attribute__((noinline)) void fn_005c05b6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005c05b6 MOV EAX,ESI */
    c->r[6] = rd32(c->r[6]);  /* 005c05b8 MOV ESI,dword ptr [ESI] */
    {   /* 005c05ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005c05bb MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = (c->r[4] + 0xcu);  /* 005c05bf LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 005c05c3 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x5c05c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c05c3u; recomp_jump(c, 0x5c05c6u); return;
}
__attribute__((noinline)) void fn_005c05c6(X86 *RECOMP_CTX c) {
    {   /* 005c05c6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c05c8u; recomp_jump(c, 0x5c05b6u); return; }  /* 005c05c8 JNE 0x5c05b6 */
    c->eip = 0x5c05c8u; recomp_jump(c, 0x5c05cau); return;
}
__attribute__((noinline)) void fn_005c05ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14cu));  /* 005c05ca MOV ECX,dword ptr [ESP + 0x14c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005c05d1 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x148u));  /* 005c05d8 MOV ECX,dword ptr [ESP + 0x148] */
    {   /* 005c05df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c05e0 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5c05e5u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5c05e0u; recomp_jump(c, 0x5c05e5u); return;
}
__attribute__((noinline)) void fn_005c05e5(X86 *RECOMP_CTX c) {
    {   /* 005c05e5 ADD ESP,0x154 */
        uint32_t a_ = c->r[4], b_ = 0x154u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005c05eb RET 0x4 */
}
__attribute__((noinline)) void fn_005c05f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 005c05f0 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 005c05f4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c05f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c05f6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 005c05f7 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 005c05fb XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c05fd CMP EDI,EBP */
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
    c->r[6] = c->r[1];  /* 005c05ff MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x5c0601u; recomp_jump(c, 0x5c060bu); return; }  /* 005c0601 JNE 0x5c060b */
    c->eip = 0x5c0601u; recomp_jump(c, 0x5c0603u); return;
}
__attribute__((noinline)) void fn_005c0603(X86 *RECOMP_CTX c) {
    {   /* 005c0603 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0604 CALL 0x5bf880 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0609u);
        recomp_call(c, 0x5bf880u);
    }
    c->eip = 0x5c0604u; recomp_jump(c, 0x5c0609u); return;
}
__attribute__((noinline)) void fn_005c0609(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005c0609 MOV EDI,EAX */
    c->eip = 0x5c0609u; recomp_jump(c, 0x5c060bu); return;
}
__attribute__((noinline)) void fn_005c060b(X86 *RECOMP_CTX c) {
    {   /* 005c060b CMP EDX,0x33 */
        uint32_t a_ = c->r[2], b_ = 0x33u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5c060eu; recomp_jump(c, 0x5c07a4u); return; }  /* 005c060e JL 0x5c07a4 */
    c->eip = 0x5c060eu; recomp_jump(c, 0x5c0614u); return;
}
__attribute__((noinline)) void fn_005c0614(X86 *RECOMP_CTX c) {
    {   /* 005c0614 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5c0616u; recomp_jump(c, 0x5c07c5u); return; }  /* 005c0616 JE 0x5c07c5 */
    c->eip = 0x5c0616u; recomp_jump(c, 0x5c061cu); return;
}
__attribute__((noinline)) void fn_005c061c(X86 *RECOMP_CTX c) {
    {   /* 005c061c CMP dword ptr [ESI + 0x28],EBP */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    wr8((c->r[6] + 0x50u), (uint8_t)(0xffu));  /* 005c061f MOV byte ptr [ESI + 0x50],0xff */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[5]));  /* 005c0623 MOV dword ptr [ESI + 0x3c],EBP */
    if (c->eflags_zf) { c->eip = 0x5c0626u; recomp_jump(c, 0x5c07b6u); return; }  /* 005c0626 JE 0x5c07b6 */
    c->eip = 0x5c0626u; recomp_jump(c, 0x5c062cu); return;
}
__attribute__((noinline)) void fn_005c062c(X86 *RECOMP_CTX c) {
    {   /* 005c062c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c062d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c062f CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0634u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5c062fu; recomp_jump(c, 0x5c0634u); return;
}
__attribute__((noinline)) void fn_005c0634(X86 *RECOMP_CTX c) {
    {   /* 005c0634 ADD ESP,0x4 */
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
    {   /* 005c0637 PUSH 0xfe0 */
        uint32_t v_ = 0xfe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c063c MOV ECX,EDI */
    {   /* 005c063e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0643u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c063eu; recomp_jump(c, 0x5c0643u); return;
}
__attribute__((noinline)) void fn_005c0643(X86 *RECOMP_CTX c) {
    {   /* 005c0643 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0648u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c0643u; recomp_jump(c, 0x5c0648u); return;
}
__attribute__((noinline)) void fn_005c0648(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005c0648 MOV EBX,EAX */
    c->r[1] = c->r[7];  /* 005c064a MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 005c064c MOV dword ptr [ESP + 0x14],EBX */
    {   /* 005c0650 CALL 0x57c850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0655u);
        recomp_call(c, 0x57c850u);
    }
    c->eip = 0x5c0650u; recomp_jump(c, 0x5c0655u); return;
}
__attribute__((noinline)) void fn_005c0655(X86 *RECOMP_CTX c) {
    {   /* 005c0655 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005c0659 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005c065c PUSH 0xfbd */
        uint32_t v_ = 0xfbdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0661 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0666u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c0661u; recomp_jump(c, 0x5c0666u); return;
}
__attribute__((noinline)) void fn_005c0666(X86 *RECOMP_CTX c) {
    {   /* 005c0666 FSUBR float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005c066a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005c066b MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005c066e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0671 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0676 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c067bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c0676u; recomp_jump(c, 0x5c067bu); return;
}
__attribute__((noinline)) void fn_005c067b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + c->r[3]);  /* 005c067b LEA EAX,dword ptr [EBX + EBX*0x1] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005c067e MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 005c0682 FILD dword ptr [ESP + 0x18] */
    {   /* 005c0686 PUSH 0xfcb */
        uint32_t v_ = 0xfcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c068b MOV ECX,EDI */
    {   /* 005c068d FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0691 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0696u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c0691u; recomp_jump(c, 0x5c0696u); return;
}
__attribute__((noinline)) void fn_005c0696(X86 *RECOMP_CTX c) {
    {   /* 005c0696 FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005c069a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005c069b MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005c069e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c06a1 PUSH 0xfcb */
        uint32_t v_ = 0xfcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c06a6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c06abu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c06a6u; recomp_jump(c, 0x5c06abu); return;
}
__attribute__((noinline)) void fn_005c06ab(X86 *RECOMP_CTX c) {
    {   /* 005c06ab PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c06b0 MOV ECX,EDI */
    {   /* 005c06b2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c06b7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c06b2u; recomp_jump(c, 0x5c06b7u); return;
}
__attribute__((noinline)) void fn_005c06b7(X86 *RECOMP_CTX c) {
    {   /* 005c06b7 FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005c06bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005c06bc MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005c06bf FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c06c2 PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c06c7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c06ccu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c06c7u; recomp_jump(c, 0x5c06ccu); return;
}
__attribute__((noinline)) void fn_005c06cc(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005c06cc FILD dword ptr [ESP + 0x14] */
    c->r[1] = c->r[7];  /* 005c06d0 MOV ECX,EDI */
    {   /* 005c06d2 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c06d6 CALL 0x57c730 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c06dbu);
        recomp_call(c, 0x57c730u);
    }
    c->eip = 0x5c06d6u; recomp_jump(c, 0x5c06dbu); return;
}
__attribute__((noinline)) void fn_005c06db(X86 *RECOMP_CTX c) {
    {   /* 005c06db FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c06df PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005c06e0 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005c06e3 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c06e6 PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c06eb CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c06f0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c06ebu; recomp_jump(c, 0x5c06f0u); return;
}
__attribute__((noinline)) void fn_005c06f0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c06f0 MOV ECX,EDI */
    {   /* 005c06f2 CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c06f7u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5c06f2u; recomp_jump(c, 0x5c06f7u); return;
}
__attribute__((noinline)) void fn_005c06f7(X86 *RECOMP_CTX c) {
    {   /* 005c06f7 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c06fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005c06fc MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005c06ff FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0702 PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0707 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c070cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c0707u; recomp_jump(c, 0x5c070cu); return;
}
__attribute__((noinline)) void fn_005c070c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005c070c MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005c070f PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0714 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0719 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c071eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c0719u; recomp_jump(c, 0x5c071eu); return;
}
__attribute__((noinline)) void fn_005c071e(X86 *RECOMP_CTX c) {
    {   /* 005c071e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0720 PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0725 MOV ECX,EDI */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[7]));  /* 005c0727 MOV dword ptr [ESI + 0x3c],EDI */
    {   /* 005c072a CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c072fu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c072au; recomp_jump(c, 0x5c072fu); return;
}
__attribute__((noinline)) void fn_005c072f(X86 *RECOMP_CTX c) {
    {   /* 005c072f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0734u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c072fu; recomp_jump(c, 0x5c0734u); return;
}
__attribute__((noinline)) void fn_005c0734(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c0734 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c073a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c073b CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0740u);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x5c073bu; recomp_jump(c, 0x5c0740u); return;
}
__attribute__((noinline)) void fn_005c0740(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005c0740 MOV EDI,EAX */
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005c0742 MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005c0745 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0747u; recomp_jump(c, 0x5c078du); return; }  /* 005c0747 JE 0x5c078d */
    c->eip = 0x5c0747u; recomp_jump(c, 0x5c0749u); return;
}
__attribute__((noinline)) void fn_005c0749(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 005c0749 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 005c074c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c074e PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0753 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0758 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c075a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c075b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0760u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c075bu; recomp_jump(c, 0x5c0760u); return;
}
__attribute__((noinline)) void fn_005c0760(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 005c0760 MOV BX,word ptr [EAX + 0x8] */
    {   /* 005c0764 ADD ESP,0x14 */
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
    c->r[1] = c->r[7];  /* 005c0767 MOV ECX,EDI */
    {   /* 005c0769 CALL 0x47d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c076eu);
        recomp_call(c, 0x47d9f0u);
    }
    c->eip = 0x5c0769u; recomp_jump(c, 0x5c076eu); return;
}
__attribute__((noinline)) void fn_005c076e(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[3]);  /* 005c076e MOVZX ECX,BX */
    {   /* 005c0771 SUB ESP,0x8 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 005c0774 MOV dword ptr [ESP + 0x20],ECX */
    {   /* 005c0778 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005c077c FILD dword ptr [ESP + 0x20] */
    {   /* 005c0780 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0783 CALL 0x53ca40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0788u);
        recomp_call(c, 0x53ca40u);
    }
    c->eip = 0x5c0783u; recomp_jump(c, 0x5c0788u); return;
}
__attribute__((noinline)) void fn_005c0788(X86 *RECOMP_CTX c) {
    {   /* 005c0788 ADD ESP,0x8 */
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
    c->r[5] = c->r[0];  /* 005c078b MOV EBP,EAX */
    c->eip = 0x5c078bu; recomp_jump(c, 0x5c078du); return;
}
__attribute__((noinline)) void fn_005c078d(X86 *RECOMP_CTX c) {
    {   /* 005c078d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c078f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x5c0790u; recomp_jump(c, 0x5c07b6u); return; }  /* 005c0790 JE 0x5c07b6 */
    c->eip = 0x5c0790u; recomp_jump(c, 0x5c0792u); return;
}
__attribute__((noinline)) void fn_005c0792(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c0792 MOV ECX,EDI */
    {   /* 005c0794 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0799u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5c0794u; recomp_jump(c, 0x5c0799u); return;
}
__attribute__((noinline)) void fn_005c0799(X86 *RECOMP_CTX c) {
    {   /* 005c0799 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c079a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c079fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c079au; recomp_jump(c, 0x5c079fu); return;
}
__attribute__((noinline)) void fn_005c079f(X86 *RECOMP_CTX c) {
    {   /* 005c079f ADD ESP,0x4 */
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
    c->eip = 0x5c07a2u; recomp_jump(c, 0x5c07b6u); return;  /* 005c07a2 JMP 0x5c07b6 */
}
__attribute__((noinline)) void fn_005c07a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005c07a4 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005c07a7 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c07ac PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c07b1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c07b6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c07b1u; recomp_jump(c, 0x5c07b6u); return;
}
__attribute__((noinline)) void fn_005c07b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005c07b6 MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005c07b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c07bbu; recomp_jump(c, 0x5c07c5u); return; }  /* 005c07bb JE 0x5c07c5 */
    c->eip = 0x5c07bbu; recomp_jump(c, 0x5c07bdu); return;
}
__attribute__((noinline)) void fn_005c07bd(X86 *RECOMP_CTX c) {
    {   /* 005c07bd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c07be MOV ECX,ESI */
    {   /* 005c07c0 CALL 0x5bfe50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c07c5u);
        recomp_call(c, 0x5bfe50u);
    }
    c->eip = 0x5c07c0u; recomp_jump(c, 0x5c07c5u); return;
}
__attribute__((noinline)) void fn_005c07c5(X86 *RECOMP_CTX c) {
    {   /* 005c07c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005c07c6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c07c7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c07c8 RET 0x8 */
}
__attribute__((noinline)) void fn_005c07d0(X86 *RECOMP_CTX c) {
    {   /* 005c07d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005c07d1 MOV ESI,ECX */
    wr8((c->r[6] + 0x50u), (uint8_t)(0x2u));  /* 005c07d3 MOV byte ptr [ESI + 0x50],0x2 */
    {   /* 005c07d7 CALL 0x56f340 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c07dcu);
        recomp_call(c, 0x56f340u);
    }
    c->eip = 0x5c07d7u; recomp_jump(c, 0x5c07dcu); return;
}
__attribute__((noinline)) void fn_005c07dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 005c07dc MOV EAX,dword ptr [ESI + 0x48] */
    {   /* 005c07df TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(0x0u));  /* 005c07e1 MOV dword ptr [ESI + 0x3c],0x0 */
    if (c->eflags_zf) { c->eip = 0x5c07e8u; recomp_jump(c, 0x5c07f3u); return; }  /* 005c07e8 JE 0x5c07f3 */
    c->eip = 0x5c07e8u; recomp_jump(c, 0x5c07eau); return;
}
__attribute__((noinline)) void fn_005c07ea(X86 *RECOMP_CTX c) {
    {   /* 005c07ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c07ec MOV ECX,ESI */
    {   /* 005c07ee CALL 0x5bfe50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c07f3u);
        recomp_call(c, 0x5bfe50u);
    }
    c->eip = 0x5c07eeu; recomp_jump(c, 0x5c07f3u); return;
}
__attribute__((noinline)) void fn_005c07f3(X86 *RECOMP_CTX c) {
    {   /* 005c07f3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c07f4 RET 0x8 */
}
__attribute__((noinline)) void fn_005c0800(X86 *RECOMP_CTX c) {
    {   /* 005c0800 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0801 CALL 0x56d100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0806u);
        recomp_call(c, 0x56d100u);
    }
    c->eip = 0x5c0801u; recomp_jump(c, 0x5c0806u); return;
}
__attribute__((noinline)) void fn_005c0806(X86 *RECOMP_CTX c) {
    {   /* 005c0806 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c0808u; recomp_jump(c, 0x5c0949u); return; }  /* 005c0808 JNE 0x5c0949 */
    c->eip = 0x5c0808u; recomp_jump(c, 0x5c080eu); return;
}
__attribute__((noinline)) void fn_005c080e(X86 *RECOMP_CTX c) {
    {   /* 005c080e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c080f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0810 PUSH 0x419 */
        uint32_t v_ = 0x419u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0815 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c081au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5c0815u; recomp_jump(c, 0x5c081au); return;
}
__attribute__((noinline)) void fn_005c081a(X86 *RECOMP_CTX c) {
    {   /* 005c081a ADD ESP,0x4 */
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
    c->r[1] = c->r[0];  /* 005c081d MOV ECX,EAX */
    {   /* 005c081f CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0824u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5c081fu; recomp_jump(c, 0x5c0824u); return;
}
__attribute__((noinline)) void fn_005c0824(X86 *RECOMP_CTX c) {
    {   /* 005c0824 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0826 PUSH 0xabf944 */
        uint32_t v_ = 0xabf944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c082b PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0830 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0832 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0833 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0838u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c0833u; recomp_jump(c, 0x5c0838u); return;
}
__attribute__((noinline)) void fn_005c0838(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae3784u);  /* 005c0838 MOV ECX,dword ptr [0xae3784] */
    {   /* 005c083e ADD ESP,0x14 */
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
    {   /* 005c0841 PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 005c0846 MOV EBX,EAX */
    {   /* 005c0848 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c084du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c0848u; recomp_jump(c, 0x5c084du); return;
}
__attribute__((noinline)) void fn_005c084d(X86 *RECOMP_CTX c) {
    {   /* 005c084d CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0852u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c084du; recomp_jump(c, 0x5c0852u); return;
}
__attribute__((noinline)) void fn_005c0852(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c0852 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c0858 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c085a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c085b CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0860u);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x5c085bu; recomp_jump(c, 0x5c0860u); return;
}
__attribute__((noinline)) void fn_005c0860(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005c0860 MOV ESI,EAX */
    {   /* 005c0862 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0864u; recomp_jump(c, 0x5c093cu); return; }  /* 005c0864 JE 0x5c093c */
    c->eip = 0x5c0864u; recomp_jump(c, 0x5c086au); return;
}
__attribute__((noinline)) void fn_005c086a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x48u));  /* 005c086a MOV EAX,dword ptr [EBX + 0x48] */
    {   /* 005c086d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c086fu; recomp_jump(c, 0x5c092cu); return; }  /* 005c086f JE 0x5c092c */
    c->eip = 0x5c086fu; recomp_jump(c, 0x5c0875u); return;
}
__attribute__((noinline)) void fn_005c0875(X86 *RECOMP_CTX c) {
    {   /* 005c0875 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0876 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0878 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c087du);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5c0878u; recomp_jump(c, 0x5c087du); return;
}
__attribute__((noinline)) void fn_005c087d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 005c087d MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 005c0880 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0882 PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0887 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c088c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c088e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c088f CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0894u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c088fu; recomp_jump(c, 0x5c0894u); return;
}
__attribute__((noinline)) void fn_005c0894(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xae3788u);  /* 005c0894 MOV EDI,dword ptr [0xae3788] */
    {   /* 005c089a ADD ESP,0x18 */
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
    {   /* 005c089d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x7fffffffu));  /* 005c089f MOV dword ptr [ESP + 0xc],0x7fffffff */
    if (c->eflags_zf) { c->eip = 0x5c08a7u; recomp_jump(c, 0x5c08b1u); return; }  /* 005c08a7 JE 0x5c08b1 */
    c->eip = 0x5c08a7u; recomp_jump(c, 0x5c08a9u); return;
}
__attribute__((noinline)) void fn_005c08a9(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 005c08a9 MOVZX EAX,word ptr [EAX + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005c08ad MOV dword ptr [ESP + 0xc],EAX */
    c->eip = 0x5c08adu; recomp_jump(c, 0x5c08b1u); return;
}
__attribute__((noinline)) void fn_005c08b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c08b1 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c08b7 ADD ECX,0x44 */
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
    {   /* 005c08ba CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c08bfu);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5c08bau; recomp_jump(c, 0x5c08bfu); return;
}
__attribute__((noinline)) void fn_005c08bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c08bf MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c08c5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c08c7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c08c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005c08c9 MOV ECX,EAX */
    {   /* 005c08cb CALL 0x489db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c08d0u);
        recomp_call(c, 0x489db0u);
    }
    c->eip = 0x5c08cbu; recomp_jump(c, 0x5c08d0u); return;
}
__attribute__((noinline)) void fn_005c08d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005c08d0 MOV EDX,dword ptr [ESI] */
    c->r[1] = rd32(c->r[2]);  /* 005c08d2 MOV ECX,dword ptr [EDX] */
    {   /* 005c08d4 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c08d9u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x5c08d4u; recomp_jump(c, 0x5c08d9u); return;
}
__attribute__((noinline)) void fn_005c08d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c08d9 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c08df ADD ECX,0x44 */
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
    c->r[7] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 005c08e2 MOVSX EDI,AX */
    {   /* 005c08e5 CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c08eau);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5c08e5u; recomp_jump(c, 0x5c08eau); return;
}
__attribute__((noinline)) void fn_005c08ea(X86 *RECOMP_CTX c) {
    {   /* 005c08ea CMP EDI,0x1 */
        uint32_t a_ = c->r[7], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5c08edu; recomp_jump(c, 0x5c08fcu); return; }  /* 005c08ed JLE 0x5c08fc */
    c->eip = 0x5c08edu; recomp_jump(c, 0x5c08efu); return;
}
__attribute__((noinline)) void fn_005c08ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005c08ef MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32(c->r[0]);  /* 005c08f1 MOV ECX,dword ptr [EAX] */
    {   /* 005c08f3 DEC EDI */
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
    {   /* 005c08f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c08f5 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c08fau);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x5c08f5u; recomp_jump(c, 0x5c08fau); return;
}
__attribute__((noinline)) void fn_005c08fa(X86 *RECOMP_CTX c) {
    c->eip = 0x5c08fau; recomp_jump(c, 0x5c0917u); return;  /* 005c08fa JMP 0x5c0917 */
}
__attribute__((noinline)) void fn_005c08fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 005c08fc MOV ECX,dword ptr [ESI] */
    {   /* 005c08fe XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c0900 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0902u; recomp_jump(c, 0x5c0906u); return; }  /* 005c0902 JE 0x5c0906 */
    c->eip = 0x5c0902u; recomp_jump(c, 0x5c0904u); return;
}
__attribute__((noinline)) void fn_005c0904(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005c0904 MOV EDX,dword ptr [ECX] */
    c->eip = 0x5c0904u; recomp_jump(c, 0x5c0906u); return;
}
__attribute__((noinline)) void fn_005c0906(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 005c0906 FILD dword ptr [ESP + 0xc] */
    {   /* 005c090a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c090b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c090c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c090d MOV ECX,ESI */
    {   /* 005c090f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0912 CALL 0x485760 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0917u);
        recomp_call(c, 0x485760u);
    }
    c->eip = 0x5c0912u; recomp_jump(c, 0x5c0917u); return;
}
__attribute__((noinline)) void fn_005c0917(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c0917 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c091d CALL 0x64b0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0922u);
        recomp_call(c, 0x64b0e0u);
    }
    c->eip = 0x5c091du; recomp_jump(c, 0x5c0922u); return;
}
__attribute__((noinline)) void fn_005c0922(X86 *RECOMP_CTX c) {
    {   /* 005c0922 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005c0924 MOV ECX,EBX */
    {   /* 005c0926 CALL 0x5bfe50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c092bu);
        recomp_call(c, 0x5bfe50u);
    }
    c->eip = 0x5c0926u; recomp_jump(c, 0x5c092bu); return;
}
__attribute__((noinline)) void fn_005c092b(X86 *RECOMP_CTX c) {
    {   /* 005c092b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5c092bu; recomp_jump(c, 0x5c092cu); return;
}
__attribute__((noinline)) void fn_005c092c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005c092c MOV ECX,ESI */
    {   /* 005c092e CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0933u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5c092eu; recomp_jump(c, 0x5c0933u); return;
}
__attribute__((noinline)) void fn_005c0933(X86 *RECOMP_CTX c) {
    {   /* 005c0933 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0934 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0939u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c0934u; recomp_jump(c, 0x5c0939u); return;
}
__attribute__((noinline)) void fn_005c0939(X86 *RECOMP_CTX c) {
    {   /* 005c0939 ADD ESP,0x4 */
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
    c->eip = 0x5c0939u; recomp_jump(c, 0x5c093cu); return;
}
__attribute__((noinline)) void fn_005c093c(X86 *RECOMP_CTX c) {
    {   /* 005c093c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005c093e MOV ECX,EBX */
    {   /* 005c0940 CALL 0x5bff10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0945u);
        recomp_call(c, 0x5bff10u);
    }
    c->eip = 0x5c0940u; recomp_jump(c, 0x5c0945u); return;
}
__attribute__((noinline)) void fn_005c0945(X86 *RECOMP_CTX c) {
    {   /* 005c0945 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c0946 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005c0947 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005c0948 RET */
}
__attribute__((noinline)) void fn_005c0949(X86 *RECOMP_CTX c) {
    {   /* 005c0949 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c094b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c094d CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0952u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5c094du; recomp_jump(c, 0x5c0952u); return;
}
__attribute__((noinline)) void fn_005c0952(X86 *RECOMP_CTX c) {
    {   /* 005c0952 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0954 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0956 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c095bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5c0956u; recomp_jump(c, 0x5c095bu); return;
}
__attribute__((noinline)) void fn_005c095b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8cu));  /* 005c095b MOV EDX,dword ptr [EAX + 0x8c] */
    {   /* 005c0961 ADD EAX,0x8c */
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
    {   /* 005c0966 INC EDX */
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
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 005c0967 MOV dword ptr [EAX],EDX */
    c->r[0] = c->r[2];  /* 005c0969 MOV EAX,EDX */
    {   /* 005c096b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005c096d MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005c0971 FILD dword ptr [ESP + 0x10] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5c0975u; recomp_jump(c, 0x5c097du); return; }  /* 005c0975 JGE 0x5c097d */
    c->eip = 0x5c0975u; recomp_jump(c, 0x5c0977u); return;
}
__attribute__((noinline)) void fn_005c0977(X86 *RECOMP_CTX c) {
    {   /* 005c0977 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x5c0977u; recomp_jump(c, 0x5c097du); return;
}
__attribute__((noinline)) void fn_005c097d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae3784u);  /* 005c097d MOV ECX,dword ptr [0xae3784] */
    {   /* 005c0983 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0987 ADD ESP,0xc */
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
    {   /* 005c098a PUSH 0xff0 */
        uint32_t v_ = 0xff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c098f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0994u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c098fu; recomp_jump(c, 0x5c0994u); return;
}
__attribute__((noinline)) void fn_005c0994(X86 *RECOMP_CTX c) {
    {   /* 005c0994 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005c0995 RET */
}
__attribute__((noinline)) void fn_005c09a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 005c09a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005c09a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c09a8 PUSH 0x9838a0 */
        uint32_t v_ = 0x9838a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c09ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005c09ae MOV dword ptr FS:[0x0],ESP */
    {   /* 005c09b5 SUB ESP,0x10 */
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
    {   /* 005c09b8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 005c09b9 MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 005c09bd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c09be XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c09c0 CMP EBX,EBP */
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
    if (!c->eflags_zf) { c->eip = 0x5c09c2u; recomp_jump(c, 0x5c09d7u); return; }  /* 005c09c2 JNE 0x5c09d7 */
    c->eip = 0x5c09c2u; recomp_jump(c, 0x5c09c4u); return;
}
__attribute__((noinline)) void fn_005c09c4(X86 *RECOMP_CTX c) {
    {   /* 005c09c4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005c09c5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c09c7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005c09c8 MOV ECX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005c09cc MOV dword ptr FS:[0x0],ECX */
    {   /* 005c09d3 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005c09d6 RET */
}
__attribute__((noinline)) void fn_005c09d7(X86 *RECOMP_CTX c) {
    {   /* 005c09d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c09d8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c09d9 CALL 0x5bfb40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c09deu);
        recomp_call(c, 0x5bfb40u);
    }
    c->eip = 0x5c09d9u; recomp_jump(c, 0x5c09deu); return;
}
__attribute__((noinline)) void fn_005c09de(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005c09de MOV EDI,EAX */
    {   /* 005c09e0 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5c09e2u; recomp_jump(c, 0x5c0a04u); return; }  /* 005c09e2 JE 0x5c0a04 */
    c->eip = 0x5c09e2u; recomp_jump(c, 0x5c09e4u); return;
}
__attribute__((noinline)) void fn_005c09e4(X86 *RECOMP_CTX c) {
    {   /* 005c09e4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c09e5 PUSH 0xabf944 */
        uint32_t v_ = 0xabf944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c09ea PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c09ef PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c09f0 MOV ECX,EDI */
    {   /* 005c09f2 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c09f7u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5c09f2u; recomp_jump(c, 0x5c09f7u); return;
}
__attribute__((noinline)) void fn_005c09f7(X86 *RECOMP_CTX c) {
    {   /* 005c09f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c09f8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c09fdu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c09f8u; recomp_jump(c, 0x5c09fdu); return;
}
__attribute__((noinline)) void fn_005c09fd(X86 *RECOMP_CTX c) {
    {   /* 005c09fd ADD ESP,0x14 */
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
    c->r[6] = c->r[0];  /* 005c0a00 MOV ESI,EAX */
    c->eip = 0x5c0a02u; recomp_jump(c, 0x5c0a06u); return;  /* 005c0a02 JMP 0x5c0a06 */
}
__attribute__((noinline)) void fn_005c0a04(X86 *RECOMP_CTX c) {
    {   /* 005c0a04 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c0a04u; recomp_jump(c, 0x5c0a06u); return;
}
__attribute__((noinline)) void fn_005c0a06(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005c0a06 MOV ECX,EBX */
    {   /* 005c0a08 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0a0du);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x5c0a08u; recomp_jump(c, 0x5c0a0du); return;
}
__attribute__((noinline)) void fn_005c0a0d(X86 *RECOMP_CTX c) {
    {   /* 005c0a0d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c0a0fu; recomp_jump(c, 0x5c0a1au); return; }  /* 005c0a0f JNE 0x5c0a1a */
    c->eip = 0x5c0a0fu; recomp_jump(c, 0x5c0a11u); return;
}
__attribute__((noinline)) void fn_005c0a11(X86 *RECOMP_CTX c) {
    {   /* 005c0a11 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005c0a13 MOV ECX,EBX */
    {   /* 005c0a15 CALL 0x668b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0a1au);
        recomp_call(c, 0x668b20u);
    }
    c->eip = 0x5c0a15u; recomp_jump(c, 0x5c0a1au); return;
}
__attribute__((noinline)) void fn_005c0a1a(X86 *RECOMP_CTX c) {
    {   /* 005c0a1a CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x5c0a1cu; recomp_jump(c, 0x5c0b02u); return; }  /* 005c0a1c JE 0x5c0b02 */
    c->eip = 0x5c0a1cu; recomp_jump(c, 0x5c0a22u); return;
}
__attribute__((noinline)) void fn_005c0a22(X86 *RECOMP_CTX c) {
    {   /* 005c0a22 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0a23 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0a28 MOV ECX,EDI */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 005c0a2a MOV dword ptr [ESI + 0x44],EBX */
    {   /* 005c0a2d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0a32u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c0a2du; recomp_jump(c, 0x5c0a32u); return;
}
__attribute__((noinline)) void fn_005c0a32(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 005c0a32 MOV dword ptr [ESP + 0x10],EBP */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[5]));  /* 005c0a36 MOV word ptr [ESP + 0x14],BP */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[5]));  /* 005c0a3b MOV word ptr [ESP + 0x16],BP */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 005c0a40 MOV EAX,dword ptr [EBX + 0x8] */
    c->r[0] = rd32((c->r[0] + 0x4cu));  /* 005c0a43 MOV EAX,dword ptr [EAX + 0x4c] */
    {   /* 005c0a46 CMP EAX,EBP */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 005c0a48 MOV dword ptr [ESP + 0x28],EBP */
    if (!c->eflags_zf) { c->eip = 0x5c0a4cu; recomp_jump(c, 0x5c0a53u); return; }  /* 005c0a4c JNE 0x5c0a53 */
    c->eip = 0x5c0a4cu; recomp_jump(c, 0x5c0a4eu); return;
}
__attribute__((noinline)) void fn_005c0a4e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005c0a4e MOV EAX,0x9eb416 */
    c->eip = 0x5c0a4eu; recomp_jump(c, 0x5c0a53u); return;
}
__attribute__((noinline)) void fn_005c0a53(X86 *RECOMP_CTX c) {
    {   /* 005c0a53 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0a54 PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 005c0a59 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 005c0a5d PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0a62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0a63 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0a68u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5c0a63u; recomp_jump(c, 0x5c0a68u); return;
}
__attribute__((noinline)) void fn_005c0a68(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005c0a68 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 005c0a6c ADD ESP,0x10 */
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
    {   /* 005c0a6f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0a70 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0a75 MOV ECX,EDI */
    {   /* 005c0a77 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0a7cu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5c0a77u; recomp_jump(c, 0x5c0a7cu); return;
}
__attribute__((noinline)) void fn_005c0a7c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005c0a7c MOV ECX,EBX */
    {   /* 005c0a7e CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0a83u);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x5c0a7eu; recomp_jump(c, 0x5c0a83u); return;
}
__attribute__((noinline)) void fn_005c0a83(X86 *RECOMP_CTX c) {
    {   /* 005c0a83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0a84 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0a89 MOV ECX,EDI */
    {   /* 005c0a8b CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0a90u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5c0a8bu; recomp_jump(c, 0x5c0a90u); return;
}
__attribute__((noinline)) void fn_005c0a90(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 005c0a90 MOV dword ptr [ESP + 0x18],EBP */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[5]));  /* 005c0a94 MOV word ptr [ESP + 0x1c],BP */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[5]));  /* 005c0a99 MOV word ptr [ESP + 0x1e],BP */
    c->r[1] = c->r[3];  /* 005c0a9e MOV ECX,EBX */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 005c0aa0 MOV byte ptr [ESP + 0x28],0x1 */
    {   /* 005c0aa5 CALL 0x47dc10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0aaau);
        recomp_call(c, 0x47dc10u);
    }
    c->eip = 0x5c0aa5u; recomp_jump(c, 0x5c0aaau); return;
}
__attribute__((noinline)) void fn_005c0aaa(X86 *RECOMP_CTX c) {
    {   /* 005c0aaa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0aab CALL 0x4b30d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0ab0u);
        recomp_call(c, 0x4b30d0u);
    }
    c->eip = 0x5c0aabu; recomp_jump(c, 0x5c0ab0u); return;
}
__attribute__((noinline)) void fn_005c0ab0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 005c0ab0 MOV dword ptr [ESI + 0x4c],EAX */
    c->r[2] = rd32(0xad5690u);  /* 005c0ab3 MOV EDX,dword ptr [0xad5690] */
    {   /* 005c0ab9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0aba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 005c0abb LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 005c0abf PUSH 0xa29c88 */
        uint32_t v_ = 0xa29c88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0ac4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0ac5 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0acau);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x5c0ac5u; recomp_jump(c, 0x5c0acau); return;
}
__attribute__((noinline)) void fn_005c0aca(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 005c0aca MOV EBX,dword ptr [ESP + 0x2c] */
    {   /* 005c0ace ADD ESP,0x14 */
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
    {   /* 005c0ad1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0ad2 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0ad7 MOV ECX,EDI */
    {   /* 005c0ad9 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0adeu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5c0ad9u; recomp_jump(c, 0x5c0adeu); return;
}
__attribute__((noinline)) void fn_005c0ade(X86 *RECOMP_CTX c) {
    {   /* 005c0ade PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0ae0 MOV ECX,ESI */
    {   /* 005c0ae2 CALL 0x5bff10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0ae7u);
        recomp_call(c, 0x5bff10u);
    }
    c->eip = 0x5c0ae2u; recomp_jump(c, 0x5c0ae7u); return;
}
__attribute__((noinline)) void fn_005c0ae7(X86 *RECOMP_CTX c) {
    {   /* 005c0ae7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0ae8 MOV ECX,ESI */
    {   /* 005c0aea CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0aefu);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5c0aeau; recomp_jump(c, 0x5c0aefu); return;
}
__attribute__((noinline)) void fn_005c0aef(X86 *RECOMP_CTX c) {
    {   /* 005c0aef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0af0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0af5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c0af0u; recomp_jump(c, 0x5c0af5u); return;
}
__attribute__((noinline)) void fn_005c0af5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005c0af5 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005c0af9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0afa CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0affu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c0afau; recomp_jump(c, 0x5c0affu); return;
}
__attribute__((noinline)) void fn_005c0aff(X86 *RECOMP_CTX c) {
    {   /* 005c0aff ADD ESP,0x8 */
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
    c->eip = 0x5c0affu; recomp_jump(c, 0x5c0b02u); return;
}
__attribute__((noinline)) void fn_005c0b02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005c0b02 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = c->r[7];  /* 005c0b06 MOV EAX,EDI */
    {   /* 005c0b08 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005c0b09 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c0b0a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005c0b0b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005c0b0c MOV dword ptr FS:[0x0],ECX */
    {   /* 005c0b13 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005c0b16 RET */
}
__attribute__((noinline)) void fn_005c0b20(X86 *RECOMP_CTX c) {
    {   /* 005c0b20 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 005c0b21 MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 005c0b25 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c0b27u; recomp_jump(c, 0x5c0b2du); return; }  /* 005c0b27 JNE 0x5c0b2d */
    c->eip = 0x5c0b27u; recomp_jump(c, 0x5c0b29u); return;
}
__attribute__((noinline)) void fn_005c0b29(X86 *RECOMP_CTX c) {
    {   /* 005c0b29 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c0b2b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005c0b2c RET */
}
__attribute__((noinline)) void fn_005c0b2d(X86 *RECOMP_CTX c) {
    {   /* 005c0b2d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b2e CALL 0x5bfb40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0b33u);
        recomp_call(c, 0x5bfb40u);
    }
    c->eip = 0x5c0b2eu; recomp_jump(c, 0x5c0b33u); return;
}
__attribute__((noinline)) void fn_005c0b33(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005c0b33 MOV EBX,EAX */
    {   /* 005c0b35 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0b37u; recomp_jump(c, 0x5c0bc5u); return; }  /* 005c0b37 JE 0x5c0bc5 */
    c->eip = 0x5c0b37u; recomp_jump(c, 0x5c0b3du); return;
}
__attribute__((noinline)) void fn_005c0b3d(X86 *RECOMP_CTX c) {
    {   /* 005c0b3d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b3e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b40 PUSH 0xabf944 */
        uint32_t v_ = 0xabf944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b45 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b4a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005c0b4c MOV ECX,EBX */
    {   /* 005c0b4e CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0b53u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5c0b4eu; recomp_jump(c, 0x5c0b53u); return;
}
__attribute__((noinline)) void fn_005c0b53(X86 *RECOMP_CTX c) {
    {   /* 005c0b53 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b54 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0b59u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c0b54u; recomp_jump(c, 0x5c0b59u); return;
}
__attribute__((noinline)) void fn_005c0b59(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005c0b59 MOV ESI,EAX */
    {   /* 005c0b5b ADD ESP,0x14 */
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
    {   /* 005c0b5e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0b60u; recomp_jump(c, 0x5c0bc4u); return; }  /* 005c0b60 JE 0x5c0bc4 */
    c->eip = 0x5c0b60u; recomp_jump(c, 0x5c0b62u); return;
}
__attribute__((noinline)) void fn_005c0b62(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[7]));  /* 005c0b62 MOV dword ptr [ESI + 0x48],EDI */
    c->r[0] = rd32(0xad51a8u);  /* 005c0b65 MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 005c0b6a MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 005c0b6d CALL 0x6929d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0b72u);
        recomp_call(c, 0x6929d0u);
    }
    c->eip = 0x5c0b6du; recomp_jump(c, 0x5c0b72u); return;
}
__attribute__((noinline)) void fn_005c0b72(X86 *RECOMP_CTX c) {
    {   /* 005c0b72 PUSH 0xb */
        uint32_t v_ = 0xbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b74 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b76 CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0b7bu);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x5c0b76u; recomp_jump(c, 0x5c0b7bu); return;
}
__attribute__((noinline)) void fn_005c0b7b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c0b7b MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[7]);  /* 005c0b81 MOV EDX,dword ptr [EDI] */
    {   /* 005c0b83 ADD ESP,0x8 */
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
    {   /* 005c0b86 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b88 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b8a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b8c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0b8e MOV ECX,EDI */
    {   /* 005c0b90 CALL dword ptr [EDX + 0xdc] */
        uint32_t t_ = rd32((c->r[2] + 0xdcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5c0b96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c0b90u; recomp_jump(c, 0x5c0b96u); return;
}
__attribute__((noinline)) void fn_005c0b96(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005c0b96 FSTP ST0 */
    {   /* 005c0b98 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0b9d PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005c0ba2 MOV ECX,EBX */
    {   /* 005c0ba4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0ba9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c0ba4u; recomp_jump(c, 0x5c0ba9u); return;
}
__attribute__((noinline)) void fn_005c0ba9(X86 *RECOMP_CTX c) {
    {   /* 005c0ba9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0bab MOV ECX,ESI */
    {   /* 005c0bad CALL 0x5bfe50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0bb2u);
        recomp_call(c, 0x5bfe50u);
    }
    c->eip = 0x5c0badu; recomp_jump(c, 0x5c0bb2u); return;
}
__attribute__((noinline)) void fn_005c0bb2(X86 *RECOMP_CTX c) {
    {   /* 005c0bb2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0bb4 MOV ECX,ESI */
    {   /* 005c0bb6 CALL 0x5bff10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0bbbu);
        recomp_call(c, 0x5bff10u);
    }
    c->eip = 0x5c0bb6u; recomp_jump(c, 0x5c0bbbu); return;
}
__attribute__((noinline)) void fn_005c0bbb(X86 *RECOMP_CTX c) {
    {   /* 005c0bbb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0bbd MOV ECX,ESI */
    {   /* 005c0bbf CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0bc4u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5c0bbfu; recomp_jump(c, 0x5c0bc4u); return;
}
__attribute__((noinline)) void fn_005c0bc4(X86 *RECOMP_CTX c) {
    {   /* 005c0bc4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5c0bc4u; recomp_jump(c, 0x5c0bc5u); return;
}
__attribute__((noinline)) void fn_005c0bc5(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 005c0bc5 MOV EAX,EBX */
    {   /* 005c0bc7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005c0bc8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005c0bc9 RET */
}
__attribute__((noinline)) void fn_005c0bd0(X86 *RECOMP_CTX c) {
    {   /* 005c0bd0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0bd2 PUSH 0x9838be */
        uint32_t v_ = 0x9838beu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 005c0bd7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 005c0bdd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 005c0bde MOV dword ptr FS:[0x0],ESP */
    {   /* 005c0be5 SUB ESP,0x140 */
        uint32_t a_ = c->r[4], b_ = 0x140u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad3404u);  /* 005c0beb MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x13cu), (uint32_t)(c->r[0]));  /* 005c0bf0 MOV dword ptr [ESP + 0x13c],EAX */
    c->r[0] = rd32((c->r[4] + 0x150u));  /* 005c0bf7 MOV EAX,dword ptr [ESP + 0x150] */
    {   /* 005c0bfe CMP EAX,0x3 */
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
    {   /* 005c0c01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005c0c02 MOV ESI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 005c0c04 MOV dword ptr [ESP + 0xc],ESI */
    if (!c->eflags_zf) { c->eip = 0x5c0c08u; recomp_jump(c, 0x5c0c1eu); return; }  /* 005c0c08 JNE 0x5c0c1e */
    c->eip = 0x5c0c08u; recomp_jump(c, 0x5c0c0au); return;
}
__attribute__((noinline)) void fn_005c0c0a(X86 *RECOMP_CTX c) {
    {   /* 005c0c0a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0c0c CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0c11u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5c0c0cu; recomp_jump(c, 0x5c0c11u); return;
}
__attribute__((noinline)) void fn_005c0c11(X86 *RECOMP_CTX c) {
    {   /* 005c0c11 ADD ESP,0x4 */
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
    {   /* 005c0c14 CALL 0x5bf680 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0c19u);
        recomp_call(c, 0x5bf680u);
    }
    c->eip = 0x5c0c14u; recomp_jump(c, 0x5c0c19u); return;
}
__attribute__((noinline)) void fn_005c0c19(X86 *RECOMP_CTX c) {
    c->eip = 0x5c0c19u; recomp_jump(c, 0x5c1094u); return;  /* 005c0c19 JMP 0x5c1094 */
}
__attribute__((noinline)) void fn_005c0c1e(X86 *RECOMP_CTX c) {
    {   /* 005c0c1e CMP EAX,0x33 */
        uint32_t a_ = c->r[0], b_ = 0x33u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5c0c21u; recomp_jump(c, 0x5c1094u); return; }  /* 005c0c21 JL 0x5c1094 */
    c->eip = 0x5c0c21u; recomp_jump(c, 0x5c0c27u); return;
}
__attribute__((noinline)) void fn_005c0c27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x158u));  /* 005c0c27 MOV ECX,dword ptr [ESP + 0x158] */
    {   /* 005c0c2e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0c2f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0c31 PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0c36 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0c3bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c0c36u; recomp_jump(c, 0x5c0c3bu); return;
}
__attribute__((noinline)) void fn_005c0c3b(X86 *RECOMP_CTX c) {
    {   /* 005c0c3b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0c40u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c0c3bu; recomp_jump(c, 0x5c0c40u); return;
}
__attribute__((noinline)) void fn_005c0c40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c0c40 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c0c46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0c47 CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0c4cu);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x5c0c47u; recomp_jump(c, 0x5c0c4cu); return;
}
__attribute__((noinline)) void fn_005c0c4c(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005c0c4c MOV EBP,EAX */
    {   /* 005c0c4e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[5]));  /* 005c0c50 MOV dword ptr [ESP + 0xc],EBP */
    if (c->eflags_zf) { c->eip = 0x5c0c54u; recomp_jump(c, 0x5c1093u); return; }  /* 005c0c54 JE 0x5c1093 */
    c->eip = 0x5c0c54u; recomp_jump(c, 0x5c0c5au); return;
}
__attribute__((noinline)) void fn_005c0c5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 005c0c5a MOV EAX,dword ptr [ESI + 0x38] */
    c->r[6] = rd32((c->r[0] + 0x38u));  /* 005c0c5d MOV ESI,dword ptr [EAX + 0x38] */
    {   /* 005c0c60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0c61 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0c62 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c0c64 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c0c66 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0c68u; recomp_jump(c, 0x5c0d48u); return; }  /* 005c0c68 JE 0x5c0d48 */
    c->eip = 0x5c0c68u; recomp_jump(c, 0x5c0c6eu); return;
}
__attribute__((noinline)) void fn_005c0c6e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 005c0c6e MOV EDI,EDI */
    c->eip = 0x5c0c6eu; recomp_jump(c, 0x5c0c70u); return;
}
__attribute__((noinline)) void fn_005c0c70(X86 *RECOMP_CTX c) {
    {   /* 005c0c70 CMP EDI,dword ptr [ESP + 0x164] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x164u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0c77u; recomp_jump(c, 0x5c0ca7u); return; }  /* 005c0c77 JE 0x5c0ca7 */
    c->eip = 0x5c0c77u; recomp_jump(c, 0x5c0c79u); return;
}
__attribute__((noinline)) void fn_005c0c79(X86 *RECOMP_CTX c) {
    {   /* 005c0c79 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0c7bu; recomp_jump(c, 0x5c0c9au); return; }  /* 005c0c7b JE 0x5c0c9a */
    c->eip = 0x5c0c7bu; recomp_jump(c, 0x5c0c7du); return;
}
__attribute__((noinline)) void fn_005c0c7d(X86 *RECOMP_CTX c) {
    {   /* 005c0c7d PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0c82 MOV ECX,EDI */
    {   /* 005c0c84 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0c89u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c0c84u; recomp_jump(c, 0x5c0c89u); return;
}
__attribute__((noinline)) void fn_005c0c89(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005c0c89 FLD float ptr [0x9eb4e0] */
    {   /* 005c0c8f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c0c91 FNSTSW AX */
    {   /* 005c0c93 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5c0c96u; recomp_jump(c, 0x5c0c9au); return; }  /* 005c0c96 JNP 0x5c0c9a */
    c->eip = 0x5c0c96u; recomp_jump(c, 0x5c0c98u); return;
}
__attribute__((noinline)) void fn_005c0c98(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 005c0c98 MOV EBX,EDI */
    c->eip = 0x5c0c98u; recomp_jump(c, 0x5c0c9au); return;
}
__attribute__((noinline)) void fn_005c0c9a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 005c0c9a MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 005c0c9d LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 005c0ca0 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 005c0ca3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c0ca5u; recomp_jump(c, 0x5c0c70u); return; }  /* 005c0ca5 JNE 0x5c0c70 */
    c->eip = 0x5c0ca5u; recomp_jump(c, 0x5c0ca7u); return;
}
__attribute__((noinline)) void fn_005c0ca7(X86 *RECOMP_CTX c) {
    {   /* 005c0ca7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0ca9u; recomp_jump(c, 0x5c0d48u); return; }  /* 005c0ca9 JE 0x5c0d48 */
    c->eip = 0x5c0ca9u; recomp_jump(c, 0x5c0cafu); return;
}
__attribute__((noinline)) void fn_005c0caf(X86 *RECOMP_CTX c) {
    {   /* 005c0caf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0cb1u; recomp_jump(c, 0x5c0cfcu); return; }  /* 005c0cb1 JE 0x5c0cfc */
    c->eip = 0x5c0cb1u; recomp_jump(c, 0x5c0cb3u); return;
}
__attribute__((noinline)) void fn_005c0cb3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 005c0cb3 MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = (c->r[6] + 0x8u);  /* 005c0cb6 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 005c0cb9 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 005c0cbc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0cbeu; recomp_jump(c, 0x5c0cdbu); return; }  /* 005c0cbe JE 0x5c0cdb */
    c->eip = 0x5c0cbeu; recomp_jump(c, 0x5c0cc0u); return;
}
__attribute__((noinline)) void fn_005c0cc0(X86 *RECOMP_CTX c) {
    {   /* 005c0cc0 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0cc5 MOV ECX,EDI */
    {   /* 005c0cc7 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0cccu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c0cc7u; recomp_jump(c, 0x5c0cccu); return;
}
__attribute__((noinline)) void fn_005c0ccc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005c0ccc FLD float ptr [0x9eb4e0] */
    {   /* 005c0cd2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c0cd4 FNSTSW AX */
    {   /* 005c0cd6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5c0cd9u; recomp_jump(c, 0x5c0cb3u); return; }  /* 005c0cd9 JNP 0x5c0cb3 */
    c->eip = 0x5c0cd9u; recomp_jump(c, 0x5c0cdbu); return;
}
__attribute__((noinline)) void fn_005c0cdb(X86 *RECOMP_CTX c) {
    {   /* 005c0cdb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0cddu; recomp_jump(c, 0x5c0d48u); return; }  /* 005c0cdd JE 0x5c0d48 */
    c->eip = 0x5c0cddu; recomp_jump(c, 0x5c0cdfu); return;
}
__attribute__((noinline)) void fn_005c0cdf(X86 *RECOMP_CTX c) {
    {   /* 005c0cdf PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0ce4 MOV ECX,EDI */
    {   /* 005c0ce6 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0cebu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c0ce6u; recomp_jump(c, 0x5c0cebu); return;
}
__attribute__((noinline)) void fn_005c0ceb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 005c0ceb FLD float ptr [0x9eb4e0] */
    {   /* 005c0cf1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c0cf3 FNSTSW AX */
    {   /* 005c0cf5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5c0cf8u; recomp_jump(c, 0x5c0d48u); return; }  /* 005c0cf8 JNP 0x5c0d48 */
    c->eip = 0x5c0cf8u; recomp_jump(c, 0x5c0cfau); return;
}
__attribute__((noinline)) void fn_005c0cfa(X86 *RECOMP_CTX c) {
    c->eip = 0x5c0cfau; recomp_jump(c, 0x5c0cfeu); return;  /* 005c0cfa JMP 0x5c0cfe */
}
__attribute__((noinline)) void fn_005c0cfc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[3];  /* 005c0cfc MOV EDI,EBX */
    c->eip = 0x5c0cfcu; recomp_jump(c, 0x5c0cfeu); return;
}
__attribute__((noinline)) void fn_005c0cfe(X86 *RECOMP_CTX c) {
    {   /* 005c0cfe TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0d00u; recomp_jump(c, 0x5c0d48u); return; }  /* 005c0d00 JE 0x5c0d48 */
    c->eip = 0x5c0d00u; recomp_jump(c, 0x5c0d02u); return;
}
__attribute__((noinline)) void fn_005c0d02(X86 *RECOMP_CTX c) {
    {   /* 005c0d02 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0d04 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0d06 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0d0bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5c0d06u; recomp_jump(c, 0x5c0d0bu); return;
}
__attribute__((noinline)) void fn_005c0d0b(X86 *RECOMP_CTX c) {
    {   /* 005c0d0b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0d0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0d0f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0d14u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5c0d0fu; recomp_jump(c, 0x5c0d14u); return;
}
__attribute__((noinline)) void fn_005c0d14(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8cu));  /* 005c0d14 MOV EDX,dword ptr [EAX + 0x8c] */
    {   /* 005c0d1a ADD EAX,0x8c */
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
    {   /* 005c0d1f INC EDX */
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
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 005c0d20 MOV dword ptr [EAX],EDX */
    c->r[0] = c->r[2];  /* 005c0d22 MOV EAX,EDX */
    {   /* 005c0d24 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 005c0d26 MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 005c0d2a FILD dword ptr [ESP + 0x20] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5c0d2eu; recomp_jump(c, 0x5c0d36u); return; }  /* 005c0d2e JGE 0x5c0d36 */
    c->eip = 0x5c0d2eu; recomp_jump(c, 0x5c0d30u); return;
}
__attribute__((noinline)) void fn_005c0d30(X86 *RECOMP_CTX c) {
    {   /* 005c0d30 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x5c0d30u; recomp_jump(c, 0x5c0d36u); return;
}
__attribute__((noinline)) void fn_005c0d36(X86 *RECOMP_CTX c) {
    {   /* 005c0d36 ADD ESP,0xc */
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
    {   /* 005c0d39 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0d3c PUSH 0xff0 */
        uint32_t v_ = 0xff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0d41 MOV ECX,EDI */
    {   /* 005c0d43 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0d48u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c0d43u; recomp_jump(c, 0x5c0d48u); return;
}
__attribute__((noinline)) void fn_005c0d48(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005c0d48 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[0] + 0x44u));  /* 005c0d4c MOV ECX,dword ptr [EAX + 0x44] */
    {   /* 005c0d4f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0d51u; recomp_jump(c, 0x5c0f95u); return; }  /* 005c0d51 JE 0x5c0f95 */
    c->eip = 0x5c0d51u; recomp_jump(c, 0x5c0d57u); return;
}
__attribute__((noinline)) void fn_005c0d57(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 005c0d57 MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32(c->r[0]);  /* 005c0d5a MOV ECX,dword ptr [EAX] */
    {   /* 005c0d5c CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0d61u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x5c0d5cu; recomp_jump(c, 0x5c0d61u); return;
}
__attribute__((noinline)) void fn_005c0d61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c0d61 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c0d67 ADD ECX,0x44 */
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
    c->r[3] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 005c0d6a MOVSX EBX,AX */
    {   /* 005c0d6d CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0d72u);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5c0d6du; recomp_jump(c, 0x5c0d72u); return;
}
__attribute__((noinline)) void fn_005c0d72(X86 *RECOMP_CTX c) {
    {   /* 005c0d72 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c0d74 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0d75 PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0d7a PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005c0d7f MOV EDI,EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 005c0d81 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 005c0d84 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0d85 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0d86 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0d8bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c0d86u; recomp_jump(c, 0x5c0d8bu); return;
}
__attribute__((noinline)) void fn_005c0d8b(X86 *RECOMP_CTX c) {
    {   /* 005c0d8b ADD ESP,0x14 */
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
    {   /* 005c0d8e CMP EAX,ESI */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7fffffffu));  /* 005c0d90 MOV dword ptr [ESP + 0x10],0x7fffffff */
    if (c->eflags_zf) { c->eip = 0x5c0d98u; recomp_jump(c, 0x5c0da2u); return; }  /* 005c0d98 JE 0x5c0da2 */
    c->eip = 0x5c0d98u; recomp_jump(c, 0x5c0d9au); return;
}
__attribute__((noinline)) void fn_005c0d9a(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 005c0d9a MOVZX ECX,word ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 005c0d9e MOV dword ptr [ESP + 0x10],ECX */
    c->eip = 0x5c0d9eu; recomp_jump(c, 0x5c0da2u); return;
}
__attribute__((noinline)) void fn_005c0da2(X86 *RECOMP_CTX c) {
    {   /* 005c0da2 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0da4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0da9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x5c0da4u; recomp_jump(c, 0x5c0da9u); return;
}
__attribute__((noinline)) void fn_005c0da9(X86 *RECOMP_CTX c) {
    {   /* 005c0da9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005c0dac MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 005c0db0 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x158u), (uint32_t)(c->r[6]));  /* 005c0db2 MOV dword ptr [ESP + 0x158],ESI */
    if (c->eflags_zf) { c->eip = 0x5c0db9u; recomp_jump(c, 0x5c0dc4u); return; }  /* 005c0db9 JE 0x5c0dc4 */
    c->eip = 0x5c0db9u; recomp_jump(c, 0x5c0dbbu); return;
}
__attribute__((noinline)) void fn_005c0dbb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005c0dbb MOV ECX,EAX */
    {   /* 005c0dbd CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0dc2u);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x5c0dbdu; recomp_jump(c, 0x5c0dc2u); return;
}
__attribute__((noinline)) void fn_005c0dc2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005c0dc2 MOV ESI,EAX */
    c->eip = 0x5c0dc2u; recomp_jump(c, 0x5c0dc4u); return;
}
__attribute__((noinline)) void fn_005c0dc4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 005c0dc4 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 005c0dc7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0dc9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0dcb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0dcc MOV ECX,EDI */
    wr32((c->r[4] + 0x164u), (uint32_t)(0xffffffffu));  /* 005c0dce MOV dword ptr [ESP + 0x164],0xffffffff */
    {   /* 005c0dd9 CALL 0x47f4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0ddeu);
        recomp_call(c, 0x47f4c0u);
    }
    c->eip = 0x5c0dd9u; recomp_jump(c, 0x5c0ddeu); return;
}
__attribute__((noinline)) void fn_005c0dde(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005c0dde MOV EDX,dword ptr [ESP + 0x14] */
    c->r[5] = c->r[0];  /* 005c0de2 MOV EBP,EAX */
    c->r[0] = rd32(c->r[2]);  /* 005c0de4 MOV EAX,dword ptr [EDX] */
    c->r[7] = rd32(c->r[0]);  /* 005c0de6 MOV EDI,dword ptr [EAX] */
    c->r[1] = c->r[7];  /* 005c0de8 MOV ECX,EDI */
    {   /* 005c0dea CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0defu);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x5c0deau; recomp_jump(c, 0x5c0defu); return;
}
__attribute__((noinline)) void fn_005c0def(X86 *RECOMP_CTX c) {
    {   /* 005c0def CMP AX,0x1 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c0df3u; recomp_jump(c, 0x5c0e05u); return; }  /* 005c0df3 JNE 0x5c0e05 */
    c->eip = 0x5c0df3u; recomp_jump(c, 0x5c0df5u); return;
}
__attribute__((noinline)) void fn_005c0df5(X86 *RECOMP_CTX c) {
    {   /* 005c0df5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0df7u; recomp_jump(c, 0x5c0e01u); return; }  /* 005c0df7 JE 0x5c0e01 */
    c->eip = 0x5c0df7u; recomp_jump(c, 0x5c0df9u); return;
}
__attribute__((noinline)) void fn_005c0df9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005c0df9 MOV EDX,dword ptr [ESI] */
    {   /* 005c0dfb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0dfd MOV ECX,ESI */
    {   /* 005c0dff CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c0dffu; recomp_jump(c, 0x5c0e01u); return;
}
__attribute__((noinline)) void fn_005c0e01(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 005c0e01 MOV ESI,EDI */
    c->eip = 0x5c0e03u; recomp_jump(c, 0x5c0e1eu); return;  /* 005c0e03 JMP 0x5c0e1e */
}
__attribute__((noinline)) void fn_005c0e05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005c0e05 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32(c->r[0]);  /* 005c0e09 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32(c->r[1]);  /* 005c0e0b MOV EDX,dword ptr [ECX] */
    {   /* 005c0e0d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0e0e MOV ECX,ESI */
    {   /* 005c0e10 CALL 0x426ce0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e15u);
        recomp_call(c, 0x426ce0u);
    }
    c->eip = 0x5c0e10u; recomp_jump(c, 0x5c0e15u); return;
}
__attribute__((noinline)) void fn_005c0e15(X86 *RECOMP_CTX c) {
    {   /* 005c0e15 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0e17 MOV ECX,ESI */
    {   /* 005c0e19 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e1eu);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x5c0e19u; recomp_jump(c, 0x5c0e1eu); return;
}
__attribute__((noinline)) void fn_005c0e1e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c0e1e MOV ECX,EDI */
    {   /* 005c0e20 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e25u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x5c0e20u; recomp_jump(c, 0x5c0e25u); return;
}
__attribute__((noinline)) void fn_005c0e25(X86 *RECOMP_CTX c) {
    {   /* 005c0e25 CMP AX,0x1 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5c0e29u; recomp_jump(c, 0x5c0e34u); return; }  /* 005c0e29 JLE 0x5c0e34 */
    c->eip = 0x5c0e29u; recomp_jump(c, 0x5c0e2bu); return;
}
__attribute__((noinline)) void fn_005c0e2b(X86 *RECOMP_CTX c) {
    {   /* 005c0e2b DEC EBX */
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
    {   /* 005c0e2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c0e2d MOV ECX,EDI */
    {   /* 005c0e2f CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e34u);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x5c0e2fu; recomp_jump(c, 0x5c0e34u); return;
}
__attribute__((noinline)) void fn_005c0e34(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 005c0e34 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 005c0e38 CALL 0x47d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e3du);
        recomp_call(c, 0x47d9f0u);
    }
    c->eip = 0x5c0e38u; recomp_jump(c, 0x5c0e3du); return;
}
__attribute__((noinline)) void fn_005c0e3d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005c0e3d MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005c0e41 FIADD dword ptr [EAX + 0x4c] */
        double v_ = (double)(int32_t)rd32((c->r[0] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c0e44 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0e45 MOV ECX,ESI */
    {   /* 005c0e47 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0e4a CALL 0x41d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e4fu);
        recomp_call(c, 0x41d8e0u);
    }
    c->eip = 0x5c0e4au; recomp_jump(c, 0x5c0e4fu); return;
}
__attribute__((noinline)) void fn_005c0e4f(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005c0e4f FILD dword ptr [ESP + 0x10] */
    c->r[1] = c->r[6];  /* 005c0e53 MOV ECX,ESI */
    {   /* 005c0e55 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0e59 CALL 0x41d3b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e5eu);
        recomp_call(c, 0x41d3b0u);
    }
    c->eip = 0x5c0e59u; recomp_jump(c, 0x5c0e5eu); return;
}
__attribute__((noinline)) void fn_005c0e5e(X86 *RECOMP_CTX c) {
    {   /* 005c0e5e FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c0e62 FNSTSW AX */
    {   /* 005c0e64 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c0e67u; recomp_jump(c, 0x5c0e90u); return; }  /* 005c0e67 JNE 0x5c0e90 */
    c->eip = 0x5c0e67u; recomp_jump(c, 0x5c0e69u); return;
}
__attribute__((noinline)) void fn_005c0e69(X86 *RECOMP_CTX c) {
    {   /* 005c0e69 PUSH 0x2e */
        uint32_t v_ = 0x2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0e6b MOV ECX,ESI */
    {   /* 005c0e6d CALL 0x41cc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e72u);
        recomp_call(c, 0x41cc60u);
    }
    c->eip = 0x5c0e6du; recomp_jump(c, 0x5c0e72u); return;
}
__attribute__((noinline)) void fn_005c0e72(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005c0e72 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005c0e75 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c0e77u; recomp_jump(c, 0x5c0eb5u); return; }  /* 005c0e77 JNE 0x5c0eb5 */
    c->eip = 0x5c0e77u; recomp_jump(c, 0x5c0e79u); return;
}
__attribute__((noinline)) void fn_005c0e79(X86 *RECOMP_CTX c) {
    {   /* 005c0e79 CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x5c0e7bu; recomp_jump(c, 0x5c0e86u); return; }  /* 005c0e7b JNE 0x5c0e86 */
    c->eip = 0x5c0e7bu; recomp_jump(c, 0x5c0e7du); return;
}
__attribute__((noinline)) void fn_005c0e7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 005c0e7d MOV ECX,dword ptr [EBP] */
    {   /* 005c0e80 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0e81 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e86u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x5c0e81u; recomp_jump(c, 0x5c0e86u); return;
}
__attribute__((noinline)) void fn_005c0e86(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005c0e86 MOV EDX,dword ptr [ESI] */
    {   /* 005c0e88 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0e8a MOV ECX,ESI */
    {   /* 005c0e8c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e8eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c0e8cu; recomp_jump(c, 0x5c0e8eu); return;
}
__attribute__((noinline)) void fn_005c0e8e(X86 *RECOMP_CTX c) {
    c->eip = 0x5c0e8eu; recomp_jump(c, 0x5c0ee6u); return;  /* 005c0e8e JMP 0x5c0ee6 */
}
__attribute__((noinline)) void fn_005c0e90(X86 *RECOMP_CTX c) {
    {   /* 005c0e90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0e92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0e94 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0e99u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5c0e94u; recomp_jump(c, 0x5c0e99u); return;
}
__attribute__((noinline)) void fn_005c0e99(X86 *RECOMP_CTX c) {
    {   /* 005c0e99 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0e9b CALL 0x5895b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0ea0u);
        recomp_call(c, 0x5895b0u);
    }
    c->eip = 0x5c0e9bu; recomp_jump(c, 0x5c0ea0u); return;
}
__attribute__((noinline)) void fn_005c0ea0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x170u));  /* 005c0ea0 MOV ECX,dword ptr [ESP + 0x170] */
    {   /* 005c0ea7 ADD ESP,0xc */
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
    {   /* 005c0eaa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0eab PUSH 0xff0 */
        uint32_t v_ = 0xff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0eb0 CALL 0x570330 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0eb5u);
        recomp_call(c, 0x570330u);
    }
    c->eip = 0x5c0eb0u; recomp_jump(c, 0x5c0eb5u); return;
}
__attribute__((noinline)) void fn_005c0eb5(X86 *RECOMP_CTX c) {
    {   /* 005c0eb5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0eb7u; recomp_jump(c, 0x5c0ee6u); return; }  /* 005c0eb7 JE 0x5c0ee6 */
    c->eip = 0x5c0eb7u; recomp_jump(c, 0x5c0eb9u); return;
}
__attribute__((noinline)) void fn_005c0eb9(X86 *RECOMP_CTX c) {
    {   /* 005c0eb9 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x5c0ebbu; recomp_jump(c, 0x5c0ee6u); return; }  /* 005c0ebb JE 0x5c0ee6 */
    c->eip = 0x5c0ebbu; recomp_jump(c, 0x5c0ebdu); return;
}
__attribute__((noinline)) void fn_005c0ebd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 005c0ebd MOV EDI,dword ptr [EBP] */
    {   /* 005c0ec0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0ec2u; recomp_jump(c, 0x5c0eddu); return; }  /* 005c0ec2 JE 0x5c0edd */
    c->eip = 0x5c0ec2u; recomp_jump(c, 0x5c0ec4u); return;
}
__attribute__((noinline)) void fn_005c0ec4(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[7]);  /* 005c0ec4 MOV EBX,dword ptr [EDI] */
    {   /* 005c0ec6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0ec8u; recomp_jump(c, 0x5c0eddu); return; }  /* 005c0ec8 JE 0x5c0edd */
    c->eip = 0x5c0ec8u; recomp_jump(c, 0x5c0ecau); return;
}
__attribute__((noinline)) void fn_005c0eca(X86 *RECOMP_CTX c) {
    {   /* 005c0eca PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005c0ecb MOV ECX,EBX */
    {   /* 005c0ecd CALL 0x41d060 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0ed2u);
        recomp_call(c, 0x41d060u);
    }
    c->eip = 0x5c0ecdu; recomp_jump(c, 0x5c0ed2u); return;
}
__attribute__((noinline)) void fn_005c0ed2(X86 *RECOMP_CTX c) {
    {   /* 005c0ed2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0ed4u; recomp_jump(c, 0x5c0f29u); return; }  /* 005c0ed4 JE 0x5c0f29 */
    c->eip = 0x5c0ed4u; recomp_jump(c, 0x5c0ed6u); return;
}
__attribute__((noinline)) void fn_005c0ed6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 005c0ed6 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 005c0ed9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c0edbu; recomp_jump(c, 0x5c0ec4u); return; }  /* 005c0edb JNE 0x5c0ec4 */
    c->eip = 0x5c0edbu; recomp_jump(c, 0x5c0eddu); return;
}
__attribute__((noinline)) void fn_005c0edd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 005c0edd MOV ECX,dword ptr [EBP] */
    {   /* 005c0ee0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0ee1 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0ee6u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x5c0ee1u; recomp_jump(c, 0x5c0ee6u); return;
}
__attribute__((noinline)) void fn_005c0ee6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 005c0ee6 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 005c0eea MOV EDX,dword ptr [ESI + 0x44] */
    c->r[1] = rd32(c->r[2]);  /* 005c0eed MOV ECX,dword ptr [EDX] */
    {   /* 005c0eef XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c0ef1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0ef3u; recomp_jump(c, 0x5c0ef7u); return; }  /* 005c0ef3 JE 0x5c0ef7 */
    c->eip = 0x5c0ef3u; recomp_jump(c, 0x5c0ef5u); return;
}
__attribute__((noinline)) void fn_005c0ef5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 005c0ef5 MOV EAX,dword ptr [ECX] */
    c->eip = 0x5c0ef5u; recomp_jump(c, 0x5c0ef7u); return;
}
__attribute__((noinline)) void fn_005c0ef7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 005c0ef7 MOV EDX,dword ptr [EDX + 0x8] */
    {   /* 005c0efa CMP EDX,dword ptr [0xadb4b4] */
        uint32_t a_ = c->r[2], b_ = rd32(0xadb4b4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0f00u; recomp_jump(c, 0x5c0f3bu); return; }  /* 005c0f00 JE 0x5c0f3b */
    c->eip = 0x5c0f00u; recomp_jump(c, 0x5c0f02u); return;
}
__attribute__((noinline)) void fn_005c0f02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c0f02 MOV ECX,dword ptr [0xad51d4] */
    c->r[7] = rd32(c->r[1]);  /* 005c0f08 MOV EDI,dword ptr [ECX] */
    {   /* 005c0f0a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f0c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f0e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f14 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f16 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f18 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f1b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f1c CALL dword ptr [EDI + 0x100] */
        uint32_t t_ = rd32((c->r[7] + 0x100u));
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c0f1cu; recomp_jump(c, 0x5c0f22u); return;
}
__attribute__((noinline)) void fn_005c0f22(X86 *RECOMP_CTX c) {
    {   /* 005c0f22 CALL 0x5b2d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f27u);
        recomp_call(c, 0x5b2d00u);
    }
    c->eip = 0x5c0f22u; recomp_jump(c, 0x5c0f27u); return;
}
__attribute__((noinline)) void fn_005c0f27(X86 *RECOMP_CTX c) {
    c->eip = 0x5c0f27u; recomp_jump(c, 0x5c0f46u); return;  /* 005c0f27 JMP 0x5c0f46 */
}
__attribute__((noinline)) void fn_005c0f29(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005c0f29 MOV ECX,EBX */
    {   /* 005c0f2b CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f30u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x5c0f2bu; recomp_jump(c, 0x5c0f30u); return;
}
__attribute__((noinline)) void fn_005c0f30(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005c0f30 MOV ECX,EBX */
    {   /* 005c0f32 INC EAX */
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
    {   /* 005c0f33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f34 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f39u);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x5c0f34u; recomp_jump(c, 0x5c0f39u); return;
}
__attribute__((noinline)) void fn_005c0f39(X86 *RECOMP_CTX c) {
    c->eip = 0x5c0f39u; recomp_jump(c, 0x5c0ee6u); return;  /* 005c0f39 JMP 0x5c0ee6 */
}
__attribute__((noinline)) void fn_005c0f3b(X86 *RECOMP_CTX c) {
    {   /* 005c0f3b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0f3du; recomp_jump(c, 0x5c0f46u); return; }  /* 005c0f3d JE 0x5c0f46 */
    c->eip = 0x5c0f3du; recomp_jump(c, 0x5c0f3fu); return;
}
__attribute__((noinline)) void fn_005c0f3f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005c0f3f MOV ECX,EAX */
    {   /* 005c0f41 CALL 0x41e020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f46u);
        recomp_call(c, 0x41e020u);
    }
    c->eip = 0x5c0f41u; recomp_jump(c, 0x5c0f46u); return;
}
__attribute__((noinline)) void fn_005c0f46(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c0f46 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c0f4c CALL 0x64b0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f51u);
        recomp_call(c, 0x64b0e0u);
    }
    c->eip = 0x5c0f4cu; recomp_jump(c, 0x5c0f51u); return;
}
__attribute__((noinline)) void fn_005c0f51(X86 *RECOMP_CTX c) {
    {   /* 005c0f51 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f53 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f58u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5c0f53u; recomp_jump(c, 0x5c0f58u); return;
}
__attribute__((noinline)) void fn_005c0f58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005c0f58 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005c0f5b ADD ESP,0x4 */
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
    {   /* 005c0f5e PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0f63 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f68u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c0f63u; recomp_jump(c, 0x5c0f68u); return;
}
__attribute__((noinline)) void fn_005c0f68(X86 *RECOMP_CTX c) {
    {   /* 005c0f68 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c0f6e FNSTSW AX */
    {   /* 005c0f70 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c0f73u; recomp_jump(c, 0x5c0f87u); return; }  /* 005c0f73 JNE 0x5c0f87 */
    c->eip = 0x5c0f73u; recomp_jump(c, 0x5c0f75u); return;
}
__attribute__((noinline)) void fn_005c0f75(X86 *RECOMP_CTX c) {
    {   /* 005c0f75 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c0f77 MOV ECX,ESI */
    {   /* 005c0f79 CALL 0x5bff10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f7eu);
        recomp_call(c, 0x5bff10u);
    }
    c->eip = 0x5c0f79u; recomp_jump(c, 0x5c0f7eu); return;
}
__attribute__((noinline)) void fn_005c0f7e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 005c0f7e MOV EBP,dword ptr [ESP + 0x14] */
    c->eip = 0x5c0f82u; recomp_jump(c, 0x5c1081u); return;  /* 005c0f82 JMP 0x5c1081 */
}
__attribute__((noinline)) void fn_005c0f87(X86 *RECOMP_CTX c) {
    {   /* 005c0f87 CALL 0x5bf680 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0f8cu);
        recomp_call(c, 0x5bf680u);
    }
    c->eip = 0x5c0f87u; recomp_jump(c, 0x5c0f8cu); return;
}
__attribute__((noinline)) void fn_005c0f8c(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 005c0f8c MOV EBP,dword ptr [ESP + 0x14] */
    c->eip = 0x5c0f90u; recomp_jump(c, 0x5c1081u); return;  /* 005c0f90 JMP 0x5c1081 */
}
__attribute__((noinline)) void fn_005c0f95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x48u));  /* 005c0f95 MOV ECX,dword ptr [EAX + 0x48] */
    {   /* 005c0f98 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c0f9au; recomp_jump(c, 0x5c1081u); return; }  /* 005c0f9a JE 0x5c1081 */
    c->eip = 0x5c0f9au; recomp_jump(c, 0x5c0fa0u); return;
}
__attribute__((noinline)) void fn_005c0fa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 005c0fa0 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 005c0fa3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0fa5 PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0faa PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0faf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0fb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c0fb2 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0fb7u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c0fb2u; recomp_jump(c, 0x5c0fb7u); return;
}
__attribute__((noinline)) void fn_005c0fb7(X86 *RECOMP_CTX c) {
    {   /* 005c0fb7 ADD ESP,0x14 */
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
    {   /* 005c0fba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x7fffffffu));  /* 005c0fbc MOV dword ptr [ESP + 0x10],0x7fffffff */
    if (c->eflags_zf) { c->eip = 0x5c0fc4u; recomp_jump(c, 0x5c0fceu); return; }  /* 005c0fc4 JE 0x5c0fce */
    c->eip = 0x5c0fc4u; recomp_jump(c, 0x5c0fc6u); return;
}
__attribute__((noinline)) void fn_005c0fc6(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 005c0fc6 MOVZX EAX,word ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005c0fca MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x5c0fcau; recomp_jump(c, 0x5c0fceu); return;
}
__attribute__((noinline)) void fn_005c0fce(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005c0fce MOV ECX,EBP */
    {   /* 005c0fd0 CALL 0x47d9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0fd5u);
        recomp_call(c, 0x47d9f0u);
    }
    c->eip = 0x5c0fd0u; recomp_jump(c, 0x5c0fd5u); return;
}
__attribute__((noinline)) void fn_005c0fd5(X86 *RECOMP_CTX c) {
    {   /* 005c0fd5 SUB ESP,0x8 */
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
    {   /* 005c0fd8 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 005c0fdc FILD dword ptr [ESP + 0x18] */
    {   /* 005c0fe0 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c0fe3 CALL 0x53ca40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c0fe8u);
        recomp_call(c, 0x53ca40u);
    }
    c->eip = 0x5c0fe3u; recomp_jump(c, 0x5c0fe8u); return;
}
__attribute__((noinline)) void fn_005c0fe8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005c0fe8 MOV ESI,EAX */
    {   /* 005c0fea ADD ESP,0x8 */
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
    {   /* 005c0fed CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5c0ff0u; recomp_jump(c, 0x5c0ff7u); return; }  /* 005c0ff0 JG 0x5c0ff7 */
    c->eip = 0x5c0ff0u; recomp_jump(c, 0x5c0ff2u); return;
}
__attribute__((noinline)) void fn_005c0ff2(X86 *RECOMP_CTX c) {
    c->r[6] = 0x1u;  /* 005c0ff2 MOV ESI,0x1 */
    c->eip = 0x5c0ff2u; recomp_jump(c, 0x5c0ff7u); return;
}
__attribute__((noinline)) void fn_005c0ff7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c0ff7 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c0ffd CALL 0x5d3470 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1002u);
        recomp_call(c, 0x5d3470u);
    }
    c->eip = 0x5c0ffdu; recomp_jump(c, 0x5c1002u); return;
}
__attribute__((noinline)) void fn_005c1002(X86 *RECOMP_CTX c) {
    {   /* 005c1002 CMP EAX,ESI */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5c1004u; recomp_jump(c, 0x5c105bu); return; }  /* 005c1004 JL 0x5c105b */
    c->eip = 0x5c1004u; recomp_jump(c, 0x5c1006u); return;
}
__attribute__((noinline)) void fn_005c1006(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf0e8u);  /* 005c1006 MOV EDX,dword ptr [0xadf0e8] */
    c->r[0] = rd32(0xadeb08u);  /* 005c100c MOV EAX,dword ptr [0xadeb08] */
    c->r[1] = rd32((c->r[4] + 0x164u));  /* 005c1011 MOV ECX,dword ptr [ESP + 0x164] */
    {   /* 005c1018 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1019 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c101a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae3784u, (uint32_t)(c->r[1]));  /* 005c101b MOV dword ptr [0xae3784],ECX */
    c->r[1] = (c->r[4] + 0x2cu);  /* 005c1021 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 005c1025 PUSH 0xa29c90 */
        uint32_t v_ = 0xa29c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c102a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae3788u, (uint32_t)(c->r[6]));  /* 005c102b MOV dword ptr [0xae3788],ESI */
    {   /* 005c1031 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1036u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5c1031u; recomp_jump(c, 0x5c1036u); return;
}
__attribute__((noinline)) void fn_005c1036(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf130u);  /* 005c1036 MOV EDX,dword ptr [0xadf130] */
    c->r[0] = rd32(0xadf0c0u);  /* 005c103c MOV EAX,dword ptr [0xadf0c0] */
    {   /* 005c1041 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1043 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1044 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1045 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 005c1047 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 005c104b PUSH 0x5c0800 */
        uint32_t v_ = 0x5c0800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1050 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1051 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1056u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5c1051u; recomp_jump(c, 0x5c1056u); return;
}
__attribute__((noinline)) void fn_005c1056(X86 *RECOMP_CTX c) {
    {   /* 005c1056 ADD ESP,0x2c */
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
    c->eip = 0x5c1059u; recomp_jump(c, 0x5c1076u); return;  /* 005c1059 JMP 0x5c1076 */
}
__attribute__((noinline)) void fn_005c105b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 005c105b MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32(0xadeed8u);  /* 005c1061 MOV EAX,dword ptr [0xadeed8] */
    {   /* 005c1066 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1068 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1069 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c106b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c106d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c106e CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1073u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5c106eu; recomp_jump(c, 0x5c1073u); return;
}
__attribute__((noinline)) void fn_005c1073(X86 *RECOMP_CTX c) {
    {   /* 005c1073 ADD ESP,0x14 */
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
    c->eip = 0x5c1073u; recomp_jump(c, 0x5c1076u); return;
}
__attribute__((noinline)) void fn_005c1076(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c1076 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c107c CALL 0x64b0e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1081u);
        recomp_call(c, 0x64b0e0u);
    }
    c->eip = 0x5c107cu; recomp_jump(c, 0x5c1081u); return;
}
__attribute__((noinline)) void fn_005c1081(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 005c1081 MOV ECX,EBP */
    {   /* 005c1083 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1088u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5c1083u; recomp_jump(c, 0x5c1088u); return;
}
__attribute__((noinline)) void fn_005c1088(X86 *RECOMP_CTX c) {
    {   /* 005c1088 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1089 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c108eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c1089u; recomp_jump(c, 0x5c108eu); return;
}
__attribute__((noinline)) void fn_005c108e(X86 *RECOMP_CTX c) {
    {   /* 005c108e ADD ESP,0x4 */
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
    {   /* 005c1091 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005c1092 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5c1092u; recomp_jump(c, 0x5c1093u); return;
}
__attribute__((noinline)) void fn_005c1093(X86 *RECOMP_CTX c) {
    {   /* 005c1093 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x5c1093u; recomp_jump(c, 0x5c1094u); return;
}
__attribute__((noinline)) void fn_005c1094(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x144u));  /* 005c1094 MOV ECX,dword ptr [ESP + 0x144] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 005c109b MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x140u));  /* 005c10a2 MOV ECX,dword ptr [ESP + 0x140] */
    {   /* 005c10a9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c10aa CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5c10afu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5c10aau; recomp_jump(c, 0x5c10afu); return;
}
__attribute__((noinline)) void fn_005c10af(X86 *RECOMP_CTX c) {
    {   /* 005c10af ADD ESP,0x14c */
        uint32_t a_ = c->r[4], b_ = 0x14cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c10b5 RET 0x8 */
}
__attribute__((noinline)) void fn_005c10c0(X86 *RECOMP_CTX c) {
    {   /* 005c10c0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c10c1 PUSH 0x40b */
        uint32_t v_ = 0x40bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c10c6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c10cbu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5c10c6u; recomp_jump(c, 0x5c10cbu); return;
}
__attribute__((noinline)) void fn_005c10cb(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005c10cb MOV EDI,EAX */
    {   /* 005c10cd ADD ESP,0x4 */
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
    {   /* 005c10d0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c10d2u; recomp_jump(c, 0x5c118eu); return; }  /* 005c10d2 JE 0x5c118e */
    c->eip = 0x5c10d2u; recomp_jump(c, 0x5c10d8u); return;
}
__attribute__((noinline)) void fn_005c10d8(X86 *RECOMP_CTX c) {
    {   /* 005c10d8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c10d9 MOV ECX,EDI */
    {   /* 005c10db CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c10e0u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5c10dbu; recomp_jump(c, 0x5c10e0u); return;
}
__attribute__((noinline)) void fn_005c10e0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005c10e0 MOV ESI,EAX */
    {   /* 005c10e2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c10e4u; recomp_jump(c, 0x5c118du); return; }  /* 005c10e4 JE 0x5c118d */
    c->eip = 0x5c10e4u; recomp_jump(c, 0x5c10eau); return;
}
__attribute__((noinline)) void fn_005c10ea(X86 *RECOMP_CTX c) {
    {   /* 005c10ea PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c10ef PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c10f4 MOV ECX,EDI */
    {   /* 005c10f6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c10fbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c10f6u; recomp_jump(c, 0x5c10fbu); return;
}
__attribute__((noinline)) void fn_005c10fb(X86 *RECOMP_CTX c) {
    {   /* 005c10fb CMP dword ptr [ESI + 0x58],0x2 */
        uint32_t ad_ = (c->r[6] + 0x58u);
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c10ffu; recomp_jump(c, 0x5c110eu); return; }  /* 005c10ff JNE 0x5c110e */
    c->eip = 0x5c10ffu; recomp_jump(c, 0x5c1101u); return;
}
__attribute__((noinline)) void fn_005c1101(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 005c1101 MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 005c1106 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 005c1109 CALL 0x6929d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c110eu);
        recomp_call(c, 0x6929d0u);
    }
    c->eip = 0x5c1109u; recomp_jump(c, 0x5c110eu); return;
}
__attribute__((noinline)) void fn_005c110e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005c110e MOV ECX,ESI */
    {   /* 005c1110 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1115u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5c1110u; recomp_jump(c, 0x5c1115u); return;
}
__attribute__((noinline)) void fn_005c1115(X86 *RECOMP_CTX c) {
    {   /* 005c1115 CMP dword ptr [ESI + 0x58],0x1 */
        uint32_t ad_ = (c->r[6] + 0x58u);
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
    if (!c->eflags_zf) { c->eip = 0x5c1119u; recomp_jump(c, 0x5c1136u); return; }  /* 005c1119 JNE 0x5c1136 */
    c->eip = 0x5c1119u; recomp_jump(c, 0x5c111bu); return;
}
__attribute__((noinline)) void fn_005c111b(X86 *RECOMP_CTX c) {
    {   /* 005c111b CALL 0x56c360 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1120u);
        recomp_call(c, 0x56c360u);
    }
    c->eip = 0x5c111bu; recomp_jump(c, 0x5c1120u); return;
}
__attribute__((noinline)) void fn_005c1120(X86 *RECOMP_CTX c) {
    {   /* 005c1120 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5c1123u; recomp_jump(c, 0x5c1181u); return; }  /* 005c1123 JNE 0x5c1181 */
    c->eip = 0x5c1123u; recomp_jump(c, 0x5c1125u); return;
}
__attribute__((noinline)) void fn_005c1125(X86 *RECOMP_CTX c) {
    {   /* 005c1125 CALL 0x56fd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c112au);
        recomp_call(c, 0x56fd60u);
    }
    c->eip = 0x5c1125u; recomp_jump(c, 0x5c112au); return;
}
__attribute__((noinline)) void fn_005c112a(X86 *RECOMP_CTX c) {
    {   /* 005c112a CALL 0x56f340 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c112fu);
        recomp_call(c, 0x56f340u);
    }
    c->eip = 0x5c112au; recomp_jump(c, 0x5c112fu); return;
}
__attribute__((noinline)) void fn_005c112f(X86 *RECOMP_CTX c) {
    {   /* 005c112f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c1130 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5c1131u; recomp_jump(c, 0x56f370u); return;  /* 005c1131 JMP 0x56f370 */
}
__attribute__((noinline)) void fn_005c1136(X86 *RECOMP_CTX c) {
    {   /* 005c1136 PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c113b CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1140u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5c113bu; recomp_jump(c, 0x5c1140u); return;
}
__attribute__((noinline)) void fn_005c1140(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005c1140 MOV ESI,EAX */
    {   /* 005c1142 ADD ESP,0x4 */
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
    {   /* 005c1145 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c1147u; recomp_jump(c, 0x5c1181u); return; }  /* 005c1147 JE 0x5c1181 */
    c->eip = 0x5c1147u; recomp_jump(c, 0x5c1149u); return;
}
__attribute__((noinline)) void fn_005c1149(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005c1149 MOV ECX,ESI */
    {   /* 005c114b CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1150u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5c114bu; recomp_jump(c, 0x5c1150u); return;
}
__attribute__((noinline)) void fn_005c1150(X86 *RECOMP_CTX c) {
    {   /* 005c1150 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c1152 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 005c1154 MOV EDI,EAX */
    {   /* 005c1156 CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c115bu);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x5c1156u; recomp_jump(c, 0x5c115bu); return;
}
__attribute__((noinline)) void fn_005c115b(X86 *RECOMP_CTX c) {
    {   /* 005c115b PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1160 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c1165 MOV ECX,ESI */
    {   /* 005c1167 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c116cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c1167u; recomp_jump(c, 0x5c116cu); return;
}
__attribute__((noinline)) void fn_005c116c(X86 *RECOMP_CTX c) {
    {   /* 005c116c CALL 0x59ceb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1171u);
        recomp_call(c, 0x59ceb0u);
    }
    c->eip = 0x5c116cu; recomp_jump(c, 0x5c1171u); return;
}
__attribute__((noinline)) void fn_005c1171(X86 *RECOMP_CTX c) {
    {   /* 005c1171 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c1173 MOV ECX,EDI */
    wr8((c->r[7] + 0x96u), (uint8_t)(0x1u));  /* 005c1175 MOV byte ptr [EDI + 0x96],0x1 */
    {   /* 005c117c CALL 0x590f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1181u);
        recomp_call(c, 0x590f00u);
    }
    c->eip = 0x5c117cu; recomp_jump(c, 0x5c1181u); return;
}
__attribute__((noinline)) void fn_005c1181(X86 *RECOMP_CTX c) {
    {   /* 005c1181 CALL 0x56f340 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1186u);
        recomp_call(c, 0x56f340u);
    }
    c->eip = 0x5c1181u; recomp_jump(c, 0x5c1186u); return;
}
__attribute__((noinline)) void fn_005c1186(X86 *RECOMP_CTX c) {
    {   /* 005c1186 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c1187 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5c1188u; recomp_jump(c, 0x56f370u); return;  /* 005c1188 JMP 0x56f370 */
}
__attribute__((noinline)) void fn_005c118d(X86 *RECOMP_CTX c) {
    {   /* 005c118d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5c118du; recomp_jump(c, 0x5c118eu); return;
}
__attribute__((noinline)) void fn_005c118e(X86 *RECOMP_CTX c) {
    {   /* 005c118e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005c118f RET */
}
__attribute__((noinline)) void fn_005c1190(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005c1190 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005c1194 DEC EAX */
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
    {   /* 005c1195 CMP EAX,0x10 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5c1198u; recomp_jump(c, 0x5c120cu); return; }  /* 005c1198 JA 0x5c120c */
    c->eip = 0x5c1198u; recomp_jump(c, 0x5c119au); return;
}
__attribute__((noinline)) void fn_005c119a(X86 *RECOMP_CTX c) {
    {   /* 005c119a JMP dword ptr [EAX*0x4 + 0x5c1210] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5c1210u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005c11a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005c11a1 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 005c11a5 MOV dword ptr [ECX + 0x28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c11a8 RET 0x8 */
}
__attribute__((noinline)) void fn_005c11ab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005c11ab MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 005c11af MOV dword ptr [ECX + 0x2c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c11b2 RET 0x8 */
}
__attribute__((noinline)) void fn_005c11b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005c11b5 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 005c11b9 MOV dword ptr [ECX + 0x30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c11bc RET 0x8 */
}
__attribute__((noinline)) void fn_005c11bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005c11bf MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x50u), (uint32_t)(c->r[2]));  /* 005c11c3 MOV dword ptr [ECX + 0x50],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c11c6 RET 0x8 */
}
__attribute__((noinline)) void fn_005c11c9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005c11c9 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[0]));  /* 005c11cd MOV dword ptr [ECX + 0x34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c11d0 RET 0x8 */
}
__attribute__((noinline)) void fn_005c11d3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005c11d3 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[2]));  /* 005c11d7 MOV dword ptr [ECX + 0x38],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c11da RET 0x8 */
}
__attribute__((noinline)) void fn_005c11dd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005c11dd MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x40u), (uint32_t)(c->r[0]));  /* 005c11e1 MOV dword ptr [ECX + 0x40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c11e4 RET 0x8 */
}
__attribute__((noinline)) void fn_005c11e7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005c11e7 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[2]));  /* 005c11eb MOV dword ptr [ECX + 0x44],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c11ee RET 0x8 */
}
__attribute__((noinline)) void fn_005c11f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005c11f1 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[0]));  /* 005c11f5 MOV dword ptr [ECX + 0x3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c11f8 RET 0x8 */
}
__attribute__((noinline)) void fn_005c11fb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005c11fb MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x48u), (uint32_t)(c->r[2]));  /* 005c11ff MOV dword ptr [ECX + 0x48],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c1202 RET 0x8 */
}
__attribute__((noinline)) void fn_005c1205(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005c1205 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4cu), (uint32_t)(c->r[0]));  /* 005c1209 MOV dword ptr [ECX + 0x4c],EAX */
    c->eip = 0x5c1209u; recomp_jump(c, 0x5c120cu); return;
}
__attribute__((noinline)) void fn_005c120c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c120c RET 0x8 */
}
__attribute__((noinline)) void fn_005c1260(X86 *RECOMP_CTX c) {
    {   /* 005c1260 SUB ESP,0x8 */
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
    {   /* 005c1263 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 005c1264 MOV EBX,ECX */
    {   /* 005c1266 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x38u));  /* 005c1267 MOV ESI,dword ptr [EBX + 0x38] */
    {   /* 005c126a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c126c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x40u));  /* 005c126d MOV EDI,dword ptr [EBX + 0x40] */
    if (c->eflags_zf) { c->eip = 0x5c1270u; recomp_jump(c, 0x5c1320u); return; }  /* 005c1270 JE 0x5c1320 */
    c->eip = 0x5c1270u; recomp_jump(c, 0x5c1276u); return;
}
__attribute__((noinline)) void fn_005c1276(X86 *RECOMP_CTX c) {
    {   /* 005c1276 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c127b MOV ECX,ESI */
    {   /* 005c127d CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1282u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c127du; recomp_jump(c, 0x5c1282u); return;
}
__attribute__((noinline)) void fn_005c1282(X86 *RECOMP_CTX c) {
    {   /* 005c1282 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1287u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c1282u; recomp_jump(c, 0x5c1287u); return;
}
__attribute__((noinline)) void fn_005c1287(X86 *RECOMP_CTX c) {
    {   /* 005c1287 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1289 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005c128b MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005c128f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1294u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5c128fu; recomp_jump(c, 0x5c1294u); return;
}
__attribute__((noinline)) void fn_005c1294(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x38u)));  /* 005c1294 FLD float ptr [EAX + 0x38] */
    {   /* 005c1297 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c129cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c1297u; recomp_jump(c, 0x5c129cu); return;
}
__attribute__((noinline)) void fn_005c129c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005c129c MOV ECX,EAX */
    c->r[0] = 0x77777777u;  /* 005c129e MOV EAX,0x77777777 */
    imul32(c, (uint32_t)(c->r[1]));  /* 005c12a3 IMUL ECX */
    {   /* 005c12a5 SUB EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x6u);  /* 005c12a7 SAR EDX,0x6 */
    c->r[0] = c->r[2];  /* 005c12aa MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 005c12ac SHR EAX,0x1f */
    {   /* 005c12af ADD EAX,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005c12b1 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005c12b5 ADD ESP,0x4 */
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
    c->r[1] = c->r[7];  /* 005c12b8 MOV ECX,EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005c12ba FILD dword ptr [ESP + 0x10] */
    {   /* 005c12be FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c12c1 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c12c6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c12cbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c12c6u; recomp_jump(c, 0x5c12cbu); return;
}
__attribute__((noinline)) void fn_005c12cb(X86 *RECOMP_CTX c) {
    {   /* 005c12cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c12cd PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c12d2 MOV ECX,EDI */
    {   /* 005c12d4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c12d9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c12d4u; recomp_jump(c, 0x5c12d9u); return;
}
__attribute__((noinline)) void fn_005c12d9(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005c12d9 FILD dword ptr [ESP + 0x10] */
    {   /* 005c12dd PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c12e2 MOV ECX,ESI */
    {   /* 005c12e4 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c12e8 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c12edu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c12e8u; recomp_jump(c, 0x5c12edu); return;
}
__attribute__((noinline)) void fn_005c12ed(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 005c12ed FLD float ptr [ESP + 0x10] */
    {   /* 005c12f1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c12f3 FNSTSW AX */
    {   /* 005c12f5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5c12f8u; recomp_jump(c, 0x5c1320u); return; }  /* 005c12f8 JNP 0x5c1320 */
    c->eip = 0x5c12f8u; recomp_jump(c, 0x5c12fau); return;
}
__attribute__((noinline)) void fn_005c12fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005c12fa MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005c12fe MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[3]);  /* 005c1302 MOV EDX,dword ptr [EBX] */
    {   /* 005c1304 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1305 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005c1306 MOV ECX,EBX */
    {   /* 005c1308 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x5c130bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5c1308u; recomp_jump(c, 0x5c130bu); return;
}
__attribute__((noinline)) void fn_005c130b(X86 *RECOMP_CTX c) {
    {   /* 005c130b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c130d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c130f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1311 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1316u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5c1311u; recomp_jump(c, 0x5c1316u); return;
}
__attribute__((noinline)) void fn_005c1316(X86 *RECOMP_CTX c) {
    {   /* 005c1316 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 005c1319 MOV ECX,EAX */
    {   /* 005c131b CALL 0x570ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1320u);
        recomp_call(c, 0x570ab0u);
    }
    c->eip = 0x5c131bu; recomp_jump(c, 0x5c1320u); return;
}
__attribute__((noinline)) void fn_005c1320(X86 *RECOMP_CTX c) {
    {   /* 005c1320 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005c1321 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c1322 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005c1323 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c1326 RET 0x8 */
}
__attribute__((noinline)) void fn_005c1330(X86 *RECOMP_CTX c) {
    {   /* 005c1330 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1331 CMP dword ptr [ESP + 0x8],0x33 */
        uint32_t ad_ = (c->r[4] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0x33u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c1336 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005c1337 MOV ESI,ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5c1339u; recomp_jump(c, 0x5c1583u); return; }  /* 005c1339 JL 0x5c1583 */
    c->eip = 0x5c1339u; recomp_jump(c, 0x5c133fu); return;
}
__attribute__((noinline)) void fn_005c133f(X86 *RECOMP_CTX c) {
    {   /* 005c133f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 005c1340 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 005c1344 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c1346u; recomp_jump(c, 0x5c157du); return; }  /* 005c1346 JE 0x5c157d */
    c->eip = 0x5c1346u; recomp_jump(c, 0x5c134cu); return;
}
__attribute__((noinline)) void fn_005c134c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 005c134c MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 005c134f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c1351u; recomp_jump(c, 0x5c157du); return; }  /* 005c1351 JE 0x5c157d */
    c->eip = 0x5c1351u; recomp_jump(c, 0x5c1357u); return;
}
__attribute__((noinline)) void fn_005c1357(X86 *RECOMP_CTX c) {
    {   /* 005c1357 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1358 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c135a CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c135fu);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5c135au; recomp_jump(c, 0x5c135fu); return;
}
__attribute__((noinline)) void fn_005c135f(X86 *RECOMP_CTX c) {
    {   /* 005c135f ADD ESP,0x4 */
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
    {   /* 005c1362 PUSH 0xfe0 */
        uint32_t v_ = 0xfe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c1367 MOV ECX,EDI */
    {   /* 005c1369 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c136eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c1369u; recomp_jump(c, 0x5c136eu); return;
}
__attribute__((noinline)) void fn_005c136e(X86 *RECOMP_CTX c) {
    {   /* 005c136e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1373u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c136eu; recomp_jump(c, 0x5c1373u); return;
}
__attribute__((noinline)) void fn_005c1373(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005c1373 MOV EBX,EAX */
    c->r[1] = c->r[7];  /* 005c1375 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 005c1377 MOV dword ptr [ESP + 0x18],EBX */
    {   /* 005c137b CALL 0x57c850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1380u);
        recomp_call(c, 0x57c850u);
    }
    c->eip = 0x5c137bu; recomp_jump(c, 0x5c1380u); return;
}
__attribute__((noinline)) void fn_005c1380(X86 *RECOMP_CTX c) {
    {   /* 005c1380 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005c1384 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005c1387 PUSH 0xfbd */
        uint32_t v_ = 0xfbdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c138c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1391u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c138cu; recomp_jump(c, 0x5c1391u); return;
}
__attribute__((noinline)) void fn_005c1391(X86 *RECOMP_CTX c) {
    {   /* 005c1391 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005c1395 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005c1396 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005c1399 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c139c PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c13a1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c13a6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c13a1u; recomp_jump(c, 0x5c13a6u); return;
}
__attribute__((noinline)) void fn_005c13a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + c->r[3]);  /* 005c13a6 LEA EAX,dword ptr [EBX + EBX*0x1] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005c13a9 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005c13ad FILD dword ptr [ESP + 0x14] */
    {   /* 005c13b1 PUSH 0xfcb */
        uint32_t v_ = 0xfcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c13b6 MOV ECX,EDI */
    {   /* 005c13b8 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c13bc CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c13c1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c13bcu; recomp_jump(c, 0x5c13c1u); return;
}
__attribute__((noinline)) void fn_005c13c1(X86 *RECOMP_CTX c) {
    {   /* 005c13c1 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005c13c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005c13c6 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005c13c9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c13cc PUSH 0xfcb */
        uint32_t v_ = 0xfcbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c13d1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c13d6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c13d1u; recomp_jump(c, 0x5c13d6u); return;
}
__attribute__((noinline)) void fn_005c13d6(X86 *RECOMP_CTX c) {
    {   /* 005c13d6 PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c13db MOV ECX,EDI */
    {   /* 005c13dd CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c13e2u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c13ddu; recomp_jump(c, 0x5c13e2u); return;
}
__attribute__((noinline)) void fn_005c13e2(X86 *RECOMP_CTX c) {
    {   /* 005c13e2 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005c13e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005c13e7 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005c13ea FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c13ed PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c13f2 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c13f7u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c13f2u; recomp_jump(c, 0x5c13f7u); return;
}
__attribute__((noinline)) void fn_005c13f7(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 005c13f7 FILD dword ptr [ESP + 0x18] */
    c->r[1] = c->r[7];  /* 005c13fb MOV ECX,EDI */
    {   /* 005c13fd FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1401 CALL 0x57c730 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1406u);
        recomp_call(c, 0x57c730u);
    }
    c->eip = 0x5c1401u; recomp_jump(c, 0x5c1406u); return;
}
__attribute__((noinline)) void fn_005c1406(X86 *RECOMP_CTX c) {
    {   /* 005c1406 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c140a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005c140b MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005c140e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1411 PUSH 0xfad */
        uint32_t v_ = 0xfadu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1416 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c141bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c1416u; recomp_jump(c, 0x5c141bu); return;
}
__attribute__((noinline)) void fn_005c141b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005c141b MOV ECX,EDI */
    {   /* 005c141d CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1422u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5c141du; recomp_jump(c, 0x5c1422u); return;
}
__attribute__((noinline)) void fn_005c1422(X86 *RECOMP_CTX c) {
    {   /* 005c1422 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c1426 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005c1427 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005c142a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c142d PUSH 0xfac */
        uint32_t v_ = 0xfacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1432 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1437u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c1432u; recomp_jump(c, 0x5c1437u); return;
}
__attribute__((noinline)) void fn_005c1437(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005c1437 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005c143a PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c143f PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1444 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1449u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c1444u; recomp_jump(c, 0x5c1449u); return;
}
__attribute__((noinline)) void fn_005c1449(X86 *RECOMP_CTX c) {
    {   /* 005c1449 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c144b PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c1450 MOV ECX,EDI */
    {   /* 005c1452 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1457u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c1452u; recomp_jump(c, 0x5c1457u); return;
}
__attribute__((noinline)) void fn_005c1457(X86 *RECOMP_CTX c) {
    {   /* 005c1457 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c145cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c1457u; recomp_jump(c, 0x5c145cu); return;
}
__attribute__((noinline)) void fn_005c145c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005c145c MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c1462 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1463 CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1468u);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x5c1463u; recomp_jump(c, 0x5c1468u); return;
}
__attribute__((noinline)) void fn_005c1468(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005c1468 MOV EBX,EAX */
    {   /* 005c146a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c146cu; recomp_jump(c, 0x5c148eu); return; }  /* 005c146c JE 0x5c148e */
    c->eip = 0x5c146cu; recomp_jump(c, 0x5c146eu); return;
}
__attribute__((noinline)) void fn_005c146e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 005c146e MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 005c1471 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1473 PUSH 0xaaf850 */
        uint32_t v_ = 0xaaf850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1478 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c147d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c147f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1480 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1485u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c1480u; recomp_jump(c, 0x5c1485u); return;
}
__attribute__((noinline)) void fn_005c1485(X86 *RECOMP_CTX c) {
    {   /* 005c1485 ADD ESP,0x14 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005c1488 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x5c148cu; recomp_jump(c, 0x5c1496u); return;  /* 005c148c JMP 0x5c1496 */
}
__attribute__((noinline)) void fn_005c148e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005c148e MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x5c148eu; recomp_jump(c, 0x5c1496u); return;
}
__attribute__((noinline)) void fn_005c1496(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005c1496 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005c1499 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c149a CALL 0x57c850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c149fu);
        recomp_call(c, 0x57c850u);
    }
    c->eip = 0x5c149au; recomp_jump(c, 0x5c149fu); return;
}
__attribute__((noinline)) void fn_005c149f(X86 *RECOMP_CTX c) {
    {   /* 005c149f FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c14a3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c14a5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c14a7 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c14acu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5c14a7u; recomp_jump(c, 0x5c14acu); return;
}
__attribute__((noinline)) void fn_005c14ac(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x4u));  /* 005c14ac MOV EBP,dword ptr [ESI + 0x4] */
    {   /* 005c14af ADD ESP,0x8 */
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
    {   /* 005c14b2 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c14b7u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5c14b2u; recomp_jump(c, 0x5c14b7u); return;
}
__attribute__((noinline)) void fn_005c14b7(X86 *RECOMP_CTX c) {
    {   /* 005c14b7 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c14bb PUSH 0xfba */
        uint32_t v_ = 0xfbau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005c14c0 MOV ECX,EBP */
    {   /* 005c14c2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c14c7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c14c2u; recomp_jump(c, 0x5c14c7u); return;
}
__attribute__((noinline)) void fn_005c14c7(X86 *RECOMP_CTX c) {
    {   /* 005c14c7 FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005c14cb MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 005c14ce CMP EAX,0x1 */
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
    {   /* 005c14d1 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x5c14d5u; recomp_jump(c, 0x5c1567u); return; }  /* 005c14d5 JE 0x5c1567 */
    c->eip = 0x5c14d5u; recomp_jump(c, 0x5c14dbu); return;
}
__attribute__((noinline)) void fn_005c14db(X86 *RECOMP_CTX c) {
    {   /* 005c14db CMP EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c14deu; recomp_jump(c, 0x5c1567u); return; }  /* 005c14de JE 0x5c1567 */
    c->eip = 0x5c14deu; recomp_jump(c, 0x5c14e4u); return;
}
__attribute__((noinline)) void fn_005c14e4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 005c14e4 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 005c14e8 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c14eau; recomp_jump(c, 0x5c1520u); return; }  /* 005c14ea JE 0x5c1520 */
    c->eip = 0x5c14eau; recomp_jump(c, 0x5c14ecu); return;
}
__attribute__((noinline)) void fn_005c14ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005c14ec MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005c14f0 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 005c14f4 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 005c14f7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c14f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c14f9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c14fa MOV ECX,EDI */
    {   /* 005c14fc CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1501u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5c14fcu; recomp_jump(c, 0x5c1501u); return;
}
__attribute__((noinline)) void fn_005c1501(X86 *RECOMP_CTX c) {
    {   /* 005c1501 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1502 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1505 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c150a MOV ECX,ESI */
    {   /* 005c150c CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1511u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c150cu; recomp_jump(c, 0x5c1511u); return;
}
__attribute__((noinline)) void fn_005c1511(X86 *RECOMP_CTX c) {
    {   /* 005c1511 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1512 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1515 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1516 CALL 0x56f110 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c151bu);
        recomp_call(c, 0x56f110u);
    }
    c->eip = 0x5c1516u; recomp_jump(c, 0x5c151bu); return;
}
__attribute__((noinline)) void fn_005c151b(X86 *RECOMP_CTX c) {
    {   /* 005c151b ADD ESP,0x18 */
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
    c->eip = 0x5c151eu; recomp_jump(c, 0x5c1567u); return;  /* 005c151e JMP 0x5c1567 */
}
__attribute__((noinline)) void fn_005c1520(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 005c1520 MOV EAX,dword ptr [EBX + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x4u))) & 0xffu);  /* 005c1523 MOV AL,byte ptr [EAX + 0x4] */
    {   /* 005c1526 CMP AL,0x26 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x26u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c1528u; recomp_jump(c, 0x5c1536u); return; }  /* 005c1528 JE 0x5c1536 */
    c->eip = 0x5c1528u; recomp_jump(c, 0x5c152au); return;
}
__attribute__((noinline)) void fn_005c152a(X86 *RECOMP_CTX c) {
    {   /* 005c152a CMP AL,0x2a */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c152cu; recomp_jump(c, 0x5c1536u); return; }  /* 005c152c JE 0x5c1536 */
    c->eip = 0x5c152cu; recomp_jump(c, 0x5c152eu); return;
}
__attribute__((noinline)) void fn_005c152e(X86 *RECOMP_CTX c) {
    {   /* 005c152e CMP AL,0x14 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c1530u; recomp_jump(c, 0x5c1536u); return; }  /* 005c1530 JE 0x5c1536 */
    c->eip = 0x5c1530u; recomp_jump(c, 0x5c1532u); return;
}
__attribute__((noinline)) void fn_005c1532(X86 *RECOMP_CTX c) {
    {   /* 005c1532 CMP AL,0x21 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c1534u; recomp_jump(c, 0x5c1567u); return; }  /* 005c1534 JNE 0x5c1567 */
    c->eip = 0x5c1534u; recomp_jump(c, 0x5c1536u); return;
}
__attribute__((noinline)) void fn_005c1536(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005c1536 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005c153a MOV EDX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 005c153e MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 005c1541 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1542 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c1543 MOV ECX,EDI */
    {   /* 005c1545 CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c154au);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5c1545u; recomp_jump(c, 0x5c154au); return;
}
__attribute__((noinline)) void fn_005c154a(X86 *RECOMP_CTX c) {
    {   /* 005c154a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c154b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c154e PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c1553 MOV ECX,ESI */
    {   /* 005c1555 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c155au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c1555u; recomp_jump(c, 0x5c155au); return;
}
__attribute__((noinline)) void fn_005c155a(X86 *RECOMP_CTX c) {
    {   /* 005c155a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c155b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c155e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c155f CALL 0x56f290 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1564u);
        recomp_call(c, 0x56f290u);
    }
    c->eip = 0x5c155fu; recomp_jump(c, 0x5c1564u); return;
}
__attribute__((noinline)) void fn_005c1564(X86 *RECOMP_CTX c) {
    {   /* 005c1564 ADD ESP,0x14 */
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
    c->eip = 0x5c1564u; recomp_jump(c, 0x5c1567u); return;
}
__attribute__((noinline)) void fn_005c1567(X86 *RECOMP_CTX c) {
    {   /* 005c1567 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c1569 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x5c156au; recomp_jump(c, 0x5c157cu); return; }  /* 005c156a JE 0x5c157c */
    c->eip = 0x5c156au; recomp_jump(c, 0x5c156cu); return;
}
__attribute__((noinline)) void fn_005c156c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 005c156c MOV ECX,EBX */
    {   /* 005c156e CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1573u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5c156eu; recomp_jump(c, 0x5c1573u); return;
}
__attribute__((noinline)) void fn_005c1573(X86 *RECOMP_CTX c) {
    {   /* 005c1573 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1574 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1579u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c1574u; recomp_jump(c, 0x5c1579u); return;
}
__attribute__((noinline)) void fn_005c1579(X86 *RECOMP_CTX c) {
    {   /* 005c1579 ADD ESP,0x4 */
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
    c->eip = 0x5c1579u; recomp_jump(c, 0x5c157cu); return;
}
__attribute__((noinline)) void fn_005c157c(X86 *RECOMP_CTX c) {
    {   /* 005c157c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5c157cu; recomp_jump(c, 0x5c157du); return;
}
__attribute__((noinline)) void fn_005c157d(X86 *RECOMP_CTX c) {
    {   /* 005c157d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005c157e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c157f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c1580 RET 0x8 */
}
__attribute__((noinline)) void fn_005c1583(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 005c1583 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 005c1586 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c158b PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1590 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1595u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c1590u; recomp_jump(c, 0x5c1595u); return;
}
__attribute__((noinline)) void fn_005c1595(X86 *RECOMP_CTX c) {
    {   /* 005c1595 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c1596 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c1597 RET 0x8 */
}
__attribute__((noinline)) void fn_005c15a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 005c15a0 MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 005c15a5 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 005c15a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c15aa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c15ac CALL 0x695bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c15b1u);
        recomp_call(c, 0x695bc0u);
    }
    c->eip = 0x5c15acu; recomp_jump(c, 0x5c15b1u); return;
}
__attribute__((noinline)) void fn_005c15b1(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005c15b1 RET */
}
__attribute__((noinline)) void fn_005c15c0(X86 *RECOMP_CTX c) {
    {   /* 005c15c0 CALL 0x56f340 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c15c5u);
        recomp_call(c, 0x56f340u);
    }
    c->eip = 0x5c15c0u; recomp_jump(c, 0x5c15c5u); return;
}
__attribute__((noinline)) void fn_005c15c5(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c15c5 RET 0x8 */
}
__attribute__((noinline)) void fn_005c15d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005c15d0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005c15d4 SUB ESP,0x8 */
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
    {   /* 005c15d7 CMP EAX,0x6 */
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
    {   /* 005c15da PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005c15db MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x5c15ddu; recomp_jump(c, 0x5c17e1u); return; }  /* 005c15dd JNE 0x5c17e1 */
    c->eip = 0x5c15ddu; recomp_jump(c, 0x5c15e3u); return;
}
__attribute__((noinline)) void fn_005c15e3(X86 *RECOMP_CTX c) {
    {   /* 005c15e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c15e4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c15e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c15e8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c15edu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5c15e8u; recomp_jump(c, 0x5c15edu); return;
}
__attribute__((noinline)) void fn_005c15ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c15ed MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005c15f0 ADD ESP,0x8 */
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
    {   /* 005c15f3 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 005c15f8 MOV EDI,EAX */
    {   /* 005c15fa CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c15ffu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c15fau; recomp_jump(c, 0x5c15ffu); return;
}
__attribute__((noinline)) void fn_005c15ff(X86 *RECOMP_CTX c) {
    {   /* 005c15ff FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c1603 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005c1606 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c160b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1610u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c160bu; recomp_jump(c, 0x5c1610u); return;
}
__attribute__((noinline)) void fn_005c1610(X86 *RECOMP_CTX c) {
    {   /* 005c1610 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1614 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1619u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5c1614u; recomp_jump(c, 0x5c1619u); return;
}
__attribute__((noinline)) void fn_005c1619(X86 *RECOMP_CTX c) {
    {   /* 005c1619 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c161d CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1622u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5c161du; recomp_jump(c, 0x5c1622u); return;
}
__attribute__((noinline)) void fn_005c1622(X86 *RECOMP_CTX c) {
    {   /* 005c1622 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005c1628 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c162b FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005c162f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1634u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c162fu; recomp_jump(c, 0x5c1634u); return;
}
__attribute__((noinline)) void fn_005c1634(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c1634 MOV ECX,dword ptr [ESI + 0x38] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005c1637 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005c163b FILD dword ptr [ESP + 0x14] */
    {   /* 005c163f FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1643 CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1648u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5c1643u; recomp_jump(c, 0x5c1648u); return;
}
__attribute__((noinline)) void fn_005c1648(X86 *RECOMP_CTX c) {
    {   /* 005c1648 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c164c MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005c164f PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1654 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1658 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c165du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c1658u; recomp_jump(c, 0x5c165du); return;
}
__attribute__((noinline)) void fn_005c165d(X86 *RECOMP_CTX c) {
    {   /* 005c165d FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005c1661 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c1667 FNSTSW AX */
    {   /* 005c1669 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5c166cu; recomp_jump(c, 0x5c16ccu); return; }  /* 005c166c JNP 0x5c16cc */
    c->eip = 0x5c166cu; recomp_jump(c, 0x5c166eu); return;
}
__attribute__((noinline)) void fn_005c166e(X86 *RECOMP_CTX c) {
    {   /* 005c166e CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1673u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5c166eu; recomp_jump(c, 0x5c1673u); return;
}
__attribute__((noinline)) void fn_005c1673(X86 *RECOMP_CTX c) {
    {   /* 005c1673 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1677 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c167cu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5c1677u; recomp_jump(c, 0x5c167cu); return;
}
__attribute__((noinline)) void fn_005c167c(X86 *RECOMP_CTX c) {
    {   /* 005c167c FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005c1682 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c1685 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005c1689 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c168eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c1689u; recomp_jump(c, 0x5c168eu); return;
}
__attribute__((noinline)) void fn_005c168e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c168e MOV ECX,dword ptr [ESI + 0x38] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005c1691 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005c1695 FILD dword ptr [ESP + 0x14] */
    {   /* 005c1699 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c169d CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c16a2u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5c169du; recomp_jump(c, 0x5c16a2u); return;
}
__attribute__((noinline)) void fn_005c16a2(X86 *RECOMP_CTX c) {
    {   /* 005c16a2 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c16a6 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005c16a9 PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c16ae FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c16b2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c16b7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c16b2u; recomp_jump(c, 0x5c16b7u); return;
}
__attribute__((noinline)) void fn_005c16b7(X86 *RECOMP_CTX c) {
    {   /* 005c16b7 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005c16bb FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c16c1 FNSTSW AX */
    {   /* 005c16c3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5c16c6u; recomp_jump(c, 0x5c1783u); return; }  /* 005c16c6 JP 0x5c1783 */
    c->eip = 0x5c16c6u; recomp_jump(c, 0x5c16ccu); return;
}
__attribute__((noinline)) void fn_005c16cc(X86 *RECOMP_CTX c) {
    {   /* 005c16cc CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c16d1u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5c16ccu; recomp_jump(c, 0x5c16d1u); return;
}
__attribute__((noinline)) void fn_005c16d1(X86 *RECOMP_CTX c) {
    {   /* 005c16d1 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c16d5 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c16dau);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5c16d5u; recomp_jump(c, 0x5c16dau); return;
}
__attribute__((noinline)) void fn_005c16da(X86 *RECOMP_CTX c) {
    {   /* 005c16da FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005c16e0 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c16e3 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005c16e7 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c16ecu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c16e7u; recomp_jump(c, 0x5c16ecu); return;
}
__attribute__((noinline)) void fn_005c16ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c16ec MOV ECX,dword ptr [ESI + 0x38] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005c16ef MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005c16f3 FILD dword ptr [ESP + 0x14] */
    {   /* 005c16f7 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c16fb CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1700u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5c16fbu; recomp_jump(c, 0x5c1700u); return;
}
__attribute__((noinline)) void fn_005c1700(X86 *RECOMP_CTX c) {
    {   /* 005c1700 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c1704 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005c1707 PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c170c FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1710 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1715u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c1710u; recomp_jump(c, 0x5c1715u); return;
}
__attribute__((noinline)) void fn_005c1715(X86 *RECOMP_CTX c) {
    {   /* 005c1715 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005c1719 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005c171f FNSTSW AX */
    {   /* 005c1721 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5c1724u; recomp_jump(c, 0x5c1730u); return; }  /* 005c1724 JP 0x5c1730 */
    c->eip = 0x5c1724u; recomp_jump(c, 0x5c1726u); return;
}
__attribute__((noinline)) void fn_005c1726(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005c1726 MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x5c172eu; recomp_jump(c, 0x5c178bu); return;  /* 005c172e JMP 0x5c178b */
}
__attribute__((noinline)) void fn_005c1730(X86 *RECOMP_CTX c) {
    {   /* 005c1730 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1735u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5c1730u; recomp_jump(c, 0x5c1735u); return;
}
__attribute__((noinline)) void fn_005c1735(X86 *RECOMP_CTX c) {
    {   /* 005c1735 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1739 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c173eu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5c1739u; recomp_jump(c, 0x5c173eu); return;
}
__attribute__((noinline)) void fn_005c173e(X86 *RECOMP_CTX c) {
    {   /* 005c173e FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005c1744 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c1747 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005c174b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1750u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c174bu; recomp_jump(c, 0x5c1750u); return;
}
__attribute__((noinline)) void fn_005c1750(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c1750 MOV ECX,dword ptr [ESI + 0x38] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005c1753 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005c1757 FILD dword ptr [ESP + 0x14] */
    {   /* 005c175b FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c175f CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1764u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5c175fu; recomp_jump(c, 0x5c1764u); return;
}
__attribute__((noinline)) void fn_005c1764(X86 *RECOMP_CTX c) {
    {   /* 005c1764 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c1768 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005c176b PUSH 0xfca */
        uint32_t v_ = 0xfcau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1770 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c1774 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1779u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5c1774u; recomp_jump(c, 0x5c1779u); return;
}
__attribute__((noinline)) void fn_005c1779(X86 *RECOMP_CTX c) {
    {   /* 005c1779 FDIVR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 005c177d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x5c1781u; recomp_jump(c, 0x5c178bu); return;  /* 005c1781 JMP 0x5c178b */
}
__attribute__((noinline)) void fn_005c1783(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 005c1783 MOV dword ptr [ESP + 0x14],0x3f800000 */
    c->eip = 0x5c1783u; recomp_jump(c, 0x5c178bu); return;
}
__attribute__((noinline)) void fn_005c178b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c178b MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005c178e PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1793 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1798 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c179du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c1798u; recomp_jump(c, 0x5c179du); return;
}
__attribute__((noinline)) void fn_005c179d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 005c179d FLD float ptr [ESP + 0xc] */
    {   /* 005c17a1 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005c17a5 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005c17a9 FADD float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c17ad FADD float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005c17b3 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c17b8u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5c17b3u; recomp_jump(c, 0x5c17b8u); return;
}
__attribute__((noinline)) void fn_005c17b8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005c17b8 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005c17bc FILD dword ptr [ESP + 0x14] */
    {   /* 005c17c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c17c1 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005c17c4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005c17c7 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c17cc CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c17d1u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c17ccu; recomp_jump(c, 0x5c17d1u); return;
}
__attribute__((noinline)) void fn_005c17d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005c17d1 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005c17d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c17d6 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c17db CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c17e0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5c17dbu; recomp_jump(c, 0x5c17e0u); return;
}
__attribute__((noinline)) void fn_005c17e0(X86 *RECOMP_CTX c) {
    {   /* 005c17e0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5c17e0u; recomp_jump(c, 0x5c17e1u); return;
}
__attribute__((noinline)) void fn_005c17e1(X86 *RECOMP_CTX c) {
    {   /* 005c17e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c17e2 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c17e5 RET 0x8 */
}
__attribute__((noinline)) void fn_005c17f0(X86 *RECOMP_CTX c) {
    {   /* 005c17f0 SUB ESP,0x10 */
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
    {   /* 005c17f3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c17f4 PUSH 0x410 */
        uint32_t v_ = 0x410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 005c17f9 MOV EBP,ECX */
    {   /* 005c17fb CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1800u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5c17fbu; recomp_jump(c, 0x5c1800u); return;
}
__attribute__((noinline)) void fn_005c1800(X86 *RECOMP_CTX c) {
    {   /* 005c1800 ADD ESP,0x4 */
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
    {   /* 005c1803 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c1805u; recomp_jump(c, 0x5c1939u); return; }  /* 005c1805 JE 0x5c1939 */
    c->eip = 0x5c1805u; recomp_jump(c, 0x5c180bu); return;
}
__attribute__((noinline)) void fn_005c180b(X86 *RECOMP_CTX c) {
    {   /* 005c180b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c180c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c180e PUSH 0xabf2f4 */
        uint32_t v_ = 0xabf2f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1813 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1818 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005c181a MOV ECX,EAX */
    {   /* 005c181c CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1821u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5c181cu; recomp_jump(c, 0x5c1821u); return;
}
__attribute__((noinline)) void fn_005c1821(X86 *RECOMP_CTX c) {
    {   /* 005c1821 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1822 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1827u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5c1822u; recomp_jump(c, 0x5c1827u); return;
}
__attribute__((noinline)) void fn_005c1827(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005c1827 MOV EDI,EAX */
    {   /* 005c1829 ADD ESP,0x14 */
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
    {   /* 005c182c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c182eu; recomp_jump(c, 0x5c1933u); return; }  /* 005c182e JE 0x5c1933 */
    c->eip = 0x5c182eu; recomp_jump(c, 0x5c1834u); return;
}
__attribute__((noinline)) void fn_005c1834(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xb0u));  /* 005c1834 MOV EAX,dword ptr [EDI + 0xb0] */
    {   /* 005c183a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c183cu; recomp_jump(c, 0x5c1843u); return; }  /* 005c183c JE 0x5c1843 */
    c->eip = 0x5c183cu; recomp_jump(c, 0x5c183eu); return;
}
__attribute__((noinline)) void fn_005c183e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005c183e MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x5c1841u; recomp_jump(c, 0x5c1845u); return;  /* 005c1841 JMP 0x5c1845 */
}
__attribute__((noinline)) void fn_005c1843(X86 *RECOMP_CTX c) {
    {   /* 005c1843 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c1843u; recomp_jump(c, 0x5c1845u); return;
}
__attribute__((noinline)) void fn_005c1845(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 005c1845 MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = rd32((c->r[7] + 0xb4u));  /* 005c1849 MOV EAX,dword ptr [EDI + 0xb4] */
    {   /* 005c184f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c1851u; recomp_jump(c, 0x5c1858u); return; }  /* 005c1851 JE 0x5c1858 */
    c->eip = 0x5c1851u; recomp_jump(c, 0x5c1853u); return;
}
__attribute__((noinline)) void fn_005c1853(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005c1853 MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x5c1856u; recomp_jump(c, 0x5c185au); return;  /* 005c1856 JMP 0x5c185a */
}
__attribute__((noinline)) void fn_005c1858(X86 *RECOMP_CTX c) {
    {   /* 005c1858 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c1858u; recomp_jump(c, 0x5c185au); return;
}
__attribute__((noinline)) void fn_005c185a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005c185a MOV dword ptr [ESP + 0xc],EAX */
    c->r[0] = rd32((c->r[7] + 0xb8u));  /* 005c185e MOV EAX,dword ptr [EDI + 0xb8] */
    {   /* 005c1864 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c1866u; recomp_jump(c, 0x5c186du); return; }  /* 005c1866 JE 0x5c186d */
    c->eip = 0x5c1866u; recomp_jump(c, 0x5c1868u); return;
}
__attribute__((noinline)) void fn_005c1868(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005c1868 MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x5c186bu; recomp_jump(c, 0x5c186fu); return;  /* 005c186b JMP 0x5c186f */
}
__attribute__((noinline)) void fn_005c186d(X86 *RECOMP_CTX c) {
    {   /* 005c186d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c186du; recomp_jump(c, 0x5c186fu); return;
}
__attribute__((noinline)) void fn_005c186f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005c186f MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[7] + 0xbcu));  /* 005c1873 MOV EAX,dword ptr [EDI + 0xbc] */
    {   /* 005c1879 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c187bu; recomp_jump(c, 0x5c1882u); return; }  /* 005c187b JE 0x5c1882 */
    c->eip = 0x5c187bu; recomp_jump(c, 0x5c187du); return;
}
__attribute__((noinline)) void fn_005c187d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 005c187d MOV EAX,dword ptr [EAX + 0x8] */
    c->eip = 0x5c1880u; recomp_jump(c, 0x5c1884u); return;  /* 005c1880 JMP 0x5c1884 */
}
__attribute__((noinline)) void fn_005c1882(X86 *RECOMP_CTX c) {
    {   /* 005c1882 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5c1882u; recomp_jump(c, 0x5c1884u); return;
}
__attribute__((noinline)) void fn_005c1884(X86 *RECOMP_CTX c) {
    {   /* 005c1884 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 005c1885 MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 005c1889 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005c188b MOV dword ptr [ESP + 0x18],EAX */
    {   /* 005c188f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x1u;  /* 005c1890 MOV EAX,0x1 */
    if (c->eflags_zf) { c->eip = 0x5c1895u; recomp_jump(c, 0x5c18eeu); return; }  /* 005c1895 JE 0x5c18ee */
    c->eip = 0x5c1895u; recomp_jump(c, 0x5c1897u); return;
}
__attribute__((noinline)) void fn_005c1897(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xae2540u);  /* 005c1897 MOV ESI,dword ptr [0xae2540] */
    c->r[1] = (c->r[4] + 0x10u);  /* 005c189d LEA ECX,dword ptr [ESP + 0x10] */
    c->eip = 0x5c189du; recomp_jump(c, 0x5c18a1u); return;
}
__attribute__((noinline)) void fn_005c18a1(X86 *RECOMP_CTX c) {
    {   /* 005c18a1 CMP EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5c18a4u; recomp_jump(c, 0x5c18cdu); return; }  /* 005c18a4 JG 0x5c18cd */
    c->eip = 0x5c18a4u; recomp_jump(c, 0x5c18a6u); return;
}
__attribute__((noinline)) void fn_005c18a6(X86 *RECOMP_CTX c) {
    {   /* 005c18a6 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x5c18a8u; recomp_jump(c, 0x5c18b1u); return; }  /* 005c18a8 JE 0x5c18b1 */
    c->eip = 0x5c18a8u; recomp_jump(c, 0x5c18aau); return;
}
__attribute__((noinline)) void fn_005c18aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 005c18aa MOV EDX,dword ptr [ECX] */
    {   /* 005c18ac CMP EDX,dword ptr [EBX + 0x8] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[3] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c18afu; recomp_jump(c, 0x5c18b7u); return; }  /* 005c18af JE 0x5c18b7 */
    c->eip = 0x5c18afu; recomp_jump(c, 0x5c18b1u); return;
}
__attribute__((noinline)) void fn_005c18b1(X86 *RECOMP_CTX c) {
    {   /* 005c18b1 INC EAX */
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
    {   /* 005c18b2 ADD ECX,0x4 */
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
    c->eip = 0x5c18b5u; recomp_jump(c, 0x5c18a1u); return;  /* 005c18b5 JMP 0x5c18a1 */
}
__attribute__((noinline)) void fn_005c18b7(X86 *RECOMP_CTX c) {
    {   /* 005c18b7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c18b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005c18bb MOV ECX,EBP */
    wr32(0xae2540u, (uint32_t)(c->r[0]));  /* 005c18bd MOV dword ptr [0xae2540],EAX */
    {   /* 005c18c2 CALL 0x5c17f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c18c7u);
        recomp_call(c, 0x5c17f0u);
    }
    c->eip = 0x5c18c2u; recomp_jump(c, 0x5c18c7u); return;
}
__attribute__((noinline)) void fn_005c18c7(X86 *RECOMP_CTX c) {
    wr32(0xae2540u, (uint32_t)(c->r[6]));  /* 005c18c7 MOV dword ptr [0xae2540],ESI */
    c->eip = 0x5c18c7u; recomp_jump(c, 0x5c18cdu); return;
}
__attribute__((noinline)) void fn_005c18cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 005c18cd MOV EAX,dword ptr [EBX + 0x8] */
    c->r[1] = rd32(0xad51d4u);  /* 005c18d0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005c18d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c18d7 ADD ECX,0x44 */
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
    {   /* 005c18da CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c18dfu);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5c18dau; recomp_jump(c, 0x5c18dfu); return;
}
__attribute__((noinline)) void fn_005c18df(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005c18df MOV ECX,EAX */
    {   /* 005c18e1 CALL 0x4819a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c18e6u);
        recomp_call(c, 0x4819a0u);
    }
    c->eip = 0x5c18e1u; recomp_jump(c, 0x5c18e6u); return;
}
__attribute__((noinline)) void fn_005c18e6(X86 *RECOMP_CTX c) {
    {   /* 005c18e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005c18e7 MOV ECX,EBX */
    {   /* 005c18e9 CALL 0x668b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c18eeu);
        recomp_call(c, 0x668b20u);
    }
    c->eip = 0x5c18e9u; recomp_jump(c, 0x5c18eeu); return;
}
__attribute__((noinline)) void fn_005c18ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae2540u);  /* 005c18ee MOV EAX,dword ptr [0xae2540] */
    c->r[6] = rd32((c->r[7] + c->r[0] * 4u + 0xb0u));  /* 005c18f3 MOV ESI,dword ptr [EDI + EAX*0x4 + 0xb0] */
    {   /* 005c18fa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c18fcu; recomp_jump(c, 0x5c190eu); return; }  /* 005c18fc JE 0x5c190e */
    c->eip = 0x5c18fcu; recomp_jump(c, 0x5c18feu); return;
}
__attribute__((noinline)) void fn_005c18fe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005c18fe MOV ECX,ESI */
    {   /* 005c1900 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1905u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x5c1900u; recomp_jump(c, 0x5c1905u); return;
}
__attribute__((noinline)) void fn_005c1905(X86 *RECOMP_CTX c) {
    {   /* 005c1905 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1906 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c190bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c1906u; recomp_jump(c, 0x5c190bu); return;
}
__attribute__((noinline)) void fn_005c190b(X86 *RECOMP_CTX c) {
    {   /* 005c190b ADD ESP,0x4 */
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
    c->eip = 0x5c190bu; recomp_jump(c, 0x5c190eu); return;
}
__attribute__((noinline)) void fn_005c190e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae2540u);  /* 005c190e MOV ECX,dword ptr [0xae2540] */
    {   /* 005c1914 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + c->r[1] * 4u + 0xb0u), (uint32_t)(c->r[3]));  /* 005c1916 MOV dword ptr [EDI + ECX*0x4 + 0xb0],EBX */
    {   /* 005c191d CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1922u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5c191du; recomp_jump(c, 0x5c1922u); return;
}
__attribute__((noinline)) void fn_005c1922(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 005c1922 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 005c1926 ADD ESP,0x4 */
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
    {   /* 005c1929 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005c192a MOV ECX,EDI */
    {   /* 005c192c CALL 0x587f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1931u);
        recomp_call(c, 0x587f80u);
    }
    c->eip = 0x5c192cu; recomp_jump(c, 0x5c1931u); return;
}
__attribute__((noinline)) void fn_005c1931(X86 *RECOMP_CTX c) {
    {   /* 005c1931 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005c1932 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5c1932u; recomp_jump(c, 0x5c1933u); return;
}
__attribute__((noinline)) void fn_005c1933(X86 *RECOMP_CTX c) {
    {   /* 005c1933 CALL 0x5c10c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1938u);
        recomp_call(c, 0x5c10c0u);
    }
    c->eip = 0x5c1933u; recomp_jump(c, 0x5c1938u); return;
}
__attribute__((noinline)) void fn_005c1938(X86 *RECOMP_CTX c) {
    {   /* 005c1938 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5c1938u; recomp_jump(c, 0x5c1939u); return;
}
__attribute__((noinline)) void fn_005c1939(X86 *RECOMP_CTX c) {
    {   /* 005c1939 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005c193a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005c193d RET 0x8 */
}
__attribute__((noinline)) void fn_005c1950(X86 *RECOMP_CTX c) {
    {   /* 005c1950 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005c1955 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005c1956 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa29cacu));  /* 005c1958 MOV dword ptr [ESI],0xa29cac */
    if (c->eflags_zf) { c->eip = 0x5c195eu; recomp_jump(c, 0x5c1969u); return; }  /* 005c195e JE 0x5c1969 */
    c->eip = 0x5c195eu; recomp_jump(c, 0x5c1960u); return;
}
__attribute__((noinline)) void fn_005c1960(X86 *RECOMP_CTX c) {
    {   /* 005c1960 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1961 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1966u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c1961u; recomp_jump(c, 0x5c1966u); return;
}
__attribute__((noinline)) void fn_005c1966(X86 *RECOMP_CTX c) {
    {   /* 005c1966 ADD ESP,0x4 */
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
    c->eip = 0x5c1966u; recomp_jump(c, 0x5c1969u); return;
}
__attribute__((noinline)) void fn_005c1969(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005c1969 MOV EAX,ESI */
    {   /* 005c196b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005c196c RET 0x4 */
}
__attribute__((noinline)) void fn_005c1970(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 005c1970 MOV ECX,dword ptr [0xad76b4] */
    {   /* 005c1976 PUSH 0xa29cc8 */
        uint32_t v_ = 0xa29cc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c197b CALL 0x4439b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c1980u);
        recomp_call(c, 0x4439b0u);
    }
    c->eip = 0x5c197bu; recomp_jump(c, 0x5c1980u); return;
}
__attribute__((noinline)) void fn_005c1980(X86 *RECOMP_CTX c) {
    {   /* 005c1980 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c1982u; recomp_jump(c, 0x5c19c6u); return; }  /* 005c1982 JE 0x5c19c6 */
    c->eip = 0x5c1982u; recomp_jump(c, 0x5c1984u); return;
}
__attribute__((noinline)) void fn_005c1984(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 005c1984 MOV EAX,dword ptr [EAX + 0xc] */
    c->r[1] = rd32(0xad51a8u);  /* 005c1987 MOV ECX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[1] + 0x20u));  /* 005c198d MOV ECX,dword ptr [ECX + 0x20] */
    {   /* 005c1990 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1991 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1993 PUSH 0x21 */
        uint32_t v_ = 0x21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1995 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c1996 CALL 0x6953c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c199bu);
        recomp_call(c, 0x6953c0u);
    }
    c->eip = 0x5c1996u; recomp_jump(c, 0x5c199bu); return;
}
__attribute__((noinline)) void fn_005c199b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005c199b MOV ESI,EAX */
    {   /* 005c199d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5c199fu; recomp_jump(c, 0x5c19c5u); return; }  /* 005c199f JE 0x5c19c5 */
    c->eip = 0x5c199fu; recomp_jump(c, 0x5c19a1u); return;
}
__attribute__((noinline)) void fn_005c19a1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005c19a1 MOV ECX,ESI */
    {   /* 005c19a3 CALL 0x69df60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c19a8u);
        recomp_call(c, 0x69df60u);
    }
    c->eip = 0x5c19a3u; recomp_jump(c, 0x5c19a8u); return;
}
__attribute__((noinline)) void fn_005c19a8(X86 *RECOMP_CTX c) {
    {   /* 005c19a8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5c19aau; recomp_jump(c, 0x5c19b5u); return; }  /* 005c19aa JNE 0x5c19b5 */
    c->eip = 0x5c19aau; recomp_jump(c, 0x5c19acu); return;
}
__attribute__((noinline)) void fn_005c19ac(X86 *RECOMP_CTX c) {
    {   /* 005c19ac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005c19ae MOV ECX,ESI */
    {   /* 005c19b0 CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c19b5u);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x5c19b0u; recomp_jump(c, 0x5c19b5u); return;
}
__attribute__((noinline)) void fn_005c19b5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005c19b5 MOV ECX,ESI */
    {   /* 005c19b7 CALL 0x69de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c19bcu);
        recomp_call(c, 0x69de60u);
    }
    c->eip = 0x5c19b7u; recomp_jump(c, 0x5c19bcu); return;
}
__attribute__((noinline)) void fn_005c19bc(X86 *RECOMP_CTX c) {
    {   /* 005c19bc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005c19bd CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5c19c2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5c19bdu; recomp_jump(c, 0x5c19c2u); return;
}
__attribute__((noinline)) void fn_005c19c2(X86 *RECOMP_CTX c) {
    {   /* 005c19c2 ADD ESP,0x4 */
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
    c->eip = 0x5c19c2u; recomp_jump(c, 0x5c19c5u); return;
}
__attribute__((noinline)) void fn_005c19c5(X86 *RECOMP_CTX c) {
    {   /* 005c19c5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5c19c5u; recomp_jump(c, 0x5c19c6u); return;
}
__attribute__((noinline)) void fn_005c19c6(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005c19c6 RET */
}
bool unit_005c0000(X86* c, uint32_t va) {
    switch (va) {
    case 0x5c0000: fn_005c0000(c); return true;
    case 0x5c000a: fn_005c000a(c); return true;
    case 0x5c0022: fn_005c0022(c); return true;
    case 0x5c0026: fn_005c0026(c); return true;
    case 0x5c0031: fn_005c0031(c); return true;
    case 0x5c0036: fn_005c0036(c); return true;
    case 0x5c003b: fn_005c003b(c); return true;
    case 0x5c0042: fn_005c0042(c); return true;
    case 0x5c0049: fn_005c0049(c); return true;
    case 0x5c005d: fn_005c005d(c); return true;
    case 0x5c0061: fn_005c0061(c); return true;
    case 0x5c0068: fn_005c0068(c); return true;
    case 0x5c006e: fn_005c006e(c); return true;
    case 0x5c0071: fn_005c0071(c); return true;
    case 0x5c0073: fn_005c0073(c); return true;
    case 0x5c0083: fn_005c0083(c); return true;
    case 0x5c008a: fn_005c008a(c); return true;
    case 0x5c008e: fn_005c008e(c); return true;
    case 0x5c0092: fn_005c0092(c); return true;
    case 0x5c009a: fn_005c009a(c); return true;
    case 0x5c00ac: fn_005c00ac(c); return true;
    case 0x5c00b4: fn_005c00b4(c); return true;
    case 0x5c00b8: fn_005c00b8(c); return true;
    case 0x5c00bf: fn_005c00bf(c); return true;
    case 0x5c00ca: fn_005c00ca(c); return true;
    case 0x5c00d5: fn_005c00d5(c); return true;
    case 0x5c00dc: fn_005c00dc(c); return true;
    case 0x5c00e0: fn_005c00e0(c); return true;
    case 0x5c00e8: fn_005c00e8(c); return true;
    case 0x5c00ef: fn_005c00ef(c); return true;
    case 0x5c00f6: fn_005c00f6(c); return true;
    case 0x5c0103: fn_005c0103(c); return true;
    case 0x5c0105: fn_005c0105(c); return true;
    case 0x5c0110: fn_005c0110(c); return true;
    case 0x5c0122: fn_005c0122(c); return true;
    case 0x5c0129: fn_005c0129(c); return true;
    case 0x5c0130: fn_005c0130(c); return true;
    case 0x5c0137: fn_005c0137(c); return true;
    case 0x5c0144: fn_005c0144(c); return true;
    case 0x5c014d: fn_005c014d(c); return true;
    case 0x5c014f: fn_005c014f(c); return true;
    case 0x5c015a: fn_005c015a(c); return true;
    case 0x5c0172: fn_005c0172(c); return true;
    case 0x5c0176: fn_005c0176(c); return true;
    case 0x5c017a: fn_005c017a(c); return true;
    case 0x5c017e: fn_005c017e(c); return true;
    case 0x5c0182: fn_005c0182(c); return true;
    case 0x5c0197: fn_005c0197(c); return true;
    case 0x5c01a4: fn_005c01a4(c); return true;
    case 0x5c01bd: fn_005c01bd(c); return true;
    case 0x5c01c8: fn_005c01c8(c); return true;
    case 0x5c01e0: fn_005c01e0(c); return true;
    case 0x5c01e4: fn_005c01e4(c); return true;
    case 0x5c01fc: fn_005c01fc(c); return true;
    case 0x5c0200: fn_005c0200(c); return true;
    case 0x5c0224: fn_005c0224(c); return true;
    case 0x5c022a: fn_005c022a(c); return true;
    case 0x5c022e: fn_005c022e(c); return true;
    case 0x5c023b: fn_005c023b(c); return true;
    case 0x5c0250: fn_005c0250(c); return true;
    case 0x5c025e: fn_005c025e(c); return true;
    case 0x5c0260: fn_005c0260(c); return true;
    case 0x5c0275: fn_005c0275(c); return true;
    case 0x5c0279: fn_005c0279(c); return true;
    case 0x5c0284: fn_005c0284(c); return true;
    case 0x5c0288: fn_005c0288(c); return true;
    case 0x5c0294: fn_005c0294(c); return true;
    case 0x5c02a3: fn_005c02a3(c); return true;
    case 0x5c02ae: fn_005c02ae(c); return true;
    case 0x5c02be: fn_005c02be(c); return true;
    case 0x5c02c9: fn_005c02c9(c); return true;
    case 0x5c02d0: fn_005c02d0(c); return true;
    case 0x5c02d4: fn_005c02d4(c); return true;
    case 0x5c02e9: fn_005c02e9(c); return true;
    case 0x5c02f4: fn_005c02f4(c); return true;
    case 0x5c02fd: fn_005c02fd(c); return true;
    case 0x5c0312: fn_005c0312(c); return true;
    case 0x5c0319: fn_005c0319(c); return true;
    case 0x5c031f: fn_005c031f(c); return true;
    case 0x5c0324: fn_005c0324(c); return true;
    case 0x5c032b: fn_005c032b(c); return true;
    case 0x5c0338: fn_005c0338(c); return true;
    case 0x5c0349: fn_005c0349(c); return true;
    case 0x5c035d: fn_005c035d(c); return true;
    case 0x5c0371: fn_005c0371(c); return true;
    case 0x5c038f: fn_005c038f(c); return true;
    case 0x5c0394: fn_005c0394(c); return true;
    case 0x5c03a4: fn_005c03a4(c); return true;
    case 0x5c03b8: fn_005c03b8(c); return true;
    case 0x5c03c5: fn_005c03c5(c); return true;
    case 0x5c03d1: fn_005c03d1(c); return true;
    case 0x5c03d5: fn_005c03d5(c); return true;
    case 0x5c03d7: fn_005c03d7(c); return true;
    case 0x5c03df: fn_005c03df(c); return true;
    case 0x5c03e9: fn_005c03e9(c); return true;
    case 0x5c03f7: fn_005c03f7(c); return true;
    case 0x5c0409: fn_005c0409(c); return true;
    case 0x5c040e: fn_005c040e(c); return true;
    case 0x5c0411: fn_005c0411(c); return true;
    case 0x5c0429: fn_005c0429(c); return true;
    case 0x5c043c: fn_005c043c(c); return true;
    case 0x5c0441: fn_005c0441(c); return true;
    case 0x5c0451: fn_005c0451(c); return true;
    case 0x5c0460: fn_005c0460(c); return true;
    case 0x5c0476: fn_005c0476(c); return true;
    case 0x5c0494: fn_005c0494(c); return true;
    case 0x5c0499: fn_005c0499(c); return true;
    case 0x5c04a9: fn_005c04a9(c); return true;
    case 0x5c04bd: fn_005c04bd(c); return true;
    case 0x5c04cb: fn_005c04cb(c); return true;
    case 0x5c04d9: fn_005c04d9(c); return true;
    case 0x5c04f1: fn_005c04f1(c); return true;
    case 0x5c04fc: fn_005c04fc(c); return true;
    case 0x5c0500: fn_005c0500(c); return true;
    case 0x5c0514: fn_005c0514(c); return true;
    case 0x5c0523: fn_005c0523(c); return true;
    case 0x5c0527: fn_005c0527(c); return true;
    case 0x5c052f: fn_005c052f(c); return true;
    case 0x5c0533: fn_005c0533(c); return true;
    case 0x5c0539: fn_005c0539(c); return true;
    case 0x5c0540: fn_005c0540(c); return true;
    case 0x5c054e: fn_005c054e(c); return true;
    case 0x5c0553: fn_005c0553(c); return true;
    case 0x5c0557: fn_005c0557(c); return true;
    case 0x5c0566: fn_005c0566(c); return true;
    case 0x5c0573: fn_005c0573(c); return true;
    case 0x5c0579: fn_005c0579(c); return true;
    case 0x5c0580: fn_005c0580(c); return true;
    case 0x5c0586: fn_005c0586(c); return true;
    case 0x5c0589: fn_005c0589(c); return true;
    case 0x5c058f: fn_005c058f(c); return true;
    case 0x5c0592: fn_005c0592(c); return true;
    case 0x5c0598: fn_005c0598(c); return true;
    case 0x5c05b6: fn_005c05b6(c); return true;
    case 0x5c05c6: fn_005c05c6(c); return true;
    case 0x5c05ca: fn_005c05ca(c); return true;
    case 0x5c05e5: fn_005c05e5(c); return true;
    case 0x5c05f0: fn_005c05f0(c); return true;
    case 0x5c0603: fn_005c0603(c); return true;
    case 0x5c0609: fn_005c0609(c); return true;
    case 0x5c060b: fn_005c060b(c); return true;
    case 0x5c0614: fn_005c0614(c); return true;
    case 0x5c061c: fn_005c061c(c); return true;
    case 0x5c062c: fn_005c062c(c); return true;
    case 0x5c0634: fn_005c0634(c); return true;
    case 0x5c0643: fn_005c0643(c); return true;
    case 0x5c0648: fn_005c0648(c); return true;
    case 0x5c0655: fn_005c0655(c); return true;
    case 0x5c0666: fn_005c0666(c); return true;
    case 0x5c067b: fn_005c067b(c); return true;
    case 0x5c0696: fn_005c0696(c); return true;
    case 0x5c06ab: fn_005c06ab(c); return true;
    case 0x5c06b7: fn_005c06b7(c); return true;
    case 0x5c06cc: fn_005c06cc(c); return true;
    case 0x5c06db: fn_005c06db(c); return true;
    case 0x5c06f0: fn_005c06f0(c); return true;
    case 0x5c06f7: fn_005c06f7(c); return true;
    case 0x5c070c: fn_005c070c(c); return true;
    case 0x5c071e: fn_005c071e(c); return true;
    case 0x5c072f: fn_005c072f(c); return true;
    case 0x5c0734: fn_005c0734(c); return true;
    case 0x5c0740: fn_005c0740(c); return true;
    case 0x5c0749: fn_005c0749(c); return true;
    case 0x5c0760: fn_005c0760(c); return true;
    case 0x5c076e: fn_005c076e(c); return true;
    case 0x5c0788: fn_005c0788(c); return true;
    case 0x5c078d: fn_005c078d(c); return true;
    case 0x5c0792: fn_005c0792(c); return true;
    case 0x5c0799: fn_005c0799(c); return true;
    case 0x5c079f: fn_005c079f(c); return true;
    case 0x5c07a4: fn_005c07a4(c); return true;
    case 0x5c07b6: fn_005c07b6(c); return true;
    case 0x5c07bd: fn_005c07bd(c); return true;
    case 0x5c07c5: fn_005c07c5(c); return true;
    case 0x5c07d0: fn_005c07d0(c); return true;
    case 0x5c07dc: fn_005c07dc(c); return true;
    case 0x5c07ea: fn_005c07ea(c); return true;
    case 0x5c07f3: fn_005c07f3(c); return true;
    case 0x5c0800: fn_005c0800(c); return true;
    case 0x5c0806: fn_005c0806(c); return true;
    case 0x5c080e: fn_005c080e(c); return true;
    case 0x5c081a: fn_005c081a(c); return true;
    case 0x5c0824: fn_005c0824(c); return true;
    case 0x5c0838: fn_005c0838(c); return true;
    case 0x5c084d: fn_005c084d(c); return true;
    case 0x5c0852: fn_005c0852(c); return true;
    case 0x5c0860: fn_005c0860(c); return true;
    case 0x5c086a: fn_005c086a(c); return true;
    case 0x5c0875: fn_005c0875(c); return true;
    case 0x5c087d: fn_005c087d(c); return true;
    case 0x5c0894: fn_005c0894(c); return true;
    case 0x5c08a9: fn_005c08a9(c); return true;
    case 0x5c08b1: fn_005c08b1(c); return true;
    case 0x5c08bf: fn_005c08bf(c); return true;
    case 0x5c08d0: fn_005c08d0(c); return true;
    case 0x5c08d9: fn_005c08d9(c); return true;
    case 0x5c08ea: fn_005c08ea(c); return true;
    case 0x5c08ef: fn_005c08ef(c); return true;
    case 0x5c08fa: fn_005c08fa(c); return true;
    case 0x5c08fc: fn_005c08fc(c); return true;
    case 0x5c0904: fn_005c0904(c); return true;
    case 0x5c0906: fn_005c0906(c); return true;
    case 0x5c0917: fn_005c0917(c); return true;
    case 0x5c0922: fn_005c0922(c); return true;
    case 0x5c092b: fn_005c092b(c); return true;
    case 0x5c092c: fn_005c092c(c); return true;
    case 0x5c0933: fn_005c0933(c); return true;
    case 0x5c0939: fn_005c0939(c); return true;
    case 0x5c093c: fn_005c093c(c); return true;
    case 0x5c0945: fn_005c0945(c); return true;
    case 0x5c0949: fn_005c0949(c); return true;
    case 0x5c0952: fn_005c0952(c); return true;
    case 0x5c095b: fn_005c095b(c); return true;
    case 0x5c0977: fn_005c0977(c); return true;
    case 0x5c097d: fn_005c097d(c); return true;
    case 0x5c0994: fn_005c0994(c); return true;
    case 0x5c09a0: fn_005c09a0(c); return true;
    case 0x5c09c4: fn_005c09c4(c); return true;
    case 0x5c09d7: fn_005c09d7(c); return true;
    case 0x5c09de: fn_005c09de(c); return true;
    case 0x5c09e4: fn_005c09e4(c); return true;
    case 0x5c09f7: fn_005c09f7(c); return true;
    case 0x5c09fd: fn_005c09fd(c); return true;
    case 0x5c0a04: fn_005c0a04(c); return true;
    case 0x5c0a06: fn_005c0a06(c); return true;
    case 0x5c0a0d: fn_005c0a0d(c); return true;
    case 0x5c0a11: fn_005c0a11(c); return true;
    case 0x5c0a1a: fn_005c0a1a(c); return true;
    case 0x5c0a22: fn_005c0a22(c); return true;
    case 0x5c0a32: fn_005c0a32(c); return true;
    case 0x5c0a4e: fn_005c0a4e(c); return true;
    case 0x5c0a53: fn_005c0a53(c); return true;
    case 0x5c0a68: fn_005c0a68(c); return true;
    case 0x5c0a7c: fn_005c0a7c(c); return true;
    case 0x5c0a83: fn_005c0a83(c); return true;
    case 0x5c0a90: fn_005c0a90(c); return true;
    case 0x5c0aaa: fn_005c0aaa(c); return true;
    case 0x5c0ab0: fn_005c0ab0(c); return true;
    case 0x5c0aca: fn_005c0aca(c); return true;
    case 0x5c0ade: fn_005c0ade(c); return true;
    case 0x5c0ae7: fn_005c0ae7(c); return true;
    case 0x5c0aef: fn_005c0aef(c); return true;
    case 0x5c0af5: fn_005c0af5(c); return true;
    case 0x5c0aff: fn_005c0aff(c); return true;
    case 0x5c0b02: fn_005c0b02(c); return true;
    case 0x5c0b20: fn_005c0b20(c); return true;
    case 0x5c0b29: fn_005c0b29(c); return true;
    case 0x5c0b2d: fn_005c0b2d(c); return true;
    case 0x5c0b33: fn_005c0b33(c); return true;
    case 0x5c0b3d: fn_005c0b3d(c); return true;
    case 0x5c0b53: fn_005c0b53(c); return true;
    case 0x5c0b59: fn_005c0b59(c); return true;
    case 0x5c0b62: fn_005c0b62(c); return true;
    case 0x5c0b72: fn_005c0b72(c); return true;
    case 0x5c0b7b: fn_005c0b7b(c); return true;
    case 0x5c0b96: fn_005c0b96(c); return true;
    case 0x5c0ba9: fn_005c0ba9(c); return true;
    case 0x5c0bb2: fn_005c0bb2(c); return true;
    case 0x5c0bbb: fn_005c0bbb(c); return true;
    case 0x5c0bc4: fn_005c0bc4(c); return true;
    case 0x5c0bc5: fn_005c0bc5(c); return true;
    case 0x5c0bd0: fn_005c0bd0(c); return true;
    case 0x5c0c0a: fn_005c0c0a(c); return true;
    case 0x5c0c11: fn_005c0c11(c); return true;
    case 0x5c0c19: fn_005c0c19(c); return true;
    case 0x5c0c1e: fn_005c0c1e(c); return true;
    case 0x5c0c27: fn_005c0c27(c); return true;
    case 0x5c0c3b: fn_005c0c3b(c); return true;
    case 0x5c0c40: fn_005c0c40(c); return true;
    case 0x5c0c4c: fn_005c0c4c(c); return true;
    case 0x5c0c5a: fn_005c0c5a(c); return true;
    case 0x5c0c6e: fn_005c0c6e(c); return true;
    case 0x5c0c70: fn_005c0c70(c); return true;
    case 0x5c0c79: fn_005c0c79(c); return true;
    case 0x5c0c7d: fn_005c0c7d(c); return true;
    case 0x5c0c89: fn_005c0c89(c); return true;
    case 0x5c0c98: fn_005c0c98(c); return true;
    case 0x5c0c9a: fn_005c0c9a(c); return true;
    case 0x5c0ca7: fn_005c0ca7(c); return true;
    case 0x5c0caf: fn_005c0caf(c); return true;
    case 0x5c0cb3: fn_005c0cb3(c); return true;
    case 0x5c0cc0: fn_005c0cc0(c); return true;
    case 0x5c0ccc: fn_005c0ccc(c); return true;
    case 0x5c0cdb: fn_005c0cdb(c); return true;
    case 0x5c0cdf: fn_005c0cdf(c); return true;
    case 0x5c0ceb: fn_005c0ceb(c); return true;
    case 0x5c0cfa: fn_005c0cfa(c); return true;
    case 0x5c0cfc: fn_005c0cfc(c); return true;
    case 0x5c0cfe: fn_005c0cfe(c); return true;
    case 0x5c0d02: fn_005c0d02(c); return true;
    case 0x5c0d0b: fn_005c0d0b(c); return true;
    case 0x5c0d14: fn_005c0d14(c); return true;
    case 0x5c0d30: fn_005c0d30(c); return true;
    case 0x5c0d36: fn_005c0d36(c); return true;
    case 0x5c0d48: fn_005c0d48(c); return true;
    case 0x5c0d57: fn_005c0d57(c); return true;
    case 0x5c0d61: fn_005c0d61(c); return true;
    case 0x5c0d72: fn_005c0d72(c); return true;
    case 0x5c0d8b: fn_005c0d8b(c); return true;
    case 0x5c0d9a: fn_005c0d9a(c); return true;
    case 0x5c0da2: fn_005c0da2(c); return true;
    case 0x5c0da9: fn_005c0da9(c); return true;
    case 0x5c0dbb: fn_005c0dbb(c); return true;
    case 0x5c0dc2: fn_005c0dc2(c); return true;
    case 0x5c0dc4: fn_005c0dc4(c); return true;
    case 0x5c0dde: fn_005c0dde(c); return true;
    case 0x5c0def: fn_005c0def(c); return true;
    case 0x5c0df5: fn_005c0df5(c); return true;
    case 0x5c0df9: fn_005c0df9(c); return true;
    case 0x5c0e01: fn_005c0e01(c); return true;
    case 0x5c0e05: fn_005c0e05(c); return true;
    case 0x5c0e15: fn_005c0e15(c); return true;
    case 0x5c0e1e: fn_005c0e1e(c); return true;
    case 0x5c0e25: fn_005c0e25(c); return true;
    case 0x5c0e2b: fn_005c0e2b(c); return true;
    case 0x5c0e34: fn_005c0e34(c); return true;
    case 0x5c0e3d: fn_005c0e3d(c); return true;
    case 0x5c0e4f: fn_005c0e4f(c); return true;
    case 0x5c0e5e: fn_005c0e5e(c); return true;
    case 0x5c0e69: fn_005c0e69(c); return true;
    case 0x5c0e72: fn_005c0e72(c); return true;
    case 0x5c0e79: fn_005c0e79(c); return true;
    case 0x5c0e7d: fn_005c0e7d(c); return true;
    case 0x5c0e86: fn_005c0e86(c); return true;
    case 0x5c0e8e: fn_005c0e8e(c); return true;
    case 0x5c0e90: fn_005c0e90(c); return true;
    case 0x5c0e99: fn_005c0e99(c); return true;
    case 0x5c0ea0: fn_005c0ea0(c); return true;
    case 0x5c0eb5: fn_005c0eb5(c); return true;
    case 0x5c0eb9: fn_005c0eb9(c); return true;
    case 0x5c0ebd: fn_005c0ebd(c); return true;
    case 0x5c0ec4: fn_005c0ec4(c); return true;
    case 0x5c0eca: fn_005c0eca(c); return true;
    case 0x5c0ed2: fn_005c0ed2(c); return true;
    case 0x5c0ed6: fn_005c0ed6(c); return true;
    case 0x5c0edd: fn_005c0edd(c); return true;
    case 0x5c0ee6: fn_005c0ee6(c); return true;
    case 0x5c0ef5: fn_005c0ef5(c); return true;
    case 0x5c0ef7: fn_005c0ef7(c); return true;
    case 0x5c0f02: fn_005c0f02(c); return true;
    case 0x5c0f22: fn_005c0f22(c); return true;
    case 0x5c0f27: fn_005c0f27(c); return true;
    case 0x5c0f29: fn_005c0f29(c); return true;
    case 0x5c0f30: fn_005c0f30(c); return true;
    case 0x5c0f39: fn_005c0f39(c); return true;
    case 0x5c0f3b: fn_005c0f3b(c); return true;
    case 0x5c0f3f: fn_005c0f3f(c); return true;
    case 0x5c0f46: fn_005c0f46(c); return true;
    case 0x5c0f51: fn_005c0f51(c); return true;
    case 0x5c0f58: fn_005c0f58(c); return true;
    case 0x5c0f68: fn_005c0f68(c); return true;
    case 0x5c0f75: fn_005c0f75(c); return true;
    case 0x5c0f7e: fn_005c0f7e(c); return true;
    case 0x5c0f87: fn_005c0f87(c); return true;
    case 0x5c0f8c: fn_005c0f8c(c); return true;
    case 0x5c0f95: fn_005c0f95(c); return true;
    case 0x5c0fa0: fn_005c0fa0(c); return true;
    case 0x5c0fb7: fn_005c0fb7(c); return true;
    case 0x5c0fc6: fn_005c0fc6(c); return true;
    case 0x5c0fce: fn_005c0fce(c); return true;
    case 0x5c0fd5: fn_005c0fd5(c); return true;
    case 0x5c0fe8: fn_005c0fe8(c); return true;
    case 0x5c0ff2: fn_005c0ff2(c); return true;
    case 0x5c0ff7: fn_005c0ff7(c); return true;
    case 0x5c1002: fn_005c1002(c); return true;
    case 0x5c1006: fn_005c1006(c); return true;
    case 0x5c1036: fn_005c1036(c); return true;
    case 0x5c1056: fn_005c1056(c); return true;
    case 0x5c105b: fn_005c105b(c); return true;
    case 0x5c1073: fn_005c1073(c); return true;
    case 0x5c1076: fn_005c1076(c); return true;
    case 0x5c1081: fn_005c1081(c); return true;
    case 0x5c1088: fn_005c1088(c); return true;
    case 0x5c108e: fn_005c108e(c); return true;
    case 0x5c1093: fn_005c1093(c); return true;
    case 0x5c1094: fn_005c1094(c); return true;
    case 0x5c10af: fn_005c10af(c); return true;
    case 0x5c10c0: fn_005c10c0(c); return true;
    case 0x5c10cb: fn_005c10cb(c); return true;
    case 0x5c10d8: fn_005c10d8(c); return true;
    case 0x5c10e0: fn_005c10e0(c); return true;
    case 0x5c10ea: fn_005c10ea(c); return true;
    case 0x5c10fb: fn_005c10fb(c); return true;
    case 0x5c1101: fn_005c1101(c); return true;
    case 0x5c110e: fn_005c110e(c); return true;
    case 0x5c1115: fn_005c1115(c); return true;
    case 0x5c111b: fn_005c111b(c); return true;
    case 0x5c1120: fn_005c1120(c); return true;
    case 0x5c1125: fn_005c1125(c); return true;
    case 0x5c112a: fn_005c112a(c); return true;
    case 0x5c112f: fn_005c112f(c); return true;
    case 0x5c1136: fn_005c1136(c); return true;
    case 0x5c1140: fn_005c1140(c); return true;
    case 0x5c1149: fn_005c1149(c); return true;
    case 0x5c1150: fn_005c1150(c); return true;
    case 0x5c115b: fn_005c115b(c); return true;
    case 0x5c116c: fn_005c116c(c); return true;
    case 0x5c1171: fn_005c1171(c); return true;
    case 0x5c1181: fn_005c1181(c); return true;
    case 0x5c1186: fn_005c1186(c); return true;
    case 0x5c118d: fn_005c118d(c); return true;
    case 0x5c118e: fn_005c118e(c); return true;
    case 0x5c1190: fn_005c1190(c); return true;
    case 0x5c119a: fn_005c119a(c); return true;
    case 0x5c11a1: fn_005c11a1(c); return true;
    case 0x5c11ab: fn_005c11ab(c); return true;
    case 0x5c11b5: fn_005c11b5(c); return true;
    case 0x5c11bf: fn_005c11bf(c); return true;
    case 0x5c11c9: fn_005c11c9(c); return true;
    case 0x5c11d3: fn_005c11d3(c); return true;
    case 0x5c11dd: fn_005c11dd(c); return true;
    case 0x5c11e7: fn_005c11e7(c); return true;
    case 0x5c11f1: fn_005c11f1(c); return true;
    case 0x5c11fb: fn_005c11fb(c); return true;
    case 0x5c1205: fn_005c1205(c); return true;
    case 0x5c120c: fn_005c120c(c); return true;
    case 0x5c1260: fn_005c1260(c); return true;
    case 0x5c1276: fn_005c1276(c); return true;
    case 0x5c1282: fn_005c1282(c); return true;
    case 0x5c1287: fn_005c1287(c); return true;
    case 0x5c1294: fn_005c1294(c); return true;
    case 0x5c129c: fn_005c129c(c); return true;
    case 0x5c12cb: fn_005c12cb(c); return true;
    case 0x5c12d9: fn_005c12d9(c); return true;
    case 0x5c12ed: fn_005c12ed(c); return true;
    case 0x5c12fa: fn_005c12fa(c); return true;
    case 0x5c130b: fn_005c130b(c); return true;
    case 0x5c1316: fn_005c1316(c); return true;
    case 0x5c1320: fn_005c1320(c); return true;
    case 0x5c1330: fn_005c1330(c); return true;
    case 0x5c133f: fn_005c133f(c); return true;
    case 0x5c134c: fn_005c134c(c); return true;
    case 0x5c1357: fn_005c1357(c); return true;
    case 0x5c135f: fn_005c135f(c); return true;
    case 0x5c136e: fn_005c136e(c); return true;
    case 0x5c1373: fn_005c1373(c); return true;
    case 0x5c1380: fn_005c1380(c); return true;
    case 0x5c1391: fn_005c1391(c); return true;
    case 0x5c13a6: fn_005c13a6(c); return true;
    case 0x5c13c1: fn_005c13c1(c); return true;
    case 0x5c13d6: fn_005c13d6(c); return true;
    case 0x5c13e2: fn_005c13e2(c); return true;
    case 0x5c13f7: fn_005c13f7(c); return true;
    case 0x5c1406: fn_005c1406(c); return true;
    case 0x5c141b: fn_005c141b(c); return true;
    case 0x5c1422: fn_005c1422(c); return true;
    case 0x5c1437: fn_005c1437(c); return true;
    case 0x5c1449: fn_005c1449(c); return true;
    case 0x5c1457: fn_005c1457(c); return true;
    case 0x5c145c: fn_005c145c(c); return true;
    case 0x5c1468: fn_005c1468(c); return true;
    case 0x5c146e: fn_005c146e(c); return true;
    case 0x5c1485: fn_005c1485(c); return true;
    case 0x5c148e: fn_005c148e(c); return true;
    case 0x5c1496: fn_005c1496(c); return true;
    case 0x5c149f: fn_005c149f(c); return true;
    case 0x5c14ac: fn_005c14ac(c); return true;
    case 0x5c14b7: fn_005c14b7(c); return true;
    case 0x5c14c7: fn_005c14c7(c); return true;
    case 0x5c14db: fn_005c14db(c); return true;
    case 0x5c14e4: fn_005c14e4(c); return true;
    case 0x5c14ec: fn_005c14ec(c); return true;
    case 0x5c1501: fn_005c1501(c); return true;
    case 0x5c1511: fn_005c1511(c); return true;
    case 0x5c151b: fn_005c151b(c); return true;
    case 0x5c1520: fn_005c1520(c); return true;
    case 0x5c152a: fn_005c152a(c); return true;
    case 0x5c152e: fn_005c152e(c); return true;
    case 0x5c1532: fn_005c1532(c); return true;
    case 0x5c1536: fn_005c1536(c); return true;
    case 0x5c154a: fn_005c154a(c); return true;
    case 0x5c155a: fn_005c155a(c); return true;
    case 0x5c1564: fn_005c1564(c); return true;
    case 0x5c1567: fn_005c1567(c); return true;
    case 0x5c156c: fn_005c156c(c); return true;
    case 0x5c1573: fn_005c1573(c); return true;
    case 0x5c1579: fn_005c1579(c); return true;
    case 0x5c157c: fn_005c157c(c); return true;
    case 0x5c157d: fn_005c157d(c); return true;
    case 0x5c1583: fn_005c1583(c); return true;
    case 0x5c1595: fn_005c1595(c); return true;
    case 0x5c15a0: fn_005c15a0(c); return true;
    case 0x5c15b1: fn_005c15b1(c); return true;
    case 0x5c15c0: fn_005c15c0(c); return true;
    case 0x5c15c5: fn_005c15c5(c); return true;
    case 0x5c15d0: fn_005c15d0(c); return true;
    case 0x5c15e3: fn_005c15e3(c); return true;
    case 0x5c15ed: fn_005c15ed(c); return true;
    case 0x5c15ff: fn_005c15ff(c); return true;
    case 0x5c1610: fn_005c1610(c); return true;
    case 0x5c1619: fn_005c1619(c); return true;
    case 0x5c1622: fn_005c1622(c); return true;
    case 0x5c1634: fn_005c1634(c); return true;
    case 0x5c1648: fn_005c1648(c); return true;
    case 0x5c165d: fn_005c165d(c); return true;
    case 0x5c166e: fn_005c166e(c); return true;
    case 0x5c1673: fn_005c1673(c); return true;
    case 0x5c167c: fn_005c167c(c); return true;
    case 0x5c168e: fn_005c168e(c); return true;
    case 0x5c16a2: fn_005c16a2(c); return true;
    case 0x5c16b7: fn_005c16b7(c); return true;
    case 0x5c16cc: fn_005c16cc(c); return true;
    case 0x5c16d1: fn_005c16d1(c); return true;
    case 0x5c16da: fn_005c16da(c); return true;
    case 0x5c16ec: fn_005c16ec(c); return true;
    case 0x5c1700: fn_005c1700(c); return true;
    case 0x5c1715: fn_005c1715(c); return true;
    case 0x5c1726: fn_005c1726(c); return true;
    case 0x5c1730: fn_005c1730(c); return true;
    case 0x5c1735: fn_005c1735(c); return true;
    case 0x5c173e: fn_005c173e(c); return true;
    case 0x5c1750: fn_005c1750(c); return true;
    case 0x5c1764: fn_005c1764(c); return true;
    case 0x5c1779: fn_005c1779(c); return true;
    case 0x5c1783: fn_005c1783(c); return true;
    case 0x5c178b: fn_005c178b(c); return true;
    case 0x5c179d: fn_005c179d(c); return true;
    case 0x5c17b8: fn_005c17b8(c); return true;
    case 0x5c17d1: fn_005c17d1(c); return true;
    case 0x5c17e0: fn_005c17e0(c); return true;
    case 0x5c17e1: fn_005c17e1(c); return true;
    case 0x5c17f0: fn_005c17f0(c); return true;
    case 0x5c1800: fn_005c1800(c); return true;
    case 0x5c180b: fn_005c180b(c); return true;
    case 0x5c1821: fn_005c1821(c); return true;
    case 0x5c1827: fn_005c1827(c); return true;
    case 0x5c1834: fn_005c1834(c); return true;
    case 0x5c183e: fn_005c183e(c); return true;
    case 0x5c1843: fn_005c1843(c); return true;
    case 0x5c1845: fn_005c1845(c); return true;
    case 0x5c1853: fn_005c1853(c); return true;
    case 0x5c1858: fn_005c1858(c); return true;
    case 0x5c185a: fn_005c185a(c); return true;
    case 0x5c1868: fn_005c1868(c); return true;
    case 0x5c186d: fn_005c186d(c); return true;
    case 0x5c186f: fn_005c186f(c); return true;
    case 0x5c187d: fn_005c187d(c); return true;
    case 0x5c1882: fn_005c1882(c); return true;
    case 0x5c1884: fn_005c1884(c); return true;
    case 0x5c1897: fn_005c1897(c); return true;
    case 0x5c18a1: fn_005c18a1(c); return true;
    case 0x5c18a6: fn_005c18a6(c); return true;
    case 0x5c18aa: fn_005c18aa(c); return true;
    case 0x5c18b1: fn_005c18b1(c); return true;
    case 0x5c18b7: fn_005c18b7(c); return true;
    case 0x5c18c7: fn_005c18c7(c); return true;
    case 0x5c18cd: fn_005c18cd(c); return true;
    case 0x5c18df: fn_005c18df(c); return true;
    case 0x5c18e6: fn_005c18e6(c); return true;
    case 0x5c18ee: fn_005c18ee(c); return true;
    case 0x5c18fe: fn_005c18fe(c); return true;
    case 0x5c1905: fn_005c1905(c); return true;
    case 0x5c190b: fn_005c190b(c); return true;
    case 0x5c190e: fn_005c190e(c); return true;
    case 0x5c1922: fn_005c1922(c); return true;
    case 0x5c1931: fn_005c1931(c); return true;
    case 0x5c1933: fn_005c1933(c); return true;
    case 0x5c1938: fn_005c1938(c); return true;
    case 0x5c1939: fn_005c1939(c); return true;
    case 0x5c1950: fn_005c1950(c); return true;
    case 0x5c1960: fn_005c1960(c); return true;
    case 0x5c1966: fn_005c1966(c); return true;
    case 0x5c1969: fn_005c1969(c); return true;
    case 0x5c1970: fn_005c1970(c); return true;
    case 0x5c1980: fn_005c1980(c); return true;
    case 0x5c1984: fn_005c1984(c); return true;
    case 0x5c199b: fn_005c199b(c); return true;
    case 0x5c19a1: fn_005c19a1(c); return true;
    case 0x5c19a8: fn_005c19a8(c); return true;
    case 0x5c19ac: fn_005c19ac(c); return true;
    case 0x5c19b5: fn_005c19b5(c); return true;
    case 0x5c19bc: fn_005c19bc(c); return true;
    case 0x5c19c2: fn_005c19c2(c); return true;
    case 0x5c19c5: fn_005c19c5(c); return true;
    case 0x5c19c6: fn_005c19c6(c); return true;
    default: return false;
    }
}
