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
__attribute__((noinline)) void fn_0059f5aa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0059f5aa MOV EDI,dword ptr [ESP + 0x10] */
    c->r[3] = (c->r[4] + 0x28u);  /* 0059f5ae LEA EBX,dword ptr [ESP + 0x28] */
    c->eip = 0x59f5b2u; recomp_jump(c, 0x59f5bcu); return;  /* 0059f5b2 JMP 0x59f5bc */
}
__attribute__((noinline)) void fn_0059f5b4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0059f5b4 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[3] = (c->r[4] + 0x20u);  /* 0059f5b8 LEA EBX,dword ptr [ESP + 0x20] */
    c->eip = 0x59f5b8u; recomp_jump(c, 0x59f5bcu); return;
}
__attribute__((noinline)) void fn_0059f5bc(X86 *RECOMP_CTX c) {
    c->r[5] = 0x1u;  /* 0059f5bc MOV EBP,0x1 */
    c->eip = 0x59f5bcu; recomp_jump(c, 0x59f5c1u); return;
}
__attribute__((noinline)) void fn_0059f5c1(X86 *RECOMP_CTX c) {
    {   /* 0059f5c1 INC EDX */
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
    {   /* 0059f5c2 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0059f5c4 MOV dword ptr [ESP + 0x1c],EDX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59f5c8u; recomp_jump(c, 0x59f628u); return; }  /* 0059f5c8 JLE 0x59f628 */
    c->eip = 0x59f5c8u; recomp_jump(c, 0x59f5cau); return;
}
__attribute__((noinline)) void fn_0059f5ca(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0059f5ca LEA EBX,dword ptr [EBX] */
    c->eip = 0x59f5cau; recomp_jump(c, 0x59f5d0u); return;
}
__attribute__((noinline)) void fn_0059f5d0(X86 *RECOMP_CTX c) {
    {   /* 0059f5d0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59f5d2u; recomp_jump(c, 0x59f628u); return; }  /* 0059f5d2 JLE 0x59f628 */
    c->eip = 0x59f5d2u; recomp_jump(c, 0x59f5d4u); return;
}
__attribute__((noinline)) void fn_0059f5d4(X86 *RECOMP_CTX c) {
    {   /* 0059f5d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f5d6 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f5dbu);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x59f5d6u; recomp_jump(c, 0x59f5dbu); return;
}
__attribute__((noinline)) void fn_0059f5db(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0059f5db CDQ */
    {   /* 0059f5dc IDIV EDI */
        idiv32(c, (uint32_t)(c->r[7]), 0x59f5dcu);
        if (reob_fault) return;
    }
    {   /* 0059f5de ADD ESP,0x4 */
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
    {   /* 0059f5e1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[3];  /* 0059f5e3 MOV ESI,EBX */
    {   /* 0059f5e5 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59f5e7u; recomp_jump(c, 0x59f5fcu); return; }  /* 0059f5e7 JLE 0x59f5fc */
    c->eip = 0x59f5e7u; recomp_jump(c, 0x59f5e9u); return;
}
__attribute__((noinline)) void fn_0059f5e9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0059f5e9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x59f5e9u; recomp_jump(c, 0x59f5f0u); return;
}
__attribute__((noinline)) void fn_0059f5f0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0059f5f0 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0059f5f3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f5f5u; recomp_jump(c, 0x59f623u); return; }  /* 0059f5f5 JE 0x59f623 */
    c->eip = 0x59f5f5u; recomp_jump(c, 0x59f5f7u); return;
}
__attribute__((noinline)) void fn_0059f5f7(X86 *RECOMP_CTX c) {
    {   /* 0059f5f7 INC EAX */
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
    {   /* 0059f5f8 CMP EAX,EDX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59f5fau; recomp_jump(c, 0x59f5f0u); return; }  /* 0059f5fa JL 0x59f5f0 */
    c->eip = 0x59f5fau; recomp_jump(c, 0x59f5fcu); return;
}
__attribute__((noinline)) void fn_0059f5fc(X86 *RECOMP_CTX c) {
    {   /* 0059f5fc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f5feu; recomp_jump(c, 0x59f623u); return; }  /* 0059f5fe JE 0x59f623 */
    c->eip = 0x59f5feu; recomp_jump(c, 0x59f600u); return;
}
__attribute__((noinline)) void fn_0059f600(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0059f600 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0059f603 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f605u; recomp_jump(c, 0x59f60cu); return; }  /* 0059f605 JNE 0x59f60c */
    c->eip = 0x59f605u; recomp_jump(c, 0x59f607u); return;
}
__attribute__((noinline)) void fn_0059f607(X86 *RECOMP_CTX c) {
    {   /* 0059f607 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x59f60au; recomp_jump(c, 0x59f623u); return; }  /* 0059f60a JE 0x59f623 */
    c->eip = 0x59f60au; recomp_jump(c, 0x59f60cu); return;
}
__attribute__((noinline)) void fn_0059f60c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0059f60c MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0059f60e MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0059f612 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f613 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f618u);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x59f613u; recomp_jump(c, 0x59f618u); return;
}
__attribute__((noinline)) void fn_0059f618(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0059f618 MOV ECX,dword ptr [ESI] */
    {   /* 0059f61a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059f61b MOV ECX,EBX */
    {   /* 0059f61d CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f622u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x59f61du; recomp_jump(c, 0x59f622u); return;
}
__attribute__((noinline)) void fn_0059f622(X86 *RECOMP_CTX c) {
    {   /* 0059f622 DEC EDI */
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
    c->eip = 0x59f622u; recomp_jump(c, 0x59f623u); return;
}
__attribute__((noinline)) void fn_0059f623(X86 *RECOMP_CTX c) {
    {   /* 0059f623 DEC EBP */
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
    {   /* 0059f624 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x59f626u; recomp_jump(c, 0x59f5d0u); return; }  /* 0059f626 JG 0x59f5d0 */
    c->eip = 0x59f626u; recomp_jump(c, 0x59f628u); return;
}
__attribute__((noinline)) void fn_0059f628(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0059f628 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0059f62c CMP EDX,0x3 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59f62fu; recomp_jump(c, 0x59f584u); return; }  /* 0059f62f JL 0x59f584 */
    c->eip = 0x59f62fu; recomp_jump(c, 0x59f635u); return;
}
__attribute__((noinline)) void fn_0059f635(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0059f635 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0059f639 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059f63b CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x59f63du; recomp_jump(c, 0x59f656u); return; }  /* 0059f63d JE 0x59f656 */
    c->eip = 0x59f63du; recomp_jump(c, 0x59f63fu); return;
}
__attribute__((noinline)) void fn_0059f63f(X86 *RECOMP_CTX c) {
    ;  /* 0059f63f NOP */
    c->eip = 0x59f63fu; recomp_jump(c, 0x59f640u); return;
}
__attribute__((noinline)) void fn_0059f640(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0059f640 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 0059f643 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f644 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f649u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59f644u; recomp_jump(c, 0x59f649u); return;
}
__attribute__((noinline)) void fn_0059f649(X86 *RECOMP_CTX c) {
    {   /* 0059f649 ADD ESP,0x4 */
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
    {   /* 0059f64c CMP ESI,EDI */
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
    c->r[0] = c->r[6];  /* 0059f64e MOV EAX,ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0059f650 MOV dword ptr [ESP + 0x24],EAX */
    if (!c->eflags_zf) { c->eip = 0x59f654u; recomp_jump(c, 0x59f640u); return; }  /* 0059f654 JNE 0x59f640 */
    c->eip = 0x59f654u; recomp_jump(c, 0x59f656u); return;
}
__attribute__((noinline)) void fn_0059f656(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0059f656 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0059f65a CMP EAX,EDI */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 0059f65c MOV dword ptr [ESP + 0x20],EDI */
    if (c->eflags_zf) { c->eip = 0x59f660u; recomp_jump(c, 0x59f678u); return; }  /* 0059f660 JE 0x59f678 */
    c->eip = 0x59f660u; recomp_jump(c, 0x59f662u); return;
}
__attribute__((noinline)) void fn_0059f662(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0059f662 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 0059f665 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f666 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f66bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59f666u; recomp_jump(c, 0x59f66bu); return;
}
__attribute__((noinline)) void fn_0059f66b(X86 *RECOMP_CTX c) {
    {   /* 0059f66b ADD ESP,0x4 */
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
    {   /* 0059f66e CMP ESI,EDI */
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
    c->r[0] = c->r[6];  /* 0059f670 MOV EAX,ESI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0059f672 MOV dword ptr [ESP + 0x2c],EAX */
    if (!c->eflags_zf) { c->eip = 0x59f676u; recomp_jump(c, 0x59f662u); return; }  /* 0059f676 JNE 0x59f662 */
    c->eip = 0x59f676u; recomp_jump(c, 0x59f678u); return;
}
__attribute__((noinline)) void fn_0059f678(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0059f678 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0059f67c CMP EAX,EDI */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 0059f67e MOV dword ptr [ESP + 0x28],EDI */
    if (c->eflags_zf) { c->eip = 0x59f682u; recomp_jump(c, 0x59f69au); return; }  /* 0059f682 JE 0x59f69a */
    c->eip = 0x59f682u; recomp_jump(c, 0x59f684u); return;
}
__attribute__((noinline)) void fn_0059f684(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0059f684 MOV ESI,dword ptr [EAX + 0x4] */
    {   /* 0059f687 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f688 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f68du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59f688u; recomp_jump(c, 0x59f68du); return;
}
__attribute__((noinline)) void fn_0059f68d(X86 *RECOMP_CTX c) {
    {   /* 0059f68d ADD ESP,0x4 */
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
    {   /* 0059f690 CMP ESI,EDI */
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
    c->r[0] = c->r[6];  /* 0059f692 MOV EAX,ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0059f694 MOV dword ptr [ESP + 0x34],EAX */
    if (!c->eflags_zf) { c->eip = 0x59f698u; recomp_jump(c, 0x59f684u); return; }  /* 0059f698 JNE 0x59f684 */
    c->eip = 0x59f698u; recomp_jump(c, 0x59f69au); return;
}
__attribute__((noinline)) void fn_0059f69a(X86 *RECOMP_CTX c) {
    {   /* 0059f69a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059f69b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059f69c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x59f69cu; recomp_jump(c, 0x59f69du); return;
}
__attribute__((noinline)) void fn_0059f69d(X86 *RECOMP_CTX c) {
    {   /* 0059f69d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059f69e ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0059f6a1 RET 0x4 */
}
__attribute__((noinline)) void fn_0059f6c0(X86 *RECOMP_CTX c) {
    {   /* 0059f6c0 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f6c5 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f6cau);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59f6c5u; recomp_jump(c, 0x59f6cau); return;
}
__attribute__((noinline)) void fn_0059f6ca(X86 *RECOMP_CTX c) {
    {   /* 0059f6ca ADD ESP,0x4 */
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
    {   /* 0059f6cd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f6cfu; recomp_jump(c, 0x59f6f9u); return; }  /* 0059f6cf JE 0x59f6f9 */
    c->eip = 0x59f6cfu; recomp_jump(c, 0x59f6d1u); return;
}
__attribute__((noinline)) void fn_0059f6d1(X86 *RECOMP_CTX c) {
    {   /* 0059f6d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0059f6d2 MOV ECX,EAX */
    {   /* 0059f6d4 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f6d9u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59f6d4u; recomp_jump(c, 0x59f6d9u); return;
}
__attribute__((noinline)) void fn_0059f6d9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059f6d9 MOV ESI,EAX */
    {   /* 0059f6db TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f6ddu; recomp_jump(c, 0x59f6f8u); return; }  /* 0059f6dd JE 0x59f6f8 */
    c->eip = 0x59f6ddu; recomp_jump(c, 0x59f6dfu); return;
}
__attribute__((noinline)) void fn_0059f6df(X86 *RECOMP_CTX c) {
    {   /* 0059f6df PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4cu);  /* 0059f6e0 LEA ECX,dword ptr [ESI + 0x4c] */
    {   /* 0059f6e3 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f6e8u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x59f6e3u; recomp_jump(c, 0x59f6e8u); return;
}
__attribute__((noinline)) void fn_0059f6e8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0059f6e8 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0059f6ec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f6ed MOV ECX,ESI */
    {   /* 0059f6ef CALL 0x59f450 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f6f4u);
        recomp_call(c, 0x59f450u);
    }
    c->eip = 0x59f6efu; recomp_jump(c, 0x59f6f4u); return;
}
__attribute__((noinline)) void fn_0059f6f4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[7]));  /* 0059f6f4 MOV dword ptr [ESI + 0x44],EDI */
    {   /* 0059f6f7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x59f6f7u; recomp_jump(c, 0x59f6f8u); return;
}
__attribute__((noinline)) void fn_0059f6f8(X86 *RECOMP_CTX c) {
    {   /* 0059f6f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x59f6f8u; recomp_jump(c, 0x59f6f9u); return;
}
__attribute__((noinline)) void fn_0059f6f9(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059f6f9 RET */
}
__attribute__((noinline)) void fn_0059f700(X86 *RECOMP_CTX c) {
    {   /* 0059f700 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f702 PUSH 0x98289b */
        uint32_t v_ = 0x98289bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0059f707 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0059f70d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0059f70e MOV dword ptr FS:[0x0],ESP */
    {   /* 0059f715 SUB ESP,0x210 */
        uint32_t a_ = c->r[4], b_ = 0x210u;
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
    c->r[0] = rd32(0xad3404u);  /* 0059f71b MOV EAX,dword ptr [0xad3404] */
    {   /* 0059f720 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f721 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0059f722 MOV EDI,ECX */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0059f724 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0059f727 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x218u), (uint32_t)(c->r[0]));  /* 0059f72c MOV dword ptr [ESP + 0x218],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0059f733 MOV dword ptr [ESP + 0x14],EDI */
    {   /* 0059f737 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f73cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59f737u; recomp_jump(c, 0x59f73cu); return;
}
__attribute__((noinline)) void fn_0059f73c(X86 *RECOMP_CTX c) {
    {   /* 0059f73c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f741u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59f73cu; recomp_jump(c, 0x59f741u); return;
}
__attribute__((noinline)) void fn_0059f741(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4cu);  /* 0059f741 LEA ECX,dword ptr [EDI + 0x4c] */
    {   /* 0059f744 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059f746 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x59f748u; recomp_jump(c, 0x59f8b0u); return; }  /* 0059f748 JE 0x59f8b0 */
    c->eip = 0x59f748u; recomp_jump(c, 0x59f74eu); return;
}
__attribute__((noinline)) void fn_0059f74e(X86 *RECOMP_CTX c) {
    {   /* 0059f74e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    ;  /* 0059f74f NOP */
    c->eip = 0x59f74fu; recomp_jump(c, 0x59f750u); return;
}
__attribute__((noinline)) void fn_0059f750(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0059f750 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0059f753 CMP EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f755u; recomp_jump(c, 0x59f75bu); return; }  /* 0059f755 JNE 0x59f75b */
    c->eip = 0x59f755u; recomp_jump(c, 0x59f757u); return;
}
__attribute__((noinline)) void fn_0059f757(X86 *RECOMP_CTX c) {
    {   /* 0059f757 CMP dword ptr [ECX],EBX */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x59f759u; recomp_jump(c, 0x59f76du); return; }  /* 0059f759 JE 0x59f76d */
    c->eip = 0x59f759u; recomp_jump(c, 0x59f75bu); return;
}
__attribute__((noinline)) void fn_0059f75b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059f75b MOV ESI,EAX */
    {   /* 0059f75d DEC EAX */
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
    {   /* 0059f75e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59f760u; recomp_jump(c, 0x59f76du); return; }  /* 0059f760 JLE 0x59f76d */
    c->eip = 0x59f760u; recomp_jump(c, 0x59f762u); return;
}
__attribute__((noinline)) void fn_0059f762(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 0059f762 MOV ECX,EDX */
    {   /* 0059f764 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x59f766u; recomp_jump(c, 0x59f750u); return; }  /* 0059f766 JNE 0x59f750 */
    c->eip = 0x59f766u; recomp_jump(c, 0x59f768u); return;
}
__attribute__((noinline)) void fn_0059f768(X86 *RECOMP_CTX c) {
    c->eip = 0x59f768u; recomp_jump(c, 0x59f8a3u); return;  /* 0059f768 JMP 0x59f8a3 */
}
__attribute__((noinline)) void fn_0059f76d(X86 *RECOMP_CTX c) {
    {   /* 0059f76d CMP dword ptr [ECX + 0x4],EBX */
        uint32_t ad_ = (c->r[1] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x59f770u; recomp_jump(c, 0x59f77au); return; }  /* 0059f770 JNE 0x59f77a */
    c->eip = 0x59f770u; recomp_jump(c, 0x59f772u); return;
}
__attribute__((noinline)) void fn_0059f772(X86 *RECOMP_CTX c) {
    {   /* 0059f772 CMP dword ptr [ECX],EBX */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x59f774u; recomp_jump(c, 0x59f8a3u); return; }  /* 0059f774 JE 0x59f8a3 */
    c->eip = 0x59f774u; recomp_jump(c, 0x59f77au); return;
}
__attribute__((noinline)) void fn_0059f77a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 0059f77a MOV ESI,dword ptr [ECX] */
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0059f77c MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0059f77f CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x59f781u; recomp_jump(c, 0x59f788u); return; }  /* 0059f781 JNE 0x59f788 */
    c->eip = 0x59f781u; recomp_jump(c, 0x59f783u); return;
}
__attribute__((noinline)) void fn_0059f783(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0059f783 MOV EAX,0x9eb416 */
    c->eip = 0x59f783u; recomp_jump(c, 0x59f788u); return;
}
__attribute__((noinline)) void fn_0059f788(X86 *RECOMP_CTX c) {
    {   /* 0059f788 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f789 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f78a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0059f78b LEA ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0059f78f MOV dword ptr [ESP + 0x18],EBX */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[3]));  /* 0059f793 MOV word ptr [ESP + 0x1c],BX */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[3]));  /* 0059f798 MOV word ptr [ESP + 0x1e],BX */
    {   /* 0059f79d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f7a2u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x59f79du; recomp_jump(c, 0x59f7a2u); return;
}
__attribute__((noinline)) void fn_0059f7a2(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0059f7a2 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0059f7a6 PUSH 0xa28b14 */
        uint32_t v_ = 0xa28b14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f7ab PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x230u), (uint32_t)(c->r[3]));  /* 0059f7ac MOV dword ptr [ESP + 0x230],EBX */
    {   /* 0059f7b3 CALL 0x9628f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f7b8u);
        recomp_call(c, 0x9628f0u);
    }
    c->eip = 0x59f7b3u; recomp_jump(c, 0x59f7b8u); return;
}
__attribute__((noinline)) void fn_0059f7b8(X86 *RECOMP_CTX c) {
    {   /* 0059f7b8 ADD ESP,0x8 */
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
    {   /* 0059f7bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f7bdu; recomp_jump(c, 0x59f7eau); return; }  /* 0059f7bd JNE 0x59f7ea */
    c->eip = 0x59f7bdu; recomp_jump(c, 0x59f7bfu); return;
}
__attribute__((noinline)) void fn_0059f7bf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0059f7bf MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0059f7c2 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x59f7c4u; recomp_jump(c, 0x59f7cbu); return; }  /* 0059f7c4 JNE 0x59f7cb */
    c->eip = 0x59f7c4u; recomp_jump(c, 0x59f7c6u); return;
}
__attribute__((noinline)) void fn_0059f7c6(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0059f7c6 MOV EAX,0x9eb416 */
    c->eip = 0x59f7c6u; recomp_jump(c, 0x59f7cbu); return;
}
__attribute__((noinline)) void fn_0059f7cb(X86 *RECOMP_CTX c) {
    {   /* 0059f7cb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f7cc MOV ECX,ESI */
    {   /* 0059f7ce CALL 0x4ef7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f7d3u);
        recomp_call(c, 0x4ef7e0u);
    }
    c->eip = 0x59f7ceu; recomp_jump(c, 0x59f7d3u); return;
}
__attribute__((noinline)) void fn_0059f7d3(X86 *RECOMP_CTX c) {
    {   /* 0059f7d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0059f7d4 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0059f7d8 PUSH 0x9eb48c */
        uint32_t v_ = 0x9eb48cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f7dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f7de CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f7e3u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x59f7deu; recomp_jump(c, 0x59f7e3u); return;
}
__attribute__((noinline)) void fn_0059f7e3(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 0059f7e3 MOV EBP,dword ptr [ESP + 0x20] */
    {   /* 0059f7e7 ADD ESP,0x10 */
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
    c->eip = 0x59f7e7u; recomp_jump(c, 0x59f7eau); return;
}
__attribute__((noinline)) void fn_0059f7ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0059f7ea MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0059f7ed PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f7ee PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f7f3 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f7f8u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59f7f3u; recomp_jump(c, 0x59f7f8u); return;
}
__attribute__((noinline)) void fn_0059f7f8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 0059f7f8 MOV EDX,dword ptr [ESI + 0x24] */
    {   /* 0059f7fb ADD ESI,0x24 */
        uint32_t a_ = c->r[6], b_ = 0x24u;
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
    {   /* 0059f7fe PUSH 0x43534544 */
        uint32_t v_ = 0x43534544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f803 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f804 MOV ECX,ESI */
    {   /* 0059f806 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x59f809u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59f806u; recomp_jump(c, 0x59f809u); return;
}
__attribute__((noinline)) void fn_0059f809(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x1u);  /* 0059f809 LEA ECX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 0059f80c LEA ESP,dword ptr [ESP] */
    c->eip = 0x59f80cu; recomp_jump(c, 0x59f810u); return;
}
__attribute__((noinline)) void fn_0059f810(X86 *RECOMP_CTX c) {
L_0059f810: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0059f810 MOV DL,byte ptr [EAX] */
    {   /* 0059f812 INC EAX */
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
    {   /* 0059f813 CMP DL,BL */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0059f810u); }  /* 0059f815 JNE 0x59f810 */
    c->eip = 0x59f815u; recomp_jump(c, 0x59f817u); return;
}
__attribute__((noinline)) void fn_0059f817(X86 *RECOMP_CTX c) {
    {   /* 0059f817 SUB EAX,ECX */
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
    {   /* 0059f819 PUSH 0x43534544 */
        uint32_t v_ = 0x43534544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0059f81e MOV EDI,EAX */
    c->r[0] = rd32(c->r[6]);  /* 0059f820 MOV EAX,dword ptr [ESI] */
    {   /* 0059f822 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f823 MOV ECX,ESI */
    {   /* 0059f825 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x59f828u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59f825u; recomp_jump(c, 0x59f828u); return;
}
__attribute__((noinline)) void fn_0059f828(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0059f828 LEA EDX,dword ptr [ESP + 0x1c] */
    c->r[4] = c->r[4];  /* 0059f82c LEA ESP,dword ptr [ESP] */
    c->eip = 0x59f82cu; recomp_jump(c, 0x59f830u); return;
}
__attribute__((noinline)) void fn_0059f830(X86 *RECOMP_CTX c) {
L_0059f830: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0059f830 MOV CL,byte ptr [EAX] */
    {   /* 0059f832 INC EAX */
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
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[1]));  /* 0059f833 MOV byte ptr [EDX],CL */
    {   /* 0059f835 INC EDX */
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
    {   /* 0059f836 CMP CL,BL */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0059f830u); }  /* 0059f838 JNE 0x59f830 */
    c->eip = 0x59f838u; recomp_jump(c, 0x59f83au); return;
}
__attribute__((noinline)) void fn_0059f83a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + c->r[7] + 0x1bu))) & 0xffu);  /* 0059f83a MOV DL,byte ptr [ESP + EDI*0x1 + 0x1b] */
    c->r[0] = (c->r[4] + c->r[7] + 0x1bu);  /* 0059f83e LEA EAX,dword ptr [ESP + EDI*0x1 + 0x1b] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0xau) & 0xffu);  /* 0059f842 MOV CL,0xa */
    {   /* 0059f844 CMP DL,CL */
        uint32_t a_ = (uint8_t)c->r[2], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f846u; recomp_jump(c, 0x59f84au); return; }  /* 0059f846 JNE 0x59f84a */
    c->eip = 0x59f846u; recomp_jump(c, 0x59f848u); return;
}
__attribute__((noinline)) void fn_0059f848(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[3]));  /* 0059f848 MOV byte ptr [EAX],BL */
    c->eip = 0x59f848u; recomp_jump(c, 0x59f84au); return;
}
__attribute__((noinline)) void fn_0059f84a(X86 *RECOMP_CTX c) {
    {   /* 0059f84a CMP byte ptr [EAX + -0x1],CL */
        uint32_t ad_ = (c->r[0] + 0xffffffffu);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f84du; recomp_jump(c, 0x59f852u); return; }  /* 0059f84d JNE 0x59f852 */
    c->eip = 0x59f84du; recomp_jump(c, 0x59f84fu); return;
}
__attribute__((noinline)) void fn_0059f84f(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0xffffffffu), (uint8_t)((uint8_t)c->r[3]));  /* 0059f84f MOV byte ptr [EAX + -0x1],BL */
    c->eip = 0x59f84fu; recomp_jump(c, 0x59f852u); return;
}
__attribute__((noinline)) void fn_0059f852(X86 *RECOMP_CTX c) {
    {   /* 0059f852 CMP byte ptr [EAX + -0x2],CL */
        uint32_t ad_ = (c->r[0] + 0xfffffffeu);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f855u; recomp_jump(c, 0x59f85au); return; }  /* 0059f855 JNE 0x59f85a */
    c->eip = 0x59f855u; recomp_jump(c, 0x59f857u); return;
}
__attribute__((noinline)) void fn_0059f857(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0xfffffffeu), (uint8_t)((uint8_t)c->r[3]));  /* 0059f857 MOV byte ptr [EAX + -0x2],BL */
    c->eip = 0x59f857u; recomp_jump(c, 0x59f85au); return;
}
__attribute__((noinline)) void fn_0059f85a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0059f85a MOV ECX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0059f85e MOV ECX,dword ptr [ECX + 0x4] */
    c->r[2] = (c->r[4] + 0x1cu);  /* 0059f861 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0059f865 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f866 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f86b CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f870u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59f86bu; recomp_jump(c, 0x59f870u); return;
}
__attribute__((noinline)) void fn_0059f870(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x230u));  /* 0059f870 MOV ESI,dword ptr [ESP + 0x230] */
    {   /* 0059f877 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f87c MOV ECX,ESI */
    {   /* 0059f87e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f883u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59f87eu; recomp_jump(c, 0x59f883u); return;
}
__attribute__((noinline)) void fn_0059f883(X86 *RECOMP_CTX c) {
    {   /* 0059f883 FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0059f889 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f88a MOV ECX,ESI */
    {   /* 0059f88c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059f88f PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f894 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f899u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59f894u; recomp_jump(c, 0x59f899u); return;
}
__attribute__((noinline)) void fn_0059f899(X86 *RECOMP_CTX c) {
    {   /* 0059f899 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f89a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f89fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59f89au; recomp_jump(c, 0x59f89fu); return;
}
__attribute__((noinline)) void fn_0059f89f(X86 *RECOMP_CTX c) {
    {   /* 0059f89f ADD ESP,0x4 */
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
    {   /* 0059f8a2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x59f8a2u; recomp_jump(c, 0x59f8a3u); return;
}
__attribute__((noinline)) void fn_0059f8a3(X86 *RECOMP_CTX c) {
    {   /* 0059f8a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x59f8a4u; recomp_jump(c, 0x59f8b0u); return;  /* 0059f8a4 JMP 0x59f8b0 */
}
__attribute__((noinline)) void fn_0059f8b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x218u));  /* 0059f8b0 MOV ECX,dword ptr [ESP + 0x218] */
    {   /* 0059f8b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0059f8b8 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x210u));  /* 0059f8bf MOV ECX,dword ptr [ESP + 0x210] */
    {   /* 0059f8c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059f8c7 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x59f8ccu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x59f8c7u; recomp_jump(c, 0x59f8ccu); return;
}
__attribute__((noinline)) void fn_0059f8cc(X86 *RECOMP_CTX c) {
    {   /* 0059f8cc ADD ESP,0x21c */
        uint32_t a_ = c->r[4], b_ = 0x21cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0059f8d2 RET 0x4 */
}
__attribute__((noinline)) void fn_0059f8e0(X86 *RECOMP_CTX c) {
    {   /* 0059f8e0 SUB ESP,0x8 */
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
    {   /* 0059f8e3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f8e4 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f8e9 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f8eeu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59f8e9u; recomp_jump(c, 0x59f8eeu); return;
}
__attribute__((noinline)) void fn_0059f8ee(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059f8ee MOV ESI,EAX */
    {   /* 0059f8f0 ADD ESP,0x4 */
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
    {   /* 0059f8f3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0059f8f5 MOV dword ptr [ESP + 0x8],ESI */
    if (c->eflags_zf) { c->eip = 0x59f8f9u; recomp_jump(c, 0x59fa8eu); return; }  /* 0059f8f9 JE 0x59fa8e */
    c->eip = 0x59f8f9u; recomp_jump(c, 0x59f8ffu); return;
}
__attribute__((noinline)) void fn_0059f8ff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059f8ff MOV ECX,ESI */
    {   /* 0059f901 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f906u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59f901u; recomp_jump(c, 0x59f906u); return;
}
__attribute__((noinline)) void fn_0059f906(X86 *RECOMP_CTX c) {
    {   /* 0059f906 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f908u; recomp_jump(c, 0x59fa8eu); return; }  /* 0059f908 JE 0x59fa8e */
    c->eip = 0x59f908u; recomp_jump(c, 0x59f90eu); return;
}
__attribute__((noinline)) void fn_0059f90e(X86 *RECOMP_CTX c) {
    {   /* 0059f90e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f90f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f910 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f911 MOV ECX,ESI */
    {   /* 0059f913 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f918u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59f913u; recomp_jump(c, 0x59f918u); return;
}
__attribute__((noinline)) void fn_0059f918(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059f918 MOV ESI,EAX */
    c->r[7] = rd32((c->r[6] + 0x54u));  /* 0059f91a MOV EDI,dword ptr [ESI + 0x54] */
    {   /* 0059f91d CALL dword ptr [0x9eb0bc] */
        uint32_t t_ = rd32(0x9eb0bcu);
        c->r[4] -= 4; wr32(c->r[4], 0x59f923u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59f91du; recomp_jump(c, 0x59f923u); return;
}
__attribute__((noinline)) void fn_0059f923(X86 *RECOMP_CTX c) {
    {   /* 0059f923 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059f924 MOV ECX,EDI */
    {   /* 0059f926 CALL 0x475ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f92bu);
        recomp_call(c, 0x475ea0u);
    }
    c->eip = 0x59f926u; recomp_jump(c, 0x59f92bu); return;
}
__attribute__((noinline)) void fn_0059f92b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x54u));  /* 0059f92b MOV EDI,dword ptr [ESI + 0x54] */
    c->r[5] = rd32((c->r[7] + 0x10u));  /* 0059f92e MOV EBP,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 0059f931 MOV ECX,dword ptr [ESI + 0x68] */
    c->r[3] = rd32((c->r[6] + 0x6cu));  /* 0059f934 MOV EBX,dword ptr [ESI + 0x6c] */
    c->r[2] = rd32(0xae2d70u);  /* 0059f937 MOV EDX,dword ptr [0xae2d70] */
    c->r[0] = c->r[5];  /* 0059f93d MOV EAX,EBP */
    {   /* 0059f93f SUB EAX,ECX */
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
    c->r[1] = c->r[5];  /* 0059f941 MOV ECX,EBP */
    {   /* 0059f943 SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 0059f945 CMP EAX,EDX */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59f947u; recomp_jump(c, 0x59f94eu); return; }  /* 0059f947 JLE 0x59f94e */
    c->eip = 0x59f947u; recomp_jump(c, 0x59f949u); return;
}
__attribute__((noinline)) void fn_0059f949(X86 *RECOMP_CTX c) {
    {   /* 0059f949 INC dword ptr [ESI + 0x64] */
        uint32_t ad_ = (c->r[6] + 0x64u);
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
    c->eip = 0x59f94cu; recomp_jump(c, 0x59f971u); return;  /* 0059f94c JMP 0x59f971 */
}
__attribute__((noinline)) void fn_0059f94e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x64u));  /* 0059f94e MOV EDX,dword ptr [ESI + 0x64] */
    {   /* 0059f951 CMP EDX,dword ptr [ESI + 0x3c] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[6] + 0x3cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59f954u; recomp_jump(c, 0x59f971u); return; }  /* 0059f954 JGE 0x59f971 */
    c->eip = 0x59f954u; recomp_jump(c, 0x59f956u); return;
}
__attribute__((noinline)) void fn_0059f956(X86 *RECOMP_CTX c) {
    {   /* 0059f956 CMP EAX,dword ptr [0xae2db4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xae2db4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x59f95cu; recomp_jump(c, 0x59f96du); return; }  /* 0059f95c JG 0x59f96d */
    c->eip = 0x59f95cu; recomp_jump(c, 0x59f95eu); return;
}
__attribute__((noinline)) void fn_0059f95e(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[6] + 0x70u))) & 0xffu);  /* 0059f95e MOV BL,byte ptr [ESI + 0x70] */
    {   /* 0059f961 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f963u; recomp_jump(c, 0x59f971u); return; }  /* 0059f963 JE 0x59f971 */
    c->eip = 0x59f963u; recomp_jump(c, 0x59f965u); return;
}
__attribute__((noinline)) void fn_0059f965(X86 *RECOMP_CTX c) {
    {   /* 0059f965 CMP EAX,dword ptr [0xae2d64] */
        uint32_t a_ = c->r[0], b_ = rd32(0xae2d64u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59f96bu; recomp_jump(c, 0x59f971u); return; }  /* 0059f96b JLE 0x59f971 */
    c->eip = 0x59f96bu; recomp_jump(c, 0x59f96du); return;
}
__attribute__((noinline)) void fn_0059f96d(X86 *RECOMP_CTX c) {
    {   /* 0059f96d INC EDX */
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
    wr32((c->r[6] + 0x64u), (uint32_t)(c->r[2]));  /* 0059f96e MOV dword ptr [ESI + 0x64],EDX */
    c->eip = 0x59f96eu; recomp_jump(c, 0x59f971u); return;
}
__attribute__((noinline)) void fn_0059f971(X86 *RECOMP_CTX c) {
    {   /* 0059f971 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0059f973 MOV dword ptr [ESP + 0x10],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0059f977 FILD dword ptr [ESP + 0x10] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59f97bu; recomp_jump(c, 0x59f983u); return; }  /* 0059f97b JGE 0x59f983 */
    c->eip = 0x59f97bu; recomp_jump(c, 0x59f97du); return;
}
__attribute__((noinline)) void fn_0059f97d(X86 *RECOMP_CTX c) {
    {   /* 0059f97d FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x59f97du; recomp_jump(c, 0x59f983u); return;
}
__attribute__((noinline)) void fn_0059f983(X86 *RECOMP_CTX c) {
    {   /* 0059f983 FMUL float ptr [0x9ebf1c] */
        double v_ = (double)rdf32(0x9ebf1cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0059f989 FSUBR float ptr [ESI + 0x40] */
        double v_ = (double)rdf32((c->r[6] + 0x40u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    wrf32((c->r[6] + 0x40u), fto_float(c, ST(c, 0)));  /* 0059f98c FST float ptr [ESI + 0x40] */
    {   /* 0059f98f FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059f995 FNSTSW AX */
    {   /* 0059f997 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x59f99au; recomp_jump(c, 0x59f9a8u); return; }  /* 0059f99a JNP 0x59f9a8 */
    c->eip = 0x59f99au; recomp_jump(c, 0x59f99cu); return;
}
__attribute__((noinline)) void fn_0059f99c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0059f99c MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 0059f9a0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f9a2u; recomp_jump(c, 0x59f9a8u); return; }  /* 0059f9a2 JNE 0x59f9a8 */
    c->eip = 0x59f9a2u; recomp_jump(c, 0x59f9a4u); return;
}
__attribute__((noinline)) void fn_0059f9a4(X86 *RECOMP_CTX c) {
    {   /* 0059f9a4 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x59f9a6u; recomp_jump(c, 0x59f9aau); return;  /* 0059f9a6 JMP 0x59f9aa */
}
__attribute__((noinline)) void fn_0059f9a8(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059f9a8 MOV BL,0x1 */
    c->eip = 0x59f9a8u; recomp_jump(c, 0x59f9aau); return;
}
__attribute__((noinline)) void fn_0059f9aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x64u));  /* 0059f9aa MOV EAX,dword ptr [ESI + 0x64] */
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0059f9ad MOV ECX,dword ptr [ESI + 0x60] */
    {   /* 0059f9b0 CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x59f9b2u; recomp_jump(c, 0x59f9bcu); return; }  /* 0059f9b2 JNE 0x59f9bc */
    c->eip = 0x59f9b2u; recomp_jump(c, 0x59f9b4u); return;
}
__attribute__((noinline)) void fn_0059f9b4(X86 *RECOMP_CTX c) {
    {   /* 0059f9b4 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f9b6u; recomp_jump(c, 0x59fa66u); return; }  /* 0059f9b6 JE 0x59fa66 */
    c->eip = 0x59f9b6u; recomp_jump(c, 0x59f9bcu); return;
}
__attribute__((noinline)) void fn_0059f9bc(X86 *RECOMP_CTX c) {
    {   /* 0059f9bc CMP ECX,0x64 */
        uint32_t a_ = c->r[1], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59f9bfu; recomp_jump(c, 0x59fa66u); return; }  /* 0059f9bf JGE 0x59fa66 */
    c->eip = 0x59f9bfu; recomp_jump(c, 0x59f9c5u); return;
}
__attribute__((noinline)) void fn_0059f9c5(X86 *RECOMP_CTX c) {
    {   /* 0059f9c5 CMP ECX,EAX */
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
    if (c->eflags_zf) { c->eip = 0x59f9c7u; recomp_jump(c, 0x59f9d2u); return; }  /* 0059f9c7 JE 0x59f9d2 */
    c->eip = 0x59f9c7u; recomp_jump(c, 0x59f9c9u); return;
}
__attribute__((noinline)) void fn_0059f9c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x10u));  /* 0059f9c9 MOV ECX,dword ptr [EDI + 0x10] */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[1]));  /* 0059f9cc MOV dword ptr [ESI + 0x68],ECX */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 0059f9cf MOV dword ptr [ESI + 0x60],EAX */
    c->eip = 0x59f9cfu; recomp_jump(c, 0x59f9d2u); return;
}
__attribute__((noinline)) void fn_0059f9d2(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + 0x60u)));  /* 0059f9d2 FILD dword ptr [ESI + 0x60] */
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0059f9d5 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[1] = c->r[7];  /* 0059f9d9 MOV ECX,EDI */
    {   /* 0059f9db FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0059f9df MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0059f9e3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f9e4 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f9e9 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f9eeu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59f9e9u; recomp_jump(c, 0x59f9eeu); return;
}
__attribute__((noinline)) void fn_0059f9ee(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0059f9ee FLD float ptr [ESP + 0x10] */
    {   /* 0059f9f2 FCOMP float ptr [0xa28b24] */
        fcom(c, ST(c, 0), (double)rdf32(0xa28b24u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059f9f8 FNSTSW AX */
    {   /* 0059f9fa TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59f9fdu; recomp_jump(c, 0x59fa66u); return; }  /* 0059f9fd JP 0x59fa66 */
    c->eip = 0x59f9fdu; recomp_jump(c, 0x59f9ffu); return;
}
__attribute__((noinline)) void fn_0059f9ff(X86 *RECOMP_CTX c) {
    {   /* 0059f9ff TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fa01u; recomp_jump(c, 0x59fa34u); return; }  /* 0059fa01 JE 0x59fa34 */
    c->eip = 0x59fa01u; recomp_jump(c, 0x59fa03u); return;
}
__attribute__((noinline)) void fn_0059fa03(X86 *RECOMP_CTX c) {
    {   /* 0059fa03 CALL 0x4046b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fa08u);
        recomp_call(c, 0x4046b0u);
    }
    c->eip = 0x59fa03u; recomp_jump(c, 0x59fa08u); return;
}
__attribute__((noinline)) void fn_0059fa08(X86 *RECOMP_CTX c) {
    {   /* 0059fa08 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fa0au; recomp_jump(c, 0x59fa24u); return; }  /* 0059fa0a JE 0x59fa24 */
    c->eip = 0x59fa0au; recomp_jump(c, 0x59fa0cu); return;
}
__attribute__((noinline)) void fn_0059fa0c(X86 *RECOMP_CTX c) {
    {   /* 0059fa0c CALL 0x4046b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fa11u);
        recomp_call(c, 0x4046b0u);
    }
    c->eip = 0x59fa0cu; recomp_jump(c, 0x59fa11u); return;
}
__attribute__((noinline)) void fn_0059fa11(X86 *RECOMP_CTX c) {
    {   /* 0059fa11 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fa13u; recomp_jump(c, 0x59fa34u); return; }  /* 0059fa13 JE 0x59fa34 */
    c->eip = 0x59fa13u; recomp_jump(c, 0x59fa15u); return;
}
__attribute__((noinline)) void fn_0059fa15(X86 *RECOMP_CTX c) {
    {   /* 0059fa15 CALL 0x4046b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fa1au);
        recomp_call(c, 0x4046b0u);
    }
    c->eip = 0x59fa15u; recomp_jump(c, 0x59fa1au); return;
}
__attribute__((noinline)) void fn_0059fa1a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfcu));  /* 0059fa1a MOV ECX,dword ptr [EAX + 0xfc] */
    {   /* 0059fa20 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59fa22u; recomp_jump(c, 0x59fa34u); return; }  /* 0059fa22 JNE 0x59fa34 */
    c->eip = 0x59fa22u; recomp_jump(c, 0x59fa24u); return;
}
__attribute__((noinline)) void fn_0059fa24(X86 *RECOMP_CTX c) {
    {   /* 0059fa24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fa25 MOV ECX,ESI */
    {   /* 0059fa27 CALL 0x59f700 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fa2cu);
        recomp_call(c, 0x59f700u);
    }
    c->eip = 0x59fa27u; recomp_jump(c, 0x59fa2cu); return;
}
__attribute__((noinline)) void fn_0059fa2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae2da4u);  /* 0059fa2c MOV EAX,dword ptr [0xae2da4] */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 0059fa31 MOV dword ptr [ESI + 0x40],EAX */
    c->eip = 0x59fa31u; recomp_jump(c, 0x59fa34u); return;
}
__attribute__((noinline)) void fn_0059fa34(X86 *RECOMP_CTX c) {
    {   /* 0059fa34 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fa36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fa38 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fa3du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59fa38u; recomp_jump(c, 0x59fa3du); return;
}
__attribute__((noinline)) void fn_0059fa3d(X86 *RECOMP_CTX c) {
    {   /* 0059fa3d ADD ESP,0x8 */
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
    {   /* 0059fa40 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fa42u; recomp_jump(c, 0x59fa66u); return; }  /* 0059fa42 JE 0x59fa66 */
    c->eip = 0x59fa42u; recomp_jump(c, 0x59fa44u); return;
}
__attribute__((noinline)) void fn_0059fa44(X86 *RECOMP_CTX c) {
    {   /* 0059fa44 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fa46 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fa48 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fa4du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59fa48u; recomp_jump(c, 0x59fa4du); return;
}
__attribute__((noinline)) void fn_0059fa4d(X86 *RECOMP_CTX c) {
    {   /* 0059fa4d ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0059fa50 MOV ECX,EAX */
    {   /* 0059fa52 CALL 0x5773a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fa57u);
        recomp_call(c, 0x5773a0u);
    }
    c->eip = 0x59fa52u; recomp_jump(c, 0x59fa57u); return;
}
__attribute__((noinline)) void fn_0059fa57(X86 *RECOMP_CTX c) {
    {   /* 0059fa57 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fa59 CALL 0x56c5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fa5eu);
        recomp_call(c, 0x56c5f0u);
    }
    c->eip = 0x59fa59u; recomp_jump(c, 0x59fa5eu); return;
}
__attribute__((noinline)) void fn_0059fa5e(X86 *RECOMP_CTX c) {
    {   /* 0059fa5e ADD ESP,0x4 */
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
    {   /* 0059fa61 CALL 0x56c640 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fa66u);
        recomp_call(c, 0x56c640u);
    }
    c->eip = 0x59fa61u; recomp_jump(c, 0x59fa66u); return;
}
__attribute__((noinline)) void fn_0059fa66(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x6cu), (uint32_t)(c->r[5]));  /* 0059fa66 MOV dword ptr [ESI + 0x6c],EBP */
    c->r[1] = rd32(0xad51a8u);  /* 0059fa69 MOV ECX,dword ptr [0xad51a8] */
    c->r[6] = rd32((c->r[1] + 0x10u));  /* 0059fa6f MOV ESI,dword ptr [ECX + 0x10] */
    {   /* 0059fa72 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x59fa78u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59fa72u; recomp_jump(c, 0x59fa78u); return;
}
__attribute__((noinline)) void fn_0059fa78(X86 *RECOMP_CTX c) {
    {   /* 0059fa78 CMP EAX,ESI */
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
    {   /* 0059fa7a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059fa7b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059fa7c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x59fa7du; recomp_jump(c, 0x59fa8eu); return; }  /* 0059fa7d JNE 0x59fa8e */
    c->eip = 0x59fa7du; recomp_jump(c, 0x59fa7fu); return;
}
__attribute__((noinline)) void fn_0059fa7f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 0059fa7f MOV ECX,dword ptr [0xad51a8] */
    {   /* 0059fa85 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059fa86 ADD ESP,0x8 */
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
    c->eip = 0x59fa89u; recomp_jump(c, 0x463110u); return;  /* 0059fa89 JMP 0x463110 */
}
__attribute__((noinline)) void fn_0059fa8e(X86 *RECOMP_CTX c) {
    {   /* 0059fa8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059fa8f ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059fa92 RET */
}
__attribute__((noinline)) void fn_0059faa0(X86 *RECOMP_CTX c) {
    {   /* 0059faa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059faa1 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059faa6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59faabu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59faa6u; recomp_jump(c, 0x59faabu); return;
}
__attribute__((noinline)) void fn_0059faab(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059faab MOV ESI,EAX */
    {   /* 0059faad ADD ESP,0x4 */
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
    {   /* 0059fab0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fab2u; recomp_jump(c, 0x59fb06u); return; }  /* 0059fab2 JE 0x59fb06 */
    c->eip = 0x59fab2u; recomp_jump(c, 0x59fab4u); return;
}
__attribute__((noinline)) void fn_0059fab4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059fab4 MOV ECX,ESI */
    {   /* 0059fab6 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fabbu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59fab6u; recomp_jump(c, 0x59fabbu); return;
}
__attribute__((noinline)) void fn_0059fabb(X86 *RECOMP_CTX c) {
    {   /* 0059fabb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fabdu; recomp_jump(c, 0x59fb06u); return; }  /* 0059fabd JE 0x59fb06 */
    c->eip = 0x59fabdu; recomp_jump(c, 0x59fabfu); return;
}
__attribute__((noinline)) void fn_0059fabf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51b0u);  /* 0059fabf MOV EAX,dword ptr [0xad51b0] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x51u))) & 0xffu);  /* 0059fac4 MOV CL,byte ptr [EAX + 0x51] */
    {   /* 0059fac7 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59fac9u; recomp_jump(c, 0x59fb06u); return; }  /* 0059fac9 JNE 0x59fb06 */
    c->eip = 0x59fac9u; recomp_jump(c, 0x59facbu); return;
}
__attribute__((noinline)) void fn_0059facb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x52u))) & 0xffu);  /* 0059facb MOV CL,byte ptr [EAX + 0x52] */
    {   /* 0059face TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59fad0u; recomp_jump(c, 0x59fb06u); return; }  /* 0059fad0 JNE 0x59fb06 */
    c->eip = 0x59fad0u; recomp_jump(c, 0x59fad2u); return;
}
__attribute__((noinline)) void fn_0059fad2(X86 *RECOMP_CTX c) {
    {   /* 0059fad2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fad3 MOV ECX,ESI */
    {   /* 0059fad5 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fadau);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59fad5u; recomp_jump(c, 0x59fadau); return;
}
__attribute__((noinline)) void fn_0059fada(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059fada MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0059fadc MOV EAX,dword ptr [ESI + 0x60] */
    c->r[7] = 0x64u;  /* 0059fadf MOV EDI,0x64 */
    {   /* 0059fae4 CMP EAX,EDI */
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
    wr8((c->r[6] + 0x70u), (uint8_t)(0x1u));  /* 0059fae6 MOV byte ptr [ESI + 0x70],0x1 */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[7]));  /* 0059faea MOV dword ptr [ESI + 0x3c],EDI */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59faedu; recomp_jump(c, 0x59fb01u); return; }  /* 0059faed JGE 0x59fb01 */
    c->eip = 0x59faedu; recomp_jump(c, 0x59faefu); return;
}
__attribute__((noinline)) void fn_0059faef(X86 *RECOMP_CTX c) {
    ;  /* 0059faef NOP */
    c->eip = 0x59faefu; recomp_jump(c, 0x59faf0u); return;
}
__attribute__((noinline)) void fn_0059faf0(X86 *RECOMP_CTX c) {
    {   /* 0059faf0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059faf2 CALL 0x59f8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59faf7u);
        recomp_call(c, 0x59f8e0u);
    }
    c->eip = 0x59faf2u; recomp_jump(c, 0x59faf7u); return;
}
__attribute__((noinline)) void fn_0059faf7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0059faf7 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 0059fafa ADD ESP,0x4 */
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
    {   /* 0059fafd CMP EAX,EDI */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59faffu; recomp_jump(c, 0x59faf0u); return; }  /* 0059faff JL 0x59faf0 */
    c->eip = 0x59faffu; recomp_jump(c, 0x59fb01u); return;
}
__attribute__((noinline)) void fn_0059fb01(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x70u), (uint8_t)(0x0u));  /* 0059fb01 MOV byte ptr [ESI + 0x70],0x0 */
    {   /* 0059fb05 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x59fb05u; recomp_jump(c, 0x59fb06u); return;
}
__attribute__((noinline)) void fn_0059fb06(X86 *RECOMP_CTX c) {
    {   /* 0059fb06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059fb07 RET */
}
__attribute__((noinline)) void fn_0059fb10(X86 *RECOMP_CTX c) {
    {   /* 0059fb10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fb12 PUSH 0x9828b8 */
        uint32_t v_ = 0x9828b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0059fb17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0059fb1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0059fb1e MOV dword ptr FS:[0x0],ESP */
    {   /* 0059fb25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fb26 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fb27 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0059fb28 MOV EBX,ECX */
    {   /* 0059fb2a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fb2b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0059fb2c MOV dword ptr [ESP + 0x10],EBX */
    wr32(c->r[3], (uint32_t)(0xa28a9cu));  /* 0059fb30 MOV dword ptr [EBX],0xa28a9c */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0059fb36 MOV dword ptr [ESP + 0x1c],0x0 */
    wr32((c->r[3] + 0x3cu), (uint32_t)(0x64u));  /* 0059fb3e MOV dword ptr [EBX + 0x3c],0x64 */
    {   /* 0059fb45 CALL 0x40fd50 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fb4au);
        recomp_call(c, 0x40fd50u);
    }
    c->eip = 0x59fb45u; recomp_jump(c, 0x59fb4au); return;
}
__attribute__((noinline)) void fn_0059fb4a(X86 *RECOMP_CTX c) {
    {   /* 0059fb4a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59fb4cu; recomp_jump(c, 0x59fb53u); return; }  /* 0059fb4c JNE 0x59fb53 */
    c->eip = 0x59fb4cu; recomp_jump(c, 0x59fb4eu); return;
}
__attribute__((noinline)) void fn_0059fb4e(X86 *RECOMP_CTX c) {
    {   /* 0059fb4e CALL 0x59faa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fb53u);
        recomp_call(c, 0x59faa0u);
    }
    c->eip = 0x59fb4eu; recomp_jump(c, 0x59fb53u); return;
}
__attribute__((noinline)) void fn_0059fb53(X86 *RECOMP_CTX c) {
    {   /* 0059fb53 PUSH 0xff */
        uint32_t v_ = 0xffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fb58 CALL 0x577270 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fb5du);
        recomp_call(c, 0x577270u);
    }
    c->eip = 0x59fb58u; recomp_jump(c, 0x59fb5du); return;
}
__attribute__((noinline)) void fn_0059fb5d(X86 *RECOMP_CTX c) {
    {   /* 0059fb5d ADD ESP,0x4 */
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
    c->r[1] = (c->r[3] + 0x4cu);  /* 0059fb60 LEA ECX,dword ptr [EBX + 0x4c] */
    {   /* 0059fb63 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fb68u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x59fb63u; recomp_jump(c, 0x59fb68u); return;
}
__attribute__((noinline)) void fn_0059fb68(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x54u));  /* 0059fb68 MOV EAX,dword ptr [EBX + 0x54] */
    {   /* 0059fb6b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fb6c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fb71u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59fb6cu; recomp_jump(c, 0x59fb71u); return;
}
__attribute__((noinline)) void fn_0059fb71(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0059fb71 MOV EAX,dword ptr [0xad51a8] */
    wr8(0xae144bu, (uint8_t)(0x0u));  /* 0059fb76 MOV byte ptr [0xae144b],0x0 */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0059fb7d MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0059fb80 ADD ESP,0x4 */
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
    {   /* 0059fb83 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fb85u; recomp_jump(c, 0x59fba6u); return; }  /* 0059fb85 JE 0x59fba6 */
    c->eip = 0x59fb85u; recomp_jump(c, 0x59fb87u); return;
}
__attribute__((noinline)) void fn_0059fb87(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad543cu);  /* 0059fb87 MOV EAX,dword ptr [0xad543c] */
    {   /* 0059fb8c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fb8eu; recomp_jump(c, 0x59fba1u); return; }  /* 0059fb8e JE 0x59fba1 */
    c->eip = 0x59fb8eu; recomp_jump(c, 0x59fb90u); return;
}
__attribute__((noinline)) void fn_0059fb90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x20u));  /* 0059fb90 MOV EAX,dword ptr [EAX + 0x20] */
    {   /* 0059fb93 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0059fb95 SETNE DL */
    {   /* 0059fb98 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fb9au; recomp_jump(c, 0x59fba1u); return; }  /* 0059fb9a JE 0x59fba1 */
    c->eip = 0x59fb9au; recomp_jump(c, 0x59fb9cu); return;
}
__attribute__((noinline)) void fn_0059fb9c(X86 *RECOMP_CTX c) {
    {   /* 0059fb9c CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x59fb9fu; recomp_jump(c, 0x59fba6u); return; }  /* 0059fb9f JNE 0x59fba6 */
    c->eip = 0x59fb9fu; recomp_jump(c, 0x59fba1u); return;
}
__attribute__((noinline)) void fn_0059fba1(X86 *RECOMP_CTX c) {
    {   /* 0059fba1 CALL 0x691590 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fba6u);
        recomp_call(c, 0x691590u);
    }
    c->eip = 0x59fba1u; recomp_jump(c, 0x59fba6u); return;
}
__attribute__((noinline)) void fn_0059fba6(X86 *RECOMP_CTX c) {
    {   /* 0059fba6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fba8 CALL 0x775f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fbadu);
        recomp_call(c, 0x775f20u);
    }
    c->eip = 0x59fba8u; recomp_jump(c, 0x59fbadu); return;
}
__attribute__((noinline)) void fn_0059fbad(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(0xae8000u);  /* 0059fbad MOV EBP,dword ptr [0xae8000] */
    {   /* 0059fbb3 ADD ESP,0x4 */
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
    {   /* 0059fbb6 CALL 0x84fc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fbbbu);
        recomp_call(c, 0x84fc40u);
    }
    c->eip = 0x59fbb6u; recomp_jump(c, 0x59fbbbu); return;
}
__attribute__((noinline)) void fn_0059fbbb(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0059fbbb MOV ESI,dword ptr [EBP + 0x8] */
    c->r[7] = c->r[0];  /* 0059fbbe MOV EDI,EAX */
    {   /* 0059fbc0 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x59fbc2u; recomp_jump(c, 0x59fbf3u); return; }  /* 0059fbc2 JE 0x59fbf3 */
    c->eip = 0x59fbc2u; recomp_jump(c, 0x59fbc4u); return;
}
__attribute__((noinline)) void fn_0059fbc4(X86 *RECOMP_CTX c) {
    {   /* 0059fbc4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fbc6u; recomp_jump(c, 0x59fbe2u); return; }  /* 0059fbc6 JE 0x59fbe2 */
    c->eip = 0x59fbc6u; recomp_jump(c, 0x59fbc8u); return;
}
__attribute__((noinline)) void fn_0059fbc8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0059fbc8 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0059fbcb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fbcc CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x59fbd2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59fbccu; recomp_jump(c, 0x59fbd2u); return;
}
__attribute__((noinline)) void fn_0059fbd2(X86 *RECOMP_CTX c) {
    {   /* 0059fbd2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59fbd4u; recomp_jump(c, 0x59fbe2u); return; }  /* 0059fbd4 JNE 0x59fbe2 */
    c->eip = 0x59fbd4u; recomp_jump(c, 0x59fbd6u); return;
}
__attribute__((noinline)) void fn_0059fbd6(X86 *RECOMP_CTX c) {
    {   /* 0059fbd6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fbd8u; recomp_jump(c, 0x59fbe2u); return; }  /* 0059fbd8 JE 0x59fbe2 */
    c->eip = 0x59fbd8u; recomp_jump(c, 0x59fbdau); return;
}
__attribute__((noinline)) void fn_0059fbda(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0059fbda MOV EDX,dword ptr [ESI] */
    {   /* 0059fbdc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fbde MOV ECX,ESI */
    {   /* 0059fbe0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x59fbe2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59fbe0u; recomp_jump(c, 0x59fbe2u); return;
}
__attribute__((noinline)) void fn_0059fbe2(X86 *RECOMP_CTX c) {
    {   /* 0059fbe2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[7]));  /* 0059fbe4 MOV dword ptr [EBP + 0x8],EDI */
    if (c->eflags_zf) { c->eip = 0x59fbe7u; recomp_jump(c, 0x59fbf3u); return; }  /* 0059fbe7 JE 0x59fbf3 */
    c->eip = 0x59fbe7u; recomp_jump(c, 0x59fbe9u); return;
}
__attribute__((noinline)) void fn_0059fbe9(X86 *RECOMP_CTX c) {
    {   /* 0059fbe9 ADD EDI,0x4 */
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
    {   /* 0059fbec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fbed CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x59fbf3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59fbedu; recomp_jump(c, 0x59fbf3u); return;
}
__attribute__((noinline)) void fn_0059fbf3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0059fbf3 MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0059fbf5 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0059fbfd CALL 0x578930 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fc02u);
        recomp_call(c, 0x578930u);
    }
    c->eip = 0x59fbfdu; recomp_jump(c, 0x59fc02u); return;
}
__attribute__((noinline)) void fn_0059fc02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0059fc02 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0059fc06 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059fc07 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059fc08 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059fc09 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0059fc0a MOV dword ptr FS:[0x0],ECX */
    {   /* 0059fc11 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059fc14 RET */
}
__attribute__((noinline)) void fn_0059fc20(X86 *RECOMP_CTX c) {
    {   /* 0059fc20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc21 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc26 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fc2bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59fc26u; recomp_jump(c, 0x59fc2bu); return;
}
__attribute__((noinline)) void fn_0059fc2b(X86 *RECOMP_CTX c) {
    {   /* 0059fc2b ADD ESP,0x4 */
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
    {   /* 0059fc2e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fc30u; recomp_jump(c, 0x59fc3au); return; }  /* 0059fc30 JE 0x59fc3a */
    c->eip = 0x59fc30u; recomp_jump(c, 0x59fc32u); return;
}
__attribute__((noinline)) void fn_0059fc32(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0059fc32 MOV EDX,dword ptr [EAX] */
    {   /* 0059fc34 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0059fc36 MOV ECX,EAX */
    {   /* 0059fc38 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x59fc3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59fc38u; recomp_jump(c, 0x59fc3au); return;
}
__attribute__((noinline)) void fn_0059fc3a(X86 *RECOMP_CTX c) {
    {   /* 0059fc3a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc3b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc3c CALL 0x59b260 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fc41u);
        recomp_call(c, 0x59b260u);
    }
    c->eip = 0x59fc3cu; recomp_jump(c, 0x59fc41u); return;
}
__attribute__((noinline)) void fn_0059fc41(X86 *RECOMP_CTX c) {
    {   /* 0059fc41 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc43 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc45 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fc4au);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59fc45u; recomp_jump(c, 0x59fc4au); return;
}
__attribute__((noinline)) void fn_0059fc4a(X86 *RECOMP_CTX c) {
    {   /* 0059fc4a ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 0059fc4d MOV ESI,EAX */
    {   /* 0059fc4f CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fc54u);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x59fc4fu; recomp_jump(c, 0x59fc54u); return;
}
__attribute__((noinline)) void fn_0059fc54(X86 *RECOMP_CTX c) {
    {   /* 0059fc54 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 0059fc58 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 0059fc5b PUSH 0xa26040 */
        uint32_t v_ = 0xa26040u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc60 CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fc65u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x59fc60u; recomp_jump(c, 0x59fc65u); return;
}
__attribute__((noinline)) void fn_0059fc65(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059fc65 MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 0059fc67 MOV ECX,ESI */
    {   /* 0059fc69 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fc6eu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59fc69u; recomp_jump(c, 0x59fc6eu); return;
}
__attribute__((noinline)) void fn_0059fc6e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0059fc6e MOV EDI,EAX */
    {   /* 0059fc70 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fc72u; recomp_jump(c, 0x59fde0u); return; }  /* 0059fc72 JE 0x59fde0 */
    c->eip = 0x59fc72u; recomp_jump(c, 0x59fc78u); return;
}
__attribute__((noinline)) void fn_0059fc78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0059fc78 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0059fc7a MOV ECX,EDI */
    {   /* 0059fc7c CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x59fc7fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59fc7cu; recomp_jump(c, 0x59fc7fu); return;
}
__attribute__((noinline)) void fn_0059fc7f(X86 *RECOMP_CTX c) {
    {   /* 0059fc7f CMP EAX,0x3ef */
        uint32_t a_ = c->r[0], b_ = 0x3efu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59fc84u; recomp_jump(c, 0x59fdd1u); return; }  /* 0059fc84 JNE 0x59fdd1 */
    c->eip = 0x59fc84u; recomp_jump(c, 0x59fc8au); return;
}
__attribute__((noinline)) void fn_0059fc8a(X86 *RECOMP_CTX c) {
    {   /* 0059fc8a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc8c CALL 0x577270 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fc91u);
        recomp_call(c, 0x577270u);
    }
    c->eip = 0x59fc8cu; recomp_jump(c, 0x59fc91u); return;
}
__attribute__((noinline)) void fn_0059fc91(X86 *RECOMP_CTX c) {
    {   /* 0059fc91 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc93 PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc98 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc9d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fc9f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fca0 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x59fca5u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x59fca0u; recomp_jump(c, 0x59fca5u); return;
}
__attribute__((noinline)) void fn_0059fca5(X86 *RECOMP_CTX c) {
    {   /* 0059fca5 ADD ESP,0x18 */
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
    {   /* 0059fca8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059fca9 MOV ECX,EDI */
    {   /* 0059fcab CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fcb0u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x59fcabu; recomp_jump(c, 0x59fcb0u); return;
}
__attribute__((noinline)) void fn_0059fcb0(X86 *RECOMP_CTX c) {
    {   /* 0059fcb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fcb2 PUSH 0xabe914 */
        uint32_t v_ = 0xabe914u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fcb7 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fcbc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fcbe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fcbf CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x59fcc4u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x59fcbfu; recomp_jump(c, 0x59fcc4u); return;
}
__attribute__((noinline)) void fn_0059fcc4(X86 *RECOMP_CTX c) {
    {   /* 0059fcc4 ADD ESP,0x14 */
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
    {   /* 0059fcc7 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fccc MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0059fcce MOV EDI,EAX */
    {   /* 0059fcd0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fcd5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59fcd0u; recomp_jump(c, 0x59fcd5u); return;
}
__attribute__((noinline)) void fn_0059fcd5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 0059fcd5 FLD float ptr [0xa25b74] */
    {   /* 0059fcdb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059fcdd FNSTSW AX */
    {   /* 0059fcdf TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x59fce2u; recomp_jump(c, 0x59fcffu); return; }  /* 0059fce2 JNP 0x59fcff */
    c->eip = 0x59fce2u; recomp_jump(c, 0x59fce4u); return;
}
__attribute__((noinline)) void fn_0059fce4(X86 *RECOMP_CTX c) {
    {   /* 0059fce4 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fce9 MOV ECX,ESI */
    {   /* 0059fceb CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fcf0u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59fcebu; recomp_jump(c, 0x59fcf0u); return;
}
__attribute__((noinline)) void fn_0059fcf0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 0059fcf0 FLD float ptr [0xa25b78] */
    {   /* 0059fcf6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059fcf8 FNSTSW AX */
    {   /* 0059fcfa TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59fcfdu; recomp_jump(c, 0x59fd10u); return; }  /* 0059fcfd JP 0x59fd10 */
    c->eip = 0x59fcfdu; recomp_jump(c, 0x59fcffu); return;
}
__attribute__((noinline)) void fn_0059fcff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0059fcff MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0059fd03 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd04 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fd09 MOV ECX,ESI */
    {   /* 0059fd0b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd10u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59fd0bu; recomp_jump(c, 0x59fd10u); return;
}
__attribute__((noinline)) void fn_0059fd10(X86 *RECOMP_CTX c) {
    {   /* 0059fd10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd14 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd19u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59fd14u; recomp_jump(c, 0x59fd19u); return;
}
__attribute__((noinline)) void fn_0059fd19(X86 *RECOMP_CTX c) {
    {   /* 0059fd19 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd1b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[0] + 0x8u), (uint8_t)(0x2u));  /* 0059fd1d MOV byte ptr [EAX + 0x8],0x2 */
    {   /* 0059fd21 CALL 0x5984a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd26u);
        recomp_call(c, 0x5984a0u);
    }
    c->eip = 0x59fd21u; recomp_jump(c, 0x59fd26u); return;
}
__attribute__((noinline)) void fn_0059fd26(X86 *RECOMP_CTX c) {
    {   /* 0059fd26 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd28 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd2a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd2c CALL 0x5971b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd31u);
        recomp_call(c, 0x5971b0u);
    }
    c->eip = 0x59fd2cu; recomp_jump(c, 0x59fd31u); return;
}
__attribute__((noinline)) void fn_0059fd31(X86 *RECOMP_CTX c) {
    {   /* 0059fd31 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd33 CALL 0x56ccf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd38u);
        recomp_call(c, 0x56ccf0u);
    }
    c->eip = 0x59fd33u; recomp_jump(c, 0x59fd38u); return;
}
__attribute__((noinline)) void fn_0059fd38(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0059fd38 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 0059fd3c ADD ESP,0x20 */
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
    {   /* 0059fd3f PUSH 0x9f23b8 */
        uint32_t v_ = 0x9f23b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd44 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fd49 MOV ECX,ESI */
    wr32((c->r[7] + 0x44u), (uint32_t)(c->r[2]));  /* 0059fd4b MOV dword ptr [EDI + 0x44],EDX */
    {   /* 0059fd4e CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd53u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59fd4eu; recomp_jump(c, 0x59fd53u); return;
}
__attribute__((noinline)) void fn_0059fd53(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x44u));  /* 0059fd53 MOV EAX,dword ptr [EDI + 0x44] */
    {   /* 0059fd56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059fd57 MOV ECX,EDI */
    {   /* 0059fd59 CALL 0x59f450 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd5eu);
        recomp_call(c, 0x59f450u);
    }
    c->eip = 0x59fd59u; recomp_jump(c, 0x59fd5eu); return;
}
__attribute__((noinline)) void fn_0059fd5e(X86 *RECOMP_CTX c) {
    {   /* 0059fd5e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059fd5f MOV ECX,EDI */
    {   /* 0059fd61 CALL 0x59f700 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd66u);
        recomp_call(c, 0x59f700u);
    }
    c->eip = 0x59fd61u; recomp_jump(c, 0x59fd66u); return;
}
__attribute__((noinline)) void fn_0059fd66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0059fd66 MOV EAX,dword ptr [0xad51d4] */
    {   /* 0059fd6b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fd6du; recomp_jump(c, 0x59fd7du); return; }  /* 0059fd6d JE 0x59fd7d */
    c->eip = 0x59fd6du; recomp_jump(c, 0x59fd6fu); return;
}
__attribute__((noinline)) void fn_0059fd6f(X86 *RECOMP_CTX c) {
    {   /* 0059fd6f CALL 0x40fd50 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd74u);
        recomp_call(c, 0x40fd50u);
    }
    c->eip = 0x59fd6fu; recomp_jump(c, 0x59fd74u); return;
}
__attribute__((noinline)) void fn_0059fd74(X86 *RECOMP_CTX c) {
    {   /* 0059fd74 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59fd76u; recomp_jump(c, 0x59fd7du); return; }  /* 0059fd76 JNE 0x59fd7d */
    c->eip = 0x59fd76u; recomp_jump(c, 0x59fd78u); return;
}
__attribute__((noinline)) void fn_0059fd78(X86 *RECOMP_CTX c) {
    {   /* 0059fd78 CALL 0x4105f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd7du);
        recomp_call(c, 0x4105f0u);
    }
    c->eip = 0x59fd78u; recomp_jump(c, 0x59fd7du); return;
}
__attribute__((noinline)) void fn_0059fd7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0059fd7d MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 0059fd80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd82 CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd87u);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x59fd82u; recomp_jump(c, 0x59fd87u); return;
}
__attribute__((noinline)) void fn_0059fd87(X86 *RECOMP_CTX c) {
    {   /* 0059fd87 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fd89 MOV ECX,ESI */
    {   /* 0059fd8b CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd90u);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x59fd8bu; recomp_jump(c, 0x59fd90u); return;
}
__attribute__((noinline)) void fn_0059fd90(X86 *RECOMP_CTX c) {
    {   /* 0059fd90 PUSH 0x3f4 */
        uint32_t v_ = 0x3f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fd95 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fd9au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59fd95u; recomp_jump(c, 0x59fd9au); return;
}
__attribute__((noinline)) void fn_0059fd9a(X86 *RECOMP_CTX c) {
    {   /* 0059fd9a ADD ESP,0x4 */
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
    {   /* 0059fd9d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fd9fu; recomp_jump(c, 0x59fda9u); return; }  /* 0059fd9f JE 0x59fda9 */
    c->eip = 0x59fd9fu; recomp_jump(c, 0x59fda1u); return;
}
__attribute__((noinline)) void fn_0059fda1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0059fda1 MOV EDX,dword ptr [EAX] */
    {   /* 0059fda3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0059fda5 MOV ECX,EAX */
    {   /* 0059fda7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x59fda9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59fda7u; recomp_jump(c, 0x59fda9u); return;
}
__attribute__((noinline)) void fn_0059fda9(X86 *RECOMP_CTX c) {
    {   /* 0059fda9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fdab CALL 0x56c5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fdb0u);
        recomp_call(c, 0x56c5f0u);
    }
    c->eip = 0x59fdabu; recomp_jump(c, 0x59fdb0u); return;
}
__attribute__((noinline)) void fn_0059fdb0(X86 *RECOMP_CTX c) {
    {   /* 0059fdb0 CALL 0x56c640 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fdb5u);
        recomp_call(c, 0x56c640u);
    }
    c->eip = 0x59fdb0u; recomp_jump(c, 0x59fdb5u); return;
}
__attribute__((noinline)) void fn_0059fdb5(X86 *RECOMP_CTX c) {
    {   /* 0059fdb5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fdb7 CALL 0x56c5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fdbcu);
        recomp_call(c, 0x56c5f0u);
    }
    c->eip = 0x59fdb7u; recomp_jump(c, 0x59fdbcu); return;
}
__attribute__((noinline)) void fn_0059fdbc(X86 *RECOMP_CTX c) {
    {   /* 0059fdbc CALL 0x56c640 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fdc1u);
        recomp_call(c, 0x56c640u);
    }
    c->eip = 0x59fdbcu; recomp_jump(c, 0x59fdc1u); return;
}
__attribute__((noinline)) void fn_0059fdc1(X86 *RECOMP_CTX c) {
    {   /* 0059fdc1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fdc3 CALL 0x775f20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fdc8u);
        recomp_call(c, 0x775f20u);
    }
    c->eip = 0x59fdc3u; recomp_jump(c, 0x59fdc8u); return;
}
__attribute__((noinline)) void fn_0059fdc8(X86 *RECOMP_CTX c) {
    {   /* 0059fdc8 ADD ESP,0xc */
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
    {   /* 0059fdcb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0059fdcc MOV EAX,ESI */
    {   /* 0059fdce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059fdcf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059fdd0 RET */
}
__attribute__((noinline)) void fn_0059fdd1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0059fdd1 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0059fdd4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fdd6u; recomp_jump(c, 0x59fde0u); return; }  /* 0059fdd6 JE 0x59fde0 */
    c->eip = 0x59fdd6u; recomp_jump(c, 0x59fdd8u); return;
}
__attribute__((noinline)) void fn_0059fdd8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0059fdd8 MOV EAX,dword ptr [EDI] */
    {   /* 0059fdda PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059fddc MOV ECX,EDI */
    {   /* 0059fdde CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x59fde0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59fddeu; recomp_jump(c, 0x59fde0u); return;
}
__attribute__((noinline)) void fn_0059fde0(X86 *RECOMP_CTX c) {
    {   /* 0059fde0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059fde1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059fde3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059fde4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059fde5 RET */
}
__attribute__((noinline)) void fn_0059fdf0(X86 *RECOMP_CTX c) {
    {   /* 0059fdf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fdf1 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fdf6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fdfbu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59fdf6u; recomp_jump(c, 0x59fdfbu); return;
}
__attribute__((noinline)) void fn_0059fdfb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059fdfb MOV ESI,EAX */
    {   /* 0059fdfd ADD ESP,0x4 */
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
    {   /* 0059fe00 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fe02u; recomp_jump(c, 0x59ff77u); return; }  /* 0059fe02 JE 0x59ff77 */
    c->eip = 0x59fe02u; recomp_jump(c, 0x59fe08u); return;
}
__attribute__((noinline)) void fn_0059fe08(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059fe08 MOV ECX,ESI */
    {   /* 0059fe0a CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fe0fu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59fe0au; recomp_jump(c, 0x59fe0fu); return;
}
__attribute__((noinline)) void fn_0059fe0f(X86 *RECOMP_CTX c) {
    {   /* 0059fe0f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59fe11u; recomp_jump(c, 0x59ff77u); return; }  /* 0059fe11 JE 0x59ff77 */
    c->eip = 0x59fe11u; recomp_jump(c, 0x59fe17u); return;
}
__attribute__((noinline)) void fn_0059fe17(X86 *RECOMP_CTX c) {
    {   /* 0059fe17 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fe1c PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fe21 MOV ECX,ESI */
    {   /* 0059fe23 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fe28u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59fe23u; recomp_jump(c, 0x59fe28u); return;
}
__attribute__((noinline)) void fn_0059fe28(X86 *RECOMP_CTX c) {
    {   /* 0059fe28 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059fe2a MOV ECX,ESI */
    {   /* 0059fe2c CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fe31u);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x59fe2cu; recomp_jump(c, 0x59fe31u); return;
}
__attribute__((noinline)) void fn_0059fe31(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059fe31 MOV ECX,ESI */
    {   /* 0059fe33 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fe38u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59fe33u; recomp_jump(c, 0x59fe38u); return;
}
__attribute__((noinline)) void fn_0059fe38(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059fe38 MOV ESI,EAX */
    {   /* 0059fe3a CMP dword ptr [ESI + 0x3c],0x64 */
        uint32_t ad_ = (c->r[6] + 0x3cu);
        uint32_t a_ = rd32(ad_), b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59fe3eu; recomp_jump(c, 0x59fe4du); return; }  /* 0059fe3e JGE 0x59fe4d */
    c->eip = 0x59fe3eu; recomp_jump(c, 0x59fe40u); return;
}
__attribute__((noinline)) void fn_0059fe40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae1350u);  /* 0059fe40 MOV ECX,dword ptr [0xae1350] */
    {   /* 0059fe46 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fe48 CALL 0x5663e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fe4du);
        recomp_call(c, 0x5663e0u);
    }
    c->eip = 0x59fe48u; recomp_jump(c, 0x59fe4du); return;
}
__attribute__((noinline)) void fn_0059fe4d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae2dc4u)) & 0xffu);  /* 0059fe4d MOV AL,byte ptr [0xae2dc4] */
    {   /* 0059fe52 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059fe54 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0059fe55 MOV EBX,dword ptr [ESP + 0xc] */
    if (c->eflags_zf) { c->eip = 0x59fe59u; recomp_jump(c, 0x59fea5u); return; }  /* 0059fe59 JE 0x59fea5 */
    c->eip = 0x59fe59u; recomp_jump(c, 0x59fe5bu); return;
}
__attribute__((noinline)) void fn_0059fe5b(X86 *RECOMP_CTX c) {
    {   /* 0059fe5b CMP dword ptr [ESI + 0x28],EBX */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    if (c->eflags_zf) { c->eip = 0x59fe5eu; recomp_jump(c, 0x59fe7au); return; }  /* 0059fe5e JE 0x59fe7a */
    c->eip = 0x59fe5eu; recomp_jump(c, 0x59fe60u); return;
}
__attribute__((noinline)) void fn_0059fe60(X86 *RECOMP_CTX c) {
    {   /* 0059fe60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fe61 PUSH 0xa28bb0 */
        uint32_t v_ = 0xa28bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fe66 CALL 0x404740 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fe6bu);
        recomp_call(c, 0x404740u);
    }
    c->eip = 0x59fe66u; recomp_jump(c, 0x59fe6bu); return;
}
__attribute__((noinline)) void fn_0059fe6b(X86 *RECOMP_CTX c) {
    {   /* 0059fe6b ADD ESP,0x8 */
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
    wr32(0xae2dfcu, (uint32_t)(0x0u));  /* 0059fe6e MOV dword ptr [0xae2dfc],0x0 */
    c->eip = 0x59fe78u; recomp_jump(c, 0x59fea5u); return;  /* 0059fe78 JMP 0x59fea5 */
}
__attribute__((noinline)) void fn_0059fe7a(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb6c0u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0059fe84 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fe89u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59fe84u; recomp_jump(c, 0x59fe89u); return;
}
__attribute__((noinline)) void fn_0059fe89(X86 *RECOMP_CTX c) {
    {   /* 0059fe89 CMP EAX,dword ptr [0xae2dfc] */
        uint32_t a_ = c->r[0], b_ = rd32(0xae2dfcu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59fe8fu; recomp_jump(c, 0x59fea5u); return; }  /* 0059fe8f JLE 0x59fea5 */
    c->eip = 0x59fe8fu; recomp_jump(c, 0x59fe91u); return;
}
__attribute__((noinline)) void fn_0059fe91(X86 *RECOMP_CTX c) {
    {   /* 0059fe91 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fe92 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fe93 PUSH 0xa28b90 */
        uint32_t v_ = 0xa28b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae2dfcu, (uint32_t)(c->r[0]));  /* 0059fe98 MOV dword ptr [0xae2dfc],EAX */
    {   /* 0059fe9d CALL 0x404740 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fea2u);
        recomp_call(c, 0x404740u);
    }
    c->eip = 0x59fe9du; recomp_jump(c, 0x59fea2u); return;
}
__attribute__((noinline)) void fn_0059fea2(X86 *RECOMP_CTX c) {
    {   /* 0059fea2 ADD ESP,0xc */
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
    c->eip = 0x59fea2u; recomp_jump(c, 0x59fea5u); return;
}
__attribute__((noinline)) void fn_0059fea5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 0059fea5 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 0059fea8 CMP EBX,EAX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59feaau; recomp_jump(c, 0x59fee1u); return; }  /* 0059feaa JGE 0x59fee1 */
    c->eip = 0x59feaau; recomp_jump(c, 0x59feacu); return;
}
__attribute__((noinline)) void fn_0059feac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + c->r[0] * 4u + 0x2cu));  /* 0059feac MOV ECX,dword ptr [ESI + EAX*0x4 + 0x2c] */
    c->r[2] = rd32((c->r[6] + c->r[3] * 4u + 0x2cu));  /* 0059feb0 MOV EDX,dword ptr [ESI + EBX*0x4 + 0x2c] */
    {   /* 0059feb4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059feb5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059feb6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059feb7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059feb8 PUSH 0xa28b28 */
        uint32_t v_ = 0xa28b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059febd CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fec2u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x59febdu; recomp_jump(c, 0x59fec2u); return;
}
__attribute__((noinline)) void fn_0059fec2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x1u);  /* 0059fec2 LEA EAX,dword ptr [EBX + 0x1] */
    {   /* 0059fec5 ADD ESP,0x14 */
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
    {   /* 0059fec8 CMP EAX,0x4 */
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
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 0059fecb MOV dword ptr [ESI + 0x28],EBX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59feceu; recomp_jump(c, 0x59fee1u); return; }  /* 0059fece JGE 0x59fee1 */
    c->eip = 0x59feceu; recomp_jump(c, 0x59fed0u); return;
}
__attribute__((noinline)) void fn_0059fed0(X86 *RECOMP_CTX c) {
    {   /* 0059fed0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0x4u;  /* 0059fed1 MOV ECX,0x4 */
    c->r[7] = (c->r[6] + c->r[0] * 4u + 0x2cu);  /* 0059fed6 LEA EDI,dword ptr [ESI + EAX*0x4 + 0x2c] */
    {   /* 0059feda SUB ECX,EAX */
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
    {   /* 0059fedc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 0059fede STOSD.REP */
    {   /* 0059fee0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x59fee0u; recomp_jump(c, 0x59fee1u); return;
}
__attribute__((noinline)) void fn_0059fee1(X86 *RECOMP_CTX c) {
    {   /* 0059fee1 CMP dword ptr [ESI + 0x28],EBX */
        uint32_t ad_ = (c->r[6] + 0x28u);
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59fee4u; recomp_jump(c, 0x59ff05u); return; }  /* 0059fee4 JGE 0x59ff05 */
    c->eip = 0x59fee4u; recomp_jump(c, 0x59fee6u); return;
}
__attribute__((noinline)) void fn_0059fee6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 0059fee6 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 0059fee9 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x59feecu; recomp_jump(c, 0x59fef6u); return; }  /* 0059feec JE 0x59fef6 */
    c->eip = 0x59feecu; recomp_jump(c, 0x59feeeu); return;
}
__attribute__((noinline)) void fn_0059feee(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + c->r[0] * 4u + 0x2cu), (uint32_t)(0x64u));  /* 0059feee MOV dword ptr [ESI + EAX*0x4 + 0x2c],0x64 */
    c->eip = 0x59feeeu; recomp_jump(c, 0x59fef6u); return;
}
__attribute__((noinline)) void fn_0059fef6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 0059fef6 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 0059fef9 INC ECX */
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
    c->r[0] = c->r[1];  /* 0059fefa MOV EAX,ECX */
    {   /* 0059fefc CMP EAX,EBX */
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
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[1]));  /* 0059fefe MOV dword ptr [ESI + 0x28],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59ff01u; recomp_jump(c, 0x59fee6u); return; }  /* 0059ff01 JL 0x59fee6 */
    c->eip = 0x59ff01u; recomp_jump(c, 0x59ff03u); return;
}
__attribute__((noinline)) void fn_0059ff03(X86 *RECOMP_CTX c) {
    {   /* 0059ff03 CMP EAX,EBX */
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
    c->eip = 0x59ff03u; recomp_jump(c, 0x59ff05u); return;
}
__attribute__((noinline)) void fn_0059ff05(X86 *RECOMP_CTX c) {
    if (!c->eflags_zf) { c->eip = 0x59ff05u; recomp_jump(c, 0x59ff23u); return; }  /* 0059ff05 JNE 0x59ff23 */
    c->eip = 0x59ff05u; recomp_jump(c, 0x59ff07u); return;
}
__attribute__((noinline)) void fn_0059ff07(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[6] + c->r[3] * 4u + 0x2cu)));  /* 0059ff07 FILD dword ptr [ESI + EBX*0x4 + 0x2c] */
    {   /* 0059ff0b FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059ff0f FNSTSW AX */
    {   /* 0059ff11 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59ff14u; recomp_jump(c, 0x59ff23u); return; }  /* 0059ff14 JP 0x59ff23 */
    c->eip = 0x59ff14u; recomp_jump(c, 0x59ff16u); return;
}
__attribute__((noinline)) void fn_0059ff16(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0059ff16 FLD float ptr [ESP + 0x10] */
    {   /* 0059ff1a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ff1fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59ff1au; recomp_jump(c, 0x59ff1fu); return;
}
__attribute__((noinline)) void fn_0059ff1f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + c->r[3] * 4u + 0x2cu), (uint32_t)(c->r[0]));  /* 0059ff1f MOV dword ptr [ESI + EBX*0x4 + 0x2c],EAX */
    c->eip = 0x59ff1fu; recomp_jump(c, 0x59ff23u); return;
}
__attribute__((noinline)) void fn_0059ff23(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0059ff23 FLD float ptr [0xa60f94] */
    c->r[0] = 0xae2d4cu;  /* 0059ff29 MOV EAX,0xae2d4c */
    c->r[1] = (c->r[6] + 0x2cu);  /* 0059ff2e LEA ECX,dword ptr [ESI + 0x2c] */
    {   /* 0059ff31 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x59ff31u; recomp_jump(c, 0x59ff32u); return;
}
__attribute__((noinline)) void fn_0059ff32(X86 *RECOMP_CTX c) {
L_0059ff32: ;
    fpush_int(c, (int32_t)rd32(c->r[1]));  /* 0059ff32 FILD dword ptr [ECX] */
    {   /* 0059ff34 ADD EAX,0x4 */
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
    {   /* 0059ff37 ADD ECX,0x4 */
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
    {   /* 0059ff3a CMP EAX,0xae2d5c */
        uint32_t a_ = c->r[0], b_ = 0xae2d5cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059ff3f FMUL float ptr [EAX + -0x4] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0059ff42 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0059ff32u); }  /* 0059ff44 JL 0x59ff32 */
    c->eip = 0x59ff44u; recomp_jump(c, 0x59ff46u); return;
}
__attribute__((noinline)) void fn_0059ff46(X86 *RECOMP_CTX c) {
    {   /* 0059ff46 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ff4bu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59ff46u; recomp_jump(c, 0x59ff4bu); return;
}
__attribute__((noinline)) void fn_0059ff4b(X86 *RECOMP_CTX c) {
    {   /* 0059ff4b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0059ff4d MOV dword ptr [ESI + 0x3c],EAX */
    {   /* 0059ff50 CALL 0x59f8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ff55u);
        recomp_call(c, 0x59f8e0u);
    }
    c->eip = 0x59ff50u; recomp_jump(c, 0x59ff55u); return;
}
__attribute__((noinline)) void fn_0059ff55(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0059ff55 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0059ff58 ADD ESP,0x4 */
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
    {   /* 0059ff5b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ff5c MOV ECX,ESI */
    {   /* 0059ff5e CALL 0x59f450 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ff63u);
        recomp_call(c, 0x59f450u);
    }
    c->eip = 0x59ff5eu; recomp_jump(c, 0x59ff63u); return;
}
__attribute__((noinline)) void fn_0059ff63(X86 *RECOMP_CTX c) {
    {   /* 0059ff63 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ff65 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ff67 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ff6cu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59ff67u; recomp_jump(c, 0x59ff6cu); return;
}
__attribute__((noinline)) void fn_0059ff6c(X86 *RECOMP_CTX c) {
    {   /* 0059ff6c ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0059ff6f MOV ECX,EAX */
    {   /* 0059ff71 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x59ff72u; recomp_jump(c, 0x570fd0u); return;  /* 0059ff72 JMP 0x570fd0 */
}
__attribute__((noinline)) void fn_0059ff77(X86 *RECOMP_CTX c) {
    {   /* 0059ff77 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059ff78 RET */
}
__attribute__((noinline)) void fn_0059ff80(X86 *RECOMP_CTX c) {
    {   /* 0059ff80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0059ff81 MOV ESI,ECX */
    {   /* 0059ff83 CALL 0x59fb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ff88u);
        recomp_call(c, 0x59fb10u);
    }
    c->eip = 0x59ff83u; recomp_jump(c, 0x59ff88u); return;
}
__attribute__((noinline)) void fn_0059ff88(X86 *RECOMP_CTX c) {
    {   /* 0059ff88 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59ff8du; recomp_jump(c, 0x59ff98u); return; }  /* 0059ff8d JE 0x59ff98 */
    c->eip = 0x59ff8du; recomp_jump(c, 0x59ff8fu); return;
}
__attribute__((noinline)) void fn_0059ff8f(X86 *RECOMP_CTX c) {
    {   /* 0059ff8f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ff90 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ff95u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59ff90u; recomp_jump(c, 0x59ff95u); return;
}
__attribute__((noinline)) void fn_0059ff95(X86 *RECOMP_CTX c) {
    {   /* 0059ff95 ADD ESP,0x4 */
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
    c->eip = 0x59ff95u; recomp_jump(c, 0x59ff98u); return;
}
__attribute__((noinline)) void fn_0059ff98(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0059ff98 MOV EAX,ESI */
    {   /* 0059ff9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0059ff9b RET 0x4 */
}
__attribute__((noinline)) void fn_0059ffa0(X86 *RECOMP_CTX c) {
    {   /* 0059ffa0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ffa1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ffa2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ffa3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ffa5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0059ffa7 MOV ESI,ECX */
    {   /* 0059ffa9 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ffaeu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59ffa9u; recomp_jump(c, 0x59ffaeu); return;
}
__attribute__((noinline)) void fn_0059ffae(X86 *RECOMP_CTX c) {
    {   /* 0059ffae ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 0059ffb1 MOV EDI,EAX */
    {   /* 0059ffb3 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ffb8u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x59ffb3u; recomp_jump(c, 0x59ffb8u); return;
}
__attribute__((noinline)) void fn_0059ffb8(X86 *RECOMP_CTX c) {
    {   /* 0059ffb8 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ffbc CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ffc1u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x59ffbcu; recomp_jump(c, 0x59ffc1u); return;
}
__attribute__((noinline)) void fn_0059ffc1(X86 *RECOMP_CTX c) {
    {   /* 0059ffc1 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0059ffc7 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0059ffca FSUBR float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0059ffce CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ffd3u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59ffceu; recomp_jump(c, 0x59ffd3u); return;
}
__attribute__((noinline)) void fn_0059ffd3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059ffd3 MOV ECX,dword ptr [ESI + 0x38] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0059ffd6 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 0059ffda CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ffdfu);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x59ffdau; recomp_jump(c, 0x59ffdfu); return;
}
__attribute__((noinline)) void fn_0059ffdf(X86 *RECOMP_CTX c) {
    {   /* 0059ffdf FISUB dword ptr [ESP + 0x8] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0059ffe3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059ffe4 FSTP float ptr [ESI + 0x50] */
        wrf32((c->r[6] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ffe7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059ffe8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059ffe9 RET 0x8 */
}
__attribute__((noinline)) void fn_0059fff0(X86 *RECOMP_CTX c) {
    {   /* 0059fff0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fff1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059fff2 CALL 0x56d100 */
        c->r[4] -= 4; wr32(c->r[4], 0x59fff7u);
        recomp_call(c, 0x56d100u);
    }
    c->eip = 0x59fff2u; recomp_jump(c, 0x59fff7u); return;
}
__attribute__((noinline)) void fn_0059fff7(X86 *RECOMP_CTX c) {
    {   /* 0059fff7 PUSH 0x40e */
        uint32_t v_ = 0x40eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0059fffc MOV BL,AL */
    {   /* 0059fffe CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5a0003u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59fffeu; recomp_jump(c, 0x5a0003u); return;
}
bool unit_0059f5aa(X86* c, uint32_t va) {
    switch (va) {
    case 0x59f5aa: fn_0059f5aa(c); return true;
    case 0x59f5b4: fn_0059f5b4(c); return true;
    case 0x59f5bc: fn_0059f5bc(c); return true;
    case 0x59f5c1: fn_0059f5c1(c); return true;
    case 0x59f5ca: fn_0059f5ca(c); return true;
    case 0x59f5d0: fn_0059f5d0(c); return true;
    case 0x59f5d4: fn_0059f5d4(c); return true;
    case 0x59f5db: fn_0059f5db(c); return true;
    case 0x59f5e9: fn_0059f5e9(c); return true;
    case 0x59f5f0: fn_0059f5f0(c); return true;
    case 0x59f5f7: fn_0059f5f7(c); return true;
    case 0x59f5fc: fn_0059f5fc(c); return true;
    case 0x59f600: fn_0059f600(c); return true;
    case 0x59f607: fn_0059f607(c); return true;
    case 0x59f60c: fn_0059f60c(c); return true;
    case 0x59f618: fn_0059f618(c); return true;
    case 0x59f622: fn_0059f622(c); return true;
    case 0x59f623: fn_0059f623(c); return true;
    case 0x59f628: fn_0059f628(c); return true;
    case 0x59f635: fn_0059f635(c); return true;
    case 0x59f63f: fn_0059f63f(c); return true;
    case 0x59f640: fn_0059f640(c); return true;
    case 0x59f649: fn_0059f649(c); return true;
    case 0x59f656: fn_0059f656(c); return true;
    case 0x59f662: fn_0059f662(c); return true;
    case 0x59f66b: fn_0059f66b(c); return true;
    case 0x59f678: fn_0059f678(c); return true;
    case 0x59f684: fn_0059f684(c); return true;
    case 0x59f68d: fn_0059f68d(c); return true;
    case 0x59f69a: fn_0059f69a(c); return true;
    case 0x59f69d: fn_0059f69d(c); return true;
    case 0x59f6c0: fn_0059f6c0(c); return true;
    case 0x59f6ca: fn_0059f6ca(c); return true;
    case 0x59f6d1: fn_0059f6d1(c); return true;
    case 0x59f6d9: fn_0059f6d9(c); return true;
    case 0x59f6df: fn_0059f6df(c); return true;
    case 0x59f6e8: fn_0059f6e8(c); return true;
    case 0x59f6f4: fn_0059f6f4(c); return true;
    case 0x59f6f8: fn_0059f6f8(c); return true;
    case 0x59f6f9: fn_0059f6f9(c); return true;
    case 0x59f700: fn_0059f700(c); return true;
    case 0x59f73c: fn_0059f73c(c); return true;
    case 0x59f741: fn_0059f741(c); return true;
    case 0x59f74e: fn_0059f74e(c); return true;
    case 0x59f750: fn_0059f750(c); return true;
    case 0x59f757: fn_0059f757(c); return true;
    case 0x59f75b: fn_0059f75b(c); return true;
    case 0x59f762: fn_0059f762(c); return true;
    case 0x59f768: fn_0059f768(c); return true;
    case 0x59f76d: fn_0059f76d(c); return true;
    case 0x59f772: fn_0059f772(c); return true;
    case 0x59f77a: fn_0059f77a(c); return true;
    case 0x59f783: fn_0059f783(c); return true;
    case 0x59f788: fn_0059f788(c); return true;
    case 0x59f7a2: fn_0059f7a2(c); return true;
    case 0x59f7b8: fn_0059f7b8(c); return true;
    case 0x59f7bf: fn_0059f7bf(c); return true;
    case 0x59f7c6: fn_0059f7c6(c); return true;
    case 0x59f7cb: fn_0059f7cb(c); return true;
    case 0x59f7d3: fn_0059f7d3(c); return true;
    case 0x59f7e3: fn_0059f7e3(c); return true;
    case 0x59f7ea: fn_0059f7ea(c); return true;
    case 0x59f7f8: fn_0059f7f8(c); return true;
    case 0x59f809: fn_0059f809(c); return true;
    case 0x59f810: fn_0059f810(c); return true;
    case 0x59f817: fn_0059f817(c); return true;
    case 0x59f828: fn_0059f828(c); return true;
    case 0x59f830: fn_0059f830(c); return true;
    case 0x59f83a: fn_0059f83a(c); return true;
    case 0x59f848: fn_0059f848(c); return true;
    case 0x59f84a: fn_0059f84a(c); return true;
    case 0x59f84f: fn_0059f84f(c); return true;
    case 0x59f852: fn_0059f852(c); return true;
    case 0x59f857: fn_0059f857(c); return true;
    case 0x59f85a: fn_0059f85a(c); return true;
    case 0x59f870: fn_0059f870(c); return true;
    case 0x59f883: fn_0059f883(c); return true;
    case 0x59f899: fn_0059f899(c); return true;
    case 0x59f89f: fn_0059f89f(c); return true;
    case 0x59f8a3: fn_0059f8a3(c); return true;
    case 0x59f8b0: fn_0059f8b0(c); return true;
    case 0x59f8cc: fn_0059f8cc(c); return true;
    case 0x59f8e0: fn_0059f8e0(c); return true;
    case 0x59f8ee: fn_0059f8ee(c); return true;
    case 0x59f8ff: fn_0059f8ff(c); return true;
    case 0x59f906: fn_0059f906(c); return true;
    case 0x59f90e: fn_0059f90e(c); return true;
    case 0x59f918: fn_0059f918(c); return true;
    case 0x59f923: fn_0059f923(c); return true;
    case 0x59f92b: fn_0059f92b(c); return true;
    case 0x59f949: fn_0059f949(c); return true;
    case 0x59f94e: fn_0059f94e(c); return true;
    case 0x59f956: fn_0059f956(c); return true;
    case 0x59f95e: fn_0059f95e(c); return true;
    case 0x59f965: fn_0059f965(c); return true;
    case 0x59f96d: fn_0059f96d(c); return true;
    case 0x59f971: fn_0059f971(c); return true;
    case 0x59f97d: fn_0059f97d(c); return true;
    case 0x59f983: fn_0059f983(c); return true;
    case 0x59f99c: fn_0059f99c(c); return true;
    case 0x59f9a4: fn_0059f9a4(c); return true;
    case 0x59f9a8: fn_0059f9a8(c); return true;
    case 0x59f9aa: fn_0059f9aa(c); return true;
    case 0x59f9b4: fn_0059f9b4(c); return true;
    case 0x59f9bc: fn_0059f9bc(c); return true;
    case 0x59f9c5: fn_0059f9c5(c); return true;
    case 0x59f9c9: fn_0059f9c9(c); return true;
    case 0x59f9d2: fn_0059f9d2(c); return true;
    case 0x59f9ee: fn_0059f9ee(c); return true;
    case 0x59f9ff: fn_0059f9ff(c); return true;
    case 0x59fa03: fn_0059fa03(c); return true;
    case 0x59fa08: fn_0059fa08(c); return true;
    case 0x59fa0c: fn_0059fa0c(c); return true;
    case 0x59fa11: fn_0059fa11(c); return true;
    case 0x59fa15: fn_0059fa15(c); return true;
    case 0x59fa1a: fn_0059fa1a(c); return true;
    case 0x59fa24: fn_0059fa24(c); return true;
    case 0x59fa2c: fn_0059fa2c(c); return true;
    case 0x59fa34: fn_0059fa34(c); return true;
    case 0x59fa3d: fn_0059fa3d(c); return true;
    case 0x59fa44: fn_0059fa44(c); return true;
    case 0x59fa4d: fn_0059fa4d(c); return true;
    case 0x59fa57: fn_0059fa57(c); return true;
    case 0x59fa5e: fn_0059fa5e(c); return true;
    case 0x59fa66: fn_0059fa66(c); return true;
    case 0x59fa78: fn_0059fa78(c); return true;
    case 0x59fa7f: fn_0059fa7f(c); return true;
    case 0x59fa8e: fn_0059fa8e(c); return true;
    case 0x59faa0: fn_0059faa0(c); return true;
    case 0x59faab: fn_0059faab(c); return true;
    case 0x59fab4: fn_0059fab4(c); return true;
    case 0x59fabb: fn_0059fabb(c); return true;
    case 0x59fabf: fn_0059fabf(c); return true;
    case 0x59facb: fn_0059facb(c); return true;
    case 0x59fad2: fn_0059fad2(c); return true;
    case 0x59fada: fn_0059fada(c); return true;
    case 0x59faef: fn_0059faef(c); return true;
    case 0x59faf0: fn_0059faf0(c); return true;
    case 0x59faf7: fn_0059faf7(c); return true;
    case 0x59fb01: fn_0059fb01(c); return true;
    case 0x59fb06: fn_0059fb06(c); return true;
    case 0x59fb10: fn_0059fb10(c); return true;
    case 0x59fb4a: fn_0059fb4a(c); return true;
    case 0x59fb4e: fn_0059fb4e(c); return true;
    case 0x59fb53: fn_0059fb53(c); return true;
    case 0x59fb5d: fn_0059fb5d(c); return true;
    case 0x59fb68: fn_0059fb68(c); return true;
    case 0x59fb71: fn_0059fb71(c); return true;
    case 0x59fb87: fn_0059fb87(c); return true;
    case 0x59fb90: fn_0059fb90(c); return true;
    case 0x59fb9c: fn_0059fb9c(c); return true;
    case 0x59fba1: fn_0059fba1(c); return true;
    case 0x59fba6: fn_0059fba6(c); return true;
    case 0x59fbad: fn_0059fbad(c); return true;
    case 0x59fbbb: fn_0059fbbb(c); return true;
    case 0x59fbc4: fn_0059fbc4(c); return true;
    case 0x59fbc8: fn_0059fbc8(c); return true;
    case 0x59fbd2: fn_0059fbd2(c); return true;
    case 0x59fbd6: fn_0059fbd6(c); return true;
    case 0x59fbda: fn_0059fbda(c); return true;
    case 0x59fbe2: fn_0059fbe2(c); return true;
    case 0x59fbe9: fn_0059fbe9(c); return true;
    case 0x59fbf3: fn_0059fbf3(c); return true;
    case 0x59fc02: fn_0059fc02(c); return true;
    case 0x59fc20: fn_0059fc20(c); return true;
    case 0x59fc2b: fn_0059fc2b(c); return true;
    case 0x59fc32: fn_0059fc32(c); return true;
    case 0x59fc3a: fn_0059fc3a(c); return true;
    case 0x59fc41: fn_0059fc41(c); return true;
    case 0x59fc4a: fn_0059fc4a(c); return true;
    case 0x59fc54: fn_0059fc54(c); return true;
    case 0x59fc65: fn_0059fc65(c); return true;
    case 0x59fc6e: fn_0059fc6e(c); return true;
    case 0x59fc78: fn_0059fc78(c); return true;
    case 0x59fc7f: fn_0059fc7f(c); return true;
    case 0x59fc8a: fn_0059fc8a(c); return true;
    case 0x59fc91: fn_0059fc91(c); return true;
    case 0x59fca5: fn_0059fca5(c); return true;
    case 0x59fcb0: fn_0059fcb0(c); return true;
    case 0x59fcc4: fn_0059fcc4(c); return true;
    case 0x59fcd5: fn_0059fcd5(c); return true;
    case 0x59fce4: fn_0059fce4(c); return true;
    case 0x59fcf0: fn_0059fcf0(c); return true;
    case 0x59fcff: fn_0059fcff(c); return true;
    case 0x59fd10: fn_0059fd10(c); return true;
    case 0x59fd19: fn_0059fd19(c); return true;
    case 0x59fd26: fn_0059fd26(c); return true;
    case 0x59fd31: fn_0059fd31(c); return true;
    case 0x59fd38: fn_0059fd38(c); return true;
    case 0x59fd53: fn_0059fd53(c); return true;
    case 0x59fd5e: fn_0059fd5e(c); return true;
    case 0x59fd66: fn_0059fd66(c); return true;
    case 0x59fd6f: fn_0059fd6f(c); return true;
    case 0x59fd74: fn_0059fd74(c); return true;
    case 0x59fd78: fn_0059fd78(c); return true;
    case 0x59fd7d: fn_0059fd7d(c); return true;
    case 0x59fd87: fn_0059fd87(c); return true;
    case 0x59fd90: fn_0059fd90(c); return true;
    case 0x59fd9a: fn_0059fd9a(c); return true;
    case 0x59fda1: fn_0059fda1(c); return true;
    case 0x59fda9: fn_0059fda9(c); return true;
    case 0x59fdb0: fn_0059fdb0(c); return true;
    case 0x59fdb5: fn_0059fdb5(c); return true;
    case 0x59fdbc: fn_0059fdbc(c); return true;
    case 0x59fdc1: fn_0059fdc1(c); return true;
    case 0x59fdc8: fn_0059fdc8(c); return true;
    case 0x59fdd1: fn_0059fdd1(c); return true;
    case 0x59fdd8: fn_0059fdd8(c); return true;
    case 0x59fde0: fn_0059fde0(c); return true;
    case 0x59fdf0: fn_0059fdf0(c); return true;
    case 0x59fdfb: fn_0059fdfb(c); return true;
    case 0x59fe08: fn_0059fe08(c); return true;
    case 0x59fe0f: fn_0059fe0f(c); return true;
    case 0x59fe17: fn_0059fe17(c); return true;
    case 0x59fe28: fn_0059fe28(c); return true;
    case 0x59fe31: fn_0059fe31(c); return true;
    case 0x59fe38: fn_0059fe38(c); return true;
    case 0x59fe40: fn_0059fe40(c); return true;
    case 0x59fe4d: fn_0059fe4d(c); return true;
    case 0x59fe5b: fn_0059fe5b(c); return true;
    case 0x59fe60: fn_0059fe60(c); return true;
    case 0x59fe6b: fn_0059fe6b(c); return true;
    case 0x59fe7a: fn_0059fe7a(c); return true;
    case 0x59fe89: fn_0059fe89(c); return true;
    case 0x59fe91: fn_0059fe91(c); return true;
    case 0x59fea2: fn_0059fea2(c); return true;
    case 0x59fea5: fn_0059fea5(c); return true;
    case 0x59feac: fn_0059feac(c); return true;
    case 0x59fec2: fn_0059fec2(c); return true;
    case 0x59fed0: fn_0059fed0(c); return true;
    case 0x59fee1: fn_0059fee1(c); return true;
    case 0x59fee6: fn_0059fee6(c); return true;
    case 0x59feee: fn_0059feee(c); return true;
    case 0x59fef6: fn_0059fef6(c); return true;
    case 0x59ff03: fn_0059ff03(c); return true;
    case 0x59ff05: fn_0059ff05(c); return true;
    case 0x59ff07: fn_0059ff07(c); return true;
    case 0x59ff16: fn_0059ff16(c); return true;
    case 0x59ff1f: fn_0059ff1f(c); return true;
    case 0x59ff23: fn_0059ff23(c); return true;
    case 0x59ff32: fn_0059ff32(c); return true;
    case 0x59ff46: fn_0059ff46(c); return true;
    case 0x59ff4b: fn_0059ff4b(c); return true;
    case 0x59ff55: fn_0059ff55(c); return true;
    case 0x59ff63: fn_0059ff63(c); return true;
    case 0x59ff6c: fn_0059ff6c(c); return true;
    case 0x59ff77: fn_0059ff77(c); return true;
    case 0x59ff80: fn_0059ff80(c); return true;
    case 0x59ff88: fn_0059ff88(c); return true;
    case 0x59ff8f: fn_0059ff8f(c); return true;
    case 0x59ff95: fn_0059ff95(c); return true;
    case 0x59ff98: fn_0059ff98(c); return true;
    case 0x59ffa0: fn_0059ffa0(c); return true;
    case 0x59ffae: fn_0059ffae(c); return true;
    case 0x59ffb8: fn_0059ffb8(c); return true;
    case 0x59ffc1: fn_0059ffc1(c); return true;
    case 0x59ffd3: fn_0059ffd3(c); return true;
    case 0x59ffdf: fn_0059ffdf(c); return true;
    case 0x59fff0: fn_0059fff0(c); return true;
    case 0x59fff7: fn_0059fff7(c); return true;
    default: return false;
    }
}
