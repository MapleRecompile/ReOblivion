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
__attribute__((noinline)) void fn_00747553(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00747553 MOV ECX,ESI */
    {   /* 00747555 CALL 0x73f560 */
        c->r[4] -= 4; wr32(c->r[4], 0x74755au);
        recomp_call(c, 0x73f560u);
    }
    c->eip = 0x747555u; recomp_jump(c, 0x74755au); return;
}
__attribute__((noinline)) void fn_0074755a(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa01e1cu));  /* 0074755a MOV dword ptr [ESI],0xa01e1c */
    wr32((c->r[6] + 0x10u), (uint32_t)(0x0u));  /* 00747560 MOV dword ptr [ESI + 0x10],0x0 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 00747567 MOV dword ptr [ESI + 0xc],0x0 */
    c->r[0] = c->r[6];  /* 0074756e MOV EAX,ESI */
    {   /* 00747570 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00747571 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00747575 MOV dword ptr FS:[0x0],ECX */
    {   /* 0074757c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074757f RET */
}
__attribute__((noinline)) void fn_00747580(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00747580 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 00747584 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747586 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00747587 MOV dword ptr FS:[0x0],ECX */
    {   /* 0074758e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00747591 RET */
}
__attribute__((noinline)) void fn_007475a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 007475a0 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 007475a4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[1];  /* 007475a6 MOV EAX,ECX */
    if (!c->eflags_zf) { c->eip = 0x7475a8u; recomp_jump(c, 0x7475afu); return; }  /* 007475a8 JNE 0x7475af */
    c->eip = 0x7475a8u; recomp_jump(c, 0x7475aau); return;
}
__attribute__((noinline)) void fn_007475aa(X86 *RECOMP_CTX c) {
    {   /* 007475aa XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007475ac RET 0x4 */
}
__attribute__((noinline)) void fn_007475af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 007475af MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 007475b2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007475b3 CMP ECX,dword ptr [EDX + 0x10] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[2] + 0x10u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7475b6u; recomp_jump(c, 0x7475beu); return; }  /* 007475b6 JE 0x7475be */
    c->eip = 0x7475b6u; recomp_jump(c, 0x7475b8u); return;
}
__attribute__((noinline)) void fn_007475b8(X86 *RECOMP_CTX c) {
    {   /* 007475b8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007475ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007475bb RET 0x4 */
}
__attribute__((noinline)) void fn_007475be(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 007475be MOV ESI,dword ptr [EAX + 0xc] */
    {   /* 007475c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[2] + 0xcu));  /* 007475c2 MOV EDI,dword ptr [EDX + 0xc] */
    {   /* 007475c5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsb(c);  /* 007475c7 CMPSB.REPE */
    {   /* 007475c9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007475ca SETE AL */
    {   /* 007475cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007475ce RET 0x4 */
}
__attribute__((noinline)) void fn_007475e0(X86 *RECOMP_CTX c) {
    {   /* 007475e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007475e2 PUSH 0x989dbb */
        uint32_t v_ = 0x989dbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007475e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007475ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007475ee MOV dword ptr FS:[0x0],ESP */
    {   /* 007475f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007475f6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007475f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007475f8 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 007475fa MOV EBX,ECX */
    {   /* 007475fc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747601u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7475fcu; recomp_jump(c, 0x747601u); return;
}
__attribute__((noinline)) void fn_00747601(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00747601 MOV ESI,EAX */
    {   /* 00747603 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 00747606 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 0074760a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0074760c MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x747614u; recomp_jump(c, 0x747633u); return; }  /* 00747614 JE 0x747633 */
    c->eip = 0x747614u; recomp_jump(c, 0x747616u); return;
}
__attribute__((noinline)) void fn_00747616(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00747616 MOV ECX,ESI */
    {   /* 00747618 CALL 0x73f560 */
        c->r[4] -= 4; wr32(c->r[4], 0x74761du);
        recomp_call(c, 0x73f560u);
    }
    c->eip = 0x747618u; recomp_jump(c, 0x74761du); return;
}
__attribute__((noinline)) void fn_0074761d(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa01e1cu));  /* 0074761d MOV dword ptr [ESI],0xa01e1c */
    wr32((c->r[6] + 0x10u), (uint32_t)(0x0u));  /* 00747623 MOV dword ptr [ESI + 0x10],0x0 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 0074762a MOV dword ptr [ESI + 0xc],0x0 */
    c->eip = 0x747631u; recomp_jump(c, 0x747635u); return;  /* 00747631 JMP 0x747635 */
}
__attribute__((noinline)) void fn_00747633(X86 *RECOMP_CTX c) {
    {   /* 00747633 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x747633u; recomp_jump(c, 0x747635u); return;
}
__attribute__((noinline)) void fn_00747635(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00747635 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00747639 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074763a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0074763b MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0074763d MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 00747645 CALL 0x7474c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74764au);
        recomp_call(c, 0x7474c0u);
    }
    c->eip = 0x747645u; recomp_jump(c, 0x74764au); return;
}
__attribute__((noinline)) void fn_0074764a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074764a MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[6];  /* 0074764e MOV EAX,ESI */
    {   /* 00747650 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747651 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00747652 MOV dword ptr FS:[0x0],ECX */
    {   /* 00747659 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074765c RET 0x4 */
}
__attribute__((noinline)) void fn_00747660(X86 *RECOMP_CTX c) {
    {   /* 00747660 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 00747661 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 00747665 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747666 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747667 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00747668 MOV ESI,ECX */
    {   /* 0074766a CALL 0x73f810 */
        c->r[4] -= 4; wr32(c->r[4], 0x74766fu);
        recomp_call(c, 0x73f810u);
    }
    c->eip = 0x74766au; recomp_jump(c, 0x74766fu); return;
}
__attribute__((noinline)) void fn_0074766f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x21cu));  /* 0074766f MOV EAX,dword ptr [EBX + 0x21c] */
    {   /* 00747675 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00747677 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0074767b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074767c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x10u);  /* 0074767e LEA EDI,dword ptr [ESI + 0x10] */
    {   /* 00747681 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747682 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 00747683 MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 0074768b CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x74768eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x74768bu; recomp_jump(c, 0x74768eu); return;
}
__attribute__((noinline)) void fn_0074768e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0074768e MOV EAX,dword ptr [EDI] */
    {   /* 00747690 ADD ESP,0x14 */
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
    {   /* 00747693 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x747695u; recomp_jump(c, 0x7476c0u); return; }  /* 00747695 JBE 0x7476c0 */
    c->eip = 0x747695u; recomp_jump(c, 0x747697u); return;
}
__attribute__((noinline)) void fn_00747697(X86 *RECOMP_CTX c) {
    {   /* 00747697 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747698 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74769du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x747698u; recomp_jump(c, 0x74769du); return;
}
__attribute__((noinline)) void fn_0074769d(X86 *RECOMP_CTX c) {
    {   /* 0074769d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0074769f LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007476a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[7]);  /* 007476a4 MOV EDX,dword ptr [EDI] */
    {   /* 007476a6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 007476a7 MOV dword ptr [ESI + 0xc],EAX */
    c->r[1] = rd32((c->r[3] + 0x21cu));  /* 007476aa MOV ECX,dword ptr [EBX + 0x21c] */
    {   /* 007476b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007476b1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 007476b2 MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 007476ba CALL dword ptr [ECX + 0x4] */
        uint32_t t_ = rd32((c->r[1] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7476bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7476bau; recomp_jump(c, 0x7476bdu); return;
}
__attribute__((noinline)) void fn_007476bd(X86 *RECOMP_CTX c) {
    {   /* 007476bd ADD ESP,0x18 */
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
    c->eip = 0x7476bdu; recomp_jump(c, 0x7476c0u); return;
}
__attribute__((noinline)) void fn_007476c0(X86 *RECOMP_CTX c) {
    {   /* 007476c0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007476c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007476c2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007476c3 RET 0x4 */
}
__attribute__((noinline)) void fn_007476d0(X86 *RECOMP_CTX c) {
    {   /* 007476d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 007476d1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 007476d5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007476d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007476d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007476d8 MOV ESI,ECX */
    {   /* 007476da CALL 0x73f760 */
        c->r[4] -= 4; wr32(c->r[4], 0x7476dfu);
        recomp_call(c, 0x73f760u);
    }
    c->eip = 0x7476dau; recomp_jump(c, 0x7476dfu); return;
}
__attribute__((noinline)) void fn_007476df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x220u));  /* 007476df MOV EAX,dword ptr [EBX + 0x220] */
    {   /* 007476e5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 007476e7 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 007476eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007476ec PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x10u);  /* 007476ee LEA EDI,dword ptr [ESI + 0x10] */
    {   /* 007476f1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007476f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 007476f3 MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 007476fb CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7476feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7476fbu; recomp_jump(c, 0x7476feu); return;
}
__attribute__((noinline)) void fn_007476fe(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 007476fe MOV EDI,dword ptr [EDI] */
    {   /* 00747700 ADD ESP,0x14 */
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
    {   /* 00747703 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x747705u; recomp_jump(c, 0x747728u); return; }  /* 00747705 JBE 0x747728 */
    c->eip = 0x747705u; recomp_jump(c, 0x747707u); return;
}
__attribute__((noinline)) void fn_00747707(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00747707 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[3] = rd32((c->r[3] + 0x220u));  /* 0074770a MOV EBX,dword ptr [EBX + 0x220] */
    {   /* 00747710 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 00747712 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 00747716 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747717 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747718 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747719 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x1u));  /* 0074771a MOV dword ptr [ESP + 0x24],0x1 */
    {   /* 00747722 CALL dword ptr [EBX + 0x8] */
        uint32_t t_ = rd32((c->r[3] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x747725u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x747722u; recomp_jump(c, 0x747725u); return;
}
__attribute__((noinline)) void fn_00747725(X86 *RECOMP_CTX c) {
    {   /* 00747725 ADD ESP,0x14 */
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
    c->eip = 0x747725u; recomp_jump(c, 0x747728u); return;
}
__attribute__((noinline)) void fn_00747728(X86 *RECOMP_CTX c) {
    {   /* 00747728 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00747729 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0074772a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074772b RET 0x4 */
}
__attribute__((noinline)) void fn_00747730(X86 *RECOMP_CTX c) {
    {   /* 00747730 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747731 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00747732 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00747736 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747737 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00747738 MOV EBX,ECX */
    {   /* 0074773a CALL 0x73f940 */
        c->r[4] -= 4; wr32(c->r[4], 0x74773fu);
        recomp_call(c, 0x73f940u);
    }
    c->eip = 0x74773au; recomp_jump(c, 0x74773fu); return;
}
__attribute__((noinline)) void fn_0074773f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49480u);  /* 0074773f MOV EAX,dword ptr [0xb49480] */
    {   /* 00747744 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747745 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x74774au);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x747745u; recomp_jump(c, 0x74774au); return;
}
__attribute__((noinline)) void fn_0074774a(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0074774a MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0074774e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00747752 ADD ESP,0x4 */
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
    {   /* 00747755 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00747757 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x74775bu; recomp_jump(c, 0x74776bu); return; }  /* 0074775b JB 0x74776b */
    c->eip = 0x74775bu; recomp_jump(c, 0x74775du); return;
}
__attribute__((noinline)) void fn_0074775d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0074775d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00747761 ADD EDX,EDI */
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
    {   /* 00747763 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00747764 MOV ECX,ESI */
    {   /* 00747766 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x74776bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x747766u; recomp_jump(c, 0x74776bu); return;
}
__attribute__((noinline)) void fn_0074776b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0074776b LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0074776f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747770 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00747771 MOV ECX,ESI */
    {   /* 00747773 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747778u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x747773u; recomp_jump(c, 0x747778u); return;
}
__attribute__((noinline)) void fn_00747778(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x10u));  /* 00747778 MOV ECX,dword ptr [EBX + 0x10] */
    {   /* 0074777b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074777c PUSH 0xa3fd28 */
        uint32_t v_ = 0xa3fd28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747781 CALL 0x70c260 */
        c->r[4] -= 4; wr32(c->r[4], 0x747786u);
        recomp_call(c, 0x70c260u);
    }
    c->eip = 0x747781u; recomp_jump(c, 0x747786u); return;
}
__attribute__((noinline)) void fn_00747786(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00747786 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0074778a MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0074778e ADD ESP,0x8 */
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
    {   /* 00747791 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00747793 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x747797u; recomp_jump(c, 0x7477a7u); return; }  /* 00747797 JB 0x7477a7 */
    c->eip = 0x747797u; recomp_jump(c, 0x747799u); return;
}
__attribute__((noinline)) void fn_00747799(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00747799 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0074779d ADD EAX,EDI */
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
    {   /* 0074779f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007477a0 MOV ECX,ESI */
    {   /* 007477a2 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7477a7u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7477a2u; recomp_jump(c, 0x7477a7u); return;
}
__attribute__((noinline)) void fn_007477a7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 007477a7 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007477ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007477ac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007477ad MOV ECX,ESI */
    {   /* 007477af CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7477b4u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7477afu; recomp_jump(c, 0x7477b4u); return;
}
__attribute__((noinline)) void fn_007477b4(X86 *RECOMP_CTX c) {
    {   /* 007477b4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007477b5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007477b6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007477b7 RET 0x4 */
}
__attribute__((noinline)) void fn_007477c0(X86 *RECOMP_CTX c) {
    {   /* 007477c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007477c2 PUSH 0x989ddb */
        uint32_t v_ = 0x989ddbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007477c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007477cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007477ce MOV dword ptr FS:[0x0],ESP */
    {   /* 007477d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007477d6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007477d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007477d8 MOV EDI,ECX */
    {   /* 007477da TEST byte ptr [EDI + 0x2d],0xf0 */
        uint32_t r_ = (rd8((c->r[7] + 0x2du)) & 0xf0u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = 0x1u;  /* 007477de MOV EBP,0x1 */
    if (c->eflags_zf) { c->eip = 0x7477e3u; recomp_jump(c, 0x7477eau); return; }  /* 007477e3 JE 0x7477ea */
    c->eip = 0x7477e3u; recomp_jump(c, 0x7477e5u); return;
}
__attribute__((noinline)) void fn_007477e5(X86 *RECOMP_CTX c) {
    c->r[5] = 0x3u;  /* 007477e5 MOV EBP,0x3 */
    c->eip = 0x7477e5u; recomp_jump(c, 0x7477eau); return;
}
__attribute__((noinline)) void fn_007477ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x20u));  /* 007477ea MOV EAX,dword ptr [EDI + 0x20] */
    {   /* 007477ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7477efu; recomp_jump(c, 0x747832u); return; }  /* 007477ef JNE 0x747832 */
    c->eip = 0x7477efu; recomp_jump(c, 0x7477f1u); return;
}
__attribute__((noinline)) void fn_007477f1(X86 *RECOMP_CTX c) {
    {   /* 007477f1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007477f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd16((c->r[7] + 0x8u)));  /* 007477f3 MOVZX ESI,word ptr [EDI + 0x8] */
    c->r[6] = imul2_32_f(c, c->r[6], c->r[5]);  /* 007477f7 IMUL ESI,EBP */
    c->r[0] = (c->r[6] + c->r[6] * 2u);  /* 007477fa LEA EAX,dword ptr [ESI + ESI*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 007477fd SHL EAX,0x2 */
    {   /* 00747800 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747801 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747806u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x747801u; recomp_jump(c, 0x747806u); return;
}
__attribute__((noinline)) void fn_00747806(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00747806 MOV EBX,EAX */
    {   /* 00747808 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0074780b MOV dword ptr [ESP + 0x10],EBX */
    {   /* 0074780f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 00747811 MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x747819u; recomp_jump(c, 0x74782bu); return; }  /* 00747819 JE 0x74782b */
    c->eip = 0x747819u; recomp_jump(c, 0x74781bu); return;
}
__attribute__((noinline)) void fn_0074781b(X86 *RECOMP_CTX c) {
    {   /* 0074781b PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747820 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747821 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747823 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747824 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x747829u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x747824u; recomp_jump(c, 0x747829u); return;
}
__attribute__((noinline)) void fn_00747829(X86 *RECOMP_CTX c) {
    c->eip = 0x747829u; recomp_jump(c, 0x74782du); return;  /* 00747829 JMP 0x74782d */
}
__attribute__((noinline)) void fn_0074782b(X86 *RECOMP_CTX c) {
    {   /* 0074782b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x74782bu; recomp_jump(c, 0x74782du); return;
}
__attribute__((noinline)) void fn_0074782d(X86 *RECOMP_CTX c) {
    {   /* 0074782d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[7] + 0x20u), (uint32_t)(c->r[3]));  /* 0074782e MOV dword ptr [EDI + 0x20],EBX */
    {   /* 00747831 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x747831u; recomp_jump(c, 0x747832u); return;
}
__attribute__((noinline)) void fn_00747832(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 00747832 MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 00747836 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747838u; recomp_jump(c, 0x74785au); return; }  /* 00747838 JE 0x74785a */
    c->eip = 0x747838u; recomp_jump(c, 0x74783au); return;
}
__attribute__((noinline)) void fn_0074783a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0x8u)));  /* 0074783a MOVZX EAX,word ptr [EDI + 0x8] */
    c->r[7] = rd32((c->r[7] + 0x20u));  /* 0074783e MOV EDI,dword ptr [EDI + 0x20] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[5]);  /* 00747841 IMUL EAX,EBP */
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 00747844 LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 00747847 SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 0074784a MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0074784c SHR ECX,0x2 */
    {   /* 0074784f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 00747851 STOSD.REP */
    c->r[1] = c->r[2];  /* 00747853 MOV ECX,EDX */
    {   /* 00747855 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 00747858 STOSB.REP */
    c->eip = 0x747858u; recomp_jump(c, 0x74785au); return;
}
__attribute__((noinline)) void fn_0074785a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074785a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0074785e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0074785f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00747860 MOV dword ptr FS:[0x0],ECX */
    {   /* 00747867 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074786a RET 0x4 */
}
__attribute__((noinline)) void fn_00747870(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 00747870 MOV EAX,dword ptr [ECX + 0x28] */
    {   /* 00747873 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747875 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x747876u; recomp_jump(c, 0x74789bu); return; }  /* 00747876 JE 0x74789b */
    c->eip = 0x747876u; recomp_jump(c, 0x747878u); return;
}
__attribute__((noinline)) void fn_00747878(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[4] + 0x8u))) & 0xffffu);  /* 00747878 MOV SI,word ptr [ESP + 0x8] */
    {   /* 0074787d XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x2cu))) & 0xffu);  /* 0074787f MOV DL,byte ptr [ECX + 0x2c] */
    {   /* 00747882 AND EDX,0x3f */
        uint32_t r_ = (c->r[2] & 0x3fu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747885 CMP SI,DX */
        uint32_t a_ = (uint16_t)c->r[6], b_ = (uint16_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x747888u; recomp_jump(c, 0x74789bu); return; }  /* 00747888 JAE 0x74789b */
    c->eip = 0x747888u; recomp_jump(c, 0x74788au); return;
}
__attribute__((noinline)) void fn_0074788a(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[1] + 0x8u)));  /* 0074788a MOVZX ECX,word ptr [ECX + 0x8] */
    c->r[2] = (uint32_t)((uint16_t)c->r[6]);  /* 0074788e MOVZX EDX,SI */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[2]);  /* 00747891 IMUL ECX,EDX */
    c->r[0] = (c->r[0] + c->r[1] * 8u);  /* 00747894 LEA EAX,dword ptr [EAX + ECX*0x8] */
    {   /* 00747897 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00747898 RET 0x4 */
}
__attribute__((noinline)) void fn_0074789b(X86 *RECOMP_CTX c) {
    {   /* 0074789b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074789d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074789e RET 0x4 */
}
__attribute__((noinline)) void fn_007478b0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x4u))) & 0xffffu);  /* 007478b0 MOV AX,word ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 007478b5 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 007478b9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007478ba MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007478bc MOV ECX,dword ptr [ESP + 0xc] */
    wr16((c->r[6] + 0x8u), (uint16_t)((uint16_t)c->r[0]));  /* 007478c0 MOV word ptr [ESI + 0x8],AX */
    c->r[0] = rd32(c->r[6]);  /* 007478c4 MOV EAX,dword ptr [ESI] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 007478c6 MOV dword ptr [ESI + 0x1c],ECX */
    c->r[1] = c->r[6];  /* 007478c9 MOV ECX,ESI */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 007478cb MOV dword ptr [ESI + 0x20],EDX */
    {   /* 007478ce CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x7478d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7478ceu; recomp_jump(c, 0x7478d1u); return;
}
__attribute__((noinline)) void fn_007478d1(X86 *RECOMP_CTX c) {
    {   /* 007478d1 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7478d4u; recomp_jump(c, 0x7478eau); return; }  /* 007478d4 JE 0x7478ea */
    c->eip = 0x7478d4u; recomp_jump(c, 0x7478d6u); return;
}
__attribute__((noinline)) void fn_007478d6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 007478d6 MOV ECX,dword ptr [ESI + 0x1c] */
    {   /* 007478d9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7478dbu; recomp_jump(c, 0x7478eau); return; }  /* 007478db JE 0x7478ea */
    c->eip = 0x7478dbu; recomp_jump(c, 0x7478ddu); return;
}
__attribute__((noinline)) void fn_007478dd(X86 *RECOMP_CTX c) {
    {   /* 007478dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 007478de MOVZX ECX,AX */
    {   /* 007478e1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xcu);  /* 007478e2 LEA ECX,dword ptr [ESI + 0xc] */
    {   /* 007478e5 CALL 0x749860 */
        c->r[4] -= 4; wr32(c->r[4], 0x7478eau);
        recomp_call(c, 0x749860u);
    }
    c->eip = 0x7478e5u; recomp_jump(c, 0x7478eau); return;
}
__attribute__((noinline)) void fn_007478ea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007478ea MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007478ee MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[2]));  /* 007478f2 MOV dword ptr [ESI + 0x24],EDX */
    {   /* 007478f5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0x2cu))) & 0xffffu);  /* 007478f7 MOV CX,word ptr [ESI + 0x2c] */
    {   /* 007478fb XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 007478fd MOV DL,byte ptr [ESP + 0x1c] */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 00747901 MOV dword ptr [ESI + 0x28],EAX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00747904 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00747908 AND ECX,0xfc0 */
        uint32_t r_ = (c->r[1] & 0xfc0u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074790e AND EDX,0x3f */
        uint32_t r_ = (c->r[2] & 0x3fu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747911 OR ECX,EDX */
        uint32_t r_ = (c->r[1] | c->r[2]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747913 OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0x2cu), (uint16_t)((uint16_t)c->r[1]));  /* 00747915 MOV word ptr [ESI + 0x2c],CX */
    {   /* 00747919 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0074791a RET 0x1c */
}
__attribute__((noinline)) void fn_00747920(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x4u))) & 0xffffu);  /* 00747920 MOV AX,word ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 00747925 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 00747929 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0074792a MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074792c MOV ECX,dword ptr [ESP + 0xc] */
    wr16((c->r[6] + 0x8u), (uint16_t)((uint16_t)c->r[0]));  /* 00747930 MOV word ptr [ESI + 0x8],AX */
    c->r[0] = rd32(c->r[6]);  /* 00747934 MOV EAX,dword ptr [ESI] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 00747936 MOV dword ptr [ESI + 0x1c],ECX */
    c->r[1] = c->r[6];  /* 00747939 MOV ECX,ESI */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 0074793b MOV dword ptr [ESI + 0x20],EDX */
    {   /* 0074793e CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x747941u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x74793eu; recomp_jump(c, 0x747941u); return;
}
__attribute__((noinline)) void fn_00747941(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00747941 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00747945 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[1]));  /* 00747949 MOV dword ptr [ESI + 0x24],ECX */
    {   /* 0074794c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x2cu))) & 0xffffu);  /* 0074794e MOV AX,word ptr [ESI + 0x2c] */
    {   /* 00747952 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 00747954 MOV CL,byte ptr [ESP + 0x1c] */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[2]));  /* 00747958 MOV dword ptr [ESI + 0x28],EDX */
    {   /* 0074795b AND EAX,0xfc0 */
        uint32_t r_ = (c->r[0] & 0xfc0u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747960 AND ECX,0x3f */
        uint32_t r_ = (c->r[1] & 0x3fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747963 OR EAX,ECX */
        uint32_t r_ = (c->r[0] | c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747965 OR EAX,dword ptr [ESP + 0x20] */
        uint32_t r_ = (c->r[0] | rd32((c->r[4] + 0x20u))) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0x2cu), (uint16_t)((uint16_t)c->r[0]));  /* 00747969 MOV word ptr [ESI + 0x2c],AX */
    {   /* 0074796d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0074796e RET 0x1c */
}
__attribute__((noinline)) void fn_00747980(X86 *RECOMP_CTX c) {
    {   /* 00747980 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747981 TEST byte ptr [ESP + 0x10],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x10u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747986 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747987 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[5] & 0xffff0000u) | ((rd16((c->r[4] + 0x14u))) & 0xffffu);  /* 00747988 MOV BP,word ptr [ESP + 0x14] */
    c->r[3] = c->r[1];  /* 0074798d MOV EBX,ECX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[4] + 0x10u))) & 0xffffu);  /* 0074798f MOV CX,word ptr [ESP + 0x10] */
    {   /* 00747994 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x1cu));  /* 00747995 MOV ESI,dword ptr [EBX + 0x1c] */
    {   /* 00747998 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00747999 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x74799du; recomp_jump(c, 0x7479deu); return; }  /* 0074799d JE 0x7479de */
    c->eip = 0x74799du; recomp_jump(c, 0x74799fu); return;
}
__attribute__((noinline)) void fn_0074799f(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 0074799f MOVZX EAX,BP */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 007479a2 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[2] = (c->r[6] + c->r[0] * 4u);  /* 007479a5 LEA EDX,dword ptr [ESI + EAX*0x4] */
    c->r[0] = (uint32_t)((uint16_t)c->r[1]);  /* 007479a8 MOVZX EAX,CX */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 007479ab LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[6] = (c->r[6] + c->r[0] * 4u);  /* 007479ae LEA ESI,dword ptr [ESI + EAX*0x4] */
    {   /* 007479b1 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007479b3 SUB ESI,EDX */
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
    c->eip = 0x7479b3u; recomp_jump(c, 0x7479b5u); return;
}
__attribute__((noinline)) void fn_007479b5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + c->r[2])));  /* 007479b5 FLD float ptr [ESI + EDX*0x1] */
    {   /* 007479b8 FCOMP float ptr [EDX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[2]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007479ba FNSTSW AX */
    {   /* 007479bc TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x7479bfu; recomp_jump(c, 0x747b17u); return; }  /* 007479bf JNP 0x747b17 */
    c->eip = 0x7479bfu; recomp_jump(c, 0x7479c5u); return;
}
__attribute__((noinline)) void fn_007479c5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + c->r[2])));  /* 007479c5 FLD float ptr [ESI + EDX*0x1] */
    {   /* 007479c8 FCOMP float ptr [EDX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[2]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007479ca FNSTSW AX */
    {   /* 007479cc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7479cfu; recomp_jump(c, 0x747b22u); return; }  /* 007479cf JE 0x747b22 */
    c->eip = 0x7479cfu; recomp_jump(c, 0x7479d5u); return;
}
__attribute__((noinline)) void fn_007479d5(X86 *RECOMP_CTX c) {
    {   /* 007479d5 INC EDI */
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
    {   /* 007479d6 ADD EDX,0x4 */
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
    {   /* 007479d9 CMP EDI,0x3 */
        uint32_t a_ = c->r[7], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7479dcu; recomp_jump(c, 0x7479b5u); return; }  /* 007479dc JB 0x7479b5 */
    c->eip = 0x7479dcu; recomp_jump(c, 0x7479deu); return;
}
__attribute__((noinline)) void fn_007479de(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x20u));  /* 007479de MOV ESI,dword ptr [EBX + 0x20] */
    {   /* 007479e1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7479e3u; recomp_jump(c, 0x747a2bu); return; }  /* 007479e3 JE 0x747a2b */
    c->eip = 0x7479e3u; recomp_jump(c, 0x7479e5u); return;
}
__attribute__((noinline)) void fn_007479e5(X86 *RECOMP_CTX c) {
    {   /* 007479e5 TEST byte ptr [ESP + 0x20],0x2 */
        uint32_t r_ = (rd8((c->r[4] + 0x20u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7479eau; recomp_jump(c, 0x747a2bu); return; }  /* 007479ea JE 0x747a2b */
    c->eip = 0x7479eau; recomp_jump(c, 0x7479ecu); return;
}
__attribute__((noinline)) void fn_007479ec(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 007479ec MOVZX EAX,BP */
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 007479ef LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (uint32_t)((uint16_t)c->r[1]);  /* 007479f2 MOVZX EAX,CX */
    c->r[2] = (c->r[6] + c->r[2] * 4u);  /* 007479f5 LEA EDX,dword ptr [ESI + EDX*0x4] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 007479f8 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[6] = (c->r[6] + c->r[0] * 4u);  /* 007479fb LEA ESI,dword ptr [ESI + EAX*0x4] */
    {   /* 007479fe XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747a00 SUB ESI,EDX */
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
    c->eip = 0x747a00u; recomp_jump(c, 0x747a02u); return;
}
__attribute__((noinline)) void fn_00747a02(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + c->r[2])));  /* 00747a02 FLD float ptr [ESI + EDX*0x1] */
    {   /* 00747a05 FCOMP float ptr [EDX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[2]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00747a07 FNSTSW AX */
    {   /* 00747a09 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x747a0cu; recomp_jump(c, 0x747b17u); return; }  /* 00747a0c JNP 0x747b17 */
    c->eip = 0x747a0cu; recomp_jump(c, 0x747a12u); return;
}
__attribute__((noinline)) void fn_00747a12(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + c->r[2])));  /* 00747a12 FLD float ptr [ESI + EDX*0x1] */
    {   /* 00747a15 FCOMP float ptr [EDX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[2]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00747a17 FNSTSW AX */
    {   /* 00747a19 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747a1cu; recomp_jump(c, 0x747b22u); return; }  /* 00747a1c JE 0x747b22 */
    c->eip = 0x747a1cu; recomp_jump(c, 0x747a22u); return;
}
__attribute__((noinline)) void fn_00747a22(X86 *RECOMP_CTX c) {
    {   /* 00747a22 INC EDI */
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
    {   /* 00747a23 ADD EDX,0x4 */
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
    {   /* 00747a26 CMP EDI,0x3 */
        uint32_t a_ = c->r[7], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x747a29u; recomp_jump(c, 0x747a02u); return; }  /* 00747a29 JB 0x747a02 */
    c->eip = 0x747a29u; recomp_jump(c, 0x747a2bu); return;
}
__attribute__((noinline)) void fn_00747a2b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x24u));  /* 00747a2b MOV ESI,dword ptr [EBX + 0x24] */
    {   /* 00747a2e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747a30u; recomp_jump(c, 0x747a79u); return; }  /* 00747a30 JE 0x747a79 */
    c->eip = 0x747a30u; recomp_jump(c, 0x747a32u); return;
}
__attribute__((noinline)) void fn_00747a32(X86 *RECOMP_CTX c) {
    {   /* 00747a32 TEST byte ptr [ESP + 0x20],0x4 */
        uint32_t r_ = (rd8((c->r[4] + 0x20u)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747a37u; recomp_jump(c, 0x747a79u); return; }  /* 00747a37 JE 0x747a79 */
    c->eip = 0x747a37u; recomp_jump(c, 0x747a39u); return;
}
__attribute__((noinline)) void fn_00747a39(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 00747a39 MOVZX EAX,BP */
    c->r[2] = (uint32_t)((uint16_t)c->r[1]);  /* 00747a3c MOVZX EDX,CX */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00747a3f SHL EAX,0x4 */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 00747a42 SHL EDX,0x4 */
    {   /* 00747a45 ADD EAX,ESI */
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
    {   /* 00747a47 ADD EDX,ESI */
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
    {   /* 00747a49 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 00747a4b MOV ESI,EAX */
    {   /* 00747a4d SUB EDX,EAX */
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
    ;  /* 00747a4f NOP */
    c->eip = 0x747a4fu; recomp_jump(c, 0x747a50u); return;
}
__attribute__((noinline)) void fn_00747a50(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + c->r[6])));  /* 00747a50 FLD float ptr [EDX + ESI*0x1] */
    {   /* 00747a53 FCOMP float ptr [ESI] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[6]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00747a55 FNSTSW AX */
    {   /* 00747a57 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x747a5au; recomp_jump(c, 0x747b17u); return; }  /* 00747a5a JNP 0x747b17 */
    c->eip = 0x747a5au; recomp_jump(c, 0x747a60u); return;
}
__attribute__((noinline)) void fn_00747a60(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + c->r[6])));  /* 00747a60 FLD float ptr [EDX + ESI*0x1] */
    {   /* 00747a63 FCOMP float ptr [ESI] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[6]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00747a65 FNSTSW AX */
    {   /* 00747a67 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747a6au; recomp_jump(c, 0x747b22u); return; }  /* 00747a6a JE 0x747b22 */
    c->eip = 0x747a6au; recomp_jump(c, 0x747a70u); return;
}
__attribute__((noinline)) void fn_00747a70(X86 *RECOMP_CTX c) {
    {   /* 00747a70 INC EDI */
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
    {   /* 00747a71 ADD ESI,0x4 */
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
    {   /* 00747a74 CMP EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x747a77u; recomp_jump(c, 0x747a50u); return; }  /* 00747a77 JB 0x747a50 */
    c->eip = 0x747a77u; recomp_jump(c, 0x747a79u); return;
}
__attribute__((noinline)) void fn_00747a79(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x28u));  /* 00747a79 MOV EDI,dword ptr [EBX + 0x28] */
    {   /* 00747a7c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747a7e CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x747a80u; recomp_jump(c, 0x747b0du); return; }  /* 00747a80 JE 0x747b0d */
    c->eip = 0x747a80u; recomp_jump(c, 0x747a86u); return;
}
__attribute__((noinline)) void fn_00747a86(X86 *RECOMP_CTX c) {
    {   /* 00747a86 TEST byte ptr [ESP + 0x20],0x8 */
        uint32_t r_ = (rd8((c->r[4] + 0x20u)) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747a8bu; recomp_jump(c, 0x747b0du); return; }  /* 00747a8b JE 0x747b0d */
    c->eip = 0x747a8bu; recomp_jump(c, 0x747a91u); return;
}
__attribute__((noinline)) void fn_00747a91(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00747a91 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] + 0x8u))) & 0xffffu);  /* 00747a95 MOV DX,word ptr [ESI + 0x8] */
    {   /* 00747a99 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x2cu))) & 0xffu);  /* 00747a9b MOV AL,byte ptr [ESI + 0x2c] */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[2]));  /* 00747a9e MOV word ptr [ESP + 0x18],DX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 00747aa3 MOV dword ptr [ESP + 0x20],EBX */
    {   /* 00747aa7 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747aaa CMP AX,BX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00747aad MOV dword ptr [ESP + 0x10],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x747ab1u; recomp_jump(c, 0x747b0du); return; }  /* 00747ab1 JBE 0x747b0d */
    c->eip = 0x747ab1u; recomp_jump(c, 0x747ab3u); return;
}
__attribute__((noinline)) void fn_00747ab3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[1]);  /* 00747ab3 MOVZX EAX,CX */
    c->r[5] = (uint32_t)((uint16_t)c->r[5]);  /* 00747ab6 MOVZX EBP,BP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00747ab9 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[1] = c->r[1];  /* 00747abd LEA ECX,dword ptr [ECX] */
    c->eip = 0x747abdu; recomp_jump(c, 0x747ac0u); return;
}
__attribute__((noinline)) void fn_00747ac0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00747ac0 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = (uint32_t)((uint16_t)c->r[3]);  /* 00747ac4 MOVZX EAX,BX */
    c->r[1] = (c->r[0] + c->r[5]);  /* 00747ac7 LEA ECX,dword ptr [EAX + EBP*0x1] */
    {   /* 00747aca ADD EAX,EDX */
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
    c->r[1] = (c->r[7] + c->r[1] * 8u);  /* 00747acc LEA ECX,dword ptr [EDI + ECX*0x8] */
    c->r[2] = (c->r[7] + c->r[0] * 8u);  /* 00747acf LEA EDX,dword ptr [EDI + EAX*0x8] */
    {   /* 00747ad2 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747ad4 SUB EDX,ECX */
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
    c->eip = 0x747ad4u; recomp_jump(c, 0x747ad6u); return;
}
__attribute__((noinline)) void fn_00747ad6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + c->r[1])));  /* 00747ad6 FLD float ptr [EDX + ECX*0x1] */
    {   /* 00747ad9 FCOMP float ptr [ECX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[1]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00747adb FNSTSW AX */
    {   /* 00747add TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x747ae0u; recomp_jump(c, 0x747b17u); return; }  /* 00747ae0 JNP 0x747b17 */
    c->eip = 0x747ae0u; recomp_jump(c, 0x747ae2u); return;
}
__attribute__((noinline)) void fn_00747ae2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + c->r[1])));  /* 00747ae2 FLD float ptr [EDX + ECX*0x1] */
    {   /* 00747ae5 FCOMP float ptr [ECX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[1]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00747ae7 FNSTSW AX */
    {   /* 00747ae9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747aecu; recomp_jump(c, 0x747b22u); return; }  /* 00747aec JE 0x747b22 */
    c->eip = 0x747aecu; recomp_jump(c, 0x747aeeu); return;
}
__attribute__((noinline)) void fn_00747aee(X86 *RECOMP_CTX c) {
    {   /* 00747aee INC ESI */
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
    {   /* 00747aef ADD ECX,0x4 */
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
    {   /* 00747af2 CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x747af5u; recomp_jump(c, 0x747ad6u); return; }  /* 00747af5 JB 0x747ad6 */
    c->eip = 0x747af5u; recomp_jump(c, 0x747af7u); return;
}
__attribute__((noinline)) void fn_00747af7(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 00747af7 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00747afb MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00747aff ADD EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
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
    {   /* 00747b01 INC EAX */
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
    {   /* 00747b02 CMP AX,word ptr [ESP + 0x10] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[4] + 0x10u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00747b07 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_cf) { c->eip = 0x747b0bu; recomp_jump(c, 0x747ac0u); return; }  /* 00747b0b JB 0x747ac0 */
    c->eip = 0x747b0bu; recomp_jump(c, 0x747b0du); return;
}
__attribute__((noinline)) void fn_00747b0d(X86 *RECOMP_CTX c) {
    {   /* 00747b0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00747b0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747b0f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00747b10 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747b12 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00747b13 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00747b14 RET 0xc */
}
__attribute__((noinline)) void fn_00747b17(X86 *RECOMP_CTX c) {
    {   /* 00747b17 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00747b18 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747b19 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00747b1a OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747b1d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00747b1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00747b1f RET 0xc */
}
__attribute__((noinline)) void fn_00747b22(X86 *RECOMP_CTX c) {
    {   /* 00747b22 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00747b23 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747b24 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = 0x1u;  /* 00747b25 MOV EAX,0x1 */
    {   /* 00747b2a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00747b2b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00747b2c RET 0xc */
}
__attribute__((noinline)) void fn_00747b30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 00747b30 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 00747b33 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747b35 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x747b36u; recomp_jump(c, 0x747b44u); return; }  /* 00747b36 JE 0x747b44 */
    c->eip = 0x747b36u; recomp_jump(c, 0x747b38u); return;
}
__attribute__((noinline)) void fn_00747b38(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[1] + 0x8u)));  /* 00747b38 MOVZX EAX,word ptr [ECX + 0x8] */
    c->r[6] = (c->r[0] + c->r[0] * 2u);  /* 00747b3c LEA ESI,dword ptr [EAX + EAX*0x2] */
    c->r[6] = shl32_f(c, c->r[6], 0x2u);  /* 00747b3f SHL ESI,0x2 */
    c->eip = 0x747b42u; recomp_jump(c, 0x747b46u); return;  /* 00747b42 JMP 0x747b46 */
}
__attribute__((noinline)) void fn_00747b44(X86 *RECOMP_CTX c) {
    {   /* 00747b44 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x747b44u; recomp_jump(c, 0x747b46u); return;
}
__attribute__((noinline)) void fn_00747b46(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x20u));  /* 00747b46 MOV EAX,dword ptr [ECX + 0x20] */
    {   /* 00747b49 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747b4bu; recomp_jump(c, 0x747b6du); return; }  /* 00747b4b JE 0x747b6d */
    c->eip = 0x747b4bu; recomp_jump(c, 0x747b4du); return;
}
__attribute__((noinline)) void fn_00747b4d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x8u)));  /* 00747b4d MOVZX EDX,word ptr [ECX + 0x8] */
    {   /* 00747b51 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[1] + 0x2cu))) & 0xffffu);  /* 00747b53 MOV AX,word ptr [ECX + 0x2c] */
    {   /* 00747b57 AND EAX,0xf000 */
        uint32_t r_ = (c->r[0] & 0xf000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747b5c NEG EAX */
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
    {   /* 00747b5e SBB EAX,EAX */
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
    {   /* 00747b60 AND EAX,0x2 */
        uint32_t r_ = (c->r[0] & 0x2u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747b63 INC EAX */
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
    c->r[0] = imul2_32_f(c, c->r[0], c->r[2]);  /* 00747b64 IMUL EAX,EDX */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 00747b67 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[6] = (c->r[6] + c->r[0] * 4u);  /* 00747b6a LEA ESI,dword ptr [ESI + EAX*0x4] */
    c->eip = 0x747b6au; recomp_jump(c, 0x747b6du); return;
}
__attribute__((noinline)) void fn_00747b6d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 00747b6d MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 00747b70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747b72u; recomp_jump(c, 0x747b7du); return; }  /* 00747b72 JE 0x747b7d */
    c->eip = 0x747b72u; recomp_jump(c, 0x747b74u); return;
}
__attribute__((noinline)) void fn_00747b74(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x8u)));  /* 00747b74 MOVZX EDX,word ptr [ECX + 0x8] */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 00747b78 SHL EDX,0x4 */
    {   /* 00747b7b ADD ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    c->eip = 0x747b7bu; recomp_jump(c, 0x747b7du); return;
}
__attribute__((noinline)) void fn_00747b7d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 00747b7d MOV EAX,dword ptr [ECX + 0x28] */
    {   /* 00747b80 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747b82u; recomp_jump(c, 0x747b96u); return; }  /* 00747b82 JE 0x747b96 */
    c->eip = 0x747b82u; recomp_jump(c, 0x747b84u); return;
}
__attribute__((noinline)) void fn_00747b84(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x8u)));  /* 00747b84 MOVZX EDX,word ptr [ECX + 0x8] */
    {   /* 00747b88 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x2cu))) & 0xffu);  /* 00747b8a MOV AL,byte ptr [ECX + 0x2c] */
    {   /* 00747b8d AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = imul2_32_f(c, c->r[0], c->r[2]);  /* 00747b90 IMUL EAX,EDX */
    c->r[6] = (c->r[6] + c->r[0] * 8u);  /* 00747b93 LEA ESI,dword ptr [ESI + EAX*0x8] */
    c->eip = 0x747b93u; recomp_jump(c, 0x747b96u); return;
}
__attribute__((noinline)) void fn_00747b96(X86 *RECOMP_CTX c) {
    {   /* 00747b96 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x747b9bu);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x747b96u; recomp_jump(c, 0x747b9bu); return;
}
__attribute__((noinline)) void fn_00747b9b(X86 *RECOMP_CTX c) {
    {   /* 00747b9b ADD EAX,ESI */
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
    {   /* 00747b9d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00747b9e RET */
}
__attribute__((noinline)) void fn_00747ba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49500u);  /* 00747ba0 MOV EAX,dword ptr [0xb49500] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00747ba5 RET */
}
__attribute__((noinline)) void fn_00747bb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00747bb0 MOV EAX,dword ptr [ESP + 0x4] */
    wr32(0xb49500u, (uint32_t)(c->r[0]));  /* 00747bb4 MOV dword ptr [0xb49500],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00747bb9 RET 0x4 */
}
__attribute__((noinline)) void fn_00747bc0(X86 *RECOMP_CTX c) {
    {   /* 00747bc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747bc2 PUSH 0x989e03 */
        uint32_t v_ = 0x989e03u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00747bc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00747bcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00747bce MOV dword ptr FS:[0x0],ESP */
    {   /* 00747bd5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747bd6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747bd7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00747bd8 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 00747bda MOV dword ptr [ESP + 0x8],ESI */
    {   /* 00747bde CALL 0x6f10b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747be3u);
        recomp_call(c, 0x6f10b0u);
    }
    c->eip = 0x747bdeu; recomp_jump(c, 0x747be3u); return;
}
__attribute__((noinline)) void fn_00747be3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x1cu))) & 0xffffu);  /* 00747be3 MOV AX,word ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00747be8 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00747bec MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 00747bf0 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0x8u), (uint16_t)((uint16_t)c->r[0]));  /* 00747bf2 MOV word ptr [ESI + 0x8],AX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00747bf6 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 00747bfa MOV dword ptr [ESI + 0x1c],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00747bfd MOV ECX,dword ptr [ESP + 0x2c] */
    wr32(c->r[6], (uint32_t)(0xa3fd48u));  /* 00747c01 MOV dword ptr [ESI],0xa3fd48 */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 00747c07 MOV dword ptr [ESI + 0x20],EDX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 00747c0a MOV dword ptr [ESI + 0x24],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[1]));  /* 00747c0d MOV dword ptr [ESI + 0x28],ECX */
    wr16((c->r[6] + 0x2cu), (uint16_t)((uint16_t)c->r[3]));  /* 00747c10 MOV word ptr [ESI + 0x2c],BX */
    wr16((c->r[6] + 0x2eu), (uint16_t)((uint16_t)c->r[3]));  /* 00747c14 MOV word ptr [ESI + 0x2e],BX */
    wr8((c->r[6] + 0x30u), (uint8_t)((uint8_t)c->r[3]));  /* 00747c18 MOV byte ptr [ESI + 0x30],BL */
    wr8((c->r[6] + 0x31u), (uint8_t)((uint8_t)c->r[3]));  /* 00747c1b MOV byte ptr [ESI + 0x31],BL */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 00747c1e MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[3]));  /* 00747c22 MOV dword ptr [ESI + 0x34],EBX */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00747c25 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00747c29 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] + 0x2cu))) & 0xffffu);  /* 00747c2b MOV DX,word ptr [ESI + 0x2c] */
    {   /* 00747c2f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00747c31 MOV AL,byte ptr [ESP + 0x30] */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 00747c35 MOV byte ptr [ESP + 0x14],0x1 */
    wr8((c->r[6] + 0x3cu), (uint8_t)((uint8_t)c->r[3]));  /* 00747c3a MOV byte ptr [ESI + 0x3c],BL */
    wr8((c->r[6] + 0x3du), (uint8_t)((uint8_t)c->r[3]));  /* 00747c3d MOV byte ptr [ESI + 0x3d],BL */
    {   /* 00747c40 AND EDX,0xfc0 */
        uint32_t r_ = (c->r[2] & 0xfc0u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747c46 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747c49 OR EDX,EAX */
        uint32_t r_ = (c->r[2] | c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747c4b OR EDX,ECX */
        uint32_t r_ = (c->r[2] | c->r[1]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0x8u))) & 0xffffu);  /* 00747c4d MOV CX,word ptr [ESI + 0x8] */
    {   /* 00747c51 CMP CX,BX */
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
    wr16((c->r[6] + 0x2cu), (uint16_t)((uint16_t)c->r[2]));  /* 00747c54 MOV word ptr [ESI + 0x2c],DX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x747c58u; recomp_jump(c, 0x747c6eu); return; }  /* 00747c58 JBE 0x747c6e */
    c->eip = 0x747c58u; recomp_jump(c, 0x747c5au); return;
}
__attribute__((noinline)) void fn_00747c5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 00747c5a MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 00747c5d CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x747c5fu; recomp_jump(c, 0x747c6eu); return; }  /* 00747c5f JE 0x747c6e */
    c->eip = 0x747c5fu; recomp_jump(c, 0x747c61u); return;
}
__attribute__((noinline)) void fn_00747c61(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[1]);  /* 00747c61 MOVZX ECX,CX */
    {   /* 00747c64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747c65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xcu);  /* 00747c66 LEA ECX,dword ptr [ESI + 0xc] */
    {   /* 00747c69 CALL 0x749860 */
        c->r[4] -= 4; wr32(c->r[4], 0x747c6eu);
        recomp_call(c, 0x749860u);
    }
    c->eip = 0x747c69u; recomp_jump(c, 0x747c6eu); return;
}
__attribute__((noinline)) void fn_00747c6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00747c6e MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[3]));  /* 00747c72 MOV dword ptr [ESI + 0x38],EBX */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16(0xad0e5cu)) & 0xffffu);  /* 00747c75 MOV DX,word ptr [0xad0e5c] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[2]));  /* 00747c7c MOV word ptr [ESI + 0xa],DX */
    {   /* 00747c80 INC word ptr [0xad0e5c] */
        uint32_t ad_ = 0xad0e5cu;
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
    {   /* 00747c87 AND byte ptr [ESI + 0x2f],0xf */
        uint32_t ad_ = (c->r[6] + 0x2fu);
        uint32_t r_ = (rd8(ad_) & 0xfu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 00747c8b MOV EAX,ESI */
    {   /* 00747c8d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747c8e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00747c8f MOV dword ptr FS:[0x0],ECX */
    {   /* 00747c96 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 00747c99 RET 0x1c */
}
__attribute__((noinline)) void fn_00747ca0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb49504u;  /* 00747ca0 MOV EAX,0xb49504 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00747ca5 RET */
}
__attribute__((noinline)) void fn_00747cb0(X86 *RECOMP_CTX c) {
    {   /* 00747cb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00747cb1 MOV ESI,ECX */
    {   /* 00747cb3 CALL 0x6f10b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747cb8u);
        recomp_call(c, 0x6f10b0u);
    }
    c->eip = 0x747cb3u; recomp_jump(c, 0x747cb8u); return;
}
__attribute__((noinline)) void fn_00747cb8(X86 *RECOMP_CTX c) {
    {   /* 00747cb8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0x2eu), (uint16_t)((uint16_t)c->r[0]));  /* 00747cba MOV word ptr [ESI + 0x2e],AX */
    wr16((c->r[6] + 0x8u), (uint16_t)((uint16_t)c->r[0]));  /* 00747cbe MOV word ptr [ESI + 0x8],AX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 00747cc2 MOV dword ptr [ESI + 0x1c],EAX */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 00747cc5 MOV dword ptr [ESI + 0x20],EAX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 00747cc8 MOV dword ptr [ESI + 0x24],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 00747ccb MOV dword ptr [ESI + 0x28],EAX */
    wr16((c->r[6] + 0x2cu), (uint16_t)((uint16_t)c->r[0]));  /* 00747cce MOV word ptr [ESI + 0x2c],AX */
    wr8((c->r[6] + 0x30u), (uint8_t)((uint8_t)c->r[0]));  /* 00747cd2 MOV byte ptr [ESI + 0x30],AL */
    wr8((c->r[6] + 0x31u), (uint8_t)((uint8_t)c->r[0]));  /* 00747cd5 MOV byte ptr [ESI + 0x31],AL */
    wr32(c->r[6], (uint32_t)(0xa3fd48u));  /* 00747cd8 MOV dword ptr [ESI],0xa3fd48 */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 00747cde MOV dword ptr [ESI + 0x34],EAX */
    {   /* 00747ce1 AND byte ptr [ESI + 0x2f],0xf */
        uint32_t ad_ = (c->r[6] + 0x2fu);
        uint32_t r_ = (rd8(ad_) & 0xfu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[6] + 0x3cu), (uint8_t)((uint8_t)c->r[0]));  /* 00747ce5 MOV byte ptr [ESI + 0x3c],AL */
    wr8((c->r[6] + 0x3du), (uint8_t)((uint8_t)c->r[0]));  /* 00747ce8 MOV byte ptr [ESI + 0x3d],AL */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 00747ceb MOV dword ptr [ESI + 0x38],EAX */
    c->r[0] = c->r[6];  /* 00747cee MOV EAX,ESI */
    {   /* 00747cf0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00747cf1 RET */
}
__attribute__((noinline)) void fn_00747d00(X86 *RECOMP_CTX c) {
    {   /* 00747d00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747d02 PUSH 0x989ddb */
        uint32_t v_ = 0x989ddbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00747d07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00747d0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00747d0e MOV dword ptr FS:[0x0],ESP */
    {   /* 00747d15 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747d16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00747d17 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 00747d19 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00747d1c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747d1e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x747d1fu; recomp_jump(c, 0x747d5cu); return; }  /* 00747d1f JNE 0x747d5c */
    c->eip = 0x747d1fu; recomp_jump(c, 0x747d21u); return;
}
__attribute__((noinline)) void fn_00747d21(X86 *RECOMP_CTX c) {
    {   /* 00747d21 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00747d22 MOVZX EBX,word ptr [ESI + 0x8] */
    c->r[0] = c->r[3];  /* 00747d26 MOV EAX,EBX */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00747d28 SHL EAX,0x4 */
    {   /* 00747d2b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747d2c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747d31u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x747d2cu; recomp_jump(c, 0x747d31u); return;
}
__attribute__((noinline)) void fn_00747d31(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00747d31 MOV EDI,EAX */
    {   /* 00747d33 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 00747d36 MOV dword ptr [ESP + 0xc],EDI */
    {   /* 00747d3a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 00747d3c MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x747d44u; recomp_jump(c, 0x747d56u); return; }  /* 00747d44 JE 0x747d56 */
    c->eip = 0x747d44u; recomp_jump(c, 0x747d46u); return;
}
__attribute__((noinline)) void fn_00747d46(X86 *RECOMP_CTX c) {
    {   /* 00747d46 PUSH 0x4773f0 */
        uint32_t v_ = 0x4773f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747d4b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747d4c PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747d4e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747d4f CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x747d54u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x747d4fu; recomp_jump(c, 0x747d54u); return;
}
__attribute__((noinline)) void fn_00747d54(X86 *RECOMP_CTX c) {
    c->eip = 0x747d54u; recomp_jump(c, 0x747d58u); return;  /* 00747d54 JMP 0x747d58 */
}
__attribute__((noinline)) void fn_00747d56(X86 *RECOMP_CTX c) {
    {   /* 00747d56 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x747d56u; recomp_jump(c, 0x747d58u); return;
}
__attribute__((noinline)) void fn_00747d58(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[7]));  /* 00747d58 MOV dword ptr [ESI + 0x24],EDI */
    {   /* 00747d5b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x747d5bu; recomp_jump(c, 0x747d5cu); return;
}
__attribute__((noinline)) void fn_00747d5c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 00747d5c MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 00747d60 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747d62u; recomp_jump(c, 0x747da5u); return; }  /* 00747d62 JE 0x747da5 */
    c->eip = 0x747d62u; recomp_jump(c, 0x747d64u); return;
}
__attribute__((noinline)) void fn_00747d64(X86 *RECOMP_CTX c) {
    {   /* 00747d64 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747d66 CMP word ptr [ESI + 0x8],AX */
        uint32_t ad_ = (c->r[6] + 0x8u);
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x747d6au; recomp_jump(c, 0x747da5u); return; }  /* 00747d6a JBE 0x747da5 */
    c->eip = 0x747d6au; recomp_jump(c, 0x747d6cu); return;
}
__attribute__((noinline)) void fn_00747d6c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00747d6c LEA ESP,dword ptr [ESP] */
    c->eip = 0x747d6cu; recomp_jump(c, 0x747d70u); return;
}
__attribute__((noinline)) void fn_00747d70(X86 *RECOMP_CTX c) {
L_00747d70: ;
    c->r[7] = rd32((c->r[6] + 0x24u));  /* 00747d70 MOV EDI,dword ptr [ESI + 0x24] */
    c->r[2] = rd32(0xacf820u);  /* 00747d73 MOV EDX,dword ptr [0xacf820] */
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 00747d79 MOVZX ECX,AX */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 00747d7c SHL ECX,0x4 */
    {   /* 00747d7f ADD ECX,EDI */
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00747d81 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xacf824u);  /* 00747d83 MOV EDX,dword ptr [0xacf824] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00747d89 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xacf828u);  /* 00747d8c MOV EDX,dword ptr [0xacf828] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00747d92 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32(0xacf82cu);  /* 00747d95 MOV EDX,dword ptr [0xacf82c] */
    {   /* 00747d9b INC EAX */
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
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 00747d9c MOV dword ptr [ECX + 0xc],EDX */
    {   /* 00747d9f CMP AX,word ptr [ESI + 0x8] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[6] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x00747d70u); }  /* 00747da3 JB 0x747d70 */
    c->eip = 0x747da3u; recomp_jump(c, 0x747da5u); return;
}
__attribute__((noinline)) void fn_00747da5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00747da5 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00747da9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00747daa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00747dab MOV dword ptr FS:[0x0],ECX */
    {   /* 00747db2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00747db5 RET 0x4 */
}
__attribute__((noinline)) void fn_00747dc0(X86 *RECOMP_CTX c) {
    {   /* 00747dc0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747dc1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747dc2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00747dc3 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 00747dc5 MOV EAX,dword ptr [ESI] */
    {   /* 00747dc7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747dc8 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x747dcbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x747dc8u; recomp_jump(c, 0x747dcbu); return;
}
__attribute__((noinline)) void fn_00747dcb(X86 *RECOMP_CTX c) {
    {   /* 00747dcb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747dcdu; recomp_jump(c, 0x747e6eu); return; }  /* 00747dcd JE 0x747e6e */
    c->eip = 0x747dcdu; recomp_jump(c, 0x747dd3u); return;
}
__attribute__((noinline)) void fn_00747dd3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00747dd3 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00747dd7 CMP ECX,dword ptr [ESI + 0x1c] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0x1cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747ddau; recomp_jump(c, 0x747dfau); return; }  /* 00747dda JE 0x747dfa */
    c->eip = 0x747ddau; recomp_jump(c, 0x747ddcu); return;
}
__attribute__((noinline)) void fn_00747ddc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00747ddc MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00747dde MOV ECX,ESI */
    {   /* 00747de0 CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x747de3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x747de0u; recomp_jump(c, 0x747de3u); return;
}
__attribute__((noinline)) void fn_00747de3(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00747de3 MOV EDI,EAX */
    {   /* 00747de5 DEC dword ptr [EDI + 0xc] */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x747de8u; recomp_jump(c, 0x747dfau); return; }  /* 00747de8 JNE 0x747dfa */
    c->eip = 0x747de8u; recomp_jump(c, 0x747deau); return;
}
__attribute__((noinline)) void fn_00747dea(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00747dea MOV ECX,EDI */
    {   /* 00747dec CALL 0x69c630 */
        c->r[4] -= 4; wr32(c->r[4], 0x747df1u);
        recomp_call(c, 0x69c630u);
    }
    c->eip = 0x747decu; recomp_jump(c, 0x747df1u); return;
}
__attribute__((noinline)) void fn_00747df1(X86 *RECOMP_CTX c) {
    {   /* 00747df1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747df2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747df7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x747df2u; recomp_jump(c, 0x747df7u); return;
}
__attribute__((noinline)) void fn_00747df7(X86 *RECOMP_CTX c) {
    {   /* 00747df7 ADD ESP,0x4 */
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
    c->eip = 0x747df7u; recomp_jump(c, 0x747dfau); return;
}
__attribute__((noinline)) void fn_00747dfa(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 00747dfa MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 00747dfe CMP EBP,dword ptr [ESI + 0x20] */
        uint32_t a_ = c->r[5], b_ = rd32((c->r[6] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747e01u; recomp_jump(c, 0x747e21u); return; }  /* 00747e01 JE 0x747e21 */
    c->eip = 0x747e01u; recomp_jump(c, 0x747e03u); return;
}
__attribute__((noinline)) void fn_00747e03(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00747e03 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00747e05 MOV ECX,ESI */
    {   /* 00747e07 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x747e0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x747e07u; recomp_jump(c, 0x747e0au); return;
}
__attribute__((noinline)) void fn_00747e0a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00747e0a MOV EDI,EAX */
    {   /* 00747e0c DEC dword ptr [EDI + 0xc] */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x747e0fu; recomp_jump(c, 0x747e21u); return; }  /* 00747e0f JNE 0x747e21 */
    c->eip = 0x747e0fu; recomp_jump(c, 0x747e11u); return;
}
__attribute__((noinline)) void fn_00747e11(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00747e11 MOV ECX,EDI */
    {   /* 00747e13 CALL 0x69c630 */
        c->r[4] -= 4; wr32(c->r[4], 0x747e18u);
        recomp_call(c, 0x69c630u);
    }
    c->eip = 0x747e13u; recomp_jump(c, 0x747e18u); return;
}
__attribute__((noinline)) void fn_00747e18(X86 *RECOMP_CTX c) {
    {   /* 00747e18 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747e19 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747e1eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x747e19u; recomp_jump(c, 0x747e1eu); return;
}
__attribute__((noinline)) void fn_00747e1e(X86 *RECOMP_CTX c) {
    {   /* 00747e1e ADD ESP,0x4 */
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
    c->eip = 0x747e1eu; recomp_jump(c, 0x747e21u); return;
}
__attribute__((noinline)) void fn_00747e21(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00747e21 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00747e25 CMP ECX,dword ptr [ESI + 0x24] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0x24u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747e28u; recomp_jump(c, 0x747e48u); return; }  /* 00747e28 JE 0x747e48 */
    c->eip = 0x747e28u; recomp_jump(c, 0x747e2au); return;
}
__attribute__((noinline)) void fn_00747e2a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00747e2a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00747e2c MOV ECX,ESI */
    {   /* 00747e2e CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x747e31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x747e2eu; recomp_jump(c, 0x747e31u); return;
}
__attribute__((noinline)) void fn_00747e31(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00747e31 MOV EDI,EAX */
    {   /* 00747e33 DEC dword ptr [EDI + 0xc] */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x747e36u; recomp_jump(c, 0x747e48u); return; }  /* 00747e36 JNE 0x747e48 */
    c->eip = 0x747e36u; recomp_jump(c, 0x747e38u); return;
}
__attribute__((noinline)) void fn_00747e38(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00747e38 MOV ECX,EDI */
    {   /* 00747e3a CALL 0x69c630 */
        c->r[4] -= 4; wr32(c->r[4], 0x747e3fu);
        recomp_call(c, 0x69c630u);
    }
    c->eip = 0x747e3au; recomp_jump(c, 0x747e3fu); return;
}
__attribute__((noinline)) void fn_00747e3f(X86 *RECOMP_CTX c) {
    {   /* 00747e3f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747e40 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747e45u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x747e40u; recomp_jump(c, 0x747e45u); return;
}
__attribute__((noinline)) void fn_00747e45(X86 *RECOMP_CTX c) {
    {   /* 00747e45 ADD ESP,0x4 */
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
    c->eip = 0x747e45u; recomp_jump(c, 0x747e48u); return;
}
__attribute__((noinline)) void fn_00747e48(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 00747e48 MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 00747e4c CMP EBX,dword ptr [ESI + 0x28] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[6] + 0x28u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747e4fu; recomp_jump(c, 0x747ebau); return; }  /* 00747e4f JE 0x747eba */
    c->eip = 0x747e4fu; recomp_jump(c, 0x747e51u); return;
}
__attribute__((noinline)) void fn_00747e51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00747e51 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00747e53 MOV ECX,ESI */
    {   /* 00747e55 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x747e58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x747e55u; recomp_jump(c, 0x747e58u); return;
}
__attribute__((noinline)) void fn_00747e58(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00747e58 MOV EDI,EAX */
    {   /* 00747e5a DEC dword ptr [EDI + 0xc] */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x747e5du; recomp_jump(c, 0x747ebau); return; }  /* 00747e5d JNE 0x747eba */
    c->eip = 0x747e5du; recomp_jump(c, 0x747e5fu); return;
}
__attribute__((noinline)) void fn_00747e5f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00747e5f MOV ECX,EDI */
    {   /* 00747e61 CALL 0x69c630 */
        c->r[4] -= 4; wr32(c->r[4], 0x747e66u);
        recomp_call(c, 0x69c630u);
    }
    c->eip = 0x747e61u; recomp_jump(c, 0x747e66u); return;
}
__attribute__((noinline)) void fn_00747e66(X86 *RECOMP_CTX c) {
    {   /* 00747e66 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747e67 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747e6cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x747e67u; recomp_jump(c, 0x747e6cu); return;
}
__attribute__((noinline)) void fn_00747e6c(X86 *RECOMP_CTX c) {
    c->eip = 0x747e6cu; recomp_jump(c, 0x747eb7u); return;  /* 00747e6c JMP 0x747eb7 */
}
__attribute__((noinline)) void fn_00747e6e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 00747e6e MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 00747e71 CMP dword ptr [ESP + 0x18],EAX */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x747e75u; recomp_jump(c, 0x747e80u); return; }  /* 00747e75 JE 0x747e80 */
    c->eip = 0x747e75u; recomp_jump(c, 0x747e77u); return;
}
__attribute__((noinline)) void fn_00747e77(X86 *RECOMP_CTX c) {
    {   /* 00747e77 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747e78 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747e7du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x747e78u; recomp_jump(c, 0x747e7du); return;
}
__attribute__((noinline)) void fn_00747e7d(X86 *RECOMP_CTX c) {
    {   /* 00747e7d ADD ESP,0x4 */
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
    c->eip = 0x747e7du; recomp_jump(c, 0x747e80u); return;
}
__attribute__((noinline)) void fn_00747e80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 00747e80 MOV EAX,dword ptr [ESI + 0x20] */
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 00747e83 MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 00747e87 CMP EBP,EAX */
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
    if (c->eflags_zf) { c->eip = 0x747e89u; recomp_jump(c, 0x747e94u); return; }  /* 00747e89 JE 0x747e94 */
    c->eip = 0x747e89u; recomp_jump(c, 0x747e8bu); return;
}
__attribute__((noinline)) void fn_00747e8b(X86 *RECOMP_CTX c) {
    {   /* 00747e8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747e8c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747e91u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x747e8cu; recomp_jump(c, 0x747e91u); return;
}
__attribute__((noinline)) void fn_00747e91(X86 *RECOMP_CTX c) {
    {   /* 00747e91 ADD ESP,0x4 */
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
    c->eip = 0x747e91u; recomp_jump(c, 0x747e94u); return;
}
__attribute__((noinline)) void fn_00747e94(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 00747e94 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00747e97 CMP dword ptr [ESP + 0x20],EAX */
        uint32_t ad_ = (c->r[4] + 0x20u);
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
    if (c->eflags_zf) { c->eip = 0x747e9bu; recomp_jump(c, 0x747ea6u); return; }  /* 00747e9b JE 0x747ea6 */
    c->eip = 0x747e9bu; recomp_jump(c, 0x747e9du); return;
}
__attribute__((noinline)) void fn_00747e9d(X86 *RECOMP_CTX c) {
    {   /* 00747e9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747e9e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747ea3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x747e9eu; recomp_jump(c, 0x747ea3u); return;
}
__attribute__((noinline)) void fn_00747ea3(X86 *RECOMP_CTX c) {
    {   /* 00747ea3 ADD ESP,0x4 */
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
    c->eip = 0x747ea3u; recomp_jump(c, 0x747ea6u); return;
}
__attribute__((noinline)) void fn_00747ea6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 00747ea6 MOV EAX,dword ptr [ESI + 0x28] */
    c->r[3] = rd32((c->r[4] + 0x24u));  /* 00747ea9 MOV EBX,dword ptr [ESP + 0x24] */
    {   /* 00747ead CMP EBX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x747eafu; recomp_jump(c, 0x747ebau); return; }  /* 00747eaf JE 0x747eba */
    c->eip = 0x747eafu; recomp_jump(c, 0x747eb1u); return;
}
__attribute__((noinline)) void fn_00747eb1(X86 *RECOMP_CTX c) {
    {   /* 00747eb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747eb2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x747eb7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x747eb2u; recomp_jump(c, 0x747eb7u); return;
}
__attribute__((noinline)) void fn_00747eb7(X86 *RECOMP_CTX c) {
    {   /* 00747eb7 ADD ESP,0x4 */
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
    c->eip = 0x747eb7u; recomp_jump(c, 0x747ebau); return;
}
__attribute__((noinline)) void fn_00747eba(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[4] + 0x14u))) & 0xffffu);  /* 00747eba MOV CX,word ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00747ebf MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[6]);  /* 00747ec3 MOV EAX,dword ptr [ESI] */
    wr16((c->r[6] + 0x8u), (uint16_t)((uint16_t)c->r[1]));  /* 00747ec5 MOV word ptr [ESI + 0x8],CX */
    c->r[1] = c->r[6];  /* 00747ec9 MOV ECX,ESI */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[2]));  /* 00747ecb MOV dword ptr [ESI + 0x1c],EDX */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[5]));  /* 00747ece MOV dword ptr [ESI + 0x20],EBP */
    {   /* 00747ed1 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x747ed4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x747ed1u; recomp_jump(c, 0x747ed4u); return;
}
__attribute__((noinline)) void fn_00747ed4(X86 *RECOMP_CTX c) {
    {   /* 00747ed4 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747ed7u; recomp_jump(c, 0x747eedu); return; }  /* 00747ed7 JE 0x747eed */
    c->eip = 0x747ed7u; recomp_jump(c, 0x747ed9u); return;
}
__attribute__((noinline)) void fn_00747ed9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 00747ed9 MOV ECX,dword ptr [ESI + 0x1c] */
    {   /* 00747edc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747edeu; recomp_jump(c, 0x747eedu); return; }  /* 00747ede JE 0x747eed */
    c->eip = 0x747edeu; recomp_jump(c, 0x747ee0u); return;
}
__attribute__((noinline)) void fn_00747ee0(X86 *RECOMP_CTX c) {
    {   /* 00747ee0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 00747ee1 MOVZX ECX,AX */
    {   /* 00747ee4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xcu);  /* 00747ee5 LEA ECX,dword ptr [ESI + 0xc] */
    {   /* 00747ee8 CALL 0x749860 */
        c->r[4] -= 4; wr32(c->r[4], 0x747eedu);
        recomp_call(c, 0x749860u);
    }
    c->eip = 0x747ee8u; recomp_jump(c, 0x747eedu); return;
}
__attribute__((noinline)) void fn_00747eed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00747eed MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00747ef1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x2cu))) & 0xffffu);  /* 00747ef3 MOV AX,word ptr [ESI + 0x2c] */
    {   /* 00747ef7 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 00747ef9 MOV CL,byte ptr [ESP + 0x28] */
    {   /* 00747efd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 00747efe MOV dword ptr [ESI + 0x28],EBX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[2]));  /* 00747f01 MOV dword ptr [ESI + 0x24],EDX */
    {   /* 00747f04 AND EAX,0xfc0 */
        uint32_t r_ = (c->r[0] & 0xfc0u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747f09 AND ECX,0x3f */
        uint32_t r_ = (c->r[1] & 0x3fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747f0c OR EAX,ECX */
        uint32_t r_ = (c->r[0] | c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747f0e OR EAX,dword ptr [ESP + 0x28] */
        uint32_t r_ = (c->r[0] | rd32((c->r[4] + 0x28u))) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0x2cu), (uint16_t)((uint16_t)c->r[0]));  /* 00747f12 MOV word ptr [ESI + 0x2c],AX */
    {   /* 00747f16 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747f17 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00747f18 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 00747f19 RET 0x1c */
}
__attribute__((noinline)) void fn_00747f20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00747f20 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00747f24 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 00747f25 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 00747f29 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747f2a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00747f2b MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00747f2d MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00747f31 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00747f32 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 00747f36 ADD EAX,ECX */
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
    c->r[1] = (uint32_t)(rd16((c->r[7] + c->r[1] * 2u)));  /* 00747f38 MOVZX ECX,word ptr [EDI + ECX*0x2] */
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 00747f3c SAR EAX,0x1 */
    {   /* 00747f3e XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[5] & 0xffff0000u) | ((rd16((c->r[7] + c->r[0] * 2u))) & 0xffffu);  /* 00747f40 MOV BP,word ptr [EDI + EAX*0x2] */
    {   /* 00747f44 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 00747f45 MOV dword ptr [ESP + 0x20],ECX */
    {   /* 00747f49 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747f4a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00747f4b MOV ECX,ESI */
    {   /* 00747f4d CALL 0x747980 */
        c->r[4] -= 4; wr32(c->r[4], 0x747f52u);
        recomp_call(c, 0x747980u);
    }
    c->eip = 0x747f4du; recomp_jump(c, 0x747f52u); return;
}
__attribute__((noinline)) void fn_00747f52(X86 *RECOMP_CTX c) {
    {   /* 00747f52 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747f54 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x747f55u; recomp_jump(c, 0x747f92u); return; }  /* 00747f55 JGE 0x747f92 */
    c->eip = 0x747f55u; recomp_jump(c, 0x747f57u); return;
}
__attribute__((noinline)) void fn_00747f57(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00747f57 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[7] = (uint32_t)(rd16((c->r[7] + c->r[1] * 2u)));  /* 00747f5b MOVZX EDI,word ptr [EDI + ECX*0x2] */
    {   /* 00747f5f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747f60 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00747f61 MOV ECX,ESI */
    {   /* 00747f63 CALL 0x747980 */
        c->r[4] -= 4; wr32(c->r[4], 0x747f68u);
        recomp_call(c, 0x747980u);
    }
    c->eip = 0x747f63u; recomp_jump(c, 0x747f68u); return;
}
__attribute__((noinline)) void fn_00747f68(X86 *RECOMP_CTX c) {
    {   /* 00747f68 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x747f6au; recomp_jump(c, 0x747fc8u); return; }  /* 00747f6a JL 0x747fc8 */
    c->eip = 0x747f6au; recomp_jump(c, 0x747f6cu); return;
}
__attribute__((noinline)) void fn_00747f6c(X86 *RECOMP_CTX c) {
    {   /* 00747f6c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 00747f6d MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 00747f71 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747f72 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00747f73 MOV ECX,ESI */
    {   /* 00747f75 CALL 0x747980 */
        c->r[4] -= 4; wr32(c->r[4], 0x747f7au);
        recomp_call(c, 0x747980u);
    }
    c->eip = 0x747f75u; recomp_jump(c, 0x747f7au); return;
}
__attribute__((noinline)) void fn_00747f7a(X86 *RECOMP_CTX c) {
    {   /* 00747f7a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x747f7cu; recomp_jump(c, 0x747f88u); return; }  /* 00747f7c JGE 0x747f88 */
    c->eip = 0x747f7cu; recomp_jump(c, 0x747f7eu); return;
}
__attribute__((noinline)) void fn_00747f7e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[7]);  /* 00747f7e MOVZX EAX,DI */
    {   /* 00747f81 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00747f82 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747f83 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00747f84 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00747f85 RET 0x10 */
}
__attribute__((noinline)) void fn_00747f88(X86 *RECOMP_CTX c) {
    {   /* 00747f88 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00747f89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747f8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[3]);  /* 00747f8b MOVZX EAX,BX */
    {   /* 00747f8e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00747f8f RET 0x10 */
}
__attribute__((noinline)) void fn_00747f92(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00747f92 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[7] = (uint32_t)(rd16((c->r[7] + c->r[2] * 2u)));  /* 00747f96 MOVZX EDI,word ptr [EDI + EDX*0x2] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00747f9a MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00747f9e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747f9f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00747fa0 MOV ECX,ESI */
    {   /* 00747fa2 CALL 0x747980 */
        c->r[4] -= 4; wr32(c->r[4], 0x747fa7u);
        recomp_call(c, 0x747980u);
    }
    c->eip = 0x747fa2u; recomp_jump(c, 0x747fa7u); return;
}
__attribute__((noinline)) void fn_00747fa7(X86 *RECOMP_CTX c) {
    {   /* 00747fa7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x747fa9u; recomp_jump(c, 0x747fb7u); return; }  /* 00747fa9 JGE 0x747fb7 */
    c->eip = 0x747fa9u; recomp_jump(c, 0x747fabu); return;
}
__attribute__((noinline)) void fn_00747fab(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x1cu)));  /* 00747fab MOVZX EAX,word ptr [ESP + 0x1c] */
    {   /* 00747fb0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00747fb1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747fb2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00747fb3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00747fb4 RET 0x10 */
}
__attribute__((noinline)) void fn_00747fb7(X86 *RECOMP_CTX c) {
    {   /* 00747fb7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747fb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00747fb9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00747fba MOV ECX,ESI */
    {   /* 00747fbc CALL 0x747980 */
        c->r[4] -= 4; wr32(c->r[4], 0x747fc1u);
        recomp_call(c, 0x747980u);
    }
    c->eip = 0x747fbcu; recomp_jump(c, 0x747fc1u); return;
}
__attribute__((noinline)) void fn_00747fc1(X86 *RECOMP_CTX c) {
    {   /* 00747fc1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)((uint16_t)c->r[7]);  /* 00747fc3 MOVZX EAX,DI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x747fc6u; recomp_jump(c, 0x747fcbu); return; }  /* 00747fc6 JL 0x747fcb */
    c->eip = 0x747fc6u; recomp_jump(c, 0x747fc8u); return;
}
__attribute__((noinline)) void fn_00747fc8(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 00747fc8 MOVZX EAX,BP */
    c->eip = 0x747fc8u; recomp_jump(c, 0x747fcbu); return;
}
__attribute__((noinline)) void fn_00747fcb(X86 *RECOMP_CTX c) {
    {   /* 00747fcb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00747fcc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00747fcd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00747fce POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00747fcf RET 0x10 */
}
__attribute__((noinline)) void fn_00747fe0(X86 *RECOMP_CTX c) {
    {   /* 00747fe0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00747fe1 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x3cu))) & 0xffu);  /* 00747fe3 MOV AL,byte ptr [EDI + 0x3c] */
    {   /* 00747fe6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747fe8u; recomp_jump(c, 0x747ff0u); return; }  /* 00747fe8 JE 0x747ff0 */
    c->eip = 0x747fe8u; recomp_jump(c, 0x747feau); return;
}
__attribute__((noinline)) void fn_00747fea(X86 *RECOMP_CTX c) {
    {   /* 00747fea XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00747fec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00747fed RET 0x4 */
}
__attribute__((noinline)) void fn_00747ff0(X86 *RECOMP_CTX c) {
    {   /* 00747ff0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 00747ff1 MOV BL,byte ptr [ESP + 0xc] */
    {   /* 00747ff5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0x34u));  /* 00747ff6 MOV ESI,dword ptr [EDI + 0x34] */
    {   /* 00747ff9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x747ffbu; recomp_jump(c, 0x748039u); return; }  /* 00747ffb JE 0x748039 */
    c->eip = 0x747ffbu; recomp_jump(c, 0x747ffdu); return;
}
__attribute__((noinline)) void fn_00747ffd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00747ffd MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00747fff MOV ECX,ESI */
    {   /* 00748001 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x748004u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748001u; recomp_jump(c, 0x748004u); return;
}
__attribute__((noinline)) void fn_00748004(X86 *RECOMP_CTX c) {
    {   /* 00748004 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748006u; recomp_jump(c, 0x748039u); return; }  /* 00748006 JE 0x748039 */
    c->eip = 0x748006u; recomp_jump(c, 0x748008u); return;
}
__attribute__((noinline)) void fn_00748008(X86 *RECOMP_CTX c) {
    {   /* 00748008 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74800au; recomp_jump(c, 0x748023u); return; }  /* 0074800a JE 0x748023 */
    c->eip = 0x74800au; recomp_jump(c, 0x74800cu); return;
}
__attribute__((noinline)) void fn_0074800c(X86 *RECOMP_CTX c) {
    {   /* 0074800c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0074800e MOV ECX,ESI */
    {   /* 00748010 CALL 0x7457d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748015u);
        recomp_call(c, 0x7457d0u);
    }
    c->eip = 0x748010u; recomp_jump(c, 0x748015u); return;
}
__attribute__((noinline)) void fn_00748015(X86 *RECOMP_CTX c) {
    {   /* 00748015 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[7] + 0x3du), (uint8_t)((uint8_t)c->r[3]));  /* 00748016 MOV byte ptr [EDI + 0x3d],BL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00748019 MOV AL,0x1 */
    {   /* 0074801b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr8((c->r[7] + 0x3cu), (uint8_t)((uint8_t)c->r[0]));  /* 0074801c MOV byte ptr [EDI + 0x3c],AL */
    {   /* 0074801f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00748020 RET 0x4 */
}
__attribute__((noinline)) void fn_00748023(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00748023 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00748027 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748028 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0074802a MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0074802c MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 00748034 CALL 0x745790 */
        c->r[4] -= 4; wr32(c->r[4], 0x748039u);
        recomp_call(c, 0x745790u);
    }
    c->eip = 0x748034u; recomp_jump(c, 0x748039u); return;
}
__attribute__((noinline)) void fn_00748039(X86 *RECOMP_CTX c) {
    {   /* 00748039 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[7] + 0x3du), (uint8_t)((uint8_t)c->r[3]));  /* 0074803a MOV byte ptr [EDI + 0x3d],BL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0074803d MOV AL,0x1 */
    {   /* 0074803f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr8((c->r[7] + 0x3cu), (uint8_t)((uint8_t)c->r[0]));  /* 00748040 MOV byte ptr [EDI + 0x3c],AL */
    {   /* 00748043 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00748044 RET 0x4 */
}
__attribute__((noinline)) void fn_00748050(X86 *RECOMP_CTX c) {
    {   /* 00748050 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00748051 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x3cu))) & 0xffu);  /* 00748053 MOV AL,byte ptr [ESI + 0x3c] */
    {   /* 00748056 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748058u; recomp_jump(c, 0x748082u); return; }  /* 00748058 JE 0x748082 */
    c->eip = 0x748058u; recomp_jump(c, 0x74805au); return;
}
__attribute__((noinline)) void fn_0074805a(X86 *RECOMP_CTX c) {
    {   /* 0074805a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x34u));  /* 0074805b MOV EDI,dword ptr [ESI + 0x34] */
    {   /* 0074805e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748060u; recomp_jump(c, 0x74807du); return; }  /* 00748060 JE 0x74807d */
    c->eip = 0x748060u; recomp_jump(c, 0x748062u); return;
}
__attribute__((noinline)) void fn_00748062(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00748062 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00748064 MOV ECX,EDI */
    {   /* 00748066 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x748069u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748066u; recomp_jump(c, 0x748069u); return;
}
__attribute__((noinline)) void fn_00748069(X86 *RECOMP_CTX c) {
    {   /* 00748069 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74806bu; recomp_jump(c, 0x74807du); return; }  /* 0074806b JE 0x74807d */
    c->eip = 0x74806bu; recomp_jump(c, 0x74806du); return;
}
__attribute__((noinline)) void fn_0074806d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x3du))) & 0xffu);  /* 0074806d MOV AL,byte ptr [ESI + 0x3d] */
    {   /* 00748070 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748072u; recomp_jump(c, 0x74807du); return; }  /* 00748072 JNE 0x74807d */
    c->eip = 0x748072u; recomp_jump(c, 0x748074u); return;
}
__attribute__((noinline)) void fn_00748074(X86 *RECOMP_CTX c) {
    {   /* 00748074 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00748076 MOV ECX,EDI */
    {   /* 00748078 CALL 0x7457d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74807du);
        recomp_call(c, 0x7457d0u);
    }
    c->eip = 0x748078u; recomp_jump(c, 0x74807du); return;
}
__attribute__((noinline)) void fn_0074807d(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x3cu), (uint8_t)(0x0u));  /* 0074807d MOV byte ptr [ESI + 0x3c],0x0 */
    {   /* 00748081 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x748081u; recomp_jump(c, 0x748082u); return;
}
__attribute__((noinline)) void fn_00748082(X86 *RECOMP_CTX c) {
    {   /* 00748082 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00748083 RET */
}
__attribute__((noinline)) void fn_00748090(X86 *RECOMP_CTX c) {
    {   /* 00748090 SUB ESP,0x18 */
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
    {   /* 00748093 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748094 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00748095 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x3cu))) & 0xffu);  /* 00748097 MOV AL,byte ptr [EDI + 0x3c] */
    {   /* 0074809a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074809c CMP AL,BL */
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
    if (c->eflags_zf) { c->eip = 0x74809eu; recomp_jump(c, 0x74811fu); return; }  /* 0074809e JE 0x74811f */
    c->eip = 0x74809eu; recomp_jump(c, 0x7480a0u); return;
}
__attribute__((noinline)) void fn_007480a0(X86 *RECOMP_CTX c) {
    {   /* 007480a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0x34u));  /* 007480a1 MOV ESI,dword ptr [EDI + 0x34] */
    {   /* 007480a4 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 007480a6 MOV dword ptr [ESP + 0x10],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 007480aa MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 007480ae MOV dword ptr [ESP + 0xc],EBX */
    if (c->eflags_zf) { c->eip = 0x7480b2u; recomp_jump(c, 0x7480f1u); return; }  /* 007480b2 JE 0x7480f1 */
    c->eip = 0x7480b2u; recomp_jump(c, 0x7480b4u); return;
}
__attribute__((noinline)) void fn_007480b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007480b4 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 007480b6 MOV ECX,ESI */
    {   /* 007480b8 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7480bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7480b8u; recomp_jump(c, 0x7480bbu); return;
}
__attribute__((noinline)) void fn_007480bb(X86 *RECOMP_CTX c) {
    {   /* 007480bb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7480bdu; recomp_jump(c, 0x7480e9u); return; }  /* 007480bd JE 0x7480e9 */
    c->eip = 0x7480bdu; recomp_jump(c, 0x7480bfu); return;
}
__attribute__((noinline)) void fn_007480bf(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 007480bf LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007480c3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 007480c4 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007480c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 007480c9 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 007480cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 007480ce LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 007480d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 007480d3 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 007480d7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 007480d8 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 007480dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007480dd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007480de MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 007480e0 MOV dword ptr [ESP + 0x30],EBX */
    {   /* 007480e4 CALL 0x745910 */
        c->r[4] -= 4; wr32(c->r[4], 0x7480e9u);
        recomp_call(c, 0x745910u);
    }
    c->eip = 0x7480e4u; recomp_jump(c, 0x7480e9u); return;
}
__attribute__((noinline)) void fn_007480e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007480e9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 007480ed CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x7480efu; recomp_jump(c, 0x74810eu); return; }  /* 007480ef JNE 0x74810e */
    c->eip = 0x7480efu; recomp_jump(c, 0x7480f1u); return;
}
__attribute__((noinline)) void fn_007480f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 007480f1 MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 007480f4 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 007480f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[2] = 0xcu;  /* 007480f9 MOV EDX,0xc */
    {   /* 007480fe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 007480ff MOV byte ptr [EAX + 0x8],BL */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00748102 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00748104 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 00748107 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00748108 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074810b RET 0x4 */
}
__attribute__((noinline)) void fn_0074810e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0074810e MOV EAX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00748112 MOV EDX,dword ptr [ESP + 0x10] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00748116 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00748118 MOV dword ptr [EAX + 0x4],EDX */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 0074811b MOV byte ptr [EAX + 0x8],BL */
    {   /* 0074811e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x74811eu; recomp_jump(c, 0x74811fu); return;
}
__attribute__((noinline)) void fn_0074811f(X86 *RECOMP_CTX c) {
    {   /* 0074811f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00748120 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00748121 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00748124 RET 0x4 */
}
__attribute__((noinline)) void fn_00748130(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x3cu))) & 0xffu);  /* 00748130 MOV AL,byte ptr [ECX + 0x3c] */
    {   /* 00748133 SUB ESP,0x18 */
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
    {   /* 00748136 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748137 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00748139 CMP AL,BL */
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
    if (c->eflags_zf) { c->eip = 0x74813bu; recomp_jump(c, 0x7481a2u); return; }  /* 0074813b JE 0x7481a2 */
    c->eip = 0x74813bu; recomp_jump(c, 0x74813du); return;
}
__attribute__((noinline)) void fn_0074813d(X86 *RECOMP_CTX c) {
    {   /* 0074813d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x34u));  /* 0074813e MOV ESI,dword ptr [ECX + 0x34] */
    {   /* 00748141 CMP ESI,EBX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 00748143 MOV dword ptr [ESP + 0xc],EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 00748147 MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[3]));  /* 0074814b MOV dword ptr [ESP + 0x8],EBX */
    if (c->eflags_zf) { c->eip = 0x74814fu; recomp_jump(c, 0x74818du); return; }  /* 0074814f JE 0x74818d */
    c->eip = 0x74814fu; recomp_jump(c, 0x748151u); return;
}
__attribute__((noinline)) void fn_00748151(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00748151 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00748153 MOV ECX,ESI */
    {   /* 00748155 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x748158u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748155u; recomp_jump(c, 0x748158u); return;
}
__attribute__((noinline)) void fn_00748158(X86 *RECOMP_CTX c) {
    {   /* 00748158 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74815au; recomp_jump(c, 0x74818du); return; }  /* 0074815a JE 0x74818d */
    c->eip = 0x74815au; recomp_jump(c, 0x74815cu); return;
}
__attribute__((noinline)) void fn_0074815c(X86 *RECOMP_CTX c) {
    {   /* 0074815c TEST byte ptr [ESI + 0x2c],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x2cu)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748160u; recomp_jump(c, 0x74818du); return; }  /* 00748160 JE 0x74818d */
    c->eip = 0x748160u; recomp_jump(c, 0x748162u); return;
}
__attribute__((noinline)) void fn_00748162(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 00748162 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 00748166 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 00748167 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0074816b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 0074816c LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 00748170 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 00748171 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 00748175 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 00748176 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0074817a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0074817b LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0074817f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748180 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00748182 MOV ECX,ESI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 00748184 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 00748188 CALL 0x745910 */
        c->r[4] -= 4; wr32(c->r[4], 0x74818du);
        recomp_call(c, 0x745910u);
    }
    c->eip = 0x748188u; recomp_jump(c, 0x74818du); return;
}
__attribute__((noinline)) void fn_0074818d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0074818d MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00748191 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 00748195 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00748199 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0074819b MOV dword ptr [EAX + 0x4],EDX */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 0074819e MOV byte ptr [EAX + 0x8],BL */
    {   /* 007481a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x7481a1u; recomp_jump(c, 0x7481a2u); return;
}
__attribute__((noinline)) void fn_007481a2(X86 *RECOMP_CTX c) {
    {   /* 007481a2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007481a3 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007481a6 RET 0x4 */
}
__attribute__((noinline)) void fn_007481b0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x3cu))) & 0xffu);  /* 007481b0 MOV AL,byte ptr [ECX + 0x3c] */
    {   /* 007481b3 SUB ESP,0x18 */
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
    {   /* 007481b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007481b7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007481b9 CMP AL,BL */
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
    if (c->eflags_zf) { c->eip = 0x7481bbu; recomp_jump(c, 0x748222u); return; }  /* 007481bb JE 0x748222 */
    c->eip = 0x7481bbu; recomp_jump(c, 0x7481bdu); return;
}
__attribute__((noinline)) void fn_007481bd(X86 *RECOMP_CTX c) {
    {   /* 007481bd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x34u));  /* 007481be MOV ESI,dword ptr [ECX + 0x34] */
    {   /* 007481c1 CMP ESI,EBX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 007481c3 MOV dword ptr [ESP + 0xc],EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 007481c7 MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[3]));  /* 007481cb MOV dword ptr [ESP + 0x8],EBX */
    if (c->eflags_zf) { c->eip = 0x7481cfu; recomp_jump(c, 0x74820du); return; }  /* 007481cf JE 0x74820d */
    c->eip = 0x7481cfu; recomp_jump(c, 0x7481d1u); return;
}
__attribute__((noinline)) void fn_007481d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007481d1 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 007481d3 MOV ECX,ESI */
    {   /* 007481d5 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7481d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7481d5u; recomp_jump(c, 0x7481d8u); return;
}
__attribute__((noinline)) void fn_007481d8(X86 *RECOMP_CTX c) {
    {   /* 007481d8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7481dau; recomp_jump(c, 0x74820du); return; }  /* 007481da JE 0x74820d */
    c->eip = 0x7481dau; recomp_jump(c, 0x7481dcu); return;
}
__attribute__((noinline)) void fn_007481dc(X86 *RECOMP_CTX c) {
    {   /* 007481dc TEST byte ptr [ESI + 0x2c],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x2cu)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7481e0u; recomp_jump(c, 0x74820du); return; }  /* 007481e0 JE 0x74820d */
    c->eip = 0x7481e0u; recomp_jump(c, 0x7481e2u); return;
}
__attribute__((noinline)) void fn_007481e2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 007481e2 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 007481e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 007481e7 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 007481eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 007481ec LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 007481f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 007481f1 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007481f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 007481f6 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 007481fa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 007481fb LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 007481ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748200 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00748202 MOV ECX,ESI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 00748204 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 00748208 CALL 0x745910 */
        c->r[4] -= 4; wr32(c->r[4], 0x74820du);
        recomp_call(c, 0x745910u);
    }
    c->eip = 0x748208u; recomp_jump(c, 0x74820du); return;
}
__attribute__((noinline)) void fn_0074820d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0074820d MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00748211 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 00748215 MOV EDX,dword ptr [ESP + 0xc] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00748219 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0074821b MOV dword ptr [EAX + 0x4],EDX */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 0074821e MOV byte ptr [EAX + 0x8],BL */
    {   /* 00748221 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x748221u; recomp_jump(c, 0x748222u); return;
}
__attribute__((noinline)) void fn_00748222(X86 *RECOMP_CTX c) {
    {   /* 00748222 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00748223 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00748226 RET 0x4 */
}
__attribute__((noinline)) void fn_00748230(X86 *RECOMP_CTX c) {
    {   /* 00748230 SUB ESP,0x18 */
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
    {   /* 00748233 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748234 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00748235 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x3cu))) & 0xffu);  /* 00748237 MOV AL,byte ptr [EDI + 0x3c] */
    {   /* 0074823a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074823c CMP AL,BL */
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
    if (c->eflags_zf) { c->eip = 0x74823eu; recomp_jump(c, 0x7482cau); return; }  /* 0074823e JE 0x7482ca */
    c->eip = 0x74823eu; recomp_jump(c, 0x748244u); return;
}
__attribute__((noinline)) void fn_00748244(X86 *RECOMP_CTX c) {
    {   /* 00748244 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0x34u));  /* 00748245 MOV ESI,dword ptr [EDI + 0x34] */
    {   /* 00748248 CMP ESI,EBX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 0074824a MOV dword ptr [ESP + 0xc],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0074824e MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00748252 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x748256u; recomp_jump(c, 0x7482b5u); return; }  /* 00748256 JE 0x7482b5 */
    c->eip = 0x748256u; recomp_jump(c, 0x748258u); return;
}
__attribute__((noinline)) void fn_00748258(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00748258 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0074825a MOV ECX,ESI */
    {   /* 0074825c CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x74825fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x74825cu; recomp_jump(c, 0x74825fu); return;
}
__attribute__((noinline)) void fn_0074825f(X86 *RECOMP_CTX c) {
    {   /* 0074825f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748261u; recomp_jump(c, 0x7482b5u); return; }  /* 00748261 JE 0x7482b5 */
    c->eip = 0x748261u; recomp_jump(c, 0x748263u); return;
}
__attribute__((noinline)) void fn_00748263(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xcu);  /* 00748263 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 00748267 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 00748268 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0074826c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0074826d LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00748271 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00748272 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00748276 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00748277 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0074827a AND ECX,0x1 */
        uint32_t r_ = (c->r[1] & 0x1u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 0074827d LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 00748281 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = shl32_f(c, c->r[1], 0x1u);  /* 00748282 SHL ECX,0x1 */
    c->r[0] = (c->r[4] + 0x24u);  /* 00748284 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00748288 OR ECX,0x1 */
        uint32_t r_ = (c->r[1] | 0x1u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074828b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074828c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0074828d MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 0074828f MOV dword ptr [ESP + 0x30],EBX */
    {   /* 00748293 CALL 0x745910 */
        c->r[4] -= 4; wr32(c->r[4], 0x748298u);
        recomp_call(c, 0x745910u);
    }
    c->eip = 0x748293u; recomp_jump(c, 0x748298u); return;
}
__attribute__((noinline)) void fn_00748298(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00748298 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0074829c MOV EDI,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007482a0 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 007482a4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 007482a5 MOV dword ptr [EAX],EDI */
    {   /* 007482a7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 007482a8 MOV byte ptr [EAX + 0x8],BL */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 007482ab MOV dword ptr [EAX + 0x4],ECX */
    {   /* 007482ae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007482af ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007482b2 RET 0x4 */
}
__attribute__((noinline)) void fn_007482b5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x20u));  /* 007482b5 MOV EDI,dword ptr [EDI + 0x20] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 007482b8 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = 0xcu;  /* 007482bc MOV ECX,0xc */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 007482c1 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 007482c3 MOV dword ptr [EAX + 0x4],ECX */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 007482c6 MOV byte ptr [EAX + 0x8],BL */
    {   /* 007482c9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x7482c9u; recomp_jump(c, 0x7482cau); return;
}
__attribute__((noinline)) void fn_007482ca(X86 *RECOMP_CTX c) {
    {   /* 007482ca POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007482cb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007482cc ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007482cf RET 0x4 */
}
__attribute__((noinline)) void fn_007482e0(X86 *RECOMP_CTX c) {
    {   /* 007482e0 SUB ESP,0x1c */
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
    {   /* 007482e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007482e4 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x3cu))) & 0xffu);  /* 007482e6 MOV AL,byte ptr [EDI + 0x3c] */
    {   /* 007482e9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7482ebu; recomp_jump(c, 0x748390u); return; }  /* 007482eb JE 0x748390 */
    c->eip = 0x7482ebu; recomp_jump(c, 0x7482f1u); return;
}
__attribute__((noinline)) void fn_007482f1(X86 *RECOMP_CTX c) {
    {   /* 007482f1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007482f2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007482f3 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007482f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0x34u));  /* 007482f6 MOV ESI,dword ptr [EDI + 0x34] */
    {   /* 007482f9 CMP ESI,EBP */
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
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 007482fb MOV byte ptr [ESP + 0x13],0x0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 00748300 MOV dword ptr [ESP + 0x18],EBP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 00748304 MOV dword ptr [ESP + 0x20],EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 00748308 MOV dword ptr [ESP + 0x14],EBP */
    if (c->eflags_zf) { c->eip = 0x74830cu; recomp_jump(c, 0x748366u); return; }  /* 0074830c JE 0x748366 */
    c->eip = 0x74830cu; recomp_jump(c, 0x74830eu); return;
}
__attribute__((noinline)) void fn_0074830e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0074830e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00748310 MOV ECX,ESI */
    {   /* 00748312 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x748315u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748312u; recomp_jump(c, 0x748315u); return;
}
__attribute__((noinline)) void fn_00748315(X86 *RECOMP_CTX c) {
    {   /* 00748315 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748317u; recomp_jump(c, 0x748366u); return; }  /* 00748317 JE 0x748366 */
    c->eip = 0x748317u; recomp_jump(c, 0x748319u); return;
}
__attribute__((noinline)) void fn_00748319(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x2cu));  /* 00748319 MOV EBX,dword ptr [ESI + 0x2c] */
    {   /* 0074831c TEST BL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74831fu; recomp_jump(c, 0x74838du); return; }  /* 0074831f JE 0x74838d */
    c->eip = 0x74831fu; recomp_jump(c, 0x748321u); return;
}
__attribute__((noinline)) void fn_00748321(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 00748321 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00748325 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 00748326 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0074832a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 0074832b LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 0074832f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 00748330 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 00748334 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00748335 MOV ECX,EBX */
    {   /* 00748337 AND CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074833a NEG CL */
        uint32_t b_ = (uint8_t)c->r[1], a_ = 0u;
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
    c->r[2] = (c->r[4] + 0x38u);  /* 0074833c LEA EDX,dword ptr [ESP + 0x38] */
    {   /* 00748340 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 00748341 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 00748345 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[5]));  /* 00748346 MOV dword ptr [ESP + 0x34],EBP */
    {   /* 0074834a SBB ECX,ECX */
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
    {   /* 0074834c AND ECX,0x2 */
        uint32_t r_ = (c->r[1] & 0x2u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074834f ADD ECX,0x2 */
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
    {   /* 00748352 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00748353 MOV ECX,ESI */
    {   /* 00748355 CALL 0x745910 */
        c->r[4] -= 4; wr32(c->r[4], 0x74835au);
        recomp_call(c, 0x745910u);
    }
    c->eip = 0x748355u; recomp_jump(c, 0x74835au); return;
}
__attribute__((noinline)) void fn_0074835a(X86 *RECOMP_CTX c) {
    {   /* 0074835a TEST BL,0x20 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74835du; recomp_jump(c, 0x748375u); return; }  /* 0074835d JE 0x748375 */
    c->eip = 0x74835du; recomp_jump(c, 0x74835fu); return;
}
__attribute__((noinline)) void fn_0074835f(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0074835f MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x748364u; recomp_jump(c, 0x748375u); return;  /* 00748364 JMP 0x748375 */
}
__attribute__((noinline)) void fn_00748366(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x24u));  /* 00748366 MOV EDX,dword ptr [EDI + 0x24] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00748369 MOV dword ptr [ESP + 0x14],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x10u));  /* 0074836d MOV dword ptr [ESP + 0x18],0x10 */
    c->eip = 0x74836du; recomp_jump(c, 0x748375u); return;
}
__attribute__((noinline)) void fn_00748375(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00748375 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00748379 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0074837d MOV EDX,dword ptr [ESP + 0x18] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00748381 MOV dword ptr [EAX],ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 00748383 MOV CL,byte ptr [ESP + 0x13] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00748387 MOV dword ptr [EAX + 0x4],EDX */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[1]));  /* 0074838a MOV byte ptr [EAX + 0x8],CL */
    c->eip = 0x74838au; recomp_jump(c, 0x74838du); return;
}
__attribute__((noinline)) void fn_0074838d(X86 *RECOMP_CTX c) {
    {   /* 0074838d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0074838e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0074838f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x74838fu; recomp_jump(c, 0x748390u); return;
}
__attribute__((noinline)) void fn_00748390(X86 *RECOMP_CTX c) {
    {   /* 00748390 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00748391 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00748394 RET 0x4 */
}
__attribute__((noinline)) void fn_007483a0(X86 *RECOMP_CTX c) {
    {   /* 007483a0 SUB ESP,0x18 */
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
    {   /* 007483a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007483a4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007483a5 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x3cu))) & 0xffu);  /* 007483a7 MOV AL,byte ptr [EDI + 0x3c] */
    {   /* 007483aa XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007483ac CMP AL,BL */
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
    if (c->eflags_zf) { c->eip = 0x7483aeu; recomp_jump(c, 0x748448u); return; }  /* 007483ae JE 0x748448 */
    c->eip = 0x7483aeu; recomp_jump(c, 0x7483b4u); return;
}
__attribute__((noinline)) void fn_007483b4(X86 *RECOMP_CTX c) {
    {   /* 007483b4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0x34u));  /* 007483b5 MOV ESI,dword ptr [EDI + 0x34] */
    {   /* 007483b8 CMP ESI,EBX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 007483ba MOV dword ptr [ESP + 0xc],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 007483be MOV dword ptr [ESP + 0x18],EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 007483c2 MOV dword ptr [ESP + 0x10],EBX */
    if (c->eflags_zf) { c->eip = 0x7483c6u; recomp_jump(c, 0x748433u); return; }  /* 007483c6 JE 0x748433 */
    c->eip = 0x7483c6u; recomp_jump(c, 0x7483c8u); return;
}
__attribute__((noinline)) void fn_007483c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007483c8 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 007483ca MOV ECX,ESI */
    {   /* 007483cc CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7483cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7483ccu; recomp_jump(c, 0x7483cfu); return;
}
__attribute__((noinline)) void fn_007483cf(X86 *RECOMP_CTX c) {
    {   /* 007483cf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7483d1u; recomp_jump(c, 0x748433u); return; }  /* 007483d1 JE 0x748433 */
    c->eip = 0x7483d1u; recomp_jump(c, 0x7483d3u); return;
}
__attribute__((noinline)) void fn_007483d3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 007483d3 MOV EAX,dword ptr [ESI + 0x2c] */
    c->r[1] = (c->r[4] + 0xcu);  /* 007483d6 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 007483da PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 007483db LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007483df PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 007483e0 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 007483e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 007483e5 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 007483e9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x30u);  /* 007483ea LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 007483ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 007483ef MOV ECX,EAX */
    {   /* 007483f1 AND CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007483f4 NEG CL */
        uint32_t b_ = (uint8_t)c->r[1], a_ = 0u;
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
    c->r[2] = (c->r[4] + 0x24u);  /* 007483f6 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 007483fa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 007483fb MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 007483ff SBB ECX,ECX */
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
    {   /* 00748401 AND ECX,0x2 */
        uint32_t r_ = (c->r[1] & 0x2u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 00748404 SHR EAX,0x1 */
    {   /* 00748406 ADD ECX,0x2 */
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
    {   /* 00748409 AND EAX,0x1 */
        uint32_t r_ = (c->r[0] & 0x1u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074840c ADD ECX,EAX */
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
    {   /* 0074840e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0074840f MOV ECX,ESI */
    {   /* 00748411 CALL 0x745910 */
        c->r[4] -= 4; wr32(c->r[4], 0x748416u);
        recomp_call(c, 0x745910u);
    }
    c->eip = 0x748411u; recomp_jump(c, 0x748416u); return;
}
__attribute__((noinline)) void fn_00748416(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00748416 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0074841a MOV EDI,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074841e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00748422 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00748423 MOV dword ptr [EAX],EDI */
    {   /* 00748425 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 00748426 MOV byte ptr [EAX + 0x8],BL */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 00748429 MOV dword ptr [EAX + 0x4],ECX */
    {   /* 0074842c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0074842d ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00748430 RET 0x8 */
}
__attribute__((noinline)) void fn_00748433(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x28u));  /* 00748433 MOV EDI,dword ptr [EDI + 0x28] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00748436 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = 0x8u;  /* 0074843a MOV ECX,0x8 */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0074843f MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 00748441 MOV dword ptr [EAX + 0x4],ECX */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[3]));  /* 00748444 MOV byte ptr [EAX + 0x8],BL */
    {   /* 00748447 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x748447u; recomp_jump(c, 0x748448u); return;
}
__attribute__((noinline)) void fn_00748448(X86 *RECOMP_CTX c) {
    {   /* 00748448 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00748449 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0074844a ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0074844d RET 0x8 */
}
__attribute__((noinline)) void fn_00748450(X86 *RECOMP_CTX c) {
    {   /* 00748450 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748451 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00748452 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00748456 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00748457 MOV EBX,ECX */
    {   /* 00748459 CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x74845eu);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x748459u; recomp_jump(c, 0x74845eu); return;
}
__attribute__((noinline)) void fn_0074845e(X86 *RECOMP_CTX c) {
    {   /* 0074845e CMP dword ptr [ESI + 0xd8],0xa030007 */
        uint32_t ad_ = (c->r[6] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa030007u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x748468u; recomp_jump(c, 0x7484abu); return; }  /* 00748468 JB 0x7484ab */
    c->eip = 0x748468u; recomp_jump(c, 0x74846au); return;
}
__attribute__((noinline)) void fn_0074846a(X86 *RECOMP_CTX c) {
    {   /* 0074846a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0074846b MOV ECX,ESI */
    {   /* 0074846d CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x748472u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x74846du; recomp_jump(c, 0x748472u); return;
}
__attribute__((noinline)) void fn_00748472(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x34u));  /* 00748472 MOV ESI,dword ptr [EBX + 0x34] */
    c->r[7] = c->r[0];  /* 00748475 MOV EDI,EAX */
    {   /* 00748477 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x748479u; recomp_jump(c, 0x7484aau); return; }  /* 00748479 JE 0x7484aa */
    c->eip = 0x748479u; recomp_jump(c, 0x74847bu); return;
}
__attribute__((noinline)) void fn_0074847b(X86 *RECOMP_CTX c) {
    {   /* 0074847b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74847du; recomp_jump(c, 0x748499u); return; }  /* 0074847d JE 0x748499 */
    c->eip = 0x74847du; recomp_jump(c, 0x74847fu); return;
}
__attribute__((noinline)) void fn_0074847f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0074847f LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00748482 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748483 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x748489u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748483u; recomp_jump(c, 0x748489u); return;
}
__attribute__((noinline)) void fn_00748489(X86 *RECOMP_CTX c) {
    {   /* 00748489 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74848bu; recomp_jump(c, 0x748499u); return; }  /* 0074848b JNE 0x748499 */
    c->eip = 0x74848bu; recomp_jump(c, 0x74848du); return;
}
__attribute__((noinline)) void fn_0074848d(X86 *RECOMP_CTX c) {
    {   /* 0074848d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74848fu; recomp_jump(c, 0x748499u); return; }  /* 0074848f JE 0x748499 */
    c->eip = 0x74848fu; recomp_jump(c, 0x748491u); return;
}
__attribute__((noinline)) void fn_00748491(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00748491 MOV EDX,dword ptr [ESI] */
    {   /* 00748493 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00748495 MOV ECX,ESI */
    {   /* 00748497 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x748499u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748497u; recomp_jump(c, 0x748499u); return;
}
__attribute__((noinline)) void fn_00748499(X86 *RECOMP_CTX c) {
    {   /* 00748499 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x34u), (uint32_t)(c->r[7]));  /* 0074849b MOV dword ptr [EBX + 0x34],EDI */
    if (c->eflags_zf) { c->eip = 0x74849eu; recomp_jump(c, 0x7484aau); return; }  /* 0074849e JE 0x7484aa */
    c->eip = 0x74849eu; recomp_jump(c, 0x7484a0u); return;
}
__attribute__((noinline)) void fn_007484a0(X86 *RECOMP_CTX c) {
    {   /* 007484a0 ADD EDI,0x4 */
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
    {   /* 007484a3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007484a4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7484aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7484a4u; recomp_jump(c, 0x7484aau); return;
}
__attribute__((noinline)) void fn_007484aa(X86 *RECOMP_CTX c) {
    {   /* 007484aa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x7484aau; recomp_jump(c, 0x7484abu); return;
}
__attribute__((noinline)) void fn_007484ab(X86 *RECOMP_CTX c) {
    {   /* 007484ab POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007484ac POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007484ad RET 0x4 */
}
__attribute__((noinline)) void fn_007484b0(X86 *RECOMP_CTX c) {
    {   /* 007484b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007484b1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007484b2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007484b6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007484b7 MOV ESI,ECX */
    {   /* 007484b9 CALL 0x6f1120 */
        c->r[4] -= 4; wr32(c->r[4], 0x7484beu);
        recomp_call(c, 0x6f1120u);
    }
    c->eip = 0x7484b9u; recomp_jump(c, 0x7484beu); return;
}
__attribute__((noinline)) void fn_007484be(X86 *RECOMP_CTX c) {
    {   /* 007484be TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7484c0u; recomp_jump(c, 0x7484d3u); return; }  /* 007484c0 JE 0x7484d3 */
    c->eip = 0x7484c0u; recomp_jump(c, 0x7484c2u); return;
}
__attribute__((noinline)) void fn_007484c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 007484c2 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 007484c5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7484c7u; recomp_jump(c, 0x7484dau); return; }  /* 007484c7 JE 0x7484da */
    c->eip = 0x7484c7u; recomp_jump(c, 0x7484c9u); return;
}
__attribute__((noinline)) void fn_007484c9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 007484c9 MOV EAX,dword ptr [ECX] */
    {   /* 007484cb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007484cc CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x7484cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7484ccu; recomp_jump(c, 0x7484cfu); return;
}
__attribute__((noinline)) void fn_007484cf(X86 *RECOMP_CTX c) {
    {   /* 007484cf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7484d1u; recomp_jump(c, 0x7484dau); return; }  /* 007484d1 JNE 0x7484da */
    c->eip = 0x7484d1u; recomp_jump(c, 0x7484d3u); return;
}
__attribute__((noinline)) void fn_007484d3(X86 *RECOMP_CTX c) {
    {   /* 007484d3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007484d4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007484d6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007484d7 RET 0x4 */
}
__attribute__((noinline)) void fn_007484da(X86 *RECOMP_CTX c) {
    {   /* 007484da POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007484db MOV AL,0x1 */
    {   /* 007484dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007484de RET 0x4 */
}
__attribute__((noinline)) void fn_007484f0(X86 *RECOMP_CTX c) {
    {   /* 007484f0 SUB ESP,0x8 */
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
    {   /* 007484f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007484f4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 007484f5 MOV EBP,dword ptr [ESP + 0x14] */
    c->r[3] = c->r[1];  /* 007484f9 MOV EBX,ECX */
    {   /* 007484fb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 007484fc MOV dword ptr [ESP + 0xc],EBX */
    {   /* 00748500 CALL 0x6f1130 */
        c->r[4] -= 4; wr32(c->r[4], 0x748505u);
        recomp_call(c, 0x6f1130u);
    }
    c->eip = 0x748500u; recomp_jump(c, 0x748505u); return;
}
__attribute__((noinline)) void fn_00748505(X86 *RECOMP_CTX c) {
    {   /* 00748505 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748507u; recomp_jump(c, 0x748513u); return; }  /* 00748507 JE 0x748513 */
    c->eip = 0x748507u; recomp_jump(c, 0x748509u); return;
}
__attribute__((noinline)) void fn_00748509(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[3] + 0x8u))) & 0xffffu);  /* 00748509 MOV AX,word ptr [EBX + 0x8] */
    {   /* 0074850d CMP AX,word ptr [EBP + 0x8] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[5] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748511u; recomp_jump(c, 0x74851du); return; }  /* 00748511 JE 0x74851d */
    c->eip = 0x748511u; recomp_jump(c, 0x748513u); return;
}
__attribute__((noinline)) void fn_00748513(X86 *RECOMP_CTX c) {
    {   /* 00748513 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00748514 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00748516 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00748517 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074851a RET 0x4 */
}
__attribute__((noinline)) void fn_0074851d(X86 *RECOMP_CTX c) {
    {   /* 0074851d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x1cu));  /* 0074851e MOV ESI,dword ptr [EBX + 0x1c] */
    {   /* 00748521 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748523u; recomp_jump(c, 0x748530u); return; }  /* 00748523 JE 0x748530 */
    c->eip = 0x748523u; recomp_jump(c, 0x748525u); return;
}
__attribute__((noinline)) void fn_00748525(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 00748525 MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 00748528 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74852au; recomp_jump(c, 0x748537u); return; }  /* 0074852a JE 0x748537 */
    c->eip = 0x74852au; recomp_jump(c, 0x74852cu); return;
}
__attribute__((noinline)) void fn_0074852c(X86 *RECOMP_CTX c) {
    {   /* 0074852c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74852eu; recomp_jump(c, 0x748542u); return; }  /* 0074852e JNE 0x748542 */
    c->eip = 0x74852eu; recomp_jump(c, 0x748530u); return;
}
__attribute__((noinline)) void fn_00748530(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 00748530 MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 00748533 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748535u; recomp_jump(c, 0x748542u); return; }  /* 00748535 JE 0x748542 */
    c->eip = 0x748535u; recomp_jump(c, 0x748537u); return;
}
__attribute__((noinline)) void fn_00748537(X86 *RECOMP_CTX c) {
    {   /* 00748537 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00748538 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00748539 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074853b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0074853c ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074853f RET 0x4 */
}
__attribute__((noinline)) void fn_00748542(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[3] + 0x30u))) & 0xffu);  /* 00748542 MOV CL,byte ptr [EBX + 0x30] */
    {   /* 00748545 CMP CL,byte ptr [EBP + 0x30] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8((c->r[5] + 0x30u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748548u; recomp_jump(c, 0x748537u); return; }  /* 00748548 JNE 0x748537 */
    c->eip = 0x748548u; recomp_jump(c, 0x74854au); return;
}
__attribute__((noinline)) void fn_0074854a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[3] + 0x31u))) & 0xffu);  /* 0074854a MOV DL,byte ptr [EBX + 0x31] */
    {   /* 0074854d CMP DL,byte ptr [EBP + 0x31] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8((c->r[5] + 0x31u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748550u; recomp_jump(c, 0x748537u); return; }  /* 00748550 JNE 0x748537 */
    c->eip = 0x748550u; recomp_jump(c, 0x748552u); return;
}
__attribute__((noinline)) void fn_00748552(X86 *RECOMP_CTX c) {
    {   /* 00748552 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00748554 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x748555u; recomp_jump(c, 0x74858au); return; }  /* 00748555 JE 0x74858a */
    c->eip = 0x748555u; recomp_jump(c, 0x748557u); return;
}
__attribute__((noinline)) void fn_00748557(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[0]);  /* 00748557 MOVZX EBX,AX */
    {   /* 0074855a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074855c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x74855eu; recomp_jump(c, 0x748586u); return; }  /* 0074855e JBE 0x748586 */
    c->eip = 0x74855eu; recomp_jump(c, 0x748560u); return;
}
__attribute__((noinline)) void fn_00748560(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x1cu));  /* 00748560 MOV EAX,dword ptr [EBP + 0x1c] */
    {   /* 00748563 SUB EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00748565 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x748569u; recomp_jump(c, 0x748570u); return;  /* 00748569 JMP 0x748570 */
}
__attribute__((noinline)) void fn_0074856b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0074856b MOV EAX,dword ptr [ESP + 0x14] */
    ;  /* 0074856f NOP */
    c->eip = 0x74856fu; recomp_jump(c, 0x748570u); return;
}
__attribute__((noinline)) void fn_00748570(X86 *RECOMP_CTX c) {
    {   /* 00748570 ADD EAX,ESI */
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
    {   /* 00748572 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00748573 MOV ECX,ESI */
    {   /* 00748575 CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74857au);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x748575u; recomp_jump(c, 0x74857au); return;
}
__attribute__((noinline)) void fn_0074857a(X86 *RECOMP_CTX c) {
    {   /* 0074857a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74857cu; recomp_jump(c, 0x7485cbu); return; }  /* 0074857c JNE 0x7485cb */
    c->eip = 0x74857cu; recomp_jump(c, 0x74857eu); return;
}
__attribute__((noinline)) void fn_0074857e(X86 *RECOMP_CTX c) {
    {   /* 0074857e INC EDI */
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
    {   /* 0074857f ADD ESI,0xc */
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
    {   /* 00748582 CMP EDI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x748584u; recomp_jump(c, 0x74856bu); return; }  /* 00748584 JB 0x74856b */
    c->eip = 0x748584u; recomp_jump(c, 0x748586u); return;
}
__attribute__((noinline)) void fn_00748586(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 00748586 MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x748586u; recomp_jump(c, 0x74858au); return;
}
__attribute__((noinline)) void fn_0074858a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x20u));  /* 0074858a MOV ESI,dword ptr [EBX + 0x20] */
    {   /* 0074858d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74858fu; recomp_jump(c, 0x74859cu); return; }  /* 0074858f JE 0x74859c */
    c->eip = 0x74858fu; recomp_jump(c, 0x748591u); return;
}
__attribute__((noinline)) void fn_00748591(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x20u));  /* 00748591 MOV EAX,dword ptr [EBP + 0x20] */
    {   /* 00748594 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748596u; recomp_jump(c, 0x7485cbu); return; }  /* 00748596 JE 0x7485cb */
    c->eip = 0x748596u; recomp_jump(c, 0x748598u); return;
}
__attribute__((noinline)) void fn_00748598(X86 *RECOMP_CTX c) {
    {   /* 00748598 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74859au; recomp_jump(c, 0x7485a7u); return; }  /* 0074859a JNE 0x7485a7 */
    c->eip = 0x74859au; recomp_jump(c, 0x74859cu); return;
}
__attribute__((noinline)) void fn_0074859c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x20u));  /* 0074859c MOV EAX,dword ptr [EBP + 0x20] */
    {   /* 0074859f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7485a1u; recomp_jump(c, 0x7485cbu); return; }  /* 007485a1 JNE 0x7485cb */
    c->eip = 0x7485a1u; recomp_jump(c, 0x7485a3u); return;
}
__attribute__((noinline)) void fn_007485a3(X86 *RECOMP_CTX c) {
    {   /* 007485a3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7485a5u; recomp_jump(c, 0x74860fu); return; }  /* 007485a5 JE 0x74860f */
    c->eip = 0x7485a5u; recomp_jump(c, 0x7485a7u); return;
}
__attribute__((noinline)) void fn_007485a7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[3] + 0x2cu))) & 0xffffu);  /* 007485a7 MOV AX,word ptr [EBX + 0x2c] */
    {   /* 007485ab XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[5] + 0x2cu))) & 0xffffu);  /* 007485ad MOV CX,word ptr [EBP + 0x2c] */
    {   /* 007485b1 AND AX,0xf000 */
        uint32_t r_ = ((uint16_t)c->r[0] & 0xf000u) & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007485b5 AND ECX,0xf000 */
        uint32_t r_ = (c->r[1] & 0xf000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007485bb CMP AX,CX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7485beu; recomp_jump(c, 0x7485cbu); return; }  /* 007485be JNE 0x7485cb */
    c->eip = 0x7485beu; recomp_jump(c, 0x7485c0u); return;
}
__attribute__((noinline)) void fn_007485c0(X86 *RECOMP_CTX c) {
    {   /* 007485c0 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7485c3u; recomp_jump(c, 0x7485d7u); return; }  /* 007485c3 JNE 0x7485d7 */
    c->eip = 0x7485c3u; recomp_jump(c, 0x7485c5u); return;
}
__attribute__((noinline)) void fn_007485c5(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[3] + 0x8u)));  /* 007485c5 MOVZX EBX,word ptr [EBX + 0x8] */
    c->eip = 0x7485c9u; recomp_jump(c, 0x7485deu); return;  /* 007485c9 JMP 0x7485de */
}
__attribute__((noinline)) void fn_007485cb(X86 *RECOMP_CTX c) {
    {   /* 007485cb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007485cc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007485cd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007485ce XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007485d0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007485d1 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007485d4 RET 0x4 */
}
__attribute__((noinline)) void fn_007485d7(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x8u)));  /* 007485d7 MOVZX EAX,word ptr [EBX + 0x8] */
    c->r[3] = (c->r[0] + c->r[0] * 2u);  /* 007485db LEA EBX,dword ptr [EAX + EAX*0x2] */
    c->eip = 0x7485dbu; recomp_jump(c, 0x7485deu); return;
}
__attribute__((noinline)) void fn_007485de(X86 *RECOMP_CTX c) {
    {   /* 007485de XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007485e0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7485e2u; recomp_jump(c, 0x74860bu); return; }  /* 007485e2 JBE 0x74860b */
    c->eip = 0x7485e2u; recomp_jump(c, 0x7485e4u); return;
}
__attribute__((noinline)) void fn_007485e4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x20u));  /* 007485e4 MOV EBP,dword ptr [EBP + 0x20] */
    {   /* 007485e7 SUB EBP,ESI */
        uint32_t a_ = c->r[5], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = c->r[4];  /* 007485e9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x7485e9u; recomp_jump(c, 0x7485f0u); return;
}
__attribute__((noinline)) void fn_007485f0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + c->r[5]);  /* 007485f0 LEA EDX,dword ptr [ESI + EBP*0x1] */
    {   /* 007485f3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007485f4 MOV ECX,ESI */
    {   /* 007485f6 CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7485fbu);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x7485f6u; recomp_jump(c, 0x7485fbu); return;
}
__attribute__((noinline)) void fn_007485fb(X86 *RECOMP_CTX c) {
    {   /* 007485fb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7485fdu; recomp_jump(c, 0x7485cbu); return; }  /* 007485fd JNE 0x7485cb */
    c->eip = 0x7485fdu; recomp_jump(c, 0x7485ffu); return;
}
__attribute__((noinline)) void fn_007485ff(X86 *RECOMP_CTX c) {
    {   /* 007485ff INC EDI */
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
    {   /* 00748600 ADD ESI,0xc */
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
    {   /* 00748603 CMP EDI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x748605u; recomp_jump(c, 0x7485f0u); return; }  /* 00748605 JB 0x7485f0 */
    c->eip = 0x748605u; recomp_jump(c, 0x748607u); return;
}
__attribute__((noinline)) void fn_00748607(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 00748607 MOV EBP,dword ptr [ESP + 0x1c] */
    c->eip = 0x748607u; recomp_jump(c, 0x74860bu); return;
}
__attribute__((noinline)) void fn_0074860b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0074860b MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x74860bu; recomp_jump(c, 0x74860fu); return;
}
__attribute__((noinline)) void fn_0074860f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xcu);  /* 0074860f LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 00748612 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0xcu);  /* 00748613 LEA ECX,dword ptr [EBX + 0xc] */
    {   /* 00748616 CALL 0x749810 */
        c->r[4] -= 4; wr32(c->r[4], 0x74861bu);
        recomp_call(c, 0x749810u);
    }
    c->eip = 0x748616u; recomp_jump(c, 0x74861bu); return;
}
__attribute__((noinline)) void fn_0074861b(X86 *RECOMP_CTX c) {
    {   /* 0074861b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74861du; recomp_jump(c, 0x7485cbu); return; }  /* 0074861d JE 0x7485cb */
    c->eip = 0x74861du; recomp_jump(c, 0x74861fu); return;
}
__attribute__((noinline)) void fn_0074861f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x24u));  /* 0074861f MOV EDI,dword ptr [EBX + 0x24] */
    {   /* 00748622 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748624u; recomp_jump(c, 0x74862du); return; }  /* 00748624 JE 0x74862d */
    c->eip = 0x748624u; recomp_jump(c, 0x748626u); return;
}
__attribute__((noinline)) void fn_00748626(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 00748626 MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 00748629 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74862bu; recomp_jump(c, 0x7485cbu); return; }  /* 0074862b JE 0x7485cb */
    c->eip = 0x74862bu; recomp_jump(c, 0x74862du); return;
}
__attribute__((noinline)) void fn_0074862d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x28u));  /* 0074862d MOV EAX,dword ptr [EBX + 0x28] */
    {   /* 00748630 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748632u; recomp_jump(c, 0x74863bu); return; }  /* 00748632 JNE 0x74863b */
    c->eip = 0x748632u; recomp_jump(c, 0x748634u); return;
}
__attribute__((noinline)) void fn_00748634(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x28u));  /* 00748634 MOV EAX,dword ptr [EBP + 0x28] */
    {   /* 00748637 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748639u; recomp_jump(c, 0x7485cbu); return; }  /* 00748639 JNE 0x7485cb */
    c->eip = 0x748639u; recomp_jump(c, 0x74863bu); return;
}
__attribute__((noinline)) void fn_0074863b(X86 *RECOMP_CTX c) {
    {   /* 0074863b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74863du; recomp_jump(c, 0x74867eu); return; }  /* 0074863d JE 0x74867e */
    c->eip = 0x74863du; recomp_jump(c, 0x74863fu); return;
}
__attribute__((noinline)) void fn_0074863f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0074863f MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = (uint32_t)(rd16((c->r[1] + 0x8u)));  /* 00748643 MOVZX ESI,word ptr [ECX + 0x8] */
    {   /* 00748647 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00748649 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x74864bu; recomp_jump(c, 0x74867au); return; }  /* 0074864b JBE 0x74867a */
    c->eip = 0x74864bu; recomp_jump(c, 0x74864du); return;
}
__attribute__((noinline)) void fn_0074864d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 0074864d MOV EAX,dword ptr [EBP + 0x24] */
    {   /* 00748650 SUB EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00748652 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x748656u; recomp_jump(c, 0x748660u); return;  /* 00748656 JMP 0x748660 */
}
__attribute__((noinline)) void fn_00748658(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00748658 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[4] = c->r[4];  /* 0074865c LEA ESP,dword ptr [ESP] */
    c->eip = 0x74865cu; recomp_jump(c, 0x748660u); return;
}
__attribute__((noinline)) void fn_00748660(X86 *RECOMP_CTX c) {
    {   /* 00748660 ADD EAX,EDI */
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
    {   /* 00748662 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00748663 MOV ECX,EDI */
    {   /* 00748665 CALL 0x61b720 */
        c->r[4] -= 4; wr32(c->r[4], 0x74866au);
        recomp_call(c, 0x61b720u);
    }
    c->eip = 0x748665u; recomp_jump(c, 0x74866au); return;
}
__attribute__((noinline)) void fn_0074866a(X86 *RECOMP_CTX c) {
    {   /* 0074866a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74866cu; recomp_jump(c, 0x7485cbu); return; }  /* 0074866c JNE 0x7485cb */
    c->eip = 0x74866cu; recomp_jump(c, 0x748672u); return;
}
__attribute__((noinline)) void fn_00748672(X86 *RECOMP_CTX c) {
    {   /* 00748672 INC EBX */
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
    {   /* 00748673 ADD EDI,0x10 */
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
    {   /* 00748676 CMP EBX,ESI */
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
    if (c->eflags_cf) { c->eip = 0x748678u; recomp_jump(c, 0x748658u); return; }  /* 00748678 JB 0x748658 */
    c->eip = 0x748678u; recomp_jump(c, 0x74867au); return;
}
__attribute__((noinline)) void fn_0074867a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0074867a MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x74867au; recomp_jump(c, 0x74867eu); return;
}
__attribute__((noinline)) void fn_0074867e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x28u));  /* 0074867e MOV ESI,dword ptr [EBX + 0x28] */
    {   /* 00748681 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748683u; recomp_jump(c, 0x748694u); return; }  /* 00748683 JE 0x748694 */
    c->eip = 0x748683u; recomp_jump(c, 0x748685u); return;
}
__attribute__((noinline)) void fn_00748685(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x28u));  /* 00748685 MOV EAX,dword ptr [EBP + 0x28] */
    {   /* 00748688 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74868au; recomp_jump(c, 0x7485cbu); return; }  /* 0074868a JE 0x7485cb */
    c->eip = 0x74868au; recomp_jump(c, 0x748690u); return;
}
__attribute__((noinline)) void fn_00748690(X86 *RECOMP_CTX c) {
    {   /* 00748690 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748692u; recomp_jump(c, 0x7486a3u); return; }  /* 00748692 JNE 0x7486a3 */
    c->eip = 0x748692u; recomp_jump(c, 0x748694u); return;
}
__attribute__((noinline)) void fn_00748694(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x28u));  /* 00748694 MOV EAX,dword ptr [EBP + 0x28] */
    {   /* 00748697 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748699u; recomp_jump(c, 0x7485cbu); return; }  /* 00748699 JNE 0x7485cb */
    c->eip = 0x748699u; recomp_jump(c, 0x74869fu); return;
}
__attribute__((noinline)) void fn_0074869f(X86 *RECOMP_CTX c) {
    {   /* 0074869f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7486a1u; recomp_jump(c, 0x7486f4u); return; }  /* 007486a1 JE 0x7486f4 */
    c->eip = 0x7486a1u; recomp_jump(c, 0x7486a3u); return;
}
__attribute__((noinline)) void fn_007486a3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[3] + 0x2cu))) & 0xffffu);  /* 007486a3 MOV AX,word ptr [EBX + 0x2c] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[5] + 0x2cu))) & 0xffu);  /* 007486a7 MOV DL,byte ptr [EBP + 0x2c] */
    {   /* 007486aa XOR DL,AL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007486ac TEST DL,0x3f */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x3fu) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7486afu; recomp_jump(c, 0x7485cbu); return; }  /* 007486af JNE 0x7485cb */
    c->eip = 0x7486afu; recomp_jump(c, 0x7486b5u); return;
}
__attribute__((noinline)) void fn_007486b5(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[3] + 0x8u)));  /* 007486b5 MOVZX ECX,word ptr [EBX + 0x8] */
    {   /* 007486b9 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 007486bc IMUL EAX,ECX */
    c->r[3] = c->r[0];  /* 007486bf MOV EBX,EAX */
    {   /* 007486c1 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007486c3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7486c5u; recomp_jump(c, 0x7486f0u); return; }  /* 007486c5 JBE 0x7486f0 */
    c->eip = 0x7486c5u; recomp_jump(c, 0x7486c7u); return;
}
__attribute__((noinline)) void fn_007486c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x28u));  /* 007486c7 MOV EAX,dword ptr [EBP + 0x28] */
    {   /* 007486ca SUB EAX,ESI */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007486cc MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x7486d0u; recomp_jump(c, 0x7486d6u); return;  /* 007486d0 JMP 0x7486d6 */
}
__attribute__((noinline)) void fn_007486d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007486d2 MOV EAX,dword ptr [ESP + 0x1c] */
    c->eip = 0x7486d2u; recomp_jump(c, 0x7486d6u); return;
}
__attribute__((noinline)) void fn_007486d6(X86 *RECOMP_CTX c) {
    {   /* 007486d6 ADD EAX,ESI */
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
    {   /* 007486d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007486d9 MOV ECX,ESI */
    {   /* 007486db CALL 0x4b10c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7486e0u);
        recomp_call(c, 0x4b10c0u);
    }
    c->eip = 0x7486dbu; recomp_jump(c, 0x7486e0u); return;
}
__attribute__((noinline)) void fn_007486e0(X86 *RECOMP_CTX c) {
    {   /* 007486e0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7486e2u; recomp_jump(c, 0x7485cbu); return; }  /* 007486e2 JNE 0x7485cb */
    c->eip = 0x7486e2u; recomp_jump(c, 0x7486e8u); return;
}
__attribute__((noinline)) void fn_007486e8(X86 *RECOMP_CTX c) {
    {   /* 007486e8 INC EDI */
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
    {   /* 007486e9 ADD ESI,0x8 */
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
    {   /* 007486ec CMP EDI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x7486eeu; recomp_jump(c, 0x7486d2u); return; }  /* 007486ee JB 0x7486d2 */
    c->eip = 0x7486eeu; recomp_jump(c, 0x7486f0u); return;
}
__attribute__((noinline)) void fn_007486f0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 007486f0 MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x7486f0u; recomp_jump(c, 0x7486f4u); return;
}
__attribute__((noinline)) void fn_007486f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x34u));  /* 007486f4 MOV ECX,dword ptr [EBX + 0x34] */
    {   /* 007486f7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7486f9u; recomp_jump(c, 0x74870au); return; }  /* 007486f9 JE 0x74870a */
    c->eip = 0x7486f9u; recomp_jump(c, 0x7486fbu); return;
}
__attribute__((noinline)) void fn_007486fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x34u));  /* 007486fb MOV EAX,dword ptr [EBP + 0x34] */
    {   /* 007486fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748700u; recomp_jump(c, 0x7485cbu); return; }  /* 00748700 JE 0x7485cb */
    c->eip = 0x748700u; recomp_jump(c, 0x748706u); return;
}
__attribute__((noinline)) void fn_00748706(X86 *RECOMP_CTX c) {
    {   /* 00748706 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748708u; recomp_jump(c, 0x748719u); return; }  /* 00748708 JNE 0x748719 */
    c->eip = 0x748708u; recomp_jump(c, 0x74870au); return;
}
__attribute__((noinline)) void fn_0074870a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x34u));  /* 0074870a MOV EAX,dword ptr [EBP + 0x34] */
    {   /* 0074870d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74870fu; recomp_jump(c, 0x7485cbu); return; }  /* 0074870f JNE 0x7485cb */
    c->eip = 0x74870fu; recomp_jump(c, 0x748715u); return;
}
__attribute__((noinline)) void fn_00748715(X86 *RECOMP_CTX c) {
    {   /* 00748715 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748717u; recomp_jump(c, 0x74872eu); return; }  /* 00748717 JE 0x74872e */
    c->eip = 0x748717u; recomp_jump(c, 0x748719u); return;
}
__attribute__((noinline)) void fn_00748719(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x34u));  /* 00748719 MOV EAX,dword ptr [EBP + 0x34] */
    {   /* 0074871c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74871eu; recomp_jump(c, 0x74872eu); return; }  /* 0074871e JE 0x74872e */
    c->eip = 0x74871eu; recomp_jump(c, 0x748720u); return;
}
__attribute__((noinline)) void fn_00748720(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00748720 MOV EDX,dword ptr [ECX] */
    {   /* 00748722 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748723 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x748726u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748723u; recomp_jump(c, 0x748726u); return;
}
__attribute__((noinline)) void fn_00748726(X86 *RECOMP_CTX c) {
    {   /* 00748726 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748728u; recomp_jump(c, 0x7485cbu); return; }  /* 00748728 JE 0x7485cb */
    c->eip = 0x748728u; recomp_jump(c, 0x74872eu); return;
}
__attribute__((noinline)) void fn_0074872e(X86 *RECOMP_CTX c) {
    {   /* 0074872e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0074872f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00748730 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00748731 MOV AL,0x1 */
    {   /* 00748733 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00748734 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00748737 RET 0x4 */
}
__attribute__((noinline)) void fn_00748740(X86 *RECOMP_CTX c) {
    {   /* 00748740 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748742 PUSH 0x989e03 */
        uint32_t v_ = 0x989e03u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00748747 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0074874d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0074874e MOV dword ptr FS:[0x0],ESP */
    {   /* 00748755 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748756 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748757 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00748758 MOV ESI,ECX */
    {   /* 0074875a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0074875b MOV dword ptr [ESP + 0xc],ESI */
    wr32(c->r[6], (uint32_t)(0xa3fd48u));  /* 0074875f MOV dword ptr [ESI],0xa3fd48 */
    {   /* 00748765 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x1u));  /* 00748766 MOV dword ptr [ESP + 0x1c],0x1 */
    {   /* 0074876e CALL 0x6f2f30 */
        c->r[4] -= 4; wr32(c->r[4], 0x748773u);
        recomp_call(c, 0x6f2f30u);
    }
    c->eip = 0x74876eu; recomp_jump(c, 0x748773u); return;
}
__attribute__((noinline)) void fn_00748773(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x34u));  /* 00748773 MOV EDI,dword ptr [ESI + 0x34] */
    c->r[5] = rd32(0x9eb07cu);  /* 00748776 MOV EBP,dword ptr [0x9eb07c] */
    {   /* 0074877c ADD ESP,0x4 */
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
    {   /* 0074877f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748781u; recomp_jump(c, 0x7487a0u); return; }  /* 00748781 JE 0x7487a0 */
    c->eip = 0x748781u; recomp_jump(c, 0x748783u); return;
}
__attribute__((noinline)) void fn_00748783(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00748783 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00748786 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748787 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x748789u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748787u; recomp_jump(c, 0x748789u); return;
}
__attribute__((noinline)) void fn_00748789(X86 *RECOMP_CTX c) {
    {   /* 00748789 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74878bu; recomp_jump(c, 0x748799u); return; }  /* 0074878b JNE 0x748799 */
    c->eip = 0x74878bu; recomp_jump(c, 0x74878du); return;
}
__attribute__((noinline)) void fn_0074878d(X86 *RECOMP_CTX c) {
    {   /* 0074878d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74878fu; recomp_jump(c, 0x748799u); return; }  /* 0074878f JE 0x748799 */
    c->eip = 0x74878fu; recomp_jump(c, 0x748791u); return;
}
__attribute__((noinline)) void fn_00748791(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00748791 MOV EDX,dword ptr [EDI] */
    {   /* 00748793 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00748795 MOV ECX,EDI */
    {   /* 00748797 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x748799u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748797u; recomp_jump(c, 0x748799u); return;
}
__attribute__((noinline)) void fn_00748799(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x34u), (uint32_t)(0x0u));  /* 00748799 MOV dword ptr [ESI + 0x34],0x0 */
    c->eip = 0x748799u; recomp_jump(c, 0x7487a0u); return;
}
__attribute__((noinline)) void fn_007487a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49500u);  /* 007487a0 MOV EAX,dword ptr [0xb49500] */
    {   /* 007487a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7487a7u; recomp_jump(c, 0x74885eu); return; }  /* 007487a7 JE 0x74885e */
    c->eip = 0x7487a7u; recomp_jump(c, 0x7487adu); return;
}
__attribute__((noinline)) void fn_007487ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 007487ad MOV ECX,dword ptr [ESI + 0x1c] */
    {   /* 007487b0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7487b2u; recomp_jump(c, 0x7487dau); return; }  /* 007487b2 JE 0x7487da */
    c->eip = 0x7487b2u; recomp_jump(c, 0x7487b4u); return;
}
__attribute__((noinline)) void fn_007487b4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 007487b4 MOV EDX,dword ptr [EAX + 0xc] */
    c->r[7] = c->r[0];  /* 007487b7 MOV EDI,EAX */
    {   /* 007487b9 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 007487bc DEC EDX */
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
    c->r[1] = c->r[2];  /* 007487bd MOV ECX,EDX */
    {   /* 007487bf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 007487c1 MOV dword ptr [EAX],EDX */
    if (!c->eflags_zf) { c->eip = 0x7487c3u; recomp_jump(c, 0x7487d5u); return; }  /* 007487c3 JNE 0x7487d5 */
    c->eip = 0x7487c3u; recomp_jump(c, 0x7487c5u); return;
}
__attribute__((noinline)) void fn_007487c5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 007487c5 MOV ECX,EDI */
    {   /* 007487c7 CALL 0x69c630 */
        c->r[4] -= 4; wr32(c->r[4], 0x7487ccu);
        recomp_call(c, 0x69c630u);
    }
    c->eip = 0x7487c7u; recomp_jump(c, 0x7487ccu); return;
}
__attribute__((noinline)) void fn_007487cc(X86 *RECOMP_CTX c) {
    {   /* 007487cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007487cd CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7487d2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7487cdu; recomp_jump(c, 0x7487d2u); return;
}
__attribute__((noinline)) void fn_007487d2(X86 *RECOMP_CTX c) {
    {   /* 007487d2 ADD ESP,0x4 */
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
    c->eip = 0x7487d2u; recomp_jump(c, 0x7487d5u); return;
}
__attribute__((noinline)) void fn_007487d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49500u);  /* 007487d5 MOV EAX,dword ptr [0xb49500] */
    c->eip = 0x7487d5u; recomp_jump(c, 0x7487dau); return;
}
__attribute__((noinline)) void fn_007487da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 007487da MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 007487dd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7487dfu; recomp_jump(c, 0x748807u); return; }  /* 007487df JE 0x748807 */
    c->eip = 0x7487dfu; recomp_jump(c, 0x7487e1u); return;
}
__attribute__((noinline)) void fn_007487e1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 007487e1 MOV EDX,dword ptr [EAX + 0xc] */
    c->r[7] = c->r[0];  /* 007487e4 MOV EDI,EAX */
    {   /* 007487e6 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 007487e9 DEC EDX */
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
    c->r[1] = c->r[2];  /* 007487ea MOV ECX,EDX */
    {   /* 007487ec TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 007487ee MOV dword ptr [EAX],EDX */
    if (!c->eflags_zf) { c->eip = 0x7487f0u; recomp_jump(c, 0x748802u); return; }  /* 007487f0 JNE 0x748802 */
    c->eip = 0x7487f0u; recomp_jump(c, 0x7487f2u); return;
}
__attribute__((noinline)) void fn_007487f2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 007487f2 MOV ECX,EDI */
    {   /* 007487f4 CALL 0x69c630 */
        c->r[4] -= 4; wr32(c->r[4], 0x7487f9u);
        recomp_call(c, 0x69c630u);
    }
    c->eip = 0x7487f4u; recomp_jump(c, 0x7487f9u); return;
}
__attribute__((noinline)) void fn_007487f9(X86 *RECOMP_CTX c) {
    {   /* 007487f9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007487fa CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7487ffu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7487fau; recomp_jump(c, 0x7487ffu); return;
}
__attribute__((noinline)) void fn_007487ff(X86 *RECOMP_CTX c) {
    {   /* 007487ff ADD ESP,0x4 */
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
    c->eip = 0x7487ffu; recomp_jump(c, 0x748802u); return;
}
__attribute__((noinline)) void fn_00748802(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49500u);  /* 00748802 MOV EAX,dword ptr [0xb49500] */
    c->eip = 0x748802u; recomp_jump(c, 0x748807u); return;
}
__attribute__((noinline)) void fn_00748807(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 00748807 MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 0074880a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74880cu; recomp_jump(c, 0x748834u); return; }  /* 0074880c JE 0x748834 */
    c->eip = 0x74880cu; recomp_jump(c, 0x74880eu); return;
}
__attribute__((noinline)) void fn_0074880e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0074880e MOV EDX,dword ptr [EAX + 0xc] */
    c->r[7] = c->r[0];  /* 00748811 MOV EDI,EAX */
    {   /* 00748813 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 00748816 DEC EDX */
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
    c->r[1] = c->r[2];  /* 00748817 MOV ECX,EDX */
    {   /* 00748819 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0074881b MOV dword ptr [EAX],EDX */
    if (!c->eflags_zf) { c->eip = 0x74881du; recomp_jump(c, 0x74882fu); return; }  /* 0074881d JNE 0x74882f */
    c->eip = 0x74881du; recomp_jump(c, 0x74881fu); return;
}
__attribute__((noinline)) void fn_0074881f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0074881f MOV ECX,EDI */
    {   /* 00748821 CALL 0x69c630 */
        c->r[4] -= 4; wr32(c->r[4], 0x748826u);
        recomp_call(c, 0x69c630u);
    }
    c->eip = 0x748821u; recomp_jump(c, 0x748826u); return;
}
__attribute__((noinline)) void fn_00748826(X86 *RECOMP_CTX c) {
    {   /* 00748826 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748827 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74882cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x748827u; recomp_jump(c, 0x74882cu); return;
}
__attribute__((noinline)) void fn_0074882c(X86 *RECOMP_CTX c) {
    {   /* 0074882c ADD ESP,0x4 */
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
    c->eip = 0x74882cu; recomp_jump(c, 0x74882fu); return;
}
__attribute__((noinline)) void fn_0074882f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49500u);  /* 0074882f MOV EAX,dword ptr [0xb49500] */
    c->eip = 0x74882fu; recomp_jump(c, 0x748834u); return;
}
__attribute__((noinline)) void fn_00748834(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00748834 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 00748837 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748839u; recomp_jump(c, 0x748885u); return; }  /* 00748839 JE 0x748885 */
    c->eip = 0x748839u; recomp_jump(c, 0x74883bu); return;
}
__attribute__((noinline)) void fn_0074883b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0074883b MOV EDX,dword ptr [EAX + 0xc] */
    c->r[7] = c->r[0];  /* 0074883e MOV EDI,EAX */
    {   /* 00748840 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 00748843 DEC EDX */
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
    c->r[1] = c->r[2];  /* 00748844 MOV ECX,EDX */
    {   /* 00748846 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 00748848 MOV dword ptr [EAX],EDX */
    if (!c->eflags_zf) { c->eip = 0x74884au; recomp_jump(c, 0x748885u); return; }  /* 0074884a JNE 0x748885 */
    c->eip = 0x74884au; recomp_jump(c, 0x74884cu); return;
}
__attribute__((noinline)) void fn_0074884c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0074884c MOV ECX,EDI */
    {   /* 0074884e CALL 0x69c630 */
        c->r[4] -= 4; wr32(c->r[4], 0x748853u);
        recomp_call(c, 0x69c630u);
    }
    c->eip = 0x74884eu; recomp_jump(c, 0x748853u); return;
}
__attribute__((noinline)) void fn_00748853(X86 *RECOMP_CTX c) {
    {   /* 00748853 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748854 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748859u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x748854u; recomp_jump(c, 0x748859u); return;
}
__attribute__((noinline)) void fn_00748859(X86 *RECOMP_CTX c) {
    {   /* 00748859 ADD ESP,0x4 */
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
    c->eip = 0x74885cu; recomp_jump(c, 0x748885u); return;  /* 0074885c JMP 0x748885 */
}
__attribute__((noinline)) void fn_0074885e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0074885e MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 00748861 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748862 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748867u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x748862u; recomp_jump(c, 0x748867u); return;
}
__attribute__((noinline)) void fn_00748867(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 00748867 MOV EAX,dword ptr [ESI + 0x20] */
    {   /* 0074886a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074886b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748870u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x74886bu; recomp_jump(c, 0x748870u); return;
}
__attribute__((noinline)) void fn_00748870(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 00748870 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00748873 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748874 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748879u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x748874u; recomp_jump(c, 0x748879u); return;
}
__attribute__((noinline)) void fn_00748879(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 00748879 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 0074887c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074887d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748882u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x74887du; recomp_jump(c, 0x748882u); return;
}
__attribute__((noinline)) void fn_00748882(X86 *RECOMP_CTX c) {
    {   /* 00748882 ADD ESP,0x10 */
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
    c->eip = 0x748882u; recomp_jump(c, 0x748885u); return;
}
__attribute__((noinline)) void fn_00748885(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x34u));  /* 00748885 MOV EDI,dword ptr [ESI + 0x34] */
    {   /* 00748888 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 0074888a MOV byte ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x74888fu; recomp_jump(c, 0x7488a7u); return; }  /* 0074888f JE 0x7488a7 */
    c->eip = 0x74888fu; recomp_jump(c, 0x748891u); return;
}
__attribute__((noinline)) void fn_00748891(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00748891 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00748894 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748895 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x748897u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748895u; recomp_jump(c, 0x748897u); return;
}
__attribute__((noinline)) void fn_00748897(X86 *RECOMP_CTX c) {
    {   /* 00748897 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748899u; recomp_jump(c, 0x7488a7u); return; }  /* 00748899 JNE 0x7488a7 */
    c->eip = 0x748899u; recomp_jump(c, 0x74889bu); return;
}
__attribute__((noinline)) void fn_0074889b(X86 *RECOMP_CTX c) {
    {   /* 0074889b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74889du; recomp_jump(c, 0x7488a7u); return; }  /* 0074889d JE 0x7488a7 */
    c->eip = 0x74889du; recomp_jump(c, 0x74889fu); return;
}
__attribute__((noinline)) void fn_0074889f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0074889f MOV EDX,dword ptr [EDI] */
    {   /* 007488a1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007488a3 MOV ECX,EDI */
    {   /* 007488a5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7488a7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7488a5u; recomp_jump(c, 0x7488a7u); return;
}
__attribute__((noinline)) void fn_007488a7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007488a7 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 007488a9 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 007488b1 CALL 0x54f970 */
        c->r[4] -= 4; wr32(c->r[4], 0x7488b6u);
        recomp_call(c, 0x54f970u);
    }
    c->eip = 0x7488b1u; recomp_jump(c, 0x7488b6u); return;
}
__attribute__((noinline)) void fn_007488b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007488b6 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 007488ba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007488bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007488bc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007488bd MOV dword ptr FS:[0x0],ECX */
    {   /* 007488c4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007488c7 RET */
}
__attribute__((noinline)) void fn_007488d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007488d0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 007488d4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 007488d5 MOV EBP,ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007488d7 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 007488db CMP ECX,EAX */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x7488ddu; recomp_jump(c, 0x74899au); return; }  /* 007488dd JLE 0x74899a */
    c->eip = 0x7488ddu; recomp_jump(c, 0x7488e3u); return;
}
__attribute__((noinline)) void fn_007488e3(X86 *RECOMP_CTX c) {
    {   /* 007488e3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007488e4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 007488e5 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 007488e9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7488eau; recomp_jump(c, 0x7488f4u); return;  /* 007488ea JMP 0x7488f4 */
}
__attribute__((noinline)) void fn_007488ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 007488ec MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007488f0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->eip = 0x7488f0u; recomp_jump(c, 0x7488f4u); return;
}
__attribute__((noinline)) void fn_007488f4(X86 *RECOMP_CTX c) {
    {   /* 007488f4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007488f5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[0] + 0xffffffffu);  /* 007488f6 LEA EBX,dword ptr [EAX + -0x1] */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 007488f9 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 007488fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[1] + 0x1u);  /* 007488fe LEA EDI,dword ptr [ECX + 0x1] */
    {   /* 00748901 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00748902 MOV ECX,EBP */
    {   /* 00748904 CALL 0x747f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x748909u);
        recomp_call(c, 0x747f20u);
    }
    c->eip = 0x748904u; recomp_jump(c, 0x748909u); return;
}
__attribute__((noinline)) void fn_00748909(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00748909 MOV dword ptr [ESP + 0x14],EAX */
    c->r[1] = c->r[1];  /* 0074890d LEA ECX,dword ptr [ECX] */
    c->eip = 0x74890du; recomp_jump(c, 0x748910u); return;
}
__attribute__((noinline)) void fn_00748910(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00748910 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00748914 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 00748918 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] + c->r[7] * 2u + 0xfffffffeu))) & 0xffffu);  /* 0074891a MOV DX,word ptr [ESI + EDI*0x2 + -0x2] */
    {   /* 0074891f DEC EDI */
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
    {   /* 00748920 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00748921 MOV ECX,EBP */
    {   /* 00748923 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748924 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748925 CALL 0x747980 */
        c->r[4] -= 4; wr32(c->r[4], 0x74892au);
        recomp_call(c, 0x747980u);
    }
    c->eip = 0x748925u; recomp_jump(c, 0x74892au); return;
}
__attribute__((noinline)) void fn_0074892a(X86 *RECOMP_CTX c) {
    {   /* 0074892a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x74892cu; recomp_jump(c, 0x748910u); return; }  /* 0074892c JL 0x748910 */
    c->eip = 0x74892cu; recomp_jump(c, 0x74892eu); return;
}
__attribute__((noinline)) void fn_0074892e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0074892e MOV EDI,EDI */
    c->eip = 0x74892eu; recomp_jump(c, 0x748930u); return;
}
__attribute__((noinline)) void fn_00748930(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00748930 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 00748934 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 00748938 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + c->r[3] * 2u + 0x2u))) & 0xffffu);  /* 0074893a MOV AX,word ptr [ESI + EBX*0x2 + 0x2] */
    {   /* 0074893f INC EBX */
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
    {   /* 00748940 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748941 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00748942 MOV ECX,EBP */
    {   /* 00748944 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748945 CALL 0x747980 */
        c->r[4] -= 4; wr32(c->r[4], 0x74894au);
        recomp_call(c, 0x747980u);
    }
    c->eip = 0x748945u; recomp_jump(c, 0x74894au); return;
}
__attribute__((noinline)) void fn_0074894a(X86 *RECOMP_CTX c) {
    {   /* 0074894a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x74894cu; recomp_jump(c, 0x748930u); return; }  /* 0074894c JL 0x748930 */
    c->eip = 0x74894cu; recomp_jump(c, 0x74894eu); return;
}
__attribute__((noinline)) void fn_0074894e(X86 *RECOMP_CTX c) {
    {   /* 0074894e CMP EBX,EDI */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x748950u; recomp_jump(c, 0x748964u); return; }  /* 00748950 JGE 0x748964 */
    c->eip = 0x748950u; recomp_jump(c, 0x748952u); return;
}
__attribute__((noinline)) void fn_00748952(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + c->r[7] * 2u))) & 0xffffu);  /* 00748952 MOV CX,word ptr [ESI + EDI*0x2] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + c->r[3] * 2u))) & 0xffffu);  /* 00748956 MOV AX,word ptr [ESI + EBX*0x2] */
    wr16((c->r[6] + c->r[3] * 2u), (uint16_t)((uint16_t)c->r[1]));  /* 0074895a MOV word ptr [ESI + EBX*0x2],CX */
    wr16((c->r[6] + c->r[7] * 2u), (uint16_t)((uint16_t)c->r[0]));  /* 0074895e MOV word ptr [ESI + EDI*0x2],AX */
    c->eip = 0x748962u; recomp_jump(c, 0x748910u); return;  /* 00748962 JMP 0x748910 */
}
__attribute__((noinline)) void fn_00748964(X86 *RECOMP_CTX c) {
    {   /* 00748964 CMP EDI,dword ptr [ESP + 0x20] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x748968u; recomp_jump(c, 0x748971u); return; }  /* 00748968 JNE 0x748971 */
    c->eip = 0x748968u; recomp_jump(c, 0x74896au); return;
}
__attribute__((noinline)) void fn_0074896a(X86 *RECOMP_CTX c) {
    {   /* 0074896a DEC EDI */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 0074896b MOV dword ptr [ESP + 0x20],EDI */
    c->eip = 0x74896fu; recomp_jump(c, 0x748989u); return;  /* 0074896f JMP 0x748989 */
}
__attribute__((noinline)) void fn_00748971(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00748971 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00748975 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00748979 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074897a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074897b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074897c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0074897d MOV ECX,EBP */
    {   /* 0074897f CALL 0x7488d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748984u);
        recomp_call(c, 0x7488d0u);
    }
    c->eip = 0x74897fu; recomp_jump(c, 0x748984u); return;
}
__attribute__((noinline)) void fn_00748984(X86 *RECOMP_CTX c) {
    {   /* 00748984 INC EDI */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 00748985 MOV dword ptr [ESP + 0x1c],EDI */
    c->eip = 0x748985u; recomp_jump(c, 0x748989u); return;
}
__attribute__((noinline)) void fn_00748989(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00748989 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0074898d CMP dword ptr [ESP + 0x20],ECX */
        uint32_t ad_ = (c->r[4] + 0x20u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x748991u; recomp_jump(c, 0x7488ecu); return; }  /* 00748991 JG 0x7488ec */
    c->eip = 0x748991u; recomp_jump(c, 0x748997u); return;
}
__attribute__((noinline)) void fn_00748997(X86 *RECOMP_CTX c) {
    {   /* 00748997 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00748998 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00748999 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x748999u; recomp_jump(c, 0x74899au); return;
}
__attribute__((noinline)) void fn_0074899a(X86 *RECOMP_CTX c) {
    {   /* 0074899a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0074899b RET 0x10 */
}
__attribute__((noinline)) void fn_007489a0(X86 *RECOMP_CTX c) {
    {   /* 007489a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007489a2 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007489a8 PUSH 0x989e3c */
        uint32_t v_ = 0x989e3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007489ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007489ae MOV dword ptr FS:[0x0],ESP */
    {   /* 007489b5 SUB ESP,0x10 */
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
    {   /* 007489b8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007489b9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007489ba PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007489bb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 007489bc MOV EDI,dword ptr [ESP + 0x30] */
    {   /* 007489c0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007489c1 MOV ESI,ECX */
    {   /* 007489c3 CALL 0x6f1330 */
        c->r[4] -= 4; wr32(c->r[4], 0x7489c8u);
        recomp_call(c, 0x6f1330u);
    }
    c->eip = 0x7489c3u; recomp_jump(c, 0x7489c8u); return;
}
__attribute__((noinline)) void fn_007489c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xd8u));  /* 007489c8 MOV EAX,dword ptr [EDI + 0xd8] */
    {   /* 007489ce CMP EAX,0xa010072 */
        uint32_t a_ = c->r[0], b_ = 0xa010072u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = 0x1u;  /* 007489d3 MOV EBX,0x1 */
    if (c->eflags_cf) { c->eip = 0x7489d8u; recomp_jump(c, 0x748a0du); return; }  /* 007489d8 JB 0x748a0d */
    c->eip = 0x7489d8u; recomp_jump(c, 0x7489dau); return;
}
__attribute__((noinline)) void fn_007489da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 007489da MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 007489e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 007489e1 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 007489e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007489e6 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 007489e8 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 007489ec PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007489ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 007489ee MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 007489f6 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7489f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7489f6u; recomp_jump(c, 0x7489f9u); return;
}
__attribute__((noinline)) void fn_007489f9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 007489f9 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 007489fd ADD ESP,0x14 */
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
    {   /* 00748a00 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00748a01 MOV ECX,EDI */
    {   /* 00748a03 CALL 0x70da20 */
        c->r[4] -= 4; wr32(c->r[4], 0x748a08u);
        recomp_call(c, 0x70da20u);
    }
    c->eip = 0x748a03u; recomp_jump(c, 0x748a08u); return;
}
__attribute__((noinline)) void fn_00748a08(X86 *RECOMP_CTX c) {
    wr32(0xb49500u, (uint32_t)(c->r[0]));  /* 00748a08 MOV dword ptr [0xb49500],EAX */
    c->eip = 0x748a08u; recomp_jump(c, 0x748a0du); return;
}
__attribute__((noinline)) void fn_00748a0d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748a0d MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748a13 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00748a14 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00748a18 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748a19 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x8u);  /* 00748a1b LEA EBP,dword ptr [ESI + 0x8] */
    {   /* 00748a1e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748a1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x2u));  /* 00748a20 MOV dword ptr [ESP + 0x2c],0x2 */
    {   /* 00748a28 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748a2bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748a28u; recomp_jump(c, 0x748a2bu); return;
}
__attribute__((noinline)) void fn_00748a2b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xd8u));  /* 00748a2b MOV EAX,dword ptr [EDI + 0xd8] */
    {   /* 00748a31 ADD ESP,0x14 */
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
    {   /* 00748a34 CMP EAX,0xa000110 */
        uint32_t a_ = c->r[0], b_ = 0xa000110u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x748a39u; recomp_jump(c, 0x748a70u); return; }  /* 00748a39 JB 0x748a70 */
    c->eip = 0x748a39u; recomp_jump(c, 0x748a3bu); return;
}
__attribute__((noinline)) void fn_00748a3b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748a3b MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748a41 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 00748a42 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00748a46 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748a47 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x30u);  /* 00748a48 LEA ECX,dword ptr [ESI + 0x30] */
    {   /* 00748a4b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748a4c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 00748a4d MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 00748a51 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748a54u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748a51u; recomp_jump(c, 0x748a54u); return;
}
__attribute__((noinline)) void fn_00748a54(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748a54 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748a5a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 00748a5b LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 00748a5f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748a60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x31u);  /* 00748a61 LEA ECX,dword ptr [ESI + 0x31] */
    {   /* 00748a64 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748a65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 00748a66 MOV dword ptr [ESP + 0x40],EBX */
    {   /* 00748a6a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748a6du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748a6au; recomp_jump(c, 0x748a6du); return;
}
__attribute__((noinline)) void fn_00748a6d(X86 *RECOMP_CTX c) {
    {   /* 00748a6d ADD ESP,0x28 */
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
    c->eip = 0x748a6du; recomp_jump(c, 0x748a70u); return;
}
__attribute__((noinline)) void fn_00748a70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xd8u));  /* 00748a70 MOV EAX,dword ptr [EDI + 0xd8] */
    {   /* 00748a76 CMP EAX,0x4010000 */
        uint32_t a_ = c->r[0], b_ = 0x4010000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748a7b MOV EAX,dword ptr [EDI + 0x21c] */
    if (!c->eflags_cf) { c->eip = 0x748a81u; recomp_jump(c, 0x748aaau); return; }  /* 00748a81 JAE 0x748aaa */
    c->eip = 0x748a81u; recomp_jump(c, 0x748a83u); return;
}
__attribute__((noinline)) void fn_00748a83(X86 *RECOMP_CTX c) {
    {   /* 00748a83 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 00748a85 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00748a89 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748a8a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0x1cu);  /* 00748a8c LEA EBX,dword ptr [ESI + 0x1c] */
    {   /* 00748a8f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748a90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x4u));  /* 00748a91 MOV dword ptr [ESP + 0x2c],0x4 */
    {   /* 00748a99 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748a9cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748a99u; recomp_jump(c, 0x748a9cu); return;
}
__attribute__((noinline)) void fn_00748a9c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 00748a9c MOV EAX,dword ptr [EBX] */
    {   /* 00748a9e ADD ESP,0x14 */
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
    {   /* 00748aa1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)((!c->eflags_zf) ? 1u : 0u));  /* 00748aa3 SETNE byte ptr [ESP + 0x30] */
    c->eip = 0x748aa8u; recomp_jump(c, 0x748ac1u); return;  /* 00748aa8 JMP 0x748ac1 */
}
__attribute__((noinline)) void fn_00748aaa(X86 *RECOMP_CTX c) {
    {   /* 00748aaa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00748aab LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00748aaf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748ab0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x3cu);  /* 00748ab1 LEA EDX,dword ptr [ESP + 0x3c] */
    {   /* 00748ab5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748ab6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 00748ab7 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 00748abb CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748abeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748abbu; recomp_jump(c, 0x748abeu); return;
}
__attribute__((noinline)) void fn_00748abe(X86 *RECOMP_CTX c) {
    {   /* 00748abe ADD ESP,0x14 */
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
    c->eip = 0x748abeu; recomp_jump(c, 0x748ac1u); return;
}
__attribute__((noinline)) void fn_00748ac1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00748ac1 MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00748ac5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748ac7u; recomp_jump(c, 0x748b6fu); return; }  /* 00748ac7 JE 0x748b6f */
    c->eip = 0x748ac7u; recomp_jump(c, 0x748acdu); return;
}
__attribute__((noinline)) void fn_00748acd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00748acd MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00748acf MOV ECX,ESI */
    {   /* 00748ad1 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x748ad4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748ad1u; recomp_jump(c, 0x748ad4u); return;
}
__attribute__((noinline)) void fn_00748ad4(X86 *RECOMP_CTX c) {
    {   /* 00748ad4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748ad6u; recomp_jump(c, 0x748afau); return; }  /* 00748ad6 JE 0x748afa */
    c->eip = 0x748ad6u; recomp_jump(c, 0x748ad8u); return;
}
__attribute__((noinline)) void fn_00748ad8(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16(c->r[5]));  /* 00748ad8 MOVZX EBX,word ptr [EBP] */
    c->r[2] = rd32(c->r[6]);  /* 00748adc MOV EDX,dword ptr [ESI] */
    c->r[3] = (c->r[3] + c->r[3] * 2u);  /* 00748ade LEA EBX,dword ptr [EBX + EBX*0x2] */
    c->r[1] = c->r[6];  /* 00748ae1 MOV ECX,ESI */
    c->r[3] = shl32_f(c, c->r[3], 0x2u);  /* 00748ae3 SHL EBX,0x2 */
    {   /* 00748ae6 CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x748ae9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748ae6u; recomp_jump(c, 0x748ae9u); return;
}
__attribute__((noinline)) void fn_00748ae9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 00748ae9 MOV ECX,dword ptr [EAX + 0x8] */
    c->r[2] = (c->r[1] + c->r[3]);  /* 00748aec LEA EDX,dword ptr [ECX + EBX*0x1] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 00748aef MOV dword ptr [EAX + 0x8],EDX */
    {   /* 00748af2 INC dword ptr [EAX + 0xc] */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 00748af5 MOV dword ptr [ESI + 0x1c],ECX */
    c->eip = 0x748af8u; recomp_jump(c, 0x748b44u); return;  /* 00748af8 JMP 0x748b44 */
}
__attribute__((noinline)) void fn_00748afa(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16(c->r[5]));  /* 00748afa MOVZX EAX,word ptr [EBP] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00748afe MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 00748b02 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 00748b05 SHL EAX,0x2 */
    {   /* 00748b08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748b09 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748b0eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x748b09u; recomp_jump(c, 0x748b0eu); return;
}
__attribute__((noinline)) void fn_00748b0e(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00748b0e MOV EBX,EAX */
    {   /* 00748b10 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 00748b13 MOV dword ptr [ESP + 0x1c],EBX */
    {   /* 00748b17 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 00748b19 MOV dword ptr [ESP + 0x28],0x0 */
    if (c->eflags_zf) { c->eip = 0x748b21u; recomp_jump(c, 0x748b37u); return; }  /* 00748b21 JE 0x748b37 */
    c->eip = 0x748b21u; recomp_jump(c, 0x748b23u); return;
}
__attribute__((noinline)) void fn_00748b23(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00748b23 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00748b27 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748b2c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748b2d PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748b2f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748b30 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x748b35u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x748b30u; recomp_jump(c, 0x748b35u); return;
}
__attribute__((noinline)) void fn_00748b35(X86 *RECOMP_CTX c) {
    c->eip = 0x748b35u; recomp_jump(c, 0x748b39u); return;  /* 00748b35 JMP 0x748b39 */
}
__attribute__((noinline)) void fn_00748b37(X86 *RECOMP_CTX c) {
    {   /* 00748b37 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x748b37u; recomp_jump(c, 0x748b39u); return;
}
__attribute__((noinline)) void fn_00748b39(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 00748b39 MOV dword ptr [ESP + 0x28],0xffffffff */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 00748b41 MOV dword ptr [ESI + 0x1c],EBX */
    c->eip = 0x748b41u; recomp_jump(c, 0x748b44u); return;
}
__attribute__((noinline)) void fn_00748b44(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16(c->r[5]));  /* 00748b44 MOVZX EAX,word ptr [EBP] */
    c->r[2] = rd32((c->r[6] + 0x1cu));  /* 00748b48 MOV EDX,dword ptr [ESI + 0x1c] */
    c->r[1] = rd32((c->r[7] + 0x21cu));  /* 00748b4b MOV ECX,dword ptr [EDI + 0x21c] */
    {   /* 00748b51 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 00748b53 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[3] = (c->r[4] + 0x1cu);  /* 00748b56 LEA EBX,dword ptr [ESP + 0x1c] */
    {   /* 00748b5a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 00748b5b SHL EAX,0x2 */
    {   /* 00748b5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748b5f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748b60 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x4u));  /* 00748b61 MOV dword ptr [ESP + 0x2c],0x4 */
    {   /* 00748b69 CALL dword ptr [ECX + 0x4] */
        uint32_t t_ = rd32((c->r[1] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748b6cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748b69u; recomp_jump(c, 0x748b6cu); return;
}
__attribute__((noinline)) void fn_00748b6c(X86 *RECOMP_CTX c) {
    {   /* 00748b6c ADD ESP,0x14 */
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
    c->eip = 0x748b6cu; recomp_jump(c, 0x748b6fu); return;
}
__attribute__((noinline)) void fn_00748b6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xd8u));  /* 00748b6f MOV EAX,dword ptr [EDI + 0xd8] */
    {   /* 00748b75 CMP EAX,0xa000002 */
        uint32_t a_ = c->r[0], b_ = 0xa000002u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (uint32_t)(rd16(c->r[5]));  /* 00748b7a MOVZX EBX,word ptr [EBP] */
    if (c->eflags_cf) { c->eip = 0x748b7eu; recomp_jump(c, 0x748babu); return; }  /* 00748b7e JB 0x748bab */
    c->eip = 0x748b7eu; recomp_jump(c, 0x748b80u); return;
}
__attribute__((noinline)) void fn_00748b80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748b80 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748b86 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 00748b88 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00748b8c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748b8d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x2cu);  /* 00748b8f LEA EBP,dword ptr [ESI + 0x2c] */
    {   /* 00748b92 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748b93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x2u));  /* 00748b94 MOV dword ptr [ESP + 0x2c],0x2 */
    {   /* 00748b9c CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748b9fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748b9cu; recomp_jump(c, 0x748b9fu); return;
}
__attribute__((noinline)) void fn_00748b9f(X86 *RECOMP_CTX c) {
    {   /* 00748b9f ADD ESP,0x14 */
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
    {   /* 00748ba2 TEST byte ptr [EBP + 0x1],0xf0 */
        uint32_t r_ = (rd8((c->r[5] + 0x1u)) & 0xf0u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748ba6u; recomp_jump(c, 0x748babu); return; }  /* 00748ba6 JE 0x748bab */
    c->eip = 0x748ba6u; recomp_jump(c, 0x748ba8u); return;
}
__attribute__((noinline)) void fn_00748ba8(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] + c->r[3] * 2u);  /* 00748ba8 LEA EBX,dword ptr [EBX + EBX*0x2] */
    c->eip = 0x748ba8u; recomp_jump(c, 0x748babu); return;
}
__attribute__((noinline)) void fn_00748bab(X86 *RECOMP_CTX c) {
    {   /* 00748bab CMP dword ptr [EDI + 0xd8],0x4010000 */
        uint32_t ad_ = (c->r[7] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x4010000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748bb5 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748bbb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x748bbdu; recomp_jump(c, 0x748be5u); return; }  /* 00748bbd JAE 0x748be5 */
    c->eip = 0x748bbdu; recomp_jump(c, 0x748bbfu); return;
}
__attribute__((noinline)) void fn_00748bbf(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 00748bbf LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00748bc3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748bc4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x20u);  /* 00748bc6 LEA EBP,dword ptr [ESI + 0x20] */
    {   /* 00748bc9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748bca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x4u));  /* 00748bcb MOV dword ptr [ESP + 0x2c],0x4 */
    {   /* 00748bd3 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748bd6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748bd3u; recomp_jump(c, 0x748bd6u); return;
}
__attribute__((noinline)) void fn_00748bd6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00748bd6 MOV EAX,dword ptr [EBP] */
    {   /* 00748bd9 ADD ESP,0x14 */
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
    {   /* 00748bdc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x12u), (uint8_t)((!c->eflags_zf) ? 1u : 0u));  /* 00748bde SETNE byte ptr [ESP + 0x12] */
    c->eip = 0x748be3u; recomp_jump(c, 0x748c00u); return;  /* 00748be3 JMP 0x748c00 */
}
__attribute__((noinline)) void fn_00748be5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 00748be5 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00748be9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748bea PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1eu);  /* 00748bec LEA ECX,dword ptr [ESP + 0x1e] */
    {   /* 00748bf0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748bf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x1u));  /* 00748bf2 MOV dword ptr [ESP + 0x2c],0x1 */
    {   /* 00748bfa CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748bfdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748bfau; recomp_jump(c, 0x748bfdu); return;
}
__attribute__((noinline)) void fn_00748bfd(X86 *RECOMP_CTX c) {
    {   /* 00748bfd ADD ESP,0x14 */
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
    c->eip = 0x748bfdu; recomp_jump(c, 0x748c00u); return;
}
__attribute__((noinline)) void fn_00748c00(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 00748c00 MOV AL,byte ptr [ESP + 0x12] */
    {   /* 00748c04 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748c06u; recomp_jump(c, 0x748c9au); return; }  /* 00748c06 JE 0x748c9a */
    c->eip = 0x748c06u; recomp_jump(c, 0x748c0cu); return;
}
__attribute__((noinline)) void fn_00748c0c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00748c0c MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00748c0e MOV ECX,ESI */
    {   /* 00748c10 CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x748c13u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748c10u; recomp_jump(c, 0x748c13u); return;
}
__attribute__((noinline)) void fn_00748c13(X86 *RECOMP_CTX c) {
    {   /* 00748c13 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748c15u; recomp_jump(c, 0x748c32u); return; }  /* 00748c15 JE 0x748c32 */
    c->eip = 0x748c15u; recomp_jump(c, 0x748c17u); return;
}
__attribute__((noinline)) void fn_00748c17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00748c17 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00748c19 MOV ECX,ESI */
    {   /* 00748c1b CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x748c1eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748c1bu; recomp_jump(c, 0x748c1eu); return;
}
__attribute__((noinline)) void fn_00748c1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 00748c1e MOV ECX,dword ptr [EAX + 0x8] */
    c->r[2] = (c->r[3] + c->r[3] * 2u);  /* 00748c21 LEA EDX,dword ptr [EBX + EBX*0x2] */
    c->r[2] = (c->r[1] + c->r[2] * 4u);  /* 00748c24 LEA EDX,dword ptr [ECX + EDX*0x4] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 00748c27 MOV dword ptr [EAX + 0x8],EDX */
    {   /* 00748c2a INC dword ptr [EAX + 0xc] */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 00748c2d MOV dword ptr [ESI + 0x20],ECX */
    c->eip = 0x748c30u; recomp_jump(c, 0x748c70u); return;  /* 00748c30 JMP 0x748c70 */
}
__attribute__((noinline)) void fn_00748c32(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + c->r[3] * 2u);  /* 00748c32 LEA EAX,dword ptr [EBX + EBX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 00748c35 SHL EAX,0x2 */
    {   /* 00748c38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748c39 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748c3eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x748c39u; recomp_jump(c, 0x748c3eu); return;
}
__attribute__((noinline)) void fn_00748c3e(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00748c3e MOV EBP,EAX */
    {   /* 00748c40 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 00748c43 MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 00748c47 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 00748c49 MOV dword ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x748c51u; recomp_jump(c, 0x748c63u); return; }  /* 00748c51 JE 0x748c63 */
    c->eip = 0x748c51u; recomp_jump(c, 0x748c53u); return;
}
__attribute__((noinline)) void fn_00748c53(X86 *RECOMP_CTX c) {
    {   /* 00748c53 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748c58 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748c59 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748c5b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748c5c CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x748c61u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x748c5cu; recomp_jump(c, 0x748c61u); return;
}
__attribute__((noinline)) void fn_00748c61(X86 *RECOMP_CTX c) {
    c->eip = 0x748c61u; recomp_jump(c, 0x748c65u); return;  /* 00748c61 JMP 0x748c65 */
}
__attribute__((noinline)) void fn_00748c63(X86 *RECOMP_CTX c) {
    {   /* 00748c63 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x748c63u; recomp_jump(c, 0x748c65u); return;
}
__attribute__((noinline)) void fn_00748c65(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 00748c65 MOV dword ptr [ESP + 0x28],0xffffffff */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[5]));  /* 00748c6d MOV dword ptr [ESI + 0x20],EBP */
    c->eip = 0x748c6du; recomp_jump(c, 0x748c70u); return;
}
__attribute__((noinline)) void fn_00748c70(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x20u));  /* 00748c70 MOV EDX,dword ptr [ESI + 0x20] */
    c->r[1] = rd32((c->r[7] + 0x21cu));  /* 00748c73 MOV ECX,dword ptr [EDI + 0x21c] */
    {   /* 00748c79 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + c->r[3] * 2u);  /* 00748c7b LEA EAX,dword ptr [EBX + EBX*0x2] */
    c->r[3] = (c->r[4] + 0x1cu);  /* 00748c7e LEA EBX,dword ptr [ESP + 0x1c] */
    {   /* 00748c82 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 00748c83 SHL EAX,0x2 */
    {   /* 00748c86 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748c87 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = 0x4u;  /* 00748c88 MOV EBP,0x4 */
    {   /* 00748c8d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 00748c8e MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 00748c92 CALL dword ptr [ECX + 0x4] */
        uint32_t t_ = rd32((c->r[1] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748c95u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748c92u; recomp_jump(c, 0x748c95u); return;
}
__attribute__((noinline)) void fn_00748c95(X86 *RECOMP_CTX c) {
    {   /* 00748c95 ADD ESP,0x14 */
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
    c->eip = 0x748c98u; recomp_jump(c, 0x748c9fu); return;  /* 00748c98 JMP 0x748c9f */
}
__attribute__((noinline)) void fn_00748c9a(X86 *RECOMP_CTX c) {
    c->r[5] = 0x4u;  /* 00748c9a MOV EBP,0x4 */
    c->eip = 0x748c9au; recomp_jump(c, 0x748c9fu); return;
}
__attribute__((noinline)) void fn_00748c9f(X86 *RECOMP_CTX c) {
    {   /* 00748c9f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xcu);  /* 00748ca0 LEA ECX,dword ptr [ESI + 0xc] */
    {   /* 00748ca3 CALL 0x72a490 */
        c->r[4] -= 4; wr32(c->r[4], 0x748ca8u);
        recomp_call(c, 0x72a490u);
    }
    c->eip = 0x748ca3u; recomp_jump(c, 0x748ca8u); return;
}
__attribute__((noinline)) void fn_00748ca8(X86 *RECOMP_CTX c) {
    {   /* 00748ca8 CMP dword ptr [EDI + 0xd8],0x4010000 */
        uint32_t ad_ = (c->r[7] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x4010000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748cb2 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748cb8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x748cbau; recomp_jump(c, 0x748cdcu); return; }  /* 00748cba JAE 0x748cdc */
    c->eip = 0x748cbau; recomp_jump(c, 0x748cbcu); return;
}
__attribute__((noinline)) void fn_00748cbc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 00748cbc LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00748cc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748cc1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0x24u);  /* 00748cc2 LEA EBX,dword ptr [ESI + 0x24] */
    {   /* 00748cc5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748cc6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 00748cc7 MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 00748ccb CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748cceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748ccbu; recomp_jump(c, 0x748cceu); return;
}
__attribute__((noinline)) void fn_00748cce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 00748cce MOV EAX,dword ptr [EBX] */
    {   /* 00748cd0 ADD ESP,0x14 */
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
    {   /* 00748cd3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)((!c->eflags_zf) ? 1u : 0u));  /* 00748cd5 SETNE byte ptr [ESP + 0x13] */
    c->eip = 0x748cdau; recomp_jump(c, 0x748cf7u); return;  /* 00748cda JMP 0x748cf7 */
}
__attribute__((noinline)) void fn_00748cdc(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 00748cdc LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00748ce0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748ce1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1fu);  /* 00748ce3 LEA ECX,dword ptr [ESP + 0x1f] */
    {   /* 00748ce7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748ce8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x1u));  /* 00748ce9 MOV dword ptr [ESP + 0x2c],0x1 */
    {   /* 00748cf1 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748cf4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748cf1u; recomp_jump(c, 0x748cf4u); return;
}
__attribute__((noinline)) void fn_00748cf4(X86 *RECOMP_CTX c) {
    {   /* 00748cf4 ADD ESP,0x14 */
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
    c->eip = 0x748cf4u; recomp_jump(c, 0x748cf7u); return;
}
__attribute__((noinline)) void fn_00748cf7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 00748cf7 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 00748cfb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748cfdu; recomp_jump(c, 0x748d97u); return; }  /* 00748cfd JE 0x748d97 */
    c->eip = 0x748cfdu; recomp_jump(c, 0x748d03u); return;
}
__attribute__((noinline)) void fn_00748d03(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00748d03 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00748d05 MOV ECX,ESI */
    {   /* 00748d07 CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x748d0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748d07u; recomp_jump(c, 0x748d0au); return;
}
__attribute__((noinline)) void fn_00748d0a(X86 *RECOMP_CTX c) {
    {   /* 00748d0a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748d0cu; recomp_jump(c, 0x748d2du); return; }  /* 00748d0c JE 0x748d2d */
    c->eip = 0x748d0cu; recomp_jump(c, 0x748d0eu); return;
}
__attribute__((noinline)) void fn_00748d0e(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00748d0e MOVZX EBX,word ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 00748d12 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00748d14 MOV ECX,ESI */
    c->r[3] = shl32_f(c, c->r[3], 0x4u);  /* 00748d16 SHL EBX,0x4 */
    {   /* 00748d19 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x748d1cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748d19u; recomp_jump(c, 0x748d1cu); return;
}
__attribute__((noinline)) void fn_00748d1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 00748d1c MOV ECX,dword ptr [EAX + 0x8] */
    c->r[2] = (c->r[1] + c->r[3]);  /* 00748d1f LEA EDX,dword ptr [ECX + EBX*0x1] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 00748d22 MOV dword ptr [EAX + 0x8],EDX */
    {   /* 00748d25 INC dword ptr [EAX + 0xc] */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[1]));  /* 00748d28 MOV dword ptr [ESI + 0x24],ECX */
    c->eip = 0x748d2bu; recomp_jump(c, 0x748d73u); return;  /* 00748d2b JMP 0x748d73 */
}
__attribute__((noinline)) void fn_00748d2d(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00748d2d MOVZX EBP,word ptr [ESI + 0x8] */
    c->r[0] = c->r[5];  /* 00748d31 MOV EAX,EBP */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00748d33 SHL EAX,0x4 */
    {   /* 00748d36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748d37 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748d3cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x748d37u; recomp_jump(c, 0x748d3cu); return;
}
__attribute__((noinline)) void fn_00748d3c(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00748d3c MOV EBX,EAX */
    {   /* 00748d3e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 00748d41 MOV dword ptr [ESP + 0x1c],EBX */
    {   /* 00748d45 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x2u));  /* 00748d47 MOV dword ptr [ESP + 0x28],0x2 */
    if (c->eflags_zf) { c->eip = 0x748d4fu; recomp_jump(c, 0x748d61u); return; }  /* 00748d4f JE 0x748d61 */
    c->eip = 0x748d4fu; recomp_jump(c, 0x748d51u); return;
}
__attribute__((noinline)) void fn_00748d51(X86 *RECOMP_CTX c) {
    {   /* 00748d51 PUSH 0x4773f0 */
        uint32_t v_ = 0x4773f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748d56 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748d57 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748d59 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748d5a CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x748d5fu);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x748d5au; recomp_jump(c, 0x748d5fu); return;
}
__attribute__((noinline)) void fn_00748d5f(X86 *RECOMP_CTX c) {
    c->eip = 0x748d5fu; recomp_jump(c, 0x748d63u); return;  /* 00748d5f JMP 0x748d63 */
}
__attribute__((noinline)) void fn_00748d61(X86 *RECOMP_CTX c) {
    {   /* 00748d61 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x748d61u; recomp_jump(c, 0x748d63u); return;
}
__attribute__((noinline)) void fn_00748d63(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 00748d63 MOV dword ptr [ESP + 0x28],0xffffffff */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 00748d6b MOV dword ptr [ESI + 0x24],EBX */
    c->r[5] = 0x4u;  /* 00748d6e MOV EBP,0x4 */
    c->eip = 0x748d6eu; recomp_jump(c, 0x748d73u); return;
}
__attribute__((noinline)) void fn_00748d73(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00748d73 MOVZX EAX,word ptr [ESI + 0x8] */
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 00748d77 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[1] = rd32((c->r[7] + 0x21cu));  /* 00748d7a MOV ECX,dword ptr [EDI + 0x21c] */
    {   /* 00748d80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[4] + 0x1cu);  /* 00748d82 LEA EBX,dword ptr [ESP + 0x1c] */
    {   /* 00748d86 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00748d87 SHL EAX,0x4 */
    {   /* 00748d8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748d8b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748d8c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 00748d8d MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 00748d91 CALL dword ptr [ECX + 0x4] */
        uint32_t t_ = rd32((c->r[1] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748d94u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748d91u; recomp_jump(c, 0x748d94u); return;
}
__attribute__((noinline)) void fn_00748d94(X86 *RECOMP_CTX c) {
    {   /* 00748d94 ADD ESP,0x14 */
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
    c->eip = 0x748d94u; recomp_jump(c, 0x748d97u); return;
}
__attribute__((noinline)) void fn_00748d97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xd8u));  /* 00748d97 MOV EAX,dword ptr [EDI + 0xd8] */
    {   /* 00748d9d CMP EAX,0x500000a */
        uint32_t a_ = c->r[0], b_ = 0x500000au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x748da2u; recomp_jump(c, 0x748ddbu); return; }  /* 00748da2 JAE 0x748ddb */
    c->eip = 0x748da2u; recomp_jump(c, 0x748da4u); return;
}
__attribute__((noinline)) void fn_00748da4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748da4 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748daa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00748dac LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00748db0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748db1 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 00748db3 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 00748db7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748db8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x2u));  /* 00748db9 MOV dword ptr [ESP + 0x2c],0x2 */
    {   /* 00748dc1 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748dc4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748dc1u; recomp_jump(c, 0x748dc4u); return;
}
__attribute__((noinline)) void fn_00748dc4(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 00748dc4 MOV BL,byte ptr [ESP + 0x28] */
    {   /* 00748dc8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x2cu))) & 0xffu);  /* 00748dca MOV AL,byte ptr [ESI + 0x2c] */
    {   /* 00748dcd XOR AL,BL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00748dcf ADD ESP,0x14 */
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
    {   /* 00748dd2 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00748dd5 XOR word ptr [ESI + 0x2c],AX */
        uint32_t ad_ = (c->r[6] + 0x2cu);
        uint32_t r_ = (rd16(ad_) ^ (uint16_t)c->r[0]) & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x748dd9u; recomp_jump(c, 0x748e04u); return;  /* 00748dd9 JMP 0x748e04 */
}
__attribute__((noinline)) void fn_00748ddb(X86 *RECOMP_CTX c) {
    {   /* 00748ddb CMP EAX,0xa000002 */
        uint32_t a_ = c->r[0], b_ = 0xa000002u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x748de0u; recomp_jump(c, 0x748e04u); return; }  /* 00748de0 JAE 0x748e04 */
    c->eip = 0x748de0u; recomp_jump(c, 0x748de2u); return;
}
__attribute__((noinline)) void fn_00748de2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748de2 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748de8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00748dea LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00748dee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748def PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x2cu);  /* 00748df1 LEA EDX,dword ptr [ESI + 0x2c] */
    {   /* 00748df4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748df5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x2u));  /* 00748df6 MOV dword ptr [ESP + 0x2c],0x2 */
    {   /* 00748dfe CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748e01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748dfeu; recomp_jump(c, 0x748e01u); return;
}
__attribute__((noinline)) void fn_00748e01(X86 *RECOMP_CTX c) {
    {   /* 00748e01 ADD ESP,0x14 */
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
    c->eip = 0x748e01u; recomp_jump(c, 0x748e04u); return;
}
__attribute__((noinline)) void fn_00748e04(X86 *RECOMP_CTX c) {
    {   /* 00748e04 CMP dword ptr [EDI + 0xd8],0x4010000 */
        uint32_t ad_ = (c->r[7] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x4010000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x748e0eu; recomp_jump(c, 0x748e2du); return; }  /* 00748e0e JAE 0x748e2d */
    c->eip = 0x748e0eu; recomp_jump(c, 0x748e10u); return;
}
__attribute__((noinline)) void fn_00748e10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748e10 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748e16 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00748e18 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00748e1c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748e1d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x28u);  /* 00748e1e LEA EDX,dword ptr [ESI + 0x28] */
    {   /* 00748e21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748e22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 00748e23 MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 00748e27 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748e2au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748e27u; recomp_jump(c, 0x748e2au); return;
}
__attribute__((noinline)) void fn_00748e2a(X86 *RECOMP_CTX c) {
    {   /* 00748e2a ADD ESP,0x14 */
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
    c->eip = 0x748e2au; recomp_jump(c, 0x748e2du); return;
}
__attribute__((noinline)) void fn_00748e2d(X86 *RECOMP_CTX c) {
    {   /* 00748e2d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x2cu))) & 0xffffu);  /* 00748e2f MOV AX,word ptr [ESI + 0x2c] */
    {   /* 00748e33 TEST AL,0x3f */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x3fu) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x748e35u; recomp_jump(c, 0x748ed2u); return; }  /* 00748e35 JBE 0x748ed2 */
    c->eip = 0x748e35u; recomp_jump(c, 0x748e3bu); return;
}
__attribute__((noinline)) void fn_00748e3b(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00748e3b MOVZX ECX,word ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 00748e3f MOV EDX,dword ptr [ESI] */
    {   /* 00748e41 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = imul2_32_f(c, c->r[0], c->r[1]);  /* 00748e44 IMUL EAX,ECX */
    c->r[1] = c->r[6];  /* 00748e47 MOV ECX,ESI */
    c->r[3] = c->r[0];  /* 00748e49 MOV EBX,EAX */
    {   /* 00748e4b CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x748e4eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748e4bu; recomp_jump(c, 0x748e4eu); return;
}
__attribute__((noinline)) void fn_00748e4e(X86 *RECOMP_CTX c) {
    {   /* 00748e4e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748e50u; recomp_jump(c, 0x748e6au); return; }  /* 00748e50 JE 0x748e6a */
    c->eip = 0x748e50u; recomp_jump(c, 0x748e52u); return;
}
__attribute__((noinline)) void fn_00748e52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00748e52 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00748e54 MOV ECX,ESI */
    {   /* 00748e56 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x748e59u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748e56u; recomp_jump(c, 0x748e59u); return;
}
__attribute__((noinline)) void fn_00748e59(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 00748e59 MOV ECX,dword ptr [EAX + 0x8] */
    c->r[2] = (c->r[1] + c->r[3] * 8u);  /* 00748e5c LEA EDX,dword ptr [ECX + EBX*0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 00748e5f MOV dword ptr [EAX + 0x8],EDX */
    {   /* 00748e62 INC dword ptr [EAX + 0xc] */
        uint32_t ad_ = (c->r[0] + 0xcu);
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
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[1]));  /* 00748e65 MOV dword ptr [ESI + 0x28],ECX */
    c->eip = 0x748e68u; recomp_jump(c, 0x748eaeu); return;  /* 00748e68 JMP 0x748eae */
}
__attribute__((noinline)) void fn_00748e6a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3] * 8u;  /* 00748e6a LEA EAX,dword ptr [EBX*0x8] */
    {   /* 00748e71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748e72 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x748e77u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x748e72u; recomp_jump(c, 0x748e77u); return;
}
__attribute__((noinline)) void fn_00748e77(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00748e77 MOV EBP,EAX */
    {   /* 00748e79 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 00748e7c MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 00748e80 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3u));  /* 00748e82 MOV dword ptr [ESP + 0x28],0x3 */
    if (c->eflags_zf) { c->eip = 0x748e8au; recomp_jump(c, 0x748e9cu); return; }  /* 00748e8a JE 0x748e9c */
    c->eip = 0x748e8au; recomp_jump(c, 0x748e8cu); return;
}
__attribute__((noinline)) void fn_00748e8c(X86 *RECOMP_CTX c) {
    {   /* 00748e8c PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748e91 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748e92 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748e94 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748e95 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x748e9au);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x748e95u; recomp_jump(c, 0x748e9au); return;
}
__attribute__((noinline)) void fn_00748e9a(X86 *RECOMP_CTX c) {
    c->eip = 0x748e9au; recomp_jump(c, 0x748e9eu); return;  /* 00748e9a JMP 0x748e9e */
}
__attribute__((noinline)) void fn_00748e9c(X86 *RECOMP_CTX c) {
    {   /* 00748e9c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x748e9cu; recomp_jump(c, 0x748e9eu); return;
}
__attribute__((noinline)) void fn_00748e9e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[5]));  /* 00748e9e MOV dword ptr [ESI + 0x28],EBP */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 00748ea1 MOV dword ptr [ESP + 0x28],0xffffffff */
    c->r[5] = 0x4u;  /* 00748ea9 MOV EBP,0x4 */
    c->eip = 0x748ea9u; recomp_jump(c, 0x748eaeu); return;
}
__attribute__((noinline)) void fn_00748eae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748eae MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748eb4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00748eb6 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00748eba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00748ebb MOV ECX,dword ptr [ESI + 0x28] */
    c->r[2] = c->r[3] * 8u;  /* 00748ebe LEA EDX,dword ptr [EBX*0x8] */
    {   /* 00748ec5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748ec6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748ec7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 00748ec8 MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 00748ecc CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748ecfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748eccu; recomp_jump(c, 0x748ecfu); return;
}
__attribute__((noinline)) void fn_00748ecf(X86 *RECOMP_CTX c) {
    {   /* 00748ecf ADD ESP,0x14 */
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
    c->eip = 0x748ecfu; recomp_jump(c, 0x748ed2u); return;
}
__attribute__((noinline)) void fn_00748ed2(X86 *RECOMP_CTX c) {
    {   /* 00748ed2 CMP dword ptr [EDI + 0xd8],0x500000a */
        uint32_t ad_ = (c->r[7] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x500000au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x748edcu; recomp_jump(c, 0x748f00u); return; }  /* 00748edc JB 0x748f00 */
    c->eip = 0x748edcu; recomp_jump(c, 0x748edeu); return;
}
__attribute__((noinline)) void fn_00748ede(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00748ede MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00748ee4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 00748ee6 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 00748eea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748eeb PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748eed ADD ESI,0x2e */
        uint32_t a_ = c->r[6], b_ = 0x2eu;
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
    {   /* 00748ef0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748ef1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(0x2u));  /* 00748ef2 MOV dword ptr [ESP + 0x30],0x2 */
    {   /* 00748efa CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x748efdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748efau; recomp_jump(c, 0x748efdu); return;
}
__attribute__((noinline)) void fn_00748efd(X86 *RECOMP_CTX c) {
    {   /* 00748efd ADD ESP,0x14 */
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
    c->eip = 0x748efdu; recomp_jump(c, 0x748f00u); return;
}
__attribute__((noinline)) void fn_00748f00(X86 *RECOMP_CTX c) {
    {   /* 00748f00 CMP dword ptr [EDI + 0xd8],0xa030007 */
        uint32_t ad_ = (c->r[7] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0xa030007u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x748f0au; recomp_jump(c, 0x748f13u); return; }  /* 00748f0a JB 0x748f13 */
    c->eip = 0x748f0au; recomp_jump(c, 0x748f0cu); return;
}
__attribute__((noinline)) void fn_00748f0c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00748f0c MOV ECX,EDI */
    {   /* 00748f0e CALL 0x70e430 */
        c->r[4] -= 4; wr32(c->r[4], 0x748f13u);
        recomp_call(c, 0x70e430u);
    }
    c->eip = 0x748f0eu; recomp_jump(c, 0x748f13u); return;
}
__attribute__((noinline)) void fn_00748f13(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00748f13 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00748f17 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00748f18 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00748f19 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00748f1a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00748f1b MOV dword ptr FS:[0x0],ECX */
    {   /* 00748f22 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00748f25 RET 0x4 */
}
__attribute__((noinline)) void fn_00748f30(X86 *RECOMP_CTX c) {
    {   /* 00748f30 SUB ESP,0x10 */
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
    {   /* 00748f33 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748f34 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748f35 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 00748f36 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 00748f3a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748f3b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00748f3c MOV EDI,ECX */
    {   /* 00748f3e CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x748f43u);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x748f3eu; recomp_jump(c, 0x748f43u); return;
}
__attribute__((noinline)) void fn_00748f43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49500u);  /* 00748f43 MOV EAX,dword ptr [0xb49500] */
    {   /* 00748f48 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00748f49 MOV ECX,ESI */
    {   /* 00748f4b CALL 0x70da30 */
        c->r[4] -= 4; wr32(c->r[4], 0x748f50u);
        recomp_call(c, 0x70da30u);
    }
    c->eip = 0x748f4bu; recomp_jump(c, 0x748f50u); return;
}
__attribute__((noinline)) void fn_00748f50(X86 *RECOMP_CTX c) {
    c->r[5] = 0x1u;  /* 00748f50 MOV EBP,0x1 */
    {   /* 00748f55 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00748f56 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00748f5a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748f5b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 00748f5d LEA EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 00748f61 MOV dword ptr [ESP + 0x24],EAX */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 00748f65 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00748f6b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748f6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 00748f6d MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 00748f75 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x748f78u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748f75u; recomp_jump(c, 0x748f78u); return;
}
__attribute__((noinline)) void fn_00748f78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 00748f78 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00748f7e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 00748f7f LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 00748f83 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748f84 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[7] + 0x8u);  /* 00748f86 LEA EBX,dword ptr [EDI + 0x8] */
    {   /* 00748f89 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748f8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x2u));  /* 00748f8b MOV dword ptr [ESP + 0x3c],0x2 */
    {   /* 00748f93 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x748f96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748f93u; recomp_jump(c, 0x748f96u); return;
}
__attribute__((noinline)) void fn_00748f96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 00748f96 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00748f9c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x40u);  /* 00748f9d LEA EDX,dword ptr [ESP + 0x40] */
    {   /* 00748fa1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748fa2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x30u);  /* 00748fa3 LEA ECX,dword ptr [EDI + 0x30] */
    {   /* 00748fa6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748fa7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[5]));  /* 00748fa8 MOV dword ptr [ESP + 0x50],EBP */
    {   /* 00748fac CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x748fafu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748facu; recomp_jump(c, 0x748fafu); return;
}
__attribute__((noinline)) void fn_00748faf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 00748faf MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00748fb5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x54u);  /* 00748fb6 LEA EDX,dword ptr [ESP + 0x54] */
    {   /* 00748fba PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748fbb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x31u);  /* 00748fbc LEA ECX,dword ptr [EDI + 0x31] */
    {   /* 00748fbf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748fc0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[5]));  /* 00748fc1 MOV dword ptr [ESP + 0x64],EBP */
    {   /* 00748fc5 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x748fc8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748fc5u; recomp_jump(c, 0x748fc8u); return;
}
__attribute__((noinline)) void fn_00748fc8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x1cu));  /* 00748fc8 MOV EDX,dword ptr [EDI + 0x1c] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 00748fcb MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00748fd1 ADD ESP,0x50 */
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
    {   /* 00748fd4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00748fd6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00748fd7 SETNE DL */
    c->r[1] = (c->r[4] + 0x18u);  /* 00748fda LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00748fde PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)((uint8_t)c->r[2]));  /* 00748fdf MOV byte ptr [ESP + 0x2c],DL */
    {   /* 00748fe3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 00748fe4 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 00748fe8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00748fe9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 00748fea MOV dword ptr [ESP + 0x28],EBP */
    {   /* 00748fee CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x748ff1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x748feeu; recomp_jump(c, 0x748ff1u); return;
}
__attribute__((noinline)) void fn_00748ff1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 00748ff1 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 00748ff5 ADD ESP,0x14 */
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
    {   /* 00748ff8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x748ffau; recomp_jump(c, 0x749025u); return; }  /* 00748ffa JE 0x749025 */
    c->eip = 0x748ffau; recomp_jump(c, 0x748ffcu); return;
}
__attribute__((noinline)) void fn_00748ffc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 00748ffc MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00749002 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00749003 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00749007 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (uint32_t)(rd16(c->r[3]));  /* 00749008 MOVZX ECX,word ptr [EBX] */
    c->r[2] = (c->r[1] + c->r[1] * 2u);  /* 0074900b LEA EDX,dword ptr [ECX + ECX*0x2] */
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 0074900e MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 00749011 SHL EDX,0x2 */
    {   /* 00749014 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749015 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749016 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 00749017 MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 0074901f CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x749022u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x74901fu; recomp_jump(c, 0x749022u); return;
}
__attribute__((noinline)) void fn_00749022(X86 *RECOMP_CTX c) {
    {   /* 00749022 ADD ESP,0x14 */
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
    c->eip = 0x749022u; recomp_jump(c, 0x749025u); return;
}
__attribute__((noinline)) void fn_00749025(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 00749025 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 0074902b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0074902c LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 00749030 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x2cu);  /* 00749031 LEA ECX,dword ptr [EDI + 0x2c] */
    {   /* 00749034 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749036 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749037 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x2u));  /* 00749038 MOV dword ptr [ESP + 0x28],0x2 */
    {   /* 00749040 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x749043u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x749040u; recomp_jump(c, 0x749043u); return;
}
__attribute__((noinline)) void fn_00749043(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)(rd16(c->r[3]));  /* 00749043 MOVZX EBP,word ptr [EBX] */
    {   /* 00749046 ADD ESP,0x14 */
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
    {   /* 00749049 TEST byte ptr [EDI + 0x2d],0xf0 */
        uint32_t r_ = (rd8((c->r[7] + 0x2du)) & 0xf0u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74904du; recomp_jump(c, 0x749053u); return; }  /* 0074904d JE 0x749053 */
    c->eip = 0x74904du; recomp_jump(c, 0x74904fu); return;
}
__attribute__((noinline)) void fn_0074904f(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[5] + c->r[5] * 2u);  /* 0074904f LEA EBP,dword ptr [EBP + EBP*0x2] */
    c->eip = 0x74904fu; recomp_jump(c, 0x749053u); return;
}
__attribute__((noinline)) void fn_00749053(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x20u));  /* 00749053 MOV EDX,dword ptr [EDI + 0x20] */
    {   /* 00749056 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749058 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0074905a LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0074905e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0074905f SETNE AL */
    {   /* 00749062 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1eu);  /* 00749064 LEA EDX,dword ptr [ESP + 0x1e] */
    wr8((c->r[4] + 0x1eu), (uint8_t)((uint8_t)c->r[0]));  /* 00749068 MOV byte ptr [ESP + 0x1e],AL */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0074906c MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00749072 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749073 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 00749074 MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 0074907c CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x74907fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x74907cu; recomp_jump(c, 0x74907fu); return;
}
__attribute__((noinline)) void fn_0074907f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x26u))) & 0xffu);  /* 0074907f MOV AL,byte ptr [ESP + 0x26] */
    {   /* 00749083 ADD ESP,0x14 */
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
    {   /* 00749086 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x749088u; recomp_jump(c, 0x7490b2u); return; }  /* 00749088 JE 0x7490b2 */
    c->eip = 0x749088u; recomp_jump(c, 0x74908au); return;
}
__attribute__((noinline)) void fn_0074908a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0074908a MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00749090 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00749092 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00749096 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 00749097 MOV ECX,dword ptr [EDI + 0x20] */
    c->r[2] = (c->r[5] + c->r[5] * 2u);  /* 0074909a LEA EDX,dword ptr [EBP + EBP*0x2] */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0074909e SHL EDX,0x2 */
    {   /* 007490a1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007490a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007490a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 007490a4 MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 007490ac CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7490afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7490acu; recomp_jump(c, 0x7490afu); return;
}
__attribute__((noinline)) void fn_007490af(X86 *RECOMP_CTX c) {
    {   /* 007490af ADD ESP,0x14 */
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
    c->eip = 0x7490afu; recomp_jump(c, 0x7490b2u); return;
}
__attribute__((noinline)) void fn_007490b2(X86 *RECOMP_CTX c) {
    {   /* 007490b2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xcu);  /* 007490b3 LEA ECX,dword ptr [EDI + 0xc] */
    {   /* 007490b6 CALL 0x72a4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7490bbu);
        recomp_call(c, 0x72a4d0u);
    }
    c->eip = 0x7490b6u; recomp_jump(c, 0x7490bbu); return;
}
__attribute__((noinline)) void fn_007490bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 007490bb MOV EAX,dword ptr [EDI + 0x24] */
    {   /* 007490be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 007490c0 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 007490c6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007490c8 SETNE DL */
    c->r[1] = (c->r[4] + 0x18u);  /* 007490cb LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 007490cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1bu), (uint8_t)((uint8_t)c->r[2]));  /* 007490d0 MOV byte ptr [ESP + 0x1b],DL */
    {   /* 007490d4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1fu);  /* 007490d6 LEA EDX,dword ptr [ESP + 0x1f] */
    {   /* 007490da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007490db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 007490dc MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 007490e4 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7490e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7490e4u; recomp_jump(c, 0x7490e7u); return;
}
__attribute__((noinline)) void fn_007490e7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x27u))) & 0xffu);  /* 007490e7 MOV AL,byte ptr [ESP + 0x27] */
    {   /* 007490eb ADD ESP,0x14 */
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
    {   /* 007490ee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7490f0u; recomp_jump(c, 0x749119u); return; }  /* 007490f0 JE 0x749119 */
    c->eip = 0x7490f0u; recomp_jump(c, 0x7490f2u); return;
}
__attribute__((noinline)) void fn_007490f2(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16(c->r[3]));  /* 007490f2 MOVZX EDX,word ptr [EBX] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 007490f5 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 007490fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 007490fd LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 00749101 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 00749102 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 00749105 SHL EDX,0x4 */
    {   /* 00749108 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749109 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074910a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 0074910b MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 00749113 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x749116u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x749113u; recomp_jump(c, 0x749116u); return;
}
__attribute__((noinline)) void fn_00749116(X86 *RECOMP_CTX c) {
    {   /* 00749116 ADD ESP,0x14 */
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
    c->eip = 0x749116u; recomp_jump(c, 0x749119u); return;
}
__attribute__((noinline)) void fn_00749119(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16(c->r[3]));  /* 00749119 MOVZX EDX,word ptr [EBX] */
    {   /* 0074911c XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x2cu))) & 0xffu);  /* 0074911e MOV CL,byte ptr [EDI + 0x2c] */
    {   /* 00749121 AND ECX,0x3f */
        uint32_t r_ = (c->r[1] & 0x3fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = imul2_32_f(c, c->r[1], c->r[2]);  /* 00749124 IMUL ECX,EDX */
    {   /* 00749127 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x749129u; recomp_jump(c, 0x74914fu); return; }  /* 00749129 JE 0x74914f */
    c->eip = 0x749129u; recomp_jump(c, 0x74912bu); return;
}
__attribute__((noinline)) void fn_0074912b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0074912b MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00749131 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 00749133 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 00749137 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[7] + 0x28u));  /* 00749138 MOV EDX,dword ptr [EDI + 0x28] */
    c->r[1] = shl32_f(c, c->r[1], 0x3u);  /* 0074913b SHL ECX,0x3 */
    {   /* 0074913e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074913f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749140 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 00749141 MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 00749149 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x74914cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x749149u; recomp_jump(c, 0x74914cu); return;
}
__attribute__((noinline)) void fn_0074914c(X86 *RECOMP_CTX c) {
    {   /* 0074914c ADD ESP,0x14 */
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
    c->eip = 0x74914cu; recomp_jump(c, 0x74914fu); return;
}
__attribute__((noinline)) void fn_0074914f(X86 *RECOMP_CTX c) {
    {   /* 0074914f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[7] + 0x2eu))) & 0xffffu);  /* 00749151 MOV AX,word ptr [EDI + 0x2e] */
    {   /* 00749155 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00749157 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0074915b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074915c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 0074915e LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 00749162 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749163 AND EAX,0xf000 */
        uint32_t r_ = (c->r[0] & 0xf000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 00749168 MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 0074916c MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 00749172 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x2u));  /* 00749173 MOV dword ptr [ESP + 0x28],0x2 */
    {   /* 0074917b CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x74917eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x74917bu; recomp_jump(c, 0x74917eu); return;
}
__attribute__((noinline)) void fn_0074917e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x34u));  /* 0074917e MOV ECX,dword ptr [EDI + 0x34] */
    c->r[0] = rd32(c->r[6]);  /* 00749181 MOV EAX,dword ptr [ESI] */
    {   /* 00749183 ADD ESP,0x14 */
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
    {   /* 00749186 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749187 MOV ECX,ESI */
    {   /* 00749189 CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x74918cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x749189u; recomp_jump(c, 0x74918cu); return;
}
__attribute__((noinline)) void fn_0074918c(X86 *RECOMP_CTX c) {
    {   /* 0074918c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0074918d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0074918e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0074918f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00749190 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00749193 RET 0x4 */
}
__attribute__((noinline)) void fn_007491a0(X86 *RECOMP_CTX c) {
    {   /* 007491a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007491a1 MOV ESI,ECX */
    {   /* 007491a3 CALL 0x748740 */
        c->r[4] -= 4; wr32(c->r[4], 0x7491a8u);
        recomp_call(c, 0x748740u);
    }
    c->eip = 0x7491a3u; recomp_jump(c, 0x7491a8u); return;
}
__attribute__((noinline)) void fn_007491a8(X86 *RECOMP_CTX c) {
    {   /* 007491a8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7491adu; recomp_jump(c, 0x7491b8u); return; }  /* 007491ad JE 0x7491b8 */
    c->eip = 0x7491adu; recomp_jump(c, 0x7491afu); return;
}
__attribute__((noinline)) void fn_007491af(X86 *RECOMP_CTX c) {
    {   /* 007491af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007491b0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7491b5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7491b0u; recomp_jump(c, 0x7491b5u); return;
}
__attribute__((noinline)) void fn_007491b5(X86 *RECOMP_CTX c) {
    {   /* 007491b5 ADD ESP,0x4 */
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
    c->eip = 0x7491b5u; recomp_jump(c, 0x7491b8u); return;
}
__attribute__((noinline)) void fn_007491b8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007491b8 MOV EAX,ESI */
    {   /* 007491ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007491bb RET 0x4 */
}
__attribute__((noinline)) void fn_007491c0(X86 *RECOMP_CTX c) {
    {   /* 007491c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007491c1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007491c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 007491c3 MOV EBP,ECX */
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[5] + 0x8u))) & 0xffffu);  /* 007491c5 MOV SI,word ptr [EBP + 0x8] */
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 007491c9 MOVZX EAX,SI */
    c->r[3] = (c->r[0] + c->r[0]);  /* 007491cc LEA EBX,dword ptr [EAX + EAX*0x1] */
    {   /* 007491cf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007491d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007491d1 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7491d6u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7491d1u; recomp_jump(c, 0x7491d6u); return;
}
__attribute__((noinline)) void fn_007491d6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 007491d6 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 007491da PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 007491db MOV dword ptr [EDI],EAX */
    {   /* 007491dd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7491e2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7491ddu; recomp_jump(c, 0x7491e2u); return;
}
__attribute__((noinline)) void fn_007491e2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 007491e2 MOV EBX,dword ptr [ESP + 0x20] */
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 007491e6 MOV dword ptr [EBX],EAX */
    {   /* 007491e8 ADD ESP,0x8 */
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
    {   /* 007491eb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007491ed TEST SI,SI */
        uint32_t r_ = ((uint16_t)c->r[6] & (uint16_t)c->r[6]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7491f0u; recomp_jump(c, 0x749203u); return; }  /* 007491f0 JBE 0x749203 */
    c->eip = 0x7491f0u; recomp_jump(c, 0x7491f2u); return;
}
__attribute__((noinline)) void fn_007491f2(X86 *RECOMP_CTX c) {
    {   /* 007491f2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7491f2u; recomp_jump(c, 0x7491f4u); return;
}
__attribute__((noinline)) void fn_007491f4(X86 *RECOMP_CTX c) {
L_007491f4: ;
    c->r[2] = rd32(c->r[7]);  /* 007491f4 MOV EDX,dword ptr [EDI] */
    wr16((c->r[1] + c->r[2]), (uint16_t)((uint16_t)c->r[0]));  /* 007491f6 MOV word ptr [ECX + EDX*0x1],AX */
    {   /* 007491fa INC EAX */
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
    {   /* 007491fb ADD ECX,0x2 */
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
    {   /* 007491fe CMP AX,SI */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x007491f4u); }  /* 00749201 JB 0x7491f4 */
    c->eip = 0x749201u; recomp_jump(c, 0x749203u); return;
}
__attribute__((noinline)) void fn_00749203(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 00749203 MOV ECX,dword ptr [EDI] */
    c->r[0] = (uint32_t)((uint16_t)c->r[6]);  /* 00749205 MOVZX EAX,SI */
    {   /* 00749208 DEC EAX */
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
    {   /* 00749209 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0074920a MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0074920e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749210 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749211 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00749212 MOV ECX,EBP */
    {   /* 00749214 CALL 0x7488d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749219u);
        recomp_call(c, 0x7488d0u);
    }
    c->eip = 0x749214u; recomp_jump(c, 0x749219u); return;
}
__attribute__((noinline)) void fn_00749219(X86 *RECOMP_CTX c) {
    {   /* 00749219 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074921b TEST SI,SI */
        uint32_t r_ = ((uint16_t)c->r[6] & (uint16_t)c->r[6]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x74921eu; recomp_jump(c, 0x749238u); return; }  /* 0074921e JBE 0x749238 */
    c->eip = 0x74921eu; recomp_jump(c, 0x749220u); return;
}
__attribute__((noinline)) void fn_00749220(X86 *RECOMP_CTX c) {
    {   /* 00749220 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x749220u; recomp_jump(c, 0x749222u); return;
}
__attribute__((noinline)) void fn_00749222(X86 *RECOMP_CTX c) {
L_00749222: ;
    c->r[2] = rd32(c->r[7]);  /* 00749222 MOV EDX,dword ptr [EDI] */
    c->r[2] = (uint32_t)(rd16((c->r[2] + c->r[1])));  /* 00749224 MOVZX EDX,word ptr [EDX + ECX*0x1] */
    c->r[5] = rd32(c->r[3]);  /* 00749228 MOV EBP,dword ptr [EBX] */
    wr16((c->r[5] + c->r[2] * 2u), (uint16_t)((uint16_t)c->r[0]));  /* 0074922a MOV word ptr [EBP + EDX*0x2],AX */
    {   /* 0074922f INC EAX */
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
    {   /* 00749230 ADD ECX,0x2 */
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
    {   /* 00749233 CMP AX,SI */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x00749222u); }  /* 00749236 JB 0x749222 */
    c->eip = 0x749236u; recomp_jump(c, 0x749238u); return;
}
__attribute__((noinline)) void fn_00749238(X86 *RECOMP_CTX c) {
    {   /* 00749238 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00749239 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0074923a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0074923b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0074923c RET 0xc */
}
__attribute__((noinline)) void fn_00749240(X86 *RECOMP_CTX c) {
    {   /* 00749240 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749241 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00749242 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00749246 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749247 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00749248 MOV EDI,ECX */
    {   /* 0074924a CALL 0x6f1410 */
        c->r[4] -= 4; wr32(c->r[4], 0x74924fu);
        recomp_call(c, 0x6f1410u);
    }
    c->eip = 0x74924au; recomp_jump(c, 0x74924fu); return;
}
__attribute__((noinline)) void fn_0074924f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49504u);  /* 0074924f MOV EAX,dword ptr [0xb49504] */
    {   /* 00749254 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749255 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x74925au);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x749255u; recomp_jump(c, 0x74925au); return;
}
__attribute__((noinline)) void fn_0074925a(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0074925a MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0074925e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00749262 ADD ESP,0x4 */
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
    {   /* 00749265 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00749267 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x74926bu; recomp_jump(c, 0x74927bu); return; }  /* 0074926b JB 0x74927b */
    c->eip = 0x74926bu; recomp_jump(c, 0x74926du); return;
}
__attribute__((noinline)) void fn_0074926d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0074926d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00749271 ADD EDX,EBX */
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
    {   /* 00749273 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749274 MOV ECX,ESI */
    {   /* 00749276 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x74927bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x749276u; recomp_jump(c, 0x74927bu); return;
}
__attribute__((noinline)) void fn_0074927b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0074927b LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0074927f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749280 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749281 MOV ECX,ESI */
    {   /* 00749283 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749288u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x749283u; recomp_jump(c, 0x749288u); return;
}
__attribute__((noinline)) void fn_00749288(X86 *RECOMP_CTX c) {
    {   /* 00749288 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x8u))) & 0xffffu);  /* 0074928a MOV CX,word ptr [EDI + 0x8] */
    {   /* 0074928e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074928f PUSH 0xa3fe54 */
        uint32_t v_ = 0xa3fe54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749294 CALL 0x70c1e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749299u);
        recomp_call(c, 0x70c1e0u);
    }
    c->eip = 0x749294u; recomp_jump(c, 0x749299u); return;
}
__attribute__((noinline)) void fn_00749299(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00749299 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0074929d MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 007492a1 ADD ESP,0x8 */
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
    {   /* 007492a4 CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007492a6 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7492aau; recomp_jump(c, 0x7492bau); return; }  /* 007492aa JB 0x7492ba */
    c->eip = 0x7492aau; recomp_jump(c, 0x7492acu); return;
}
__attribute__((noinline)) void fn_007492ac(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007492ac MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 007492b0 ADD EAX,EBX */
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
    {   /* 007492b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007492b3 MOV ECX,ESI */
    {   /* 007492b5 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7492bau);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7492b5u; recomp_jump(c, 0x7492bau); return;
}
__attribute__((noinline)) void fn_007492ba(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 007492ba LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007492be PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007492bf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007492c0 MOV ECX,ESI */
    {   /* 007492c2 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7492c7u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7492c2u; recomp_jump(c, 0x7492c7u); return;
}
__attribute__((noinline)) void fn_007492c7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x1cu));  /* 007492c7 MOV EDX,dword ptr [EDI + 0x1c] */
    {   /* 007492ca PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007492cb PUSH 0xa3fe48 */
        uint32_t v_ = 0xa3fe48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007492d0 CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7492d5u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x7492d0u; recomp_jump(c, 0x7492d5u); return;
}
__attribute__((noinline)) void fn_007492d5(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007492d5 MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007492d9 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007492dd MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 007492e1 ADD ESP,0x8 */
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
    {   /* 007492e4 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7492e6u; recomp_jump(c, 0x7492f6u); return; }  /* 007492e6 JB 0x7492f6 */
    c->eip = 0x7492e6u; recomp_jump(c, 0x7492e8u); return;
}
__attribute__((noinline)) void fn_007492e8(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007492e8 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 007492ec ADD ECX,EBX */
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
    {   /* 007492ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007492ef MOV ECX,ESI */
    {   /* 007492f1 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7492f6u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7492f1u; recomp_jump(c, 0x7492f6u); return;
}
__attribute__((noinline)) void fn_007492f6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 007492f6 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 007492fa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007492fb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007492fc MOV ECX,ESI */
    {   /* 007492fe CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749303u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7492feu; recomp_jump(c, 0x749303u); return;
}
__attribute__((noinline)) void fn_00749303(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x20u));  /* 00749303 MOV EAX,dword ptr [EDI + 0x20] */
    {   /* 00749306 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749307 PUSH 0xa3fe3c */
        uint32_t v_ = 0xa3fe3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074930c CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749311u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x74930cu; recomp_jump(c, 0x749311u); return;
}
__attribute__((noinline)) void fn_00749311(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00749311 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00749315 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00749319 ADD ESP,0x8 */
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
    {   /* 0074931c CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0074931e MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x749322u; recomp_jump(c, 0x749332u); return; }  /* 00749322 JB 0x749332 */
    c->eip = 0x749322u; recomp_jump(c, 0x749324u); return;
}
__attribute__((noinline)) void fn_00749324(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00749324 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00749328 ADD EDX,EBX */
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
    {   /* 0074932a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0074932b MOV ECX,ESI */
    {   /* 0074932d CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x749332u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x74932du; recomp_jump(c, 0x749332u); return;
}
__attribute__((noinline)) void fn_00749332(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00749332 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00749336 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749337 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749338 MOV ECX,ESI */
    {   /* 0074933a CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74933fu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x74933au; recomp_jump(c, 0x74933fu); return;
}
__attribute__((noinline)) void fn_0074933f(X86 *RECOMP_CTX c) {
    {   /* 0074933f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x2cu))) & 0xffffu);  /* 00749341 MOV CX,word ptr [EDI + 0x2c] */
    {   /* 00749345 AND ECX,0xf000 */
        uint32_t r_ = (c->r[1] & 0xf000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074934b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074934c PUSH 0xa3fe24 */
        uint32_t v_ = 0xa3fe24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749351 CALL 0x70c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x749356u);
        recomp_call(c, 0x70c220u);
    }
    c->eip = 0x749351u; recomp_jump(c, 0x749356u); return;
}
__attribute__((noinline)) void fn_00749356(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00749356 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0074935a MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0074935e ADD ESP,0x8 */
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
    {   /* 00749361 CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00749363 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x749367u; recomp_jump(c, 0x749377u); return; }  /* 00749367 JB 0x749377 */
    c->eip = 0x749367u; recomp_jump(c, 0x749369u); return;
}
__attribute__((noinline)) void fn_00749369(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00749369 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0074936d ADD EAX,EBX */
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
    {   /* 0074936f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749370 MOV ECX,ESI */
    {   /* 00749372 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x749377u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x749372u; recomp_jump(c, 0x749377u); return;
}
__attribute__((noinline)) void fn_00749377(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00749377 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0074937b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074937c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0074937d MOV ECX,ESI */
    {   /* 0074937f CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749384u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x74937fu; recomp_jump(c, 0x749384u); return;
}
__attribute__((noinline)) void fn_00749384(X86 *RECOMP_CTX c) {
    {   /* 00749384 PUSH 0xa3fe18 */
        uint32_t v_ = 0xa3fe18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0xcu);  /* 00749389 LEA ECX,dword ptr [EDI + 0xc] */
    {   /* 0074938c CALL 0x749590 */
        c->r[4] -= 4; wr32(c->r[4], 0x749391u);
        recomp_call(c, 0x749590u);
    }
    c->eip = 0x74938cu; recomp_jump(c, 0x749391u); return;
}
__attribute__((noinline)) void fn_00749391(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00749391 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00749395 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00749399 CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0074939b MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x74939fu; recomp_jump(c, 0x7493afu); return; }  /* 0074939f JB 0x7493af */
    c->eip = 0x74939fu; recomp_jump(c, 0x7493a1u); return;
}
__attribute__((noinline)) void fn_007493a1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007493a1 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 007493a5 ADD EAX,EBX */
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
    {   /* 007493a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007493a8 MOV ECX,ESI */
    {   /* 007493aa CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7493afu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7493aau; recomp_jump(c, 0x7493afu); return;
}
__attribute__((noinline)) void fn_007493af(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 007493af LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007493b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007493b4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007493b5 MOV ECX,ESI */
    {   /* 007493b7 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7493bcu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7493b7u; recomp_jump(c, 0x7493bcu); return;
}
__attribute__((noinline)) void fn_007493bc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x24u));  /* 007493bc MOV EDX,dword ptr [EDI + 0x24] */
    {   /* 007493bf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007493c0 PUSH 0xa3fe0c */
        uint32_t v_ = 0xa3fe0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007493c5 CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7493cau);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x7493c5u; recomp_jump(c, 0x7493cau); return;
}
__attribute__((noinline)) void fn_007493ca(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007493ca MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007493ce MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007493d2 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 007493d6 ADD ESP,0x8 */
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
    {   /* 007493d9 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7493dbu; recomp_jump(c, 0x7493ebu); return; }  /* 007493db JB 0x7493eb */
    c->eip = 0x7493dbu; recomp_jump(c, 0x7493ddu); return;
}
__attribute__((noinline)) void fn_007493dd(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007493dd MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 007493e1 ADD ECX,EBX */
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
    {   /* 007493e3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007493e4 MOV ECX,ESI */
    {   /* 007493e6 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7493ebu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7493e6u; recomp_jump(c, 0x7493ebu); return;
}
__attribute__((noinline)) void fn_007493eb(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 007493eb LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 007493ef PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007493f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007493f1 MOV ECX,ESI */
    {   /* 007493f3 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7493f8u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7493f3u; recomp_jump(c, 0x7493f8u); return;
}
__attribute__((noinline)) void fn_007493f8(X86 *RECOMP_CTX c) {
    {   /* 007493f8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x2cu))) & 0xffu);  /* 007493fa MOV AL,byte ptr [EDI + 0x2c] */
    {   /* 007493fd AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00749400 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749401 PUSH 0xa3fdf8 */
        uint32_t v_ = 0xa3fdf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749406 CALL 0x70c1e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74940bu);
        recomp_call(c, 0x70c1e0u);
    }
    c->eip = 0x749406u; recomp_jump(c, 0x74940bu); return;
}
__attribute__((noinline)) void fn_0074940b(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0074940b MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0074940f MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00749413 ADD ESP,0x8 */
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
    {   /* 00749416 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00749418 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x74941cu; recomp_jump(c, 0x74942cu); return; }  /* 0074941c JB 0x74942c */
    c->eip = 0x74941cu; recomp_jump(c, 0x74941eu); return;
}
__attribute__((noinline)) void fn_0074941e(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0074941e MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00749422 ADD EDX,EBX */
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
    {   /* 00749424 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749425 MOV ECX,ESI */
    {   /* 00749427 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x74942cu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x749427u; recomp_jump(c, 0x74942cu); return;
}
__attribute__((noinline)) void fn_0074942c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0074942c LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00749430 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749431 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749432 MOV ECX,ESI */
    {   /* 00749434 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749439u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x749434u; recomp_jump(c, 0x749439u); return;
}
__attribute__((noinline)) void fn_00749439(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 00749439 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 0074943c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074943d PUSH 0xa3fdec */
        uint32_t v_ = 0xa3fdecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749442 CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749447u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x749442u; recomp_jump(c, 0x749447u); return;
}
__attribute__((noinline)) void fn_00749447(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00749447 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0074944b MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0074944f ADD ESP,0x8 */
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
    {   /* 00749452 CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00749454 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x749458u; recomp_jump(c, 0x749468u); return; }  /* 00749458 JB 0x749468 */
    c->eip = 0x749458u; recomp_jump(c, 0x74945au); return;
}
__attribute__((noinline)) void fn_0074945a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0074945a MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0074945e ADD EAX,EBX */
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
    {   /* 00749460 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749461 MOV ECX,ESI */
    {   /* 00749463 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x749468u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x749463u; recomp_jump(c, 0x749468u); return;
}
__attribute__((noinline)) void fn_00749468(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00749468 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0074946c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074946d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0074946e MOV ECX,ESI */
    {   /* 00749470 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749475u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x749470u; recomp_jump(c, 0x749475u); return;
}
__attribute__((noinline)) void fn_00749475(X86 *RECOMP_CTX c) {
    {   /* 00749475 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[7] + 0x2eu))) & 0xffffu);  /* 00749477 MOV DX,word ptr [EDI + 0x2e] */
    {   /* 0074947b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074947c PUSH 0xa3fddc */
        uint32_t v_ = 0xa3fddcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749481 CALL 0x70c1e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749486u);
        recomp_call(c, 0x70c1e0u);
    }
    c->eip = 0x749481u; recomp_jump(c, 0x749486u); return;
}
__attribute__((noinline)) void fn_00749486(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00749486 MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0074948a MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0074948e MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00749492 ADD ESP,0x8 */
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
    {   /* 00749495 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x749497u; recomp_jump(c, 0x7494a7u); return; }  /* 00749497 JB 0x7494a7 */
    c->eip = 0x749497u; recomp_jump(c, 0x749499u); return;
}
__attribute__((noinline)) void fn_00749499(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00749499 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 0074949d ADD ECX,EBX */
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
    {   /* 0074949f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007494a0 MOV ECX,ESI */
    {   /* 007494a2 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7494a7u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7494a2u; recomp_jump(c, 0x7494a7u); return;
}
__attribute__((noinline)) void fn_007494a7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 007494a7 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 007494ab PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007494ac PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007494ad MOV ECX,ESI */
    {   /* 007494af CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7494b4u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7494afu; recomp_jump(c, 0x7494b4u); return;
}
__attribute__((noinline)) void fn_007494b4(X86 *RECOMP_CTX c) {
    {   /* 007494b4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x30u))) & 0xffu);  /* 007494b6 MOV AL,byte ptr [EDI + 0x30] */
    {   /* 007494b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007494ba PUSH 0xa3fdcc */
        uint32_t v_ = 0xa3fdccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007494bf CALL 0x70c160 */
        c->r[4] -= 4; wr32(c->r[4], 0x7494c4u);
        recomp_call(c, 0x70c160u);
    }
    c->eip = 0x7494bfu; recomp_jump(c, 0x7494c4u); return;
}
__attribute__((noinline)) void fn_007494c4(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007494c4 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007494c8 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007494cc ADD ESP,0x8 */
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
    {   /* 007494cf CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007494d1 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7494d5u; recomp_jump(c, 0x7494e5u); return; }  /* 007494d5 JB 0x7494e5 */
    c->eip = 0x7494d5u; recomp_jump(c, 0x7494d7u); return;
}
__attribute__((noinline)) void fn_007494d7(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007494d7 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007494db ADD EDX,EBX */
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
    {   /* 007494dd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007494de MOV ECX,ESI */
    {   /* 007494e0 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7494e5u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7494e0u; recomp_jump(c, 0x7494e5u); return;
}
__attribute__((noinline)) void fn_007494e5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007494e5 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007494e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007494ea PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007494eb MOV ECX,ESI */
    {   /* 007494ed CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7494f2u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7494edu; recomp_jump(c, 0x7494f2u); return;
}
__attribute__((noinline)) void fn_007494f2(X86 *RECOMP_CTX c) {
    {   /* 007494f2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x31u))) & 0xffu);  /* 007494f4 MOV CL,byte ptr [EDI + 0x31] */
    {   /* 007494f7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007494f8 PUSH 0xa3fdb8 */
        uint32_t v_ = 0xa3fdb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007494fd CALL 0x70c160 */
        c->r[4] -= 4; wr32(c->r[4], 0x749502u);
        recomp_call(c, 0x70c160u);
    }
    c->eip = 0x7494fdu; recomp_jump(c, 0x749502u); return;
}
__attribute__((noinline)) void fn_00749502(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00749502 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00749506 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0074950a ADD ESP,0x8 */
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
    {   /* 0074950d CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0074950f MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x749513u; recomp_jump(c, 0x749523u); return; }  /* 00749513 JB 0x749523 */
    c->eip = 0x749513u; recomp_jump(c, 0x749515u); return;
}
__attribute__((noinline)) void fn_00749515(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00749515 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00749519 ADD EAX,EBX */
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
    {   /* 0074951b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0074951c MOV ECX,ESI */
    {   /* 0074951e CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x749523u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x74951eu; recomp_jump(c, 0x749523u); return;
}
__attribute__((noinline)) void fn_00749523(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00749523 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00749527 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749528 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749529 MOV ECX,ESI */
    {   /* 0074952b CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749530u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x74952bu; recomp_jump(c, 0x749530u); return;
}
__attribute__((noinline)) void fn_00749530(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x34u));  /* 00749530 MOV ECX,dword ptr [EDI + 0x34] */
    {   /* 00749533 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x749535u; recomp_jump(c, 0x749543u); return; }  /* 00749535 JE 0x749543 */
    c->eip = 0x749535u; recomp_jump(c, 0x749537u); return;
}
__attribute__((noinline)) void fn_00749537(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00749537 MOV EDX,dword ptr [ECX] */
    {   /* 00749539 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074953a CALL dword ptr [EDX + 0x30] */
        uint32_t t_ = rd32((c->r[2] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x74953du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x74953au; recomp_jump(c, 0x74953du); return;
}
__attribute__((noinline)) void fn_0074953d(X86 *RECOMP_CTX c) {
    {   /* 0074953d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0074953e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0074953f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00749540 RET 0x4 */
}
__attribute__((noinline)) void fn_00749543(X86 *RECOMP_CTX c) {
    {   /* 00749543 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749545 PUSH 0xa3fda0 */
        uint32_t v_ = 0xa3fda0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074954a CALL 0x70c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x74954fu);
        recomp_call(c, 0x70c220u);
    }
    c->eip = 0x74954au; recomp_jump(c, 0x74954fu); return;
}
__attribute__((noinline)) void fn_0074954f(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0074954f MOVZX EDI,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00749553 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00749557 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0074955b ADD ESP,0x8 */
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
    {   /* 0074955e CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x749560u; recomp_jump(c, 0x749570u); return; }  /* 00749560 JB 0x749570 */
    c->eip = 0x749560u; recomp_jump(c, 0x749562u); return;
}
__attribute__((noinline)) void fn_00749562(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00749562 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00749566 ADD ECX,EDI */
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
    {   /* 00749568 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749569 MOV ECX,ESI */
    {   /* 0074956b CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x749570u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x74956bu; recomp_jump(c, 0x749570u); return;
}
__attribute__((noinline)) void fn_00749570(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00749570 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00749574 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749575 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749576 MOV ECX,ESI */
    {   /* 00749578 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74957du);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x749578u; recomp_jump(c, 0x74957du); return;
}
__attribute__((noinline)) void fn_0074957d(X86 *RECOMP_CTX c) {
    {   /* 0074957d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0074957e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0074957f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00749580 RET 0x4 */
}
__attribute__((noinline)) void fn_00749590(X86 *RECOMP_CTX c) {
    {   /* 00749590 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749591 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 00749592 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 00749596 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[5];  /* 00749597 MOV EAX,EBP */
    {   /* 00749599 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0074959a MOV ESI,ECX */
    c->r[2] = (c->r[0] + 0x1u);  /* 0074959c LEA EDX,dword ptr [EAX + 0x1] */
    ;  /* 0074959f NOP */
    c->eip = 0x74959fu; recomp_jump(c, 0x7495a0u); return;
}
__attribute__((noinline)) void fn_007495a0(X86 *RECOMP_CTX c) {
L_007495a0: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 007495a0 MOV CL,byte ptr [EAX] */
    {   /* 007495a2 INC EAX */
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
    {   /* 007495a3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x007495a0u); }  /* 007495a5 JNE 0x7495a0 */
    c->eip = 0x7495a5u; recomp_jump(c, 0x7495a7u); return;
}
__attribute__((noinline)) void fn_007495a7(X86 *RECOMP_CTX c) {
    {   /* 007495a7 SUB EAX,EDX */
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
    c->r[7] = (c->r[0] + 0x41u);  /* 007495a9 LEA EDI,dword ptr [EAX + 0x41] */
    {   /* 007495ac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007495ad CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7495b2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7495adu; recomp_jump(c, 0x7495b2u); return;
}
__attribute__((noinline)) void fn_007495b2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 007495b2 FLD float ptr [ESI + 0xc] */
    {   /* 007495b5 SUB ESP,0x1c */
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
    {   /* 007495b8 FSTP double ptr [ESP + 0x18] */
        wrf64((c->r[4] + 0x18u), ST(c, 0));
        fdrop(c);
    }
    c->r[3] = c->r[0];  /* 007495bc MOV EBX,EAX */
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 007495be FLD float ptr [ESI + 0x8] */
    {   /* 007495c1 FSTP double ptr [ESP + 0x10] */
        wrf64((c->r[4] + 0x10u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 007495c5 FLD float ptr [ESI + 0x4] */
    {   /* 007495c8 FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[6]));  /* 007495cc FLD float ptr [ESI] */
    {   /* 007495ce FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 007495d1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007495d2 PUSH 0xa3fe74 */
        uint32_t v_ = 0xa3fe74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007495d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007495d8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007495d9 CALL 0x6a5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x7495deu);
        recomp_call(c, 0x6a5830u);
    }
    c->eip = 0x7495d9u; recomp_jump(c, 0x7495deu); return;
}
__attribute__((noinline)) void fn_007495de(X86 *RECOMP_CTX c) {
    {   /* 007495de ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007495e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007495e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007495e3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[3];  /* 007495e4 MOV EAX,EBX */
    {   /* 007495e6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007495e7 RET 0x4 */
}
__attribute__((noinline)) void fn_007495f0(X86 *RECOMP_CTX c) {
    {   /* 007495f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007495f1 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32(0xb54440u);  /* 007495f8 MOV EAX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 007495fd MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x19cu));  /* 00749600 MOV ECX,dword ptr [EAX + 0x19c] */
    {   /* 00749606 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 00749608 MOV dword ptr [ESP],EAX */
    if (!c->eflags_zf) { c->eip = 0x74960bu; recomp_jump(c, 0x749613u); return; }  /* 0074960b JNE 0x749613 */
    c->eip = 0x74960bu; recomp_jump(c, 0x74960du); return;
}
__attribute__((noinline)) void fn_0074960d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0074960d MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x74960du; recomp_jump(c, 0x749613u); return;
}
__attribute__((noinline)) void fn_00749613(X86 *RECOMP_CTX c) {
    {   /* 00749613 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749614 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 00749615 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 00749619 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074961a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0074961b MOV EDI,dword ptr [ESP + 0x20] */
    c->r[2] = c->r[5];  /* 0074961f MOV EDX,EBP */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[7]);  /* 00749621 IMUL EDX,EDI */
    {   /* 00749624 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749626 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749627 CALL 0x7452a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74962cu);
        recomp_call(c, 0x7452a0u);
    }
    c->eip = 0x749627u; recomp_jump(c, 0x74962cu); return;
}
__attribute__((noinline)) void fn_0074962c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 0074962c MOV ESI,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[6]);  /* 00749630 MOV ECX,dword ptr [ESI] */
    c->r[3] = c->r[0];  /* 00749632 MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00749634 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 00749637 IMUL EAX,EDI */
    {   /* 0074963a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074963b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074963c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074963d CALL 0x759080 */
        c->r[4] -= 4; wr32(c->r[4], 0x749642u);
        recomp_call(c, 0x759080u);
    }
    c->eip = 0x74963du; recomp_jump(c, 0x749642u); return;
}
__attribute__((noinline)) void fn_00749642(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00749642 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00749645 ADD ESP,0xc */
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
    {   /* 00749648 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x74964au; recomp_jump(c, 0x749673u); return; }  /* 0074964a JS 0x749673 */
    c->eip = 0x74964au; recomp_jump(c, 0x74964cu); return;
}
__attribute__((noinline)) void fn_0074964c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0074964c MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[2] + 0x19cu));  /* 00749650 MOV ECX,dword ptr [EDX + 0x19c] */
    {   /* 00749656 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749658u; recomp_jump(c, 0x749660u); return; }  /* 00749658 JNE 0x749660 */
    c->eip = 0x749658u; recomp_jump(c, 0x74965au); return;
}
__attribute__((noinline)) void fn_0074965a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 0074965a MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x74965au; recomp_jump(c, 0x749660u); return;
}
__attribute__((noinline)) void fn_00749660(X86 *RECOMP_CTX c) {
    {   /* 00749660 AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 00749665 IMUL EAX,EDI */
    {   /* 00749668 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074966a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 0074966b MOV EAX,dword ptr [ESI] */
    {   /* 0074966d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074966e CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x749673u);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x74966eu; recomp_jump(c, 0x749673u); return;
}
__attribute__((noinline)) void fn_00749673(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 00749673 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 00749676 AND ECX,0x40000000 */
        uint32_t r_ = (c->r[1] & 0x40000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074967c OR ECX,EBP */
        uint32_t r_ = (c->r[1] | c->r[5]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074967e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0074967f MOV dword ptr [ESI],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 00749681 MOV dword ptr [ESI + 0x8],ECX */
    {   /* 00749684 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00749685 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00749686 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00749687 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00749688 RET */
}
__attribute__((noinline)) void fn_00749690(X86 *RECOMP_CTX c) {
    {   /* 00749690 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749691 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749692 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00749693 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00749697 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0074969a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074969c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[0] + c->r[0]);  /* 0074969d LEA EBP,dword ptr [EAX + EAX*0x1] */
    if (!c->eflags_zf) { c->eip = 0x7496a0u; recomp_jump(c, 0x7496a7u); return; }  /* 007496a0 JNE 0x7496a7 */
    c->eip = 0x7496a0u; recomp_jump(c, 0x7496a2u); return;
}
__attribute__((noinline)) void fn_007496a2(X86 *RECOMP_CTX c) {
    c->r[5] = 0x1u;  /* 007496a2 MOV EBP,0x1 */
    c->eip = 0x7496a2u; recomp_jump(c, 0x7496a7u); return;
}
__attribute__((noinline)) void fn_007496a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007496a7 MOV ECX,dword ptr FS:[0x2c] */
    c->r[0] = rd32(0xb54440u);  /* 007496ae MOV EAX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 007496b3 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->r[1] = rd32((c->r[0] + 0x19cu));  /* 007496b6 MOV ECX,dword ptr [EAX + 0x19c] */
    {   /* 007496bc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007496be MOV dword ptr [ESP + 0x14],EAX */
    if (!c->eflags_zf) { c->eip = 0x7496c2u; recomp_jump(c, 0x7496cau); return; }  /* 007496c2 JNE 0x7496ca */
    c->eip = 0x7496c2u; recomp_jump(c, 0x7496c4u); return;
}
__attribute__((noinline)) void fn_007496c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 007496c4 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x7496c4u; recomp_jump(c, 0x7496cau); return;
}
__attribute__((noinline)) void fn_007496ca(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 007496ca MOV EDI,dword ptr [ESP + 0x18] */
    c->r[2] = c->r[5];  /* 007496ce MOV EDX,EBP */
    c->r[2] = imul2_32_f(c, c->r[2], c->r[7]);  /* 007496d0 IMUL EDX,EDI */
    {   /* 007496d3 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007496d5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007496d6 CALL 0x7452a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7496dbu);
        recomp_call(c, 0x7452a0u);
    }
    c->eip = 0x7496d6u; recomp_jump(c, 0x7496dbu); return;
}
__attribute__((noinline)) void fn_007496db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 007496db MOV ECX,dword ptr [ESI] */
    c->r[3] = c->r[0];  /* 007496dd MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007496df MOV EAX,dword ptr [ESI + 0x4] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 007496e2 IMUL EAX,EDI */
    {   /* 007496e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007496e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007496e7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007496e8 CALL 0x759080 */
        c->r[4] -= 4; wr32(c->r[4], 0x7496edu);
        recomp_call(c, 0x759080u);
    }
    c->eip = 0x7496e8u; recomp_jump(c, 0x7496edu); return;
}
__attribute__((noinline)) void fn_007496ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 007496ed MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 007496f0 ADD ESP,0xc */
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
    {   /* 007496f3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf) { c->eip = 0x7496f5u; recomp_jump(c, 0x74971eu); return; }  /* 007496f5 JS 0x74971e */
    c->eip = 0x7496f5u; recomp_jump(c, 0x7496f7u); return;
}
__attribute__((noinline)) void fn_007496f7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007496f7 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[2] + 0x19cu));  /* 007496fb MOV ECX,dword ptr [EDX + 0x19c] */
    {   /* 00749701 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749703u; recomp_jump(c, 0x74970bu); return; }  /* 00749703 JNE 0x74970b */
    c->eip = 0x749703u; recomp_jump(c, 0x749705u); return;
}
__attribute__((noinline)) void fn_00749705(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4946cu);  /* 00749705 MOV ECX,dword ptr [0xb4946c] */
    c->eip = 0x749705u; recomp_jump(c, 0x74970bu); return;
}
__attribute__((noinline)) void fn_0074970b(X86 *RECOMP_CTX c) {
    {   /* 0074970b AND EAX,0x3fffffff */
        uint32_t r_ = (c->r[0] & 0x3fffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 00749710 IMUL EAX,EDI */
    {   /* 00749713 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749715 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 00749716 MOV EAX,dword ptr [ESI] */
    {   /* 00749718 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749719 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x74971eu);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x749719u; recomp_jump(c, 0x74971eu); return;
}
__attribute__((noinline)) void fn_0074971e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0074971e MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 00749721 AND ECX,0x40000000 */
        uint32_t r_ = (c->r[1] & 0x40000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00749727 OR ECX,EBP */
        uint32_t r_ = (c->r[1] | c->r[5]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00749729 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0074972a MOV dword ptr [ESI],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0074972c MOV dword ptr [ESI + 0x8],ECX */
    {   /* 0074972f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00749730 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00749731 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00749732 RET */
}
__attribute__((noinline)) void fn_00749740(X86 *RECOMP_CTX c) {
    {   /* 00749740 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 00749741 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 00749745 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00749747 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749748 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00749749 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0074974d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x74974eu; recomp_jump(c, 0x749760u); return; }  /* 0074974e JE 0x749760 */
    c->eip = 0x74974eu; recomp_jump(c, 0x749750u); return;
}
__attribute__((noinline)) void fn_00749750(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 00749750 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 00749754 CMP dword ptr [ESI + 0x4],EDI */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x749757u; recomp_jump(c, 0x749760u); return; }  /* 00749757 JGE 0x749760 */
    c->eip = 0x749757u; recomp_jump(c, 0x749759u); return;
}
__attribute__((noinline)) void fn_00749759(X86 *RECOMP_CTX c) {
    c->r[5] = 0x80000000u;  /* 00749759 MOV EBP,0x80000000 */
    c->eip = 0x74975eu; recomp_jump(c, 0x74979eu); return;  /* 0074975e JMP 0x74979e */
}
__attribute__((noinline)) void fn_00749760(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->fs_base + 0x2cu));  /* 00749760 MOV EAX,dword ptr FS:[0x2c] */
    c->r[1] = rd32(0xb54440u);  /* 00749766 MOV ECX,dword ptr [0xb54440] */
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0074976c MOV EDI,dword ptr [ESI + 0x8] */
    c->r[2] = rd32((c->r[0] + c->r[1] * 4u));  /* 0074976f MOV EDX,dword ptr [EAX + ECX*0x4] */
    c->r[0] = rd32((c->r[2] + 0x19cu));  /* 00749772 MOV EAX,dword ptr [EDX + 0x19c] */
    c->r[7] = sar32_f(c, c->r[7], 0x1u);  /* 00749778 SAR EDI,0x1 */
    {   /* 0074977a AND EDI,0x1fffffff */
        uint32_t r_ = (c->r[7] & 0x1fffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00749780 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749782u; recomp_jump(c, 0x749789u); return; }  /* 00749782 JNE 0x749789 */
    c->eip = 0x749782u; recomp_jump(c, 0x749784u); return;
}
__attribute__((noinline)) void fn_00749784(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4946cu);  /* 00749784 MOV EAX,dword ptr [0xb4946c] */
    c->eip = 0x749784u; recomp_jump(c, 0x749789u); return;
}
__attribute__((noinline)) void fn_00749789(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00749789 MOV ECX,EDI */
    c->r[1] = imul2_32_f(c, c->r[1], rd32((c->r[4] + 0x18u)));  /* 0074978b IMUL ECX,dword ptr [ESP + 0x18] */
    {   /* 00749790 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749792 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00749793 MOV ECX,EAX */
    {   /* 00749795 CALL 0x7452a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74979au);
        recomp_call(c, 0x7452a0u);
    }
    c->eip = 0x749795u; recomp_jump(c, 0x74979au); return;
}
__attribute__((noinline)) void fn_0074979a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0074979a MOV EBX,EAX */
    {   /* 0074979c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x74979cu; recomp_jump(c, 0x74979eu); return;
}
__attribute__((noinline)) void fn_0074979e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0074979e MOV EDX,dword ptr [ESI + 0x4] */
    c->r[2] = imul2_32_f(c, c->r[2], rd32((c->r[4] + 0x18u)));  /* 007497a1 IMUL EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[6]);  /* 007497a6 MOV EAX,dword ptr [ESI] */
    {   /* 007497a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007497a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007497aa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007497ab CALL 0x759080 */
        c->r[4] -= 4; wr32(c->r[4], 0x7497b0u);
        recomp_call(c, 0x759080u);
    }
    c->eip = 0x7497abu; recomp_jump(c, 0x7497b0u); return;
}
__attribute__((noinline)) void fn_007497b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->fs_base + 0x2cu));  /* 007497b0 MOV ECX,dword ptr FS:[0x2c] */
    c->r[2] = rd32(0xb54440u);  /* 007497b7 MOV EDX,dword ptr [0xb54440] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 4u));  /* 007497bd MOV EAX,dword ptr [ECX + EDX*0x4] */
    c->r[0] = rd32((c->r[0] + 0x19cu));  /* 007497c0 MOV EAX,dword ptr [EAX + 0x19c] */
    {   /* 007497c6 ADD ESP,0xc */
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
    {   /* 007497c9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7497cbu; recomp_jump(c, 0x7497d2u); return; }  /* 007497cb JNE 0x7497d2 */
    c->eip = 0x7497cbu; recomp_jump(c, 0x7497cdu); return;
}
__attribute__((noinline)) void fn_007497cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4946cu);  /* 007497cd MOV EAX,dword ptr [0xb4946c] */
    c->eip = 0x7497cdu; recomp_jump(c, 0x7497d2u); return;
}
__attribute__((noinline)) void fn_007497d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007497d2 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 007497d5 MOV EDX,dword ptr [ESI] */
    {   /* 007497d7 AND ECX,0x3fffffff */
        uint32_t r_ = (c->r[1] & 0x3fffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = imul2_32_f(c, c->r[1], rd32((c->r[4] + 0x18u)));  /* 007497dd IMUL ECX,dword ptr [ESP + 0x18] */
    {   /* 007497e2 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007497e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007497e5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 007497e6 MOV ECX,EAX */
    {   /* 007497e8 CALL 0x745310 */
        c->r[4] -= 4; wr32(c->r[4], 0x7497edu);
        recomp_call(c, 0x745310u);
    }
    c->eip = 0x7497e8u; recomp_jump(c, 0x7497edu); return;
}
__attribute__((noinline)) void fn_007497ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 007497ed MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 007497f0 AND EAX,0x40000000 */
        uint32_t r_ = (c->r[0] & 0x40000000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007497f5 OR EAX,EBP */
        uint32_t r_ = (c->r[0] | c->r[5]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007497f7 OR EAX,EDI */
        uint32_t r_ = (c->r[0] | c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007497f9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 007497fa MOV dword ptr [ESI],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 007497fc MOV dword ptr [ESI + 0x8],EAX */
    {   /* 007497ff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00749800 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00749801 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00749802 RET */
}
__attribute__((noinline)) void fn_00749810(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00749810 MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[2] + 0xcu)));  /* 00749814 FLD float ptr [EDX + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 00749817 FLD float ptr [ECX + 0xc] */
    {   /* 0074981a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0074981c FNSTSW AX */
    {   /* 0074981e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749821u; recomp_jump(c, 0x749856u); return; }  /* 00749821 JP 0x749856 */
    c->eip = 0x749821u; recomp_jump(c, 0x749823u); return;
}
__attribute__((noinline)) void fn_00749823(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[2]));  /* 00749823 FLD float ptr [EDX] */
    fpush(c, (double)rdf32(c->r[1]));  /* 00749825 FLD float ptr [ECX] */
    {   /* 00749827 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749829 FNSTSW AX */
    {   /* 0074982b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x74982eu; recomp_jump(c, 0x749856u); return; }  /* 0074982e JP 0x749856 */
    c->eip = 0x74982eu; recomp_jump(c, 0x749830u); return;
}
__attribute__((noinline)) void fn_00749830(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 00749830 FLD float ptr [EDX + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 00749833 FLD float ptr [ECX + 0x4] */
    {   /* 00749836 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749838 FNSTSW AX */
    {   /* 0074983a TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x74983du; recomp_jump(c, 0x749856u); return; }  /* 0074983d JP 0x749856 */
    c->eip = 0x74983du; recomp_jump(c, 0x74983fu); return;
}
__attribute__((noinline)) void fn_0074983f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 0074983f FLD float ptr [EDX + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 00749842 FLD float ptr [ECX + 0x8] */
    {   /* 00749845 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749847 FNSTSW AX */
    {   /* 00749849 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x74984cu; recomp_jump(c, 0x749856u); return; }  /* 0074984c JP 0x749856 */
    c->eip = 0x74984cu; recomp_jump(c, 0x74984eu); return;
}
__attribute__((noinline)) void fn_0074984e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0074984e MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00749853 RET 0x4 */
}
__attribute__((noinline)) void fn_00749856(X86 *RECOMP_CTX c) {
    {   /* 00749856 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00749858 RET 0x4 */
}
__attribute__((noinline)) void fn_00749860(X86 *RECOMP_CTX c) {
    {   /* 00749860 SUB ESP,0x24 */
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
    {   /* 00749863 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 00749864 MOV EBX,dword ptr [ESP + 0x2c] */
    {   /* 00749868 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x74986au; recomp_jump(c, 0x749896u); return; }  /* 0074986a JG 0x749896 */
    c->eip = 0x74986au; recomp_jump(c, 0x74986cu); return;
}
__attribute__((noinline)) void fn_0074986c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb482d0u);  /* 0074986c MOV EDX,dword ptr [0xb482d0] */
    c->r[0] = c->r[1];  /* 00749872 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 00749874 MOV dword ptr [EAX],EDX */
    c->r[2] = rd32(0xb482d4u);  /* 00749876 MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0074987c MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32(0xb482d8u);  /* 0074987f MOV EDX,dword ptr [0xb482d8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 00749885 MOV dword ptr [EAX + 0x8],EDX */
    wr32((c->r[1] + 0xcu), (uint32_t)(0x0u));  /* 00749888 MOV dword ptr [ECX + 0xc],0x0 */
    {   /* 0074988f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00749890 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00749893 RET 0x8 */
}
__attribute__((noinline)) void fn_00749896(X86 *RECOMP_CTX c) {
    {   /* 00749896 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 00749897 MOV EBP,dword ptr [ESP + 0x34] */
    c->r[0] = c->r[5];  /* 0074989b MOV EAX,EBP */
    c->r[2] = rd32(c->r[0]);  /* 0074989d MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0074989f MOV dword ptr [ESP + 0x8],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 007498a3 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007498a6 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 007498a9 MOV dword ptr [ESP + 0xc],EDX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007498ad MOV dword ptr [ESP + 0x10],EAX */
    c->r[2] = c->r[5];  /* 007498b1 MOV EDX,EBP */
    c->r[0] = rd32(c->r[2]);  /* 007498b3 MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 007498b5 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 007498b9 MOV EAX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 007498bc MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007498bf MOV dword ptr [ESP + 0x18],EAX */
    {   /* 007498c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0xffffffffu);  /* 007498c4 LEA EAX,dword ptr [EBX + -0x1] */
    {   /* 007498c7 CMP EAX,0x4 */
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
    {   /* 007498ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 007498cb MOV dword ptr [ESP + 0x24],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 007498cf FLD float ptr [ESP + 0x24] */
    c->r[7] = 0x1u;  /* 007498d3 MOV EDI,0x1 */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7498d8u; recomp_jump(c, 0x749ad6u); return; }  /* 007498d8 JL 0x749ad6 */
    c->eip = 0x7498d8u; recomp_jump(c, 0x7498deu); return;
}
__attribute__((noinline)) void fn_007498de(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0xfffffffbu);  /* 007498de LEA ESI,dword ptr [EBX + -0x5] */
    c->r[6] = shr32_f(c, c->r[6], 0x2u);  /* 007498e1 SHR ESI,0x2 */
    {   /* 007498e4 INC ESI */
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
    c->r[2] = (c->r[5] + 0x14u);  /* 007498e5 LEA EDX,dword ptr [EBP + 0x14] */
    c->r[7] = (c->r[6] * 4u + 0x1u);  /* 007498e8 LEA EDI,dword ptr [ESI*0x4 + 0x1] */
    ;  /* 007498ef NOP */
    c->eip = 0x7498efu; recomp_jump(c, 0x7498f0u); return;
}
__attribute__((noinline)) void fn_007498f0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 007498f0 FLD float ptr [ESP + 0x10] */
    {   /* 007498f4 FCOMP float ptr [EDX + -0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xfffffff8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007498f7 FNSTSW AX */
    {   /* 007498f9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7498fcu; recomp_jump(c, 0x749905u); return; }  /* 007498fc JNE 0x749905 */
    c->eip = 0x7498fcu; recomp_jump(c, 0x7498feu); return;
}
__attribute__((noinline)) void fn_007498fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0xfffffff8u));  /* 007498fe MOV EAX,dword ptr [EDX + -0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00749901 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x749901u; recomp_jump(c, 0x749905u); return;
}
__attribute__((noinline)) void fn_00749905(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00749905 FLD float ptr [ESP + 0x14] */
    {   /* 00749909 FCOMP float ptr [EDX + -0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xfffffffcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0074990c FNSTSW AX */
    {   /* 0074990e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749911u; recomp_jump(c, 0x74991au); return; }  /* 00749911 JNE 0x74991a */
    c->eip = 0x749911u; recomp_jump(c, 0x749913u); return;
}
__attribute__((noinline)) void fn_00749913(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0xfffffffcu));  /* 00749913 MOV EAX,dword ptr [EDX + -0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00749916 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x749916u; recomp_jump(c, 0x74991au); return;
}
__attribute__((noinline)) void fn_0074991a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0074991a FLD float ptr [ESP + 0x18] */
    {   /* 0074991e FCOMP float ptr [EDX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[2]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749920 FNSTSW AX */
    {   /* 00749922 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749925u; recomp_jump(c, 0x74992du); return; }  /* 00749925 JNE 0x74992d */
    c->eip = 0x749925u; recomp_jump(c, 0x749927u); return;
}
__attribute__((noinline)) void fn_00749927(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[2]);  /* 00749927 MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00749929 MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x749929u; recomp_jump(c, 0x74992du); return;
}
__attribute__((noinline)) void fn_0074992d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0074992d FLD float ptr [ESP + 0x1c] */
    {   /* 00749931 FCOMP float ptr [EDX + -0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xfffffff8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749934 FNSTSW AX */
    {   /* 00749936 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749939u; recomp_jump(c, 0x749942u); return; }  /* 00749939 JP 0x749942 */
    c->eip = 0x749939u; recomp_jump(c, 0x74993bu); return;
}
__attribute__((noinline)) void fn_0074993b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0xfffffff8u));  /* 0074993b MOV EAX,dword ptr [EDX + -0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0074993e MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x74993eu; recomp_jump(c, 0x749942u); return;
}
__attribute__((noinline)) void fn_00749942(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 00749942 FLD float ptr [ESP + 0x20] */
    {   /* 00749946 FCOMP float ptr [EDX + -0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xfffffffcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749949 FNSTSW AX */
    {   /* 0074994b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x74994eu; recomp_jump(c, 0x749957u); return; }  /* 0074994e JP 0x749957 */
    c->eip = 0x74994eu; recomp_jump(c, 0x749950u); return;
}
__attribute__((noinline)) void fn_00749950(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0xfffffffcu));  /* 00749950 MOV EAX,dword ptr [EDX + -0x4] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00749953 MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x749953u; recomp_jump(c, 0x749957u); return;
}
__attribute__((noinline)) void fn_00749957(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(c->r[2]));  /* 00749957 FCOM float ptr [EDX] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749959 FNSTSW AX */
    {   /* 0074995b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x74995eu; recomp_jump(c, 0x749964u); return; }  /* 0074995e JP 0x749964 */
    c->eip = 0x74995eu; recomp_jump(c, 0x749960u); return;
}
__attribute__((noinline)) void fn_00749960(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749960 FSTP ST0 */
    fpush(c, (double)rdf32(c->r[2]));  /* 00749962 FLD float ptr [EDX] */
    c->eip = 0x749962u; recomp_jump(c, 0x749964u); return;
}
__attribute__((noinline)) void fn_00749964(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00749964 FLD float ptr [ESP + 0x10] */
    {   /* 00749968 FCOMP float ptr [EDX + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0074996b FNSTSW AX */
    {   /* 0074996d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749970u; recomp_jump(c, 0x749979u); return; }  /* 00749970 JNE 0x749979 */
    c->eip = 0x749970u; recomp_jump(c, 0x749972u); return;
}
__attribute__((noinline)) void fn_00749972(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 00749972 MOV EAX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00749975 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x749975u; recomp_jump(c, 0x749979u); return;
}
__attribute__((noinline)) void fn_00749979(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00749979 FLD float ptr [ESP + 0x14] */
    {   /* 0074997d FCOMP float ptr [EDX + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749980 FNSTSW AX */
    {   /* 00749982 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749985u; recomp_jump(c, 0x74998eu); return; }  /* 00749985 JNE 0x74998e */
    c->eip = 0x749985u; recomp_jump(c, 0x749987u); return;
}
__attribute__((noinline)) void fn_00749987(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 00749987 MOV EAX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0074998a MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x74998au; recomp_jump(c, 0x74998eu); return;
}
__attribute__((noinline)) void fn_0074998e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0074998e FLD float ptr [ESP + 0x18] */
    {   /* 00749992 FCOMP float ptr [EDX + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749995 FNSTSW AX */
    {   /* 00749997 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74999au; recomp_jump(c, 0x7499a3u); return; }  /* 0074999a JNE 0x7499a3 */
    c->eip = 0x74999au; recomp_jump(c, 0x74999cu); return;
}
__attribute__((noinline)) void fn_0074999c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 0074999c MOV EAX,dword ptr [EDX + 0xc] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0074999f MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x74999fu; recomp_jump(c, 0x7499a3u); return;
}
__attribute__((noinline)) void fn_007499a3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007499a3 FLD float ptr [ESP + 0x1c] */
    {   /* 007499a7 FCOMP float ptr [EDX + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007499aa FNSTSW AX */
    {   /* 007499ac TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7499afu; recomp_jump(c, 0x7499b8u); return; }  /* 007499af JP 0x7499b8 */
    c->eip = 0x7499afu; recomp_jump(c, 0x7499b1u); return;
}
__attribute__((noinline)) void fn_007499b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 007499b1 MOV EAX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 007499b4 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x7499b4u; recomp_jump(c, 0x7499b8u); return;
}
__attribute__((noinline)) void fn_007499b8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 007499b8 FLD float ptr [ESP + 0x20] */
    {   /* 007499bc FCOMP float ptr [EDX + 0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007499bf FNSTSW AX */
    {   /* 007499c1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7499c4u; recomp_jump(c, 0x7499cdu); return; }  /* 007499c4 JP 0x7499cd */
    c->eip = 0x7499c4u; recomp_jump(c, 0x7499c6u); return;
}
__attribute__((noinline)) void fn_007499c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 007499c6 MOV EAX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 007499c9 MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x7499c9u; recomp_jump(c, 0x7499cdu); return;
}
__attribute__((noinline)) void fn_007499cd(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xcu)));  /* 007499cd FCOM float ptr [EDX + 0xc] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007499d0 FNSTSW AX */
    {   /* 007499d2 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7499d5u; recomp_jump(c, 0x7499dcu); return; }  /* 007499d5 JP 0x7499dc */
    c->eip = 0x7499d5u; recomp_jump(c, 0x7499d7u); return;
}
__attribute__((noinline)) void fn_007499d7(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 007499d7 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[2] + 0xcu)));  /* 007499d9 FLD float ptr [EDX + 0xc] */
    c->eip = 0x7499d9u; recomp_jump(c, 0x7499dcu); return;
}
__attribute__((noinline)) void fn_007499dc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 007499dc FLD float ptr [ESP + 0x10] */
    {   /* 007499e0 FCOMP float ptr [EDX + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007499e3 FNSTSW AX */
    {   /* 007499e5 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7499e8u; recomp_jump(c, 0x7499f1u); return; }  /* 007499e8 JNE 0x7499f1 */
    c->eip = 0x7499e8u; recomp_jump(c, 0x7499eau); return;
}
__attribute__((noinline)) void fn_007499ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x10u));  /* 007499ea MOV EAX,dword ptr [EDX + 0x10] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007499ed MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x7499edu; recomp_jump(c, 0x7499f1u); return;
}
__attribute__((noinline)) void fn_007499f1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007499f1 FLD float ptr [ESP + 0x14] */
    {   /* 007499f5 FCOMP float ptr [EDX + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007499f8 FNSTSW AX */
    {   /* 007499fa TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7499fdu; recomp_jump(c, 0x749a06u); return; }  /* 007499fd JNE 0x749a06 */
    c->eip = 0x7499fdu; recomp_jump(c, 0x7499ffu); return;
}
__attribute__((noinline)) void fn_007499ff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x14u));  /* 007499ff MOV EAX,dword ptr [EDX + 0x14] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00749a02 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x749a02u; recomp_jump(c, 0x749a06u); return;
}
__attribute__((noinline)) void fn_00749a06(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00749a06 FLD float ptr [ESP + 0x18] */
    {   /* 00749a0a FCOMP float ptr [EDX + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749a0d FNSTSW AX */
    {   /* 00749a0f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749a12u; recomp_jump(c, 0x749a1bu); return; }  /* 00749a12 JNE 0x749a1b */
    c->eip = 0x749a12u; recomp_jump(c, 0x749a14u); return;
}
__attribute__((noinline)) void fn_00749a14(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x18u));  /* 00749a14 MOV EAX,dword ptr [EDX + 0x18] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00749a17 MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x749a17u; recomp_jump(c, 0x749a1bu); return;
}
__attribute__((noinline)) void fn_00749a1b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00749a1b FLD float ptr [ESP + 0x1c] */
    {   /* 00749a1f FCOMP float ptr [EDX + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749a22 FNSTSW AX */
    {   /* 00749a24 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749a27u; recomp_jump(c, 0x749a30u); return; }  /* 00749a27 JP 0x749a30 */
    c->eip = 0x749a27u; recomp_jump(c, 0x749a29u); return;
}
__attribute__((noinline)) void fn_00749a29(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x10u));  /* 00749a29 MOV EAX,dword ptr [EDX + 0x10] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00749a2c MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x749a2cu; recomp_jump(c, 0x749a30u); return;
}
__attribute__((noinline)) void fn_00749a30(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 00749a30 FLD float ptr [ESP + 0x20] */
    {   /* 00749a34 FCOMP float ptr [EDX + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749a37 FNSTSW AX */
    {   /* 00749a39 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749a3cu; recomp_jump(c, 0x749a45u); return; }  /* 00749a3c JP 0x749a45 */
    c->eip = 0x749a3cu; recomp_jump(c, 0x749a3eu); return;
}
__attribute__((noinline)) void fn_00749a3e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x14u));  /* 00749a3e MOV EAX,dword ptr [EDX + 0x14] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00749a41 MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x749a41u; recomp_jump(c, 0x749a45u); return;
}
__attribute__((noinline)) void fn_00749a45(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x18u)));  /* 00749a45 FCOM float ptr [EDX + 0x18] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749a48 FNSTSW AX */
    {   /* 00749a4a TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749a4du; recomp_jump(c, 0x749a54u); return; }  /* 00749a4d JP 0x749a54 */
    c->eip = 0x749a4du; recomp_jump(c, 0x749a4fu); return;
}
__attribute__((noinline)) void fn_00749a4f(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749a4f FSTP ST0 */
    fpush(c, (double)rdf32((c->r[2] + 0x18u)));  /* 00749a51 FLD float ptr [EDX + 0x18] */
    c->eip = 0x749a51u; recomp_jump(c, 0x749a54u); return;
}
__attribute__((noinline)) void fn_00749a54(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00749a54 FLD float ptr [ESP + 0x10] */
    {   /* 00749a58 FCOMP float ptr [EDX + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749a5b FNSTSW AX */
    {   /* 00749a5d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749a60u; recomp_jump(c, 0x749a69u); return; }  /* 00749a60 JNE 0x749a69 */
    c->eip = 0x749a60u; recomp_jump(c, 0x749a62u); return;
}
__attribute__((noinline)) void fn_00749a62(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x1cu));  /* 00749a62 MOV EAX,dword ptr [EDX + 0x1c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00749a65 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x749a65u; recomp_jump(c, 0x749a69u); return;
}
__attribute__((noinline)) void fn_00749a69(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00749a69 FLD float ptr [ESP + 0x14] */
    {   /* 00749a6d FCOMP float ptr [EDX + 0x20] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x20u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749a70 FNSTSW AX */
    {   /* 00749a72 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749a75u; recomp_jump(c, 0x749a7eu); return; }  /* 00749a75 JNE 0x749a7e */
    c->eip = 0x749a75u; recomp_jump(c, 0x749a77u); return;
}
__attribute__((noinline)) void fn_00749a77(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x20u));  /* 00749a77 MOV EAX,dword ptr [EDX + 0x20] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00749a7a MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x749a7au; recomp_jump(c, 0x749a7eu); return;
}
__attribute__((noinline)) void fn_00749a7e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00749a7e FLD float ptr [ESP + 0x18] */
    {   /* 00749a82 FCOMP float ptr [EDX + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749a85 FNSTSW AX */
    {   /* 00749a87 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749a8au; recomp_jump(c, 0x749a93u); return; }  /* 00749a8a JNE 0x749a93 */
    c->eip = 0x749a8au; recomp_jump(c, 0x749a8cu); return;
}
__attribute__((noinline)) void fn_00749a8c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x24u));  /* 00749a8c MOV EAX,dword ptr [EDX + 0x24] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00749a8f MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x749a8fu; recomp_jump(c, 0x749a93u); return;
}
__attribute__((noinline)) void fn_00749a93(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00749a93 FLD float ptr [ESP + 0x1c] */
    {   /* 00749a97 FCOMP float ptr [EDX + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749a9a FNSTSW AX */
    {   /* 00749a9c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749a9fu; recomp_jump(c, 0x749aa8u); return; }  /* 00749a9f JP 0x749aa8 */
    c->eip = 0x749a9fu; recomp_jump(c, 0x749aa1u); return;
}
__attribute__((noinline)) void fn_00749aa1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x1cu));  /* 00749aa1 MOV EAX,dword ptr [EDX + 0x1c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00749aa4 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x749aa4u; recomp_jump(c, 0x749aa8u); return;
}
__attribute__((noinline)) void fn_00749aa8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 00749aa8 FLD float ptr [ESP + 0x20] */
    {   /* 00749aac FCOMP float ptr [EDX + 0x20] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x20u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749aaf FNSTSW AX */
    {   /* 00749ab1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749ab4u; recomp_jump(c, 0x749abdu); return; }  /* 00749ab4 JP 0x749abd */
    c->eip = 0x749ab4u; recomp_jump(c, 0x749ab6u); return;
}
__attribute__((noinline)) void fn_00749ab6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x20u));  /* 00749ab6 MOV EAX,dword ptr [EDX + 0x20] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00749ab9 MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x749ab9u; recomp_jump(c, 0x749abdu); return;
}
__attribute__((noinline)) void fn_00749abd(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0x24u)));  /* 00749abd FCOM float ptr [EDX + 0x24] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749ac0 FNSTSW AX */
    {   /* 00749ac2 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749ac5u; recomp_jump(c, 0x749accu); return; }  /* 00749ac5 JP 0x749acc */
    c->eip = 0x749ac5u; recomp_jump(c, 0x749ac7u); return;
}
__attribute__((noinline)) void fn_00749ac7(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749ac7 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[2] + 0x24u)));  /* 00749ac9 FLD float ptr [EDX + 0x24] */
    c->eip = 0x749ac9u; recomp_jump(c, 0x749accu); return;
}
__attribute__((noinline)) void fn_00749acc(X86 *RECOMP_CTX c) {
    {   /* 00749acc ADD EDX,0x30 */
        uint32_t a_ = c->r[2], b_ = 0x30u;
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
    {   /* 00749acf DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x749ad0u; recomp_jump(c, 0x7498f0u); return; }  /* 00749ad0 JNE 0x7498f0 */
    c->eip = 0x749ad0u; recomp_jump(c, 0x749ad6u); return;
}
__attribute__((noinline)) void fn_00749ad6(X86 *RECOMP_CTX c) {
    {   /* 00749ad6 CMP EDI,EBX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x749ad8u; recomp_jump(c, 0x749b6au); return; }  /* 00749ad8 JGE 0x749b6a */
    c->eip = 0x749ad8u; recomp_jump(c, 0x749adeu); return;
}
__attribute__((noinline)) void fn_00749ade(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + c->r[7] * 2u);  /* 00749ade LEA EDX,dword ptr [EDI + EDI*0x2] */
    c->r[6] = c->r[3];  /* 00749ae1 MOV ESI,EBX */
    c->r[2] = (c->r[5] + c->r[2] * 4u + 0x8u);  /* 00749ae3 LEA EDX,dword ptr [EBP + EDX*0x4 + 0x8] */
    {   /* 00749ae7 SUB ESI,EDI */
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
    c->r[4] = c->r[4];  /* 00749ae9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x749ae9u; recomp_jump(c, 0x749af0u); return;
}
__attribute__((noinline)) void fn_00749af0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00749af0 FLD float ptr [ESP + 0x10] */
    {   /* 00749af4 FCOMP float ptr [EDX + -0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xfffffff8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749af7 FNSTSW AX */
    {   /* 00749af9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749afcu; recomp_jump(c, 0x749b05u); return; }  /* 00749afc JNE 0x749b05 */
    c->eip = 0x749afcu; recomp_jump(c, 0x749afeu); return;
}
__attribute__((noinline)) void fn_00749afe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0xfffffff8u));  /* 00749afe MOV EAX,dword ptr [EDX + -0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00749b01 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x749b01u; recomp_jump(c, 0x749b05u); return;
}
__attribute__((noinline)) void fn_00749b05(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00749b05 FLD float ptr [ESP + 0x14] */
    {   /* 00749b09 FCOMP float ptr [EDX + -0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xfffffffcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749b0c FNSTSW AX */
    {   /* 00749b0e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749b11u; recomp_jump(c, 0x749b1au); return; }  /* 00749b11 JNE 0x749b1a */
    c->eip = 0x749b11u; recomp_jump(c, 0x749b13u); return;
}
__attribute__((noinline)) void fn_00749b13(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0xfffffffcu));  /* 00749b13 MOV EAX,dword ptr [EDX + -0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00749b16 MOV dword ptr [ESP + 0x14],EAX */
    c->eip = 0x749b16u; recomp_jump(c, 0x749b1au); return;
}
__attribute__((noinline)) void fn_00749b1a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 00749b1a FLD float ptr [ESP + 0x18] */
    {   /* 00749b1e FCOMP float ptr [EDX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[2]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749b20 FNSTSW AX */
    {   /* 00749b22 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749b25u; recomp_jump(c, 0x749b2du); return; }  /* 00749b25 JNE 0x749b2d */
    c->eip = 0x749b25u; recomp_jump(c, 0x749b27u); return;
}
__attribute__((noinline)) void fn_00749b27(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[2]);  /* 00749b27 MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00749b29 MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x749b29u; recomp_jump(c, 0x749b2du); return;
}
__attribute__((noinline)) void fn_00749b2d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00749b2d FLD float ptr [ESP + 0x1c] */
    {   /* 00749b31 FCOMP float ptr [EDX + -0x8] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xfffffff8u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749b34 FNSTSW AX */
    {   /* 00749b36 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749b39u; recomp_jump(c, 0x749b42u); return; }  /* 00749b39 JP 0x749b42 */
    c->eip = 0x749b39u; recomp_jump(c, 0x749b3bu); return;
}
__attribute__((noinline)) void fn_00749b3b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0xfffffff8u));  /* 00749b3b MOV EAX,dword ptr [EDX + -0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00749b3e MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x749b3eu; recomp_jump(c, 0x749b42u); return;
}
__attribute__((noinline)) void fn_00749b42(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 00749b42 FLD float ptr [ESP + 0x20] */
    {   /* 00749b46 FCOMP float ptr [EDX + -0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[2] + 0xfffffffcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749b49 FNSTSW AX */
    {   /* 00749b4b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749b4eu; recomp_jump(c, 0x749b57u); return; }  /* 00749b4e JP 0x749b57 */
    c->eip = 0x749b4eu; recomp_jump(c, 0x749b50u); return;
}
__attribute__((noinline)) void fn_00749b50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0xfffffffcu));  /* 00749b50 MOV EAX,dword ptr [EDX + -0x4] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00749b53 MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x749b53u; recomp_jump(c, 0x749b57u); return;
}
__attribute__((noinline)) void fn_00749b57(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), (double)rdf32(c->r[2]));  /* 00749b57 FCOM float ptr [EDX] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749b59 FNSTSW AX */
    {   /* 00749b5b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749b5eu; recomp_jump(c, 0x749b64u); return; }  /* 00749b5e JP 0x749b64 */
    c->eip = 0x749b5eu; recomp_jump(c, 0x749b60u); return;
}
__attribute__((noinline)) void fn_00749b60(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749b60 FSTP ST0 */
    fpush(c, (double)rdf32(c->r[2]));  /* 00749b62 FLD float ptr [EDX] */
    c->eip = 0x749b62u; recomp_jump(c, 0x749b64u); return;
}
__attribute__((noinline)) void fn_00749b64(X86 *RECOMP_CTX c) {
    {   /* 00749b64 ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    {   /* 00749b67 DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x749b68u; recomp_jump(c, 0x749af0u); return; }  /* 00749b68 JNE 0x749af0 */
    c->eip = 0x749b68u; recomp_jump(c, 0x749b6au); return;
}
__attribute__((noinline)) void fn_00749b6a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 00749b6a FLD float ptr [ESP + 0x1c] */
    c->r[2] = c->r[1];  /* 00749b6e MOV EDX,ECX */
    {   /* 00749b70 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00749b74 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00749b76 CMP EBX,0x4 */
        uint32_t a_ = c->r[3], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00749b79 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00749b85 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00749b89 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00749b97 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00749b9b MOV EAX,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 00749b9f FLD float ptr [ESP + 0x2c] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 00749ba3 MOV dword ptr [EDX],EAX */
    {   /* 00749ba5 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00749bab FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00749baf MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 00749bb3 MOV dword ptr [EDX + 0x4],EAX */
    {   /* 00749bb6 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00749bbc FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00749bc0 MOV EAX,dword ptr [ESP + 0x24] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 00749bc4 FLD float ptr [0xa60f94] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00749bca MOV dword ptr [EDX + 0x8],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x749bcdu; recomp_jump(c, 0x749cd5u); return; }  /* 00749bcd JL 0x749cd5 */
    c->eip = 0x749bcdu; recomp_jump(c, 0x749bd3u); return;
}
__attribute__((noinline)) void fn_00749bd3(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0xfffffffcu);  /* 00749bd3 LEA ESI,dword ptr [EBX + -0x4] */
    c->r[6] = shr32_f(c, c->r[6], 0x2u);  /* 00749bd6 SHR ESI,0x2 */
    {   /* 00749bd9 INC ESI */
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
    c->r[2] = (c->r[5] + 0x14u);  /* 00749bda LEA EDX,dword ptr [EBP + 0x14] */
    c->r[7] = c->r[6] * 4u;  /* 00749bdd LEA EDI,dword ptr [ESI*0x4] */
    c->eip = 0x749bddu; recomp_jump(c, 0x749be4u); return;
}
__attribute__((noinline)) void fn_00749be4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0xffffffecu)));  /* 00749be4 FLD float ptr [EDX + -0x14] */
    {   /* 00749be7 FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0xfffffff0u)));  /* 00749be9 FLD float ptr [EDX + -0x10] */
    {   /* 00749bec FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0xfffffff4u)));  /* 00749bef FLD float ptr [EDX + -0xc] */
    {   /* 00749bf2 FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 00749bf5 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00749bf7 FMUL ST1 */
    fpush_st(c, 2);  /* 00749bf9 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00749bfb FMUL ST3 */
    {   /* 00749bfd FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 00749bff FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 00749c01 FMUL ST4 */
    {   /* 00749c03 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 00749c05 FST float ptr [ESP + 0x38] */
    {   /* 00749c09 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00749c0b FSTP ST0 */
    fdrop(c);  /* 00749c0d FSTP ST0 */
    {   /* 00749c0f FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749c11 FNSTSW AX */
    {   /* 00749c13 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749c16u; recomp_jump(c, 0x749c1eu); return; }  /* 00749c16 JNE 0x749c1e */
    c->eip = 0x749c16u; recomp_jump(c, 0x749c18u); return;
}
__attribute__((noinline)) void fn_00749c18(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749c18 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00749c1a FLD float ptr [ESP + 0x38] */
    c->eip = 0x749c1au; recomp_jump(c, 0x749c1eu); return;
}
__attribute__((noinline)) void fn_00749c1e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0xfffffff8u)));  /* 00749c1e FLD float ptr [EDX + -0x8] */
    {   /* 00749c21 FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0xfffffffcu)));  /* 00749c23 FLD float ptr [EDX + -0x4] */
    {   /* 00749c26 FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[2]));  /* 00749c29 FLD float ptr [EDX] */
    {   /* 00749c2b FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 00749c2e FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00749c30 FMUL ST1 */
    fpush_st(c, 2);  /* 00749c32 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00749c34 FMUL ST3 */
    {   /* 00749c36 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 00749c38 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 00749c3a FMUL ST4 */
    {   /* 00749c3c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 00749c3e FST float ptr [ESP + 0x38] */
    {   /* 00749c42 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00749c44 FSTP ST0 */
    fdrop(c);  /* 00749c46 FSTP ST0 */
    {   /* 00749c48 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749c4a FNSTSW AX */
    {   /* 00749c4c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749c4fu; recomp_jump(c, 0x749c57u); return; }  /* 00749c4f JNE 0x749c57 */
    c->eip = 0x749c4fu; recomp_jump(c, 0x749c51u); return;
}
__attribute__((noinline)) void fn_00749c51(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749c51 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00749c53 FLD float ptr [ESP + 0x38] */
    c->eip = 0x749c53u; recomp_jump(c, 0x749c57u); return;
}
__attribute__((noinline)) void fn_00749c57(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 00749c57 FLD float ptr [EDX + 0x4] */
    {   /* 00749c5a FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 00749c5c FLD float ptr [EDX + 0x8] */
    {   /* 00749c5f FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0xcu)));  /* 00749c62 FLD float ptr [EDX + 0xc] */
    {   /* 00749c65 FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 00749c68 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00749c6a FMUL ST1 */
    fpush_st(c, 2);  /* 00749c6c FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00749c6e FMUL ST3 */
    {   /* 00749c70 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 00749c72 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 00749c74 FMUL ST4 */
    {   /* 00749c76 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 00749c78 FST float ptr [ESP + 0x38] */
    {   /* 00749c7c FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00749c7e FSTP ST0 */
    fdrop(c);  /* 00749c80 FSTP ST0 */
    {   /* 00749c82 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749c84 FNSTSW AX */
    {   /* 00749c86 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749c89u; recomp_jump(c, 0x749c91u); return; }  /* 00749c89 JNE 0x749c91 */
    c->eip = 0x749c89u; recomp_jump(c, 0x749c8bu); return;
}
__attribute__((noinline)) void fn_00749c8b(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749c8b FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00749c8d FLD float ptr [ESP + 0x38] */
    c->eip = 0x749c8du; recomp_jump(c, 0x749c91u); return;
}
__attribute__((noinline)) void fn_00749c91(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x10u)));  /* 00749c91 FLD float ptr [EDX + 0x10] */
    {   /* 00749c94 FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0x14u)));  /* 00749c96 FLD float ptr [EDX + 0x14] */
    {   /* 00749c99 FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0x18u)));  /* 00749c9c FLD float ptr [EDX + 0x18] */
    {   /* 00749c9f FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 00749ca2 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00749ca4 FMUL ST1 */
    fpush_st(c, 2);  /* 00749ca6 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00749ca8 FMUL ST3 */
    {   /* 00749caa FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 00749cac FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 00749cae FMUL ST4 */
    {   /* 00749cb0 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 00749cb2 FST float ptr [ESP + 0x38] */
    {   /* 00749cb6 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00749cb8 FSTP ST0 */
    fdrop(c);  /* 00749cba FSTP ST0 */
    {   /* 00749cbc FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749cbe FNSTSW AX */
    {   /* 00749cc0 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749cc3u; recomp_jump(c, 0x749ccbu); return; }  /* 00749cc3 JNE 0x749ccb */
    c->eip = 0x749cc3u; recomp_jump(c, 0x749cc5u); return;
}
__attribute__((noinline)) void fn_00749cc5(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749cc5 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00749cc7 FLD float ptr [ESP + 0x38] */
    c->eip = 0x749cc7u; recomp_jump(c, 0x749ccbu); return;
}
__attribute__((noinline)) void fn_00749ccb(X86 *RECOMP_CTX c) {
    {   /* 00749ccb ADD EDX,0x30 */
        uint32_t a_ = c->r[2], b_ = 0x30u;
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
    {   /* 00749cce DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x749ccfu; recomp_jump(c, 0x749be4u); return; }  /* 00749ccf JNE 0x749be4 */
    c->eip = 0x749ccfu; recomp_jump(c, 0x749cd5u); return;
}
__attribute__((noinline)) void fn_00749cd5(X86 *RECOMP_CTX c) {
    {   /* 00749cd5 CMP EDI,EBX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x749cd7u; recomp_jump(c, 0x749d23u); return; }  /* 00749cd7 JGE 0x749d23 */
    c->eip = 0x749cd7u; recomp_jump(c, 0x749cd9u); return;
}
__attribute__((noinline)) void fn_00749cd9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + c->r[7] * 2u);  /* 00749cd9 LEA EDX,dword ptr [EDI + EDI*0x2] */
    {   /* 00749cdc SUB EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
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
    c->r[2] = (c->r[5] + c->r[2] * 4u + 0x8u);  /* 00749cde LEA EDX,dword ptr [EBP + EDX*0x4 + 0x8] */
    c->r[6] = c->r[3];  /* 00749ce2 MOV ESI,EBX */
    c->eip = 0x749ce2u; recomp_jump(c, 0x749ce4u); return;
}
__attribute__((noinline)) void fn_00749ce4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0xfffffff8u)));  /* 00749ce4 FLD float ptr [EDX + -0x8] */
    {   /* 00749ce7 FSUB float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0xfffffffcu)));  /* 00749ce9 FLD float ptr [EDX + -0x4] */
    {   /* 00749cec FSUB float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[2]));  /* 00749cef FLD float ptr [EDX] */
    {   /* 00749cf1 FSUB float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 00749cf4 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00749cf6 FMUL ST1 */
    fpush_st(c, 2);  /* 00749cf8 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00749cfa FMUL ST3 */
    {   /* 00749cfc FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 00749cfe FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 00749d00 FMUL ST4 */
    {   /* 00749d02 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 00749d04 FST float ptr [ESP + 0x38] */
    {   /* 00749d08 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00749d0a FSTP ST0 */
    fdrop(c);  /* 00749d0c FSTP ST0 */
    {   /* 00749d0e FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749d10 FNSTSW AX */
    {   /* 00749d12 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749d15u; recomp_jump(c, 0x749d1du); return; }  /* 00749d15 JNE 0x749d1d */
    c->eip = 0x749d15u; recomp_jump(c, 0x749d17u); return;
}
__attribute__((noinline)) void fn_00749d17(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749d17 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00749d19 FLD float ptr [ESP + 0x38] */
    c->eip = 0x749d19u; recomp_jump(c, 0x749d1du); return;
}
__attribute__((noinline)) void fn_00749d1d(X86 *RECOMP_CTX c) {
    {   /* 00749d1d ADD EDX,0xc */
        uint32_t a_ = c->r[2], b_ = 0xcu;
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
    {   /* 00749d20 DEC ESI */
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
    if (!c->eflags_zf) { c->eip = 0x749d21u; recomp_jump(c, 0x749ce4u); return; }  /* 00749d21 JNE 0x749ce4 */
    c->eip = 0x749d21u; recomp_jump(c, 0x749d23u); return;
}
__attribute__((noinline)) void fn_00749d23(X86 *RECOMP_CTX c) {
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00749d23 FSQRT */
    {   /* 00749d25 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00749d26 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00749d27 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00749d28 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00749d29 FSTP float ptr [ECX + 0xc] */
        wrf32((c->r[1] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00749d2c ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00749d2f RET 0x8 */
}
__attribute__((noinline)) void fn_00749d40(X86 *RECOMP_CTX c) {
    {   /* 00749d40 SUB ESP,0x1c */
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
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00749d43 MOV EDX,dword ptr [ESP + 0x20] */
    fpush(c, (double)rdf32(c->r[1]));  /* 00749d47 FLD float ptr [ECX] */
    {   /* 00749d49 FSUB float ptr [EDX] */
        double v_ = (double)rdf32(c->r[2]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00749d4b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749d4c FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 00749d50 FLD float ptr [ECX + 0x4] */
    {   /* 00749d53 FSUB float ptr [EDX + 0x4] */
        double v_ = (double)rdf32((c->r[2] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00749d56 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 00749d5a FLD float ptr [ECX + 0x8] */
    {   /* 00749d5d FSUB float ptr [EDX + 0x8] */
        double v_ = (double)rdf32((c->r[2] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00749d60 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00749d74 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0xcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00749d7e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 00749d80 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[2] + 0xcu)));  /* 00749d84 FLD float ptr [EDX + 0xc] */
    {   /* 00749d87 FSUB float ptr [ECX + 0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));  /* 00749d8a FST float ptr [ESP + 0x24] */
    {   /* 00749d8e FMUL float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 00749d92 FLD float ptr [ESP + 0x24] */
    {   /* 00749d96 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749d9c FNSTSW AX */
    {   /* 00749d9e FCOMP float ptr [ESP + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));
        fdrop(c);
    }
    {   /* 00749da2 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749da5 FNSTSW AX */
    if (!c->eflags_zf) { c->eip = 0x749da7u; recomp_jump(c, 0x749dd1u); return; }  /* 00749da7 JNE 0x749dd1 */
    c->eip = 0x749da7u; recomp_jump(c, 0x749da9u); return;
}
__attribute__((noinline)) void fn_00749da9(X86 *RECOMP_CTX c) {
    {   /* 00749da9 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749dacu; recomp_jump(c, 0x749dd6u); return; }  /* 00749dac JNE 0x749dd6 */
    c->eip = 0x749dacu; recomp_jump(c, 0x749daeu); return;
}
__attribute__((noinline)) void fn_00749dae(X86 *RECOMP_CTX c) {
    {   /* 00749dae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[2];  /* 00749daf MOV EAX,EDX */
    c->r[7] = rd32(c->r[0]);  /* 00749db1 MOV EDI,dword ptr [EAX] */
    c->r[6] = c->r[1];  /* 00749db3 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 00749db5 MOV dword ptr [ESI],EDI */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 00749db7 MOV EDI,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 00749dba MOV dword ptr [ESI + 0x4],EDI */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00749dbd MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00749dc0 MOV dword ptr [ESI + 0x8],EAX */
    c->r[2] = rd32((c->r[2] + 0xcu));  /* 00749dc3 MOV EDX,dword ptr [EDX + 0xc] */
    {   /* 00749dc6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 00749dc7 MOV dword ptr [ECX + 0xc],EDX */
    {   /* 00749dca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00749dcb ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00749dce RET 0x4 */
}
__attribute__((noinline)) void fn_00749dd1(X86 *RECOMP_CTX c) {
    {   /* 00749dd1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749dd4u; recomp_jump(c, 0x749e52u); return; }  /* 00749dd4 JP 0x749e52 */
    c->eip = 0x749dd4u; recomp_jump(c, 0x749dd6u); return;
}
__attribute__((noinline)) void fn_00749dd6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00749dd6 FLD float ptr [ESP + 0x4] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00749dda FSQRT */
    fcom(c, ST(c, 0), (double)rdf32(0xad0e74u));  /* 00749ddc FCOM float ptr [0xad0e74] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749de2 FNSTSW AX */
    {   /* 00749de4 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749de7u; recomp_jump(c, 0x749e43u); return; }  /* 00749de7 JNE 0x749e43 */
    c->eip = 0x749de7u; recomp_jump(c, 0x749de9u); return;
}
__attribute__((noinline)) void fn_00749de9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 00749de9 FLD float ptr [ESP + 0x24] */
    c->r[0] = c->r[1];  /* 00749ded MOV EAX,ECX */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 00749def FSUBR ST1 */
    fpush_st(c, 1);  /* 00749df1 FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 00749df3 FADD ST0,ST0 */
    {   /* 00749df5 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 00749df7 FLD float ptr [ESP + 0x8] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00749dfb FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 00749dfd FLD float ptr [ESP + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 00749e01 FMUL ST2 */
    {   /* 00749e03 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00749e07 FLD float ptr [ESP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 00749e0b FMUL ST2 */
    {   /* 00749e0d FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00749e11 FADD float ptr [EDX] */
        double v_ = (double)rdf32(c->r[2]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00749e13 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00749e17 MOV ESI,dword ptr [ESP + 0x8] */
    fdrop(c);  /* 00749e1b FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00749e24 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 00749e2f MOV dword ptr [EAX],ESI */
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00749e31 MOV ESI,dword ptr [ESP + 0xc] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 00749e35 MOV dword ptr [EAX + 0x4],ESI */
    {   /* 00749e38 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00749e3c MOV ESI,dword ptr [ESP + 0x10] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 00749e40 MOV dword ptr [EAX + 0x8],ESI */
    c->eip = 0x749e40u; recomp_jump(c, 0x749e43u); return;
}
__attribute__((noinline)) void fn_00749e43(X86 *RECOMP_CTX c) {
    {   /* 00749e43 FADD float ptr [ECX + 0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00749e46 FADD float ptr [EDX + 0xc] */
        double v_ = (double)rdf32((c->r[2] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00749e49 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00749e4f FSTP float ptr [ECX + 0xc] */
        wrf32((c->r[1] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x749e4fu; recomp_jump(c, 0x749e52u); return;
}
__attribute__((noinline)) void fn_00749e52(X86 *RECOMP_CTX c) {
    {   /* 00749e52 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00749e53 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00749e56 RET 0x4 */
}
__attribute__((noinline)) void fn_00749e60(X86 *RECOMP_CTX c) {
    {   /* 00749e60 SUB ESP,0x18 */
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
    {   /* 00749e63 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 00749e64 MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 00749e68 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 00749e69 MOV ESI,dword ptr [ESP + 0x28] */
    {   /* 00749e6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749e6e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x10u);  /* 00749e6f LEA EAX,dword ptr [ESP + 0x10] */
    c->r[7] = c->r[1];  /* 00749e73 MOV EDI,ECX */
    {   /* 00749e75 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00749e76 MOV ECX,ESI */
    {   /* 00749e78 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749e7du);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x749e78u; recomp_jump(c, 0x749e7du); return;
}
__attribute__((noinline)) void fn_00749e7d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x30u)));  /* 00749e7d FLD float ptr [ESI + 0x30] */
    fpush_st(c, 0);  /* 00749e80 FLD ST0 */
    c->r[1] = c->r[7];  /* 00749e82 MOV ECX,EDI */
    {   /* 00749e84 FMUL float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 00749e86 FLD ST1 */
    {   /* 00749e88 FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00749e8b FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 00749e8f FXCH ST0,ST1 */
    {   /* 00749e91 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00749e94 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00749e98 FADD float ptr [ESI + 0x24] */
        double v_ = (double)rdf32((c->r[6] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00749e9b FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 00749e9f MOV EDX,dword ptr [ESP + 0xc] */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00749eaa FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00749eae MOV EAX,dword ptr [ESP + 0x10] */
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x2cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00749eb9 MOV dword ptr [ECX],EDX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00749ebb MOV dword ptr [ECX + 0x4],EAX */
    {   /* 00749ebe FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 00749ec2 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00749ec6 MOV dword ptr [ECX + 0x8],EDX */
    { const uint32_t left_ = rd32((c->r[3] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00749ecf FSTP float ptr [EDI + 0xc] */
        wrf32((c->r[7] + 0xcu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00749ed2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00749ed3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00749ed4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00749ed5 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00749ed8 RET 0x8 */
}
__attribute__((noinline)) void fn_00749ee0(X86 *RECOMP_CTX c) {
    {   /* 00749ee0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00749ee1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00749ee2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00749ee6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00749ee7 MOV ESI,ECX */
    {   /* 00749ee9 CALL 0x6f5cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x749eeeu);
        recomp_call(c, 0x6f5cd0u);
    }
    c->eip = 0x749ee9u; recomp_jump(c, 0x749eeeu); return;
}
__attribute__((noinline)) void fn_00749eee(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3fea0u));  /* 00749eee MOV dword ptr [ESI],0xa3fea0 */
    c->r[0] = 0x47124e47u;  /* 00749ef4 MOV EAX,0x47124e47 */
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[0]));  /* 00749ef9 MOV dword ptr [ESI + 0x80],EAX */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[0]));  /* 00749eff MOV dword ptr [ESI + 0x84],EAX */
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[0]));  /* 00749f05 MOV dword ptr [ESI + 0x88],EAX */
    {   /* 00749f0b MOVAPS XMM0,xmmword ptr [EDI + 0x40] */
        uint32_t s0_ = rd32((c->r[7] + 0x40u) + 0u);
        uint32_t s1_ = rd32((c->r[7] + 0x40u) + 4u);
        uint32_t s2_ = rd32((c->r[7] + 0x40u) + 8u);
        uint32_t s3_ = rd32((c->r[7] + 0x40u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 00749f0f MOVAPS xmmword ptr [ESI + 0xa0],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[6] + 0xa0u) + 0u, s0_);
        wr32((c->r[6] + 0xa0u) + 4u, s1_);
        wr32((c->r[6] + 0xa0u) + 8u, s2_);
        wr32((c->r[6] + 0xa0u) + 12u, s3_);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x40u)));  /* 00749f16 FLD float ptr [EDI + 0x40] */
    {   /* 00749f19 FSUB float ptr [0xa3fe98] */
        double v_ = (double)rdf32(0xa3fe98u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = c->r[6];  /* 00749f1f MOV EAX,ESI */
    {   /* 00749f21 FSTP float ptr [ESI + 0x90] */
        wrf32((c->r[6] + 0x90u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x44u)));  /* 00749f27 FLD float ptr [EDI + 0x44] */
    {   /* 00749f2a FSUB float ptr [0xa3fe98] */
        double v_ = (double)rdf32(0xa3fe98u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00749f30 FSTP float ptr [ESI + 0x94] */
        wrf32((c->r[6] + 0x94u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[7] + 0x48u)));  /* 00749f36 FLD float ptr [EDI + 0x48] */
    {   /* 00749f39 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00749f3a FSUB float ptr [0xa3fe98] */
        double v_ = (double)rdf32(0xa3fe98u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00749f40 FSTP float ptr [ESI + 0x98] */
        wrf32((c->r[6] + 0x98u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00749f46 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00749f47 RET 0x4 */
}
__attribute__((noinline)) void fn_00749f50(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb49600u;  /* 00749f50 MOV EAX,0xb49600 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00749f55 RET */
}
__attribute__((noinline)) void fn_00749f60(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa3fea0u));  /* 00749f60 MOV dword ptr [ECX],0xa3fea0 */
    c->eip = 0x749f66u; recomp_jump(c, 0x6f6bc0u); return;  /* 00749f66 JMP 0x6f6bc0 */
}
__attribute__((noinline)) void fn_00749f70(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00749f70 MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32(c->r[2]));  /* 00749f74 FLD float ptr [EDX] */
    fpush(c, (double)rdf32((c->r[1] + 0xa0u)));  /* 00749f76 FLD float ptr [ECX + 0xa0] */
    fpush(c, (double)rdf32((c->r[1] + 0x80u)));  /* 00749f7c FLD float ptr [ECX + 0x80] */
    fpush_st(c, 2);  /* 00749f82 FLD ST2 */
    {   /* 00749f84 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749f8a FNSTSW AX */
    {   /* 00749f8c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749f8fu; recomp_jump(c, 0x749fa8u); return; }  /* 00749f8f JP 0x749fa8 */
    c->eip = 0x749f8fu; recomp_jump(c, 0x749f91u); return;
}
__attribute__((noinline)) void fn_00749f91(X86 *RECOMP_CTX c) {
    fxch(c, 2);  /* 00749f91 FXCH ST0,ST2 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00749f93 FSUB ST1 */
    {   /* 00749f95 FADDP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) + ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00749f97 FSTP ST0 */
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 00749f99 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749f9f FNSTSW AX */
    {   /* 00749fa1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749fa4u; recomp_jump(c, 0x749fc3u); return; }  /* 00749fa4 JP 0x749fc3 */
    c->eip = 0x749fa4u; recomp_jump(c, 0x749fa6u); return;
}
__attribute__((noinline)) void fn_00749fa6(X86 *RECOMP_CTX c) {
    c->eip = 0x749fa6u; recomp_jump(c, 0x749fbdu); return;  /* 00749fa6 JMP 0x749fbd */
}
__attribute__((noinline)) void fn_00749fa8(X86 *RECOMP_CTX c) {
    fxch(c, 1);  /* 00749fa8 FXCH ST0,ST1 */
    {   /* 00749faa FADDP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) + ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 00749fac FXCH ST0,ST1 */
    {   /* 00749fae FSUBRP ST1 */
        fset(c, 1, fx87(c, ST(c, 0) - ST(c, 1)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 00749fb0 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749fb6 FNSTSW AX */
    {   /* 00749fb8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x749fbbu; recomp_jump(c, 0x749fc3u); return; }  /* 00749fbb JNE 0x749fc3 */
    c->eip = 0x749fbbu; recomp_jump(c, 0x749fbdu); return;
}
__attribute__((noinline)) void fn_00749fbd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[2]));  /* 00749fbd FLD float ptr [EDX] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00749fbf FSUB ST1 */
    {   /* 00749fc1 FSTP float ptr [EDX] */
        wrf32(c->r[2], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x749fc1u; recomp_jump(c, 0x749fc3u); return;
}
__attribute__((noinline)) void fn_00749fc3(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00749fc3 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 00749fc5 FLD float ptr [EDX + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + 0xa4u)));  /* 00749fc8 FLD float ptr [ECX + 0xa4] */
    fpush(c, (double)rdf32((c->r[1] + 0x84u)));  /* 00749fce FLD float ptr [ECX + 0x84] */
    fpush_st(c, 2);  /* 00749fd4 FLD ST2 */
    {   /* 00749fd6 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749fdc FNSTSW AX */
    {   /* 00749fde TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749fe1u; recomp_jump(c, 0x749ffau); return; }  /* 00749fe1 JP 0x749ffa */
    c->eip = 0x749fe1u; recomp_jump(c, 0x749fe3u); return;
}
__attribute__((noinline)) void fn_00749fe3(X86 *RECOMP_CTX c) {
    fxch(c, 2);  /* 00749fe3 FXCH ST0,ST2 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 00749fe5 FSUB ST1 */
    {   /* 00749fe7 FADDP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) + ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00749fe9 FSTP ST0 */
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 00749feb FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00749ff1 FNSTSW AX */
    {   /* 00749ff3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x749ff6u; recomp_jump(c, 0x74a017u); return; }  /* 00749ff6 JP 0x74a017 */
    c->eip = 0x749ff6u; recomp_jump(c, 0x749ff8u); return;
}
__attribute__((noinline)) void fn_00749ff8(X86 *RECOMP_CTX c) {
    c->eip = 0x749ff8u; recomp_jump(c, 0x74a00fu); return;  /* 00749ff8 JMP 0x74a00f */
}
__attribute__((noinline)) void fn_00749ffa(X86 *RECOMP_CTX c) {
    fxch(c, 1);  /* 00749ffa FXCH ST0,ST1 */
    {   /* 00749ffc FADDP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) + ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 00749ffe FXCH ST0,ST1 */
    {   /* 0074a000 FSUBRP ST1 */
        fset(c, 1, fx87(c, ST(c, 0) - ST(c, 1)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0074a002 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0074a008 FNSTSW AX */
    {   /* 0074a00a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74a00du; recomp_jump(c, 0x74a017u); return; }  /* 0074a00d JNE 0x74a017 */
    c->eip = 0x74a00du; recomp_jump(c, 0x74a00fu); return;
}
__attribute__((noinline)) void fn_0074a00f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0074a00f FLD float ptr [EDX + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0074a012 FSUB ST1 */
    {   /* 0074a014 FSTP float ptr [EDX + 0x4] */
        wrf32((c->r[2] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x74a014u; recomp_jump(c, 0x74a017u); return;
}
__attribute__((noinline)) void fn_0074a017(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0074a017 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 0074a019 FLD float ptr [EDX + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + 0xa8u)));  /* 0074a01c FLD float ptr [ECX + 0xa8] */
    fpush(c, (double)rdf32((c->r[1] + 0x88u)));  /* 0074a022 FLD float ptr [ECX + 0x88] */
    fpush_st(c, 2);  /* 0074a028 FLD ST2 */
    {   /* 0074a02a FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0074a030 FNSTSW AX */
    {   /* 0074a032 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x74a035u; recomp_jump(c, 0x74a059u); return; }  /* 0074a035 JP 0x74a059 */
    c->eip = 0x74a035u; recomp_jump(c, 0x74a037u); return;
}
__attribute__((noinline)) void fn_0074a037(X86 *RECOMP_CTX c) {
    fxch(c, 2);  /* 0074a037 FXCH ST0,ST2 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0074a039 FSUB ST1 */
    {   /* 0074a03b FADDP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) + ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0074a03d FSTP ST0 */
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0074a03f FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0074a045 FNSTSW AX */
    {   /* 0074a047 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x74a04au; recomp_jump(c, 0x74a076u); return; }  /* 0074a04a JP 0x74a076 */
    c->eip = 0x74a04au; recomp_jump(c, 0x74a04cu); return;
}
__attribute__((noinline)) void fn_0074a04c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 0074a04c FLD float ptr [EDX + 0x8] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0074a04f FSUB ST1 */
    {   /* 0074a051 FSTP float ptr [EDX + 0x8] */
        wrf32((c->r[2] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0074a054 FSTP ST0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074a056 RET 0x4 */
}
__attribute__((noinline)) void fn_0074a059(X86 *RECOMP_CTX c) {
    fxch(c, 1);  /* 0074a059 FXCH ST0,ST1 */
    {   /* 0074a05b FADDP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) + ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0074a05d FXCH ST0,ST1 */
    {   /* 0074a05f FSUBRP ST1 */
        fset(c, 1, fx87(c, ST(c, 0) - ST(c, 1)));
        fdrop(c);
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0074a061 FCOM float ptr [0xa60f94] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0074a067 FNSTSW AX */
    {   /* 0074a069 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74a06cu; recomp_jump(c, 0x74a076u); return; }  /* 0074a06c JNE 0x74a076 */
    c->eip = 0x74a06cu; recomp_jump(c, 0x74a06eu); return;
}
__attribute__((noinline)) void fn_0074a06e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 0074a06e FLD float ptr [EDX + 0x8] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0074a071 FSUB ST1 */
    {   /* 0074a073 FSTP float ptr [EDX + 0x8] */
        wrf32((c->r[2] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x74a073u; recomp_jump(c, 0x74a076u); return;
}
__attribute__((noinline)) void fn_0074a076(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0074a076 FSTP ST0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074a078 RET 0x4 */
}
__attribute__((noinline)) void fn_0074a080(X86 *RECOMP_CTX c) {
    {   /* 0074a080 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0074a081 MOV ESI,ECX */
    {   /* 0074a083 CALL 0x749f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x74a088u);
        recomp_call(c, 0x749f60u);
    }
    c->eip = 0x74a083u; recomp_jump(c, 0x74a088u); return;
}
__attribute__((noinline)) void fn_0074a088(X86 *RECOMP_CTX c) {
    {   /* 0074a088 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a08du; recomp_jump(c, 0x74a0a6u); return; }  /* 0074a08d JE 0x74a0a6 */
    c->eip = 0x74a08du; recomp_jump(c, 0x74a08fu); return;
}
__attribute__((noinline)) void fn_0074a08f(X86 *RECOMP_CTX c) {
    {   /* 0074a08f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a091u; recomp_jump(c, 0x74a0a6u); return; }  /* 0074a091 JE 0x74a0a6 */
    c->eip = 0x74a091u; recomp_jump(c, 0x74a093u); return;
}
__attribute__((noinline)) void fn_0074a093(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0xffffffffu)));  /* 0074a093 MOVZX EAX,byte ptr [ESI + -0x1] */
    c->r[1] = c->r[6];  /* 0074a097 MOV ECX,ESI */
    {   /* 0074a099 SUB ECX,EAX */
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
    {   /* 0074a09b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 0074a09c MOV ECX,0xaae940 */
    {   /* 0074a0a1 CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74a0a6u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x74a0a1u; recomp_jump(c, 0x74a0a6u); return;
}
__attribute__((noinline)) void fn_0074a0a6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0074a0a6 MOV EAX,ESI */
    {   /* 0074a0a8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074a0a9 RET 0x4 */
}
__attribute__((noinline)) void fn_0074a0b0(X86 *RECOMP_CTX c) {
    {   /* 0074a0b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0074a0b1 MOV EBP,ESP */
    {   /* 0074a0b3 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a0b6 SUB ESP,0x18 */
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0074a0b9 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0074a0bc MOVAPS XMM1,xmmword ptr [EAX] */
        uint32_t s0_ = rd32(c->r[0] + 0u);
        uint32_t s1_ = rd32(c->r[0] + 4u);
        uint32_t s2_ = rd32(c->r[0] + 8u);
        uint32_t s3_ = rd32(c->r[0] + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0074a0bf MOVAPS XMM0,xmmword ptr [ECX + 0x50] */
        uint32_t s0_ = rd32((c->r[1] + 0x50u) + 0u);
        uint32_t s1_ = rd32((c->r[1] + 0x50u) + 4u);
        uint32_t s2_ = rd32((c->r[1] + 0x50u) + 8u);
        uint32_t s3_ = rd32((c->r[1] + 0x50u) + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 0074a0c3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a0c4 MOVAPS XMM2,XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0074a0c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a0c8 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a0ca SUBPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    {   /* 0074a0cd MOVAPS xmmword ptr [ESP + 0x10],XMM2 */
        uint32_t s0_ = c->xmm[2][0];
        uint32_t s1_ = c->xmm[2][1];
        uint32_t s2_ = c->xmm[2][2];
        uint32_t s3_ = c->xmm[2][3];
        wr32((c->r[4] + 0x10u) + 0u, s0_);
        wr32((c->r[4] + 0x10u) + 4u, s1_);
        wr32((c->r[4] + 0x10u) + 8u, s2_);
        wr32((c->r[4] + 0x10u) + 12u, s3_);
    }
    {   /* 0074a0d2 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = (c->r[1] + 0x90u);  /* 0074a0d4 LEA ESI,dword ptr [ECX + 0x90] */
    c->r[3] = c->r[3];  /* 0074a0da LEA EBX,dword ptr [EBX] */
    c->eip = 0x74a0dau; recomp_jump(c, 0x74a0e0u); return;
}
__attribute__((noinline)) void fn_0074a0e0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + c->r[2] * 4u + 0x10u)));  /* 0074a0e0 FLD float ptr [ESP + EDX*0x4 + 0x10] */
    fset(c, 0, fabs(ST(c, 0)));  /* 0074a0e4 FABS */
    {   /* 0074a0e6 FCOMP float ptr [ESI] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[6]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0074a0e8 FNSTSW AX */
    {   /* 0074a0ea TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a0edu; recomp_jump(c, 0x74a102u); return; }  /* 0074a0ed JE 0x74a102 */
    c->eip = 0x74a0edu; recomp_jump(c, 0x74a0efu); return;
}
__attribute__((noinline)) void fn_0074a0ef(X86 *RECOMP_CTX c) {
    {   /* 0074a0ef INC EDX */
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
    {   /* 0074a0f0 ADD ESI,0x4 */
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
    {   /* 0074a0f3 CMP EDX,0x3 */
        uint32_t a_ = c->r[2], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x74a0f6u; recomp_jump(c, 0x74a0e0u); return; }  /* 0074a0f6 JB 0x74a0e0 */
    c->eip = 0x74a0f6u; recomp_jump(c, 0x74a0f8u); return;
}
__attribute__((noinline)) void fn_0074a0f8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0074a0f8 MOV AL,BL */
    {   /* 0074a0fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0074a0fb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0074a0fc MOV ESP,EBP */
    {   /* 0074a0fe POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074a0ff RET 0x4 */
}
__attribute__((noinline)) void fn_0074a102(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 0074a102 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0074a106 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0074a107 MOV BL,0x1 */
    {   /* 0074a109 MOVAPS xmmword ptr [ESP + 0x14],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        wr32((c->r[4] + 0x14u) + 0u, s0_);
        wr32((c->r[4] + 0x14u) + 4u, s1_);
        wr32((c->r[4] + 0x14u) + 8u, s2_);
        wr32((c->r[4] + 0x14u) + 12u, s3_);
    }
    {   /* 0074a10e CALL 0x749f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x74a113u);
        recomp_call(c, 0x749f70u);
    }
    c->eip = 0x74a10eu; recomp_jump(c, 0x74a113u); return;
}
__attribute__((noinline)) void fn_0074a113(X86 *RECOMP_CTX c) {
    {   /* 0074a113 MOVAPS XMM2,xmmword ptr [ESP + 0x10] */
        uint32_t s0_ = rd32((c->r[4] + 0x10u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x10u) + 4u);
        uint32_t s2_ = rd32((c->r[4] + 0x10u) + 8u);
        uint32_t s3_ = rd32((c->r[4] + 0x10u) + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 0074a118 MOVAPS XMM1,xmmword ptr [0x9f2e80] */
        uint32_t s0_ = rd32(0x9f2e80u + 0u);
        uint32_t s1_ = rd32(0x9f2e80u + 4u);
        uint32_t s2_ = rd32(0x9f2e80u + 8u);
        uint32_t s3_ = rd32(0x9f2e80u + 12u);
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 0074a11f SUBPS XMM2,XMM0 */
        float a0_ = sse_float(c->xmm[2][0]);
        float b0_ = sse_float(c->xmm[0][0]);
        float a1_ = sse_float(c->xmm[2][1]);
        float b1_ = sse_float(c->xmm[0][1]);
        float a2_ = sse_float(c->xmm[2][2]);
        float b2_ = sse_float(c->xmm[0][2]);
        float a3_ = sse_float(c->xmm[2][3]);
        float b3_ = sse_float(c->xmm[0][3]);
        c->xmm[2][0] = sse_arithmetic_bits(a0_, b0_, a0_ - b0_);
        c->xmm[2][1] = sse_arithmetic_bits(a1_, b1_, a1_ - b1_);
        c->xmm[2][2] = sse_arithmetic_bits(a2_, b2_, a2_ - b2_);
        c->xmm[2][3] = sse_arithmetic_bits(a3_, b3_, a3_ - b3_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x3f000000u));  /* 0074a122 MOV dword ptr [ESP + 0xc],0x3f000000 */
    {   /* 0074a12a MOVSS XMM0,dword ptr [ESP + 0xc] */
        xmm_set_f32(c, 0, rdf32((c->r[4] + 0xcu)));
        c->xmm[0][1] = 0u;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 0074a130 ANDPS XMM2,XMM1 */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        uint32_t s2_ = c->xmm[1][2];
        uint32_t s3_ = c->xmm[1][3];
        c->xmm[2][0] = d0_ & s0_;
        c->xmm[2][1] = d1_ & s1_;
        c->xmm[2][2] = d2_ & s2_;
        c->xmm[2][3] = d3_ & s3_;
    }
    {   /* 0074a133 SHUFPS XMM0,XMM0,0x0 */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[0][0] = d0_;
        c->xmm[0][1] = d0_;
        c->xmm[0][2] = s0_;
        c->xmm[0][3] = s0_;
    }
    {   /* 0074a137 CMPLTPS XMM0,XMM2 */
        float a0_ = sse_float(c->xmm[0][0]);
        float b0_ = sse_float(c->xmm[2][0]);
        float a1_ = sse_float(c->xmm[0][1]);
        float b1_ = sse_float(c->xmm[2][1]);
        float a2_ = sse_float(c->xmm[0][2]);
        float b2_ = sse_float(c->xmm[2][2]);
        float a3_ = sse_float(c->xmm[0][3]);
        float b3_ = sse_float(c->xmm[2][3]);
        uint32_t mask0_ = sse_compare(a0_, b0_, 1u);
        c->xmm[0][0] = mask0_;
        uint32_t mask1_ = sse_compare(a1_, b1_, 1u);
        c->xmm[0][1] = mask1_;
        uint32_t mask2_ = sse_compare(a2_, b2_, 1u);
        c->xmm[0][2] = mask2_;
        uint32_t mask3_ = sse_compare(a3_, b3_, 1u);
        c->xmm[0][3] = mask3_;
    }
    c->r[0] = ((c->xmm[0][0] >> 31) << 0) | ((c->xmm[0][1] >> 31) << 1) | ((c->xmm[0][2] >> 31) << 2) | ((c->xmm[0][3] >> 31) << 3);  /* 0074a13b MOVMSKPS EAX,XMM0 */
    {   /* 0074a13e TEST AL,0x7 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x7u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74a140u; recomp_jump(c, 0x74a14cu); return; }  /* 0074a140 JNE 0x74a14c */
    c->eip = 0x74a140u; recomp_jump(c, 0x74a142u); return;
}
__attribute__((noinline)) void fn_0074a142(X86 *RECOMP_CTX c) {
    {   /* 0074a142 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a144 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0074a145 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0074a146 MOV ESP,EBP */
    {   /* 0074a148 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074a149 RET 0x4 */
}
__attribute__((noinline)) void fn_0074a14c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 0074a14c LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0074a150 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a151 CALL 0x6f73e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74a156u);
        recomp_call(c, 0x6f73e0u);
    }
    c->eip = 0x74a151u; recomp_jump(c, 0x74a156u); return;
}
__attribute__((noinline)) void fn_0074a156(X86 *RECOMP_CTX c) {
    {   /* 0074a156 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0074a157 MOV AL,BL */
    {   /* 0074a159 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0074a15a MOV ESP,EBP */
    {   /* 0074a15c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0074a15d RET 0x4 */
}
__attribute__((noinline)) void fn_0074a250(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0074a250 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 0074a254 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 0074a258 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[2];  /* 0074a259 MOV ECX,EDX */
    c->r[6] = 0x1u;  /* 0074a25b MOV ESI,0x1 */
    c->r[6] = shl32_f(c, c->r[6], (uint32_t)(uint8_t)c->r[1]);  /* 0074a260 SHL ESI,CL */
    {   /* 0074a262 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0074a264 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[0] * 4u + 0xb49608u));  /* 0074a268 MOV ECX,dword ptr [EAX*0x4 + 0xb49608] */
    if (c->eflags_zf) { c->eip = 0x74a26fu; recomp_jump(c, 0x74a295u); return; }  /* 0074a26f JE 0x74a295 */
    c->eip = 0x74a26fu; recomp_jump(c, 0x74a271u); return;
}
__attribute__((noinline)) void fn_0074a271(X86 *RECOMP_CTX c) {
    {   /* 0074a271 OR ECX,ESI */
        uint32_t r_ = (c->r[1] | c->r[6]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] * 4u + 0xb49608u), (uint32_t)(c->r[1]));  /* 0074a273 MOV dword ptr [EAX*0x4 + 0xb49608],ECX */
    c->r[1] = c->r[0];  /* 0074a27a MOV ECX,EAX */
    c->r[0] = rd32((c->r[2] * 4u + 0xb49608u));  /* 0074a27c MOV EAX,dword ptr [EDX*0x4 + 0xb49608] */
    c->r[6] = 0x1u;  /* 0074a283 MOV ESI,0x1 */
    c->r[6] = shl32_f(c, c->r[6], (uint32_t)(uint8_t)c->r[1]);  /* 0074a288 SHL ESI,CL */
    {   /* 0074a28a OR EAX,ESI */
        uint32_t r_ = (c->r[0] | c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[2] * 4u + 0xb49608u), (uint32_t)(c->r[0]));  /* 0074a28c MOV dword ptr [EDX*0x4 + 0xb49608],EAX */
    {   /* 0074a293 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a294 RET */
}
__attribute__((noinline)) void fn_0074a295(X86 *RECOMP_CTX c) {
    c->r[6] = ~c->r[6];  /* 0074a295 NOT ESI */
    {   /* 0074a297 AND ECX,ESI */
        uint32_t r_ = (c->r[1] & c->r[6]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] * 4u + 0xb49608u), (uint32_t)(c->r[1]));  /* 0074a299 MOV dword ptr [EAX*0x4 + 0xb49608],ECX */
    c->r[1] = c->r[0];  /* 0074a2a0 MOV ECX,EAX */
    c->r[0] = rd32((c->r[2] * 4u + 0xb49608u));  /* 0074a2a2 MOV EAX,dword ptr [EDX*0x4 + 0xb49608] */
    c->r[6] = 0x1u;  /* 0074a2a9 MOV ESI,0x1 */
    c->r[6] = shl32_f(c, c->r[6], (uint32_t)(uint8_t)c->r[1]);  /* 0074a2ae SHL ESI,CL */
    c->r[6] = ~c->r[6];  /* 0074a2b0 NOT ESI */
    {   /* 0074a2b2 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[2] * 4u + 0xb49608u), (uint32_t)(c->r[0]));  /* 0074a2b4 MOV dword ptr [EDX*0x4 + 0xb49608],EAX */
    {   /* 0074a2bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a2bc RET */
}
__attribute__((noinline)) void fn_0074a2c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0074a2c0 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0074a2c4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0074a2c5 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0074a2c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[2];  /* 0074a2ca MOV EDI,EDX */
    {   /* 0074a2cc AND EDI,0x3f */
        uint32_t r_ = (c->r[7] & 0x3fu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a2cf CMP EDI,0x1d */
        uint32_t a_ = c->r[7], b_ = 0x1du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a2d2u; recomp_jump(c, 0x74a2efu); return; }  /* 0074a2d2 JE 0x74a2ef */
    c->eip = 0x74a2d2u; recomp_jump(c, 0x74a2d4u); return;
}
__attribute__((noinline)) void fn_0074a2d4(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0074a2d4 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0xeu);  /* 0074a2d6 SHR EAX,0xe */
    {   /* 0074a2d9 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74a2dbu; recomp_jump(c, 0x74a3aeu); return; }  /* 0074a2db JNE 0x74a3ae */
    c->eip = 0x74a2dbu; recomp_jump(c, 0x74a2e1u); return;
}
__attribute__((noinline)) void fn_0074a2e1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0074a2e1 MOV ECX,ESI */
    c->r[1] = shr32_f(c, c->r[1], 0xeu);  /* 0074a2e3 SHR ECX,0xe */
    {   /* 0074a2e6 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74a2e9u; recomp_jump(c, 0x74a3aeu); return; }  /* 0074a2e9 JNE 0x74a3ae */
    c->eip = 0x74a2e9u; recomp_jump(c, 0x74a2efu); return;
}
__attribute__((noinline)) void fn_0074a2ef(X86 *RECOMP_CTX c) {
    {   /* 0074a2ef TEST EDX,0xffff0000 */
        uint32_t r_ = (c->r[2] & 0xffff0000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a2f5u; recomp_jump(c, 0x74a3b3u); return; }  /* 0074a2f5 JE 0x74a3b3 */
    c->eip = 0x74a2f5u; recomp_jump(c, 0x74a2fbu); return;
}
__attribute__((noinline)) void fn_0074a2fb(X86 *RECOMP_CTX c) {
    {   /* 0074a2fb TEST ESI,0xffff0000 */
        uint32_t r_ = (c->r[6] & 0xffff0000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a301u; recomp_jump(c, 0x74a3b3u); return; }  /* 0074a301 JE 0x74a3b3 */
    c->eip = 0x74a301u; recomp_jump(c, 0x74a307u); return;
}
__attribute__((noinline)) void fn_0074a307(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0074a307 MOV EAX,EDX */
    {   /* 0074a309 XOR EAX,ESI */
        uint32_t r_ = (c->r[0] ^ c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0074a30b MOV ECX,ESI */
    {   /* 0074a30d AND EAX,0xffff0000 */
        uint32_t r_ = (c->r[0] & 0xffff0000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a312 AND ECX,0x3f */
        uint32_t r_ = (c->r[1] & 0x3fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a315 CMP EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74a318u; recomp_jump(c, 0x74a34du); return; }  /* 0074a318 JNE 0x74a34d */
    c->eip = 0x74a318u; recomp_jump(c, 0x74a31au); return;
}
__attribute__((noinline)) void fn_0074a31a(X86 *RECOMP_CTX c) {
    {   /* 0074a31a CMP ECX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x74a31cu; recomp_jump(c, 0x74a34du); return; }  /* 0074a31c JNE 0x74a34d */
    c->eip = 0x74a31cu; recomp_jump(c, 0x74a31eu); return;
}
__attribute__((noinline)) void fn_0074a31e(X86 *RECOMP_CTX c) {
    {   /* 0074a31e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74a320u; recomp_jump(c, 0x74a3b3u); return; }  /* 0074a320 JNE 0x74a3b3 */
    c->eip = 0x74a320u; recomp_jump(c, 0x74a326u); return;
}
__attribute__((noinline)) void fn_0074a326(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0074a326 MOV ECX,ESI */
    c->r[1] = shr32_f(c, c->r[1], 0x8u);  /* 0074a328 SHR ECX,0x8 */
    {   /* 0074a32b AND ECX,0x1f */
        uint32_t r_ = (c->r[1] & 0x1fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shr32_f(c, c->r[2], 0x8u);  /* 0074a32e SHR EDX,0x8 */
    c->r[0] = 0x1u;  /* 0074a331 MOV EAX,0x1 */
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0074a336 SHL EAX,CL */
    {   /* 0074a338 AND EDX,0x1f */
        uint32_t r_ = (c->r[2] & 0x1fu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[2] * 4u + 0xb49688u));  /* 0074a33b MOV ESI,dword ptr [EDX*0x4 + 0xb49688] */
    {   /* 0074a342 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0074a343 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a345 NEG EAX */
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
    {   /* 0074a347 SBB EAX,EAX */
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
    {   /* 0074a349 NEG EAX */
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
    {   /* 0074a34b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a34c RET */
}
__attribute__((noinline)) void fn_0074a34d(X86 *RECOMP_CTX c) {
    {   /* 0074a34d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a34fu; recomp_jump(c, 0x74a36au); return; }  /* 0074a34f JE 0x74a36a */
    c->eip = 0x74a34fu; recomp_jump(c, 0x74a351u); return;
}
__attribute__((noinline)) void fn_0074a351(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] * 4u + 0xb49608u));  /* 0074a351 MOV EAX,dword ptr [EDI*0x4 + 0xb49608] */
    c->r[2] = 0x1u;  /* 0074a358 MOV EDX,0x1 */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 0074a35d SHL EDX,CL */
    {   /* 0074a35f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0074a360 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0074a361 AND EAX,EDX */
        uint32_t r_ = (c->r[0] & c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a363 NEG EAX */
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
    {   /* 0074a365 SBB EAX,EAX */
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
    {   /* 0074a367 NEG EAX */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a369 RET */
}
__attribute__((noinline)) void fn_0074a36a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0074a36a MOV EAX,EDX */
    {   /* 0074a36c AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a36e TEST AH,AH */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & (uint8_t)(c->r[0] >> 8)) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x74a370u; recomp_jump(c, 0x74a3a1u); return; }  /* 0074a370 JNS 0x74a3a1 */
    c->eip = 0x74a370u; recomp_jump(c, 0x74a372u); return;
}
__attribute__((noinline)) void fn_0074a372(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0074a372 MOV EAX,0x1 */
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0074a377 SHL EAX,CL */
    {   /* 0074a379 TEST dword ptr [EDI*0x4 + 0xb49608],EAX */
        uint32_t r_ = (rd32((c->r[7] * 4u + 0xb49608u)) & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a380u; recomp_jump(c, 0x74a3aeu); return; }  /* 0074a380 JE 0x74a3ae */
    c->eip = 0x74a380u; recomp_jump(c, 0x74a382u); return;
}
__attribute__((noinline)) void fn_0074a382(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0074a382 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x8u);  /* 0074a384 SHR EAX,0x8 */
    {   /* 0074a387 AND EAX,0x1f */
        uint32_t r_ = (c->r[0] & 0x1fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = shr32_f(c, c->r[6], 0x8u);  /* 0074a38a SHR ESI,0x8 */
    {   /* 0074a38d AND ESI,0x1f */
        uint32_t r_ = (c->r[6] & 0x1fu) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a390 SUB EAX,ESI */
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
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0074a392 CDQ */
    {   /* 0074a393 XOR EAX,EDX */
        uint32_t r_ = (c->r[0] ^ c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a395 SUB EAX,EDX */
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
    {   /* 0074a397 DEC EAX */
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
    {   /* 0074a398 NEG EAX */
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
    {   /* 0074a39a SBB EAX,EAX */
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
    {   /* 0074a39c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0074a39d NEG EAX */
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
    {   /* 0074a39f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a3a0 RET */
}
__attribute__((noinline)) void fn_0074a3a1(X86 *RECOMP_CTX c) {
    {   /* 0074a3a1 CMP EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x74a3a4u; recomp_jump(c, 0x74a3aeu); return; }  /* 0074a3a4 JNE 0x74a3ae */
    c->eip = 0x74a3a4u; recomp_jump(c, 0x74a3a6u); return;
}
__attribute__((noinline)) void fn_0074a3a6(X86 *RECOMP_CTX c) {
    {   /* 0074a3a6 CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x74a3a8u; recomp_jump(c, 0x74a326u); return; }  /* 0074a3a8 JE 0x74a326 */
    c->eip = 0x74a3a8u; recomp_jump(c, 0x74a3aeu); return;
}
__attribute__((noinline)) void fn_0074a3ae(X86 *RECOMP_CTX c) {
    {   /* 0074a3ae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0074a3af XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a3b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a3b2 RET */
}
__attribute__((noinline)) void fn_0074a3b3(X86 *RECOMP_CTX c) {
    {   /* 0074a3b3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0074a3b4 MOV AL,0x1 */
    {   /* 0074a3b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a3b7 RET */
}
__attribute__((noinline)) void fn_0074a3c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074a3c0 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[1] + 0x1cu));  /* 0074a3c4 MOV ECX,dword ptr [ECX + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0074a3c7 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0074a3cb MOV EAX,dword ptr [EAX + 0x1c] */
    {   /* 0074a3ce PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a3cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a3d0 CALL 0x74a2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74a3d5u);
        recomp_call(c, 0x74a2c0u);
    }
    c->eip = 0x74a3d0u; recomp_jump(c, 0x74a3d5u); return;
}
__attribute__((noinline)) void fn_0074a3d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074a3d5 MOV ECX,dword ptr [ESP + 0xc] */
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0074a3d9 MOV byte ptr [ECX],AL */
    {   /* 0074a3db ADD ESP,0x8 */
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
    c->r[0] = c->r[1];  /* 0074a3de MOV EAX,ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0074a3e0 RET 0xc */
}
__attribute__((noinline)) void fn_0074a3f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0074a3f0 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0074a3f4 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0074a3f7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a3f9u; recomp_jump(c, 0x74a409u); return; }  /* 0074a3f9 JE 0x74a409 */
    c->eip = 0x74a3f9u; recomp_jump(c, 0x74a3fbu); return;
}
__attribute__((noinline)) void fn_0074a3fb(X86 *RECOMP_CTX c) {
    c->eip = 0x74a3fbu; recomp_jump(c, 0x74a400u); return;  /* 0074a3fb JMP 0x74a400 */
}
__attribute__((noinline)) void fn_0074a400(X86 *RECOMP_CTX c) {
L_0074a400: ;
    c->r[0] = c->r[1];  /* 0074a400 MOV EAX,ECX */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0074a402 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0074a405 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0074a400u); }  /* 0074a407 JNE 0x74a400 */
    c->eip = 0x74a407u; recomp_jump(c, 0x74a409u); return;
}
__attribute__((noinline)) void fn_0074a409(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x1cu));  /* 0074a409 MOV EDX,dword ptr [EAX + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0074a40c MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0074a410 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0074a413 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x74a415u; recomp_jump(c, 0x74a420u); return; }  /* 0074a415 JE 0x74a420 */
    c->eip = 0x74a415u; recomp_jump(c, 0x74a417u); return;
}
__attribute__((noinline)) void fn_0074a417(X86 *RECOMP_CTX c) {
L_0074a417: ;
    c->r[0] = c->r[1];  /* 0074a417 MOV EAX,ECX */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0074a419 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0074a41c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0074a417u); }  /* 0074a41e JNE 0x74a417 */
    c->eip = 0x74a41eu; recomp_jump(c, 0x74a420u); return;
}
__attribute__((noinline)) void fn_0074a420(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0074a420 MOV EAX,dword ptr [EAX + 0x1c] */
    {   /* 0074a423 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a424 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a425 CALL 0x74a2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74a42au);
        recomp_call(c, 0x74a2c0u);
    }
    c->eip = 0x74a425u; recomp_jump(c, 0x74a42au); return;
}
__attribute__((noinline)) void fn_0074a42a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074a42a MOV ECX,dword ptr [ESP + 0xc] */
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0074a42e MOV byte ptr [ECX],AL */
    {   /* 0074a430 ADD ESP,0x8 */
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
    c->r[0] = c->r[1];  /* 0074a433 MOV EAX,ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0074a435 RET 0x18 */
}
__attribute__((noinline)) void fn_0074a440(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074a440 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0074a444 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[1]);  /* 0074a448 MOV EAX,dword ptr [ECX] */
    {   /* 0074a44a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a44b CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x74a44eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x74a44bu; recomp_jump(c, 0x74a44eu); return;
}
__attribute__((noinline)) void fn_0074a44e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0074a44e MOV ECX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[1] + 0x20u));  /* 0074a452 MOV ECX,dword ptr [ECX + 0x20] */
    {   /* 0074a455 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a456 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a457 CALL 0x74a2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74a45cu);
        recomp_call(c, 0x74a2c0u);
    }
    c->eip = 0x74a457u; recomp_jump(c, 0x74a45cu); return;
}
__attribute__((noinline)) void fn_0074a45c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074a45c MOV ECX,dword ptr [ESP + 0xc] */
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0074a460 MOV byte ptr [ECX],AL */
    {   /* 0074a462 ADD ESP,0x8 */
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
    c->r[0] = c->r[1];  /* 0074a465 MOV EAX,ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0074a467 RET 0x10 */
}
__attribute__((noinline)) void fn_0074a470(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0074a470 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0074a474 MOV EAX,dword ptr [EAX + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0074a477 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[1] + 0x24u));  /* 0074a47b MOV ECX,dword ptr [ECX + 0x24] */
    {   /* 0074a47e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a47f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0074a480 CALL 0x74a2c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x74a485u);
        recomp_call(c, 0x74a2c0u);
    }
    c->eip = 0x74a480u; recomp_jump(c, 0x74a485u); return;
}
__attribute__((noinline)) void fn_0074a485(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0074a485 MOV ECX,dword ptr [ESP + 0xc] */
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0074a489 MOV byte ptr [ECX],AL */
    {   /* 0074a48b ADD ESP,0x8 */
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
    c->r[0] = c->r[1];  /* 0074a48e MOV EAX,ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0074a490 RET 0xc */
}
__attribute__((noinline)) void fn_0074a4a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0074a4a0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0074a4a4 AND EAX,0x3f */
        uint32_t r_ = (c->r[0] & 0x3fu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0074a4a7 SUB ESP,0xc */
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
    {   /* 0074a4aa DEC EAX */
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
    {   /* 0074a4ab CMP EAX,0x14 */
        uint32_t a_ = c->r[0], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x74a4aeu; recomp_jump(c, 0x74a696u); return; }  /* 0074a4ae JA 0x74a696 */
    c->eip = 0x74a4aeu; recomp_jump(c, 0x74a4b4u); return;
}
__attribute__((noinline)) void fn_0074a4b4(X86 *RECOMP_CTX c) {
    {   /* 0074a4b4 JMP dword ptr [EAX*0x4 + 0x74a6b8] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x74a6b8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0074a4bb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 0074a4bb MOV dword ptr [ESP + 0x4],0x0 */
    c->eip = 0x74a4c3u; recomp_jump(c, 0x74a66cu); return;  /* 0074a4c3 JMP 0x74a66c */
}
__attribute__((noinline)) void fn_0074a4c8(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f666666u));  /* 0074a4c8 MOV dword ptr [ESP],0x3f666666 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3e75c28fu));  /* 0074a4cf MOV dword ptr [ESP + 0x4],0x3e75c28f */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f6b851fu));  /* 0074a4d7 MOV dword ptr [ESP + 0x8],0x3f6b851f */
    c->eip = 0x74a4dfu; recomp_jump(c, 0x74a617u); return;  /* 0074a4df JMP 0x74a617 */
}
__attribute__((noinline)) void fn_0074a4e4(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f75c28fu));  /* 0074a4e4 MOV dword ptr [ESP],0x3f75c28f */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f4ccccdu));  /* 0074a4eb MOV dword ptr [ESP + 0x4],0x3f4ccccd */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f4ccccdu));  /* 0074a4f3 MOV dword ptr [ESP + 0x8],0x3f4ccccd */
    c->eip = 0x74a4fbu; recomp_jump(c, 0x74a649u); return;  /* 0074a4fb JMP 0x74a649 */
}
__attribute__((noinline)) void fn_0074a500(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3e8a3d71u));  /* 0074a500 MOV dword ptr [ESP],0x3e8a3d71 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3ed1eb85u));  /* 0074a507 MOV dword ptr [ESP + 0x4],0x3ed1eb85 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f70a3d7u));  /* 0074a50f MOV dword ptr [ESP + 0x8],0x3f70a3d7 */
    c->eip = 0x74a517u; recomp_jump(c, 0x74a67bu); return;  /* 0074a517 JMP 0x74a67b */
}
__attribute__((noinline)) void fn_0074a51c(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f59999au));  /* 0074a51c MOV dword ptr [ESP],0x3f59999a */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f1c28f6u));  /* 0074a523 MOV dword ptr [ESP + 0x4],0x3f1c28f6 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3e23d70au));  /* 0074a52b MOV dword ptr [ESP + 0x8],0x3e23d70a */
    c->eip = 0x74a533u; recomp_jump(c, 0x74a617u); return;  /* 0074a533 JMP 0x74a617 */
}
__attribute__((noinline)) void fn_0074a538(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f666666u));  /* 0074a538 MOV dword ptr [ESP],0x3f666666 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f3ae148u));  /* 0074a53f MOV dword ptr [ESP + 0x4],0x3f3ae148 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3ed70a3du));  /* 0074a547 MOV dword ptr [ESP + 0x8],0x3ed70a3d */
    c->eip = 0x74a54fu; recomp_jump(c, 0x74a649u); return;  /* 0074a54f JMP 0x74a649 */
}
__attribute__((noinline)) void fn_0074a554(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3e6b851fu));  /* 0074a554 MOV dword ptr [ESP],0x3e6b851f */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f7851ecu));  /* 0074a55b MOV dword ptr [ESP + 0x4],0x3f7851ec */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f666666u));  /* 0074a563 MOV dword ptr [ESP + 0x8],0x3f666666 */
    c->eip = 0x74a56bu; recomp_jump(c, 0x74a67bu); return;  /* 0074a56b JMP 0x74a67b */
}
__attribute__((noinline)) void fn_0074a570(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f800000u));  /* 0074a570 MOV dword ptr [ESP + 0x4],0x3f800000 */
    c->eip = 0x74a578u; recomp_jump(c, 0x74a608u); return;  /* 0074a578 JMP 0x74a608 */
}
__attribute__((noinline)) void fn_0074a57d(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f4ccccdu));  /* 0074a57d MOV dword ptr [ESP],0x3f4ccccd */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f1eb852u));  /* 0074a584 MOV dword ptr [ESP + 0x4],0x3f1eb852 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3ee66666u));  /* 0074a58c MOV dword ptr [ESP + 0x8],0x3ee66666 */
    c->eip = 0x74a594u; recomp_jump(c, 0x74a649u); return;  /* 0074a594 JMP 0x74a649 */
}
__attribute__((noinline)) void fn_0074a599(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f028f5cu));  /* 0074a599 MOV dword ptr [ESP],0x3f028f5c */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f7ae148u));  /* 0074a5a0 MOV dword ptr [ESP + 0x4],0x3f7ae148 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f7ae148u));  /* 0074a5a8 MOV dword ptr [ESP + 0x8],0x3f7ae148 */
    c->eip = 0x74a5b0u; recomp_jump(c, 0x74a67bu); return;  /* 0074a5b0 JMP 0x74a67b */
}
__attribute__((noinline)) void fn_0074a5b5(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f3ae148u));  /* 0074a5b5 MOV dword ptr [ESP],0x3f3ae148 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f428f5cu));  /* 0074a5bc MOV dword ptr [ESP + 0x4],0x3f428f5c */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f400000u));  /* 0074a5c4 MOV dword ptr [ESP + 0x8],0x3f400000 */
    c->eip = 0x74a5ccu; recomp_jump(c, 0x74a617u); return;  /* 0074a5cc JMP 0x74a617 */
}
__attribute__((noinline)) void fn_0074a5ce(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f3ae148u));  /* 0074a5ce MOV dword ptr [ESP],0x3f3ae148 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f47ae14u));  /* 0074a5d5 MOV dword ptr [ESP + 0x4],0x3f47ae14 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f333333u));  /* 0074a5dd MOV dword ptr [ESP + 0x8],0x3f333333 */
    c->eip = 0x74a5e5u; recomp_jump(c, 0x74a649u); return;  /* 0074a5e5 JMP 0x74a649 */
}
__attribute__((noinline)) void fn_0074a5e7(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f75c28fu));  /* 0074a5e7 MOV dword ptr [ESP],0x3f75c28f */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f7851ecu));  /* 0074a5ee MOV dword ptr [ESP + 0x4],0x3f7851ec */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f051eb8u));  /* 0074a5f6 MOV dword ptr [ESP + 0x8],0x3f051eb8 */
    c->eip = 0x74a5feu; recomp_jump(c, 0x74a67bu); return;  /* 0074a5fe JMP 0x74a67b */
}
__attribute__((noinline)) void fn_0074a600(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f333333u));  /* 0074a600 MOV dword ptr [ESP + 0x4],0x3f333333 */
    c->eip = 0x74a600u; recomp_jump(c, 0x74a608u); return;
}
__attribute__((noinline)) void fn_0074a608(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x0u));  /* 0074a608 MOV dword ptr [ESP],0x0 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0074a60f MOV dword ptr [ESP + 0x8],0x0 */
    c->eip = 0x74a60fu; recomp_jump(c, 0x74a617u); return;
}
__attribute__((noinline)) void fn_0074a617(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[4]);  /* 0074a617 MOV EAX,dword ptr [ESP] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0074a61a MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0074a61e MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0074a622 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0074a624 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0074a628 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0074a62b MOV dword ptr [EDX + 0x8],EAX */
    {   /* 0074a62e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a631 RET */
}
__attribute__((noinline)) void fn_0074a632(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f800000u));  /* 0074a632 MOV dword ptr [ESP],0x3f800000 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f800000u));  /* 0074a639 MOV dword ptr [ESP + 0x4],0x3f800000 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0074a641 MOV dword ptr [ESP + 0x8],0x0 */
    c->eip = 0x74a641u; recomp_jump(c, 0x74a649u); return;
}
__attribute__((noinline)) void fn_0074a649(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[4]);  /* 0074a649 MOV EDX,dword ptr [ESP] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0074a64c MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0074a650 MOV EAX,dword ptr [ESP + 0x4] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0074a654 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0074a656 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0074a65a MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0074a65d MOV dword ptr [ECX + 0x8],EDX */
    {   /* 0074a660 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a663 RET */
}
__attribute__((noinline)) void fn_0074a664(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f4ccccdu));  /* 0074a664 MOV dword ptr [ESP + 0x4],0x3f4ccccd */
    c->eip = 0x74a664u; recomp_jump(c, 0x74a66cu); return;
}
__attribute__((noinline)) void fn_0074a66c(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(0x3f800000u));  /* 0074a66c MOV dword ptr [ESP],0x3f800000 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0074a673 MOV dword ptr [ESP + 0x8],0x0 */
    c->eip = 0x74a673u; recomp_jump(c, 0x74a67bu); return;
}
__attribute__((noinline)) void fn_0074a67b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 0074a67b MOV ECX,dword ptr [ESP] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0074a67e MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0074a682 MOV EDX,dword ptr [ESP + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0074a686 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0074a688 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0074a68c MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0074a68f MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0074a692 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a695 RET */
}
__attribute__((noinline)) void fn_0074a696(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacf814u);  /* 0074a696 MOV EAX,dword ptr [0xacf814] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0074a69b MOV EDX,dword ptr [ESP + 0x14] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0074a69f MOV dword ptr [EDX],EAX */
    c->r[1] = rd32(0xacf818u);  /* 0074a6a1 MOV ECX,dword ptr [0xacf818] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0074a6a7 MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32(0xacf81cu);  /* 0074a6aa MOV EAX,dword ptr [0xacf81c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0074a6af MOV dword ptr [EDX + 0x8],EAX */
    {   /* 0074a6b2 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0074a6b5 RET */
}
bool unit_00747553(X86* c, uint32_t va) {
    switch (va) {
    case 0x747553: fn_00747553(c); return true;
    case 0x74755a: fn_0074755a(c); return true;
    case 0x747580: fn_00747580(c); return true;
    case 0x7475a0: fn_007475a0(c); return true;
    case 0x7475aa: fn_007475aa(c); return true;
    case 0x7475af: fn_007475af(c); return true;
    case 0x7475b8: fn_007475b8(c); return true;
    case 0x7475be: fn_007475be(c); return true;
    case 0x7475e0: fn_007475e0(c); return true;
    case 0x747601: fn_00747601(c); return true;
    case 0x747616: fn_00747616(c); return true;
    case 0x74761d: fn_0074761d(c); return true;
    case 0x747633: fn_00747633(c); return true;
    case 0x747635: fn_00747635(c); return true;
    case 0x74764a: fn_0074764a(c); return true;
    case 0x747660: fn_00747660(c); return true;
    case 0x74766f: fn_0074766f(c); return true;
    case 0x74768e: fn_0074768e(c); return true;
    case 0x747697: fn_00747697(c); return true;
    case 0x74769d: fn_0074769d(c); return true;
    case 0x7476bd: fn_007476bd(c); return true;
    case 0x7476c0: fn_007476c0(c); return true;
    case 0x7476d0: fn_007476d0(c); return true;
    case 0x7476df: fn_007476df(c); return true;
    case 0x7476fe: fn_007476fe(c); return true;
    case 0x747707: fn_00747707(c); return true;
    case 0x747725: fn_00747725(c); return true;
    case 0x747728: fn_00747728(c); return true;
    case 0x747730: fn_00747730(c); return true;
    case 0x74773f: fn_0074773f(c); return true;
    case 0x74774a: fn_0074774a(c); return true;
    case 0x74775d: fn_0074775d(c); return true;
    case 0x74776b: fn_0074776b(c); return true;
    case 0x747778: fn_00747778(c); return true;
    case 0x747786: fn_00747786(c); return true;
    case 0x747799: fn_00747799(c); return true;
    case 0x7477a7: fn_007477a7(c); return true;
    case 0x7477b4: fn_007477b4(c); return true;
    case 0x7477c0: fn_007477c0(c); return true;
    case 0x7477e5: fn_007477e5(c); return true;
    case 0x7477ea: fn_007477ea(c); return true;
    case 0x7477f1: fn_007477f1(c); return true;
    case 0x747806: fn_00747806(c); return true;
    case 0x74781b: fn_0074781b(c); return true;
    case 0x747829: fn_00747829(c); return true;
    case 0x74782b: fn_0074782b(c); return true;
    case 0x74782d: fn_0074782d(c); return true;
    case 0x747832: fn_00747832(c); return true;
    case 0x74783a: fn_0074783a(c); return true;
    case 0x74785a: fn_0074785a(c); return true;
    case 0x747870: fn_00747870(c); return true;
    case 0x747878: fn_00747878(c); return true;
    case 0x74788a: fn_0074788a(c); return true;
    case 0x74789b: fn_0074789b(c); return true;
    case 0x7478b0: fn_007478b0(c); return true;
    case 0x7478d1: fn_007478d1(c); return true;
    case 0x7478d6: fn_007478d6(c); return true;
    case 0x7478dd: fn_007478dd(c); return true;
    case 0x7478ea: fn_007478ea(c); return true;
    case 0x747920: fn_00747920(c); return true;
    case 0x747941: fn_00747941(c); return true;
    case 0x747980: fn_00747980(c); return true;
    case 0x74799f: fn_0074799f(c); return true;
    case 0x7479b5: fn_007479b5(c); return true;
    case 0x7479c5: fn_007479c5(c); return true;
    case 0x7479d5: fn_007479d5(c); return true;
    case 0x7479de: fn_007479de(c); return true;
    case 0x7479e5: fn_007479e5(c); return true;
    case 0x7479ec: fn_007479ec(c); return true;
    case 0x747a02: fn_00747a02(c); return true;
    case 0x747a12: fn_00747a12(c); return true;
    case 0x747a22: fn_00747a22(c); return true;
    case 0x747a2b: fn_00747a2b(c); return true;
    case 0x747a32: fn_00747a32(c); return true;
    case 0x747a39: fn_00747a39(c); return true;
    case 0x747a50: fn_00747a50(c); return true;
    case 0x747a60: fn_00747a60(c); return true;
    case 0x747a70: fn_00747a70(c); return true;
    case 0x747a79: fn_00747a79(c); return true;
    case 0x747a86: fn_00747a86(c); return true;
    case 0x747a91: fn_00747a91(c); return true;
    case 0x747ab3: fn_00747ab3(c); return true;
    case 0x747ac0: fn_00747ac0(c); return true;
    case 0x747ad6: fn_00747ad6(c); return true;
    case 0x747ae2: fn_00747ae2(c); return true;
    case 0x747aee: fn_00747aee(c); return true;
    case 0x747af7: fn_00747af7(c); return true;
    case 0x747b0d: fn_00747b0d(c); return true;
    case 0x747b17: fn_00747b17(c); return true;
    case 0x747b22: fn_00747b22(c); return true;
    case 0x747b30: fn_00747b30(c); return true;
    case 0x747b38: fn_00747b38(c); return true;
    case 0x747b44: fn_00747b44(c); return true;
    case 0x747b46: fn_00747b46(c); return true;
    case 0x747b4d: fn_00747b4d(c); return true;
    case 0x747b6d: fn_00747b6d(c); return true;
    case 0x747b74: fn_00747b74(c); return true;
    case 0x747b7d: fn_00747b7d(c); return true;
    case 0x747b84: fn_00747b84(c); return true;
    case 0x747b96: fn_00747b96(c); return true;
    case 0x747b9b: fn_00747b9b(c); return true;
    case 0x747ba0: fn_00747ba0(c); return true;
    case 0x747bb0: fn_00747bb0(c); return true;
    case 0x747bc0: fn_00747bc0(c); return true;
    case 0x747be3: fn_00747be3(c); return true;
    case 0x747c5a: fn_00747c5a(c); return true;
    case 0x747c61: fn_00747c61(c); return true;
    case 0x747c6e: fn_00747c6e(c); return true;
    case 0x747ca0: fn_00747ca0(c); return true;
    case 0x747cb0: fn_00747cb0(c); return true;
    case 0x747cb8: fn_00747cb8(c); return true;
    case 0x747d00: fn_00747d00(c); return true;
    case 0x747d21: fn_00747d21(c); return true;
    case 0x747d31: fn_00747d31(c); return true;
    case 0x747d46: fn_00747d46(c); return true;
    case 0x747d54: fn_00747d54(c); return true;
    case 0x747d56: fn_00747d56(c); return true;
    case 0x747d58: fn_00747d58(c); return true;
    case 0x747d5c: fn_00747d5c(c); return true;
    case 0x747d64: fn_00747d64(c); return true;
    case 0x747d6c: fn_00747d6c(c); return true;
    case 0x747d70: fn_00747d70(c); return true;
    case 0x747da5: fn_00747da5(c); return true;
    case 0x747dc0: fn_00747dc0(c); return true;
    case 0x747dcb: fn_00747dcb(c); return true;
    case 0x747dd3: fn_00747dd3(c); return true;
    case 0x747ddc: fn_00747ddc(c); return true;
    case 0x747de3: fn_00747de3(c); return true;
    case 0x747dea: fn_00747dea(c); return true;
    case 0x747df1: fn_00747df1(c); return true;
    case 0x747df7: fn_00747df7(c); return true;
    case 0x747dfa: fn_00747dfa(c); return true;
    case 0x747e03: fn_00747e03(c); return true;
    case 0x747e0a: fn_00747e0a(c); return true;
    case 0x747e11: fn_00747e11(c); return true;
    case 0x747e18: fn_00747e18(c); return true;
    case 0x747e1e: fn_00747e1e(c); return true;
    case 0x747e21: fn_00747e21(c); return true;
    case 0x747e2a: fn_00747e2a(c); return true;
    case 0x747e31: fn_00747e31(c); return true;
    case 0x747e38: fn_00747e38(c); return true;
    case 0x747e3f: fn_00747e3f(c); return true;
    case 0x747e45: fn_00747e45(c); return true;
    case 0x747e48: fn_00747e48(c); return true;
    case 0x747e51: fn_00747e51(c); return true;
    case 0x747e58: fn_00747e58(c); return true;
    case 0x747e5f: fn_00747e5f(c); return true;
    case 0x747e66: fn_00747e66(c); return true;
    case 0x747e6c: fn_00747e6c(c); return true;
    case 0x747e6e: fn_00747e6e(c); return true;
    case 0x747e77: fn_00747e77(c); return true;
    case 0x747e7d: fn_00747e7d(c); return true;
    case 0x747e80: fn_00747e80(c); return true;
    case 0x747e8b: fn_00747e8b(c); return true;
    case 0x747e91: fn_00747e91(c); return true;
    case 0x747e94: fn_00747e94(c); return true;
    case 0x747e9d: fn_00747e9d(c); return true;
    case 0x747ea3: fn_00747ea3(c); return true;
    case 0x747ea6: fn_00747ea6(c); return true;
    case 0x747eb1: fn_00747eb1(c); return true;
    case 0x747eb7: fn_00747eb7(c); return true;
    case 0x747eba: fn_00747eba(c); return true;
    case 0x747ed4: fn_00747ed4(c); return true;
    case 0x747ed9: fn_00747ed9(c); return true;
    case 0x747ee0: fn_00747ee0(c); return true;
    case 0x747eed: fn_00747eed(c); return true;
    case 0x747f20: fn_00747f20(c); return true;
    case 0x747f52: fn_00747f52(c); return true;
    case 0x747f57: fn_00747f57(c); return true;
    case 0x747f68: fn_00747f68(c); return true;
    case 0x747f6c: fn_00747f6c(c); return true;
    case 0x747f7a: fn_00747f7a(c); return true;
    case 0x747f7e: fn_00747f7e(c); return true;
    case 0x747f88: fn_00747f88(c); return true;
    case 0x747f92: fn_00747f92(c); return true;
    case 0x747fa7: fn_00747fa7(c); return true;
    case 0x747fab: fn_00747fab(c); return true;
    case 0x747fb7: fn_00747fb7(c); return true;
    case 0x747fc1: fn_00747fc1(c); return true;
    case 0x747fc8: fn_00747fc8(c); return true;
    case 0x747fcb: fn_00747fcb(c); return true;
    case 0x747fe0: fn_00747fe0(c); return true;
    case 0x747fea: fn_00747fea(c); return true;
    case 0x747ff0: fn_00747ff0(c); return true;
    case 0x747ffd: fn_00747ffd(c); return true;
    case 0x748004: fn_00748004(c); return true;
    case 0x748008: fn_00748008(c); return true;
    case 0x74800c: fn_0074800c(c); return true;
    case 0x748015: fn_00748015(c); return true;
    case 0x748023: fn_00748023(c); return true;
    case 0x748039: fn_00748039(c); return true;
    case 0x748050: fn_00748050(c); return true;
    case 0x74805a: fn_0074805a(c); return true;
    case 0x748062: fn_00748062(c); return true;
    case 0x748069: fn_00748069(c); return true;
    case 0x74806d: fn_0074806d(c); return true;
    case 0x748074: fn_00748074(c); return true;
    case 0x74807d: fn_0074807d(c); return true;
    case 0x748082: fn_00748082(c); return true;
    case 0x748090: fn_00748090(c); return true;
    case 0x7480a0: fn_007480a0(c); return true;
    case 0x7480b4: fn_007480b4(c); return true;
    case 0x7480bb: fn_007480bb(c); return true;
    case 0x7480bf: fn_007480bf(c); return true;
    case 0x7480e9: fn_007480e9(c); return true;
    case 0x7480f1: fn_007480f1(c); return true;
    case 0x74810e: fn_0074810e(c); return true;
    case 0x74811f: fn_0074811f(c); return true;
    case 0x748130: fn_00748130(c); return true;
    case 0x74813d: fn_0074813d(c); return true;
    case 0x748151: fn_00748151(c); return true;
    case 0x748158: fn_00748158(c); return true;
    case 0x74815c: fn_0074815c(c); return true;
    case 0x748162: fn_00748162(c); return true;
    case 0x74818d: fn_0074818d(c); return true;
    case 0x7481a2: fn_007481a2(c); return true;
    case 0x7481b0: fn_007481b0(c); return true;
    case 0x7481bd: fn_007481bd(c); return true;
    case 0x7481d1: fn_007481d1(c); return true;
    case 0x7481d8: fn_007481d8(c); return true;
    case 0x7481dc: fn_007481dc(c); return true;
    case 0x7481e2: fn_007481e2(c); return true;
    case 0x74820d: fn_0074820d(c); return true;
    case 0x748222: fn_00748222(c); return true;
    case 0x748230: fn_00748230(c); return true;
    case 0x748244: fn_00748244(c); return true;
    case 0x748258: fn_00748258(c); return true;
    case 0x74825f: fn_0074825f(c); return true;
    case 0x748263: fn_00748263(c); return true;
    case 0x748298: fn_00748298(c); return true;
    case 0x7482b5: fn_007482b5(c); return true;
    case 0x7482ca: fn_007482ca(c); return true;
    case 0x7482e0: fn_007482e0(c); return true;
    case 0x7482f1: fn_007482f1(c); return true;
    case 0x74830e: fn_0074830e(c); return true;
    case 0x748315: fn_00748315(c); return true;
    case 0x748319: fn_00748319(c); return true;
    case 0x748321: fn_00748321(c); return true;
    case 0x74835a: fn_0074835a(c); return true;
    case 0x74835f: fn_0074835f(c); return true;
    case 0x748366: fn_00748366(c); return true;
    case 0x748375: fn_00748375(c); return true;
    case 0x74838d: fn_0074838d(c); return true;
    case 0x748390: fn_00748390(c); return true;
    case 0x7483a0: fn_007483a0(c); return true;
    case 0x7483b4: fn_007483b4(c); return true;
    case 0x7483c8: fn_007483c8(c); return true;
    case 0x7483cf: fn_007483cf(c); return true;
    case 0x7483d3: fn_007483d3(c); return true;
    case 0x748416: fn_00748416(c); return true;
    case 0x748433: fn_00748433(c); return true;
    case 0x748448: fn_00748448(c); return true;
    case 0x748450: fn_00748450(c); return true;
    case 0x74845e: fn_0074845e(c); return true;
    case 0x74846a: fn_0074846a(c); return true;
    case 0x748472: fn_00748472(c); return true;
    case 0x74847b: fn_0074847b(c); return true;
    case 0x74847f: fn_0074847f(c); return true;
    case 0x748489: fn_00748489(c); return true;
    case 0x74848d: fn_0074848d(c); return true;
    case 0x748491: fn_00748491(c); return true;
    case 0x748499: fn_00748499(c); return true;
    case 0x7484a0: fn_007484a0(c); return true;
    case 0x7484aa: fn_007484aa(c); return true;
    case 0x7484ab: fn_007484ab(c); return true;
    case 0x7484b0: fn_007484b0(c); return true;
    case 0x7484be: fn_007484be(c); return true;
    case 0x7484c2: fn_007484c2(c); return true;
    case 0x7484c9: fn_007484c9(c); return true;
    case 0x7484cf: fn_007484cf(c); return true;
    case 0x7484d3: fn_007484d3(c); return true;
    case 0x7484da: fn_007484da(c); return true;
    case 0x7484f0: fn_007484f0(c); return true;
    case 0x748505: fn_00748505(c); return true;
    case 0x748509: fn_00748509(c); return true;
    case 0x748513: fn_00748513(c); return true;
    case 0x74851d: fn_0074851d(c); return true;
    case 0x748525: fn_00748525(c); return true;
    case 0x74852c: fn_0074852c(c); return true;
    case 0x748530: fn_00748530(c); return true;
    case 0x748537: fn_00748537(c); return true;
    case 0x748542: fn_00748542(c); return true;
    case 0x74854a: fn_0074854a(c); return true;
    case 0x748552: fn_00748552(c); return true;
    case 0x748557: fn_00748557(c); return true;
    case 0x748560: fn_00748560(c); return true;
    case 0x74856b: fn_0074856b(c); return true;
    case 0x748570: fn_00748570(c); return true;
    case 0x74857a: fn_0074857a(c); return true;
    case 0x74857e: fn_0074857e(c); return true;
    case 0x748586: fn_00748586(c); return true;
    case 0x74858a: fn_0074858a(c); return true;
    case 0x748591: fn_00748591(c); return true;
    case 0x748598: fn_00748598(c); return true;
    case 0x74859c: fn_0074859c(c); return true;
    case 0x7485a3: fn_007485a3(c); return true;
    case 0x7485a7: fn_007485a7(c); return true;
    case 0x7485c0: fn_007485c0(c); return true;
    case 0x7485c5: fn_007485c5(c); return true;
    case 0x7485cb: fn_007485cb(c); return true;
    case 0x7485d7: fn_007485d7(c); return true;
    case 0x7485de: fn_007485de(c); return true;
    case 0x7485e4: fn_007485e4(c); return true;
    case 0x7485f0: fn_007485f0(c); return true;
    case 0x7485fb: fn_007485fb(c); return true;
    case 0x7485ff: fn_007485ff(c); return true;
    case 0x748607: fn_00748607(c); return true;
    case 0x74860b: fn_0074860b(c); return true;
    case 0x74860f: fn_0074860f(c); return true;
    case 0x74861b: fn_0074861b(c); return true;
    case 0x74861f: fn_0074861f(c); return true;
    case 0x748626: fn_00748626(c); return true;
    case 0x74862d: fn_0074862d(c); return true;
    case 0x748634: fn_00748634(c); return true;
    case 0x74863b: fn_0074863b(c); return true;
    case 0x74863f: fn_0074863f(c); return true;
    case 0x74864d: fn_0074864d(c); return true;
    case 0x748658: fn_00748658(c); return true;
    case 0x748660: fn_00748660(c); return true;
    case 0x74866a: fn_0074866a(c); return true;
    case 0x748672: fn_00748672(c); return true;
    case 0x74867a: fn_0074867a(c); return true;
    case 0x74867e: fn_0074867e(c); return true;
    case 0x748685: fn_00748685(c); return true;
    case 0x748690: fn_00748690(c); return true;
    case 0x748694: fn_00748694(c); return true;
    case 0x74869f: fn_0074869f(c); return true;
    case 0x7486a3: fn_007486a3(c); return true;
    case 0x7486b5: fn_007486b5(c); return true;
    case 0x7486c7: fn_007486c7(c); return true;
    case 0x7486d2: fn_007486d2(c); return true;
    case 0x7486d6: fn_007486d6(c); return true;
    case 0x7486e0: fn_007486e0(c); return true;
    case 0x7486e8: fn_007486e8(c); return true;
    case 0x7486f0: fn_007486f0(c); return true;
    case 0x7486f4: fn_007486f4(c); return true;
    case 0x7486fb: fn_007486fb(c); return true;
    case 0x748706: fn_00748706(c); return true;
    case 0x74870a: fn_0074870a(c); return true;
    case 0x748715: fn_00748715(c); return true;
    case 0x748719: fn_00748719(c); return true;
    case 0x748720: fn_00748720(c); return true;
    case 0x748726: fn_00748726(c); return true;
    case 0x74872e: fn_0074872e(c); return true;
    case 0x748740: fn_00748740(c); return true;
    case 0x748773: fn_00748773(c); return true;
    case 0x748783: fn_00748783(c); return true;
    case 0x748789: fn_00748789(c); return true;
    case 0x74878d: fn_0074878d(c); return true;
    case 0x748791: fn_00748791(c); return true;
    case 0x748799: fn_00748799(c); return true;
    case 0x7487a0: fn_007487a0(c); return true;
    case 0x7487ad: fn_007487ad(c); return true;
    case 0x7487b4: fn_007487b4(c); return true;
    case 0x7487c5: fn_007487c5(c); return true;
    case 0x7487cc: fn_007487cc(c); return true;
    case 0x7487d2: fn_007487d2(c); return true;
    case 0x7487d5: fn_007487d5(c); return true;
    case 0x7487da: fn_007487da(c); return true;
    case 0x7487e1: fn_007487e1(c); return true;
    case 0x7487f2: fn_007487f2(c); return true;
    case 0x7487f9: fn_007487f9(c); return true;
    case 0x7487ff: fn_007487ff(c); return true;
    case 0x748802: fn_00748802(c); return true;
    case 0x748807: fn_00748807(c); return true;
    case 0x74880e: fn_0074880e(c); return true;
    case 0x74881f: fn_0074881f(c); return true;
    case 0x748826: fn_00748826(c); return true;
    case 0x74882c: fn_0074882c(c); return true;
    case 0x74882f: fn_0074882f(c); return true;
    case 0x748834: fn_00748834(c); return true;
    case 0x74883b: fn_0074883b(c); return true;
    case 0x74884c: fn_0074884c(c); return true;
    case 0x748853: fn_00748853(c); return true;
    case 0x748859: fn_00748859(c); return true;
    case 0x74885e: fn_0074885e(c); return true;
    case 0x748867: fn_00748867(c); return true;
    case 0x748870: fn_00748870(c); return true;
    case 0x748879: fn_00748879(c); return true;
    case 0x748882: fn_00748882(c); return true;
    case 0x748885: fn_00748885(c); return true;
    case 0x748891: fn_00748891(c); return true;
    case 0x748897: fn_00748897(c); return true;
    case 0x74889b: fn_0074889b(c); return true;
    case 0x74889f: fn_0074889f(c); return true;
    case 0x7488a7: fn_007488a7(c); return true;
    case 0x7488b6: fn_007488b6(c); return true;
    case 0x7488d0: fn_007488d0(c); return true;
    case 0x7488e3: fn_007488e3(c); return true;
    case 0x7488ec: fn_007488ec(c); return true;
    case 0x7488f4: fn_007488f4(c); return true;
    case 0x748909: fn_00748909(c); return true;
    case 0x748910: fn_00748910(c); return true;
    case 0x74892a: fn_0074892a(c); return true;
    case 0x74892e: fn_0074892e(c); return true;
    case 0x748930: fn_00748930(c); return true;
    case 0x74894a: fn_0074894a(c); return true;
    case 0x74894e: fn_0074894e(c); return true;
    case 0x748952: fn_00748952(c); return true;
    case 0x748964: fn_00748964(c); return true;
    case 0x74896a: fn_0074896a(c); return true;
    case 0x748971: fn_00748971(c); return true;
    case 0x748984: fn_00748984(c); return true;
    case 0x748989: fn_00748989(c); return true;
    case 0x748997: fn_00748997(c); return true;
    case 0x74899a: fn_0074899a(c); return true;
    case 0x7489a0: fn_007489a0(c); return true;
    case 0x7489c8: fn_007489c8(c); return true;
    case 0x7489da: fn_007489da(c); return true;
    case 0x7489f9: fn_007489f9(c); return true;
    case 0x748a08: fn_00748a08(c); return true;
    case 0x748a0d: fn_00748a0d(c); return true;
    case 0x748a2b: fn_00748a2b(c); return true;
    case 0x748a3b: fn_00748a3b(c); return true;
    case 0x748a54: fn_00748a54(c); return true;
    case 0x748a6d: fn_00748a6d(c); return true;
    case 0x748a70: fn_00748a70(c); return true;
    case 0x748a83: fn_00748a83(c); return true;
    case 0x748a9c: fn_00748a9c(c); return true;
    case 0x748aaa: fn_00748aaa(c); return true;
    case 0x748abe: fn_00748abe(c); return true;
    case 0x748ac1: fn_00748ac1(c); return true;
    case 0x748acd: fn_00748acd(c); return true;
    case 0x748ad4: fn_00748ad4(c); return true;
    case 0x748ad8: fn_00748ad8(c); return true;
    case 0x748ae9: fn_00748ae9(c); return true;
    case 0x748afa: fn_00748afa(c); return true;
    case 0x748b0e: fn_00748b0e(c); return true;
    case 0x748b23: fn_00748b23(c); return true;
    case 0x748b35: fn_00748b35(c); return true;
    case 0x748b37: fn_00748b37(c); return true;
    case 0x748b39: fn_00748b39(c); return true;
    case 0x748b44: fn_00748b44(c); return true;
    case 0x748b6c: fn_00748b6c(c); return true;
    case 0x748b6f: fn_00748b6f(c); return true;
    case 0x748b80: fn_00748b80(c); return true;
    case 0x748b9f: fn_00748b9f(c); return true;
    case 0x748ba8: fn_00748ba8(c); return true;
    case 0x748bab: fn_00748bab(c); return true;
    case 0x748bbf: fn_00748bbf(c); return true;
    case 0x748bd6: fn_00748bd6(c); return true;
    case 0x748be5: fn_00748be5(c); return true;
    case 0x748bfd: fn_00748bfd(c); return true;
    case 0x748c00: fn_00748c00(c); return true;
    case 0x748c0c: fn_00748c0c(c); return true;
    case 0x748c13: fn_00748c13(c); return true;
    case 0x748c17: fn_00748c17(c); return true;
    case 0x748c1e: fn_00748c1e(c); return true;
    case 0x748c32: fn_00748c32(c); return true;
    case 0x748c3e: fn_00748c3e(c); return true;
    case 0x748c53: fn_00748c53(c); return true;
    case 0x748c61: fn_00748c61(c); return true;
    case 0x748c63: fn_00748c63(c); return true;
    case 0x748c65: fn_00748c65(c); return true;
    case 0x748c70: fn_00748c70(c); return true;
    case 0x748c95: fn_00748c95(c); return true;
    case 0x748c9a: fn_00748c9a(c); return true;
    case 0x748c9f: fn_00748c9f(c); return true;
    case 0x748ca8: fn_00748ca8(c); return true;
    case 0x748cbc: fn_00748cbc(c); return true;
    case 0x748cce: fn_00748cce(c); return true;
    case 0x748cdc: fn_00748cdc(c); return true;
    case 0x748cf4: fn_00748cf4(c); return true;
    case 0x748cf7: fn_00748cf7(c); return true;
    case 0x748d03: fn_00748d03(c); return true;
    case 0x748d0a: fn_00748d0a(c); return true;
    case 0x748d0e: fn_00748d0e(c); return true;
    case 0x748d1c: fn_00748d1c(c); return true;
    case 0x748d2d: fn_00748d2d(c); return true;
    case 0x748d3c: fn_00748d3c(c); return true;
    case 0x748d51: fn_00748d51(c); return true;
    case 0x748d5f: fn_00748d5f(c); return true;
    case 0x748d61: fn_00748d61(c); return true;
    case 0x748d63: fn_00748d63(c); return true;
    case 0x748d73: fn_00748d73(c); return true;
    case 0x748d94: fn_00748d94(c); return true;
    case 0x748d97: fn_00748d97(c); return true;
    case 0x748da4: fn_00748da4(c); return true;
    case 0x748dc4: fn_00748dc4(c); return true;
    case 0x748ddb: fn_00748ddb(c); return true;
    case 0x748de2: fn_00748de2(c); return true;
    case 0x748e01: fn_00748e01(c); return true;
    case 0x748e04: fn_00748e04(c); return true;
    case 0x748e10: fn_00748e10(c); return true;
    case 0x748e2a: fn_00748e2a(c); return true;
    case 0x748e2d: fn_00748e2d(c); return true;
    case 0x748e3b: fn_00748e3b(c); return true;
    case 0x748e4e: fn_00748e4e(c); return true;
    case 0x748e52: fn_00748e52(c); return true;
    case 0x748e59: fn_00748e59(c); return true;
    case 0x748e6a: fn_00748e6a(c); return true;
    case 0x748e77: fn_00748e77(c); return true;
    case 0x748e8c: fn_00748e8c(c); return true;
    case 0x748e9a: fn_00748e9a(c); return true;
    case 0x748e9c: fn_00748e9c(c); return true;
    case 0x748e9e: fn_00748e9e(c); return true;
    case 0x748eae: fn_00748eae(c); return true;
    case 0x748ecf: fn_00748ecf(c); return true;
    case 0x748ed2: fn_00748ed2(c); return true;
    case 0x748ede: fn_00748ede(c); return true;
    case 0x748efd: fn_00748efd(c); return true;
    case 0x748f00: fn_00748f00(c); return true;
    case 0x748f0c: fn_00748f0c(c); return true;
    case 0x748f13: fn_00748f13(c); return true;
    case 0x748f30: fn_00748f30(c); return true;
    case 0x748f43: fn_00748f43(c); return true;
    case 0x748f50: fn_00748f50(c); return true;
    case 0x748f78: fn_00748f78(c); return true;
    case 0x748f96: fn_00748f96(c); return true;
    case 0x748faf: fn_00748faf(c); return true;
    case 0x748fc8: fn_00748fc8(c); return true;
    case 0x748ff1: fn_00748ff1(c); return true;
    case 0x748ffc: fn_00748ffc(c); return true;
    case 0x749022: fn_00749022(c); return true;
    case 0x749025: fn_00749025(c); return true;
    case 0x749043: fn_00749043(c); return true;
    case 0x74904f: fn_0074904f(c); return true;
    case 0x749053: fn_00749053(c); return true;
    case 0x74907f: fn_0074907f(c); return true;
    case 0x74908a: fn_0074908a(c); return true;
    case 0x7490af: fn_007490af(c); return true;
    case 0x7490b2: fn_007490b2(c); return true;
    case 0x7490bb: fn_007490bb(c); return true;
    case 0x7490e7: fn_007490e7(c); return true;
    case 0x7490f2: fn_007490f2(c); return true;
    case 0x749116: fn_00749116(c); return true;
    case 0x749119: fn_00749119(c); return true;
    case 0x74912b: fn_0074912b(c); return true;
    case 0x74914c: fn_0074914c(c); return true;
    case 0x74914f: fn_0074914f(c); return true;
    case 0x74917e: fn_0074917e(c); return true;
    case 0x74918c: fn_0074918c(c); return true;
    case 0x7491a0: fn_007491a0(c); return true;
    case 0x7491a8: fn_007491a8(c); return true;
    case 0x7491af: fn_007491af(c); return true;
    case 0x7491b5: fn_007491b5(c); return true;
    case 0x7491b8: fn_007491b8(c); return true;
    case 0x7491c0: fn_007491c0(c); return true;
    case 0x7491d6: fn_007491d6(c); return true;
    case 0x7491e2: fn_007491e2(c); return true;
    case 0x7491f2: fn_007491f2(c); return true;
    case 0x7491f4: fn_007491f4(c); return true;
    case 0x749203: fn_00749203(c); return true;
    case 0x749219: fn_00749219(c); return true;
    case 0x749220: fn_00749220(c); return true;
    case 0x749222: fn_00749222(c); return true;
    case 0x749238: fn_00749238(c); return true;
    case 0x749240: fn_00749240(c); return true;
    case 0x74924f: fn_0074924f(c); return true;
    case 0x74925a: fn_0074925a(c); return true;
    case 0x74926d: fn_0074926d(c); return true;
    case 0x74927b: fn_0074927b(c); return true;
    case 0x749288: fn_00749288(c); return true;
    case 0x749299: fn_00749299(c); return true;
    case 0x7492ac: fn_007492ac(c); return true;
    case 0x7492ba: fn_007492ba(c); return true;
    case 0x7492c7: fn_007492c7(c); return true;
    case 0x7492d5: fn_007492d5(c); return true;
    case 0x7492e8: fn_007492e8(c); return true;
    case 0x7492f6: fn_007492f6(c); return true;
    case 0x749303: fn_00749303(c); return true;
    case 0x749311: fn_00749311(c); return true;
    case 0x749324: fn_00749324(c); return true;
    case 0x749332: fn_00749332(c); return true;
    case 0x74933f: fn_0074933f(c); return true;
    case 0x749356: fn_00749356(c); return true;
    case 0x749369: fn_00749369(c); return true;
    case 0x749377: fn_00749377(c); return true;
    case 0x749384: fn_00749384(c); return true;
    case 0x749391: fn_00749391(c); return true;
    case 0x7493a1: fn_007493a1(c); return true;
    case 0x7493af: fn_007493af(c); return true;
    case 0x7493bc: fn_007493bc(c); return true;
    case 0x7493ca: fn_007493ca(c); return true;
    case 0x7493dd: fn_007493dd(c); return true;
    case 0x7493eb: fn_007493eb(c); return true;
    case 0x7493f8: fn_007493f8(c); return true;
    case 0x74940b: fn_0074940b(c); return true;
    case 0x74941e: fn_0074941e(c); return true;
    case 0x74942c: fn_0074942c(c); return true;
    case 0x749439: fn_00749439(c); return true;
    case 0x749447: fn_00749447(c); return true;
    case 0x74945a: fn_0074945a(c); return true;
    case 0x749468: fn_00749468(c); return true;
    case 0x749475: fn_00749475(c); return true;
    case 0x749486: fn_00749486(c); return true;
    case 0x749499: fn_00749499(c); return true;
    case 0x7494a7: fn_007494a7(c); return true;
    case 0x7494b4: fn_007494b4(c); return true;
    case 0x7494c4: fn_007494c4(c); return true;
    case 0x7494d7: fn_007494d7(c); return true;
    case 0x7494e5: fn_007494e5(c); return true;
    case 0x7494f2: fn_007494f2(c); return true;
    case 0x749502: fn_00749502(c); return true;
    case 0x749515: fn_00749515(c); return true;
    case 0x749523: fn_00749523(c); return true;
    case 0x749530: fn_00749530(c); return true;
    case 0x749537: fn_00749537(c); return true;
    case 0x74953d: fn_0074953d(c); return true;
    case 0x749543: fn_00749543(c); return true;
    case 0x74954f: fn_0074954f(c); return true;
    case 0x749562: fn_00749562(c); return true;
    case 0x749570: fn_00749570(c); return true;
    case 0x74957d: fn_0074957d(c); return true;
    case 0x749590: fn_00749590(c); return true;
    case 0x7495a0: fn_007495a0(c); return true;
    case 0x7495a7: fn_007495a7(c); return true;
    case 0x7495b2: fn_007495b2(c); return true;
    case 0x7495de: fn_007495de(c); return true;
    case 0x7495f0: fn_007495f0(c); return true;
    case 0x74960d: fn_0074960d(c); return true;
    case 0x749613: fn_00749613(c); return true;
    case 0x74962c: fn_0074962c(c); return true;
    case 0x749642: fn_00749642(c); return true;
    case 0x74964c: fn_0074964c(c); return true;
    case 0x74965a: fn_0074965a(c); return true;
    case 0x749660: fn_00749660(c); return true;
    case 0x749673: fn_00749673(c); return true;
    case 0x749690: fn_00749690(c); return true;
    case 0x7496a2: fn_007496a2(c); return true;
    case 0x7496a7: fn_007496a7(c); return true;
    case 0x7496c4: fn_007496c4(c); return true;
    case 0x7496ca: fn_007496ca(c); return true;
    case 0x7496db: fn_007496db(c); return true;
    case 0x7496ed: fn_007496ed(c); return true;
    case 0x7496f7: fn_007496f7(c); return true;
    case 0x749705: fn_00749705(c); return true;
    case 0x74970b: fn_0074970b(c); return true;
    case 0x74971e: fn_0074971e(c); return true;
    case 0x749740: fn_00749740(c); return true;
    case 0x749750: fn_00749750(c); return true;
    case 0x749759: fn_00749759(c); return true;
    case 0x749760: fn_00749760(c); return true;
    case 0x749784: fn_00749784(c); return true;
    case 0x749789: fn_00749789(c); return true;
    case 0x74979a: fn_0074979a(c); return true;
    case 0x74979e: fn_0074979e(c); return true;
    case 0x7497b0: fn_007497b0(c); return true;
    case 0x7497cd: fn_007497cd(c); return true;
    case 0x7497d2: fn_007497d2(c); return true;
    case 0x7497ed: fn_007497ed(c); return true;
    case 0x749810: fn_00749810(c); return true;
    case 0x749823: fn_00749823(c); return true;
    case 0x749830: fn_00749830(c); return true;
    case 0x74983f: fn_0074983f(c); return true;
    case 0x74984e: fn_0074984e(c); return true;
    case 0x749856: fn_00749856(c); return true;
    case 0x749860: fn_00749860(c); return true;
    case 0x74986c: fn_0074986c(c); return true;
    case 0x749896: fn_00749896(c); return true;
    case 0x7498de: fn_007498de(c); return true;
    case 0x7498f0: fn_007498f0(c); return true;
    case 0x7498fe: fn_007498fe(c); return true;
    case 0x749905: fn_00749905(c); return true;
    case 0x749913: fn_00749913(c); return true;
    case 0x74991a: fn_0074991a(c); return true;
    case 0x749927: fn_00749927(c); return true;
    case 0x74992d: fn_0074992d(c); return true;
    case 0x74993b: fn_0074993b(c); return true;
    case 0x749942: fn_00749942(c); return true;
    case 0x749950: fn_00749950(c); return true;
    case 0x749957: fn_00749957(c); return true;
    case 0x749960: fn_00749960(c); return true;
    case 0x749964: fn_00749964(c); return true;
    case 0x749972: fn_00749972(c); return true;
    case 0x749979: fn_00749979(c); return true;
    case 0x749987: fn_00749987(c); return true;
    case 0x74998e: fn_0074998e(c); return true;
    case 0x74999c: fn_0074999c(c); return true;
    case 0x7499a3: fn_007499a3(c); return true;
    case 0x7499b1: fn_007499b1(c); return true;
    case 0x7499b8: fn_007499b8(c); return true;
    case 0x7499c6: fn_007499c6(c); return true;
    case 0x7499cd: fn_007499cd(c); return true;
    case 0x7499d7: fn_007499d7(c); return true;
    case 0x7499dc: fn_007499dc(c); return true;
    case 0x7499ea: fn_007499ea(c); return true;
    case 0x7499f1: fn_007499f1(c); return true;
    case 0x7499ff: fn_007499ff(c); return true;
    case 0x749a06: fn_00749a06(c); return true;
    case 0x749a14: fn_00749a14(c); return true;
    case 0x749a1b: fn_00749a1b(c); return true;
    case 0x749a29: fn_00749a29(c); return true;
    case 0x749a30: fn_00749a30(c); return true;
    case 0x749a3e: fn_00749a3e(c); return true;
    case 0x749a45: fn_00749a45(c); return true;
    case 0x749a4f: fn_00749a4f(c); return true;
    case 0x749a54: fn_00749a54(c); return true;
    case 0x749a62: fn_00749a62(c); return true;
    case 0x749a69: fn_00749a69(c); return true;
    case 0x749a77: fn_00749a77(c); return true;
    case 0x749a7e: fn_00749a7e(c); return true;
    case 0x749a8c: fn_00749a8c(c); return true;
    case 0x749a93: fn_00749a93(c); return true;
    case 0x749aa1: fn_00749aa1(c); return true;
    case 0x749aa8: fn_00749aa8(c); return true;
    case 0x749ab6: fn_00749ab6(c); return true;
    case 0x749abd: fn_00749abd(c); return true;
    case 0x749ac7: fn_00749ac7(c); return true;
    case 0x749acc: fn_00749acc(c); return true;
    case 0x749ad6: fn_00749ad6(c); return true;
    case 0x749ade: fn_00749ade(c); return true;
    case 0x749af0: fn_00749af0(c); return true;
    case 0x749afe: fn_00749afe(c); return true;
    case 0x749b05: fn_00749b05(c); return true;
    case 0x749b13: fn_00749b13(c); return true;
    case 0x749b1a: fn_00749b1a(c); return true;
    case 0x749b27: fn_00749b27(c); return true;
    case 0x749b2d: fn_00749b2d(c); return true;
    case 0x749b3b: fn_00749b3b(c); return true;
    case 0x749b42: fn_00749b42(c); return true;
    case 0x749b50: fn_00749b50(c); return true;
    case 0x749b57: fn_00749b57(c); return true;
    case 0x749b60: fn_00749b60(c); return true;
    case 0x749b64: fn_00749b64(c); return true;
    case 0x749b6a: fn_00749b6a(c); return true;
    case 0x749bd3: fn_00749bd3(c); return true;
    case 0x749be4: fn_00749be4(c); return true;
    case 0x749c18: fn_00749c18(c); return true;
    case 0x749c1e: fn_00749c1e(c); return true;
    case 0x749c51: fn_00749c51(c); return true;
    case 0x749c57: fn_00749c57(c); return true;
    case 0x749c8b: fn_00749c8b(c); return true;
    case 0x749c91: fn_00749c91(c); return true;
    case 0x749cc5: fn_00749cc5(c); return true;
    case 0x749ccb: fn_00749ccb(c); return true;
    case 0x749cd5: fn_00749cd5(c); return true;
    case 0x749cd9: fn_00749cd9(c); return true;
    case 0x749ce4: fn_00749ce4(c); return true;
    case 0x749d17: fn_00749d17(c); return true;
    case 0x749d1d: fn_00749d1d(c); return true;
    case 0x749d23: fn_00749d23(c); return true;
    case 0x749d40: fn_00749d40(c); return true;
    case 0x749da9: fn_00749da9(c); return true;
    case 0x749dae: fn_00749dae(c); return true;
    case 0x749dd1: fn_00749dd1(c); return true;
    case 0x749dd6: fn_00749dd6(c); return true;
    case 0x749de9: fn_00749de9(c); return true;
    case 0x749e43: fn_00749e43(c); return true;
    case 0x749e52: fn_00749e52(c); return true;
    case 0x749e60: fn_00749e60(c); return true;
    case 0x749e7d: fn_00749e7d(c); return true;
    case 0x749ee0: fn_00749ee0(c); return true;
    case 0x749eee: fn_00749eee(c); return true;
    case 0x749f50: fn_00749f50(c); return true;
    case 0x749f60: fn_00749f60(c); return true;
    case 0x749f70: fn_00749f70(c); return true;
    case 0x749f91: fn_00749f91(c); return true;
    case 0x749fa6: fn_00749fa6(c); return true;
    case 0x749fa8: fn_00749fa8(c); return true;
    case 0x749fbd: fn_00749fbd(c); return true;
    case 0x749fc3: fn_00749fc3(c); return true;
    case 0x749fe3: fn_00749fe3(c); return true;
    case 0x749ff8: fn_00749ff8(c); return true;
    case 0x749ffa: fn_00749ffa(c); return true;
    case 0x74a00f: fn_0074a00f(c); return true;
    case 0x74a017: fn_0074a017(c); return true;
    case 0x74a037: fn_0074a037(c); return true;
    case 0x74a04c: fn_0074a04c(c); return true;
    case 0x74a059: fn_0074a059(c); return true;
    case 0x74a06e: fn_0074a06e(c); return true;
    case 0x74a076: fn_0074a076(c); return true;
    case 0x74a080: fn_0074a080(c); return true;
    case 0x74a088: fn_0074a088(c); return true;
    case 0x74a08f: fn_0074a08f(c); return true;
    case 0x74a093: fn_0074a093(c); return true;
    case 0x74a0a6: fn_0074a0a6(c); return true;
    case 0x74a0b0: fn_0074a0b0(c); return true;
    case 0x74a0e0: fn_0074a0e0(c); return true;
    case 0x74a0ef: fn_0074a0ef(c); return true;
    case 0x74a0f8: fn_0074a0f8(c); return true;
    case 0x74a102: fn_0074a102(c); return true;
    case 0x74a113: fn_0074a113(c); return true;
    case 0x74a142: fn_0074a142(c); return true;
    case 0x74a14c: fn_0074a14c(c); return true;
    case 0x74a156: fn_0074a156(c); return true;
    case 0x74a250: fn_0074a250(c); return true;
    case 0x74a271: fn_0074a271(c); return true;
    case 0x74a295: fn_0074a295(c); return true;
    case 0x74a2c0: fn_0074a2c0(c); return true;
    case 0x74a2d4: fn_0074a2d4(c); return true;
    case 0x74a2e1: fn_0074a2e1(c); return true;
    case 0x74a2ef: fn_0074a2ef(c); return true;
    case 0x74a2fb: fn_0074a2fb(c); return true;
    case 0x74a307: fn_0074a307(c); return true;
    case 0x74a31a: fn_0074a31a(c); return true;
    case 0x74a31e: fn_0074a31e(c); return true;
    case 0x74a326: fn_0074a326(c); return true;
    case 0x74a34d: fn_0074a34d(c); return true;
    case 0x74a351: fn_0074a351(c); return true;
    case 0x74a36a: fn_0074a36a(c); return true;
    case 0x74a372: fn_0074a372(c); return true;
    case 0x74a382: fn_0074a382(c); return true;
    case 0x74a3a1: fn_0074a3a1(c); return true;
    case 0x74a3a6: fn_0074a3a6(c); return true;
    case 0x74a3ae: fn_0074a3ae(c); return true;
    case 0x74a3b3: fn_0074a3b3(c); return true;
    case 0x74a3c0: fn_0074a3c0(c); return true;
    case 0x74a3d5: fn_0074a3d5(c); return true;
    case 0x74a3f0: fn_0074a3f0(c); return true;
    case 0x74a3fb: fn_0074a3fb(c); return true;
    case 0x74a400: fn_0074a400(c); return true;
    case 0x74a409: fn_0074a409(c); return true;
    case 0x74a417: fn_0074a417(c); return true;
    case 0x74a420: fn_0074a420(c); return true;
    case 0x74a42a: fn_0074a42a(c); return true;
    case 0x74a440: fn_0074a440(c); return true;
    case 0x74a44e: fn_0074a44e(c); return true;
    case 0x74a45c: fn_0074a45c(c); return true;
    case 0x74a470: fn_0074a470(c); return true;
    case 0x74a485: fn_0074a485(c); return true;
    case 0x74a4a0: fn_0074a4a0(c); return true;
    case 0x74a4b4: fn_0074a4b4(c); return true;
    case 0x74a4bb: fn_0074a4bb(c); return true;
    case 0x74a4c8: fn_0074a4c8(c); return true;
    case 0x74a4e4: fn_0074a4e4(c); return true;
    case 0x74a500: fn_0074a500(c); return true;
    case 0x74a51c: fn_0074a51c(c); return true;
    case 0x74a538: fn_0074a538(c); return true;
    case 0x74a554: fn_0074a554(c); return true;
    case 0x74a570: fn_0074a570(c); return true;
    case 0x74a57d: fn_0074a57d(c); return true;
    case 0x74a599: fn_0074a599(c); return true;
    case 0x74a5b5: fn_0074a5b5(c); return true;
    case 0x74a5ce: fn_0074a5ce(c); return true;
    case 0x74a5e7: fn_0074a5e7(c); return true;
    case 0x74a600: fn_0074a600(c); return true;
    case 0x74a608: fn_0074a608(c); return true;
    case 0x74a617: fn_0074a617(c); return true;
    case 0x74a632: fn_0074a632(c); return true;
    case 0x74a649: fn_0074a649(c); return true;
    case 0x74a664: fn_0074a664(c); return true;
    case 0x74a66c: fn_0074a66c(c); return true;
    case 0x74a67b: fn_0074a67b(c); return true;
    case 0x74a696: fn_0074a696(c); return true;
    default: return false;
    }
}
