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
__attribute__((noinline)) void fn_007c0010(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 007c0010 MOV dword ptr [ESP + 0x18],0x0 */
    c->eip = 0x7c0018u; recomp_jump(c, 0x7c0028u); return;  /* 007c0018 JMP 0x7c0028 */
}
__attribute__((noinline)) void fn_007c001a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 007c001a FLD float ptr [0x9eb4e0] */
    {   /* 007c0020 FDIV float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 007c0024 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x7c0024u; recomp_jump(c, 0x7c0028u); return;
}
__attribute__((noinline)) void fn_007c0028(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x18u));  /* 007c0028 MOV EAX,dword ptr [EDI + 0x18] */
    {   /* 007c002b DEC EAX */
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
    {   /* 007c002c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_sf) { c->eip = 0x7c002du; recomp_jump(c, 0x7c00cau); return; }  /* 007c002d JS 0x7c00ca */
    c->eip = 0x7c002du; recomp_jump(c, 0x7c0033u); return;
}
__attribute__((noinline)) void fn_007c0033(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 007c0033 MOV EBX,EAX */
    c->r[3] = shl32_f(c, c->r[3], 0x6u);  /* 007c0035 SHL EBX,0x6 */
    {   /* 007c0038 INC EAX */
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 007c0039 MOV dword ptr [ESP + 0x3c],EAX */
    c->r[1] = c->r[1];  /* 007c003d LEA ECX,dword ptr [ECX] */
    c->eip = 0x7c003du; recomp_jump(c, 0x7c0040u); return;
}
__attribute__((noinline)) void fn_007c0040(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x14u));  /* 007c0040 MOV ESI,dword ptr [EDI + 0x14] */
    c->r[1] = rd32((c->r[6] + c->r[3] + 0x8u));  /* 007c0043 MOV ECX,dword ptr [ESI + EBX*0x1 + 0x8] */
    c->r[0] = rd32((c->r[6] + c->r[3] + 0x4u));  /* 007c0047 MOV EAX,dword ptr [ESI + EBX*0x1 + 0x4] */
    c->r[2] = rd32((c->r[6] + c->r[3] + 0x18u));  /* 007c004b MOV EDX,dword ptr [ESI + EBX*0x1 + 0x18] */
    {   /* 007c004f ADD ESI,EBX */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 007c0051 MOV dword ptr [ESP + 0x2c],ECX */
    c->r[1] = (c->r[4] + 0x20u);  /* 007c0055 LEA ECX,dword ptr [ESP + 0x20] */
    wr16((c->r[4] + 0x20u), (uint16_t)(0xffffu));  /* 007c0059 MOV word ptr [ESP + 0x20],0xffff */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 007c0060 MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 007c0068 MOV dword ptr [ESP + 0x28],EAX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 007c006c MOV dword ptr [ESP + 0x34],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 007c0070 MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 007c0073 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0074 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0075 CALL 0x7c5820 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c007au);
        recomp_call(c, 0x7c5820u);
    }
    c->eip = 0x7c0075u; recomp_jump(c, 0x7c007au); return;
}
__attribute__((noinline)) void fn_007c007a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007c007a MOV EAX,dword ptr [ESI + 0x4] */
    c->r[1] = rd32((c->r[0] + 0x98u));  /* 007c007d MOV ECX,dword ptr [EAX + 0x98] */
    {   /* 007c0083 ADD ESP,0x8 */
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
    {   /* 007c0086 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7c0088u; recomp_jump(c, 0x7c0098u); return; }  /* 007c0088 JE 0x7c0098 */
    c->eip = 0x7c0088u; recomp_jump(c, 0x7c008au); return;
}
__attribute__((noinline)) void fn_007c008a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 007c008a LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007c008e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c008f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0090 CALL 0x7bbe80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0095u);
        recomp_call(c, 0x7bbe80u);
    }
    c->eip = 0x7c0090u; recomp_jump(c, 0x7c0095u); return;
}
__attribute__((noinline)) void fn_007c0095(X86 *RECOMP_CTX c) {
    {   /* 007c0095 ADD ESP,0x8 */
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
    c->eip = 0x7c0095u; recomp_jump(c, 0x7c0098u); return;
}
__attribute__((noinline)) void fn_007c0098(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 007c0098 MOV ESI,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[6] + 0x98u));  /* 007c009b MOV EAX,dword ptr [ESI + 0x98] */
    {   /* 007c00a1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7c00a3u; recomp_jump(c, 0x7c00b3u); return; }  /* 007c00a3 JE 0x7c00b3 */
    c->eip = 0x7c00a3u; recomp_jump(c, 0x7c00a5u); return;
}
__attribute__((noinline)) void fn_007c00a5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x20u);  /* 007c00a5 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 007c00a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c00aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c00ab CALL 0x7bbe80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c00b0u);
        recomp_call(c, 0x7bbe80u);
    }
    c->eip = 0x7c00abu; recomp_jump(c, 0x7c00b0u); return;
}
__attribute__((noinline)) void fn_007c00b0(X86 *RECOMP_CTX c) {
    {   /* 007c00b0 ADD ESP,0x8 */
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
    c->eip = 0x7c00b0u; recomp_jump(c, 0x7c00b3u); return;
}
__attribute__((noinline)) void fn_007c00b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 007c00b3 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 007c00b7 SUB EBX,0x40 */
        uint32_t a_ = c->r[3], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007c00ba DEC EAX */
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 007c00bb MOV dword ptr [ESP + 0x3c],EAX */
    if (!c->eflags_zf) { c->eip = 0x7c00bfu; recomp_jump(c, 0x7c0040u); return; }  /* 007c00bf JNE 0x7c0040 */
    c->eip = 0x7c00bfu; recomp_jump(c, 0x7c00c5u); return;
}
__attribute__((noinline)) void fn_007c00c5(X86 *RECOMP_CTX c) {
    c->r[6] = 0x1u;  /* 007c00c5 MOV ESI,0x1 */
    c->eip = 0x7c00c5u; recomp_jump(c, 0x7c00cau); return;
}
__attribute__((noinline)) void fn_007c00ca(X86 *RECOMP_CTX c) {
    {   /* 007c00ca PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c00cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 007c00cd MOV ECX,EBP */
    wr32((c->r[7] + 0x18u), (uint32_t)(0x0u));  /* 007c00cf MOV dword ptr [EDI + 0x18],0x0 */
    {   /* 007c00d6 CALL 0x74f730 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c00dbu);
        recomp_call(c, 0x74f730u);
    }
    c->eip = 0x7c00d6u; recomp_jump(c, 0x7c00dbu); return;
}
__attribute__((noinline)) void fn_007c00db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49468u);  /* 007c00db MOV EAX,dword ptr [0xb49468] */
    {   /* 007c00e0 CMP dword ptr [EAX + 0x4],ESI */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7c00e3u; recomp_jump(c, 0x7c00f4u); return; }  /* 007c00e3 JNE 0x7c00f4 */
    c->eip = 0x7c00e3u; recomp_jump(c, 0x7c00e5u); return;
}
__attribute__((noinline)) void fn_007c00e5(X86 *RECOMP_CTX c) {
    {   /* 007c00e5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007c00e6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007c00e7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = 0x2u;  /* 007c00e8 MOV EAX,0x2 */
    {   /* 007c00ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007c00ee ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007c00f1 RET 0x8 */
}
__attribute__((noinline)) void fn_007c00f4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 007c00f4 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007c00f8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c00f9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007c00fa MOV ECX,EDI */
    {   /* 007c00fc CALL 0x7befa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0101u);
        recomp_call(c, 0x7befa0u);
    }
    c->eip = 0x7c00fcu; recomp_jump(c, 0x7c0101u); return;
}
__attribute__((noinline)) void fn_007c0101(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb49468u);  /* 007c0101 MOV EDX,dword ptr [0xb49468] */
    {   /* 007c0107 CMP dword ptr [EDX + 0x4],ESI */
        uint32_t ad_ = (c->r[2] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7c010au; recomp_jump(c, 0x7c00e5u); return; }  /* 007c010a JE 0x7c00e5 */
    c->eip = 0x7c010au; recomp_jump(c, 0x7c010cu); return;
}
__attribute__((noinline)) void fn_007c010c(X86 *RECOMP_CTX c) {
    {   /* 007c010c CMP dword ptr [EDI + 0xc],0x2 */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 007c0110 MOV EAX,dword ptr [EDI + 0x10] */
    wr32((c->r[7] + 0x10u), (uint32_t)(0x0u));  /* 007c0113 MOV dword ptr [EDI + 0x10],0x0 */
    if (!c->eflags_zf) { c->eip = 0x7c011au; recomp_jump(c, 0x7c01d9u); return; }  /* 007c011a JNE 0x7c01d9 */
    c->eip = 0x7c011au; recomp_jump(c, 0x7c0120u); return;
}
__attribute__((noinline)) void fn_007c0120(X86 *RECOMP_CTX c) {
    {   /* 007c0120 CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x7c0122u; recomp_jump(c, 0x7c01d9u); return; }  /* 007c0122 JNE 0x7c01d9 */
    c->eip = 0x7c0122u; recomp_jump(c, 0x7c0128u); return;
}
__attribute__((noinline)) void fn_007c0128(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x110u));  /* 007c0128 MOV EAX,dword ptr [EBP + 0x110] */
    {   /* 007c012e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7c0130u; recomp_jump(c, 0x7c01cdu); return; }  /* 007c0130 JE 0x7c01cd */
    c->eip = 0x7c0130u; recomp_jump(c, 0x7c0136u); return;
}
__attribute__((noinline)) void fn_007c0136(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->fs_base + 0x2cu));  /* 007c0136 MOV ESI,dword ptr FS:[0x2c] */
    c->r[7] = rd32(0xb54440u);  /* 007c013d MOV EDI,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u));  /* 007c0143 MOV EAX,dword ptr [ESI + EDI*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c0146 MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007c014c CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7c0152u; recomp_jump(c, 0x7c0178u); return; }  /* 007c0152 JAE 0x7c0178 */
    c->eip = 0x7c0152u; recomp_jump(c, 0x7c0154u); return;
}
__attribute__((noinline)) void fn_007c0154(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 007c0154 MOV EBX,EAX */
    c->r[1] = rd32((c->r[3] + 0x1a4u));  /* 007c0156 MOV ECX,dword ptr [EBX + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4b590u));  /* 007c015c MOV dword ptr [ECX],0xa4b590 */
    reob_stop(c,6u,0x7c0162u); return;  /* 007c0162 RDTSC */
    c->eip = 0x7c0162u; recomp_jump(c, 0x7c0164u); return;
}
__attribute__((noinline)) void fn_007c0164(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 007c0164 MOV dword ptr [ESP + 0x3c],EAX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 007c0168 MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007c016c MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007c016f ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    wr32((c->r[3] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c0172 MOV dword ptr [EBX + 0x1a4],ECX */
    c->eip = 0x7c0172u; recomp_jump(c, 0x7c0178u); return;
}
__attribute__((noinline)) void fn_007c0178(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 007c0178 MOV EAX,dword ptr [EBP + 0x10] */
    c->r[1] = c->r[0];  /* 007c017b MOV ECX,EAX */
    {   /* 007c017d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c017e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 007c017f LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 007c0183 CALL 0x7bc040 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0188u);
        recomp_call(c, 0x7bc040u);
    }
    c->eip = 0x7c0183u; recomp_jump(c, 0x7c0188u); return;
}
__attribute__((noinline)) void fn_007c0188(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x20u);  /* 007c0188 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 007c018c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c018d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c018e CALL 0x7c5c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0193u);
        recomp_call(c, 0x7c5c60u);
    }
    c->eip = 0x7c018eu; recomp_jump(c, 0x7c0193u); return;
}
__attribute__((noinline)) void fn_007c0193(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u));  /* 007c0193 MOV EAX,dword ptr [ESI + EDI*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c0196 MOV ECX,dword ptr [EAX + 0x1a4] */
    c->r[2] = rd32((c->r[0] + 0x1a8u));  /* 007c019c MOV EDX,dword ptr [EAX + 0x1a8] */
    {   /* 007c01a2 ADD ESP,0x8 */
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
    {   /* 007c01a5 CMP ECX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x7c01a7u; recomp_jump(c, 0x7c01cdu); return; }  /* 007c01a7 JAE 0x7c01cd */
    c->eip = 0x7c01a7u; recomp_jump(c, 0x7c01a9u); return;
}
__attribute__((noinline)) void fn_007c01a9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007c01a9 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007c01ab MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007c01b1 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7c01b7u); return;  /* 007c01b7 RDTSC */
    c->eip = 0x7c01b7u; recomp_jump(c, 0x7c01b9u); return;
}
__attribute__((noinline)) void fn_007c01b9(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 007c01b9 MOV dword ptr [ESP + 0x3c],EAX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 007c01bd MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007c01c1 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007c01c4 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c01c7 MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7c01c7u; recomp_jump(c, 0x7c01cdu); return;
}
__attribute__((noinline)) void fn_007c01cd(X86 *RECOMP_CTX c) {
    {   /* 007c01cd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007c01ce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007c01cf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007c01d0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007c01d2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007c01d3 ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007c01d6 RET 0x8 */
}
__attribute__((noinline)) void fn_007c01d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 007c01d9 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32(c->r[7]);  /* 007c01dc MOV EAX,dword ptr [EDI] */
    {   /* 007c01de PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c01df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c01e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007c01e2 MOV ECX,EDI */
    {   /* 007c01e4 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7c01e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7c01e4u; recomp_jump(c, 0x7c01e7u); return;
}
__attribute__((noinline)) void fn_007c01e7(X86 *RECOMP_CTX c) {
    {   /* 007c01e7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007c01e8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007c01e9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007c01ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007c01eb ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007c01ee RET 0x8 */
}
__attribute__((noinline)) void fn_007c0200(X86 *RECOMP_CTX c) {
    {   /* 007c0200 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 007c0201 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 007c0205 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0206 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 007c0207 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 007c020b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 007c020c MOV EDI,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x3034u), (uint32_t)(0x7f7fffffu));  /* 007c0210 MOV dword ptr [ESI + 0x3034],0x7f7fffff */
    wr32((c->r[6] + 0x3040u), (uint32_t)(0x0u));  /* 007c021a MOV dword ptr [ESI + 0x3040],0x0 */
    c->r[5] = (c->r[6] + 0x30u);  /* 007c0224 LEA EBP,dword ptr [ESI + 0x30] */
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 007c0227 MOV dword ptr [ESI],EBP */
    c->r[0] = rd32(c->r[7]);  /* 007c0229 MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[0] + 0x1a50u);  /* 007c022b LEA ECX,dword ptr [EAX + 0x1a50] */
    wr32((c->r[7] + 0x28u), (uint32_t)(c->r[1]));  /* 007c0231 MOV dword ptr [EDI + 0x28],ECX */
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[3] + 0x8u)));  /* 007c0234 MOVSX EDX,byte ptr [EBX + 0x8] */
    c->r[2] = imul2_32_f(c, c->r[2], 0x3cu);  /* 007c0238 IMUL EDX,EDX,0x3c */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[2] + c->r[0] + 0x1a24u))) & 0xffu);  /* 007c023b MOV AL,byte ptr [EDX + EAX*0x1 + 0x1a24] */
    {   /* 007c0242 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0243 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0244 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[7] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 007c0245 MOV byte ptr [EDI + 0xc],AL */
    {   /* 007c0248 CALL 0x7cf0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c024du);
        recomp_call(c, 0x7cf0b0u);
    }
    c->eip = 0x7c0248u; recomp_jump(c, 0x7c024du); return;
}
__attribute__((noinline)) void fn_007c024d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb49468u);  /* 007c024d MOV ECX,dword ptr [0xb49468] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 007c0253 MOV EDX,dword ptr [ECX + 0x14] */
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 007c0256 MOV EAX,dword ptr [ECX + 0x28] */
    {   /* 007c0259 ADD EAX,EDX */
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
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 007c025b MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 007c025e ADD ESP,0xc */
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
    {   /* 007c0261 CMP EDX,EAX */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7c0263u; recomp_jump(c, 0x7c026du); return; }  /* 007c0263 JLE 0x7c026d */
    c->eip = 0x7c0263u; recomp_jump(c, 0x7c0265u); return;
}
__attribute__((noinline)) void fn_007c0265(X86 *RECOMP_CTX c) {
    {   /* 007c0265 SUB EDX,EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 007c0267 MOV dword ptr [ESP + 0x1c],EDX */
    if (!c->eflags_zf) { c->eip = 0x7c026bu; recomp_jump(c, 0x7c027au); return; }  /* 007c026b JNE 0x7c027a */
    c->eip = 0x7c026bu; recomp_jump(c, 0x7c026du); return;
}
__attribute__((noinline)) void fn_007c026d(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(0x1u));  /* 007c026d MOV dword ptr [ECX + 0x4],0x1 */
    c->r[1] = rd32(0xb49468u);  /* 007c0274 MOV ECX,dword ptr [0xb49468] */
    c->eip = 0x7c0274u; recomp_jump(c, 0x7c027au); return;
}
__attribute__((noinline)) void fn_007c027a(X86 *RECOMP_CTX c) {
    {   /* 007c027a CMP dword ptr [ECX + 0x4],0x1 */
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
    if (c->eflags_zf) { c->eip = 0x7c027eu; recomp_jump(c, 0x7c0296u); return; }  /* 007c027e JE 0x7c0296 */
    c->eip = 0x7c027eu; recomp_jump(c, 0x7c0280u); return;
}
__attribute__((noinline)) void fn_007c0280(X86 *RECOMP_CTX c) {
    {   /* 007c0280 CMP dword ptr [ESI],EBP */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x7c0282u; recomp_jump(c, 0x7c0296u); return; }  /* 007c0282 JE 0x7c0296 */
    c->eip = 0x7c0282u; recomp_jump(c, 0x7c0284u); return;
}
__attribute__((noinline)) void fn_007c0284(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x18u));  /* 007c0284 MOV EAX,dword ptr [EBX + 0x18] */
    c->r[1] = rd32((c->r[3] + 0x10u));  /* 007c0287 MOV ECX,dword ptr [EBX + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 007c028a MOV EDX,dword ptr [ECX] */
    {   /* 007c028c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c028d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c028e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[3] + 0x14u));  /* 007c028f MOV EAX,dword ptr [EBX + 0x14] */
    {   /* 007c0292 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0293 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x7c0296u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7c0293u; recomp_jump(c, 0x7c0296u); return;
}
__attribute__((noinline)) void fn_007c0296(X86 *RECOMP_CTX c) {
    {   /* 007c0296 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007c0297 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007c0298 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007c0299 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007c029a RET 0xc */
}
__attribute__((noinline)) void fn_007c02a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007c02a0 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007c02a4 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 007c02a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c02a9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c02aa CALL 0x7cea20 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c02afu);
        recomp_call(c, 0x7cea20u);
    }
    c->eip = 0x7c02aau; recomp_jump(c, 0x7c02afu); return;
}
__attribute__((noinline)) void fn_007c02af(X86 *RECOMP_CTX c) {
    {   /* 007c02af ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007c02b2 RET 0xc */
}
__attribute__((noinline)) void fn_007c02c0(X86 *RECOMP_CTX c) {
    {   /* 007c02c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007c02c1 MOV EBP,ESP */
    {   /* 007c02c3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007c02c6 SUB ESP,0x44 */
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
    {   /* 007c02c9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->fs_base + 0x2cu));  /* 007c02ca MOV EBX,dword ptr FS:[0x2c] */
    {   /* 007c02d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c02d2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb54440u);  /* 007c02d3 MOV EDI,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c02d9 MOV EAX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c02dc MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007c02e2 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7c02e8u; recomp_jump(c, 0x7c0315u); return; }  /* 007c02e8 JAE 0x7c0315 */
    c->eip = 0x7c02e8u; recomp_jump(c, 0x7c02eau); return;
}
__attribute__((noinline)) void fn_007c02ea(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007c02ea MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007c02ec MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4b610u));  /* 007c02f2 MOV dword ptr [ECX],0xa4b610 */
    wr32((c->r[1] + 0xcu), (uint32_t)(0xa4b608u));  /* 007c02f8 MOV dword ptr [ECX + 0xc],0xa4b608 */
    reob_stop(c,6u,0x7c02ffu); return;  /* 007c02ff RDTSC */
    c->eip = 0x7c02ffu; recomp_jump(c, 0x7c0301u); return;
}
__attribute__((noinline)) void fn_007c0301(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007c0301 MOV dword ptr [ESP + 0x10],EAX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 007c0305 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007c0309 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007c030c ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c030f MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7c030fu; recomp_jump(c, 0x7c0315u); return;
}
__attribute__((noinline)) void fn_007c0315(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 007c0315 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007c0318 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 007c031b MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x160u);  /* 007c031d LEA EAX,dword ptr [ESI + 0x160] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 007c0323 MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 007c0325 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 007c0328 MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 007c032b MOV EDX,dword ptr [ECX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 007c032e MOV dword ptr [EAX + 0x8],EDX */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 007c0331 MOV ECX,dword ptr [ECX + 0xc] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 007c0334 MOV dword ptr [EAX + 0xc],ECX */
    fpush(c, (double)rdf32((c->r[6] + 0x270u)));  /* 007c0337 FLD float ptr [ESI + 0x270] */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007c033d MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 007c0340 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007c0343 FSTP float ptr [ESI + 0x264] */
        wrf32((c->r[6] + 0x264u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[6] + 0x264u));  /* 007c0349 MOV EDX,dword ptr [ESI + 0x264] */
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x26cu)));  /* 007c034f FILD dword ptr [ESI + 0x26c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 007c0355 MOV dword ptr [ESP + 0x10],EDX */
    {   /* 007c0359 MOVSS XMM0,dword ptr [ESP + 0x10] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x10u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007c035f MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007c0362 FMUL float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007c0365 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007c0369 FSTP float ptr [ESI + 0x268] */
        wrf32((c->r[6] + 0x268u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007c036f MOVAPS XMM1,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 007c0373 MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007c0376 MOVAPS xmmword ptr [ESI + 0x180],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[6] + 0x180u) + 0u, s0_);
        wr32((c->r[6] + 0x180u) + 4u, s1_);
        wr32((c->r[6] + 0x180u) + 8u, s2_);
        wr32((c->r[6] + 0x180u) + 12u, s3_);
    }
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007c037d MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 007c0380 MOVAPS XMM1,xmmword ptr [ESI + 0x20] */
        uint32_t s0_ = rd32((c->r[6] + 0x20u) + 0u);
        uint32_t s1_ = rd32((c->r[6] + 0x20u) + 4u);
        uint32_t s2_ = rd32((c->r[6] + 0x20u) + 8u);
        uint32_t s3_ = rd32((c->r[6] + 0x20u) + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007c0384 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 007c0388 MOVSS XMM0,dword ptr [ESP + 0x10] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0x10u)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 007c038e MOVAPS XMM2,XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 007c0391 SHUFPS XMM2,XMM0,0x0 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[2][0] = d0_;
        c->xmm[2][1] = d0_;
        c->xmm[2][2] = s0_;
        c->xmm[2][3] = s0_;
    }
    {   /* 007c0395 MULPS XMM2,XMM1 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[1][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[1][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[1][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[1][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ * b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ * b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ * b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ * b3_);
    }
    {   /* 007c0398 MOVAPS xmmword ptr [ESI + 0x190],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[6] + 0x190u) + 0u, s0_);
        wr32((c->r[6] + 0x190u) + 4u, s1_);
        wr32((c->r[6] + 0x190u) + 8u, s2_);
        wr32((c->r[6] + 0x190u) + 12u, s3_);
    }
    {   /* 007c039f CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c03a4u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x7c039fu; recomp_jump(c, 0x7c03a4u); return;
}
__attribute__((noinline)) void fn_007c03a4(X86 *RECOMP_CTX c) {
    {   /* 007c03a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c03a5 CALL 0x79d2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c03aau);
        recomp_call(c, 0x79d2e0u);
    }
    c->eip = 0x7c03a5u; recomp_jump(c, 0x7c03aau); return;
}
__attribute__((noinline)) void fn_007c03aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x88u));  /* 007c03aa MOV ECX,dword ptr [ESI + 0x88] */
    c->r[0] = rd32((c->r[6] + 0x8cu));  /* 007c03b0 MOV EAX,dword ptr [ESI + 0x8c] */
    {   /* 007c03b6 ADD ESP,0x4 */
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
    {   /* 007c03b9 INC ECX */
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
    {   /* 007c03ba DEC EAX */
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
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[0]));  /* 007c03bb MOV dword ptr [ESI + 0x8c],EAX */
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c03c1 MOV EAX,dword ptr [EBX + EDI*0x4] */
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[1]));  /* 007c03c4 MOV dword ptr [ESI + 0x88],ECX */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c03ca MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007c03d0 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7c03d6u; recomp_jump(c, 0x7c03fdu); return; }  /* 007c03d6 JAE 0x7c03fd */
    c->eip = 0x7c03d6u; recomp_jump(c, 0x7c03d8u); return;
}
__attribute__((noinline)) void fn_007c03d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c03d8 MOV ECX,dword ptr [EAX + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4b5fcu));  /* 007c03de MOV dword ptr [ECX],0xa4b5fc */
    reob_stop(c,6u,0x7c03e4u); return;  /* 007c03e4 RDTSC */
    c->eip = 0x7c03e4u; recomp_jump(c, 0x7c03e6u); return;
}
__attribute__((noinline)) void fn_007c03e6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007c03e6 MOV dword ptr [ESP + 0x10],EAX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 007c03ea MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c03ee MOV EAX,dword ptr [EBX + EDI*0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007c03f1 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007c03f4 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    wr32((c->r[0] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c03f7 MOV dword ptr [EAX + 0x1a4],ECX */
    c->eip = 0x7c03f7u; recomp_jump(c, 0x7c03fdu); return;
}
__attribute__((noinline)) void fn_007c03fd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 007c03fd MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 007c0400 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007c0402 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007c0404 MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7c0408u; recomp_jump(c, 0x7c0458u); return; }  /* 007c0408 JLE 0x7c0458 */
    c->eip = 0x7c0408u; recomp_jump(c, 0x7c040au); return;
}
__attribute__((noinline)) void fn_007c040a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 007c040a LEA EBX,dword ptr [EBX] */
    c->eip = 0x7c040au; recomp_jump(c, 0x7c0410u); return;
}
__attribute__((noinline)) void fn_007c0410(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 007c0410 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[7] = rd32((c->r[1] + c->r[0] * 4u));  /* 007c0413 MOV EDI,dword ptr [ECX + EAX*0x4] */
    c->r[1] = rd32((c->r[7] + 0x60u));  /* 007c0416 MOV ECX,dword ptr [EDI + 0x60] */
    {   /* 007c0419 ADD EDI,0x5c */
        uint32_t a_ = c->r[7], b_ = 0x5cu;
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
    {   /* 007c041c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007c041e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7c0420u; recomp_jump(c, 0x7c043fu); return; }  /* 007c0420 JLE 0x7c043f */
    c->eip = 0x7c0420u; recomp_jump(c, 0x7c0422u); return;
}
__attribute__((noinline)) void fn_007c0422(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 007c0422 MOV EDX,dword ptr [EDI] */
    c->r[1] = rd32((c->r[2] + c->r[3] * 4u));  /* 007c0424 MOV ECX,dword ptr [EDX + EBX*0x4] */
    c->r[2] = rd32(c->r[1]);  /* 007c0427 MOV EDX,dword ptr [ECX] */
    c->r[0] = (c->r[6] + 0x160u);  /* 007c0429 LEA EAX,dword ptr [ESI + 0x160] */
    {   /* 007c042f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0430 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7c0433u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7c0430u; recomp_jump(c, 0x7c0433u); return;
}
__attribute__((noinline)) void fn_007c0433(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 007c0433 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 007c0436 INC EBX */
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
    {   /* 007c0437 CMP EBX,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7c0439u; recomp_jump(c, 0x7c0422u); return; }  /* 007c0439 JL 0x7c0422 */
    c->eip = 0x7c0439u; recomp_jump(c, 0x7c043bu); return;
}
__attribute__((noinline)) void fn_007c043b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007c043b MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x7c043bu; recomp_jump(c, 0x7c043fu); return;
}
__attribute__((noinline)) void fn_007c043f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 007c043f MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 007c0442 INC EAX */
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
    {   /* 007c0443 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007c0445 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7c0449u; recomp_jump(c, 0x7c0410u); return; }  /* 007c0449 JL 0x7c0410 */
    c->eip = 0x7c0449u; recomp_jump(c, 0x7c044bu); return;
}
__attribute__((noinline)) void fn_007c044b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->fs_base + 0x2cu));  /* 007c044b MOV EBX,dword ptr FS:[0x2c] */
    c->r[7] = rd32(0xb54440u);  /* 007c0452 MOV EDI,dword ptr [0xb54440] */
    c->eip = 0x7c0452u; recomp_jump(c, 0x7c0458u); return;
}
__attribute__((noinline)) void fn_007c0458(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8cu));  /* 007c0458 MOV ECX,dword ptr [ESI + 0x8c] */
    c->r[0] = rd32((c->r[6] + 0x88u));  /* 007c045e MOV EAX,dword ptr [ESI + 0x88] */
    {   /* 007c0464 INC ECX */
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
    {   /* 007c0465 DEC EAX */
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
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[1]));  /* 007c0466 MOV dword ptr [ESI + 0x8c],ECX */
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[0]));  /* 007c046c MOV dword ptr [ESI + 0x88],EAX */
    if (!c->eflags_zf) { c->eip = 0x7c0472u; recomp_jump(c, 0x7c048fu); return; }  /* 007c0472 JNE 0x7c048f */
    c->eip = 0x7c0472u; recomp_jump(c, 0x7c0474u); return;
}
__attribute__((noinline)) void fn_007c0474(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 007c0474 MOV EAX,dword ptr [ESI + 0x84] */
    {   /* 007c047a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7c047cu; recomp_jump(c, 0x7c048fu); return; }  /* 007c047c JE 0x7c048f */
    c->eip = 0x7c047cu; recomp_jump(c, 0x7c047eu); return;
}
__attribute__((noinline)) void fn_007c047e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x90u))) & 0xffu);  /* 007c047e MOV AL,byte ptr [ESI + 0x90] */
    {   /* 007c0484 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7c0486u; recomp_jump(c, 0x7c048fu); return; }  /* 007c0486 JNE 0x7c048f */
    c->eip = 0x7c0486u; recomp_jump(c, 0x7c0488u); return;
}
__attribute__((noinline)) void fn_007c0488(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007c0488 MOV ECX,ESI */
    {   /* 007c048a CALL 0x74ca10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c048fu);
        recomp_call(c, 0x74ca10u);
    }
    c->eip = 0x7c048au; recomp_jump(c, 0x7c048fu); return;
}
__attribute__((noinline)) void fn_007c048f(X86 *RECOMP_CTX c) {
    {   /* 007c048f INC dword ptr [ESI + 0x88] */
        uint32_t ad_ = (c->r[6] + 0x88u);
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
    c->r[0] = rd32((c->r[6] + 0x264u));  /* 007c0495 MOV EAX,dword ptr [ESI + 0x264] */
    c->r[1] = rd32((c->r[6] + 0x268u));  /* 007c049b MOV ECX,dword ptr [ESI + 0x268] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 007c04a1 MOV dword ptr [ESP + 0x24],EAX */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007c04a5 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 007c04a8 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 007c04ab MOV EAX,dword ptr [EAX + 0xc] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 007c04ae MOV dword ptr [ESP + 0x28],ECX */
    c->r[1] = rd32((c->r[6] + 0x270u));  /* 007c04b2 MOV ECX,dword ptr [ESI + 0x270] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 007c04b8 MOV dword ptr [ESP + 0x30],EAX */
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c04bc MOV EAX,dword ptr [EBX + EDI*0x4] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 007c04bf MOV dword ptr [ESP + 0x2c],EDX */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007c04c3 MOV EDX,dword ptr [EAX + 0x1a4] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 007c04c9 MOV dword ptr [ESP + 0x34],ECX */
    {   /* 007c04cd CMP EDX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7c04d3u; recomp_jump(c, 0x7c04fau); return; }  /* 007c04d3 JAE 0x7c04fa */
    c->eip = 0x7c04d3u; recomp_jump(c, 0x7c04d5u); return;
}
__attribute__((noinline)) void fn_007c04d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c04d5 MOV ECX,dword ptr [EAX + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4b5f0u));  /* 007c04db MOV dword ptr [ECX],0xa4b5f0 */
    reob_stop(c,6u,0x7c04e1u); return;  /* 007c04e1 RDTSC */
    c->eip = 0x7c04e1u; recomp_jump(c, 0x7c04e3u); return;
}
__attribute__((noinline)) void fn_007c04e3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007c04e3 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007c04e7 MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007c04eb MOV dword ptr [ECX + 0x4],EAX */
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c04ee MOV EAX,dword ptr [EBX + EDI*0x4] */
    {   /* 007c04f1 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    wr32((c->r[0] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c04f4 MOV dword ptr [EAX + 0x1a4],ECX */
    c->eip = 0x7c04f4u; recomp_jump(c, 0x7c04fau); return;
}
__attribute__((noinline)) void fn_007c04fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 007c04fa MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 007c04fd DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007c04fe MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf) { c->eip = 0x7c0502u; recomp_jump(c, 0x7c067au); return; }  /* 007c0502 JS 0x7c067a */
    c->eip = 0x7c0502u; recomp_jump(c, 0x7c0508u); return;
}
__attribute__((noinline)) void fn_007c0508(X86 *RECOMP_CTX c) {
    c->eip = 0x7c0508u; recomp_jump(c, 0x7c0510u); return;  /* 007c0508 JMP 0x7c0510 */
}
__attribute__((noinline)) void fn_007c050a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007c050a MOV EAX,dword ptr [ESP + 0x10] */
    c->r[7] = c->r[7];  /* 007c050e MOV EDI,EDI */
    c->eip = 0x7c050eu; recomp_jump(c, 0x7c0510u); return;
}
__attribute__((noinline)) void fn_007c0510(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 007c0510 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[1] + c->r[0] * 4u));  /* 007c0513 MOV ECX,dword ptr [ECX + EAX*0x4] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 007c0516 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 007c0519 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 007c051b MOV dword ptr [ESP + 0x18],ECX */
    if (!c->eflags_zf) { c->eip = 0x7c051fu; recomp_jump(c, 0x7c062au); return; }  /* 007c051f JNE 0x7c062a */
    c->eip = 0x7c051fu; recomp_jump(c, 0x7c0525u); return;
}
__attribute__((noinline)) void fn_007c0525(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c0525 MOV EAX,dword ptr [EBX + EDI*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007c0528 MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007c052e CMP EDX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7c0534u; recomp_jump(c, 0x7c0562u); return; }  /* 007c0534 JAE 0x7c0562 */
    c->eip = 0x7c0534u; recomp_jump(c, 0x7c0536u); return;
}
__attribute__((noinline)) void fn_007c0536(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 007c0536 MOV EDI,EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 007c0538 MOV dword ptr [ESP + 0xc],EDI */
    c->r[7] = rd32((c->r[7] + 0x1a4u));  /* 007c053c MOV EDI,dword ptr [EDI + 0x1a4] */
    wr32(c->r[7], (uint32_t)(0xa4b5bcu));  /* 007c0542 MOV dword ptr [EDI],0xa4b5bc */
    reob_stop(c,6u,0x7c0548u); return;  /* 007c0548 RDTSC */
    c->eip = 0x7c0548u; recomp_jump(c, 0x7c054au); return;
}
__attribute__((noinline)) void fn_007c054a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007c054a MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007c054e MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007c0552 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 007c0556 MOV dword ptr [EDI + 0x4],EAX */
    {   /* 007c0559 ADD EDI,0xc */
        uint32_t a_ = c->r[7], b_ = 0xcu;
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
    wr32((c->r[2] + 0x1a4u), (uint32_t)(c->r[7]));  /* 007c055c MOV dword ptr [EDX + 0x1a4],EDI */
    c->eip = 0x7c055cu; recomp_jump(c, 0x7c0562u); return;
}
__attribute__((noinline)) void fn_007c0562(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x38u));  /* 007c0562 MOV EDI,dword ptr [ECX + 0x38] */
    {   /* 007c0565 DEC EDI */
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
    if (c->eflags_sf) { c->eip = 0x7c0566u; recomp_jump(c, 0x7c0593u); return; }  /* 007c0566 JS 0x7c0593 */
    c->eip = 0x7c0566u; recomp_jump(c, 0x7c0568u); return;
}
__attribute__((noinline)) void fn_007c0568(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x190u);  /* 007c0568 LEA EAX,dword ptr [ESI + 0x190] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007c056e MOV dword ptr [ESP + 0xc],EAX */
    c->eip = 0x7c056eu; recomp_jump(c, 0x7c0572u); return;
}
__attribute__((noinline)) void fn_007c0572(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007c0572 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[1] + 0x34u));  /* 007c0576 MOV EDX,dword ptr [ECX + 0x34] */
    c->r[0] = rd32((c->r[2] + c->r[7] * 4u));  /* 007c0579 MOV EAX,dword ptr [EDX + EDI*0x4] */
    c->r[1] = rd32((c->r[0] + 0x50u));  /* 007c057c MOV ECX,dword ptr [EAX + 0x50] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007c057f MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 007c0583 MOV EDX,dword ptr [ECX] */
    {   /* 007c0585 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x160u);  /* 007c0586 LEA EAX,dword ptr [ESI + 0x160] */
    {   /* 007c058c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c058d CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7c0590u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7c058du; recomp_jump(c, 0x7c0590u); return;
}
__attribute__((noinline)) void fn_007c0590(X86 *RECOMP_CTX c) {
    {   /* 007c0590 DEC EDI */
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
    if (!c->eflags_sf) { c->eip = 0x7c0591u; recomp_jump(c, 0x7c0572u); return; }  /* 007c0591 JNS 0x7c0572 */
    c->eip = 0x7c0591u; recomp_jump(c, 0x7c0593u); return;
}
__attribute__((noinline)) void fn_007c0593(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb54440u);  /* 007c0593 MOV ECX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[3] + c->r[1] * 4u));  /* 007c0599 MOV EAX,dword ptr [EBX + ECX*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007c059c MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007c05a2 CMP EDX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7c05a8u; recomp_jump(c, 0x7c05d4u); return; }  /* 007c05a8 JAE 0x7c05d4 */
    c->eip = 0x7c05a8u; recomp_jump(c, 0x7c05aau); return;
}
__attribute__((noinline)) void fn_007c05aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb54440u);  /* 007c05aa MOV EAX,dword ptr [0xb54440] */
    c->r[7] = rd32((c->r[3] + c->r[0] * 4u));  /* 007c05af MOV EDI,dword ptr [EBX + EAX*0x4] */
    c->r[1] = rd32((c->r[7] + 0x1a4u));  /* 007c05b2 MOV ECX,dword ptr [EDI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007c05b8 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7c05beu); return;  /* 007c05be RDTSC */
    c->eip = 0x7c05beu; recomp_jump(c, 0x7c05c0u); return;
}
__attribute__((noinline)) void fn_007c05c0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007c05c0 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 007c05c4 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007c05c8 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007c05cb ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    wr32((c->r[7] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c05ce MOV dword ptr [EDI + 0x1a4],ECX */
    c->eip = 0x7c05ceu; recomp_jump(c, 0x7c05d4u); return;
}
__attribute__((noinline)) void fn_007c05d4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xb54440u);  /* 007c05d4 MOV EDI,dword ptr [0xb54440] */
    c->eip = 0x7c05d4u; recomp_jump(c, 0x7c05dau); return;
}
__attribute__((noinline)) void fn_007c05da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x134u));  /* 007c05da MOV EAX,dword ptr [ESI + 0x134] */
    {   /* 007c05e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7c05e2u; recomp_jump(c, 0x7c0670u); return; }  /* 007c05e2 JE 0x7c0670 */
    c->eip = 0x7c05e2u; recomp_jump(c, 0x7c05e8u); return;
}
__attribute__((noinline)) void fn_007c05e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c05e8 MOV EAX,dword ptr [EBX + EDI*0x4] */
    c->r[2] = rd32((c->r[0] + 0x1a4u));  /* 007c05eb MOV EDX,dword ptr [EAX + 0x1a4] */
    {   /* 007c05f1 CMP EDX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7c05f7u; recomp_jump(c, 0x7c061eu); return; }  /* 007c05f7 JAE 0x7c061e */
    c->eip = 0x7c05f7u; recomp_jump(c, 0x7c05f9u); return;
}
__attribute__((noinline)) void fn_007c05f9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c05f9 MOV ECX,dword ptr [EAX + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4b5dcu));  /* 007c05ff MOV dword ptr [ECX],0xa4b5dc */
    reob_stop(c,6u,0x7c0605u); return;  /* 007c0605 RDTSC */
    c->eip = 0x7c0605u; recomp_jump(c, 0x7c0607u); return;
}
__attribute__((noinline)) void fn_007c0607(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 007c0607 MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 007c060b MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007c060f MOV dword ptr [ECX + 0x4],EAX */
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c0612 MOV EAX,dword ptr [EBX + EDI*0x4] */
    {   /* 007c0615 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    wr32((c->r[0] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c0618 MOV dword ptr [EAX + 0x1a4],ECX */
    c->eip = 0x7c0618u; recomp_jump(c, 0x7c061eu); return;
}
__attribute__((noinline)) void fn_007c061e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 007c061e MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 007c0621 DEC EAX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007c0622 MOV dword ptr [ESP + 0xc],EAX */
    if (c->eflags_sf) { c->eip = 0x7c0626u; recomp_jump(c, 0x7c0670u); return; }  /* 007c0626 JS 0x7c0670 */
    c->eip = 0x7c0626u; recomp_jump(c, 0x7c0628u); return;
}
__attribute__((noinline)) void fn_007c0628(X86 *RECOMP_CTX c) {
    c->eip = 0x7c0628u; recomp_jump(c, 0x7c0651u); return;  /* 007c0628 JMP 0x7c0651 */
}
__attribute__((noinline)) void fn_007c062a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x38u));  /* 007c062a MOV EAX,dword ptr [ECX + 0x38] */
    c->r[2] = rd32((c->r[1] + 0x34u));  /* 007c062d MOV EDX,dword ptr [ECX + 0x34] */
    {   /* 007c0630 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0631 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0632 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x30u);  /* 007c0633 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 007c0637 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x160u);  /* 007c0638 LEA EAX,dword ptr [ESI + 0x160] */
    c->r[1] = (c->r[0] + 0x10u);  /* 007c063e LEA ECX,dword ptr [EAX + 0x10] */
    {   /* 007c0641 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0642 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0643 CALL 0x81c890 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0648u);
        recomp_call(c, 0x81c890u);
    }
    c->eip = 0x7c0643u; recomp_jump(c, 0x7c0648u); return;
}
__attribute__((noinline)) void fn_007c0648(X86 *RECOMP_CTX c) {
    {   /* 007c0648 ADD ESP,0x18 */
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
    c->eip = 0x7c064bu; recomp_jump(c, 0x7c05dau); return;  /* 007c064b JMP 0x7c05da */
}
__attribute__((noinline)) void fn_007c064d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007c064d MOV EAX,dword ptr [ESP + 0xc] */
    c->eip = 0x7c064du; recomp_jump(c, 0x7c0651u); return;
}
__attribute__((noinline)) void fn_007c0651(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 007c0651 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 007c0654 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[0] = rd32((c->r[2] + c->r[0] * 4u));  /* 007c0657 MOV EAX,dword ptr [EDX + EAX*0x4] */
    {   /* 007c065a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c065b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c065c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c065d CALL 0x7c5e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0662u);
        recomp_call(c, 0x7c5e10u);
    }
    c->eip = 0x7c065du; recomp_jump(c, 0x7c0662u); return;
}
__attribute__((noinline)) void fn_007c0662(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007c0662 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 007c0666 ADD ESP,0xc */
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
    {   /* 007c0669 DEC EAX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007c066a MOV dword ptr [ESP + 0xc],EAX */
    if (!c->eflags_sf) { c->eip = 0x7c066eu; recomp_jump(c, 0x7c064du); return; }  /* 007c066e JNS 0x7c064d */
    c->eip = 0x7c066eu; recomp_jump(c, 0x7c0670u); return;
}
__attribute__((noinline)) void fn_007c0670(X86 *RECOMP_CTX c) {
    {   /* 007c0670 DEC dword ptr [ESP + 0x10] */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    if (!c->eflags_sf) { c->eip = 0x7c0674u; recomp_jump(c, 0x7c050au); return; }  /* 007c0674 JNS 0x7c050a */
    c->eip = 0x7c0674u; recomp_jump(c, 0x7c067au); return;
}
__attribute__((noinline)) void fn_007c067a(X86 *RECOMP_CTX c) {
    {   /* 007c067a DEC dword ptr [ESI + 0x88] */
        uint32_t ad_ = (c->r[6] + 0x88u);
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
    if (!c->eflags_zf) { c->eip = 0x7c0680u; recomp_jump(c, 0x7c069du); return; }  /* 007c0680 JNE 0x7c069d */
    c->eip = 0x7c0680u; recomp_jump(c, 0x7c0682u); return;
}
__attribute__((noinline)) void fn_007c0682(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x84u));  /* 007c0682 MOV EAX,dword ptr [ESI + 0x84] */
    {   /* 007c0688 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7c068au; recomp_jump(c, 0x7c069du); return; }  /* 007c068a JE 0x7c069d */
    c->eip = 0x7c068au; recomp_jump(c, 0x7c068cu); return;
}
__attribute__((noinline)) void fn_007c068c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x90u))) & 0xffu);  /* 007c068c MOV AL,byte ptr [ESI + 0x90] */
    {   /* 007c0692 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7c0694u; recomp_jump(c, 0x7c069du); return; }  /* 007c0694 JNE 0x7c069d */
    c->eip = 0x7c0694u; recomp_jump(c, 0x7c0696u); return;
}
__attribute__((noinline)) void fn_007c0696(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007c0696 MOV ECX,ESI */
    {   /* 007c0698 CALL 0x74ca10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c069du);
        recomp_call(c, 0x74ca10u);
    }
    c->eip = 0x7c0698u; recomp_jump(c, 0x7c069du); return;
}
__attribute__((noinline)) void fn_007c069d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x11cu));  /* 007c069d MOV EAX,dword ptr [ESI + 0x11c] */
    {   /* 007c06a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7c06a5u; recomp_jump(c, 0x7c0725u); return; }  /* 007c06a5 JE 0x7c0725 */
    c->eip = 0x7c06a5u; recomp_jump(c, 0x7c06abu); return;
}
__attribute__((noinline)) void fn_007c06ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c06ab MOV EAX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c06ae MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007c06b4 CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7c06bau; recomp_jump(c, 0x7c06e1u); return; }  /* 007c06ba JAE 0x7c06e1 */
    c->eip = 0x7c06bau; recomp_jump(c, 0x7c06bcu); return;
}
__attribute__((noinline)) void fn_007c06bc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c06bc MOV ECX,dword ptr [EAX + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa4b5c8u));  /* 007c06c2 MOV dword ptr [ECX],0xa4b5c8 */
    reob_stop(c,6u,0x7c06c8u); return;  /* 007c06c8 RDTSC */
    c->eip = 0x7c06c8u; recomp_jump(c, 0x7c06cau); return;
}
__attribute__((noinline)) void fn_007c06ca(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 007c06ca MOV dword ptr [ESP + 0x20],EAX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 007c06ce MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c06d2 MOV EAX,dword ptr [EBX + EDI*0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007c06d5 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007c06d8 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    wr32((c->r[0] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c06db MOV dword ptr [EAX + 0x1a4],ECX */
    c->eip = 0x7c06dbu; recomp_jump(c, 0x7c06e1u); return;
}
__attribute__((noinline)) void fn_007c06e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007c06e1 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 007c06e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c06e5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c06e6 CALL 0x7c5cf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c06ebu);
        recomp_call(c, 0x7c5cf0u);
    }
    c->eip = 0x7c06e6u; recomp_jump(c, 0x7c06ebu); return;
}
__attribute__((noinline)) void fn_007c06eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c06eb MOV EAX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c06ee MOV ECX,dword ptr [EAX + 0x1a4] */
    c->r[2] = rd32((c->r[0] + 0x1a8u));  /* 007c06f4 MOV EDX,dword ptr [EAX + 0x1a8] */
    {   /* 007c06fa ADD ESP,0x8 */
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
    {   /* 007c06fd CMP ECX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x7c06ffu; recomp_jump(c, 0x7c0725u); return; }  /* 007c06ff JAE 0x7c0725 */
    c->eip = 0x7c06ffu; recomp_jump(c, 0x7c0701u); return;
}
__attribute__((noinline)) void fn_007c0701(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007c0701 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x1a4u));  /* 007c0703 MOV ECX,dword ptr [ESI + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa3a320u));  /* 007c0709 MOV dword ptr [ECX],0xa3a320 */
    reob_stop(c,6u,0x7c070fu); return;  /* 007c070f RDTSC */
    c->eip = 0x7c070fu; recomp_jump(c, 0x7c0711u); return;
}
__attribute__((noinline)) void fn_007c0711(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 007c0711 MOV dword ptr [ESP + 0x20],EAX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 007c0715 MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007c0719 MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007c071c ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    wr32((c->r[6] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c071f MOV dword ptr [ESI + 0x1a4],ECX */
    c->eip = 0x7c071fu; recomp_jump(c, 0x7c0725u); return;
}
__attribute__((noinline)) void fn_007c0725(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + c->r[7] * 4u));  /* 007c0725 MOV EAX,dword ptr [EBX + EDI*0x4] */
    c->r[1] = rd32((c->r[0] + 0x1a4u));  /* 007c0728 MOV ECX,dword ptr [EAX + 0x1a4] */
    {   /* 007c072e CMP ECX,dword ptr [EAX + 0x1a8] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[0] + 0x1a8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x7c0734u; recomp_jump(c, 0x7c075au); return; }  /* 007c0734 JAE 0x7c075a */
    c->eip = 0x7c0734u; recomp_jump(c, 0x7c0736u); return;
}
__attribute__((noinline)) void fn_007c0736(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 007c0736 MOV EBX,EAX */
    c->r[1] = rd32((c->r[3] + 0x1a4u));  /* 007c0738 MOV ECX,dword ptr [EBX + 0x1a4] */
    wr32(c->r[1], (uint32_t)(0xa26b28u));  /* 007c073e MOV dword ptr [ECX],0xa26b28 */
    reob_stop(c,6u,0x7c0744u); return;  /* 007c0744 RDTSC */
    c->eip = 0x7c0744u; recomp_jump(c, 0x7c0746u); return;
}
__attribute__((noinline)) void fn_007c0746(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 007c0746 MOV dword ptr [ESP + 0x20],EAX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 007c074a MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007c074e MOV dword ptr [ECX + 0x4],EDX */
    {   /* 007c0751 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    wr32((c->r[3] + 0x1a4u), (uint32_t)(c->r[1]));  /* 007c0754 MOV dword ptr [EBX + 0x1a4],ECX */
    c->eip = 0x7c0754u; recomp_jump(c, 0x7c075au); return;
}
__attribute__((noinline)) void fn_007c075a(X86 *RECOMP_CTX c) {
    {   /* 007c075a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007c075b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007c075c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007c075d MOV ESP,EBP */
    {   /* 007c075f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007c0760 RET 0x8 */
}
__attribute__((noinline)) void fn_007c0770(X86 *RECOMP_CTX c) {
    {   /* 007c0770 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 007c0771 MOV EBP,ESP */
    {   /* 007c0773 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x3084u;  /* 007c0776 MOV EAX,0x3084 */
    {   /* 007c077b CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0780u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x7c077bu; recomp_jump(c, 0x7c0780u); return;
}
__attribute__((noinline)) void fn_007c0780(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad3404u);  /* 007c0780 MOV EAX,dword ptr [0xad3404] */
    {   /* 007c0785 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0786 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 007c0787 MOV dword ptr [ESP + 0x28],ECX */
    {   /* 007c078b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 007c078c LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x308cu), (uint32_t)(c->r[0]));  /* 007c0790 MOV dword ptr [ESP + 0x308c],EAX */
    {   /* 007c0797 CALL 0x758660 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c079cu);
        recomp_call(c, 0x758660u);
    }
    c->eip = 0x7c0797u; recomp_jump(c, 0x7c079cu); return;
}
__attribute__((noinline)) void fn_007c079c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 007c079c MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 007c079f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 007c07a0 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 007c07a4 CALL 0x758e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c07a9u);
        recomp_call(c, 0x758e10u);
    }
    c->eip = 0x7c07a4u; recomp_jump(c, 0x7c07a9u); return;
}
__attribute__((noinline)) void fn_007c07a9(X86 *RECOMP_CTX c) {
    {   /* 007c07a9 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007c07ab TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x3064u), (uint32_t)(0x7f7fffffu));  /* 007c07ad MOV dword ptr [ESP + 0x3064],0x7f7fffff */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 007c07b8 MOV dword ptr [ESP + 0x1c],EDI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7c07bcu; recomp_jump(c, 0x7c083eu); return; }  /* 007c07bc JLE 0x7c083e */
    c->eip = 0x7c07bcu; recomp_jump(c, 0x7c07c2u); return;
}
__attribute__((noinline)) void fn_007c07c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 007c07c2 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[0] + c->r[7] * 4u));  /* 007c07c5 MOV ESI,dword ptr [EAX + EDI*0x4] */
    {   /* 007c07c8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c07ca ADD ESI,0x14 */
        uint32_t a_ = c->r[6], b_ = 0x14u;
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
    {   /* 007c07cd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 007c07ce LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 007c07d2 CALL 0x7586d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c07d7u);
        recomp_call(c, 0x7586d0u);
    }
    c->eip = 0x7c07d2u; recomp_jump(c, 0x7c07d7u); return;
}
__attribute__((noinline)) void fn_007c07d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 007c07d7 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 007c07da XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007c07dc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7c07deu; recomp_jump(c, 0x7c0832u); return; }  /* 007c07de JLE 0x7c0832 */
    c->eip = 0x7c07deu; recomp_jump(c, 0x7c07e0u); return;
}
__attribute__((noinline)) void fn_007c07e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 007c07e0 MOV ECX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[1] + c->r[3] * 8u + 0x4u));  /* 007c07e3 MOV EAX,dword ptr [ECX + EBX*0x8 + 0x4] */
    c->r[7] = (c->r[1] + c->r[3] * 8u);  /* 007c07e7 LEA EDI,dword ptr [ECX + EBX*0x8] */
    {   /* 007c07ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 007c07eb LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 007c07ef CALL 0x758750 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c07f4u);
        recomp_call(c, 0x758750u);
    }
    c->eip = 0x7c07efu; recomp_jump(c, 0x7c07f4u); return;
}
__attribute__((noinline)) void fn_007c07f4(X86 *RECOMP_CTX c) {
    {   /* 007c07f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1fu);  /* 007c07f5 LEA EDX,dword ptr [ESP + 0x1f] */
    {   /* 007c07f9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 007c07fa LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 007c07fe CALL 0x758640 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0803u);
        recomp_call(c, 0x758640u);
    }
    c->eip = 0x7c07feu; recomp_jump(c, 0x7c0803u); return;
}
__attribute__((noinline)) void fn_007c0803(X86 *RECOMP_CTX c) {
    {   /* 007c0803 CMP byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (!c->eflags_zf) { c->eip = 0x7c0806u; recomp_jump(c, 0x7c0826u); return; }  /* 007c0806 JNE 0x7c0826 */
    c->eip = 0x7c0806u; recomp_jump(c, 0x7c0808u); return;
}
__attribute__((noinline)) void fn_007c0808(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 007c0808 MOV ECX,dword ptr [EBP + 0x10] */
    c->r[2] = rd32(c->r[7]);  /* 007c080b MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[4] + 0x30u);  /* 007c080d LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 007c0811 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0812 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 007c0813 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 007c0817 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0818 CALL dword ptr [EBP + 0x14] */
        uint32_t t_ = rd32((c->r[5] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x7c081bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7c0818u; recomp_jump(c, 0x7c081bu); return;
}
__attribute__((noinline)) void fn_007c081b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49468u);  /* 007c081b MOV EAX,dword ptr [0xb49468] */
    {   /* 007c0820 CMP dword ptr [EAX + 0x4],0x1 */
        uint32_t ad_ = (c->r[0] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x7c0824u; recomp_jump(c, 0x7c083eu); return; }  /* 007c0824 JE 0x7c083e */
    c->eip = 0x7c0824u; recomp_jump(c, 0x7c0826u); return;
}
__attribute__((noinline)) void fn_007c0826(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 007c0826 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 007c0829 INC EBX */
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
    {   /* 007c082a CMP EBX,EAX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7c082cu; recomp_jump(c, 0x7c07e0u); return; }  /* 007c082c JL 0x7c07e0 */
    c->eip = 0x7c082cu; recomp_jump(c, 0x7c082eu); return;
}
__attribute__((noinline)) void fn_007c082e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 007c082e MOV EDI,dword ptr [ESP + 0x1c] */
    c->eip = 0x7c082eu; recomp_jump(c, 0x7c0832u); return;
}
__attribute__((noinline)) void fn_007c0832(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 007c0832 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 007c0835 INC EDI */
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
    {   /* 007c0836 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 007c0838 MOV dword ptr [ESP + 0x1c],EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7c083cu; recomp_jump(c, 0x7c07c2u); return; }  /* 007c083c JL 0x7c07c2 */
    c->eip = 0x7c083cu; recomp_jump(c, 0x7c083eu); return;
}
__attribute__((noinline)) void fn_007c083e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x20u);  /* 007c083e LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007c0842 CALL 0x7586b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0847u);
        recomp_call(c, 0x7586b0u);
    }
    c->eip = 0x7c0842u; recomp_jump(c, 0x7c0847u); return;
}
__attribute__((noinline)) void fn_007c0847(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x308cu));  /* 007c0847 MOV ECX,dword ptr [ESP + 0x308c] */
    {   /* 007c084e CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x7c0853u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x7c084eu; recomp_jump(c, 0x7c0853u); return;
}
__attribute__((noinline)) void fn_007c0853(X86 *RECOMP_CTX c) {
    {   /* 007c0853 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007c0854 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007c0855 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 007c0856 MOV ESP,EBP */
    {   /* 007c0858 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007c0859 RET 0x10 */
}
__attribute__((noinline)) void fn_007c0860(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007c0860 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[0] + 0x74u));  /* 007c0864 MOV EDX,dword ptr [EAX + 0x74] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007c0867 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 007c086b PUSH 0x7c02a0 */
        uint32_t v_ = 0x7c02a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0870 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007c0871 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 007c0875 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0876 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007c0877 CALL 0x7c0770 */
        c->r[4] -= 4; wr32(c->r[4], 0x7c087cu);
        recomp_call(c, 0x7c0770u);
    }
    c->eip = 0x7c0877u; recomp_jump(c, 0x7c087cu); return;
}
__attribute__((noinline)) void fn_007c087c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007c087c RET 0xc */
}
bool unit_007c0010(X86* c, uint32_t va) {
    switch (va) {
    case 0x7c0010: fn_007c0010(c); return true;
    case 0x7c001a: fn_007c001a(c); return true;
    case 0x7c0028: fn_007c0028(c); return true;
    case 0x7c0033: fn_007c0033(c); return true;
    case 0x7c0040: fn_007c0040(c); return true;
    case 0x7c007a: fn_007c007a(c); return true;
    case 0x7c008a: fn_007c008a(c); return true;
    case 0x7c0095: fn_007c0095(c); return true;
    case 0x7c0098: fn_007c0098(c); return true;
    case 0x7c00a5: fn_007c00a5(c); return true;
    case 0x7c00b0: fn_007c00b0(c); return true;
    case 0x7c00b3: fn_007c00b3(c); return true;
    case 0x7c00c5: fn_007c00c5(c); return true;
    case 0x7c00ca: fn_007c00ca(c); return true;
    case 0x7c00db: fn_007c00db(c); return true;
    case 0x7c00e5: fn_007c00e5(c); return true;
    case 0x7c00f4: fn_007c00f4(c); return true;
    case 0x7c0101: fn_007c0101(c); return true;
    case 0x7c010c: fn_007c010c(c); return true;
    case 0x7c0120: fn_007c0120(c); return true;
    case 0x7c0128: fn_007c0128(c); return true;
    case 0x7c0136: fn_007c0136(c); return true;
    case 0x7c0154: fn_007c0154(c); return true;
    case 0x7c0164: fn_007c0164(c); return true;
    case 0x7c0178: fn_007c0178(c); return true;
    case 0x7c0188: fn_007c0188(c); return true;
    case 0x7c0193: fn_007c0193(c); return true;
    case 0x7c01a9: fn_007c01a9(c); return true;
    case 0x7c01b9: fn_007c01b9(c); return true;
    case 0x7c01cd: fn_007c01cd(c); return true;
    case 0x7c01d9: fn_007c01d9(c); return true;
    case 0x7c01e7: fn_007c01e7(c); return true;
    case 0x7c0200: fn_007c0200(c); return true;
    case 0x7c024d: fn_007c024d(c); return true;
    case 0x7c0265: fn_007c0265(c); return true;
    case 0x7c026d: fn_007c026d(c); return true;
    case 0x7c027a: fn_007c027a(c); return true;
    case 0x7c0280: fn_007c0280(c); return true;
    case 0x7c0284: fn_007c0284(c); return true;
    case 0x7c0296: fn_007c0296(c); return true;
    case 0x7c02a0: fn_007c02a0(c); return true;
    case 0x7c02af: fn_007c02af(c); return true;
    case 0x7c02c0: fn_007c02c0(c); return true;
    case 0x7c02ea: fn_007c02ea(c); return true;
    case 0x7c0301: fn_007c0301(c); return true;
    case 0x7c0315: fn_007c0315(c); return true;
    case 0x7c03a4: fn_007c03a4(c); return true;
    case 0x7c03aa: fn_007c03aa(c); return true;
    case 0x7c03d8: fn_007c03d8(c); return true;
    case 0x7c03e6: fn_007c03e6(c); return true;
    case 0x7c03fd: fn_007c03fd(c); return true;
    case 0x7c040a: fn_007c040a(c); return true;
    case 0x7c0410: fn_007c0410(c); return true;
    case 0x7c0422: fn_007c0422(c); return true;
    case 0x7c0433: fn_007c0433(c); return true;
    case 0x7c043b: fn_007c043b(c); return true;
    case 0x7c043f: fn_007c043f(c); return true;
    case 0x7c044b: fn_007c044b(c); return true;
    case 0x7c0458: fn_007c0458(c); return true;
    case 0x7c0474: fn_007c0474(c); return true;
    case 0x7c047e: fn_007c047e(c); return true;
    case 0x7c0488: fn_007c0488(c); return true;
    case 0x7c048f: fn_007c048f(c); return true;
    case 0x7c04d5: fn_007c04d5(c); return true;
    case 0x7c04e3: fn_007c04e3(c); return true;
    case 0x7c04fa: fn_007c04fa(c); return true;
    case 0x7c0508: fn_007c0508(c); return true;
    case 0x7c050a: fn_007c050a(c); return true;
    case 0x7c0510: fn_007c0510(c); return true;
    case 0x7c0525: fn_007c0525(c); return true;
    case 0x7c0536: fn_007c0536(c); return true;
    case 0x7c054a: fn_007c054a(c); return true;
    case 0x7c0562: fn_007c0562(c); return true;
    case 0x7c0568: fn_007c0568(c); return true;
    case 0x7c0572: fn_007c0572(c); return true;
    case 0x7c0590: fn_007c0590(c); return true;
    case 0x7c0593: fn_007c0593(c); return true;
    case 0x7c05aa: fn_007c05aa(c); return true;
    case 0x7c05c0: fn_007c05c0(c); return true;
    case 0x7c05d4: fn_007c05d4(c); return true;
    case 0x7c05da: fn_007c05da(c); return true;
    case 0x7c05e8: fn_007c05e8(c); return true;
    case 0x7c05f9: fn_007c05f9(c); return true;
    case 0x7c0607: fn_007c0607(c); return true;
    case 0x7c061e: fn_007c061e(c); return true;
    case 0x7c0628: fn_007c0628(c); return true;
    case 0x7c062a: fn_007c062a(c); return true;
    case 0x7c0648: fn_007c0648(c); return true;
    case 0x7c064d: fn_007c064d(c); return true;
    case 0x7c0651: fn_007c0651(c); return true;
    case 0x7c0662: fn_007c0662(c); return true;
    case 0x7c0670: fn_007c0670(c); return true;
    case 0x7c067a: fn_007c067a(c); return true;
    case 0x7c0682: fn_007c0682(c); return true;
    case 0x7c068c: fn_007c068c(c); return true;
    case 0x7c0696: fn_007c0696(c); return true;
    case 0x7c069d: fn_007c069d(c); return true;
    case 0x7c06ab: fn_007c06ab(c); return true;
    case 0x7c06bc: fn_007c06bc(c); return true;
    case 0x7c06ca: fn_007c06ca(c); return true;
    case 0x7c06e1: fn_007c06e1(c); return true;
    case 0x7c06eb: fn_007c06eb(c); return true;
    case 0x7c0701: fn_007c0701(c); return true;
    case 0x7c0711: fn_007c0711(c); return true;
    case 0x7c0725: fn_007c0725(c); return true;
    case 0x7c0736: fn_007c0736(c); return true;
    case 0x7c0746: fn_007c0746(c); return true;
    case 0x7c075a: fn_007c075a(c); return true;
    case 0x7c0770: fn_007c0770(c); return true;
    case 0x7c0780: fn_007c0780(c); return true;
    case 0x7c079c: fn_007c079c(c); return true;
    case 0x7c07a9: fn_007c07a9(c); return true;
    case 0x7c07c2: fn_007c07c2(c); return true;
    case 0x7c07d7: fn_007c07d7(c); return true;
    case 0x7c07e0: fn_007c07e0(c); return true;
    case 0x7c07f4: fn_007c07f4(c); return true;
    case 0x7c0803: fn_007c0803(c); return true;
    case 0x7c0808: fn_007c0808(c); return true;
    case 0x7c081b: fn_007c081b(c); return true;
    case 0x7c0826: fn_007c0826(c); return true;
    case 0x7c082e: fn_007c082e(c); return true;
    case 0x7c0832: fn_007c0832(c); return true;
    case 0x7c083e: fn_007c083e(c); return true;
    case 0x7c0847: fn_007c0847(c); return true;
    case 0x7c0853: fn_007c0853(c); return true;
    case 0x7c0860: fn_007c0860(c); return true;
    case 0x7c087c: fn_007c087c(c); return true;
    default: return false;
    }
}
