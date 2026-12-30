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
__attribute__((noinline)) void fn_0042da3c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0042da3c MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 0042da40 ADD ECX,EDI */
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
    {   /* 0042da42 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042da43 MOV ECX,ESI */
    {   /* 0042da45 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42da4au);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x42da45u; recomp_jump(c, 0x42da4au); return;
}
__attribute__((noinline)) void fn_0042da4a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 0042da4a LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0042da4e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042da4f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042da50 MOV ECX,ESI */
    {   /* 0042da52 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42da57u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x42da52u; recomp_jump(c, 0x42da57u); return;
}
__attribute__((noinline)) void fn_0042da57(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x154u));  /* 0042da57 MOV EAX,dword ptr [EBX + 0x154] */
    {   /* 0042da5d ADD EAX,0x3c */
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
    {   /* 0042da60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042da61 PUSH 0x9f1ec4 */
        uint32_t v_ = 0x9f1ec4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042da66 CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x42da6bu);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x42da66u; recomp_jump(c, 0x42da6bu); return;
}
__attribute__((noinline)) void fn_0042da6b(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0042da6b MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0042da6f MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 0042da73 ADD ESP,0x8 */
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
    {   /* 0042da76 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0042da78 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x42da7cu; recomp_jump(c, 0x42da8cu); return; }  /* 0042da7c JB 0x42da8c */
    c->eip = 0x42da7cu; recomp_jump(c, 0x42da7eu); return;
}
__attribute__((noinline)) void fn_0042da7e(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0042da7e MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 0042da82 ADD EDX,EDI */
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
    {   /* 0042da84 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042da85 MOV ECX,ESI */
    {   /* 0042da87 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42da8cu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x42da87u; recomp_jump(c, 0x42da8cu); return;
}
__attribute__((noinline)) void fn_0042da8c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0042da8c LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0042da90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042da91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042da92 MOV ECX,ESI */
    {   /* 0042da94 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42da99u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x42da94u; recomp_jump(c, 0x42da99u); return;
}
__attribute__((noinline)) void fn_0042da99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x158u));  /* 0042da99 MOV ECX,dword ptr [EBX + 0x158] */
    {   /* 0042da9f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042daa0 PUSH 0x9f1ebc */
        uint32_t v_ = 0x9f1ebcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042daa5 CALL 0x70c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x42daaau);
        recomp_call(c, 0x70c260u);
    }
    c->eip = 0x42daa5u; recomp_jump(c, 0x42daaau); return;
}
__attribute__((noinline)) void fn_0042daaa(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0042daaa MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0042daae MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0042dab2 ADD ESP,0x8 */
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
    {   /* 0042dab5 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0042dab7 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x42dabbu; recomp_jump(c, 0x42dacbu); return; }  /* 0042dabb JB 0x42dacb */
    c->eip = 0x42dabbu; recomp_jump(c, 0x42dabdu); return;
}
__attribute__((noinline)) void fn_0042dabd(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0042dabd MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0042dac1 ADD EAX,EDI */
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
    {   /* 0042dac3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042dac4 MOV ECX,ESI */
    {   /* 0042dac6 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dacbu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x42dac6u; recomp_jump(c, 0x42dacbu); return;
}
__attribute__((noinline)) void fn_0042dacb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0042dacb LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0042dacf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042dad0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0042dad1 MOV ECX,ESI */
    {   /* 0042dad3 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dad8u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x42dad3u; recomp_jump(c, 0x42dad8u); return;
}
__attribute__((noinline)) void fn_0042dad8(X86 *RECOMP_CTX c) {
    {   /* 0042dad8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0042dad9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0042dada POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042dadb RET 0x4 */
}
__attribute__((noinline)) void fn_0042dae0(X86 *RECOMP_CTX c) {
    {   /* 0042dae0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0042dae1 MOV ESI,ECX */
    {   /* 0042dae3 CALL 0x42c920 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dae8u);
        recomp_call(c, 0x42c920u);
    }
    c->eip = 0x42dae3u; recomp_jump(c, 0x42dae8u); return;
}
__attribute__((noinline)) void fn_0042dae8(X86 *RECOMP_CTX c) {
    {   /* 0042dae8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42daedu; recomp_jump(c, 0x42daf8u); return; }  /* 0042daed JE 0x42daf8 */
    c->eip = 0x42daedu; recomp_jump(c, 0x42daefu); return;
}
__attribute__((noinline)) void fn_0042daef(X86 *RECOMP_CTX c) {
    {   /* 0042daef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042daf0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42daf5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x42daf0u; recomp_jump(c, 0x42daf5u); return;
}
__attribute__((noinline)) void fn_0042daf5(X86 *RECOMP_CTX c) {
    {   /* 0042daf5 ADD ESP,0x4 */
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
    c->eip = 0x42daf5u; recomp_jump(c, 0x42daf8u); return;
}
__attribute__((noinline)) void fn_0042daf8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0042daf8 MOV EAX,ESI */
    {   /* 0042dafa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0042dafb RET 0x4 */
}
__attribute__((noinline)) void fn_0042db00(X86 *RECOMP_CTX c) {
    c->eip = 0x42db00u; recomp_jump(c, 0x42da10u); return;  /* 0042db00 JMP 0x42da10 */
}
__attribute__((noinline)) void fn_0042db10(X86 *RECOMP_CTX c) {
    {   /* 0042db10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042db12 PUSH 0x975c5e */
        uint32_t v_ = 0x975c5eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0042db17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0042db1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0042db1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0042db25 SUB ESP,0x10c */
        uint32_t a_ = c->r[4], b_ = 0x10cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad3404u);  /* 0042db2b MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[4] + 0x108u), (uint32_t)(c->r[0]));  /* 0042db30 MOV dword ptr [ESP + 0x108],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad5d10u)) & 0xffu);  /* 0042db37 MOV AL,byte ptr [0xad5d10] */
    {   /* 0042db3c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42db3eu; recomp_jump(c, 0x42db62u); return; }  /* 0042db3e JE 0x42db62 */
    c->eip = 0x42db3eu; recomp_jump(c, 0x42db40u); return;
}
__attribute__((noinline)) void fn_0042db40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5e04u);  /* 0042db40 MOV ECX,dword ptr [0xad5e04] */
    {   /* 0042db46 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x42db48u; recomp_jump(c, 0x42db62u); return; }  /* 0042db48 JE 0x42db62 */
    c->eip = 0x42db48u; recomp_jump(c, 0x42db4au); return;
}
__attribute__((noinline)) void fn_0042db4a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0042db4a MOV EAX,dword ptr [ECX] */
    {   /* 0042db4c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x8u);  /* 0042db4e LEA EDX,dword ptr [ESP + 0x8] */
    {   /* 0042db52 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x124u));  /* 0042db53 MOV EDX,dword ptr [ESP + 0x124] */
    {   /* 0042db5a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042db5b CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x42db5eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x42db5bu; recomp_jump(c, 0x42db5eu); return;
}
__attribute__((noinline)) void fn_0042db5e(X86 *RECOMP_CTX c) {
    {   /* 0042db5e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x42db60u; recomp_jump(c, 0x42db69u); return; }  /* 0042db60 JNE 0x42db69 */
    c->eip = 0x42db60u; recomp_jump(c, 0x42db62u); return;
}
__attribute__((noinline)) void fn_0042db62(X86 *RECOMP_CTX c) {
    {   /* 0042db62 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42db64u; recomp_jump(c, 0x42dc24u); return;  /* 0042db64 JMP 0x42dc24 */
}
__attribute__((noinline)) void fn_0042db69(X86 *RECOMP_CTX c) {
    {   /* 0042db69 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042db6a PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042db6f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42db74u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x42db6fu; recomp_jump(c, 0x42db74u); return;
}
__attribute__((noinline)) void fn_0042db74(X86 *RECOMP_CTX c) {
    {   /* 0042db74 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0042db77 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0042db7b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x118u), (uint32_t)(0x0u));  /* 0042db7d MOV dword ptr [ESP + 0x118],0x0 */
    if (c->eflags_zf) { c->eip = 0x42db88u; recomp_jump(c, 0x42dba9u); return; }  /* 0042db88 JE 0x42dba9 */
    c->eip = 0x42db88u; recomp_jump(c, 0x42db8au); return;
}
__attribute__((noinline)) void fn_0042db8a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x128u));  /* 0042db8a MOV ECX,dword ptr [ESP + 0x128] */
    {   /* 0042db91 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042db92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0042db94 PUSH 0x40000 */
        uint32_t v_ = 0x40000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0042db99 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0042db9d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0042db9e MOV ECX,EAX */
    {   /* 0042dba0 CALL 0x42d0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x42dba5u);
        recomp_call(c, 0x42d0b0u);
    }
    c->eip = 0x42dba0u; recomp_jump(c, 0x42dba5u); return;
}
__attribute__((noinline)) void fn_0042dba5(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0042dba5 MOV ESI,EAX */
    c->eip = 0x42dba7u; recomp_jump(c, 0x42dbabu); return;  /* 0042dba7 JMP 0x42dbab */
}
__attribute__((noinline)) void fn_0042dba9(X86 *RECOMP_CTX c) {
    {   /* 0042dba9 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x42dba9u; recomp_jump(c, 0x42dbabu); return;
}
bool unit_0042da3c(X86* c, uint32_t va) {
    switch (va) {
    case 0x42da3c: fn_0042da3c(c); return true;
    case 0x42da4a: fn_0042da4a(c); return true;
    case 0x42da57: fn_0042da57(c); return true;
    case 0x42da6b: fn_0042da6b(c); return true;
    case 0x42da7e: fn_0042da7e(c); return true;
    case 0x42da8c: fn_0042da8c(c); return true;
    case 0x42da99: fn_0042da99(c); return true;
    case 0x42daaa: fn_0042daaa(c); return true;
    case 0x42dabd: fn_0042dabd(c); return true;
    case 0x42dacb: fn_0042dacb(c); return true;
    case 0x42dad8: fn_0042dad8(c); return true;
    case 0x42dae0: fn_0042dae0(c); return true;
    case 0x42dae8: fn_0042dae8(c); return true;
    case 0x42daef: fn_0042daef(c); return true;
    case 0x42daf5: fn_0042daf5(c); return true;
    case 0x42daf8: fn_0042daf8(c); return true;
    case 0x42db00: fn_0042db00(c); return true;
    case 0x42db10: fn_0042db10(c); return true;
    case 0x42db40: fn_0042db40(c); return true;
    case 0x42db4a: fn_0042db4a(c); return true;
    case 0x42db5e: fn_0042db5e(c); return true;
    case 0x42db62: fn_0042db62(c); return true;
    case 0x42db69: fn_0042db69(c); return true;
    case 0x42db74: fn_0042db74(c); return true;
    case 0x42db8a: fn_0042db8a(c); return true;
    case 0x42dba5: fn_0042dba5(c); return true;
    case 0x42dba9: fn_0042dba9(c); return true;
    default: return false;
    }
}
