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
__attribute__((noinline)) void fn_0054c6ab(X86 *RECOMP_CTX c) {
    {   /* 0054c6ab ADD EDI,0x10 */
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
    {   /* 0054c6ae DEC EBP */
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
    if (!c->eflags_zf) { c->eip = 0x54c6afu; recomp_jump(c, 0x54c6a0u); return; }  /* 0054c6af JNE 0x54c6a0 */
    c->eip = 0x54c6afu; recomp_jump(c, 0x54c6b1u); return;
}
__attribute__((noinline)) void fn_0054c6b1(X86 *RECOMP_CTX c) {
    {   /* 0054c6b1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c6b2 MOV EAX,ESI */
    {   /* 0054c6b4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c6b5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054c6b6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c6b7 RET 0x4 */
}
__attribute__((noinline)) void fn_0054c6c0(X86 *RECOMP_CTX c) {
    {   /* 0054c6c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0054c6c1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0054c6c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0054c6c6 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0054c6ca CMP EBX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x54c6ccu; recomp_jump(c, 0x54c6f4u); return; }  /* 0054c6cc JE 0x54c6f4 */
    c->eip = 0x54c6ccu; recomp_jump(c, 0x54c6ceu); return;
}
__attribute__((noinline)) void fn_0054c6ce(X86 *RECOMP_CTX c) {
    {   /* 0054c6ce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0054c6cf MOV EDI,dword ptr [ESP + 0x18] */
    c->eip = 0x54c6cfu; recomp_jump(c, 0x54c6d3u); return;
}
__attribute__((noinline)) void fn_0054c6d3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xffffffecu));  /* 0054c6d3 MOV EAX,dword ptr [ESI + -0x14] */
    {   /* 0054c6d6 SUB ESI,0x14 */
        uint32_t a_ = c->r[6], b_ = 0x14u;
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
    c->r[1] = (c->r[6] + 0x4u);  /* 0054c6d9 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0054c6dc SUB EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    {   /* 0054c6df PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x4u);  /* 0054c6e0 LEA ECX,dword ptr [EDI + 0x4] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0054c6e3 MOV dword ptr [EDI],EAX */
    {   /* 0054c6e5 CALL 0x54c370 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c6eau);
        recomp_call(c, 0x54c370u);
    }
    c->eip = 0x54c6e5u; recomp_jump(c, 0x54c6eau); return;
}
__attribute__((noinline)) void fn_0054c6ea(X86 *RECOMP_CTX c) {
    {   /* 0054c6ea CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x54c6ecu; recomp_jump(c, 0x54c6d3u); return; }  /* 0054c6ec JNE 0x54c6d3 */
    c->eip = 0x54c6ecu; recomp_jump(c, 0x54c6eeu); return;
}
__attribute__((noinline)) void fn_0054c6ee(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0054c6ee MOV EAX,EDI */
    {   /* 0054c6f0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054c6f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c6f2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c6f3 RET */
}
__attribute__((noinline)) void fn_0054c6f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054c6f4 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0054c6f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c6f9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c6fa RET */
}
__attribute__((noinline)) void fn_0054c700(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0054c700 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0054c704 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0054c705 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0054c709 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54c70bu; recomp_jump(c, 0x54c766u); return; }  /* 0054c70b JE 0x54c766 */
    c->eip = 0x54c70bu; recomp_jump(c, 0x54c70du); return;
}
__attribute__((noinline)) void fn_0054c70d(X86 *RECOMP_CTX c) {
    {   /* 0054c70d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c70e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c70f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0054c710 MOV ESI,dword ptr [ESP + 0x1c] */
    c->eip = 0x54c710u; recomp_jump(c, 0x54c714u); return;
}
__attribute__((noinline)) void fn_0054c714(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xffffffc0u));  /* 0054c714 MOV EAX,dword ptr [EDI + -0x40] */
    {   /* 0054c717 SUB EDI,0x40 */
        uint32_t a_ = c->r[7], b_ = 0x40u;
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
    {   /* 0054c71a SUB ESI,0x40 */
        uint32_t a_ = c->r[6], b_ = 0x40u;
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
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0054c71d MOV dword ptr [ESI],EAX */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0054c71f MOV ECX,dword ptr [EDI + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0054c722 MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 0054c725 MOV EDX,dword ptr [EDI + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0054c728 MOV dword ptr [ESI + 0x8],EDX */
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0054c72b MOV EAX,dword ptr [EDI + 0xc] */
    c->r[5] = c->r[7];  /* 0054c72e MOV EBP,EDI */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0054c730 MOV dword ptr [ESI + 0xc],EAX */
    c->r[3] = (c->r[6] + 0x10u);  /* 0054c733 LEA EBX,dword ptr [ESI + 0x10] */
    {   /* 0054c736 SUB EBP,ESI */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x3u));  /* 0054c738 MOV dword ptr [ESP + 0x1c],0x3 */
    c->eip = 0x54c738u; recomp_jump(c, 0x54c740u); return;
}
__attribute__((noinline)) void fn_0054c740(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + c->r[5]);  /* 0054c740 LEA ECX,dword ptr [EBX + EBP*0x1] */
    {   /* 0054c743 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0054c744 MOV ECX,EBX */
    {   /* 0054c746 CALL 0x54c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c74bu);
        recomp_call(c, 0x54c4e0u);
    }
    c->eip = 0x54c746u; recomp_jump(c, 0x54c74bu); return;
}
__attribute__((noinline)) void fn_0054c74b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0054c74b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0054c74f ADD EBX,0x10 */
        uint32_t a_ = c->r[3], b_ = 0x10u;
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
    {   /* 0054c752 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0054c753 MOV dword ptr [ESP + 0x1c],EAX */
    if (!c->eflags_zf) { c->eip = 0x54c757u; recomp_jump(c, 0x54c740u); return; }  /* 0054c757 JNE 0x54c740 */
    c->eip = 0x54c757u; recomp_jump(c, 0x54c759u); return;
}
__attribute__((noinline)) void fn_0054c759(X86 *RECOMP_CTX c) {
    {   /* 0054c759 CMP EDI,dword ptr [ESP + 0x14] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x14u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54c75du; recomp_jump(c, 0x54c714u); return; }  /* 0054c75d JNE 0x54c714 */
    c->eip = 0x54c75du; recomp_jump(c, 0x54c75fu); return;
}
__attribute__((noinline)) void fn_0054c75f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0054c75f MOV EAX,ESI */
    {   /* 0054c761 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c762 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054c763 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0054c764 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c765 RET */
}
__attribute__((noinline)) void fn_0054c766(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0054c766 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0054c76a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c76b RET */
}
__attribute__((noinline)) void fn_0054c770(X86 *RECOMP_CTX c) {
    {   /* 0054c770 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c772 PUSH 0x97fd01 */
        uint32_t v_ = 0x97fd01u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054c777 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054c77d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054c77e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054c785 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054c786 MOV EAX,dword ptr [ESP + 0x14] */
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0054c78a MOV dword ptr [ESP],EAX */
    {   /* 0054c78d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0054c78f MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x54c797u; recomp_jump(c, 0x54c7ceu); return; }  /* 0054c797 JE 0x54c7ce */
    c->eip = 0x54c797u; recomp_jump(c, 0x54c799u); return;
}
__attribute__((noinline)) void fn_0054c799(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0054c799 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[1]);  /* 0054c79d MOV EDX,dword ptr [ECX] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0054c79f MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054c7a1 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0054c7a4 PUSH 0x94fba0 */
        uint32_t v_ = 0x94fba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0054c7a9 MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0054c7ac MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 0054c7af PUSH 0x54c2c0 */
        uint32_t v_ = 0x54c2c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c7b4 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0054c7b6 MOV dword ptr [EAX + 0x8],EDX */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 0054c7b9 MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 0054c7bc PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c7be ADD ECX,0x10 */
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
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0054c7c1 MOV dword ptr [EAX + 0xc],EDX */
    {   /* 0054c7c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c7c5 ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 0054c7c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c7c9 CALL 0x9639ca */
        c->r[4] -= 4; wr32(c->r[4], 0x54c7ceu);
        recomp_call(c, 0x9639cau);
    }
    c->eip = 0x54c7c9u; recomp_jump(c, 0x54c7ceu); return;
}
__attribute__((noinline)) void fn_0054c7ce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054c7ce MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054c7d2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054c7d9 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c7dc RET */
}
__attribute__((noinline)) void fn_0054c7e0(X86 *RECOMP_CTX c) {
    {   /* 0054c7e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0054c7e1 MOV EBX,ECX */
    {   /* 0054c7e3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0054c7e4 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0054c7e7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54c7e9u; recomp_jump(c, 0x54c80eu); return; }  /* 0054c7e9 JE 0x54c80e */
    c->eip = 0x54c7e9u; recomp_jump(c, 0x54c7ebu); return;
}
__attribute__((noinline)) void fn_0054c7eb(X86 *RECOMP_CTX c) {
    {   /* 0054c7eb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0054c7ec MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0054c7ef CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54c7f1u; recomp_jump(c, 0x54c801u); return; }  /* 0054c7f1 JE 0x54c801 */
    c->eip = 0x54c7f1u; recomp_jump(c, 0x54c7f3u); return;
}
__attribute__((noinline)) void fn_0054c7f3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054c7f3 MOV ECX,ESI */
    {   /* 0054c7f5 CALL 0x54bf30 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c7fau);
        recomp_call(c, 0x54bf30u);
    }
    c->eip = 0x54c7f5u; recomp_jump(c, 0x54c7fau); return;
}
__attribute__((noinline)) void fn_0054c7fa(X86 *RECOMP_CTX c) {
    {   /* 0054c7fa ADD ESI,0x20 */
        uint32_t a_ = c->r[6], b_ = 0x20u;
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
    {   /* 0054c7fd CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54c7ffu; recomp_jump(c, 0x54c7f3u); return; }  /* 0054c7ff JNE 0x54c7f3 */
    c->eip = 0x54c7ffu; recomp_jump(c, 0x54c801u); return;
}
__attribute__((noinline)) void fn_0054c801(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054c801 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054c804 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c805 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c80au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54c805u; recomp_jump(c, 0x54c80au); return;
}
__attribute__((noinline)) void fn_0054c80a(X86 *RECOMP_CTX c) {
    {   /* 0054c80a ADD ESP,0x4 */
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
    {   /* 0054c80d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x54c80du; recomp_jump(c, 0x54c80eu); return;
}
__attribute__((noinline)) void fn_0054c80e(X86 *RECOMP_CTX c) {
    {   /* 0054c80e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(0x0u));  /* 0054c80f MOV dword ptr [EBX + 0x4],0x0 */
    wr32((c->r[3] + 0x8u), (uint32_t)(0x0u));  /* 0054c816 MOV dword ptr [EBX + 0x8],0x0 */
    wr32((c->r[3] + 0xcu), (uint32_t)(0x0u));  /* 0054c81d MOV dword ptr [EBX + 0xc],0x0 */
    {   /* 0054c824 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c825 RET */
}
__attribute__((noinline)) void fn_0054c830(X86 *RECOMP_CTX c) {
    {   /* 0054c830 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0054c831 MOV EBX,ECX */
    {   /* 0054c833 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0054c834 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0054c837 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54c839u; recomp_jump(c, 0x54c85eu); return; }  /* 0054c839 JE 0x54c85e */
    c->eip = 0x54c839u; recomp_jump(c, 0x54c83bu); return;
}
__attribute__((noinline)) void fn_0054c83b(X86 *RECOMP_CTX c) {
    {   /* 0054c83b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0054c83c MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0054c83f CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54c841u; recomp_jump(c, 0x54c851u); return; }  /* 0054c841 JE 0x54c851 */
    c->eip = 0x54c841u; recomp_jump(c, 0x54c843u); return;
}
__attribute__((noinline)) void fn_0054c843(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054c843 MOV ECX,ESI */
    {   /* 0054c845 CALL 0x54bf60 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c84au);
        recomp_call(c, 0x54bf60u);
    }
    c->eip = 0x54c845u; recomp_jump(c, 0x54c84au); return;
}
__attribute__((noinline)) void fn_0054c84a(X86 *RECOMP_CTX c) {
    {   /* 0054c84a ADD ESI,0x2c */
        uint32_t a_ = c->r[6], b_ = 0x2cu;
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
    {   /* 0054c84d CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54c84fu; recomp_jump(c, 0x54c843u); return; }  /* 0054c84f JNE 0x54c843 */
    c->eip = 0x54c84fu; recomp_jump(c, 0x54c851u); return;
}
__attribute__((noinline)) void fn_0054c851(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054c851 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054c854 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c855 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c85au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54c855u; recomp_jump(c, 0x54c85au); return;
}
__attribute__((noinline)) void fn_0054c85a(X86 *RECOMP_CTX c) {
    {   /* 0054c85a ADD ESP,0x4 */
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
    {   /* 0054c85d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x54c85du; recomp_jump(c, 0x54c85eu); return;
}
__attribute__((noinline)) void fn_0054c85e(X86 *RECOMP_CTX c) {
    {   /* 0054c85e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(0x0u));  /* 0054c85f MOV dword ptr [EBX + 0x4],0x0 */
    wr32((c->r[3] + 0x8u), (uint32_t)(0x0u));  /* 0054c866 MOV dword ptr [EBX + 0x8],0x0 */
    wr32((c->r[3] + 0xcu), (uint32_t)(0x0u));  /* 0054c86d MOV dword ptr [EBX + 0xc],0x0 */
    {   /* 0054c874 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c875 RET */
}
__attribute__((noinline)) void fn_0054c880(X86 *RECOMP_CTX c) {
    {   /* 0054c880 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0054c881 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0054c885 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0054c886 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0054c88a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54c88cu; recomp_jump(c, 0x54c8b3u); return; }  /* 0054c88c JE 0x54c8b3 */
    c->eip = 0x54c88cu; recomp_jump(c, 0x54c88eu); return;
}
__attribute__((noinline)) void fn_0054c88e(X86 *RECOMP_CTX c) {
    {   /* 0054c88e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0054c88f MOV EDI,dword ptr [ESP + 0x18] */
    c->eip = 0x54c88fu; recomp_jump(c, 0x54c893u); return;
}
__attribute__((noinline)) void fn_0054c893(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0054c893 MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[6] + 0x4u);  /* 0054c895 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0054c898 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x4u);  /* 0054c899 LEA ECX,dword ptr [EDI + 0x4] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0054c89c MOV dword ptr [EDI],EAX */
    {   /* 0054c89e CALL 0x54c370 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c8a3u);
        recomp_call(c, 0x54c370u);
    }
    c->eip = 0x54c89eu; recomp_jump(c, 0x54c8a3u); return;
}
__attribute__((noinline)) void fn_0054c8a3(X86 *RECOMP_CTX c) {
    {   /* 0054c8a3 ADD ESI,0x14 */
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
    {   /* 0054c8a6 ADD EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    {   /* 0054c8a9 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x54c8abu; recomp_jump(c, 0x54c893u); return; }  /* 0054c8ab JNE 0x54c893 */
    c->eip = 0x54c8abu; recomp_jump(c, 0x54c8adu); return;
}
__attribute__((noinline)) void fn_0054c8ad(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0054c8ad MOV EAX,EDI */
    {   /* 0054c8af POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054c8b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c8b1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c8b2 RET */
}
__attribute__((noinline)) void fn_0054c8b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054c8b3 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0054c8b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c8b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c8b9 RET */
}
__attribute__((noinline)) void fn_0054c8c0(X86 *RECOMP_CTX c) {
    {   /* 0054c8c0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0054c8c1 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0054c8c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0054c8c6 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 0054c8ca CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54c8ccu; recomp_jump(c, 0x54c8ebu); return; }  /* 0054c8cc JE 0x54c8eb */
    c->eip = 0x54c8ccu; recomp_jump(c, 0x54c8ceu); return;
}
__attribute__((noinline)) void fn_0054c8ce(X86 *RECOMP_CTX c) {
    {   /* 0054c8ce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0054c8cf MOV EDI,dword ptr [ESP + 0x18] */
    c->eip = 0x54c8cfu; recomp_jump(c, 0x54c8d3u); return;
}
__attribute__((noinline)) void fn_0054c8d3(X86 *RECOMP_CTX c) {
    {   /* 0054c8d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054c8d4 MOV ECX,EDI */
    {   /* 0054c8d6 CALL 0x54c670 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c8dbu);
        recomp_call(c, 0x54c670u);
    }
    c->eip = 0x54c8d6u; recomp_jump(c, 0x54c8dbu); return;
}
__attribute__((noinline)) void fn_0054c8db(X86 *RECOMP_CTX c) {
    {   /* 0054c8db ADD ESI,0x40 */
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
    {   /* 0054c8de ADD EDI,0x40 */
        uint32_t a_ = c->r[7], b_ = 0x40u;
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
    {   /* 0054c8e1 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x54c8e3u; recomp_jump(c, 0x54c8d3u); return; }  /* 0054c8e3 JNE 0x54c8d3 */
    c->eip = 0x54c8e3u; recomp_jump(c, 0x54c8e5u); return;
}
__attribute__((noinline)) void fn_0054c8e5(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0054c8e5 MOV EAX,EDI */
    {   /* 0054c8e7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054c8e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c8e9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c8ea RET */
}
__attribute__((noinline)) void fn_0054c8eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054c8eb MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0054c8ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c8f0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c8f1 RET */
}
__attribute__((noinline)) void fn_0054c900(X86 *RECOMP_CTX c) {
    {   /* 0054c900 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0054c901 MOV EBP,ESP */
    {   /* 0054c903 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c905 PUSH 0x97fd21 */
        uint32_t v_ = 0x97fd21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054c90a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054c910 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054c911 MOV dword ptr FS:[0x0],ESP */
    {   /* 0054c918 SUB ESP,0x8 */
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
    {   /* 0054c91b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c91c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 0054c91d MOV ESI,dword ptr [EBP + 0x10] */
    {   /* 0054c920 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0054c921 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0054c924 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0054c926 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0054c929 MOV dword ptr [EBP + -0x14],ESI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0054c92c MOV dword ptr [EBP + -0x4],EBX */
    ;  /* 0054c92f NOP */
    c->eip = 0x54c92fu; recomp_jump(c, 0x54c930u); return;
}
__attribute__((noinline)) void fn_0054c930(X86 *RECOMP_CTX c) {
    {   /* 0054c930 CMP EDI,dword ptr [EBP + 0xc] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[5] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54c933u; recomp_jump(c, 0x54c99bu); return; }  /* 0054c933 JE 0x54c99b */
    c->eip = 0x54c933u; recomp_jump(c, 0x54c935u); return;
}
__attribute__((noinline)) void fn_0054c935(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[6]));  /* 0054c935 MOV dword ptr [EBP + 0x8],ESI */
    {   /* 0054c938 CMP ESI,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0054c93a MOV byte ptr [EBP + -0x4],0x1 */
    if (c->eflags_zf) { c->eip = 0x54c93eu; recomp_jump(c, 0x54c950u); return; }  /* 0054c93e JE 0x54c950 */
    c->eip = 0x54c93eu; recomp_jump(c, 0x54c940u); return;
}
__attribute__((noinline)) void fn_0054c940(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0054c940 MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[7] + 0x4u);  /* 0054c942 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0054c945 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0054c946 LEA ECX,dword ptr [ESI + 0x4] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0054c949 MOV dword ptr [ESI],EAX */
    {   /* 0054c94b CALL 0x54c200 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c950u);
        recomp_call(c, 0x54c200u);
    }
    c->eip = 0x54c94bu; recomp_jump(c, 0x54c950u); return;
}
__attribute__((noinline)) void fn_0054c950(X86 *RECOMP_CTX c) {
    {   /* 0054c950 ADD ESI,0x14 */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0054c953 MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[6]));  /* 0054c956 MOV dword ptr [EBP + 0x10],ESI */
    {   /* 0054c959 ADD EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    c->eip = 0x54c95cu; recomp_jump(c, 0x54c930u); return;  /* 0054c95c JMP 0x54c930 */
}
__attribute__((noinline)) void fn_0054c99b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0054c99b MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0054c99e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c99f MOV EAX,ESI */
    {   /* 0054c9a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054c9a2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054c9a9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0054c9aa MOV ESP,EBP */
    {   /* 0054c9ac POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054c9ad RET */
}
__attribute__((noinline)) void fn_0054c9d0(X86 *RECOMP_CTX c) {
    {   /* 0054c9d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0054c9d1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0054c9d5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0054c9d6 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0054c9da CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54c9dcu; recomp_jump(c, 0x54c9eeu); return; }  /* 0054c9dc JE 0x54c9ee */
    c->eip = 0x54c9dcu; recomp_jump(c, 0x54c9deu); return;
}
__attribute__((noinline)) void fn_0054c9de(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0054c9de MOV EDI,EDI */
    c->eip = 0x54c9deu; recomp_jump(c, 0x54c9e0u); return;
}
__attribute__((noinline)) void fn_0054c9e0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054c9e0 MOV ECX,ESI */
    {   /* 0054c9e2 CALL 0x54bfe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c9e7u);
        recomp_call(c, 0x54bfe0u);
    }
    c->eip = 0x54c9e2u; recomp_jump(c, 0x54c9e7u); return;
}
__attribute__((noinline)) void fn_0054c9e7(X86 *RECOMP_CTX c) {
    {   /* 0054c9e7 ADD ESI,0x2c */
        uint32_t a_ = c->r[6], b_ = 0x2cu;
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
    {   /* 0054c9ea CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54c9ecu; recomp_jump(c, 0x54c9e0u); return; }  /* 0054c9ec JNE 0x54c9e0 */
    c->eip = 0x54c9ecu; recomp_jump(c, 0x54c9eeu); return;
}
__attribute__((noinline)) void fn_0054c9ee(X86 *RECOMP_CTX c) {
    {   /* 0054c9ee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054c9ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054c9f0 RET 0x8 */
}
__attribute__((noinline)) void fn_0054ca00(X86 *RECOMP_CTX c) {
    {   /* 0054ca00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0054ca01 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0054ca05 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0054ca06 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0054ca0a CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54ca0cu; recomp_jump(c, 0x54ca1eu); return; }  /* 0054ca0c JE 0x54ca1e */
    c->eip = 0x54ca0cu; recomp_jump(c, 0x54ca0eu); return;
}
__attribute__((noinline)) void fn_0054ca0e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0054ca0e MOV EDI,EDI */
    c->eip = 0x54ca0eu; recomp_jump(c, 0x54ca10u); return;
}
__attribute__((noinline)) void fn_0054ca10(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054ca10 MOV ECX,ESI */
    {   /* 0054ca12 CALL 0x54c030 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ca17u);
        recomp_call(c, 0x54c030u);
    }
    c->eip = 0x54ca12u; recomp_jump(c, 0x54ca17u); return;
}
__attribute__((noinline)) void fn_0054ca17(X86 *RECOMP_CTX c) {
    {   /* 0054ca17 ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 0054ca1a CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54ca1cu; recomp_jump(c, 0x54ca10u); return; }  /* 0054ca1c JNE 0x54ca10 */
    c->eip = 0x54ca1cu; recomp_jump(c, 0x54ca1eu); return;
}
__attribute__((noinline)) void fn_0054ca1e(X86 *RECOMP_CTX c) {
    {   /* 0054ca1e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054ca1f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054ca20 RET 0x8 */
}
__attribute__((noinline)) void fn_0054ca30(X86 *RECOMP_CTX c) {
    {   /* 0054ca30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0054ca31 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0054ca35 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0054ca36 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0054ca3a CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54ca3cu; recomp_jump(c, 0x54ca4eu); return; }  /* 0054ca3c JE 0x54ca4e */
    c->eip = 0x54ca3cu; recomp_jump(c, 0x54ca3eu); return;
}
__attribute__((noinline)) void fn_0054ca3e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0054ca3e MOV EDI,EDI */
    c->eip = 0x54ca3eu; recomp_jump(c, 0x54ca40u); return;
}
__attribute__((noinline)) void fn_0054ca40(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054ca40 MOV ECX,ESI */
    {   /* 0054ca42 CALL 0x939460 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ca47u);
        recomp_call(c, 0x939460u);
    }
    c->eip = 0x54ca42u; recomp_jump(c, 0x54ca47u); return;
}
__attribute__((noinline)) void fn_0054ca47(X86 *RECOMP_CTX c) {
    {   /* 0054ca47 ADD ESI,0x14 */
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
    {   /* 0054ca4a CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54ca4cu; recomp_jump(c, 0x54ca40u); return; }  /* 0054ca4c JNE 0x54ca40 */
    c->eip = 0x54ca4cu; recomp_jump(c, 0x54ca4eu); return;
}
__attribute__((noinline)) void fn_0054ca4e(X86 *RECOMP_CTX c) {
    {   /* 0054ca4e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054ca4f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054ca50 RET 0x8 */
}
__attribute__((noinline)) void fn_0054ca60(X86 *RECOMP_CTX c) {
    {   /* 0054ca60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0054ca61 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0054ca65 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0054ca66 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0054ca6a CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54ca6cu; recomp_jump(c, 0x54ca7eu); return; }  /* 0054ca6c JE 0x54ca7e */
    c->eip = 0x54ca6cu; recomp_jump(c, 0x54ca6eu); return;
}
__attribute__((noinline)) void fn_0054ca6e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0054ca6e MOV EDI,EDI */
    c->eip = 0x54ca6eu; recomp_jump(c, 0x54ca70u); return;
}
__attribute__((noinline)) void fn_0054ca70(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054ca70 MOV ECX,ESI */
    {   /* 0054ca72 CALL 0x54c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ca77u);
        recomp_call(c, 0x54c080u);
    }
    c->eip = 0x54ca72u; recomp_jump(c, 0x54ca77u); return;
}
__attribute__((noinline)) void fn_0054ca77(X86 *RECOMP_CTX c) {
    {   /* 0054ca77 ADD ESI,0x40 */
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
    {   /* 0054ca7a CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54ca7cu; recomp_jump(c, 0x54ca70u); return; }  /* 0054ca7c JNE 0x54ca70 */
    c->eip = 0x54ca7cu; recomp_jump(c, 0x54ca7eu); return;
}
__attribute__((noinline)) void fn_0054ca7e(X86 *RECOMP_CTX c) {
    {   /* 0054ca7e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054ca7f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054ca80 RET 0x8 */
}
__attribute__((noinline)) void fn_0054ca90(X86 *RECOMP_CTX c) {
    {   /* 0054ca90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0054ca91 MOV EBP,ESP */
    {   /* 0054ca93 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ca95 PUSH 0x97fd30 */
        uint32_t v_ = 0x97fd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054ca9a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054caa0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054caa1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0054caa8 SUB ESP,0x8 */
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
    {   /* 0054caab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0054caac MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0054caaf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0054cab0 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0054cab3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x10u));  /* 0054cab4 MOV EDI,dword ptr [EBP + 0x10] */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0054cab7 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[7]));  /* 0054caba MOV dword ptr [EBP + -0x14],EDI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0054cabd MOV dword ptr [EBP + -0x4],0x0 */
    c->eip = 0x54cabdu; recomp_jump(c, 0x54cac4u); return;
}
__attribute__((noinline)) void fn_0054cac4(X86 *RECOMP_CTX c) {
    {   /* 0054cac4 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54cac6u; recomp_jump(c, 0x54cb09u); return; }  /* 0054cac6 JE 0x54cb09 */
    c->eip = 0x54cac6u; recomp_jump(c, 0x54cac8u); return;
}
__attribute__((noinline)) void fn_0054cac8(X86 *RECOMP_CTX c) {
    {   /* 0054cac8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cac9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054caca CALL 0x54c770 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cacfu);
        recomp_call(c, 0x54c770u);
    }
    c->eip = 0x54cacau; recomp_jump(c, 0x54cacfu); return;
}
__attribute__((noinline)) void fn_0054cacf(X86 *RECOMP_CTX c) {
    {   /* 0054cacf ADD EDI,0x40 */
        uint32_t a_ = c->r[7], b_ = 0x40u;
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
    {   /* 0054cad2 ADD ESP,0x8 */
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
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[7]));  /* 0054cad5 MOV dword ptr [EBP + 0x10],EDI */
    {   /* 0054cad8 ADD ESI,0x40 */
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
    c->eip = 0x54cadbu; recomp_jump(c, 0x54cac4u); return;  /* 0054cadb JMP 0x54cac4 */
}
__attribute__((noinline)) void fn_0054cb09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0054cb09 MOV ECX,dword ptr [EBP + -0xc] */
    c->r[0] = c->r[7];  /* 0054cb0c MOV EAX,EDI */
    {   /* 0054cb0e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054cb0f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054cb10 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054cb17 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0054cb18 MOV ESP,EBP */
    {   /* 0054cb1a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054cb1b RET */
}
__attribute__((noinline)) void fn_0054cb20(X86 *RECOMP_CTX c) {
    {   /* 0054cb20 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0054cb21 MOV EBX,ECX */
    {   /* 0054cb23 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0054cb24 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0054cb27 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54cb29u; recomp_jump(c, 0x54cb4eu); return; }  /* 0054cb29 JE 0x54cb4e */
    c->eip = 0x54cb29u; recomp_jump(c, 0x54cb2bu); return;
}
__attribute__((noinline)) void fn_0054cb2b(X86 *RECOMP_CTX c) {
    {   /* 0054cb2b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0054cb2c MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0054cb2f CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54cb31u; recomp_jump(c, 0x54cb41u); return; }  /* 0054cb31 JE 0x54cb41 */
    c->eip = 0x54cb31u; recomp_jump(c, 0x54cb33u); return;
}
__attribute__((noinline)) void fn_0054cb33(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054cb33 MOV ECX,ESI */
    {   /* 0054cb35 CALL 0x54bfe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cb3au);
        recomp_call(c, 0x54bfe0u);
    }
    c->eip = 0x54cb35u; recomp_jump(c, 0x54cb3au); return;
}
__attribute__((noinline)) void fn_0054cb3a(X86 *RECOMP_CTX c) {
    {   /* 0054cb3a ADD ESI,0x2c */
        uint32_t a_ = c->r[6], b_ = 0x2cu;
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
    {   /* 0054cb3d CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54cb3fu; recomp_jump(c, 0x54cb33u); return; }  /* 0054cb3f JNE 0x54cb33 */
    c->eip = 0x54cb3fu; recomp_jump(c, 0x54cb41u); return;
}
__attribute__((noinline)) void fn_0054cb41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054cb41 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054cb44 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cb45 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cb4au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54cb45u; recomp_jump(c, 0x54cb4au); return;
}
__attribute__((noinline)) void fn_0054cb4a(X86 *RECOMP_CTX c) {
    {   /* 0054cb4a ADD ESP,0x4 */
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
    {   /* 0054cb4d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x54cb4du; recomp_jump(c, 0x54cb4eu); return;
}
__attribute__((noinline)) void fn_0054cb4e(X86 *RECOMP_CTX c) {
    {   /* 0054cb4e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(0x0u));  /* 0054cb4f MOV dword ptr [EBX + 0x4],0x0 */
    wr32((c->r[3] + 0x8u), (uint32_t)(0x0u));  /* 0054cb56 MOV dword ptr [EBX + 0x8],0x0 */
    wr32((c->r[3] + 0xcu), (uint32_t)(0x0u));  /* 0054cb5d MOV dword ptr [EBX + 0xc],0x0 */
    {   /* 0054cb64 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054cb65 RET */
}
__attribute__((noinline)) void fn_0054cb70(X86 *RECOMP_CTX c) {
    {   /* 0054cb70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0054cb71 MOV EBX,ECX */
    {   /* 0054cb73 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0054cb74 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0054cb77 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54cb79u; recomp_jump(c, 0x54cb9eu); return; }  /* 0054cb79 JE 0x54cb9e */
    c->eip = 0x54cb79u; recomp_jump(c, 0x54cb7bu); return;
}
__attribute__((noinline)) void fn_0054cb7b(X86 *RECOMP_CTX c) {
    {   /* 0054cb7b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0054cb7c MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0054cb7f CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54cb81u; recomp_jump(c, 0x54cb91u); return; }  /* 0054cb81 JE 0x54cb91 */
    c->eip = 0x54cb81u; recomp_jump(c, 0x54cb83u); return;
}
__attribute__((noinline)) void fn_0054cb83(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054cb83 MOV ECX,ESI */
    {   /* 0054cb85 CALL 0x54c030 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cb8au);
        recomp_call(c, 0x54c030u);
    }
    c->eip = 0x54cb85u; recomp_jump(c, 0x54cb8au); return;
}
__attribute__((noinline)) void fn_0054cb8a(X86 *RECOMP_CTX c) {
    {   /* 0054cb8a ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 0054cb8d CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54cb8fu; recomp_jump(c, 0x54cb83u); return; }  /* 0054cb8f JNE 0x54cb83 */
    c->eip = 0x54cb8fu; recomp_jump(c, 0x54cb91u); return;
}
__attribute__((noinline)) void fn_0054cb91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054cb91 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054cb94 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cb95 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cb9au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54cb95u; recomp_jump(c, 0x54cb9au); return;
}
__attribute__((noinline)) void fn_0054cb9a(X86 *RECOMP_CTX c) {
    {   /* 0054cb9a ADD ESP,0x4 */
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
    {   /* 0054cb9d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x54cb9du; recomp_jump(c, 0x54cb9eu); return;
}
__attribute__((noinline)) void fn_0054cb9e(X86 *RECOMP_CTX c) {
    {   /* 0054cb9e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(0x0u));  /* 0054cb9f MOV dword ptr [EBX + 0x4],0x0 */
    wr32((c->r[3] + 0x8u), (uint32_t)(0x0u));  /* 0054cba6 MOV dword ptr [EBX + 0x8],0x0 */
    wr32((c->r[3] + 0xcu), (uint32_t)(0x0u));  /* 0054cbad MOV dword ptr [EBX + 0xc],0x0 */
    {   /* 0054cbb4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054cbb5 RET */
}
__attribute__((noinline)) void fn_0054cbc0(X86 *RECOMP_CTX c) {
    {   /* 0054cbc0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0054cbc1 MOV EBX,ECX */
    {   /* 0054cbc3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0054cbc4 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0054cbc7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54cbc9u; recomp_jump(c, 0x54cbeeu); return; }  /* 0054cbc9 JE 0x54cbee */
    c->eip = 0x54cbc9u; recomp_jump(c, 0x54cbcbu); return;
}
__attribute__((noinline)) void fn_0054cbcb(X86 *RECOMP_CTX c) {
    {   /* 0054cbcb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0054cbcc MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0054cbcf CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54cbd1u; recomp_jump(c, 0x54cbe1u); return; }  /* 0054cbd1 JE 0x54cbe1 */
    c->eip = 0x54cbd1u; recomp_jump(c, 0x54cbd3u); return;
}
__attribute__((noinline)) void fn_0054cbd3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054cbd3 MOV ECX,ESI */
    {   /* 0054cbd5 CALL 0x939460 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cbdau);
        recomp_call(c, 0x939460u);
    }
    c->eip = 0x54cbd5u; recomp_jump(c, 0x54cbdau); return;
}
__attribute__((noinline)) void fn_0054cbda(X86 *RECOMP_CTX c) {
    {   /* 0054cbda ADD ESI,0x14 */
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
    {   /* 0054cbdd CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54cbdfu; recomp_jump(c, 0x54cbd3u); return; }  /* 0054cbdf JNE 0x54cbd3 */
    c->eip = 0x54cbdfu; recomp_jump(c, 0x54cbe1u); return;
}
__attribute__((noinline)) void fn_0054cbe1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054cbe1 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054cbe4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cbe5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cbeau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54cbe5u; recomp_jump(c, 0x54cbeau); return;
}
__attribute__((noinline)) void fn_0054cbea(X86 *RECOMP_CTX c) {
    {   /* 0054cbea ADD ESP,0x4 */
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
    {   /* 0054cbed POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x54cbedu; recomp_jump(c, 0x54cbeeu); return;
}
__attribute__((noinline)) void fn_0054cbee(X86 *RECOMP_CTX c) {
    {   /* 0054cbee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(0x0u));  /* 0054cbef MOV dword ptr [EBX + 0x4],0x0 */
    wr32((c->r[3] + 0x8u), (uint32_t)(0x0u));  /* 0054cbf6 MOV dword ptr [EBX + 0x8],0x0 */
    wr32((c->r[3] + 0xcu), (uint32_t)(0x0u));  /* 0054cbfd MOV dword ptr [EBX + 0xc],0x0 */
    {   /* 0054cc04 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054cc05 RET */
}
__attribute__((noinline)) void fn_0054cc10(X86 *RECOMP_CTX c) {
    {   /* 0054cc10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0054cc11 MOV EBX,ECX */
    {   /* 0054cc13 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0054cc14 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 0054cc17 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54cc19u; recomp_jump(c, 0x54cc3eu); return; }  /* 0054cc19 JE 0x54cc3e */
    c->eip = 0x54cc19u; recomp_jump(c, 0x54cc1bu); return;
}
__attribute__((noinline)) void fn_0054cc1b(X86 *RECOMP_CTX c) {
    {   /* 0054cc1b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0054cc1c MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0054cc1f CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54cc21u; recomp_jump(c, 0x54cc31u); return; }  /* 0054cc21 JE 0x54cc31 */
    c->eip = 0x54cc21u; recomp_jump(c, 0x54cc23u); return;
}
__attribute__((noinline)) void fn_0054cc23(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054cc23 MOV ECX,ESI */
    {   /* 0054cc25 CALL 0x54c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cc2au);
        recomp_call(c, 0x54c080u);
    }
    c->eip = 0x54cc25u; recomp_jump(c, 0x54cc2au); return;
}
__attribute__((noinline)) void fn_0054cc2a(X86 *RECOMP_CTX c) {
    {   /* 0054cc2a ADD ESI,0x40 */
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
    {   /* 0054cc2d CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54cc2fu; recomp_jump(c, 0x54cc23u); return; }  /* 0054cc2f JNE 0x54cc23 */
    c->eip = 0x54cc2fu; recomp_jump(c, 0x54cc31u); return;
}
__attribute__((noinline)) void fn_0054cc31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054cc31 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054cc34 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cc35 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cc3au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54cc35u; recomp_jump(c, 0x54cc3au); return;
}
__attribute__((noinline)) void fn_0054cc3a(X86 *RECOMP_CTX c) {
    {   /* 0054cc3a ADD ESP,0x4 */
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
    {   /* 0054cc3d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x54cc3du; recomp_jump(c, 0x54cc3eu); return;
}
__attribute__((noinline)) void fn_0054cc3e(X86 *RECOMP_CTX c) {
    {   /* 0054cc3e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(0x0u));  /* 0054cc3f MOV dword ptr [EBX + 0x4],0x0 */
    wr32((c->r[3] + 0x8u), (uint32_t)(0x0u));  /* 0054cc46 MOV dword ptr [EBX + 0x8],0x0 */
    wr32((c->r[3] + 0xcu), (uint32_t)(0x0u));  /* 0054cc4d MOV dword ptr [EBX + 0xc],0x0 */
    {   /* 0054cc54 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054cc55 RET */
}
__attribute__((noinline)) void fn_0054cc60(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0054cc60 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0054cc64 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0054cc65 MOV EBP,ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0054cc67 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0054cc6b CMP ECX,EDX */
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
    if (c->eflags_zf) { c->eip = 0x54cc6du; recomp_jump(c, 0x54cca8u); return; }  /* 0054cc6d JE 0x54cca8 */
    c->eip = 0x54cc6du; recomp_jump(c, 0x54cc6fu); return;
}
__attribute__((noinline)) void fn_0054cc6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0054cc6f MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0054cc72 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cc73 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0054cc74 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0054cc78 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cc79 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cc7a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cc7b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cc7c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cc7d CALL 0x54c880 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cc82u);
        recomp_call(c, 0x54c880u);
    }
    c->eip = 0x54cc7du; recomp_jump(c, 0x54cc82u); return;
}
__attribute__((noinline)) void fn_0054cc82(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0054cc82 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[7] = c->r[0];  /* 0054cc85 MOV EDI,EAX */
    {   /* 0054cc87 ADD ESP,0x10 */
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
    {   /* 0054cc8a CMP EDI,EBX */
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
    c->r[6] = c->r[7];  /* 0054cc8c MOV ESI,EDI */
    if (c->eflags_zf) { c->eip = 0x54cc8eu; recomp_jump(c, 0x54cc9eu); return; }  /* 0054cc8e JE 0x54cc9e */
    c->eip = 0x54cc8eu; recomp_jump(c, 0x54cc90u); return;
}
__attribute__((noinline)) void fn_0054cc90(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054cc90 MOV ECX,ESI */
    {   /* 0054cc92 CALL 0x939460 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cc97u);
        recomp_call(c, 0x939460u);
    }
    c->eip = 0x54cc92u; recomp_jump(c, 0x54cc97u); return;
}
__attribute__((noinline)) void fn_0054cc97(X86 *RECOMP_CTX c) {
    {   /* 0054cc97 ADD ESI,0x14 */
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
    {   /* 0054cc9a CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x54cc9cu; recomp_jump(c, 0x54cc90u); return; }  /* 0054cc9c JNE 0x54cc90 */
    c->eip = 0x54cc9cu; recomp_jump(c, 0x54cc9eu); return;
}
__attribute__((noinline)) void fn_0054cc9e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0054cc9e MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[7]));  /* 0054cca2 MOV dword ptr [EBP + 0x8],EDI */
    {   /* 0054cca5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054cca6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054cca7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x54cca7u; recomp_jump(c, 0x54cca8u); return;
}
__attribute__((noinline)) void fn_0054cca8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0054cca8 MOV EAX,dword ptr [ESP + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0054ccac MOV dword ptr [EAX],ECX */
    {   /* 0054ccae POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0054ccaf RET 0xc */
}
__attribute__((noinline)) void fn_0054ccc0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0054ccc0 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0054ccc4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0054ccc5 MOV EBP,ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0054ccc7 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0054cccb CMP ECX,EDX */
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
    if (c->eflags_zf) { c->eip = 0x54cccdu; recomp_jump(c, 0x54cd08u); return; }  /* 0054cccd JE 0x54cd08 */
    c->eip = 0x54cccdu; recomp_jump(c, 0x54cccfu); return;
}
__attribute__((noinline)) void fn_0054cccf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0054cccf MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0054ccd2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ccd3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0054ccd4 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0054ccd8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ccd9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ccda PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ccdb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ccdc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ccdd CALL 0x54c8c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cce2u);
        recomp_call(c, 0x54c8c0u);
    }
    c->eip = 0x54ccddu; recomp_jump(c, 0x54cce2u); return;
}
__attribute__((noinline)) void fn_0054cce2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0054cce2 MOV EBX,dword ptr [EBP + 0x8] */
    c->r[7] = c->r[0];  /* 0054cce5 MOV EDI,EAX */
    {   /* 0054cce7 ADD ESP,0x10 */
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
    {   /* 0054ccea CMP EDI,EBX */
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
    c->r[6] = c->r[7];  /* 0054ccec MOV ESI,EDI */
    if (c->eflags_zf) { c->eip = 0x54cceeu; recomp_jump(c, 0x54ccfeu); return; }  /* 0054ccee JE 0x54ccfe */
    c->eip = 0x54cceeu; recomp_jump(c, 0x54ccf0u); return;
}
__attribute__((noinline)) void fn_0054ccf0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054ccf0 MOV ECX,ESI */
    {   /* 0054ccf2 CALL 0x54c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ccf7u);
        recomp_call(c, 0x54c080u);
    }
    c->eip = 0x54ccf2u; recomp_jump(c, 0x54ccf7u); return;
}
__attribute__((noinline)) void fn_0054ccf7(X86 *RECOMP_CTX c) {
    {   /* 0054ccf7 ADD ESI,0x40 */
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
    {   /* 0054ccfa CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x54ccfcu; recomp_jump(c, 0x54ccf0u); return; }  /* 0054ccfc JNE 0x54ccf0 */
    c->eip = 0x54ccfcu; recomp_jump(c, 0x54ccfeu); return;
}
__attribute__((noinline)) void fn_0054ccfe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0054ccfe MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[7]));  /* 0054cd02 MOV dword ptr [EBP + 0x8],EDI */
    {   /* 0054cd05 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054cd06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054cd07 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x54cd07u; recomp_jump(c, 0x54cd08u); return;
}
__attribute__((noinline)) void fn_0054cd08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0054cd08 MOV EAX,dword ptr [ESP + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0054cd0c MOV dword ptr [EAX],ECX */
    {   /* 0054cd0e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0054cd0f RET 0xc */
}
__attribute__((noinline)) void fn_0054cd30(X86 *RECOMP_CTX c) {
    c->eip = 0x54cd30u; recomp_jump(c, 0x54cbc0u); return;  /* 0054cd30 JMP 0x54cbc0 */
}
__attribute__((noinline)) void fn_0054cd40(X86 *RECOMP_CTX c) {
    c->eip = 0x54cd40u; recomp_jump(c, 0x54cc10u); return;  /* 0054cd40 JMP 0x54cc10 */
}
__attribute__((noinline)) void fn_0054cd50(X86 *RECOMP_CTX c) {
    {   /* 0054cd50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cd52 PUSH 0x97fda3 */
        uint32_t v_ = 0x97fda3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054cd57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054cd5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054cd5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054cd65 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[1];  /* 0054cd66 MOV EAX,ECX */
    {   /* 0054cd68 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0054cd6a MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0054cd6d MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0054cd70 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 0054cd73 MOV dword ptr [EAX + 0x14],ECX */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[1]));  /* 0054cd76 MOV dword ptr [EAX + 0x18],ECX */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[1]));  /* 0054cd79 MOV dword ptr [EAX + 0x1c],ECX */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[1]));  /* 0054cd7c MOV dword ptr [EAX + 0x24],ECX */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[1]));  /* 0054cd7f MOV dword ptr [EAX + 0x28],ECX */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[1]));  /* 0054cd82 MOV dword ptr [EAX + 0x2c],ECX */
    wr32((c->r[0] + 0x34u), (uint32_t)(c->r[1]));  /* 0054cd85 MOV dword ptr [EAX + 0x34],ECX */
    wr32((c->r[0] + 0x38u), (uint32_t)(c->r[1]));  /* 0054cd88 MOV dword ptr [EAX + 0x38],ECX */
    wr32((c->r[0] + 0x3cu), (uint32_t)(c->r[1]));  /* 0054cd8b MOV dword ptr [EAX + 0x3c],ECX */
    wr32((c->r[0] + 0x44u), (uint32_t)(c->r[1]));  /* 0054cd8e MOV dword ptr [EAX + 0x44],ECX */
    wr32((c->r[0] + 0x48u), (uint32_t)(c->r[1]));  /* 0054cd91 MOV dword ptr [EAX + 0x48],ECX */
    wr32((c->r[0] + 0x4cu), (uint32_t)(c->r[1]));  /* 0054cd94 MOV dword ptr [EAX + 0x4c],ECX */
    wr32((c->r[0] + 0x54u), (uint32_t)(c->r[1]));  /* 0054cd97 MOV dword ptr [EAX + 0x54],ECX */
    wr32((c->r[0] + 0x58u), (uint32_t)(c->r[1]));  /* 0054cd9a MOV dword ptr [EAX + 0x58],ECX */
    wr32((c->r[0] + 0x5cu), (uint32_t)(c->r[1]));  /* 0054cd9d MOV dword ptr [EAX + 0x5c],ECX */
    wr32((c->r[0] + 0x64u), (uint32_t)(c->r[1]));  /* 0054cda0 MOV dword ptr [EAX + 0x64],ECX */
    wr32((c->r[0] + 0x68u), (uint32_t)(c->r[1]));  /* 0054cda3 MOV dword ptr [EAX + 0x68],ECX */
    wr32((c->r[0] + 0x6cu), (uint32_t)(c->r[1]));  /* 0054cda6 MOV dword ptr [EAX + 0x6c],ECX */
    wr32((c->r[0] + 0x74u), (uint32_t)(c->r[1]));  /* 0054cda9 MOV dword ptr [EAX + 0x74],ECX */
    wr32((c->r[0] + 0x78u), (uint32_t)(c->r[1]));  /* 0054cdac MOV dword ptr [EAX + 0x78],ECX */
    wr32((c->r[0] + 0x7cu), (uint32_t)(c->r[1]));  /* 0054cdaf MOV dword ptr [EAX + 0x7c],ECX */
    wr32((c->r[0] + 0x84u), (uint32_t)(c->r[1]));  /* 0054cdb2 MOV dword ptr [EAX + 0x84],ECX */
    wr32((c->r[0] + 0x88u), (uint32_t)(c->r[1]));  /* 0054cdb8 MOV dword ptr [EAX + 0x88],ECX */
    wr32((c->r[0] + 0x8cu), (uint32_t)(c->r[1]));  /* 0054cdbe MOV dword ptr [EAX + 0x8c],ECX */
    wr32((c->r[0] + 0x94u), (uint32_t)(c->r[1]));  /* 0054cdc4 MOV dword ptr [EAX + 0x94],ECX */
    wr32((c->r[0] + 0x98u), (uint32_t)(c->r[1]));  /* 0054cdca MOV dword ptr [EAX + 0x98],ECX */
    wr32((c->r[0] + 0x9cu), (uint32_t)(c->r[1]));  /* 0054cdd0 MOV dword ptr [EAX + 0x9c],ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054cdd6 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054cdda MOV dword ptr FS:[0x0],ECX */
    {   /* 0054cde1 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054cde4 RET */
}
__attribute__((noinline)) void fn_0054cdf0(X86 *RECOMP_CTX c) {
    {   /* 0054cdf0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cdf2 PUSH 0x97fdce */
        uint32_t v_ = 0x97fdceu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054cdf7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054cdfd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054cdfe MOV dword ptr FS:[0x0],ESP */
    {   /* 0054ce05 SUB ESP,0x20 */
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
    {   /* 0054ce08 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ce09 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ce0a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ce0b PUSH 0x54cd30 */
        uint32_t v_ = 0x54cd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ce10 PUSH 0x9587c0 */
        uint32_t v_ = 0x9587c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054ce15 MOV ESI,ECX */
    {   /* 0054ce17 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ce19 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x4u);  /* 0054ce1b LEA EDI,dword ptr [ESI + 0x4] */
    {   /* 0054ce1e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 0054ce1f MOV dword ptr [ESP + 0x20],ESI */
    {   /* 0054ce23 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x54ce28u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x54ce23u; recomp_jump(c, 0x54ce28u); return;
}
__attribute__((noinline)) void fn_0054ce28(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0054ce28 MOV EDX,dword ptr [ESP + 0x3c] */
    c->r[0] = c->r[2];  /* 0054ce2c MOV EAX,EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0054ce2e MOV dword ptr [ESP + 0x34],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xfu));  /* 0054ce36 MOV dword ptr [ESP + 0x28],0xf */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0054ce3e MOV dword ptr [ESP + 0x24],0x0 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 0054ce46 MOV byte ptr [ESP + 0x14],0x0 */
    c->r[5] = (c->r[0] + 0x1u);  /* 0054ce4b LEA EBP,dword ptr [EAX + 0x1] */
    c->r[7] = c->r[7];  /* 0054ce4e MOV EDI,EDI */
    c->eip = 0x54ce4eu; recomp_jump(c, 0x54ce50u); return;
}
__attribute__((noinline)) void fn_0054ce50(X86 *RECOMP_CTX c) {
L_0054ce50: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0054ce50 MOV CL,byte ptr [EAX] */
    {   /* 0054ce52 INC EAX */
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
    {   /* 0054ce53 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0054ce50u); }  /* 0054ce55 JNE 0x54ce50 */
    c->eip = 0x54ce55u; recomp_jump(c, 0x54ce57u); return;
}
__attribute__((noinline)) void fn_0054ce57(X86 *RECOMP_CTX c) {
    {   /* 0054ce57 SUB EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    {   /* 0054ce59 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ce5a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0054ce5b LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0054ce5f CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ce64u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x54ce5fu; recomp_jump(c, 0x54ce64u); return;
}
__attribute__((noinline)) void fn_0054ce64(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x14u);  /* 0054ce64 LEA EAX,dword ptr [ESI + 0x14] */
    {   /* 0054ce67 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ce68 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0054ce69 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0054ce6d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ce6e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x44u), (uint8_t)(0x1u));  /* 0054ce6f MOV byte ptr [ESP + 0x44],0x1 */
    {   /* 0054ce74 CALL 0x958180 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ce79u);
        recomp_call(c, 0x958180u);
    }
    c->eip = 0x54ce74u; recomp_jump(c, 0x54ce79u); return;
}
__attribute__((noinline)) void fn_0054ce79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0054ce79 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 0054ce7d ADD ESP,0x10 */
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
    {   /* 0054ce80 CMP EAX,0x10 */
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
    if (c->eflags_cf) { c->eip = 0x54ce83u; recomp_jump(c, 0x54ce92u); return; }  /* 0054ce83 JB 0x54ce92 */
    c->eip = 0x54ce83u; recomp_jump(c, 0x54ce85u); return;
}
__attribute__((noinline)) void fn_0054ce85(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054ce85 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054ce89 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ce8a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ce8fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54ce8au; recomp_jump(c, 0x54ce8fu); return;
}
__attribute__((noinline)) void fn_0054ce8f(X86 *RECOMP_CTX c) {
    {   /* 0054ce8f ADD ESP,0x4 */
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
    c->eip = 0x54ce8fu; recomp_jump(c, 0x54ce92u); return;
}
__attribute__((noinline)) void fn_0054ce92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0054ce92 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0054ce96 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054ce97 MOV EAX,ESI */
    {   /* 0054ce99 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054ce9a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054ce9b MOV dword ptr FS:[0x0],ECX */
    {   /* 0054cea2 ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054cea5 RET 0x4 */
}
__attribute__((noinline)) void fn_0054ceb0(X86 *RECOMP_CTX c) {
    {   /* 0054ceb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054ceb1 MOV ESI,ECX */
    {   /* 0054ceb3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x4u);  /* 0054ceb4 LEA EDI,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[7];  /* 0054ceb7 MOV ECX,EDI */
    {   /* 0054ceb9 CALL 0x54cbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cebeu);
        recomp_call(c, 0x54cbc0u);
    }
    c->eip = 0x54ceb9u; recomp_jump(c, 0x54cebeu); return;
}
__attribute__((noinline)) void fn_0054cebe(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x14u);  /* 0054cebe LEA ECX,dword ptr [ESI + 0x14] */
    {   /* 0054cec1 CALL 0x54cbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cec6u);
        recomp_call(c, 0x54cbc0u);
    }
    c->eip = 0x54cec1u; recomp_jump(c, 0x54cec6u); return;
}
__attribute__((noinline)) void fn_0054cec6(X86 *RECOMP_CTX c) {
    {   /* 0054cec6 PUSH 0x54cd30 */
        uint32_t v_ = 0x54cd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cecb PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cecd PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cecf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ced0 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x54ced5u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x54ced0u; recomp_jump(c, 0x54ced5u); return;
}
__attribute__((noinline)) void fn_0054ced5(X86 *RECOMP_CTX c) {
    {   /* 0054ced5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054ced6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054ced7 RET */
}
__attribute__((noinline)) void fn_0054cee0(X86 *RECOMP_CTX c) {
    {   /* 0054cee0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cee2 PUSH 0x97fdfe */
        uint32_t v_ = 0x97fdfeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054cee7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054ceed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054ceee MOV dword ptr FS:[0x0],ESP */
    {   /* 0054cef5 SUB ESP,0x20 */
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
    {   /* 0054cef8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cef9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cefa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cefb PUSH 0x54cd40 */
        uint32_t v_ = 0x54cd40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cf00 PUSH 0x9587c0 */
        uint32_t v_ = 0x9587c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054cf05 MOV ESI,ECX */
    {   /* 0054cf07 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cf09 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x4u);  /* 0054cf0b LEA EDI,dword ptr [ESI + 0x4] */
    {   /* 0054cf0e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 0054cf0f MOV dword ptr [ESP + 0x20],ESI */
    {   /* 0054cf13 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x54cf18u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x54cf13u; recomp_jump(c, 0x54cf18u); return;
}
__attribute__((noinline)) void fn_0054cf18(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0054cf18 MOV EDX,dword ptr [ESP + 0x3c] */
    c->r[0] = c->r[2];  /* 0054cf1c MOV EAX,EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0054cf1e MOV dword ptr [ESP + 0x34],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xfu));  /* 0054cf26 MOV dword ptr [ESP + 0x28],0xf */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0054cf2e MOV dword ptr [ESP + 0x24],0x0 */
    wr8((c->r[4] + 0x14u), (uint8_t)(0x0u));  /* 0054cf36 MOV byte ptr [ESP + 0x14],0x0 */
    c->r[5] = (c->r[0] + 0x1u);  /* 0054cf3b LEA EBP,dword ptr [EAX + 0x1] */
    c->r[7] = c->r[7];  /* 0054cf3e MOV EDI,EDI */
    c->eip = 0x54cf3eu; recomp_jump(c, 0x54cf40u); return;
}
__attribute__((noinline)) void fn_0054cf40(X86 *RECOMP_CTX c) {
L_0054cf40: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0054cf40 MOV CL,byte ptr [EAX] */
    {   /* 0054cf42 INC EAX */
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
    {   /* 0054cf43 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0054cf40u); }  /* 0054cf45 JNE 0x54cf40 */
    c->eip = 0x54cf45u; recomp_jump(c, 0x54cf47u); return;
}
__attribute__((noinline)) void fn_0054cf47(X86 *RECOMP_CTX c) {
    {   /* 0054cf47 SUB EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    {   /* 0054cf49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cf4a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0054cf4b LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0054cf4f CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cf54u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x54cf4fu; recomp_jump(c, 0x54cf54u); return;
}
__attribute__((noinline)) void fn_0054cf54(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x14u);  /* 0054cf54 LEA EAX,dword ptr [ESI + 0x14] */
    {   /* 0054cf57 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cf58 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0054cf59 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0054cf5d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cf5e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x44u), (uint8_t)(0x1u));  /* 0054cf5f MOV byte ptr [ESP + 0x44],0x1 */
    {   /* 0054cf64 CALL 0x958cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cf69u);
        recomp_call(c, 0x958cb0u);
    }
    c->eip = 0x54cf64u; recomp_jump(c, 0x54cf69u); return;
}
__attribute__((noinline)) void fn_0054cf69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0054cf69 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 0054cf6d ADD ESP,0x10 */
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
    {   /* 0054cf70 CMP EAX,0x10 */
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
    if (c->eflags_cf) { c->eip = 0x54cf73u; recomp_jump(c, 0x54cf82u); return; }  /* 0054cf73 JB 0x54cf82 */
    c->eip = 0x54cf73u; recomp_jump(c, 0x54cf75u); return;
}
__attribute__((noinline)) void fn_0054cf75(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054cf75 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054cf79 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cf7a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cf7fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54cf7au; recomp_jump(c, 0x54cf7fu); return;
}
__attribute__((noinline)) void fn_0054cf7f(X86 *RECOMP_CTX c) {
    {   /* 0054cf7f ADD ESP,0x4 */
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
    c->eip = 0x54cf7fu; recomp_jump(c, 0x54cf82u); return;
}
__attribute__((noinline)) void fn_0054cf82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0054cf82 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0054cf86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054cf87 MOV EAX,ESI */
    {   /* 0054cf89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054cf8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054cf8b MOV dword ptr FS:[0x0],ECX */
    {   /* 0054cf92 ADD ESP,0x2c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054cf95 RET 0x4 */
}
__attribute__((noinline)) void fn_0054cfa0(X86 *RECOMP_CTX c) {
    {   /* 0054cfa0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cfa2 PUSH 0x97fe26 */
        uint32_t v_ = 0x97fe26u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054cfa7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054cfad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054cfae MOV dword ptr FS:[0x0],ESP */
    {   /* 0054cfb5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cfb6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054cfb7 MOV ESI,ECX */
    {   /* 0054cfb9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0054cfba MOV dword ptr [ESP + 0x8],ESI */
    c->r[7] = (c->r[6] + 0x4u);  /* 0054cfbe LEA EDI,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[7];  /* 0054cfc1 MOV ECX,EDI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0054cfc3 MOV dword ptr [ESP + 0x14],0x0 */
    {   /* 0054cfcb CALL 0x54cc10 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cfd0u);
        recomp_call(c, 0x54cc10u);
    }
    c->eip = 0x54cfcbu; recomp_jump(c, 0x54cfd0u); return;
}
__attribute__((noinline)) void fn_0054cfd0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x14u);  /* 0054cfd0 LEA ECX,dword ptr [ESI + 0x14] */
    {   /* 0054cfd3 CALL 0x54cc10 */
        c->r[4] -= 4; wr32(c->r[4], 0x54cfd8u);
        recomp_call(c, 0x54cc10u);
    }
    c->eip = 0x54cfd3u; recomp_jump(c, 0x54cfd8u); return;
}
__attribute__((noinline)) void fn_0054cfd8(X86 *RECOMP_CTX c) {
    {   /* 0054cfd8 PUSH 0x54cd40 */
        uint32_t v_ = 0x54cd40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cfdd PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cfdf PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054cfe1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0054cfe2 MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 0054cfea CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x54cfefu);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x54cfeau; recomp_jump(c, 0x54cfefu); return;
}
__attribute__((noinline)) void fn_0054cfef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0054cfef MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0054cff3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054cff4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054cff5 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054cffc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054cfff RET */
}
__attribute__((noinline)) void fn_0054d000(X86 *RECOMP_CTX c) {
    {   /* 0054d000 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d002 PUSH 0x97fe5b */
        uint32_t v_ = 0x97fe5bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054d007 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054d00d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054d00e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054d015 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d016 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d018 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d01du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54d018u; recomp_jump(c, 0x54d01du); return;
}
__attribute__((noinline)) void fn_0054d01d(X86 *RECOMP_CTX c) {
    {   /* 0054d01d ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0054d020 MOV dword ptr [ESP],EAX */
    {   /* 0054d023 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0054d025 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x54d02du; recomp_jump(c, 0x54d04au); return; }  /* 0054d02d JE 0x54d04a */
    c->eip = 0x54d02du; recomp_jump(c, 0x54d02fu); return;
}
__attribute__((noinline)) void fn_0054d02f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0054d02f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0054d033 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054d034 MOV ECX,EAX */
    {   /* 0054d036 CALL 0x54cee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d03bu);
        recomp_call(c, 0x54cee0u);
    }
    c->eip = 0x54d036u; recomp_jump(c, 0x54d03bu); return;
}
__attribute__((noinline)) void fn_0054d03b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054d03b MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054d03f MOV dword ptr FS:[0x0],ECX */
    {   /* 0054d046 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054d049 RET */
}
__attribute__((noinline)) void fn_0054d04a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054d04a MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0054d04e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054d050 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054d057 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054d05a RET */
}
__attribute__((noinline)) void fn_0054d060(X86 *RECOMP_CTX c) {
    {   /* 0054d060 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054d061 MOV ESI,ECX */
    {   /* 0054d063 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x90u);  /* 0054d064 LEA ECX,dword ptr [ESI + 0x90] */
    {   /* 0054d06a CALL 0x54cb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d06fu);
        recomp_call(c, 0x54cb70u);
    }
    c->eip = 0x54d06au; recomp_jump(c, 0x54d06fu); return;
}
__attribute__((noinline)) void fn_0054d06f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x80u);  /* 0054d06f LEA ECX,dword ptr [ESI + 0x80] */
    {   /* 0054d075 CALL 0x54cb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d07au);
        recomp_call(c, 0x54cb20u);
    }
    c->eip = 0x54d075u; recomp_jump(c, 0x54d07au); return;
}
__attribute__((noinline)) void fn_0054d07a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x70u);  /* 0054d07a LEA ECX,dword ptr [ESI + 0x70] */
    {   /* 0054d07d CALL 0x54c830 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d082u);
        recomp_call(c, 0x54c830u);
    }
    c->eip = 0x54d07du; recomp_jump(c, 0x54d082u); return;
}
__attribute__((noinline)) void fn_0054d082(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x60u);  /* 0054d082 LEA ECX,dword ptr [ESI + 0x60] */
    {   /* 0054d085 CALL 0x54c7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d08au);
        recomp_call(c, 0x54c7e0u);
    }
    c->eip = 0x54d085u; recomp_jump(c, 0x54d08au); return;
}
__attribute__((noinline)) void fn_0054d08a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x54u));  /* 0054d08a MOV EAX,dword ptr [ESI + 0x54] */
    {   /* 0054d08d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054d08f CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54d091u; recomp_jump(c, 0x54d09cu); return; }  /* 0054d091 JE 0x54d09c */
    c->eip = 0x54d091u; recomp_jump(c, 0x54d093u); return;
}
__attribute__((noinline)) void fn_0054d093(X86 *RECOMP_CTX c) {
    {   /* 0054d093 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d094 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d099u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54d094u; recomp_jump(c, 0x54d099u); return;
}
__attribute__((noinline)) void fn_0054d099(X86 *RECOMP_CTX c) {
    {   /* 0054d099 ADD ESP,0x4 */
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
    c->eip = 0x54d099u; recomp_jump(c, 0x54d09cu); return;
}
__attribute__((noinline)) void fn_0054d09c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[7]));  /* 0054d09c MOV dword ptr [ESI + 0x54],EDI */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[7]));  /* 0054d09f MOV dword ptr [ESI + 0x58],EDI */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[7]));  /* 0054d0a2 MOV dword ptr [ESI + 0x5c],EDI */
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0054d0a5 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0054d0a8 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54d0aau; recomp_jump(c, 0x54d0b5u); return; }  /* 0054d0aa JE 0x54d0b5 */
    c->eip = 0x54d0aau; recomp_jump(c, 0x54d0acu); return;
}
__attribute__((noinline)) void fn_0054d0ac(X86 *RECOMP_CTX c) {
    {   /* 0054d0ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d0ad CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d0b2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54d0adu; recomp_jump(c, 0x54d0b2u); return;
}
__attribute__((noinline)) void fn_0054d0b2(X86 *RECOMP_CTX c) {
    {   /* 0054d0b2 ADD ESP,0x4 */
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
    c->eip = 0x54d0b2u; recomp_jump(c, 0x54d0b5u); return;
}
__attribute__((noinline)) void fn_0054d0b5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[7]));  /* 0054d0b5 MOV dword ptr [ESI + 0x44],EDI */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[7]));  /* 0054d0b8 MOV dword ptr [ESI + 0x48],EDI */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[7]));  /* 0054d0bb MOV dword ptr [ESI + 0x4c],EDI */
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 0054d0be MOV EAX,dword ptr [ESI + 0x34] */
    {   /* 0054d0c1 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54d0c3u; recomp_jump(c, 0x54d0ceu); return; }  /* 0054d0c3 JE 0x54d0ce */
    c->eip = 0x54d0c3u; recomp_jump(c, 0x54d0c5u); return;
}
__attribute__((noinline)) void fn_0054d0c5(X86 *RECOMP_CTX c) {
    {   /* 0054d0c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d0c6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d0cbu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54d0c6u; recomp_jump(c, 0x54d0cbu); return;
}
__attribute__((noinline)) void fn_0054d0cb(X86 *RECOMP_CTX c) {
    {   /* 0054d0cb ADD ESP,0x4 */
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
    c->eip = 0x54d0cbu; recomp_jump(c, 0x54d0ceu); return;
}
__attribute__((noinline)) void fn_0054d0ce(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[7]));  /* 0054d0ce MOV dword ptr [ESI + 0x34],EDI */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d0d1 MOV dword ptr [ESI + 0x38],EDI */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[7]));  /* 0054d0d4 MOV dword ptr [ESI + 0x3c],EDI */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0054d0d7 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 0054d0da CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54d0dcu; recomp_jump(c, 0x54d0e7u); return; }  /* 0054d0dc JE 0x54d0e7 */
    c->eip = 0x54d0dcu; recomp_jump(c, 0x54d0deu); return;
}
__attribute__((noinline)) void fn_0054d0de(X86 *RECOMP_CTX c) {
    {   /* 0054d0de PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d0df CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d0e4u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54d0dfu; recomp_jump(c, 0x54d0e4u); return;
}
__attribute__((noinline)) void fn_0054d0e4(X86 *RECOMP_CTX c) {
    {   /* 0054d0e4 ADD ESP,0x4 */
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
    c->eip = 0x54d0e4u; recomp_jump(c, 0x54d0e7u); return;
}
__attribute__((noinline)) void fn_0054d0e7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[7]));  /* 0054d0e7 MOV dword ptr [ESI + 0x24],EDI */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[7]));  /* 0054d0ea MOV dword ptr [ESI + 0x28],EDI */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[7]));  /* 0054d0ed MOV dword ptr [ESI + 0x2c],EDI */
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0054d0f0 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0054d0f3 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54d0f5u; recomp_jump(c, 0x54d100u); return; }  /* 0054d0f5 JE 0x54d100 */
    c->eip = 0x54d0f5u; recomp_jump(c, 0x54d0f7u); return;
}
__attribute__((noinline)) void fn_0054d0f7(X86 *RECOMP_CTX c) {
    {   /* 0054d0f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d0f8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d0fdu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54d0f8u; recomp_jump(c, 0x54d0fdu); return;
}
__attribute__((noinline)) void fn_0054d0fd(X86 *RECOMP_CTX c) {
    {   /* 0054d0fd ADD ESP,0x4 */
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
    c->eip = 0x54d0fdu; recomp_jump(c, 0x54d100u); return;
}
__attribute__((noinline)) void fn_0054d100(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[7]));  /* 0054d100 MOV dword ptr [ESI + 0x14],EDI */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[7]));  /* 0054d103 MOV dword ptr [ESI + 0x18],EDI */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[7]));  /* 0054d106 MOV dword ptr [ESI + 0x1c],EDI */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0054d109 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0054d10c CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54d10eu; recomp_jump(c, 0x54d119u); return; }  /* 0054d10e JE 0x54d119 */
    c->eip = 0x54d10eu; recomp_jump(c, 0x54d110u); return;
}
__attribute__((noinline)) void fn_0054d110(X86 *RECOMP_CTX c) {
    {   /* 0054d110 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d111 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d116u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54d111u; recomp_jump(c, 0x54d116u); return;
}
__attribute__((noinline)) void fn_0054d116(X86 *RECOMP_CTX c) {
    {   /* 0054d116 ADD ESP,0x4 */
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
    c->eip = 0x54d116u; recomp_jump(c, 0x54d119u); return;
}
__attribute__((noinline)) void fn_0054d119(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0054d119 MOV dword ptr [ESI + 0x4],EDI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0054d11c MOV dword ptr [ESI + 0x8],EDI */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 0054d11f MOV dword ptr [ESI + 0xc],EDI */
    {   /* 0054d122 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054d123 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054d124 RET */
}
__attribute__((noinline)) void fn_0054d130(X86 *RECOMP_CTX c) {
    {   /* 0054d130 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d132 PUSH 0x97fe3b */
        uint32_t v_ = 0x97fe3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054d137 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054d13d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054d13e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054d145 SUB ESP,0x50 */
        uint32_t a_ = c->r[4], b_ = 0x50u;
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
    {   /* 0054d148 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d149 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d14a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d14b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x74u));  /* 0054d14c MOV EDI,dword ptr [ESP + 0x74] */
    c->r[3] = c->r[1];  /* 0054d150 MOV EBX,ECX */
    {   /* 0054d152 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0054d153 MOV dword ptr [ESP + 0x34],EBX */
    {   /* 0054d157 CALL 0x543840 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d15cu);
        recomp_call(c, 0x543840u);
    }
    c->eip = 0x54d157u; recomp_jump(c, 0x54d15cu); return;
}
__attribute__((noinline)) void fn_0054d15c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0054d15c MOV ESI,EAX */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0054d15e MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0054d161 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054d163 ADD ESP,0x4 */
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
    {   /* 0054d166 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x54d168u; recomp_jump(c, 0x54d35au); return; }  /* 0054d168 JE 0x54d35a */
    c->eip = 0x54d168u; recomp_jump(c, 0x54d16eu); return;
}
__attribute__((noinline)) void fn_0054d16e(X86 *RECOMP_CTX c) {
    {   /* 0054d16e CMP dword ptr [ESP + 0x70],EBP */
        uint32_t ad_ = (c->r[4] + 0x70u);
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
    if (!c->eflags_zf) { c->eip = 0x54d172u; recomp_jump(c, 0x54d185u); return; }  /* 0054d172 JNE 0x54d185 */
    c->eip = 0x54d172u; recomp_jump(c, 0x54d174u); return;
}
__attribute__((noinline)) void fn_0054d174(X86 *RECOMP_CTX c) {
    {   /* 0054d174 CALL 0x547a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d179u);
        recomp_call(c, 0x547a70u);
    }
    c->eip = 0x54d174u; recomp_jump(c, 0x54d179u); return;
}
__attribute__((noinline)) void fn_0054d179(X86 *RECOMP_CTX c) {
    {   /* 0054d179 CMP EAX,EBP */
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
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[0]));  /* 0054d17b MOV dword ptr [ESP + 0x70],EAX */
    if (c->eflags_zf) { c->eip = 0x54d17fu; recomp_jump(c, 0x54d35au); return; }  /* 0054d17f JE 0x54d35a */
    c->eip = 0x54d17fu; recomp_jump(c, 0x54d185u); return;
}
__attribute__((noinline)) void fn_0054d185(X86 *RECOMP_CTX c) {
    {   /* 0054d185 CMP EDI,EBP */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[5]));  /* 0054d187 MOV dword ptr [ESP + 0x48],EBP */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[5]));  /* 0054d18b MOV dword ptr [ESP + 0x4c],EBP */
    wr8((c->r[4] + 0x50u), (uint8_t)(0x0u));  /* 0054d18f MOV byte ptr [ESP + 0x50],0x0 */
    if (c->eflags_zf) { c->eip = 0x54d194u; recomp_jump(c, 0x54d1bbu); return; }  /* 0054d194 JE 0x54d1bb */
    c->eip = 0x54d194u; recomp_jump(c, 0x54d196u); return;
}
__attribute__((noinline)) void fn_0054d196(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x208u));  /* 0054d196 MOV ECX,dword ptr [EDI + 0x208] */
    {   /* 0054d19c CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54d19eu; recomp_jump(c, 0x54d1bbu); return; }  /* 0054d19e JE 0x54d1bb */
    c->eip = 0x54d19eu; recomp_jump(c, 0x54d1a0u); return;
}
__attribute__((noinline)) void fn_0054d1a0(X86 *RECOMP_CTX c) {
    {   /* 0054d1a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d1a2 CALL 0x747fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d1a7u);
        recomp_call(c, 0x747fe0u);
    }
    c->eip = 0x54d1a2u; recomp_jump(c, 0x54d1a7u); return;
}
__attribute__((noinline)) void fn_0054d1a7(X86 *RECOMP_CTX c) {
    {   /* 0054d1a7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54d1a9u; recomp_jump(c, 0x54d1bbu); return; }  /* 0054d1a9 JE 0x54d1bb */
    c->eip = 0x54d1a9u; recomp_jump(c, 0x54d1abu); return;
}
__attribute__((noinline)) void fn_0054d1ab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x208u));  /* 0054d1ab MOV ECX,dword ptr [EDI + 0x208] */
    c->r[0] = (c->r[4] + 0x48u);  /* 0054d1b1 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 0054d1b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d1b6 CALL 0x748090 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d1bbu);
        recomp_call(c, 0x748090u);
    }
    c->eip = 0x54d1b6u; recomp_jump(c, 0x54d1bbu); return;
}
__attribute__((noinline)) void fn_0054d1bb(X86 *RECOMP_CTX c) {
    {   /* 0054d1bb CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x54d1bdu; recomp_jump(c, 0x54d1e3u); return; }  /* 0054d1bd JE 0x54d1e3 */
    c->eip = 0x54d1bdu; recomp_jump(c, 0x54d1bfu); return;
}
__attribute__((noinline)) void fn_0054d1bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0054d1bf MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0054d1c1 MOV ECX,ESI */
    {   /* 0054d1c3 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x54d1c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54d1c3u; recomp_jump(c, 0x54d1c6u); return;
}
__attribute__((noinline)) void fn_0054d1c6(X86 *RECOMP_CTX c) {
    {   /* 0054d1c6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54d1c8u; recomp_jump(c, 0x54d1e3u); return; }  /* 0054d1c8 JE 0x54d1e3 */
    c->eip = 0x54d1c8u; recomp_jump(c, 0x54d1cau); return;
}
__attribute__((noinline)) void fn_0054d1ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0054d1ca MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0054d1cc MOV ECX,ESI */
    {   /* 0054d1ce CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x54d1d1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54d1ceu; recomp_jump(c, 0x54d1d1u); return;
}
__attribute__((noinline)) void fn_0054d1d1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0054d1d1 MOV EDX,dword ptr [ESI] */
    {   /* 0054d1d3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054d1d4 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0054d1d6 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 0054d1da CALL dword ptr [EDX + 0x58] */
        uint32_t t_ = rd32((c->r[2] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x54d1ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54d1dau; recomp_jump(c, 0x54d1ddu); return;
}
__attribute__((noinline)) void fn_0054d1dd(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0054d1dd MOV EBP,EAX */
    {   /* 0054d1df XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54d1e1u; recomp_jump(c, 0x54d204u); return;  /* 0054d1e1 JMP 0x54d204 */
}
__attribute__((noinline)) void fn_0054d1e3(X86 *RECOMP_CTX c) {
    {   /* 0054d1e3 CMP dword ptr [ESP + 0x48],EBP */
        uint32_t ad_ = (c->r[4] + 0x48u);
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
    if (c->eflags_zf) { c->eip = 0x54d1e7u; recomp_jump(c, 0x54d35au); return; }  /* 0054d1e7 JE 0x54d35a */
    c->eip = 0x54d1e7u; recomp_jump(c, 0x54d1edu); return;
}
__attribute__((noinline)) void fn_0054d1ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x208u));  /* 0054d1ed MOV EAX,dword ptr [EDI + 0x208] */
    c->r[5] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 0054d1f3 MOVZX EBP,word ptr [EAX + 0x8] */
    {   /* 0054d1f7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0054d1f9 MOV dword ptr [ESP + 0x14],ESI */
    wr8(0xae03b4u, (uint8_t)(0x1u));  /* 0054d1fd MOV byte ptr [0xae03b4],0x1 */
    c->eip = 0x54d1fdu; recomp_jump(c, 0x54d204u); return;
}
__attribute__((noinline)) void fn_0054d204(X86 *RECOMP_CTX c) {
    {   /* 0054d204 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0054d205 MOV dword ptr [ESP + 0x14],EBP */
    {   /* 0054d209 CALL 0x545f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d20eu);
        recomp_call(c, 0x545f90u);
    }
    c->eip = 0x54d209u; recomp_jump(c, 0x54d20eu); return;
}
__attribute__((noinline)) void fn_0054d20e(X86 *RECOMP_CTX c) {
    {   /* 0054d20e ADD ESP,0x4 */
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
    {   /* 0054d211 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54d213u; recomp_jump(c, 0x54d26bu); return; }  /* 0054d213 JNE 0x54d26b */
    c->eip = 0x54d213u; recomp_jump(c, 0x54d215u); return;
}
__attribute__((noinline)) void fn_0054d215(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0054d215 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0054d218 CMP dword ptr [ECX + 0x8],ESI */
        uint32_t ad_ = (c->r[1] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x54d21bu; recomp_jump(c, 0x54d25fu); return; }  /* 0054d21b JNE 0x54d25f */
    c->eip = 0x54d21bu; recomp_jump(c, 0x54d21du); return;
}
__attribute__((noinline)) void fn_0054d21d(X86 *RECOMP_CTX c) {
    {   /* 0054d21d CALL 0x404f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d222u);
        recomp_call(c, 0x404f40u);
    }
    c->eip = 0x54d21du; recomp_jump(c, 0x54d222u); return;
}
__attribute__((noinline)) void fn_0054d222(X86 *RECOMP_CTX c) {
    {   /* 0054d222 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54d224u; recomp_jump(c, 0x54d35au); return; }  /* 0054d224 JE 0x54d35a */
    c->eip = 0x54d224u; recomp_jump(c, 0x54d22au); return;
}
__attribute__((noinline)) void fn_0054d22a(X86 *RECOMP_CTX c) {
    {   /* 0054d22a PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054d22c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d231u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54d22cu; recomp_jump(c, 0x54d231u); return;
}
__attribute__((noinline)) void fn_0054d231(X86 *RECOMP_CTX c) {
    {   /* 0054d231 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0054d234 MOV dword ptr [ESP + 0x38],EAX */
    {   /* 0054d238 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[6]));  /* 0054d23a MOV dword ptr [ESP + 0x68],ESI */
    if (c->eflags_zf) { c->eip = 0x54d23eu; recomp_jump(c, 0x54d24fu); return; }  /* 0054d23e JE 0x54d24f */
    c->eip = 0x54d23eu; recomp_jump(c, 0x54d240u); return;
}
__attribute__((noinline)) void fn_0054d240(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0054d240 MOV ECX,dword ptr [EBX + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 0054d243 MOV EDX,dword ptr [ECX] */
    {   /* 0054d245 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054d246 MOV ECX,EAX */
    {   /* 0054d248 CALL 0x54cdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d24du);
        recomp_call(c, 0x54cdf0u);
    }
    c->eip = 0x54d248u; recomp_jump(c, 0x54d24du); return;
}
__attribute__((noinline)) void fn_0054d24d(X86 *RECOMP_CTX c) {
    c->eip = 0x54d24du; recomp_jump(c, 0x54d251u); return;  /* 0054d24d JMP 0x54d251 */
}
__attribute__((noinline)) void fn_0054d24f(X86 *RECOMP_CTX c) {
    {   /* 0054d24f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54d24fu; recomp_jump(c, 0x54d251u); return;
}
__attribute__((noinline)) void fn_0054d251(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x8u));  /* 0054d251 MOV EDX,dword ptr [EBX + 0x8] */
    wr32((c->r[4] + 0x68u), (uint32_t)(0xffffffffu));  /* 0054d254 MOV dword ptr [ESP + 0x68],0xffffffff */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0054d25c MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x54d25cu; recomp_jump(c, 0x54d25fu); return;
}
__attribute__((noinline)) void fn_0054d25f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0054d25f MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0054d262 CMP dword ptr [EAX + 0x8],ESI */
        uint32_t ad_ = (c->r[0] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x54d265u; recomp_jump(c, 0x54d35au); return; }  /* 0054d265 JE 0x54d35a */
    c->eip = 0x54d265u; recomp_jump(c, 0x54d26bu); return;
}
__attribute__((noinline)) void fn_0054d26b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x8u));  /* 0054d26b MOV EDX,dword ptr [EBX + 0x8] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0054d26e MOV EAX,dword ptr [EDX + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x70u));  /* 0054d271 MOV ECX,dword ptr [ESP + 0x70] */
    {   /* 0054d275 ADD EAX,0x8 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 0054d278 MOV dword ptr [ESP + 0x2c],ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0054d27c MOV dword ptr [ESP + 0x20],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0054d280 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x54d280u; recomp_jump(c, 0x54d284u); return;
}
__attribute__((noinline)) void fn_0054d284(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0054d284 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[7] = rd32(c->r[0]);  /* 0054d288 MOV EDI,dword ptr [EAX] */
    {   /* 0054d28a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54d28cu; recomp_jump(c, 0x54d292u); return; }  /* 0054d28c JNE 0x54d292 */
    c->eip = 0x54d28cu; recomp_jump(c, 0x54d28eu); return;
}
__attribute__((noinline)) void fn_0054d28e(X86 *RECOMP_CTX c) {
    {   /* 0054d28e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54d290u; recomp_jump(c, 0x54d2b6u); return;  /* 0054d290 JMP 0x54d2b6 */
}
__attribute__((noinline)) void fn_0054d292(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0054d292 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0054d295 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = 0x66666667u;  /* 0054d297 MOV EAX,0x66666667 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0054d29c IMUL ECX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0054d29e MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32(c->r[0]);  /* 0054d2a2 MOV ECX,dword ptr [EAX] */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0054d2a4 SAR EDX,0x3 */
    c->r[6] = c->r[2];  /* 0054d2a7 MOV ESI,EDX */
    c->r[6] = shr32_f(c, c->r[6], 0x1fu);  /* 0054d2a9 SHR ESI,0x1f */
    {   /* 0054d2ac ADD ESI,EDX */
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
    {   /* 0054d2ae CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x54d2b0u; recomp_jump(c, 0x54d34du); return; }  /* 0054d2b0 JB 0x54d34d */
    c->eip = 0x54d2b0u; recomp_jump(c, 0x54d2b6u); return;
}
__attribute__((noinline)) void fn_0054d2b6(X86 *RECOMP_CTX c) {
    {   /* 0054d2b6 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054d2b8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54d2bau; recomp_jump(c, 0x54d2e9u); return; }  /* 0054d2ba JBE 0x54d2e9 */
    c->eip = 0x54d2bau; recomp_jump(c, 0x54d2bcu); return;
}
__attribute__((noinline)) void fn_0054d2bc(X86 *RECOMP_CTX c) {
    {   /* 0054d2bc ADD EDI,0x8 */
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
    ;  /* 0054d2bf NOP */
    c->eip = 0x54d2bfu; recomp_jump(c, 0x54d2c0u); return;
}
__attribute__((noinline)) void fn_0054d2c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0054d2c0 MOV EAX,dword ptr [EDI] */
    {   /* 0054d2c2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54d2c4u; recomp_jump(c, 0x54d2d9u); return; }  /* 0054d2c4 JE 0x54d2d9 */
    c->eip = 0x54d2c4u; recomp_jump(c, 0x54d2c6u); return;
}
__attribute__((noinline)) void fn_0054d2c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0054d2c6 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0054d2c9 SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0054d2cb MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0054d2d0 IMUL ECX */
    c->r[0] = c->r[2];  /* 0054d2d2 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0054d2d4 SHR EAX,0x1f */
    {   /* 0054d2d7 ADD EAX,EDX */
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
    c->eip = 0x54d2d7u; recomp_jump(c, 0x54d2d9u); return;
}
__attribute__((noinline)) void fn_0054d2d9(X86 *RECOMP_CTX c) {
    {   /* 0054d2d9 CMP EAX,EBP */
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
    if (c->eflags_cf) { c->eip = 0x54d2dbu; recomp_jump(c, 0x54d371u); return; }  /* 0054d2db JB 0x54d371 */
    c->eip = 0x54d2dbu; recomp_jump(c, 0x54d2e1u); return;
}
__attribute__((noinline)) void fn_0054d2e1(X86 *RECOMP_CTX c) {
    {   /* 0054d2e1 INC EBX */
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
    {   /* 0054d2e2 ADD EDI,0x14 */
        uint32_t a_ = c->r[7], b_ = 0x14u;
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
    {   /* 0054d2e5 CMP EBX,ESI */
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
    if (c->eflags_cf) { c->eip = 0x54d2e7u; recomp_jump(c, 0x54d2c0u); return; }  /* 0054d2e7 JB 0x54d2c0 */
    c->eip = 0x54d2e7u; recomp_jump(c, 0x54d2e9u); return;
}
__attribute__((noinline)) void fn_0054d2e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0054d2e9 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 0054d2ed MOV ESI,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0054d2f1 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0054d2f5 INC EAX */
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
    {   /* 0054d2f6 ADD ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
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
    {   /* 0054d2f9 ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    {   /* 0054d2fc CMP EAX,0x2 */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0054d2ff MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 0054d303 MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0054d307 MOV dword ptr [ESP + 0x1c],EDX */
    if (c->eflags_cf) { c->eip = 0x54d30bu; recomp_jump(c, 0x54d284u); return; }  /* 0054d30b JB 0x54d284 */
    c->eip = 0x54d30bu; recomp_jump(c, 0x54d311u); return;
}
__attribute__((noinline)) void fn_0054d311(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x70u));  /* 0054d311 MOV ECX,dword ptr [ESP + 0x70] */
    c->r[6] = rd32((c->r[4] + 0x7cu));  /* 0054d315 MOV ESI,dword ptr [ESP + 0x7c] */
    {   /* 0054d319 ADD ECX,0xc */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0054d31c MOV dword ptr [ESP + 0x20],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0054d324 MOV dword ptr [ESP + 0x2c],ECX */
    c->eip = 0x54d328u; recomp_jump(c, 0x54d330u); return;  /* 0054d328 JMP 0x54d330 */
}
__attribute__((noinline)) void fn_0054d330(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0054d330 MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0054d334 MOV EAX,dword ptr [EDX + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0054d337 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0054d33b MOV ECX,dword ptr [EAX + 0x8] */
    c->r[0] = (c->r[1] + c->r[2] + 0x4u);  /* 0054d33e LEA EAX,dword ptr [ECX + EDX*0x1 + 0x4] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0054d342 MOV EDX,dword ptr [EAX + 0x4] */
    {   /* 0054d345 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54d347u; recomp_jump(c, 0x54d378u); return; }  /* 0054d347 JNE 0x54d378 */
    c->eip = 0x54d347u; recomp_jump(c, 0x54d349u); return;
}
__attribute__((noinline)) void fn_0054d349(X86 *RECOMP_CTX c) {
    {   /* 0054d349 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54d34bu; recomp_jump(c, 0x54d38eu); return;  /* 0054d34b JMP 0x54d38e */
}
__attribute__((noinline)) void fn_0054d34d(X86 *RECOMP_CTX c) {
    {   /* 0054d34d PUSH 0xa20f48 */
        uint32_t v_ = 0xa20f48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x54d34du; recomp_jump(c, 0x54d352u); return;
}
__attribute__((noinline)) void fn_0054d352(X86 *RECOMP_CTX c) {
    {   /* 0054d352 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54d357u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x54d352u; recomp_jump(c, 0x54d357u); return;
}
__attribute__((noinline)) void fn_0054d357(X86 *RECOMP_CTX c) {
    {   /* 0054d357 ADD ESP,0x4 */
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
    c->eip = 0x54d357u; recomp_jump(c, 0x54d35au); return;
}
__attribute__((noinline)) void fn_0054d35a(X86 *RECOMP_CTX c) {
    {   /* 0054d35a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054d35b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054d35c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054d35d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054d35f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0054d360 MOV ECX,dword ptr [ESP + 0x50] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054d364 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054d36b ADD ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054d36e RET 0x10 */
}
__attribute__((noinline)) void fn_0054d371(X86 *RECOMP_CTX c) {
    {   /* 0054d371 PUSH 0xa20f08 */
        uint32_t v_ = 0xa20f08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x54d376u; recomp_jump(c, 0x54d352u); return;  /* 0054d376 JMP 0x54d352 */
}
__attribute__((noinline)) void fn_0054d378(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0054d378 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0054d37b SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->r[0] = 0x66666667u;  /* 0054d37d MOV EAX,0x66666667 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0054d382 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0054d384 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0054d387 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0054d389 SHR EAX,0x1f */
    {   /* 0054d38c ADD EAX,EDX */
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
    c->eip = 0x54d38cu; recomp_jump(c, 0x54d38eu); return;
}
__attribute__((noinline)) void fn_0054d38e(X86 *RECOMP_CTX c) {
    {   /* 0054d38e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0054d390 MOV dword ptr [ESP + 0x34],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0054d394 MOV dword ptr [ESP + 0x24],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54d39cu; recomp_jump(c, 0x54df1fu); return; }  /* 0054d39c JBE 0x54df1f */
    c->eip = 0x54d39cu; recomp_jump(c, 0x54d3a2u); return;
}
__attribute__((noinline)) void fn_0054d3a2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0054d3a2 MOV dword ptr [ESP + 0x28],0x0 */
    c->r[3] = c->r[3];  /* 0054d3aa LEA EBX,dword ptr [EBX] */
    c->eip = 0x54d3aau; recomp_jump(c, 0x54d3b0u); return;
}
__attribute__((noinline)) void fn_0054d3b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0054d3b0 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[0] + 0xfffffff8u));  /* 0054d3b4 MOV ECX,dword ptr [EAX + -0x8] */
    c->r[1] = imul2_32_f(c, c->r[1], rd32((c->r[4] + 0x24u)));  /* 0054d3b7 IMUL ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32(c->r[0]);  /* 0054d3bc MOV EDX,dword ptr [EAX] */
    c->r[0] = (c->r[2] + c->r[1] * 4u);  /* 0054d3be LEA EAX,dword ptr [EDX + ECX*0x4] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0054d3c1 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0054d3c5 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0054d3c8 MOV ECX,dword ptr [EDX + 0x8] */
    fpush(c, (double)rdf32(c->r[0]));  /* 0054d3cb FLD float ptr [EAX] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0054d3cd MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[1] + c->r[2] + 0x8u));  /* 0054d3d1 MOV ECX,dword ptr [ECX + EDX*0x1 + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0054d3d5 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0054d3d9 ADD EDX,ECX */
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
    {   /* 0054d3db FMUL float ptr [EDX] */
        double v_ = (double)rdf32(c->r[2]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d3dd FMUL float ptr [ESP + 0x78] */
        double v_ = (double)rdf32((c->r[4] + 0x78u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d3e1 FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0054d3e5 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 0054d3eb FLD float ptr [ESP + 0x70] */
    {   /* 0054d3ef FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054d3f1 FNSTSW AX */
    {   /* 0054d3f3 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x54d3f6u; recomp_jump(c, 0x54deffu); return; }  /* 0054d3f6 JNP 0x54deff */
    c->eip = 0x54d3f6u; recomp_jump(c, 0x54d3fcu); return;
}
__attribute__((noinline)) void fn_0054d3fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0054d3fc MOV EAX,dword ptr [EDX + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x74u));  /* 0054d3ff MOV EDX,dword ptr [ESP + 0x74] */
    c->r[2] = rd32((c->r[2] + 0x208u));  /* 0054d403 MOV EDX,dword ptr [EDX + 0x208] */
    c->r[3] = (uint32_t)(rd16((c->r[2] + 0x8u)));  /* 0054d409 MOVZX EBX,word ptr [EDX + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0054d40d MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0054d411 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054d413 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0054d415 MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x54d419u; recomp_jump(c, 0x54d955u); return; }  /* 0054d419 JE 0x54d955 */
    c->eip = 0x54d419u; recomp_jump(c, 0x54d41fu); return;
}
__attribute__((noinline)) void fn_0054d41f(X86 *RECOMP_CTX c) {
    {   /* 0054d41f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54d421u; recomp_jump(c, 0x54d6feu); return; }  /* 0054d421 JE 0x54d6fe */
    c->eip = 0x54d421u; recomp_jump(c, 0x54d427u); return;
}
__attribute__((noinline)) void fn_0054d427(X86 *RECOMP_CTX c) {
    {   /* 0054d427 CMP EBX,0x4 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x54d42au; recomp_jump(c, 0x54d60cu); return; }  /* 0054d42a JL 0x54d60c */
    c->eip = 0x54d42au; recomp_jump(c, 0x54d430u); return;
}
__attribute__((noinline)) void fn_0054d430(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[1];  /* 0054d430 MOV EDI,ECX */
    {   /* 0054d432 ADD EDI,0x18 */
        uint32_t a_ = c->r[7], b_ = 0x18u;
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0x2u));  /* 0054d435 MOV dword ptr [ESP + 0x18],0x2 */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054d43d MOV dword ptr [ESP + 0x7c],EDI */
    c->eip = 0x54d43du; recomp_jump(c, 0x54d441u); return;
}
__attribute__((noinline)) void fn_0054d441(X86 *RECOMP_CTX c) {
L_0054d441: ;
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d441 MOVSX EDI,word ptr [EAX] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d444 MOV dword ptr [ESP + 0x38],EDI */
    {   /* 0054d448 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d44b FILD dword ptr [ESP + 0x38] */
    {   /* 0054d44f FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d453 FADD float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d455 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054d457 MOVSX EDI,word ptr [EAX + -0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d45b MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d45f FILD dword ptr [ESP + 0x38] */
    {   /* 0054d463 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d467 FADD float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d46a FSTP float ptr [ECX + 0x4] */
        wrf32((c->r[1] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054d46d MOVSX EDI,word ptr [EAX + -0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d471 MOV dword ptr [ESP + 0x38],EDI */
    c->r[7] = rd32((c->r[4] + 0x7cu));  /* 0054d475 MOV EDI,dword ptr [ESP + 0x7c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d479 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d47d ADD EDI,-0x18 */
        uint32_t a_ = c->r[7], b_ = 0xffffffe8u;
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
    {   /* 0054d480 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d484 FADD float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d487 FSTP float ptr [ECX + 0x8] */
        wrf32((c->r[1] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x4cu));  /* 0054d48a MOV EBX,dword ptr [ESP + 0x4c] */
    c->r[5] = rd32((c->r[4] + 0x48u));  /* 0054d48e MOV EBP,dword ptr [ESP + 0x48] */
    c->r[3] = imul2_32_f(c, c->r[3], c->r[2]);  /* 0054d492 IMUL EBX,EDX */
    {   /* 0054d495 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    c->r[5] = rd32(c->r[7]);  /* 0054d497 MOV EBP,dword ptr [EDI] */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054d499 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0054d49b MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d49e MOV dword ptr [EBX + 0x4],EBP */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054d4a1 MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 0054d4a4 MOV dword ptr [EBX + 0x8],EDI */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d4a7 MOVSX EDI,word ptr [EAX] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d4aa MOV dword ptr [ESP + 0x38],EDI */
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0054d4ae MOV EBX,dword ptr [ESP + 0x18] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d4b2 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d4b6 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d4ba FADD float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d4bc FSTP float ptr [ECX + 0xc] */
        wrf32((c->r[1] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054d4bf MOVSX EDI,word ptr [EAX + 0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d4c3 MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d4c7 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d4cb FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d4cf FADD float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d4d2 FSTP float ptr [ECX + 0x10] */
        wrf32((c->r[1] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054d4d5 MOVSX EDI,word ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d4d9 MOV dword ptr [ESP + 0x38],EDI */
    c->r[7] = rd32((c->r[4] + 0x7cu));  /* 0054d4dd MOV EDI,dword ptr [ESP + 0x7c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d4e1 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d4e5 ADD EDI,-0xc */
        uint32_t a_ = c->r[7], b_ = 0xfffffff4u;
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
    {   /* 0054d4e8 DEC EBX */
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
    {   /* 0054d4e9 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d4ed FADD float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d4f0 FSTP float ptr [ECX + 0x14] */
        wrf32((c->r[1] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = imul2_32_f(c, c->r[3], rd32((c->r[4] + 0x4cu)));  /* 0054d4f3 IMUL EBX,dword ptr [ESP + 0x4c] */
    {   /* 0054d4f8 ADD EBX,dword ptr [ESP + 0x48] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x48u));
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
    c->r[5] = rd32(c->r[7]);  /* 0054d4fc MOV EBP,dword ptr [EDI] */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054d4fe MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0054d500 MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d503 MOV dword ptr [EBX + 0x4],EBP */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054d506 MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 0054d509 MOV dword ptr [EBX + 0x8],EDI */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x6u)));  /* 0054d50c MOVSX EDI,word ptr [EAX + 0x6] */
    {   /* 0054d510 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d513 MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d517 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d51b FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d51f FADD float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d521 FSTP float ptr [ECX + 0x18] */
        wrf32((c->r[1] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054d524 MOVSX EDI,word ptr [EAX + 0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d528 MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d52c FILD dword ptr [ESP + 0x38] */
    {   /* 0054d530 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d534 FADD float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d537 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054d53a ADD EDX,0x4 */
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
    {   /* 0054d53d ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054d540 FSTP float ptr [ECX + 0x1c] */
        wrf32((c->r[1] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffff8u)));  /* 0054d543 MOVSX EDI,word ptr [EAX + -0x8] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d547 MOV dword ptr [ESP + 0x38],EDI */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0054d54b MOV EDI,dword ptr [ESP + 0x18] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d54f FILD dword ptr [ESP + 0x38] */
    {   /* 0054d553 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0054d556 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d55a FADD float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d55d FSTP float ptr [ECX + -0x10] */
        wrf32((c->r[1] + 0xfffffff0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = imul2_32_f(c, c->r[7], rd32((c->r[4] + 0x4cu)));  /* 0054d560 IMUL EDI,dword ptr [ESP + 0x4c] */
    {   /* 0054d565 ADD EDI,dword ptr [ESP + 0x48] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x48u));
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
    c->r[3] = rd32((c->r[4] + 0x7cu));  /* 0054d569 MOV EBX,dword ptr [ESP + 0x7c] */
    c->r[5] = rd32(c->r[3]);  /* 0054d56d MOV EBP,dword ptr [EBX] */
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 0054d56f MOV dword ptr [EDI],EBP */
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0054d571 MOV EBP,dword ptr [EBX + 0x4] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d574 MOV dword ptr [EDI + 0x4],EBP */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054d577 MOV EBX,dword ptr [EBX + 0x8] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 0054d57a MOV dword ptr [EDI + 0x8],EBX */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffau)));  /* 0054d57d MOVSX EDI,word ptr [EAX + -0x6] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d581 MOV dword ptr [ESP + 0x38],EDI */
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0054d585 MOV EBX,dword ptr [ESP + 0x18] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d589 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d58d FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d591 FADD float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d593 FSTP float ptr [ECX + -0xc] */
        wrf32((c->r[1] + 0xfffffff4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054d596 MOVSX EDI,word ptr [EAX + -0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d59a MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d59e FILD dword ptr [ESP + 0x38] */
    {   /* 0054d5a2 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d5a6 FADD float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d5a9 FSTP float ptr [ECX + -0x8] */
        wrf32((c->r[1] + 0xfffffff8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054d5ac MOVSX EDI,word ptr [EAX + -0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d5b0 MOV dword ptr [ESP + 0x38],EDI */
    c->r[7] = rd32((c->r[4] + 0x7cu));  /* 0054d5b4 MOV EDI,dword ptr [ESP + 0x7c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d5b8 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d5bc ADD EDI,0xc */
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
    {   /* 0054d5bf INC EBX */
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
    {   /* 0054d5c0 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d5c4 FADD float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d5c7 FSTP float ptr [ECX + -0x4] */
        wrf32((c->r[1] + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = imul2_32_f(c, c->r[3], rd32((c->r[4] + 0x4cu)));  /* 0054d5ca IMUL EBX,dword ptr [ESP + 0x4c] */
    {   /* 0054d5cf ADD EBX,dword ptr [ESP + 0x48] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x48u));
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
    c->r[5] = rd32(c->r[7]);  /* 0054d5d3 MOV EBP,dword ptr [EDI] */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054d5d5 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0054d5d7 MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d5da MOV dword ptr [EBX + 0x4],EBP */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054d5dd MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 0054d5e0 MOV dword ptr [EBX + 0x8],EDI */
    c->r[3] = rd32((c->r[4] + 0x7cu));  /* 0054d5e3 MOV EBX,dword ptr [ESP + 0x7c] */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0054d5e7 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0054d5eb ADD EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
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
    {   /* 0054d5ee ADD EDI,0x4 */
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
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d5f1 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0054d5f5 MOV EBX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0054d5f9 MOV dword ptr [ESP + 0x18],EDI */
    c->r[7] = (c->r[3] + 0xfffffffdu);  /* 0054d5fd LEA EDI,dword ptr [EBX + -0x3] */
    {   /* 0054d600 CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x0054d441u); }  /* 0054d602 JB 0x54d441 */
    c->eip = 0x54d602u; recomp_jump(c, 0x54d608u); return;
}
__attribute__((noinline)) void fn_0054d608(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0054d608 MOV EBP,dword ptr [ESP + 0x10] */
    c->eip = 0x54d608u; recomp_jump(c, 0x54d60cu); return;
}
__attribute__((noinline)) void fn_0054d60c(X86 *RECOMP_CTX c) {
    {   /* 0054d60c CMP EDX,EBX */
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
    if (!c->eflags_cf) { c->eip = 0x54d60eu; recomp_jump(c, 0x54d6a1u); return; }  /* 0054d60e JAE 0x54d6a1 */
    c->eip = 0x54d60eu; recomp_jump(c, 0x54d614u); return;
}
__attribute__((noinline)) void fn_0054d614(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0054d614 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[7] = (c->r[2] + c->r[2] * 2u);  /* 0054d618 LEA EDI,dword ptr [EDX + EDX*0x2] */
    c->r[7] = (c->r[3] + c->r[7] * 4u);  /* 0054d61b LEA EDI,dword ptr [EBX + EDI*0x4] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054d61e MOV dword ptr [ESP + 0x7c],EDI */
    c->eip = 0x54d61eu; recomp_jump(c, 0x54d622u); return;
}
__attribute__((noinline)) void fn_0054d622(X86 *RECOMP_CTX c) {
L_0054d622: ;
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d622 MOVSX EDI,word ptr [EAX] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d625 MOV dword ptr [ESP + 0x38],EDI */
    c->r[3] = rd32((c->r[4] + 0x7cu));  /* 0054d629 MOV EBX,dword ptr [ESP + 0x7c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d62d FILD dword ptr [ESP + 0x38] */
    {   /* 0054d631 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054d634 ADD ECX,0xc */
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
    {   /* 0054d637 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d63b FADD float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d63d FSTP float ptr [ECX + -0xc] */
        wrf32((c->r[1] + 0xfffffff4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054d640 MOVSX EDI,word ptr [EAX + -0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d644 MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d648 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d64c FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d650 FADD float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d653 FSTP float ptr [ECX + -0x8] */
        wrf32((c->r[1] + 0xfffffff8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054d656 MOVSX EDI,word ptr [EAX + -0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d65a MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d65e FILD dword ptr [ESP + 0x38] */
    {   /* 0054d662 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d666 FADD float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d669 FSTP float ptr [ECX + -0x4] */
        wrf32((c->r[1] + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x4cu));  /* 0054d66c MOV EDI,dword ptr [ESP + 0x4c] */
    c->r[5] = rd32((c->r[4] + 0x48u));  /* 0054d670 MOV EBP,dword ptr [ESP + 0x48] */
    c->r[7] = imul2_32_f(c, c->r[7], c->r[2]);  /* 0054d674 IMUL EDI,EDX */
    {   /* 0054d677 ADD EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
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
    c->r[5] = rd32(c->r[3]);  /* 0054d679 MOV EBP,dword ptr [EBX] */
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 0054d67b MOV dword ptr [EDI],EBP */
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0054d67d MOV EBP,dword ptr [EBX + 0x4] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d680 MOV dword ptr [EDI + 0x4],EBP */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054d683 MOV EBX,dword ptr [EBX + 0x8] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 0054d686 MOV dword ptr [EDI + 0x8],EBX */
    c->r[3] = rd32((c->r[4] + 0x7cu));  /* 0054d689 MOV EBX,dword ptr [ESP + 0x7c] */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0054d68d MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0054d691 INC EDX */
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
    {   /* 0054d692 ADD EBX,0xc */
        uint32_t a_ = c->r[3], b_ = 0xcu;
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
    {   /* 0054d695 CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d697 MOV dword ptr [ESP + 0x7c],EBX */
    if (c->eflags_cf) { recomp_jump(c, 0x0054d622u); }  /* 0054d69b JB 0x54d622 */
    c->eip = 0x54d69bu; recomp_jump(c, 0x54d69du); return;
}
__attribute__((noinline)) void fn_0054d69d(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0054d69d MOV EBP,dword ptr [ESP + 0x10] */
    c->eip = 0x54d69du; recomp_jump(c, 0x54d6a1u); return;
}
__attribute__((noinline)) void fn_0054d6a1(X86 *RECOMP_CTX c) {
    {   /* 0054d6a1 CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x54d6a3u; recomp_jump(c, 0x54deffu); return; }  /* 0054d6a3 JAE 0x54deff */
    c->eip = 0x54d6a3u; recomp_jump(c, 0x54d6a9u); return;
}
__attribute__((noinline)) void fn_0054d6a9(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[5];  /* 0054d6a9 MOV EDI,EBP */
    {   /* 0054d6ab SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[1] = c->r[1];  /* 0054d6ad LEA ECX,dword ptr [ECX] */
    c->eip = 0x54d6adu; recomp_jump(c, 0x54d6b0u); return;
}
__attribute__((noinline)) void fn_0054d6b0(X86 *RECOMP_CTX c) {
L_0054d6b0: ;
    c->r[2] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d6b0 MOVSX EDX,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 0054d6b3 MOV dword ptr [ESP + 0x7c],EDX */
    {   /* 0054d6b7 ADD ECX,0xc */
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
    {   /* 0054d6ba ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054d6bd DEC EDI */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d6be FILD dword ptr [ESP + 0x7c] */
    {   /* 0054d6c2 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d6c6 FADD float ptr [ESI] */
        double v_ = (double)rdf32(c->r[6]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d6c8 FSTP float ptr [ECX + -0xc] */
        wrf32((c->r[1] + 0xfffffff4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054d6cb MOVSX EDX,word ptr [EAX + -0x4] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 0054d6cf MOV dword ptr [ESP + 0x7c],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d6d3 FILD dword ptr [ESP + 0x7c] */
    {   /* 0054d6d7 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d6db FADD float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d6de FSTP float ptr [ECX + -0x8] */
        wrf32((c->r[1] + 0xfffffff8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054d6e1 MOVSX EDX,word ptr [EAX + -0x2] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 0054d6e5 MOV dword ptr [ESP + 0x7c],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d6e9 FILD dword ptr [ESP + 0x7c] */
    {   /* 0054d6ed FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d6f1 FADD float ptr [ESI + 0x8] */
        double v_ = (double)rdf32((c->r[6] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d6f4 FSTP float ptr [ECX + -0x4] */
        wrf32((c->r[1] + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0054d6b0u); }  /* 0054d6f7 JNE 0x54d6b0 */
    c->eip = 0x54d6f7u; recomp_jump(c, 0x54d6f9u); return;
}
__attribute__((noinline)) void fn_0054d6f9(X86 *RECOMP_CTX c) {
    c->eip = 0x54d6f9u; recomp_jump(c, 0x54deffu); return;  /* 0054d6f9 JMP 0x54deff */
}
__attribute__((noinline)) void fn_0054d6fe(X86 *RECOMP_CTX c) {
    {   /* 0054d6fe CMP EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x54d701u; recomp_jump(c, 0x54d8c9u); return; }  /* 0054d701 JL 0x54d8c9 */
    c->eip = 0x54d701u; recomp_jump(c, 0x54d707u); return;
}
__attribute__((noinline)) void fn_0054d707(X86 *RECOMP_CTX c) {
    c->r[7] = 0x2u;  /* 0054d707 MOV EDI,0x2 */
    c->r[1] = (c->r[6] + 0x8u);  /* 0054d70c LEA ECX,dword ptr [ESI + 0x8] */
    ;  /* 0054d70f NOP */
    c->eip = 0x54d70fu; recomp_jump(c, 0x54d710u); return;
}
__attribute__((noinline)) void fn_0054d710(X86 *RECOMP_CTX c) {
L_0054d710: ;
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d710 MOVSX EBX,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d713 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054d717 MOVSX EBX,word ptr [EAX + 0x2] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d71b FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d71f MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054d723 MOVSX EBX,word ptr [EAX + 0x4] */
    {   /* 0054d727 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[5] = rd32((c->r[4] + 0x48u));  /* 0054d72b MOV EBP,dword ptr [ESP + 0x48] */
    {   /* 0054d72f ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054d732 FADD float ptr [ECX + -0x8] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d735 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d739 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d73d MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = rd32((c->r[4] + 0x4cu));  /* 0054d741 MOV EBX,dword ptr [ESP + 0x4c] */
    c->r[3] = imul2_32_f(c, c->r[3], c->r[2]);  /* 0054d745 IMUL EBX,EDX */
    {   /* 0054d748 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d74c ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    c->r[5] = rd32((c->r[4] + 0x54u));  /* 0054d74e MOV EBP,dword ptr [ESP + 0x54] */
    {   /* 0054d752 FADD float ptr [ECX + -0x4] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d755 FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d759 FILD dword ptr [ESP + 0x7c] */
    {   /* 0054d75d FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d761 FADD float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054d763 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[4] + 0x58u));  /* 0054d765 MOV EBP,dword ptr [ESP + 0x58] */
    {   /* 0054d769 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d76d MOV dword ptr [EBX + 0x4],EBP */
    c->r[5] = rd32((c->r[4] + 0x5cu));  /* 0054d770 MOV EBP,dword ptr [ESP + 0x5c] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[5]));  /* 0054d774 MOV dword ptr [EBX + 0x8],EBP */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d777 MOVSX EBX,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d77a MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054d77e MOVSX EBX,word ptr [EAX + 0x2] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d782 FILD dword ptr [ESP + 0x7c] */
    c->r[5] = rd32((c->r[4] + 0x48u));  /* 0054d786 MOV EBP,dword ptr [ESP + 0x48] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d78a MOV dword ptr [ESP + 0x7c],EBX */
    {   /* 0054d78e FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054d792 MOVSX EBX,word ptr [EAX + 0x4] */
    {   /* 0054d796 FADD float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d799 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d79d FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d7a1 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (c->r[7] + 0xffffffffu);  /* 0054d7a5 LEA EBX,dword ptr [EDI + -0x1] */
    c->r[3] = imul2_32_f(c, c->r[3], rd32((c->r[4] + 0x4cu)));  /* 0054d7a8 IMUL EBX,dword ptr [ESP + 0x4c] */
    {   /* 0054d7ad FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d7b1 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    {   /* 0054d7b3 FADD float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[5] = rd32((c->r[4] + 0x54u));  /* 0054d7b6 MOV EBP,dword ptr [ESP + 0x54] */
    {   /* 0054d7ba ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054d7bd FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d7c1 FILD dword ptr [ESP + 0x7c] */
    {   /* 0054d7c5 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d7c9 FADD float ptr [ECX + 0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054d7cc MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[4] + 0x58u));  /* 0054d7ce MOV EBP,dword ptr [ESP + 0x58] */
    {   /* 0054d7d2 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d7d6 MOV dword ptr [EBX + 0x4],EBP */
    c->r[5] = rd32((c->r[4] + 0x5cu));  /* 0054d7d9 MOV EBP,dword ptr [ESP + 0x5c] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[5]));  /* 0054d7dd MOV dword ptr [EBX + 0x8],EBP */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d7e0 MOVSX EBX,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d7e3 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054d7e7 MOVSX EBX,word ptr [EAX + 0x2] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d7eb FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d7ef MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054d7f3 MOVSX EBX,word ptr [EAX + 0x4] */
    {   /* 0054d7f7 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d7fb FADD float ptr [ECX + 0x10] */
        double v_ = (double)rdf32((c->r[1] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d7fe FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d802 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d806 MOV dword ptr [ESP + 0x7c],EBX */
    {   /* 0054d80a FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d80e FADD float ptr [ECX + 0x14] */
        double v_ = (double)rdf32((c->r[1] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d811 FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d815 FILD dword ptr [ESP + 0x7c] */
    {   /* 0054d819 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[5] = rd32((c->r[4] + 0x48u));  /* 0054d81d MOV EBP,dword ptr [ESP + 0x48] */
    c->r[3] = c->r[7];  /* 0054d821 MOV EBX,EDI */
    c->r[3] = imul2_32_f(c, c->r[3], rd32((c->r[4] + 0x4cu)));  /* 0054d823 IMUL EBX,dword ptr [ESP + 0x4c] */
    {   /* 0054d828 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    c->r[5] = rd32((c->r[4] + 0x54u));  /* 0054d82a MOV EBP,dword ptr [ESP + 0x54] */
    {   /* 0054d82e ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054d831 FADD float ptr [ECX + 0x18] */
        double v_ = (double)rdf32((c->r[1] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054d834 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[4] + 0x58u));  /* 0054d836 MOV EBP,dword ptr [ESP + 0x58] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d83a MOV dword ptr [EBX + 0x4],EBP */
    {   /* 0054d83d FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x5cu));  /* 0054d841 MOV EBP,dword ptr [ESP + 0x5c] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[5]));  /* 0054d845 MOV dword ptr [EBX + 0x8],EBP */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d848 MOVSX EBX,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d84b MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054d84f MOVSX EBX,word ptr [EAX + 0x2] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d853 FILD dword ptr [ESP + 0x7c] */
    c->r[5] = rd32((c->r[4] + 0x48u));  /* 0054d857 MOV EBP,dword ptr [ESP + 0x48] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d85b MOV dword ptr [ESP + 0x7c],EBX */
    {   /* 0054d85f FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054d863 MOVSX EBX,word ptr [EAX + 0x4] */
    {   /* 0054d867 ADD EDX,0x4 */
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
    {   /* 0054d86a FADD float ptr [ECX + 0x1c] */
        double v_ = (double)rdf32((c->r[1] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d86d ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054d870 ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0054d873 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d877 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054d87b MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (c->r[7] + 0x1u);  /* 0054d87f LEA EBX,dword ptr [EDI + 0x1] */
    c->r[3] = imul2_32_f(c, c->r[3], rd32((c->r[4] + 0x4cu)));  /* 0054d882 IMUL EBX,dword ptr [ESP + 0x4c] */
    {   /* 0054d887 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d88b ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    {   /* 0054d88d FADD float ptr [ECX + -0x10] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff0u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[5] = rd32((c->r[4] + 0x54u));  /* 0054d890 MOV EBP,dword ptr [ESP + 0x54] */
    {   /* 0054d894 ADD EDI,0x4 */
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
    {   /* 0054d897 FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d89b FILD dword ptr [ESP + 0x7c] */
    {   /* 0054d89f FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d8a3 FADD float ptr [ECX + -0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054d8a6 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[4] + 0x58u));  /* 0054d8a8 MOV EBP,dword ptr [ESP + 0x58] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d8ac MOV dword ptr [EBX + 0x4],EBP */
    {   /* 0054d8af FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x5cu));  /* 0054d8b3 MOV EBP,dword ptr [ESP + 0x5c] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[5]));  /* 0054d8b7 MOV dword ptr [EBX + 0x8],EBP */
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0054d8ba MOV EBP,dword ptr [ESP + 0x10] */
    c->r[3] = (c->r[5] + 0xfffffffdu);  /* 0054d8be LEA EBX,dword ptr [EBP + -0x3] */
    {   /* 0054d8c1 CMP EDX,EBX */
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
    if (c->eflags_cf) { recomp_jump(c, 0x0054d710u); }  /* 0054d8c3 JB 0x54d710 */
    c->eip = 0x54d8c3u; recomp_jump(c, 0x54d8c9u); return;
}
__attribute__((noinline)) void fn_0054d8c9(X86 *RECOMP_CTX c) {
    {   /* 0054d8c9 CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x54d8cbu; recomp_jump(c, 0x54deffu); return; }  /* 0054d8cb JAE 0x54deff */
    c->eip = 0x54d8cbu; recomp_jump(c, 0x54d8d1u); return;
}
__attribute__((noinline)) void fn_0054d8d1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[2] + c->r[2] * 2u);  /* 0054d8d1 LEA ECX,dword ptr [EDX + EDX*0x2] */
    c->r[1] = (c->r[6] + c->r[1] * 4u + 0x8u);  /* 0054d8d4 LEA ECX,dword ptr [ESI + ECX*0x4 + 0x8] */
    c->eip = 0x54d8d8u; recomp_jump(c, 0x54d8e0u); return;  /* 0054d8d8 JMP 0x54d8e0 */
}
__attribute__((noinline)) void fn_0054d8e0(X86 *RECOMP_CTX c) {
L_0054d8e0: ;
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d8e0 MOVSX EDI,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054d8e3 MOV dword ptr [ESP + 0x7c],EDI */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054d8e7 MOVSX EDI,word ptr [EAX + 0x2] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d8eb FILD dword ptr [ESP + 0x7c] */
    c->r[3] = rd32((c->r[4] + 0x48u));  /* 0054d8ef MOV EBX,dword ptr [ESP + 0x48] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054d8f3 MOV dword ptr [ESP + 0x7c],EDI */
    {   /* 0054d8f7 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054d8fb MOVSX EDI,word ptr [EAX + 0x4] */
    {   /* 0054d8ff ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054d902 FADD float ptr [ECX + -0x8] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d905 ADD ECX,0xc */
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
    {   /* 0054d908 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d90c FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054d910 MOV dword ptr [ESP + 0x7c],EDI */
    c->r[7] = rd32((c->r[4] + 0x4cu));  /* 0054d914 MOV EDI,dword ptr [ESP + 0x4c] */
    c->r[7] = imul2_32_f(c, c->r[7], c->r[2]);  /* 0054d918 IMUL EDI,EDX */
    {   /* 0054d91b FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d91f ADD EDI,EBX */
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
    {   /* 0054d921 FADD float ptr [ECX + -0x10] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff0u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[3] = rd32((c->r[4] + 0x54u));  /* 0054d924 MOV EBX,dword ptr [ESP + 0x54] */
    {   /* 0054d928 INC EDX */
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
    {   /* 0054d929 CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054d92b FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054d92f FILD dword ptr [ESP + 0x7c] */
    {   /* 0054d933 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d937 FADD float ptr [ECX + -0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0054d93a MOV dword ptr [EDI],EBX */
    c->r[3] = rd32((c->r[4] + 0x58u));  /* 0054d93c MOV EBX,dword ptr [ESP + 0x58] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 0054d940 MOV dword ptr [EDI + 0x4],EBX */
    {   /* 0054d943 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x5cu));  /* 0054d947 MOV EBX,dword ptr [ESP + 0x5c] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 0054d94b MOV dword ptr [EDI + 0x8],EBX */
    if (c->eflags_cf) { recomp_jump(c, 0x0054d8e0u); }  /* 0054d94e JB 0x54d8e0 */
    c->eip = 0x54d94eu; recomp_jump(c, 0x54d950u); return;
}
__attribute__((noinline)) void fn_0054d950(X86 *RECOMP_CTX c) {
    c->eip = 0x54d950u; recomp_jump(c, 0x54deffu); return;  /* 0054d950 JMP 0x54deff */
}
__attribute__((noinline)) void fn_0054d955(X86 *RECOMP_CTX c) {
    {   /* 0054d955 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54d957u; recomp_jump(c, 0x54dc3fu); return; }  /* 0054d957 JE 0x54dc3f */
    c->eip = 0x54d957u; recomp_jump(c, 0x54d95du); return;
}
__attribute__((noinline)) void fn_0054d95d(X86 *RECOMP_CTX c) {
    {   /* 0054d95d CMP EBX,0x4 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x54d960u; recomp_jump(c, 0x54db4eu); return; }  /* 0054d960 JL 0x54db4e */
    c->eip = 0x54d960u; recomp_jump(c, 0x54d966u); return;
}
__attribute__((noinline)) void fn_0054d966(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0054d966 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0054d96a ADD EDI,0x18 */
        uint32_t a_ = c->r[7], b_ = 0x18u;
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0x2u));  /* 0054d96d MOV dword ptr [ESP + 0x18],0x2 */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054d975 MOV dword ptr [ESP + 0x7c],EDI */
    c->r[4] = c->r[4];  /* 0054d979 LEA ESP,dword ptr [ESP] */
    c->eip = 0x54d979u; recomp_jump(c, 0x54d980u); return;
}
__attribute__((noinline)) void fn_0054d980(X86 *RECOMP_CTX c) {
L_0054d980: ;
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d980 MOVSX EDI,word ptr [EAX] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d983 MOV dword ptr [ESP + 0x38],EDI */
    {   /* 0054d987 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d98a FILD dword ptr [ESP + 0x38] */
    {   /* 0054d98e FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d992 FADD float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d994 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054d996 MOVSX EDI,word ptr [EAX + -0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d99a MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d99e FILD dword ptr [ESP + 0x38] */
    {   /* 0054d9a2 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d9a6 FADD float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d9a9 FSTP float ptr [ECX + 0x4] */
        wrf32((c->r[1] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054d9ac MOVSX EDI,word ptr [EAX + -0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d9b0 MOV dword ptr [ESP + 0x38],EDI */
    c->r[7] = rd32((c->r[4] + 0x7cu));  /* 0054d9b4 MOV EDI,dword ptr [ESP + 0x7c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d9b8 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d9bc ADD EDI,-0x18 */
        uint32_t a_ = c->r[7], b_ = 0xffffffe8u;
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
    {   /* 0054d9bf FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d9c3 FADD float ptr [ECX + 0x8] */
        double v_ = (double)rdf32((c->r[1] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d9c6 FSTP float ptr [ECX + 0x8] */
        wrf32((c->r[1] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x4cu));  /* 0054d9c9 MOV EBX,dword ptr [ESP + 0x4c] */
    c->r[5] = rd32((c->r[4] + 0x48u));  /* 0054d9cd MOV EBP,dword ptr [ESP + 0x48] */
    c->r[3] = imul2_32_f(c, c->r[3], c->r[2]);  /* 0054d9d1 IMUL EBX,EDX */
    {   /* 0054d9d4 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    c->r[5] = rd32(c->r[7]);  /* 0054d9d6 MOV EBP,dword ptr [EDI] */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054d9d8 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0054d9da MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054d9dd MOV dword ptr [EBX + 0x4],EBP */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054d9e0 MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 0054d9e3 MOV dword ptr [EBX + 0x8],EDI */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054d9e6 MOVSX EDI,word ptr [EAX] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054d9e9 MOV dword ptr [ESP + 0x38],EDI */
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0054d9ed MOV EBX,dword ptr [ESP + 0x18] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054d9f1 FILD dword ptr [ESP + 0x38] */
    {   /* 0054d9f5 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054d9f9 FADD float ptr [ECX + 0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054d9fc FSTP float ptr [ECX + 0xc] */
        wrf32((c->r[1] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054d9ff MOVSX EDI,word ptr [EAX + 0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054da03 MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054da07 FILD dword ptr [ESP + 0x38] */
    {   /* 0054da0b FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054da0f FADD float ptr [ECX + 0x10] */
        double v_ = (double)rdf32((c->r[1] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054da12 FSTP float ptr [ECX + 0x10] */
        wrf32((c->r[1] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054da15 MOVSX EDI,word ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054da19 MOV dword ptr [ESP + 0x38],EDI */
    c->r[7] = rd32((c->r[4] + 0x7cu));  /* 0054da1d MOV EDI,dword ptr [ESP + 0x7c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054da21 FILD dword ptr [ESP + 0x38] */
    {   /* 0054da25 ADD EDI,-0xc */
        uint32_t a_ = c->r[7], b_ = 0xfffffff4u;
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
    {   /* 0054da28 DEC EBX */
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
    {   /* 0054da29 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054da2d FADD float ptr [ECX + 0x14] */
        double v_ = (double)rdf32((c->r[1] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054da30 FSTP float ptr [ECX + 0x14] */
        wrf32((c->r[1] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = imul2_32_f(c, c->r[3], rd32((c->r[4] + 0x4cu)));  /* 0054da33 IMUL EBX,dword ptr [ESP + 0x4c] */
    {   /* 0054da38 ADD EBX,dword ptr [ESP + 0x48] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x48u));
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
    c->r[5] = rd32(c->r[7]);  /* 0054da3c MOV EBP,dword ptr [EDI] */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054da3e MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0054da40 MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054da43 MOV dword ptr [EBX + 0x4],EBP */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054da46 MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 0054da49 MOV dword ptr [EBX + 0x8],EDI */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x6u)));  /* 0054da4c MOVSX EDI,word ptr [EAX + 0x6] */
    {   /* 0054da50 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054da53 MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054da57 FILD dword ptr [ESP + 0x38] */
    {   /* 0054da5b FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054da5f FADD float ptr [ECX + 0x18] */
        double v_ = (double)rdf32((c->r[1] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054da62 FSTP float ptr [ECX + 0x18] */
        wrf32((c->r[1] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054da65 MOVSX EDI,word ptr [EAX + 0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054da69 MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054da6d FILD dword ptr [ESP + 0x38] */
    {   /* 0054da71 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054da75 FADD float ptr [ECX + 0x1c] */
        double v_ = (double)rdf32((c->r[1] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054da78 FSTP float ptr [ECX + 0x1c] */
        wrf32((c->r[1] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054da7b MOVSX EDI,word ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054da7f MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054da83 FILD dword ptr [ESP + 0x38] */
    {   /* 0054da87 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054da8b FADD float ptr [ECX + 0x20] */
        double v_ = (double)rdf32((c->r[1] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054da8e FSTP float ptr [ECX + 0x20] */
        wrf32((c->r[1] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0054da91 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[7] = imul2_32_f(c, c->r[7], rd32((c->r[4] + 0x4cu)));  /* 0054da95 IMUL EDI,dword ptr [ESP + 0x4c] */
    {   /* 0054da9a ADD EDI,dword ptr [ESP + 0x48] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x48u));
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
    c->r[3] = rd32((c->r[4] + 0x7cu));  /* 0054da9e MOV EBX,dword ptr [ESP + 0x7c] */
    c->r[5] = rd32(c->r[3]);  /* 0054daa2 MOV EBP,dword ptr [EBX] */
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 0054daa4 MOV dword ptr [EDI],EBP */
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0054daa6 MOV EBP,dword ptr [EBX + 0x4] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 0054daa9 MOV dword ptr [EDI + 0x4],EBP */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054daac MOV EBX,dword ptr [EBX + 0x8] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 0054daaf MOV dword ptr [EDI + 0x8],EBX */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x6u)));  /* 0054dab2 MOVSX EDI,word ptr [EAX + 0x6] */
    {   /* 0054dab6 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054dab9 MOV dword ptr [ESP + 0x38],EDI */
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0054dabd MOV EBX,dword ptr [ESP + 0x18] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054dac1 FILD dword ptr [ESP + 0x38] */
    {   /* 0054dac5 ADD EDX,0x4 */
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
    {   /* 0054dac8 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054dacb ADD ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    {   /* 0054dace FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dad2 FADD float ptr [ECX + -0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dad5 FSTP float ptr [ECX + -0xc] */
        wrf32((c->r[1] + 0xfffffff4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054dad8 MOVSX EDI,word ptr [EAX + -0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054dadc MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054dae0 FILD dword ptr [ESP + 0x38] */
    {   /* 0054dae4 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dae8 FADD float ptr [ECX + -0x8] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054daeb FSTP float ptr [ECX + -0x8] */
        wrf32((c->r[1] + 0xfffffff8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054daee MOVSX EDI,word ptr [EAX + -0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054daf2 MOV dword ptr [ESP + 0x38],EDI */
    c->r[7] = rd32((c->r[4] + 0x7cu));  /* 0054daf6 MOV EDI,dword ptr [ESP + 0x7c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054dafa FILD dword ptr [ESP + 0x38] */
    {   /* 0054dafe ADD EDI,0xc */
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
    {   /* 0054db01 INC EBX */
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
    {   /* 0054db02 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054db06 FADD float ptr [ECX + -0x4] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054db09 FSTP float ptr [ECX + -0x4] */
        wrf32((c->r[1] + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = imul2_32_f(c, c->r[3], rd32((c->r[4] + 0x4cu)));  /* 0054db0c IMUL EBX,dword ptr [ESP + 0x4c] */
    {   /* 0054db11 ADD EBX,dword ptr [ESP + 0x48] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x48u));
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
    c->r[5] = rd32(c->r[7]);  /* 0054db15 MOV EBP,dword ptr [EDI] */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0054db17 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0054db19 MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0054db1c MOV dword ptr [EBX + 0x4],EBP */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054db1f MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 0054db22 MOV dword ptr [EBX + 0x8],EDI */
    c->r[3] = rd32((c->r[4] + 0x7cu));  /* 0054db25 MOV EBX,dword ptr [ESP + 0x7c] */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0054db29 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0054db2d ADD EBX,0x30 */
        uint32_t a_ = c->r[3], b_ = 0x30u;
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
    {   /* 0054db30 ADD EDI,0x4 */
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
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054db33 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0054db37 MOV EBX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0054db3b MOV dword ptr [ESP + 0x18],EDI */
    c->r[7] = (c->r[3] + 0xfffffffdu);  /* 0054db3f LEA EDI,dword ptr [EBX + -0x3] */
    {   /* 0054db42 CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x0054d980u); }  /* 0054db44 JB 0x54d980 */
    c->eip = 0x54db44u; recomp_jump(c, 0x54db4au); return;
}
__attribute__((noinline)) void fn_0054db4a(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0054db4a MOV EBP,dword ptr [ESP + 0x10] */
    c->eip = 0x54db4au; recomp_jump(c, 0x54db4eu); return;
}
__attribute__((noinline)) void fn_0054db4e(X86 *RECOMP_CTX c) {
    {   /* 0054db4e CMP EDX,EBX */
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
    if (!c->eflags_cf) { c->eip = 0x54db50u; recomp_jump(c, 0x54dbe4u); return; }  /* 0054db50 JAE 0x54dbe4 */
    c->eip = 0x54db50u; recomp_jump(c, 0x54db56u); return;
}
__attribute__((noinline)) void fn_0054db56(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0054db56 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[7] = (c->r[2] + c->r[2] * 2u);  /* 0054db5a LEA EDI,dword ptr [EDX + EDX*0x2] */
    c->r[7] = (c->r[3] + c->r[7] * 4u);  /* 0054db5d LEA EDI,dword ptr [EBX + EDI*0x4] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054db60 MOV dword ptr [ESP + 0x7c],EDI */
    c->eip = 0x54db60u; recomp_jump(c, 0x54db64u); return;
}
__attribute__((noinline)) void fn_0054db64(X86 *RECOMP_CTX c) {
L_0054db64: ;
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054db64 MOVSX EDI,word ptr [EAX] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054db67 MOV dword ptr [ESP + 0x38],EDI */
    c->r[3] = rd32((c->r[4] + 0x7cu));  /* 0054db6b MOV EBX,dword ptr [ESP + 0x7c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054db6f FILD dword ptr [ESP + 0x38] */
    {   /* 0054db73 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054db76 ADD ECX,0xc */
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
    {   /* 0054db79 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054db7d FADD float ptr [ECX + -0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054db80 FSTP float ptr [ECX + -0xc] */
        wrf32((c->r[1] + 0xfffffff4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054db83 MOVSX EDI,word ptr [EAX + -0x4] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054db87 MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054db8b FILD dword ptr [ESP + 0x38] */
    {   /* 0054db8f FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054db93 FADD float ptr [ECX + -0x8] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054db96 FSTP float ptr [ECX + -0x8] */
        wrf32((c->r[1] + 0xfffffff8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054db99 MOVSX EDI,word ptr [EAX + -0x2] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 0054db9d MOV dword ptr [ESP + 0x38],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0054dba1 FILD dword ptr [ESP + 0x38] */
    {   /* 0054dba5 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dba9 FADD float ptr [ECX + -0x4] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dbac FSTP float ptr [ECX + -0x4] */
        wrf32((c->r[1] + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x4cu));  /* 0054dbaf MOV EDI,dword ptr [ESP + 0x4c] */
    c->r[5] = rd32((c->r[4] + 0x48u));  /* 0054dbb3 MOV EBP,dword ptr [ESP + 0x48] */
    c->r[7] = imul2_32_f(c, c->r[7], c->r[2]);  /* 0054dbb7 IMUL EDI,EDX */
    {   /* 0054dbba ADD EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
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
    c->r[5] = rd32(c->r[3]);  /* 0054dbbc MOV EBP,dword ptr [EBX] */
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 0054dbbe MOV dword ptr [EDI],EBP */
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0054dbc0 MOV EBP,dword ptr [EBX + 0x4] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 0054dbc3 MOV dword ptr [EDI + 0x4],EBP */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054dbc6 MOV EBX,dword ptr [EBX + 0x8] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 0054dbc9 MOV dword ptr [EDI + 0x8],EBX */
    c->r[3] = rd32((c->r[4] + 0x7cu));  /* 0054dbcc MOV EBX,dword ptr [ESP + 0x7c] */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0054dbd0 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0054dbd4 INC EDX */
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
    {   /* 0054dbd5 ADD EBX,0xc */
        uint32_t a_ = c->r[3], b_ = 0xcu;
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
    {   /* 0054dbd8 CMP EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dbda MOV dword ptr [ESP + 0x7c],EBX */
    if (c->eflags_cf) { recomp_jump(c, 0x0054db64u); }  /* 0054dbde JB 0x54db64 */
    c->eip = 0x54dbdeu; recomp_jump(c, 0x54dbe0u); return;
}
__attribute__((noinline)) void fn_0054dbe0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0054dbe0 MOV EBP,dword ptr [ESP + 0x10] */
    c->eip = 0x54dbe0u; recomp_jump(c, 0x54dbe4u); return;
}
__attribute__((noinline)) void fn_0054dbe4(X86 *RECOMP_CTX c) {
    {   /* 0054dbe4 CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x54dbe6u; recomp_jump(c, 0x54deffu); return; }  /* 0054dbe6 JAE 0x54deff */
    c->eip = 0x54dbe6u; recomp_jump(c, 0x54dbecu); return;
}
__attribute__((noinline)) void fn_0054dbec(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[5];  /* 0054dbec MOV EDI,EBP */
    {   /* 0054dbee SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->eip = 0x54dbeeu; recomp_jump(c, 0x54dbf0u); return;
}
__attribute__((noinline)) void fn_0054dbf0(X86 *RECOMP_CTX c) {
L_0054dbf0: ;
    c->r[2] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054dbf0 MOVSX EDX,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 0054dbf3 MOV dword ptr [ESP + 0x7c],EDX */
    {   /* 0054dbf7 ADD ECX,0xc */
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
    {   /* 0054dbfa ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054dbfd DEC EDI */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dbfe FILD dword ptr [ESP + 0x7c] */
    {   /* 0054dc02 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dc06 FADD float ptr [ECX + -0xc] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dc09 FSTP float ptr [ECX + -0xc] */
        wrf32((c->r[1] + 0xfffffff4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054dc0c MOVSX EDX,word ptr [EAX + -0x4] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 0054dc10 MOV dword ptr [ESP + 0x7c],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dc14 FILD dword ptr [ESP + 0x7c] */
    {   /* 0054dc18 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dc1c FADD float ptr [ECX + -0x8] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffff8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dc1f FSTP float ptr [ECX + -0x8] */
        wrf32((c->r[1] + 0xfffffff8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054dc22 MOVSX EDX,word ptr [EAX + -0x2] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[2]));  /* 0054dc26 MOV dword ptr [ESP + 0x7c],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dc2a FILD dword ptr [ESP + 0x7c] */
    {   /* 0054dc2e FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dc32 FADD float ptr [ECX + -0x4] */
        double v_ = (double)rdf32((c->r[1] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dc35 FSTP float ptr [ECX + -0x4] */
        wrf32((c->r[1] + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0054dbf0u); }  /* 0054dc38 JNE 0x54dbf0 */
    c->eip = 0x54dc38u; recomp_jump(c, 0x54dc3au); return;
}
__attribute__((noinline)) void fn_0054dc3a(X86 *RECOMP_CTX c) {
    c->eip = 0x54dc3au; recomp_jump(c, 0x54deffu); return;  /* 0054dc3a JMP 0x54deff */
}
__attribute__((noinline)) void fn_0054dc3f(X86 *RECOMP_CTX c) {
    {   /* 0054dc3f CMP EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x54dc42u; recomp_jump(c, 0x54de6du); return; }  /* 0054dc42 JL 0x54de6d */
    c->eip = 0x54dc42u; recomp_jump(c, 0x54dc48u); return;
}
__attribute__((noinline)) void fn_0054dc48(X86 *RECOMP_CTX c) {
    c->r[7] = 0x2u;  /* 0054dc48 MOV EDI,0x2 */
    c->r[1] = c->r[1];  /* 0054dc4d LEA ECX,dword ptr [ECX] */
    c->eip = 0x54dc4du; recomp_jump(c, 0x54dc50u); return;
}
__attribute__((noinline)) void fn_0054dc50(X86 *RECOMP_CTX c) {
L_0054dc50: ;
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0054dc50 MOV ECX,dword ptr [ESP + 0x4c] */
    c->r[3] = rd32((c->r[4] + 0x48u));  /* 0054dc54 MOV EBX,dword ptr [ESP + 0x48] */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[2]);  /* 0054dc58 IMUL ECX,EDX */
    {   /* 0054dc5b ADD ECX,EBX */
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
    c->r[3] = c->r[1];  /* 0054dc5d MOV EBX,ECX */
    c->r[5] = rd32(c->r[3]);  /* 0054dc5f MOV EBP,dword ptr [EBX] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[5]));  /* 0054dc61 MOV dword ptr [ESP + 0x3c],EBP */
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0054dc65 MOV EBP,dword ptr [EBX + 0x4] */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054dc68 MOV EBX,dword ptr [EBX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0054dc6b MOV dword ptr [ESP + 0x44],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054dc6f MOVSX EBX,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dc72 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054dc76 MOVSX EBX,word ptr [EAX + 0x2] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dc7a FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dc7e MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054dc82 MOVSX EBX,word ptr [EAX + 0x4] */
    {   /* 0054dc86 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 0054dc8a MOV dword ptr [ESP + 0x40],EBP */
    {   /* 0054dc8e FADD float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dc92 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054dc95 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054dc98 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dc9c FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dca0 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = rd32((c->r[4] + 0x3cu));  /* 0054dca4 MOV EBX,dword ptr [ESP + 0x3c] */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 0054dca8 MOV dword ptr [ECX],EBX */
    {   /* 0054dcaa FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dcae FADD float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dcb2 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x40u));  /* 0054dcb6 MOV EBX,dword ptr [ESP + 0x40] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dcba FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 0054dcbe MOV dword ptr [ECX + 0x4],EBX */
    {   /* 0054dcc1 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dcc5 FADD float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dcc9 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x44u));  /* 0054dccd MOV EBX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[3]));  /* 0054dcd1 MOV dword ptr [ECX + 0x8],EBX */
    c->r[3] = rd32((c->r[4] + 0x48u));  /* 0054dcd4 MOV EBX,dword ptr [ESP + 0x48] */
    c->r[1] = (c->r[7] + 0xffffffffu);  /* 0054dcd8 LEA ECX,dword ptr [EDI + -0x1] */
    c->r[1] = imul2_32_f(c, c->r[1], rd32((c->r[4] + 0x4cu)));  /* 0054dcdb IMUL ECX,dword ptr [ESP + 0x4c] */
    {   /* 0054dce0 ADD ECX,EBX */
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
    c->r[3] = c->r[1];  /* 0054dce2 MOV EBX,ECX */
    c->r[5] = rd32(c->r[3]);  /* 0054dce4 MOV EBP,dword ptr [EBX] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[5]));  /* 0054dce6 MOV dword ptr [ESP + 0x3c],EBP */
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0054dcea MOV EBP,dword ptr [EBX + 0x4] */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054dced MOV EBX,dword ptr [EBX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0054dcf0 MOV dword ptr [ESP + 0x44],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffau)));  /* 0054dcf4 MOVSX EBX,word ptr [EAX + -0x6] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dcf8 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054dcfc MOVSX EBX,word ptr [EAX + -0x4] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dd00 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dd04 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054dd08 MOVSX EBX,word ptr [EAX + -0x2] */
    {   /* 0054dd0c FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 0054dd10 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 0054dd14 FADD float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dd18 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dd1c FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dd20 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = rd32((c->r[4] + 0x3cu));  /* 0054dd24 MOV EBX,dword ptr [ESP + 0x3c] */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 0054dd28 MOV dword ptr [ECX],EBX */
    {   /* 0054dd2a FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dd2e FADD float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dd32 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x40u));  /* 0054dd36 MOV EBX,dword ptr [ESP + 0x40] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dd3a FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 0054dd3e MOV dword ptr [ECX + 0x4],EBX */
    {   /* 0054dd41 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dd45 FADD float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dd49 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x44u));  /* 0054dd4d MOV EBX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[3]));  /* 0054dd51 MOV dword ptr [ECX + 0x8],EBX */
    c->r[3] = rd32((c->r[4] + 0x48u));  /* 0054dd54 MOV EBX,dword ptr [ESP + 0x48] */
    c->r[1] = c->r[7];  /* 0054dd58 MOV ECX,EDI */
    c->r[1] = imul2_32_f(c, c->r[1], rd32((c->r[4] + 0x4cu)));  /* 0054dd5a IMUL ECX,dword ptr [ESP + 0x4c] */
    {   /* 0054dd5f ADD ECX,EBX */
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
    c->r[3] = c->r[1];  /* 0054dd61 MOV EBX,ECX */
    c->r[5] = rd32(c->r[3]);  /* 0054dd63 MOV EBP,dword ptr [EBX] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[5]));  /* 0054dd65 MOV dword ptr [ESP + 0x3c],EBP */
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0054dd69 MOV EBP,dword ptr [EBX + 0x4] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 0054dd6c MOV dword ptr [ESP + 0x40],EBP */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054dd70 MOV EBX,dword ptr [EBX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0054dd73 MOV dword ptr [ESP + 0x44],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054dd77 MOVSX EBX,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dd7a MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054dd7e MOVSX EBX,word ptr [EAX + 0x2] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dd82 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dd86 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054dd8a MOVSX EBX,word ptr [EAX + 0x4] */
    {   /* 0054dd8e FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054dd92 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054dd95 FADD float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054dd99 ADD EDX,0x4 */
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
    {   /* 0054dd9c ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054dd9f FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dda3 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054dda7 MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = rd32((c->r[4] + 0x3cu));  /* 0054ddab MOV EBX,dword ptr [ESP + 0x3c] */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 0054ddaf MOV dword ptr [ECX],EBX */
    {   /* 0054ddb1 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054ddb5 FADD float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054ddb9 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x40u));  /* 0054ddbd MOV EBX,dword ptr [ESP + 0x40] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054ddc1 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 0054ddc5 MOV dword ptr [ECX + 0x4],EBX */
    {   /* 0054ddc8 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054ddcc FADD float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054ddd0 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x44u));  /* 0054ddd4 MOV EBX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[3]));  /* 0054ddd8 MOV dword ptr [ECX + 0x8],EBX */
    c->r[3] = rd32((c->r[4] + 0x48u));  /* 0054dddb MOV EBX,dword ptr [ESP + 0x48] */
    c->r[1] = (c->r[7] + 0x1u);  /* 0054dddf LEA ECX,dword ptr [EDI + 0x1] */
    c->r[1] = imul2_32_f(c, c->r[1], rd32((c->r[4] + 0x4cu)));  /* 0054dde2 IMUL ECX,dword ptr [ESP + 0x4c] */
    {   /* 0054dde7 ADD ECX,EBX */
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
    c->r[3] = c->r[1];  /* 0054dde9 MOV EBX,ECX */
    c->r[5] = rd32(c->r[3]);  /* 0054ddeb MOV EBP,dword ptr [EBX] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[5]));  /* 0054dded MOV dword ptr [ESP + 0x3c],EBP */
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0054ddf1 MOV EBP,dword ptr [EBX + 0x4] */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054ddf4 MOV EBX,dword ptr [EBX + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0054ddf7 MOV dword ptr [ESP + 0x44],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffau)));  /* 0054ddfb MOVSX EBX,word ptr [EAX + -0x6] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054ddff MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffcu)));  /* 0054de03 MOVSX EBX,word ptr [EAX + -0x4] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054de07 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054de0b MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0xfffffffeu)));  /* 0054de0f MOVSX EBX,word ptr [EAX + -0x2] */
    {   /* 0054de13 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[5]));  /* 0054de17 MOV dword ptr [ESP + 0x40],EBP */
    {   /* 0054de1b FADD float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0054de1f MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0054de23 ADD EDI,0x4 */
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
    {   /* 0054de26 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054de2a FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[3]));  /* 0054de2e MOV dword ptr [ESP + 0x7c],EBX */
    c->r[3] = rd32((c->r[4] + 0x3cu));  /* 0054de32 MOV EBX,dword ptr [ESP + 0x3c] */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 0054de36 MOV dword ptr [ECX],EBX */
    {   /* 0054de38 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054de3c FADD float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054de40 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x40u));  /* 0054de44 MOV EBX,dword ptr [ESP + 0x40] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054de48 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 0054de4c MOV dword ptr [ECX + 0x4],EBX */
    {   /* 0054de4f FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054de53 FADD float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054de57 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x44u));  /* 0054de5b MOV EBX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[3]));  /* 0054de5f MOV dword ptr [ECX + 0x8],EBX */
    c->r[1] = (c->r[5] + 0xfffffffdu);  /* 0054de62 LEA ECX,dword ptr [EBP + -0x3] */
    {   /* 0054de65 CMP EDX,ECX */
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
    if (c->eflags_cf) { recomp_jump(c, 0x0054dc50u); }  /* 0054de67 JB 0x54dc50 */
    c->eip = 0x54de67u; recomp_jump(c, 0x54de6du); return;
}
__attribute__((noinline)) void fn_0054de6d(X86 *RECOMP_CTX c) {
    {   /* 0054de6d CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x54de6fu; recomp_jump(c, 0x54deffu); return; }  /* 0054de6f JAE 0x54deff */
    c->eip = 0x54de6fu; recomp_jump(c, 0x54de75u); return;
}
__attribute__((noinline)) void fn_0054de75(X86 *RECOMP_CTX c) {
L_0054de75: ;
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0054de75 MOV ECX,dword ptr [ESP + 0x4c] */
    c->r[7] = rd32((c->r[4] + 0x48u));  /* 0054de79 MOV EDI,dword ptr [ESP + 0x48] */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[2]);  /* 0054de7d IMUL ECX,EDX */
    {   /* 0054de80 ADD ECX,EDI */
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
    c->r[7] = c->r[1];  /* 0054de82 MOV EDI,ECX */
    c->r[3] = rd32(c->r[7]);  /* 0054de84 MOV EBX,dword ptr [EDI] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 0054de86 MOV dword ptr [ESP + 0x3c],EBX */
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0054de8a MOV EBX,dword ptr [EDI + 0x4] */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054de8d MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[7]));  /* 0054de90 MOV dword ptr [ESP + 0x44],EDI */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16(c->r[0]));  /* 0054de94 MOVSX EDI,word ptr [EAX] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054de97 MOV dword ptr [ESP + 0x7c],EDI */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x2u)));  /* 0054de9b MOVSX EDI,word ptr [EAX + 0x2] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054de9f FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054dea3 MOV dword ptr [ESP + 0x7c],EDI */
    c->r[7] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[0] + 0x4u)));  /* 0054dea7 MOVSX EDI,word ptr [EAX + 0x4] */
    {   /* 0054deab FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 0054deaf MOV dword ptr [ESP + 0x40],EBX */
    {   /* 0054deb3 FADD float ptr [ESP + 0x3c] */
        double v_ = (double)rdf32((c->r[4] + 0x3cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054deb7 ADD EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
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
    {   /* 0054deba INC EDX */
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
    {   /* 0054debb CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054debd FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dec1 FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[7]));  /* 0054dec5 MOV dword ptr [ESP + 0x7c],EDI */
    c->r[7] = rd32((c->r[4] + 0x3cu));  /* 0054dec9 MOV EDI,dword ptr [ESP + 0x3c] */
    wr32(c->r[1], (uint32_t)(c->r[7]));  /* 0054decd MOV dword ptr [ECX],EDI */
    {   /* 0054decf FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054ded3 FADD float ptr [ESP + 0x40] */
        double v_ = (double)rdf32((c->r[4] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054ded7 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x40u));  /* 0054dedb MOV EDI,dword ptr [ESP + 0x40] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0054dedf FILD dword ptr [ESP + 0x7c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[7]));  /* 0054dee3 MOV dword ptr [ECX + 0x4],EDI */
    {   /* 0054dee6 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054deea FADD float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054deee FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 0054def2 MOV EDI,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[7]));  /* 0054def6 MOV dword ptr [ECX + 0x8],EDI */
    if (c->eflags_cf) { recomp_jump(c, 0x0054de75u); }  /* 0054def9 JB 0x54de75 */
    c->eip = 0x54def9u; recomp_jump(c, 0x54deffu); return;
}
__attribute__((noinline)) void fn_0054deff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0054deff MOV EAX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0054df03 MOV EDX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0054df07 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0054df0b INC EAX */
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
    {   /* 0054df0c ADD EDX,0x14 */
        uint32_t a_ = c->r[2], b_ = 0x14u;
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
    {   /* 0054df0f CMP EAX,ECX */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0054df11 MOV dword ptr [ESP + 0x24],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0054df15 MOV dword ptr [ESP + 0x28],EDX */
    if (c->eflags_cf) { c->eip = 0x54df19u; recomp_jump(c, 0x54d3b0u); return; }  /* 0054df19 JB 0x54d3b0 */
    c->eip = 0x54df19u; recomp_jump(c, 0x54df1fu); return;
}
__attribute__((noinline)) void fn_0054df1f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0054df1f MOV EAX,dword ptr [ESP + 0x20] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 0054df23 MOV EDI,dword ptr [ESP + 0x2c] */
    {   /* 0054df27 ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 0054df2a ADD EDI,0x18 */
        uint32_t a_ = c->r[7], b_ = 0x18u;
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
    {   /* 0054df2d CMP EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0054df30 MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0054df34 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_cf) { c->eip = 0x54df38u; recomp_jump(c, 0x54d330u); return; }  /* 0054df38 JB 0x54d330 */
    c->eip = 0x54df38u; recomp_jump(c, 0x54df3eu); return;
}
__attribute__((noinline)) void fn_0054df3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x74u));  /* 0054df3e MOV ECX,dword ptr [ESP + 0x74] */
    c->r[0] = rd32((c->r[1] + 0x208u));  /* 0054df42 MOV EAX,dword ptr [ECX + 0x208] */
    c->r[2] = rd32((c->r[0] + 0x1cu));  /* 0054df48 MOV EDX,dword ptr [EAX + 0x1c] */
    {   /* 0054df4b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54df4du; recomp_jump(c, 0x54df53u); return; }  /* 0054df4d JE 0x54df53 */
    c->eip = 0x54df4du; recomp_jump(c, 0x54df4fu); return;
}
__attribute__((noinline)) void fn_0054df4f(X86 *RECOMP_CTX c) {
    {   /* 0054df4f OR byte ptr [EAX + 0x2e],0x1 */
        uint32_t ad_ = (c->r[0] + 0x2eu);
        uint32_t r_ = (rd8(ad_) | 0x1u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54df4fu; recomp_jump(c, 0x54df53u); return;
}
__attribute__((noinline)) void fn_0054df53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x208u));  /* 0054df53 MOV ECX,dword ptr [ECX + 0x208] */
    {   /* 0054df59 CALL 0x748050 */
        c->r[4] -= 4; wr32(c->r[4], 0x54df5eu);
        recomp_call(c, 0x748050u);
    }
    c->eip = 0x54df59u; recomp_jump(c, 0x54df5eu); return;
}
__attribute__((noinline)) void fn_0054df5e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 0054df5e MOV ECX,dword ptr [ESP + 0x60] */
    {   /* 0054df62 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054df63 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054df64 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0054df65 MOV AL,0x1 */
    {   /* 0054df67 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054df68 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054df6f ADD ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054df72 RET 0x10 */
}
__attribute__((noinline)) void fn_0054df80(X86 *RECOMP_CTX c) {
    {   /* 0054df80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054df82 PUSH 0x97fe5b */
        uint32_t v_ = 0x97fe5bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054df87 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054df8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054df8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054df95 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054df96 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054df97 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054df99 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0054df9c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54df9eu; recomp_jump(c, 0x54dfc9u); return; }  /* 0054df9e JE 0x54dfc9 */
    c->eip = 0x54df9eu; recomp_jump(c, 0x54dfa0u); return;
}
__attribute__((noinline)) void fn_0054dfa0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0054dfa0 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0054dfa3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54dfa5u; recomp_jump(c, 0x54e00cu); return; }  /* 0054dfa5 JNE 0x54e00c */
    c->eip = 0x54dfa5u; recomp_jump(c, 0x54dfa7u); return;
}
__attribute__((noinline)) void fn_0054dfa7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] + 0x4u))) & 0xffffu);  /* 0054dfa7 MOV CX,word ptr [EAX + 0x4] */
    {   /* 0054dfab CMP CX,0xffff */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54dfb0u; recomp_jump(c, 0x54dfc2u); return; }  /* 0054dfb0 JNE 0x54dfc2 */
    c->eip = 0x54dfb0u; recomp_jump(c, 0x54dfb2u); return;
}
__attribute__((noinline)) void fn_0054dfb2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0054dfb2 MOV EAX,dword ptr [EAX] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0054dfb4 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x54dfb4u; recomp_jump(c, 0x54dfb7u); return;
}
__attribute__((noinline)) void fn_0054dfb7(X86 *RECOMP_CTX c) {
L_0054dfb7: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0054dfb7 MOV CL,byte ptr [EAX] */
    {   /* 0054dfb9 INC EAX */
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
    {   /* 0054dfba TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0054dfb7u); }  /* 0054dfbc JNE 0x54dfb7 */
    c->eip = 0x54dfbcu; recomp_jump(c, 0x54dfbeu); return;
}
__attribute__((noinline)) void fn_0054dfbe(X86 *RECOMP_CTX c) {
    {   /* 0054dfbe SUB EAX,EDX */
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
    c->eip = 0x54dfc0u; recomp_jump(c, 0x54dfc5u); return;  /* 0054dfc0 JMP 0x54dfc5 */
}
__attribute__((noinline)) void fn_0054dfc2(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[1]);  /* 0054dfc2 MOVZX EAX,CX */
    c->eip = 0x54dfc2u; recomp_jump(c, 0x54dfc5u); return;
}
__attribute__((noinline)) void fn_0054dfc5(X86 *RECOMP_CTX c) {
    {   /* 0054dfc5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54dfc7u; recomp_jump(c, 0x54dfdbu); return; }  /* 0054dfc7 JNE 0x54dfdb */
    c->eip = 0x54dfc7u; recomp_jump(c, 0x54dfc9u); return;
}
__attribute__((noinline)) void fn_0054dfc9(X86 *RECOMP_CTX c) {
    {   /* 0054dfc9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054dfcb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054dfcc MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054dfd0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054dfd7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054dfda RET */
}
__attribute__((noinline)) void fn_0054dfdb(X86 *RECOMP_CTX c) {
    {   /* 0054dfdb PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054dfdd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54dfe2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54dfddu; recomp_jump(c, 0x54dfe2u); return;
}
__attribute__((noinline)) void fn_0054dfe2(X86 *RECOMP_CTX c) {
    {   /* 0054dfe2 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0054dfe5 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0054dfe9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0054dfeb MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x54dff3u; recomp_jump(c, 0x54e004u); return; }  /* 0054dff3 JE 0x54e004 */
    c->eip = 0x54dff3u; recomp_jump(c, 0x54dff5u); return;
}
__attribute__((noinline)) void fn_0054dff5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054dff5 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 0054dff8 MOV EDX,dword ptr [ECX] */
    {   /* 0054dffa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054dffb MOV ECX,EAX */
    {   /* 0054dffd CALL 0x54cdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e002u);
        recomp_call(c, 0x54cdf0u);
    }
    c->eip = 0x54dffdu; recomp_jump(c, 0x54e002u); return;
}
__attribute__((noinline)) void fn_0054e002(X86 *RECOMP_CTX c) {
    c->eip = 0x54e002u; recomp_jump(c, 0x54e006u); return;  /* 0054e002 JMP 0x54e006 */
}
__attribute__((noinline)) void fn_0054e004(X86 *RECOMP_CTX c) {
    {   /* 0054e004 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54e004u; recomp_jump(c, 0x54e006u); return;
}
__attribute__((noinline)) void fn_0054e006(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0054e006 MOV EDX,dword ptr [ESI + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0054e009 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x54e009u; recomp_jump(c, 0x54e00cu); return;
}
__attribute__((noinline)) void fn_0054e00c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0054e00c MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0054e010 MOV AL,0x1 */
    {   /* 0054e012 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054e013 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054e01a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e01d RET */
}
__attribute__((noinline)) void fn_0054e020(X86 *RECOMP_CTX c) {
    {   /* 0054e020 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0054e021 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0054e023 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0054e026 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e028u; recomp_jump(c, 0x54e04du); return; }  /* 0054e028 JE 0x54e04d */
    c->eip = 0x54e028u; recomp_jump(c, 0x54e02au); return;
}
__attribute__((noinline)) void fn_0054e02a(X86 *RECOMP_CTX c) {
    {   /* 0054e02a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 0054e02b MOV ESI,dword ptr [EAX + 0x8] */
    {   /* 0054e02e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e030u; recomp_jump(c, 0x54e04cu); return; }  /* 0054e030 JE 0x54e04c */
    c->eip = 0x54e030u; recomp_jump(c, 0x54e032u); return;
}
__attribute__((noinline)) void fn_0054e032(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054e032 MOV ECX,ESI */
    {   /* 0054e034 CALL 0x54ceb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e039u);
        recomp_call(c, 0x54ceb0u);
    }
    c->eip = 0x54e034u; recomp_jump(c, 0x54e039u); return;
}
__attribute__((noinline)) void fn_0054e039(X86 *RECOMP_CTX c) {
    {   /* 0054e039 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e03a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e03fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54e03au; recomp_jump(c, 0x54e03fu); return;
}
__attribute__((noinline)) void fn_0054e03f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0054e03f MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0054e042 ADD ESP,0x4 */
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
    wr32((c->r[0] + 0x8u), (uint32_t)(0x0u));  /* 0054e045 MOV dword ptr [EAX + 0x8],0x0 */
    c->eip = 0x54e045u; recomp_jump(c, 0x54e04cu); return;
}
__attribute__((noinline)) void fn_0054e04c(X86 *RECOMP_CTX c) {
    {   /* 0054e04c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x54e04cu; recomp_jump(c, 0x54e04du); return;
}
__attribute__((noinline)) void fn_0054e04d(X86 *RECOMP_CTX c) {
    {   /* 0054e04d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e04e RET */
}
__attribute__((noinline)) void fn_0054e050(X86 *RECOMP_CTX c) {
    {   /* 0054e050 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0054e051 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0054e053 MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 0054e056 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e058u; recomp_jump(c, 0x54e07du); return; }  /* 0054e058 JE 0x54e07d */
    c->eip = 0x54e058u; recomp_jump(c, 0x54e05au); return;
}
__attribute__((noinline)) void fn_0054e05a(X86 *RECOMP_CTX c) {
    {   /* 0054e05a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 0054e05b MOV ESI,dword ptr [EAX + 0x8] */
    {   /* 0054e05e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e060u; recomp_jump(c, 0x54e07cu); return; }  /* 0054e060 JE 0x54e07c */
    c->eip = 0x54e060u; recomp_jump(c, 0x54e062u); return;
}
__attribute__((noinline)) void fn_0054e062(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054e062 MOV ECX,ESI */
    {   /* 0054e064 CALL 0x54cfa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e069u);
        recomp_call(c, 0x54cfa0u);
    }
    c->eip = 0x54e064u; recomp_jump(c, 0x54e069u); return;
}
__attribute__((noinline)) void fn_0054e069(X86 *RECOMP_CTX c) {
    {   /* 0054e069 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e06a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e06fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54e06au; recomp_jump(c, 0x54e06fu); return;
}
__attribute__((noinline)) void fn_0054e06f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0054e06f MOV EAX,dword ptr [EDI + 0xc] */
    {   /* 0054e072 ADD ESP,0x4 */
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
    wr32((c->r[0] + 0x8u), (uint32_t)(0x0u));  /* 0054e075 MOV dword ptr [EAX + 0x8],0x0 */
    c->eip = 0x54e075u; recomp_jump(c, 0x54e07cu); return;
}
__attribute__((noinline)) void fn_0054e07c(X86 *RECOMP_CTX c) {
    {   /* 0054e07c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x54e07cu; recomp_jump(c, 0x54e07du); return;
}
__attribute__((noinline)) void fn_0054e07d(X86 *RECOMP_CTX c) {
    {   /* 0054e07d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e07e RET */
}
__attribute__((noinline)) void fn_0054e080(X86 *RECOMP_CTX c) {
    {   /* 0054e080 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054e081 MOV ESI,ECX */
    c->r[0] = (c->r[6] + 0x1cu);  /* 0054e083 LEA EAX,dword ptr [ESI + 0x1c] */
    {   /* 0054e086 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e087 CALL 0x54d000 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e08cu);
        recomp_call(c, 0x54d000u);
    }
    c->eip = 0x54e087u; recomp_jump(c, 0x54e08cu); return;
}
__attribute__((noinline)) void fn_0054e08c(X86 *RECOMP_CTX c) {
    {   /* 0054e08c ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0054e08f MOV dword ptr [ESI + 0x18],EAX */
    {   /* 0054e092 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e093 RET */
}
__attribute__((noinline)) void fn_0054e0a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0054e0a0 MOV EAX,dword ptr FS:[0x0] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae0680u)) & 0xffu);  /* 0054e0a6 MOV CL,byte ptr [0xae0680] */
    {   /* 0054e0ac PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e0ae PUSH 0x97fe7e */
        uint32_t v_ = 0x97fe7eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e0b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x1u;  /* 0054e0b4 MOV EAX,0x1 */
    {   /* 0054e0b9 TEST AL,CL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054e0bb MOV dword ptr FS:[0x0],ESP */
    {   /* 0054e0c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e0c3u; recomp_jump(c, 0x54e0f2u); return; }  /* 0054e0c3 JNE 0x54e0f2 */
    c->eip = 0x54e0c3u; recomp_jump(c, 0x54e0c5u); return;
}
__attribute__((noinline)) void fn_0054e0c5(X86 *RECOMP_CTX c) {
    {   /* 0054e0c5 OR dword ptr [0xae0680],EAX */
        uint32_t ad_ = 0xae0680u;
        uint32_t r_ = (rd32(ad_) | c->r[0]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0xae0480u;  /* 0054e0cb MOV ECX,0xae0480 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0054e0d0 MOV dword ptr [ESP + 0xc],0x0 */
    {   /* 0054e0d8 CALL 0x54b7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e0ddu);
        recomp_call(c, 0x54b7a0u);
    }
    c->eip = 0x54e0d8u; recomp_jump(c, 0x54e0ddu); return;
}
__attribute__((noinline)) void fn_0054e0dd(X86 *RECOMP_CTX c) {
    {   /* 0054e0dd PUSH 0x9e7350 */
        uint32_t v_ = 0x9e7350u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e0e2 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x54e0e7u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x54e0e2u; recomp_jump(c, 0x54e0e7u); return;
}
__attribute__((noinline)) void fn_0054e0e7(X86 *RECOMP_CTX c) {
    {   /* 0054e0e7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(0xffffffffu));  /* 0054e0ea MOV dword ptr [ESP + 0xc],0xffffffff */
    c->eip = 0x54e0eau; recomp_jump(c, 0x54e0f2u); return;
}
__attribute__((noinline)) void fn_0054e0f2(X86 *RECOMP_CTX c) {
    {   /* 0054e0f2 CALL 0x4324c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e0f7u);
        recomp_call(c, 0x4324c0u);
    }
    c->eip = 0x54e0f2u; recomp_jump(c, 0x54e0f7u); return;
}
__attribute__((noinline)) void fn_0054e0f7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0054e0f7 MOV ECX,EAX */
    {   /* 0054e0f9 CALL 0x432340 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e0feu);
        recomp_call(c, 0x432340u);
    }
    c->eip = 0x54e0f9u; recomp_jump(c, 0x54e0feu); return;
}
__attribute__((noinline)) void fn_0054e0fe(X86 *RECOMP_CTX c) {
    {   /* 0054e0fe TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e100u; recomp_jump(c, 0x54e11fu); return; }  /* 0054e100 JE 0x54e11f */
    c->eip = 0x54e100u; recomp_jump(c, 0x54e102u); return;
}
__attribute__((noinline)) void fn_0054e102(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054e102 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0054e106 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e107 CALL 0x54d000 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e10cu);
        recomp_call(c, 0x54d000u);
    }
    c->eip = 0x54e107u; recomp_jump(c, 0x54e10cu); return;
}
__attribute__((noinline)) void fn_0054e10c(X86 *RECOMP_CTX c) {
    {   /* 0054e10c ADD ESP,0x4 */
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
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054e10f MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054e113 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054e11a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054e11b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e11e RET */
}
__attribute__((noinline)) void fn_0054e11f(X86 *RECOMP_CTX c) {
    {   /* 0054e11f PUSH 0x9eb3f8 */
        uint32_t v_ = 0x9eb3f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae0600u;  /* 0054e124 MOV ECX,0xae0600 */
    {   /* 0054e129 CALL 0x401010 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e12eu);
        recomp_call(c, 0x401010u);
    }
    c->eip = 0x54e129u; recomp_jump(c, 0x54e12eu); return;
}
__attribute__((noinline)) void fn_0054e12e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0054e12e MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0054e132 PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e137 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e138 PUSH 0xae049c */
        uint32_t v_ = 0xae049cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e13d CALL 0x960ef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e142u);
        recomp_call(c, 0x960ef0u);
    }
    c->eip = 0x54e13du; recomp_jump(c, 0x54e142u); return;
}
__attribute__((noinline)) void fn_0054e142(X86 *RECOMP_CTX c) {
    {   /* 0054e142 ADD ESP,0xc */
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
    {   /* 0054e145 PUSH 0xae0480 */
        uint32_t v_ = 0xae0480u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e14a CALL 0x4324c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e14fu);
        recomp_call(c, 0x4324c0u);
    }
    c->eip = 0x54e14au; recomp_jump(c, 0x54e14fu); return;
}
__attribute__((noinline)) void fn_0054e14f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0054e14f MOV ECX,EAX */
    {   /* 0054e151 CALL 0x432360 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e156u);
        recomp_call(c, 0x432360u);
    }
    c->eip = 0x54e151u; recomp_jump(c, 0x54e156u); return;
}
__attribute__((noinline)) void fn_0054e156(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae0480u;  /* 0054e156 MOV ECX,0xae0480 */
    {   /* 0054e15b CALL 0x432520 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e160u);
        recomp_call(c, 0x432520u);
    }
    c->eip = 0x54e15bu; recomp_jump(c, 0x54e160u); return;
}
__attribute__((noinline)) void fn_0054e160(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xae0498u);  /* 0054e160 MOV ESI,dword ptr [0xae0498] */
    c->r[1] = 0xae0600u;  /* 0054e166 MOV ECX,0xae0600 */
    {   /* 0054e16b CALL 0x401020 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e170u);
        recomp_call(c, 0x401020u);
    }
    c->eip = 0x54e16bu; recomp_jump(c, 0x54e170u); return;
}
__attribute__((noinline)) void fn_0054e170(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054e170 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = c->r[6];  /* 0054e174 MOV EAX,ESI */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054e176 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054e17d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054e17e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e181 RET */
}
__attribute__((noinline)) void fn_0054e190(X86 *RECOMP_CTX c) {
    {   /* 0054e190 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e192 PUSH 0x97fca4 */
        uint32_t v_ = 0x97fca4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054e197 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054e19d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054e19e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054e1a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e1a6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e1a7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e1a8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054e1a9 MOV ESI,ECX */
    {   /* 0054e1ab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0054e1ac MOV dword ptr [ESP + 0x10],ESI */
    c->r[7] = rd32((c->r[6] + 0x10u));  /* 0054e1b0 MOV EDI,dword ptr [ESI + 0x10] */
    c->r[5] = rd32(0x9eb07cu);  /* 0054e1b3 MOV EBP,dword ptr [0x9eb07c] */
    {   /* 0054e1b9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054e1bb CMP EDI,EBX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x4u));  /* 0054e1bd MOV dword ptr [ESP + 0x1c],0x4 */
    if (c->eflags_zf) { c->eip = 0x54e1c5u; recomp_jump(c, 0x54e1e0u); return; }  /* 0054e1c5 JE 0x54e1e0 */
    c->eip = 0x54e1c5u; recomp_jump(c, 0x54e1c7u); return;
}
__attribute__((noinline)) void fn_0054e1c7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0054e1c7 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0054e1ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e1cb CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x54e1cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e1cbu; recomp_jump(c, 0x54e1cdu); return;
}
__attribute__((noinline)) void fn_0054e1cd(X86 *RECOMP_CTX c) {
    {   /* 0054e1cd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e1cfu; recomp_jump(c, 0x54e1ddu); return; }  /* 0054e1cf JNE 0x54e1dd */
    c->eip = 0x54e1cfu; recomp_jump(c, 0x54e1d1u); return;
}
__attribute__((noinline)) void fn_0054e1d1(X86 *RECOMP_CTX c) {
    {   /* 0054e1d1 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e1d3u; recomp_jump(c, 0x54e1ddu); return; }  /* 0054e1d3 JE 0x54e1dd */
    c->eip = 0x54e1d3u; recomp_jump(c, 0x54e1d5u); return;
}
__attribute__((noinline)) void fn_0054e1d5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0054e1d5 MOV EDX,dword ptr [EDI] */
    {   /* 0054e1d7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054e1d9 MOV ECX,EDI */
    {   /* 0054e1db CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e1ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e1dbu; recomp_jump(c, 0x54e1ddu); return;
}
__attribute__((noinline)) void fn_0054e1dd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 0054e1dd MOV dword ptr [ESI + 0x10],EBX */
    c->eip = 0x54e1ddu; recomp_jump(c, 0x54e1e0u); return;
}
__attribute__((noinline)) void fn_0054e1e0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 0054e1e0 MOV EDI,dword ptr [ESI + 0xc] */
    {   /* 0054e1e3 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e1e5u; recomp_jump(c, 0x54e200u); return; }  /* 0054e1e5 JE 0x54e200 */
    c->eip = 0x54e1e5u; recomp_jump(c, 0x54e1e7u); return;
}
__attribute__((noinline)) void fn_0054e1e7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0054e1e7 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0054e1ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e1eb CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x54e1edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e1ebu; recomp_jump(c, 0x54e1edu); return;
}
__attribute__((noinline)) void fn_0054e1ed(X86 *RECOMP_CTX c) {
    {   /* 0054e1ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e1efu; recomp_jump(c, 0x54e1fdu); return; }  /* 0054e1ef JNE 0x54e1fd */
    c->eip = 0x54e1efu; recomp_jump(c, 0x54e1f1u); return;
}
__attribute__((noinline)) void fn_0054e1f1(X86 *RECOMP_CTX c) {
    {   /* 0054e1f1 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e1f3u; recomp_jump(c, 0x54e1fdu); return; }  /* 0054e1f3 JE 0x54e1fd */
    c->eip = 0x54e1f3u; recomp_jump(c, 0x54e1f5u); return;
}
__attribute__((noinline)) void fn_0054e1f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0054e1f5 MOV EDX,dword ptr [EDI] */
    {   /* 0054e1f7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054e1f9 MOV ECX,EDI */
    {   /* 0054e1fb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e1fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e1fbu; recomp_jump(c, 0x54e1fdu); return;
}
__attribute__((noinline)) void fn_0054e1fd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0054e1fd MOV dword ptr [ESI + 0xc],EBX */
    c->eip = 0x54e1fdu; recomp_jump(c, 0x54e200u); return;
}
__attribute__((noinline)) void fn_0054e200(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x1cu));  /* 0054e200 MOV EDI,dword ptr [ESI + 0x1c] */
    {   /* 0054e203 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e205u; recomp_jump(c, 0x54e220u); return; }  /* 0054e205 JE 0x54e220 */
    c->eip = 0x54e205u; recomp_jump(c, 0x54e207u); return;
}
__attribute__((noinline)) void fn_0054e207(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0054e207 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0054e20a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e20b CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x54e20du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e20bu; recomp_jump(c, 0x54e20du); return;
}
__attribute__((noinline)) void fn_0054e20d(X86 *RECOMP_CTX c) {
    {   /* 0054e20d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e20fu; recomp_jump(c, 0x54e21du); return; }  /* 0054e20f JNE 0x54e21d */
    c->eip = 0x54e20fu; recomp_jump(c, 0x54e211u); return;
}
__attribute__((noinline)) void fn_0054e211(X86 *RECOMP_CTX c) {
    {   /* 0054e211 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e213u; recomp_jump(c, 0x54e21du); return; }  /* 0054e213 JE 0x54e21d */
    c->eip = 0x54e213u; recomp_jump(c, 0x54e215u); return;
}
__attribute__((noinline)) void fn_0054e215(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0054e215 MOV EDX,dword ptr [EDI] */
    {   /* 0054e217 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054e219 MOV ECX,EDI */
    {   /* 0054e21b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e21du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e21bu; recomp_jump(c, 0x54e21du); return;
}
__attribute__((noinline)) void fn_0054e21d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 0054e21d MOV dword ptr [ESI + 0x1c],EBX */
    c->eip = 0x54e21du; recomp_jump(c, 0x54e220u); return;
}
__attribute__((noinline)) void fn_0054e220(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x20u));  /* 0054e220 MOV EDI,dword ptr [ESI + 0x20] */
    {   /* 0054e223 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e225u; recomp_jump(c, 0x54e240u); return; }  /* 0054e225 JE 0x54e240 */
    c->eip = 0x54e225u; recomp_jump(c, 0x54e227u); return;
}
__attribute__((noinline)) void fn_0054e227(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0054e227 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0054e22a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e22b CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x54e22du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e22bu; recomp_jump(c, 0x54e22du); return;
}
__attribute__((noinline)) void fn_0054e22d(X86 *RECOMP_CTX c) {
    {   /* 0054e22d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e22fu; recomp_jump(c, 0x54e23du); return; }  /* 0054e22f JNE 0x54e23d */
    c->eip = 0x54e22fu; recomp_jump(c, 0x54e231u); return;
}
__attribute__((noinline)) void fn_0054e231(X86 *RECOMP_CTX c) {
    {   /* 0054e231 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e233u; recomp_jump(c, 0x54e23du); return; }  /* 0054e233 JE 0x54e23d */
    c->eip = 0x54e233u; recomp_jump(c, 0x54e235u); return;
}
__attribute__((noinline)) void fn_0054e235(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0054e235 MOV EDX,dword ptr [EDI] */
    {   /* 0054e237 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054e239 MOV ECX,EDI */
    {   /* 0054e23b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e23du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e23bu; recomp_jump(c, 0x54e23du); return;
}
__attribute__((noinline)) void fn_0054e23d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[3]));  /* 0054e23d MOV dword ptr [ESI + 0x20],EBX */
    c->eip = 0x54e23du; recomp_jump(c, 0x54e240u); return;
}
__attribute__((noinline)) void fn_0054e240(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0054e240 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0054e243 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e245u; recomp_jump(c, 0x54e250u); return; }  /* 0054e245 JE 0x54e250 */
    c->eip = 0x54e245u; recomp_jump(c, 0x54e247u); return;
}
__attribute__((noinline)) void fn_0054e247(X86 *RECOMP_CTX c) {
    {   /* 0054e247 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e248 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e24du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54e248u; recomp_jump(c, 0x54e24du); return;
}
__attribute__((noinline)) void fn_0054e24d(X86 *RECOMP_CTX c) {
    {   /* 0054e24d ADD ESP,0x4 */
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
    c->eip = 0x54e24du; recomp_jump(c, 0x54e250u); return;
}
__attribute__((noinline)) void fn_0054e250(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0054e250 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 0054e253 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e255u; recomp_jump(c, 0x54e287u); return; }  /* 0054e255 JE 0x54e287 */
    c->eip = 0x54e255u; recomp_jump(c, 0x54e257u); return;
}
__attribute__((noinline)) void fn_0054e257(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[7] + 0x4u);  /* 0054e257 LEA EBP,dword ptr [EDI + 0x4] */
    c->r[1] = c->r[5];  /* 0054e25a MOV ECX,EBP */
    {   /* 0054e25c CALL 0x54cbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e261u);
        recomp_call(c, 0x54cbc0u);
    }
    c->eip = 0x54e25cu; recomp_jump(c, 0x54e261u); return;
}
__attribute__((noinline)) void fn_0054e261(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x14u);  /* 0054e261 LEA ECX,dword ptr [EDI + 0x14] */
    {   /* 0054e264 CALL 0x54cbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e269u);
        recomp_call(c, 0x54cbc0u);
    }
    c->eip = 0x54e264u; recomp_jump(c, 0x54e269u); return;
}
__attribute__((noinline)) void fn_0054e269(X86 *RECOMP_CTX c) {
    {   /* 0054e269 PUSH 0x54cd30 */
        uint32_t v_ = 0x54cd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e26e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e270 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e272 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e273 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x54e278u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x54e273u; recomp_jump(c, 0x54e278u); return;
}
__attribute__((noinline)) void fn_0054e278(X86 *RECOMP_CTX c) {
    {   /* 0054e278 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e279 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e27eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54e279u; recomp_jump(c, 0x54e27eu); return;
}
__attribute__((noinline)) void fn_0054e27e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(0x9eb07cu);  /* 0054e27e MOV EBP,dword ptr [0x9eb07c] */
    {   /* 0054e284 ADD ESP,0x4 */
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
    c->eip = 0x54e284u; recomp_jump(c, 0x54e287u); return;
}
__attribute__((noinline)) void fn_0054e287(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x20u));  /* 0054e287 MOV EDI,dword ptr [ESI + 0x20] */
    {   /* 0054e28a CMP EDI,EBX */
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
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x3u));  /* 0054e28c MOV byte ptr [ESP + 0x1c],0x3 */
    if (c->eflags_zf) { c->eip = 0x54e291u; recomp_jump(c, 0x54e2a9u); return; }  /* 0054e291 JE 0x54e2a9 */
    c->eip = 0x54e291u; recomp_jump(c, 0x54e293u); return;
}
__attribute__((noinline)) void fn_0054e293(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0054e293 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0054e296 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e297 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x54e299u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e297u; recomp_jump(c, 0x54e299u); return;
}
__attribute__((noinline)) void fn_0054e299(X86 *RECOMP_CTX c) {
    {   /* 0054e299 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e29bu; recomp_jump(c, 0x54e2a9u); return; }  /* 0054e29b JNE 0x54e2a9 */
    c->eip = 0x54e29bu; recomp_jump(c, 0x54e29du); return;
}
__attribute__((noinline)) void fn_0054e29d(X86 *RECOMP_CTX c) {
    {   /* 0054e29d CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e29fu; recomp_jump(c, 0x54e2a9u); return; }  /* 0054e29f JE 0x54e2a9 */
    c->eip = 0x54e29fu; recomp_jump(c, 0x54e2a1u); return;
}
__attribute__((noinline)) void fn_0054e2a1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0054e2a1 MOV EDX,dword ptr [EDI] */
    {   /* 0054e2a3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054e2a5 MOV ECX,EDI */
    {   /* 0054e2a7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e2a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e2a7u; recomp_jump(c, 0x54e2a9u); return;
}
__attribute__((noinline)) void fn_0054e2a9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x1cu));  /* 0054e2a9 MOV EDI,dword ptr [ESI + 0x1c] */
    {   /* 0054e2ac CMP EDI,EBX */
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
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x2u));  /* 0054e2ae MOV byte ptr [ESP + 0x1c],0x2 */
    if (c->eflags_zf) { c->eip = 0x54e2b3u; recomp_jump(c, 0x54e2cbu); return; }  /* 0054e2b3 JE 0x54e2cb */
    c->eip = 0x54e2b3u; recomp_jump(c, 0x54e2b5u); return;
}
__attribute__((noinline)) void fn_0054e2b5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0054e2b5 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0054e2b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e2b9 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x54e2bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e2b9u; recomp_jump(c, 0x54e2bbu); return;
}
__attribute__((noinline)) void fn_0054e2bb(X86 *RECOMP_CTX c) {
    {   /* 0054e2bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e2bdu; recomp_jump(c, 0x54e2cbu); return; }  /* 0054e2bd JNE 0x54e2cb */
    c->eip = 0x54e2bdu; recomp_jump(c, 0x54e2bfu); return;
}
__attribute__((noinline)) void fn_0054e2bf(X86 *RECOMP_CTX c) {
    {   /* 0054e2bf CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e2c1u; recomp_jump(c, 0x54e2cbu); return; }  /* 0054e2c1 JE 0x54e2cb */
    c->eip = 0x54e2c1u; recomp_jump(c, 0x54e2c3u); return;
}
__attribute__((noinline)) void fn_0054e2c3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0054e2c3 MOV EDX,dword ptr [EDI] */
    {   /* 0054e2c5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054e2c7 MOV ECX,EDI */
    {   /* 0054e2c9 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e2cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e2c9u; recomp_jump(c, 0x54e2cbu); return;
}
__attribute__((noinline)) void fn_0054e2cb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x10u));  /* 0054e2cb MOV EDI,dword ptr [ESI + 0x10] */
    {   /* 0054e2ce CMP EDI,EBX */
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
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 0054e2d0 MOV byte ptr [ESP + 0x1c],0x1 */
    if (c->eflags_zf) { c->eip = 0x54e2d5u; recomp_jump(c, 0x54e2edu); return; }  /* 0054e2d5 JE 0x54e2ed */
    c->eip = 0x54e2d5u; recomp_jump(c, 0x54e2d7u); return;
}
__attribute__((noinline)) void fn_0054e2d7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0054e2d7 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0054e2da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e2db CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x54e2ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e2dbu; recomp_jump(c, 0x54e2ddu); return;
}
__attribute__((noinline)) void fn_0054e2dd(X86 *RECOMP_CTX c) {
    {   /* 0054e2dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e2dfu; recomp_jump(c, 0x54e2edu); return; }  /* 0054e2df JNE 0x54e2ed */
    c->eip = 0x54e2dfu; recomp_jump(c, 0x54e2e1u); return;
}
__attribute__((noinline)) void fn_0054e2e1(X86 *RECOMP_CTX c) {
    {   /* 0054e2e1 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e2e3u; recomp_jump(c, 0x54e2edu); return; }  /* 0054e2e3 JE 0x54e2ed */
    c->eip = 0x54e2e3u; recomp_jump(c, 0x54e2e5u); return;
}
__attribute__((noinline)) void fn_0054e2e5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0054e2e5 MOV EDX,dword ptr [EDI] */
    {   /* 0054e2e7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054e2e9 MOV ECX,EDI */
    {   /* 0054e2eb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e2edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e2ebu; recomp_jump(c, 0x54e2edu); return;
}
__attribute__((noinline)) void fn_0054e2ed(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 0054e2ed MOV EDI,dword ptr [ESI + 0xc] */
    {   /* 0054e2f0 CMP EDI,EBX */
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
    wr8((c->r[4] + 0x1cu), (uint8_t)((uint8_t)c->r[3]));  /* 0054e2f2 MOV byte ptr [ESP + 0x1c],BL */
    if (c->eflags_zf) { c->eip = 0x54e2f6u; recomp_jump(c, 0x54e30eu); return; }  /* 0054e2f6 JE 0x54e30e */
    c->eip = 0x54e2f6u; recomp_jump(c, 0x54e2f8u); return;
}
__attribute__((noinline)) void fn_0054e2f8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0054e2f8 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0054e2fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e2fc CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x54e2feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e2fcu; recomp_jump(c, 0x54e2feu); return;
}
__attribute__((noinline)) void fn_0054e2fe(X86 *RECOMP_CTX c) {
    {   /* 0054e2fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e300u; recomp_jump(c, 0x54e30eu); return; }  /* 0054e300 JNE 0x54e30e */
    c->eip = 0x54e300u; recomp_jump(c, 0x54e302u); return;
}
__attribute__((noinline)) void fn_0054e302(X86 *RECOMP_CTX c) {
    {   /* 0054e302 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54e304u; recomp_jump(c, 0x54e30eu); return; }  /* 0054e304 JE 0x54e30e */
    c->eip = 0x54e304u; recomp_jump(c, 0x54e306u); return;
}
__attribute__((noinline)) void fn_0054e306(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0054e306 MOV EDX,dword ptr [EDI] */
    {   /* 0054e308 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054e30a MOV ECX,EDI */
    {   /* 0054e30c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e30eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e30cu; recomp_jump(c, 0x54e30eu); return;
}
__attribute__((noinline)) void fn_0054e30e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0054e30e MOV EAX,dword ptr [ESI] */
    {   /* 0054e310 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e311 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e316u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54e311u; recomp_jump(c, 0x54e316u); return;
}
__attribute__((noinline)) void fn_0054e316(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0054e316 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0054e31a ADD ESP,0x4 */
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
    {   /* 0054e31d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0054e31e MOV dword ptr [ESI],EBX */
    wr16((c->r[6] + 0x6u), (uint16_t)((uint16_t)c->r[3]));  /* 0054e320 MOV word ptr [ESI + 0x6],BX */
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[3]));  /* 0054e324 MOV word ptr [ESI + 0x4],BX */
    {   /* 0054e328 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054e329 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054e32a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054e32b MOV dword ptr FS:[0x0],ECX */
    {   /* 0054e332 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e335 RET */
}
__attribute__((noinline)) void fn_0054e340(X86 *RECOMP_CTX c) {
    {   /* 0054e340 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e342 PUSH 0x97fe98 */
        uint32_t v_ = 0x97fe98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054e347 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054e34d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054e34e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054e355 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e356 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054e357 MOV ESI,ECX */
    {   /* 0054e359 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0054e35a MOV dword ptr [ESP + 0x8],ESI */
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0054e35e MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 0054e361 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0054e363 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x54e36bu; recomp_jump(c, 0x54e37du); return; }  /* 0054e36b JE 0x54e37d */
    c->eip = 0x54e36bu; recomp_jump(c, 0x54e36du); return;
}
__attribute__((noinline)) void fn_0054e36d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0054e36d MOV ECX,EDI */
    {   /* 0054e36f CALL 0x54cfa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e374u);
        recomp_call(c, 0x54cfa0u);
    }
    c->eip = 0x54e36fu; recomp_jump(c, 0x54e374u); return;
}
__attribute__((noinline)) void fn_0054e374(X86 *RECOMP_CTX c) {
    {   /* 0054e374 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e375 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e37au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54e375u; recomp_jump(c, 0x54e37au); return;
}
__attribute__((noinline)) void fn_0054e37a(X86 *RECOMP_CTX c) {
    {   /* 0054e37a ADD ESP,0x4 */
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
    c->eip = 0x54e37au; recomp_jump(c, 0x54e37du); return;
}
__attribute__((noinline)) void fn_0054e37d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0054e37d MOV EAX,dword ptr [ESI] */
    {   /* 0054e37f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e380 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e385u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54e380u; recomp_jump(c, 0x54e385u); return;
}
__attribute__((noinline)) void fn_0054e385(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054e385 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054e389 ADD ESP,0x4 */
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
    wr32(c->r[6], (uint32_t)(0x0u));  /* 0054e38c MOV dword ptr [ESI],0x0 */
    wr16((c->r[6] + 0x6u), (uint16_t)(0x0u));  /* 0054e392 MOV word ptr [ESI + 0x6],0x0 */
    wr16((c->r[6] + 0x4u), (uint16_t)(0x0u));  /* 0054e398 MOV word ptr [ESI + 0x4],0x0 */
    {   /* 0054e39e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054e39f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054e3a0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054e3a7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e3aa RET */
}
__attribute__((noinline)) void fn_0054e3b0(X86 *RECOMP_CTX c) {
    {   /* 0054e3b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0054e3b1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0054e3b5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054e3b7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054e3b8 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x54e3bau; recomp_jump(c, 0x54e3c3u); return; }  /* 0054e3ba JNE 0x54e3c3 */
    c->eip = 0x54e3bau; recomp_jump(c, 0x54e3bcu); return;
}
__attribute__((noinline)) void fn_0054e3bc(X86 *RECOMP_CTX c) {
    {   /* 0054e3bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054e3bd XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054e3bf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054e3c0 RET 0x8 */
}
__attribute__((noinline)) void fn_0054e3c3(X86 *RECOMP_CTX c) {
    {   /* 0054e3c3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0054e3c4 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0054e3c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054e3c9 MOV ECX,ESI */
    {   /* 0054e3cb CALL 0x54b840 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e3d0u);
        recomp_call(c, 0x54b840u);
    }
    c->eip = 0x54e3cbu; recomp_jump(c, 0x54e3d0u); return;
}
__attribute__((noinline)) void fn_0054e3d0(X86 *RECOMP_CTX c) {
    {   /* 0054e3d0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e3d2u; recomp_jump(c, 0x54e410u); return; }  /* 0054e3d2 JE 0x54e410 */
    c->eip = 0x54e3d2u; recomp_jump(c, 0x54e3d4u); return;
}
__attribute__((noinline)) void fn_0054e3d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0054e3d4 MOV EAX,dword ptr [EDI] */
    {   /* 0054e3d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e3d8 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e3dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e3de PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054e3df MOV ECX,ESI */
    {   /* 0054e3e1 CALL 0x54d130 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e3e6u);
        recomp_call(c, 0x54d130u);
    }
    c->eip = 0x54e3e1u; recomp_jump(c, 0x54e3e6u); return;
}
__attribute__((noinline)) void fn_0054e3e6(X86 *RECOMP_CTX c) {
    {   /* 0054e3e6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e3e8u; recomp_jump(c, 0x54e418u); return; }  /* 0054e3e8 JNE 0x54e418 */
    c->eip = 0x54e3e8u; recomp_jump(c, 0x54e3eau); return;
}
__attribute__((noinline)) void fn_0054e3ea(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0054e3ea MOV ESI,dword ptr [EDI] */
    {   /* 0054e3ec TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e3eeu; recomp_jump(c, 0x54e410u); return; }  /* 0054e3ee JE 0x54e410 */
    c->eip = 0x54e3eeu; recomp_jump(c, 0x54e3f0u); return;
}
__attribute__((noinline)) void fn_0054e3f0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0054e3f0 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0054e3f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e3f4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x54e3fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e3f4u; recomp_jump(c, 0x54e3fau); return;
}
__attribute__((noinline)) void fn_0054e3fa(X86 *RECOMP_CTX c) {
    {   /* 0054e3fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e3fcu; recomp_jump(c, 0x54e40au); return; }  /* 0054e3fc JNE 0x54e40a */
    c->eip = 0x54e3fcu; recomp_jump(c, 0x54e3feu); return;
}
__attribute__((noinline)) void fn_0054e3fe(X86 *RECOMP_CTX c) {
    {   /* 0054e3fe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e400u; recomp_jump(c, 0x54e40au); return; }  /* 0054e400 JE 0x54e40a */
    c->eip = 0x54e400u; recomp_jump(c, 0x54e402u); return;
}
__attribute__((noinline)) void fn_0054e402(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0054e402 MOV EDX,dword ptr [ESI] */
    {   /* 0054e404 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054e406 MOV ECX,ESI */
    {   /* 0054e408 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e40au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e408u; recomp_jump(c, 0x54e40au); return;
}
__attribute__((noinline)) void fn_0054e40a(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0054e40a MOV dword ptr [EDI],0x0 */
    c->eip = 0x54e40au; recomp_jump(c, 0x54e410u); return;
}
__attribute__((noinline)) void fn_0054e410(X86 *RECOMP_CTX c) {
    {   /* 0054e410 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054e411 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054e412 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054e414 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054e415 RET 0x8 */
}
__attribute__((noinline)) void fn_0054e418(X86 *RECOMP_CTX c) {
    {   /* 0054e418 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054e419 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0054e41a MOV AL,0x1 */
    {   /* 0054e41c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054e41d RET 0x8 */
}
__attribute__((noinline)) void fn_0054e420(X86 *RECOMP_CTX c) {
    {   /* 0054e420 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e422 PUSH 0x97fec3 */
        uint32_t v_ = 0x97fec3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054e427 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054e42d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054e42e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054e435 SUB ESP,0x44 */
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
    {   /* 0054e438 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e439 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e43a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0054e43b MOV EBX,ECX */
    {   /* 0054e43d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054e43f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0054e440 MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0054e444 MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0054e448 MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 0054e44c CALL 0x517b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e451u);
        recomp_call(c, 0x517b80u);
    }
    c->eip = 0x54e44cu; recomp_jump(c, 0x54e451u); return;
}
__attribute__((noinline)) void fn_0054e451(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x68u));  /* 0054e451 MOV EBP,dword ptr [ESP + 0x68] */
    c->r[6] = rd32(c->r[5]);  /* 0054e455 MOV ESI,dword ptr [EBP] */
    c->r[7] = c->r[0];  /* 0054e458 MOV EDI,EAX */
    {   /* 0054e45a CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54e45cu; recomp_jump(c, 0x54e48du); return; }  /* 0054e45c JE 0x54e48d */
    c->eip = 0x54e45cu; recomp_jump(c, 0x54e45eu); return;
}
__attribute__((noinline)) void fn_0054e45e(X86 *RECOMP_CTX c) {
    {   /* 0054e45e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e460u; recomp_jump(c, 0x54e47cu); return; }  /* 0054e460 JE 0x54e47c */
    c->eip = 0x54e460u; recomp_jump(c, 0x54e462u); return;
}
__attribute__((noinline)) void fn_0054e462(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0054e462 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0054e465 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e466 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x54e46cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e466u; recomp_jump(c, 0x54e46cu); return;
}
__attribute__((noinline)) void fn_0054e46c(X86 *RECOMP_CTX c) {
    {   /* 0054e46c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e46eu; recomp_jump(c, 0x54e47cu); return; }  /* 0054e46e JNE 0x54e47c */
    c->eip = 0x54e46eu; recomp_jump(c, 0x54e470u); return;
}
__attribute__((noinline)) void fn_0054e470(X86 *RECOMP_CTX c) {
    {   /* 0054e470 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e472u; recomp_jump(c, 0x54e47cu); return; }  /* 0054e472 JE 0x54e47c */
    c->eip = 0x54e472u; recomp_jump(c, 0x54e474u); return;
}
__attribute__((noinline)) void fn_0054e474(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0054e474 MOV EDX,dword ptr [ESI] */
    {   /* 0054e476 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054e478 MOV ECX,ESI */
    {   /* 0054e47a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e47cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e47au; recomp_jump(c, 0x54e47cu); return;
}
__attribute__((noinline)) void fn_0054e47c(X86 *RECOMP_CTX c) {
    {   /* 0054e47c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[5], (uint32_t)(c->r[7]));  /* 0054e47e MOV dword ptr [EBP],EDI */
    if (c->eflags_zf) { c->eip = 0x54e481u; recomp_jump(c, 0x54e48du); return; }  /* 0054e481 JE 0x54e48d */
    c->eip = 0x54e481u; recomp_jump(c, 0x54e483u); return;
}
__attribute__((noinline)) void fn_0054e483(X86 *RECOMP_CTX c) {
    {   /* 0054e483 ADD EDI,0x4 */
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
    {   /* 0054e486 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e487 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x54e48du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e487u; recomp_jump(c, 0x54e48du); return;
}
__attribute__((noinline)) void fn_0054e48d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 0054e48d MOV EAX,dword ptr [EBX + 0xc] */
    {   /* 0054e490 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e492u; recomp_jump(c, 0x54e4f5u); return; }  /* 0054e492 JE 0x54e4f5 */
    c->eip = 0x54e492u; recomp_jump(c, 0x54e494u); return;
}
__attribute__((noinline)) void fn_0054e494(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x64u));  /* 0054e494 MOV EBP,dword ptr [ESP + 0x64] */
    {   /* 0054e498 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e49au; recomp_jump(c, 0x54e4a7u); return; }  /* 0054e49a JNE 0x54e4a7 */
    c->eip = 0x54e49au; recomp_jump(c, 0x54e49cu); return;
}
__attribute__((noinline)) void fn_0054e49c(X86 *RECOMP_CTX c) {
    {   /* 0054e49c CALL 0x547a70 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e4a1u);
        recomp_call(c, 0x547a70u);
    }
    c->eip = 0x54e49cu; recomp_jump(c, 0x54e4a1u); return;
}
__attribute__((noinline)) void fn_0054e4a1(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0054e4a1 MOV EBP,EAX */
    {   /* 0054e4a3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e4a5u; recomp_jump(c, 0x54e4f5u); return; }  /* 0054e4a5 JE 0x54e4f5 */
    c->eip = 0x54e4a5u; recomp_jump(c, 0x54e4a7u); return;
}
__attribute__((noinline)) void fn_0054e4a7(X86 *RECOMP_CTX c) {
    {   /* 0054e4a7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e4a8 CALL 0x545fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e4adu);
        recomp_call(c, 0x545fc0u);
    }
    c->eip = 0x54e4a8u; recomp_jump(c, 0x54e4adu); return;
}
__attribute__((noinline)) void fn_0054e4ad(X86 *RECOMP_CTX c) {
    {   /* 0054e4ad ADD ESP,0x4 */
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
    {   /* 0054e4b0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e4b2u; recomp_jump(c, 0x54e50cu); return; }  /* 0054e4b2 JNE 0x54e50c */
    c->eip = 0x54e4b2u; recomp_jump(c, 0x54e4b4u); return;
}
__attribute__((noinline)) void fn_0054e4b4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0xcu));  /* 0054e4b4 MOV ESI,dword ptr [EBX + 0xc] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054e4b7 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0054e4ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e4bcu; recomp_jump(c, 0x54e4dau); return; }  /* 0054e4bc JNE 0x54e4da */
    c->eip = 0x54e4bcu; recomp_jump(c, 0x54e4beu); return;
}
__attribute__((noinline)) void fn_0054e4be(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054e4be MOV ECX,ESI */
    {   /* 0054e4c0 CALL 0x404f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e4c5u);
        recomp_call(c, 0x404f40u);
    }
    c->eip = 0x54e4c0u; recomp_jump(c, 0x54e4c5u); return;
}
__attribute__((noinline)) void fn_0054e4c5(X86 *RECOMP_CTX c) {
    {   /* 0054e4c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e4c7u; recomp_jump(c, 0x54e4e4u); return; }  /* 0054e4c7 JE 0x54e4e4 */
    c->eip = 0x54e4c7u; recomp_jump(c, 0x54e4c9u); return;
}
__attribute__((noinline)) void fn_0054e4c9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0054e4c9 MOV ESI,dword ptr [ESI] */
    {   /* 0054e4cb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e4cc CALL 0x54e0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e4d1u);
        recomp_call(c, 0x54e0a0u);
    }
    c->eip = 0x54e4ccu; recomp_jump(c, 0x54e4d1u); return;
}
__attribute__((noinline)) void fn_0054e4d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xcu));  /* 0054e4d1 MOV ECX,dword ptr [EBX + 0xc] */
    {   /* 0054e4d4 ADD ESP,0x4 */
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0054e4d7 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x54e4d7u; recomp_jump(c, 0x54e4dau); return;
}
__attribute__((noinline)) void fn_0054e4da(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0xcu));  /* 0054e4da MOV EDX,dword ptr [EBX + 0xc] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0054e4dd MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0054e4e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e4e2u; recomp_jump(c, 0x54e50cu); return; }  /* 0054e4e2 JNE 0x54e50c */
    c->eip = 0x54e4e2u; recomp_jump(c, 0x54e4e4u); return;
}
__attribute__((noinline)) void fn_0054e4e4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0054e4e4 LEA ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(0xffffffffu));  /* 0054e4e8 MOV dword ptr [ESP + 0x5c],0xffffffff */
    {   /* 0054e4f0 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e4f5u);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x54e4f0u; recomp_jump(c, 0x54e4f5u); return;
}
__attribute__((noinline)) void fn_0054e4f5(X86 *RECOMP_CTX c) {
    {   /* 0054e4f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054e4f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054e4f7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054e4f8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054e4fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0054e4fb MOV ECX,dword ptr [ESP + 0x44] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054e4ff MOV dword ptr FS:[0x0],ECX */
    {   /* 0054e506 ADD ESP,0x50 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0054e509 RET 0xc */
}
__attribute__((noinline)) void fn_0054e50c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 0054e50c MOV EAX,dword ptr [EBX + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0054e50f MOV EAX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0054e512 MOV ECX,dword ptr [EAX + 0x8] */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0054e515 MOV ESI,dword ptr [ECX + 0x4] */
    {   /* 0054e518 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0054e51a MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0054e51d MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x54e521u; recomp_jump(c, 0x54e4f5u); return; }  /* 0054e521 JE 0x54e4f5 */
    c->eip = 0x54e521u; recomp_jump(c, 0x54e523u); return;
}
__attribute__((noinline)) void fn_0054e523(X86 *RECOMP_CTX c) {
    {   /* 0054e523 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e525u; recomp_jump(c, 0x54e4f5u); return; }  /* 0054e525 JE 0x54e4f5 */
    c->eip = 0x54e525u; recomp_jump(c, 0x54e527u); return;
}
__attribute__((noinline)) void fn_0054e527(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[5] + 0x30u);  /* 0054e527 LEA EBX,dword ptr [EBP + 0x30] */
    {   /* 0054e52a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0054e52c MOV dword ptr [ESP + 0x34],EBX */
    c->r[1] = (c->r[0] + 0x8u);  /* 0054e530 LEA ECX,dword ptr [EAX + 0x8] */
    c->eip = 0x54e530u; recomp_jump(c, 0x54e533u); return;
}
__attribute__((noinline)) void fn_0054e533(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0054e533 MOV EDX,dword ptr [ECX] */
    {   /* 0054e535 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(c->r[3]);  /* 0054e537 MOV EBP,dword ptr [EBX] */
    if (c->eflags_zf) { c->eip = 0x54e539u; recomp_jump(c, 0x54e547u); return; }  /* 0054e539 JE 0x54e547 */
    c->eip = 0x54e539u; recomp_jump(c, 0x54e53bu); return;
}
__attribute__((noinline)) void fn_0054e53b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0054e53b MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0054e53e SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x6u);  /* 0054e540 SAR EAX,0x6 */
    {   /* 0054e543 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x54e545u; recomp_jump(c, 0x54e595u); return; }  /* 0054e545 JB 0x54e595 */
    c->eip = 0x54e545u; recomp_jump(c, 0x54e547u); return;
}
__attribute__((noinline)) void fn_0054e547(X86 *RECOMP_CTX c) {
    {   /* 0054e547 INC EDI */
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
    {   /* 0054e548 ADD EBX,0x18 */
        uint32_t a_ = c->r[3], b_ = 0x18u;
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
    {   /* 0054e54b ADD ECX,0x10 */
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
    {   /* 0054e54e CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x54e551u; recomp_jump(c, 0x54e533u); return; }  /* 0054e551 JB 0x54e533 */
    c->eip = 0x54e551u; recomp_jump(c, 0x54e553u); return;
}
__attribute__((noinline)) void fn_0054e553(X86 *RECOMP_CTX c) {
    {   /* 0054e553 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 0054e555 MOV dword ptr [ESP + 0x54],0x0 */
    wr32((c->r[4] + 0x50u), (uint32_t)(0x0u));  /* 0054e55d MOV dword ptr [ESP + 0x50],0x0 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 0054e565 MOV dword ptr [ESP + 0x4c],0x0 */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x0u));  /* 0054e56d MOV dword ptr [ESP + 0x48],0x0 */
    {   /* 0054e575 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e57au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54e575u; recomp_jump(c, 0x54e57au); return;
}
__attribute__((noinline)) void fn_0054e57a(X86 *RECOMP_CTX c) {
    {   /* 0054e57a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 0054e57d MOV dword ptr [ESP + 0x64],EAX */
    {   /* 0054e581 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x5cu), (uint8_t)(0x1u));  /* 0054e583 MOV byte ptr [ESP + 0x5c],0x1 */
    if (c->eflags_zf) { c->eip = 0x54e588u; recomp_jump(c, 0x54e5a7u); return; }  /* 0054e588 JE 0x54e5a7 */
    c->eip = 0x54e588u; recomp_jump(c, 0x54e58au); return;
}
__attribute__((noinline)) void fn_0054e58a(X86 *RECOMP_CTX c) {
    {   /* 0054e58a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054e58c MOV ECX,EAX */
    {   /* 0054e58e CALL 0x542100 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e593u);
        recomp_call(c, 0x542100u);
    }
    c->eip = 0x54e58eu; recomp_jump(c, 0x54e593u); return;
}
__attribute__((noinline)) void fn_0054e593(X86 *RECOMP_CTX c) {
    c->eip = 0x54e593u; recomp_jump(c, 0x54e5a9u); return;  /* 0054e593 JMP 0x54e5a9 */
}
__attribute__((noinline)) void fn_0054e595(X86 *RECOMP_CTX c) {
    {   /* 0054e595 PUSH 0xa20fd0 */
        uint32_t v_ = 0xa20fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e59a CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e59fu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x54e59au; recomp_jump(c, 0x54e59fu); return;
}
__attribute__((noinline)) void fn_0054e59f(X86 *RECOMP_CTX c) {
    {   /* 0054e59f ADD ESP,0x4 */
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
    c->eip = 0x54e5a2u; recomp_jump(c, 0x54e4f5u); return;  /* 0054e5a2 JMP 0x54e4f5 */
}
__attribute__((noinline)) void fn_0054e5a7(X86 *RECOMP_CTX c) {
    {   /* 0054e5a7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54e5a7u; recomp_jump(c, 0x54e5a9u); return;
}
__attribute__((noinline)) void fn_0054e5a9(X86 *RECOMP_CTX c) {
    {   /* 0054e5a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0054e5aa LEA ECX,dword ptr [ESP + 0x1c] */
    wr8((c->r[4] + 0x60u), (uint8_t)(0x0u));  /* 0054e5ae MOV byte ptr [ESP + 0x60],0x0 */
    {   /* 0054e5b3 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e5b8u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x54e5b3u; recomp_jump(c, 0x54e5b8u); return;
}
__attribute__((noinline)) void fn_0054e5b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0054e5b8 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0054e5bc MOV EDI,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x1cu), (uint32_t)(c->r[6]));  /* 0054e5c0 MOV dword ptr [ECX + 0x1c],ESI */
    wr32((c->r[1] + 0x20u), (uint32_t)(c->r[7]));  /* 0054e5c3 MOV dword ptr [ECX + 0x20],EDI */
    {   /* 0054e5c6 CALL 0x5421d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e5cbu);
        recomp_call(c, 0x5421d0u);
    }
    c->eip = 0x54e5c6u; recomp_jump(c, 0x54e5cbu); return;
}
__attribute__((noinline)) void fn_0054e5cb(X86 *RECOMP_CTX c) {
    c->r[7] = imul2_32_f(c, c->r[7], c->r[6]);  /* 0054e5cb IMUL EDI,ESI */
    c->r[1] = (c->r[4] + 0x44u);  /* 0054e5ce LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0054e5d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e5d3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054e5d4 MOV ECX,EAX */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 0054e5d6 MOV dword ptr [ESP + 0x48],EAX */
    {   /* 0054e5da CALL 0x5420a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e5dfu);
        recomp_call(c, 0x5420a0u);
    }
    c->eip = 0x54e5dau; recomp_jump(c, 0x54e5dfu); return;
}
__attribute__((noinline)) void fn_0054e5df(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[7] + c->r[7] * 2u);  /* 0054e5df LEA EDI,dword ptr [EDI + EDI*0x2] */
    c->r[7] = shl32_f(c, c->r[7], 0x2u);  /* 0054e5e2 SHL EDI,0x2 */
    {   /* 0054e5e5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e5e6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e5ebu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54e5e6u; recomp_jump(c, 0x54e5ebu); return;
}
__attribute__((noinline)) void fn_0054e5eb(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0054e5eb MOV EDX,EAX */
    c->r[1] = c->r[7];  /* 0054e5ed MOV ECX,EDI */
    c->r[7] = c->r[2];  /* 0054e5ef MOV EDI,EDX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0054e5f1 MOV dword ptr [ESP + 0x20],EDX */
    c->r[2] = c->r[1];  /* 0054e5f5 MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0054e5f7 SHR ECX,0x2 */
    {   /* 0054e5fa XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 0054e5fc STOSD.REP */
    c->r[1] = c->r[2];  /* 0054e5fe MOV ECX,EDX */
    {   /* 0054e600 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0054e603 STOSB.REP */
    c->r[0] = rd32((c->r[4] + 0x70u));  /* 0054e605 MOV EAX,dword ptr [ESP + 0x70] */
    {   /* 0054e609 ADD ESP,0x4 */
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
    {   /* 0054e60c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e60eu; recomp_jump(c, 0x54e64au); return; }  /* 0054e60e JE 0x54e64a */
    c->eip = 0x54e60eu; recomp_jump(c, 0x54e610u); return;
}
__attribute__((noinline)) void fn_0054e610(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0054e610 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 0054e614 MOV EDX,dword ptr [ECX + 0xc] */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0054e617 MOV ECX,dword ptr [EDX + 0x8] */
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 0054e61a MOV EDI,dword ptr [ECX + 0x8] */
    {   /* 0054e61d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 0054e61f MOV dword ptr [ESP + 0x64],EAX */
    if (!c->eflags_zf) { c->eip = 0x54e623u; recomp_jump(c, 0x54e629u); return; }  /* 0054e623 JNE 0x54e629 */
    c->eip = 0x54e623u; recomp_jump(c, 0x54e625u); return;
}
__attribute__((noinline)) void fn_0054e625(X86 *RECOMP_CTX c) {
    {   /* 0054e625 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54e627u; recomp_jump(c, 0x54e631u); return;  /* 0054e627 JMP 0x54e631 */
}
__attribute__((noinline)) void fn_0054e629(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 0054e629 MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 0054e62c SUB EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    c->r[2] = sar32_f(c, c->r[2], 0x6u);  /* 0054e62e SAR EDX,0x6 */
    c->eip = 0x54e62eu; recomp_jump(c, 0x54e631u); return;
}
__attribute__((noinline)) void fn_0054e631(X86 *RECOMP_CTX c) {
    {   /* 0054e631 CMP EAX,EDX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54e633u; recomp_jump(c, 0x54e67cu); return; }  /* 0054e633 JBE 0x54e67c */
    c->eip = 0x54e633u; recomp_jump(c, 0x54e635u); return;
}
__attribute__((noinline)) void fn_0054e635(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0054e635 MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 0054e638 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e63au; recomp_jump(c, 0x54e640u); return; }  /* 0054e63a JNE 0x54e640 */
    c->eip = 0x54e63au; recomp_jump(c, 0x54e63cu); return;
}
__attribute__((noinline)) void fn_0054e63c(X86 *RECOMP_CTX c) {
    {   /* 0054e63c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54e63eu; recomp_jump(c, 0x54e678u); return;  /* 0054e63e JMP 0x54e678 */
}
__attribute__((noinline)) void fn_0054e640(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0054e640 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0054e643 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x6u);  /* 0054e645 SAR EAX,0x6 */
    c->eip = 0x54e648u; recomp_jump(c, 0x54e678u); return;  /* 0054e648 JMP 0x54e678 */
}
__attribute__((noinline)) void fn_0054e64a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054e64a MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0054e64e MOV ECX,dword ptr [EAX + 0xc] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0054e651 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0054e654 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0054e657 ADD EAX,0x4 */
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
    {   /* 0054e65a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e65cu; recomp_jump(c, 0x54e662u); return; }  /* 0054e65c JNE 0x54e662 */
    c->eip = 0x54e65cu; recomp_jump(c, 0x54e65eu); return;
}
__attribute__((noinline)) void fn_0054e65e(X86 *RECOMP_CTX c) {
    {   /* 0054e65e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54e660u; recomp_jump(c, 0x54e678u); return;  /* 0054e660 JMP 0x54e678 */
}
__attribute__((noinline)) void fn_0054e662(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0054e662 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0054e665 SUB EAX,ECX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x6u);  /* 0054e667 SAR EAX,0x6 */
    {   /* 0054e66a CMP EAX,0x1e */
        uint32_t a_ = c->r[0], b_ = 0x1eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 0054e66d MOV dword ptr [ESP + 0x64],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54e671u; recomp_jump(c, 0x54e67cu); return; }  /* 0054e671 JBE 0x54e67c */
    c->eip = 0x54e671u; recomp_jump(c, 0x54e673u); return;
}
__attribute__((noinline)) void fn_0054e673(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1eu;  /* 0054e673 MOV EAX,0x1e */
    c->eip = 0x54e673u; recomp_jump(c, 0x54e678u); return;
}
__attribute__((noinline)) void fn_0054e678(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 0054e678 MOV dword ptr [ESP + 0x64],EAX */
    c->eip = 0x54e678u; recomp_jump(c, 0x54e67cu); return;
}
__attribute__((noinline)) void fn_0054e67c(X86 *RECOMP_CTX c) {
    {   /* 0054e67c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0054e67e MOV dword ptr [ESP + 0x28],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54e686u; recomp_jump(c, 0x54e7f1u); return; }  /* 0054e686 JBE 0x54e7f1 */
    c->eip = 0x54e686u; recomp_jump(c, 0x54e68cu); return;
}
__attribute__((noinline)) void fn_0054e68c(X86 *RECOMP_CTX c) {
    {   /* 0054e68c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 0054e68e MOV EDI,EDI */
    c->eip = 0x54e68eu; recomp_jump(c, 0x54e690u); return;
}
__attribute__((noinline)) void fn_0054e690(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0054e690 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 0054e694 MOV EDX,dword ptr [EDI + 0xc] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0054e697 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0054e69a ADD EAX,0x4 */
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
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0054e69d MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0054e6a0 CMP dword ptr [EAX + EBP*0x1 + 0x4],ESI */
        uint32_t ad_ = (c->r[0] + c->r[5] + 0x4u);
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
    if (c->eflags_zf) { c->eip = 0x54e6a4u; recomp_jump(c, 0x54e6b8u); return; }  /* 0054e6a4 JE 0x54e6b8 */
    c->eip = 0x54e6a4u; recomp_jump(c, 0x54e6a6u); return;
}
__attribute__((noinline)) void fn_0054e6a6(X86 *RECOMP_CTX c) {
    {   /* 0054e6a6 PUSH 0x451 */
        uint32_t v_ = 0x451u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e6ab PUSH 0xa20f94 */
        uint32_t v_ = 0xa20f94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e6b0 CALL 0x955fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e6b5u);
        recomp_call(c, 0x955fd0u);
    }
    c->eip = 0x54e6b0u; recomp_jump(c, 0x54e6b5u); return;
}
__attribute__((noinline)) void fn_0054e6b5(X86 *RECOMP_CTX c) {
    {   /* 0054e6b5 ADD ESP,0x8 */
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
    c->eip = 0x54e6b5u; recomp_jump(c, 0x54e6b8u); return;
}
__attribute__((noinline)) void fn_0054e6b8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 0054e6b8 MOV EAX,dword ptr [EDI + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0054e6bb MOV EAX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054e6be MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054e6c2 ADD EAX,0x4 */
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
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0054e6c5 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0054e6c8 CMP dword ptr [EAX + EBP*0x1 + 0x8],ECX */
        uint32_t ad_ = (c->r[0] + c->r[5] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x54e6ccu; recomp_jump(c, 0x54e6e0u); return; }  /* 0054e6cc JE 0x54e6e0 */
    c->eip = 0x54e6ccu; recomp_jump(c, 0x54e6ceu); return;
}
__attribute__((noinline)) void fn_0054e6ce(X86 *RECOMP_CTX c) {
    {   /* 0054e6ce PUSH 0x452 */
        uint32_t v_ = 0x452u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e6d3 PUSH 0xa20f94 */
        uint32_t v_ = 0xa20f94u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e6d8 CALL 0x955fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e6ddu);
        recomp_call(c, 0x955fd0u);
    }
    c->eip = 0x54e6d8u; recomp_jump(c, 0x54e6ddu); return;
}
__attribute__((noinline)) void fn_0054e6dd(X86 *RECOMP_CTX c) {
    {   /* 0054e6dd ADD ESP,0x8 */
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
    c->eip = 0x54e6ddu; recomp_jump(c, 0x54e6e0u); return;
}
__attribute__((noinline)) void fn_0054e6e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0054e6e0 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054e6e4 MOV EDX,dword ptr [ECX + 0x4] */
    c->r[2] = imul2_32_f(c, c->r[2], rd32((c->r[4] + 0x28u)));  /* 0054e6e7 IMUL EDX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0054e6ec MOV EAX,dword ptr [ECX + 0xc] */
    c->r[0] = (c->r[0] + c->r[2] * 4u);  /* 0054e6ef LEA EAX,dword ptr [EAX + EDX*0x4] */
    { const uint32_t left_ = rd32(c->r[0]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f7048u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0054e6fa CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e6ffu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x54e6fau; recomp_jump(c, 0x54e6ffu); return;
}
__attribute__((noinline)) void fn_0054e6ff(X86 *RECOMP_CTX c) {
    {   /* 0054e6ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0054e701 MOV dword ptr [ESP + 0x38],EAX */
    if (c->eflags_zf) { c->eip = 0x54e705u; recomp_jump(c, 0x54e7d9u); return; }  /* 0054e705 JE 0x54e7d9 */
    c->eip = 0x54e705u; recomp_jump(c, 0x54e70bu); return;
}
__attribute__((noinline)) void fn_0054e70b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054e70b MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0054e70f MOV ECX,dword ptr [EAX + 0xc] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0054e712 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0054e715 MOV ECX,dword ptr [EAX + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0054e718 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = c->r[1];  /* 0054e71c MOV EAX,ECX */
    c->r[3] = rd32((c->r[0] + c->r[5] + 0xcu));  /* 0054e71e MOV EBX,dword ptr [EAX + EBP*0x1 + 0xc] */
    {   /* 0054e722 ADD EBX,dword ptr [ECX + EBP*0x1 + 0x4] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[1] + c->r[5] + 0x4u));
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
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[3]));  /* 0054e726 MOV dword ptr [ESP + 0x3c],EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0054e72a MOV dword ptr [ESP + 0x20],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0054e732 MOV dword ptr [ESP + 0x24],EDX */
    c->eip = 0x54e732u; recomp_jump(c, 0x54e736u); return;
}
__attribute__((noinline)) void fn_0054e736(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054e736 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0054e73a MOV ECX,dword ptr [EAX + 0xc] */
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 0054e73d MOV EDI,dword ptr [ECX + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0054e740 MOV EAX,dword ptr [EDI + 0x8] */
    { const uint32_t left_ = rd32((c->r[0] + c->r[5]));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f7048u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0054e74c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e751u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x54e74cu; recomp_jump(c, 0x54e751u); return;
}
__attribute__((noinline)) void fn_0054e751(X86 *RECOMP_CTX c) {
    c->r[0] = imul2_32_f(c, c->r[0], rd32((c->r[4] + 0x38u)));  /* 0054e751 IMUL EAX,dword ptr [ESP + 0x38] */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054e756 MOV EDI,dword ptr [EDI + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0054e759 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[7] + c->r[5]);  /* 0054e75d LEA ECX,dword ptr [EDI + EBP*0x1] */
    c->r[7] = rd32((c->r[2] + c->r[1] + 0x14u));  /* 0054e760 MOV EDI,dword ptr [EDX + ECX*0x1 + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054e764 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054e768 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54e76au; recomp_jump(c, 0x54e7bau); return; }  /* 0054e76a JBE 0x54e7ba */
    c->eip = 0x54e76au; recomp_jump(c, 0x54e76cu); return;
}
__attribute__((noinline)) void fn_0054e76c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0054e76c MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = (c->r[6] + c->r[6] * 2u);  /* 0054e770 LEA EDX,dword ptr [ESI + ESI*0x2] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[1]));  /* 0054e773 MOV dword ptr [ESP + 0x6c],ECX */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054e777 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0054e77b SHL EDX,0x2 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0054e77e MOV dword ptr [ESP + 0x2c],EDX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0054e782 MOV dword ptr [ESP + 0x30],ECX */
    c->eip = 0x54e782u; recomp_jump(c, 0x54e786u); return;
}
__attribute__((noinline)) void fn_0054e786(X86 *RECOMP_CTX c) {
    {   /* 0054e786 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054e788 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54e78au; recomp_jump(c, 0x54e7a9u); return; }  /* 0054e78a JBE 0x54e7a9 */
    c->eip = 0x54e78au; recomp_jump(c, 0x54e78cu); return;
}
__attribute__((noinline)) void fn_0054e78c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x6cu));  /* 0054e78c MOV EDX,dword ptr [ESP + 0x6c] */
    c->eip = 0x54e78cu; recomp_jump(c, 0x54e790u); return;
}
__attribute__((noinline)) void fn_0054e790(X86 *RECOMP_CTX c) {
L_0054e790: ;
    c->r[3] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[1] + c->r[7])));  /* 0054e790 MOVSX EBX,byte ptr [ECX + EDI*0x1] */
    c->r[3] = imul2_32_f(c, c->r[3], c->r[0]);  /* 0054e794 IMUL EBX,EAX */
    {   /* 0054e797 ADD dword ptr [EDX],EBX */
        uint32_t ad_ = c->r[2];
        uint32_t a_ = rd32(ad_), b_ = c->r[3];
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
    {   /* 0054e799 INC ECX */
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
    {   /* 0054e79a ADD EDX,0xc */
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
    {   /* 0054e79d CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x0054e790u); }  /* 0054e79f JB 0x54e790 */
    c->eip = 0x54e79fu; recomp_jump(c, 0x54e7a1u); return;
}
__attribute__((noinline)) void fn_0054e7a1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0054e7a1 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[3] = rd32((c->r[4] + 0x3cu));  /* 0054e7a5 MOV EBX,dword ptr [ESP + 0x3c] */
    c->eip = 0x54e7a5u; recomp_jump(c, 0x54e7a9u); return;
}
__attribute__((noinline)) void fn_0054e7a9(X86 *RECOMP_CTX c) {
    {   /* 0054e7a9 ADD dword ptr [ESP + 0x6c],EDX */
        uint32_t ad_ = (c->r[4] + 0x6cu);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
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
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0054e7ad MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0054e7b1 ADD EDI,EBX */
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
    {   /* 0054e7b3 DEC ECX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0054e7b4 MOV dword ptr [ESP + 0x30],ECX */
    if (!c->eflags_zf) { c->eip = 0x54e7b8u; recomp_jump(c, 0x54e786u); return; }  /* 0054e7b8 JNE 0x54e786 */
    c->eip = 0x54e7b8u; recomp_jump(c, 0x54e7bau); return;
}
__attribute__((noinline)) void fn_0054e7ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0054e7ba MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0054e7be MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0054e7c2 ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 0054e7c5 ADD EDX,0x4 */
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
    {   /* 0054e7c8 CMP EAX,0x30 */
        uint32_t a_ = c->r[0], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0054e7cb MOV dword ptr [ESP + 0x20],EAX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0054e7cf MOV dword ptr [ESP + 0x24],EDX */
    if (c->eflags_cf) { c->eip = 0x54e7d3u; recomp_jump(c, 0x54e736u); return; }  /* 0054e7d3 JB 0x54e736 */
    c->eip = 0x54e7d3u; recomp_jump(c, 0x54e7d9u); return;
}
__attribute__((noinline)) void fn_0054e7d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0054e7d9 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x64u));  /* 0054e7dd MOV ECX,dword ptr [ESP + 0x64] */
    {   /* 0054e7e1 INC EAX */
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
    {   /* 0054e7e2 ADD EBP,0x40 */
        uint32_t a_ = c->r[5], b_ = 0x40u;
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
    {   /* 0054e7e5 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0054e7e7 MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_cf) { c->eip = 0x54e7ebu; recomp_jump(c, 0x54e690u); return; }  /* 0054e7eb JB 0x54e690 */
    c->eip = 0x54e7ebu; recomp_jump(c, 0x54e7f1u); return;
}
__attribute__((noinline)) void fn_0054e7f1(X86 *RECOMP_CTX c) {
    {   /* 0054e7f1 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54e7f1u; recomp_jump(c, 0x54e7f3u); return;
}
__attribute__((noinline)) void fn_0054e7f3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0054e7f3 MOV EDX,dword ptr [ESP + 0x40] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0054e7f7 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0054e7fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0054e7fd MOV ECX,dword ptr [EDX + 0x4] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 0054e800 MOV dword ptr [ESP + 0x3c],ECX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54e804u; recomp_jump(c, 0x54e901u); return; }  /* 0054e804 JBE 0x54e901 */
    c->eip = 0x54e804u; recomp_jump(c, 0x54e80au); return;
}
__attribute__((noinline)) void fn_0054e80a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + c->r[6] * 2u);  /* 0054e80a LEA EAX,dword ptr [ESI + ESI*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0054e80d SHL EAX,0x2 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0054e810 MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = c->r[6];  /* 0054e814 MOV EAX,ESI */
    {   /* 0054e816 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0054e818 SHL EAX,0x4 */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0054e81b MOV dword ptr [ESP + 0x38],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0054e81f MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = (c->r[0] + c->r[5] * 4u);  /* 0054e823 LEA EDX,dword ptr [EAX + EBP*0x4] */
    c->r[0] = (c->r[1] + c->r[5] * 4u);  /* 0054e826 LEA EAX,dword ptr [ECX + EBP*0x4] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054e829 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[2]));  /* 0054e82d MOV dword ptr [ESP + 0x6c],EDX */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[0]));  /* 0054e831 MOV dword ptr [ESP + 0x64],EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0054e835 MOV dword ptr [ESP + 0x30],ECX */
    c->r[4] = c->r[4];  /* 0054e839 LEA ESP,dword ptr [ESP] */
    c->eip = 0x54e839u; recomp_jump(c, 0x54e840u); return;
}
__attribute__((noinline)) void fn_0054e840(X86 *RECOMP_CTX c) {
    {   /* 0054e840 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054e842 CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x54e845u; recomp_jump(c, 0x54e898u); return; }  /* 0054e845 JL 0x54e898 */
    c->eip = 0x54e845u; recomp_jump(c, 0x54e847u); return;
}
__attribute__((noinline)) void fn_0054e847(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x64u));  /* 0054e847 MOV ECX,dword ptr [ESP + 0x64] */
    c->r[0] = rd32((c->r[4] + 0x6cu));  /* 0054e84b MOV EAX,dword ptr [ESP + 0x6c] */
    c->r[2] = (c->r[6] + 0xfffffffcu);  /* 0054e84f LEA EDX,dword ptr [ESI + -0x4] */
    c->r[2] = shr32_f(c, c->r[2], 0x2u);  /* 0054e852 SHR EDX,0x2 */
    {   /* 0054e855 INC EDX */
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
    c->r[7] = c->r[2] * 4u;  /* 0054e856 LEA EDI,dword ptr [EDX*0x4] */
    c->r[1] = c->r[1];  /* 0054e85d LEA ECX,dword ptr [ECX] */
    c->eip = 0x54e85du; recomp_jump(c, 0x54e860u); return;
}
__attribute__((noinline)) void fn_0054e860(X86 *RECOMP_CTX c) {
L_0054e860: ;
    fpush_int(c, (int32_t)rd32(c->r[0]));  /* 0054e860 FILD dword ptr [EAX] */
    {   /* 0054e862 ADD EAX,0x30 */
        uint32_t a_ = c->r[0], b_ = 0x30u;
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
    {   /* 0054e865 ADD ECX,0x40 */
        uint32_t a_ = c->r[1], b_ = 0x40u;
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
    {   /* 0054e868 DEC EDX */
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
    {   /* 0054e869 FMUL float ptr [0xa20f90] */
        double v_ = (double)rdf32(0xa20f90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054e86f FSTP float ptr [ECX + -0x40] */
        wrf32((c->r[1] + 0xffffffc0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[0] + 0xffffffdcu)));  /* 0054e872 FILD dword ptr [EAX + -0x24] */
    {   /* 0054e875 FMUL float ptr [0xa20f90] */
        double v_ = (double)rdf32(0xa20f90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054e87b FSTP float ptr [ECX + -0x30] */
        wrf32((c->r[1] + 0xffffffd0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[0] + 0xffffffe8u)));  /* 0054e87e FILD dword ptr [EAX + -0x18] */
    {   /* 0054e881 FMUL float ptr [0xa20f90] */
        double v_ = (double)rdf32(0xa20f90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054e887 FSTP float ptr [ECX + -0x20] */
        wrf32((c->r[1] + 0xffffffe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32((c->r[0] + 0xfffffff4u)));  /* 0054e88a FILD dword ptr [EAX + -0xc] */
    {   /* 0054e88d FMUL float ptr [0xa20f90] */
        double v_ = (double)rdf32(0xa20f90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054e893 FSTP float ptr [ECX + -0x10] */
        wrf32((c->r[1] + 0xfffffff0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0054e860u); }  /* 0054e896 JNE 0x54e860 */
    c->eip = 0x54e896u; recomp_jump(c, 0x54e898u); return;
}
__attribute__((noinline)) void fn_0054e898(X86 *RECOMP_CTX c) {
    {   /* 0054e898 CMP EDI,ESI */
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
    if (!c->eflags_cf) { c->eip = 0x54e89au; recomp_jump(c, 0x54e8d4u); return; }  /* 0054e89a JAE 0x54e8d4 */
    c->eip = 0x54e89au; recomp_jump(c, 0x54e89cu); return;
}
__attribute__((noinline)) void fn_0054e89c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0054e89c MOV ECX,dword ptr [ESP + 0x3c] */
    c->r[0] = (c->r[3] + c->r[7]);  /* 0054e8a0 LEA EAX,dword ptr [EBX + EDI*0x1] */
    c->r[2] = (c->r[5] + c->r[0] * 4u);  /* 0054e8a3 LEA EDX,dword ptr [EBP + EAX*0x4] */
    c->r[2] = (c->r[1] + c->r[2] * 4u);  /* 0054e8a7 LEA EDX,dword ptr [ECX + EDX*0x4] */
    c->r[1] = (c->r[5] + c->r[0] * 2u);  /* 0054e8aa LEA ECX,dword ptr [EBP + EAX*0x2] */
    {   /* 0054e8ae ADD ECX,EAX */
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
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0054e8b0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = (c->r[0] + c->r[1] * 4u);  /* 0054e8b4 LEA ECX,dword ptr [EAX + ECX*0x4] */
    c->r[0] = c->r[6];  /* 0054e8b7 MOV EAX,ESI */
    {   /* 0054e8b9 SUB EAX,EDI */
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
    c->eip = 0x54e8bbu; recomp_jump(c, 0x54e8c0u); return;  /* 0054e8bb JMP 0x54e8c0 */
}
__attribute__((noinline)) void fn_0054e8c0(X86 *RECOMP_CTX c) {
L_0054e8c0: ;
    fpush_int(c, (int32_t)rd32(c->r[1]));  /* 0054e8c0 FILD dword ptr [ECX] */
    {   /* 0054e8c2 ADD ECX,0xc */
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
    {   /* 0054e8c5 ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    {   /* 0054e8c8 DEC EAX */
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
    {   /* 0054e8c9 FMUL float ptr [0xa20f90] */
        double v_ = (double)rdf32(0xa20f90u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054e8cf FSTP float ptr [EDX + -0x10] */
        wrf32((c->r[2] + 0xfffffff0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0054e8c0u); }  /* 0054e8d2 JNE 0x54e8c0 */
    c->eip = 0x54e8d2u; recomp_jump(c, 0x54e8d4u); return;
}
__attribute__((noinline)) void fn_0054e8d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0054e8d4 MOV ECX,dword ptr [ESP + 0x38] */
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 0054e8d8 MOV EDX,dword ptr [ESP + 0x64] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0054e8dc MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0054e8e0 ADD EDX,ECX */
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
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 0054e8e2 MOV ECX,dword ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[2]));  /* 0054e8e6 MOV dword ptr [ESP + 0x64],EDX */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0054e8ea MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0054e8ee ADD ECX,EDX */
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
    {   /* 0054e8f0 ADD EBX,ESI */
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
    {   /* 0054e8f2 DEC EAX */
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
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[1]));  /* 0054e8f3 MOV dword ptr [ESP + 0x6c],ECX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0054e8f7 MOV dword ptr [ESP + 0x30],EAX */
    if (!c->eflags_zf) { c->eip = 0x54e8fbu; recomp_jump(c, 0x54e840u); return; }  /* 0054e8fb JNE 0x54e840 */
    c->eip = 0x54e8fbu; recomp_jump(c, 0x54e901u); return;
}
__attribute__((noinline)) void fn_0054e901(X86 *RECOMP_CTX c) {
    {   /* 0054e901 INC EBP */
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
    {   /* 0054e902 CMP EBP,0x3 */
        uint32_t a_ = c->r[5], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x54e905u; recomp_jump(c, 0x54e7f3u); return; }  /* 0054e905 JB 0x54e7f3 */
    c->eip = 0x54e905u; recomp_jump(c, 0x54e90bu); return;
}
__attribute__((noinline)) void fn_0054e90b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0054e90b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0054e90f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e910 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e915u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54e910u; recomp_jump(c, 0x54e915u); return;
}
__attribute__((noinline)) void fn_0054e915(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0054e915 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 0054e919 ADD ESP,0x4 */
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
    {   /* 0054e91c PUSH 0xacfc38 */
        uint32_t v_ = 0xacfc38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e921 PUSH 0x3f000000 */
        uint32_t v_ = 0x3f000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e926 PUSH 0x437f0000 */
        uint32_t v_ = 0x437f0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e92b PUSH 0xc37f0000 */
        uint32_t v_ = 0xc37f0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0054e930 MOV ECX,EBX */
    {   /* 0054e932 CALL 0x5418f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e937u);
        recomp_call(c, 0x5418f0u);
    }
    c->eip = 0x54e932u; recomp_jump(c, 0x54e937u); return;
}
__attribute__((noinline)) void fn_0054e937(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x68u));  /* 0054e937 MOV EBP,dword ptr [ESP + 0x68] */
    c->r[6] = rd32(c->r[5]);  /* 0054e93b MOV ESI,dword ptr [EBP] */
    c->r[7] = c->r[0];  /* 0054e93e MOV EDI,EAX */
    {   /* 0054e940 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54e942u; recomp_jump(c, 0x54e973u); return; }  /* 0054e942 JE 0x54e973 */
    c->eip = 0x54e942u; recomp_jump(c, 0x54e944u); return;
}
__attribute__((noinline)) void fn_0054e944(X86 *RECOMP_CTX c) {
    {   /* 0054e944 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e946u; recomp_jump(c, 0x54e962u); return; }  /* 0054e946 JE 0x54e962 */
    c->eip = 0x54e946u; recomp_jump(c, 0x54e948u); return;
}
__attribute__((noinline)) void fn_0054e948(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0054e948 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0054e94b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e94c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x54e952u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e94cu; recomp_jump(c, 0x54e952u); return;
}
__attribute__((noinline)) void fn_0054e952(X86 *RECOMP_CTX c) {
    {   /* 0054e952 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e954u; recomp_jump(c, 0x54e962u); return; }  /* 0054e954 JNE 0x54e962 */
    c->eip = 0x54e954u; recomp_jump(c, 0x54e956u); return;
}
__attribute__((noinline)) void fn_0054e956(X86 *RECOMP_CTX c) {
    {   /* 0054e956 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e958u; recomp_jump(c, 0x54e962u); return; }  /* 0054e958 JE 0x54e962 */
    c->eip = 0x54e958u; recomp_jump(c, 0x54e95au); return;
}
__attribute__((noinline)) void fn_0054e95a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0054e95a MOV EDX,dword ptr [ESI] */
    {   /* 0054e95c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054e95e MOV ECX,ESI */
    {   /* 0054e960 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e962u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e960u; recomp_jump(c, 0x54e962u); return;
}
__attribute__((noinline)) void fn_0054e962(X86 *RECOMP_CTX c) {
    {   /* 0054e962 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[5], (uint32_t)(c->r[7]));  /* 0054e964 MOV dword ptr [EBP],EDI */
    if (c->eflags_zf) { c->eip = 0x54e967u; recomp_jump(c, 0x54e973u); return; }  /* 0054e967 JE 0x54e973 */
    c->eip = 0x54e967u; recomp_jump(c, 0x54e969u); return;
}
__attribute__((noinline)) void fn_0054e969(X86 *RECOMP_CTX c) {
    {   /* 0054e969 ADD EDI,0x4 */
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
    {   /* 0054e96c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e96d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x54e973u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e96du; recomp_jump(c, 0x54e973u); return;
}
__attribute__((noinline)) void fn_0054e973(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0054e973 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0054e976 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(0xffffffffu));  /* 0054e977 MOV dword ptr [ESP + 0x60],0xffffffff */
    {   /* 0054e97f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x54e985u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e97fu; recomp_jump(c, 0x54e985u); return;
}
__attribute__((noinline)) void fn_0054e985(X86 *RECOMP_CTX c) {
    {   /* 0054e985 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e987u; recomp_jump(c, 0x54e991u); return; }  /* 0054e987 JNE 0x54e991 */
    c->eip = 0x54e987u; recomp_jump(c, 0x54e989u); return;
}
__attribute__((noinline)) void fn_0054e989(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0054e989 MOV EDX,dword ptr [EBX] */
    {   /* 0054e98b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0054e98d MOV ECX,EBX */
    {   /* 0054e98f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54e991u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54e98fu; recomp_jump(c, 0x54e991u); return;
}
__attribute__((noinline)) void fn_0054e991(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 0054e991 MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 0054e995 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054e996 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054e997 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0054e998 MOV AL,0x1 */
    {   /* 0054e99a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054e99b MOV dword ptr FS:[0x0],ECX */
    {   /* 0054e9a2 ADD ESP,0x50 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0054e9a5 RET 0xc */
}
__attribute__((noinline)) void fn_0054e9b0(X86 *RECOMP_CTX c) {
    {   /* 0054e9b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0054e9b1 MOV EDI,ECX */
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 0054e9b3 MOV EDX,dword ptr [EDI + 0xc] */
    {   /* 0054e9b6 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54e9b8u; recomp_jump(c, 0x54e9e4u); return; }  /* 0054e9b8 JE 0x54e9e4 */
    c->eip = 0x54e9b8u; recomp_jump(c, 0x54e9bau); return;
}
__attribute__((noinline)) void fn_0054e9ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0054e9ba MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0054e9bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e9bfu; recomp_jump(c, 0x54e9f9u); return; }  /* 0054e9bf JNE 0x54e9f9 */
    c->eip = 0x54e9bfu; recomp_jump(c, 0x54e9c1u); return;
}
__attribute__((noinline)) void fn_0054e9c1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + 0x4u))) & 0xffffu);  /* 0054e9c1 MOV AX,word ptr [EDX + 0x4] */
    {   /* 0054e9c5 CMP AX,0xffff */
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
    if (!c->eflags_zf) { c->eip = 0x54e9c9u; recomp_jump(c, 0x54e9ddu); return; }  /* 0054e9c9 JNE 0x54e9dd */
    c->eip = 0x54e9c9u; recomp_jump(c, 0x54e9cbu); return;
}
__attribute__((noinline)) void fn_0054e9cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[2]);  /* 0054e9cb MOV EAX,dword ptr [EDX] */
    {   /* 0054e9cd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x1u);  /* 0054e9ce LEA ESI,dword ptr [EAX + 0x1] */
    c->eip = 0x54e9ceu; recomp_jump(c, 0x54e9d1u); return;
}
__attribute__((noinline)) void fn_0054e9d1(X86 *RECOMP_CTX c) {
L_0054e9d1: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0054e9d1 MOV CL,byte ptr [EAX] */
    {   /* 0054e9d3 INC EAX */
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
    {   /* 0054e9d4 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0054e9d1u); }  /* 0054e9d6 JNE 0x54e9d1 */
    c->eip = 0x54e9d6u; recomp_jump(c, 0x54e9d8u); return;
}
__attribute__((noinline)) void fn_0054e9d8(X86 *RECOMP_CTX c) {
    {   /* 0054e9d8 SUB EAX,ESI */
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
    {   /* 0054e9da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x54e9dbu; recomp_jump(c, 0x54e9e0u); return;  /* 0054e9db JMP 0x54e9e0 */
}
__attribute__((noinline)) void fn_0054e9dd(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0054e9dd MOVZX EAX,AX */
    c->eip = 0x54e9ddu; recomp_jump(c, 0x54e9e0u); return;
}
__attribute__((noinline)) void fn_0054e9e0(X86 *RECOMP_CTX c) {
    {   /* 0054e9e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54e9e2u; recomp_jump(c, 0x54e9e8u); return; }  /* 0054e9e2 JNE 0x54e9e8 */
    c->eip = 0x54e9e2u; recomp_jump(c, 0x54e9e4u); return;
}
__attribute__((noinline)) void fn_0054e9e4(X86 *RECOMP_CTX c) {
    {   /* 0054e9e4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054e9e6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e9e7 RET */
}
__attribute__((noinline)) void fn_0054e9e8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[2]);  /* 0054e9e8 MOV EDX,dword ptr [EDX] */
    {   /* 0054e9ea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054e9eb CALL 0x54e0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54e9f0u);
        recomp_call(c, 0x54e0a0u);
    }
    c->eip = 0x54e9ebu; recomp_jump(c, 0x54e9f0u); return;
}
__attribute__((noinline)) void fn_0054e9f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0054e9f0 MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 0054e9f3 ADD ESP,0x4 */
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0054e9f6 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x54e9f6u; recomp_jump(c, 0x54e9f9u); return;
}
__attribute__((noinline)) void fn_0054e9f9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0054e9f9 MOV AL,0x1 */
    {   /* 0054e9fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054e9fc RET */
}
__attribute__((noinline)) void fn_0054ea00(X86 *RECOMP_CTX c) {
    {   /* 0054ea00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ea02 PUSH 0x97fed8 */
        uint32_t v_ = 0x97fed8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054ea07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054ea0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054ea0e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054ea15 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ea16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054ea17 MOV ESI,ECX */
    {   /* 0054ea19 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0054ea1a MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa20ef0u));  /* 0054ea1e MOV dword ptr [ESI],0xa20ef0 */
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0054ea24 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 0054ea27 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0054ea29 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x54ea31u; recomp_jump(c, 0x54ea43u); return; }  /* 0054ea31 JE 0x54ea43 */
    c->eip = 0x54ea31u; recomp_jump(c, 0x54ea33u); return;
}
__attribute__((noinline)) void fn_0054ea33(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0054ea33 MOV ECX,EDI */
    {   /* 0054ea35 CALL 0x54e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ea3au);
        recomp_call(c, 0x54e190u);
    }
    c->eip = 0x54ea35u; recomp_jump(c, 0x54ea3au); return;
}
__attribute__((noinline)) void fn_0054ea3a(X86 *RECOMP_CTX c) {
    {   /* 0054ea3a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ea3b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ea40u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54ea3bu; recomp_jump(c, 0x54ea40u); return;
}
__attribute__((noinline)) void fn_0054ea40(X86 *RECOMP_CTX c) {
    {   /* 0054ea40 ADD ESP,0x4 */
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
    c->eip = 0x54ea40u; recomp_jump(c, 0x54ea43u); return;
}
__attribute__((noinline)) void fn_0054ea43(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 0054ea43 MOV EDI,dword ptr [ESI + 0xc] */
    {   /* 0054ea46 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54ea48u; recomp_jump(c, 0x54ea5au); return; }  /* 0054ea48 JE 0x54ea5a */
    c->eip = 0x54ea48u; recomp_jump(c, 0x54ea4au); return;
}
__attribute__((noinline)) void fn_0054ea4a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0054ea4a MOV ECX,EDI */
    {   /* 0054ea4c CALL 0x54e340 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ea51u);
        recomp_call(c, 0x54e340u);
    }
    c->eip = 0x54ea4cu; recomp_jump(c, 0x54ea51u); return;
}
__attribute__((noinline)) void fn_0054ea51(X86 *RECOMP_CTX c) {
    {   /* 0054ea51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ea52 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ea57u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54ea52u; recomp_jump(c, 0x54ea57u); return;
}
__attribute__((noinline)) void fn_0054ea57(X86 *RECOMP_CTX c) {
    {   /* 0054ea57 ADD ESP,0x4 */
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
    c->eip = 0x54ea57u; recomp_jump(c, 0x54ea5au); return;
}
__attribute__((noinline)) void fn_0054ea5a(X86 *RECOMP_CTX c) {
    {   /* 0054ea5a PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 0054ea5f MOV dword ptr [ESI],0x9fba10 */
    {   /* 0054ea65 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x54ea6bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54ea65u; recomp_jump(c, 0x54ea6bu); return;
}
__attribute__((noinline)) void fn_0054ea6b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0054ea6b MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0054ea6f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054ea70 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054ea71 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054ea78 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054ea7b RET */
}
__attribute__((noinline)) void fn_0054ea80(X86 *RECOMP_CTX c) {
    {   /* 0054ea80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ea82 PUSH 0x97ff5b */
        uint32_t v_ = 0x97ff5bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054ea87 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054ea8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054ea8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054ea95 SUB ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    {   /* 0054ea98 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ea99 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ea9a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054ea9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054ea9d MOV ESI,ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 0054ea9f MOV dword ptr [ESP + 0xc],EBX */
    {   /* 0054eaa3 CMP dword ptr [ESI + 0x8],EBX */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x54eaa6u; recomp_jump(c, 0x54ef98u); return; }  /* 0054eaa6 JNE 0x54ef98 */
    c->eip = 0x54eaa6u; recomp_jump(c, 0x54eaacu); return;
}
__attribute__((noinline)) void fn_0054eaac(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x4cu));  /* 0054eaac MOV EBP,dword ptr [ESP + 0x4c] */
    {   /* 0054eab0 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54eab2u; recomp_jump(c, 0x54ef98u); return; }  /* 0054eab2 JE 0x54ef98 */
    c->eip = 0x54eab2u; recomp_jump(c, 0x54eab8u); return;
}
__attribute__((noinline)) void fn_0054eab8(X86 *RECOMP_CTX c) {
    {   /* 0054eab8 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054eaba CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eabfu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54eabau; recomp_jump(c, 0x54eabfu); return;
}
__attribute__((noinline)) void fn_0054eabf(X86 *RECOMP_CTX c) {
    {   /* 0054eabf ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[0]));  /* 0054eac2 MOV dword ptr [ESP + 0x4c],EAX */
    {   /* 0054eac6 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0054eac8 MOV dword ptr [ESP + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x54eaccu; recomp_jump(c, 0x54ead7u); return; }  /* 0054eacc JE 0x54ead7 */
    c->eip = 0x54eaccu; recomp_jump(c, 0x54eaceu); return;
}
__attribute__((noinline)) void fn_0054eace(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0054eace MOV ECX,EAX */
    {   /* 0054ead0 CALL 0x54bc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ead5u);
        recomp_call(c, 0x54bc20u);
    }
    c->eip = 0x54ead0u; recomp_jump(c, 0x54ead5u); return;
}
__attribute__((noinline)) void fn_0054ead5(X86 *RECOMP_CTX c) {
    c->eip = 0x54ead5u; recomp_jump(c, 0x54ead9u); return;  /* 0054ead5 JMP 0x54ead9 */
}
__attribute__((noinline)) void fn_0054ead7(X86 *RECOMP_CTX c) {
    {   /* 0054ead7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54ead7u; recomp_jump(c, 0x54ead9u); return;
}
__attribute__((noinline)) void fn_0054ead9(X86 *RECOMP_CTX c) {
    {   /* 0054ead9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054eada PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 0054eadc MOV dword ptr [ESP + 0x4c],0xffffffff */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054eae4 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0054eae7 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eaecu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54eae7u; recomp_jump(c, 0x54eaecu); return;
}
__attribute__((noinline)) void fn_0054eaec(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0054eaec MOV EDI,EAX */
    {   /* 0054eaee ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[7]));  /* 0054eaf1 MOV dword ptr [ESP + 0x50],EDI */
    {   /* 0054eaf5 CMP EDI,EBX */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(0x1u));  /* 0054eaf7 MOV dword ptr [ESP + 0x48],0x1 */
    if (c->eflags_zf) { c->eip = 0x54eaffu; recomp_jump(c, 0x54eb13u); return; }  /* 0054eaff JE 0x54eb13 */
    c->eip = 0x54eaffu; recomp_jump(c, 0x54eb01u); return;
}
__attribute__((noinline)) void fn_0054eb01(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0054eb01 MOV ECX,EDI */
    {   /* 0054eb03 CALL 0x73f560 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eb08u);
        recomp_call(c, 0x73f560u);
    }
    c->eip = 0x54eb03u; recomp_jump(c, 0x54eb08u); return;
}
__attribute__((noinline)) void fn_0054eb08(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0xa20e94u));  /* 0054eb08 MOV dword ptr [EDI],0xa20e94 */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[6]));  /* 0054eb0e MOV dword ptr [EDI + 0xc],ESI */
    c->eip = 0x54eb11u; recomp_jump(c, 0x54eb15u); return;  /* 0054eb11 JMP 0x54eb15 */
}
__attribute__((noinline)) void fn_0054eb13(X86 *RECOMP_CTX c) {
    {   /* 0054eb13 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54eb13u; recomp_jump(c, 0x54eb15u); return;
}
__attribute__((noinline)) void fn_0054eb15(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054eb15 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0054eb18 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054eb19 ADD ECX,0x20 */
        uint32_t a_ = c->r[1], b_ = 0x20u;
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 0054eb1c MOV dword ptr [ESP + 0x4c],0xffffffff */
    {   /* 0054eb24 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eb29u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x54eb24u; recomp_jump(c, 0x54eb29u); return;
}
__attribute__((noinline)) void fn_0054eb29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054eb29 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0054eb2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054eb2d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054eb2e CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eb33u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x54eb2eu; recomp_jump(c, 0x54eb33u); return;
}
__attribute__((noinline)) void fn_0054eb33(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x54u));  /* 0054eb33 MOV EDI,dword ptr [ESP + 0x54] */
    {   /* 0054eb37 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54eb39u; recomp_jump(c, 0x54ec77u); return; }  /* 0054eb39 JE 0x54ec77 */
    c->eip = 0x54eb39u; recomp_jump(c, 0x54eb3fu); return;
}
__attribute__((noinline)) void fn_0054eb3f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0054eb3f MOV dword ptr [ESP + 0x18],EBX */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[3]));  /* 0054eb43 MOV word ptr [ESP + 0x1c],BX */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[3]));  /* 0054eb48 MOV word ptr [ESP + 0x1e],BX */
    c->r[1] = (c->r[4] + 0x10u);  /* 0054eb4d LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x2u));  /* 0054eb51 MOV dword ptr [ESP + 0x48],0x2 */
    {   /* 0054eb59 CALL 0x439fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eb5eu);
        recomp_call(c, 0x439fc0u);
    }
    c->eip = 0x54eb59u; recomp_jump(c, 0x54eb5eu); return;
}
__attribute__((noinline)) void fn_0054eb5e(X86 *RECOMP_CTX c) {
    {   /* 0054eb5e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054eb5f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0054eb60 LEA ECX,dword ptr [ESP + 0x18] */
    wr8((c->r[4] + 0x50u), (uint8_t)(0x3u));  /* 0054eb64 MOV byte ptr [ESP + 0x50],0x3 */
    {   /* 0054eb69 CALL 0x43a2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eb6eu);
        recomp_call(c, 0x43a2e0u);
    }
    c->eip = 0x54eb69u; recomp_jump(c, 0x54eb6eu); return;
}
__attribute__((noinline)) void fn_0054eb6e(X86 *RECOMP_CTX c) {
    {   /* 0054eb6e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54eb70u; recomp_jump(c, 0x54ecefu); return; }  /* 0054eb70 JE 0x54ecef */
    c->eip = 0x54eb70u; recomp_jump(c, 0x54eb76u); return;
}
__attribute__((noinline)) void fn_0054eb76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054eb76 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0054eb7a CMP dword ptr [EAX + 0x210],0x1 */
        uint32_t ad_ = (c->r[0] + 0x210u);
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
    if (!c->eflags_zf) { c->eip = 0x54eb81u; recomp_jump(c, 0x54ecabu); return; }  /* 0054eb81 JNE 0x54ecab */
    c->eip = 0x54eb81u; recomp_jump(c, 0x54eb87u); return;
}
__attribute__((noinline)) void fn_0054eb87(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x208u));  /* 0054eb87 MOV EAX,dword ptr [EAX + 0x208] */
    c->r[0] = rd32(c->r[0]);  /* 0054eb8d MOV EAX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054eb8f MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0054eb92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054eb93 ADD ECX,0xc */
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
    {   /* 0054eb96 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eb9bu);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x54eb96u; recomp_jump(c, 0x54eb9bu); return;
}
__attribute__((noinline)) void fn_0054eb9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054eb9b MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0054eb9e MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0054eba1 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54eba3u; recomp_jump(c, 0x54ec58u); return; }  /* 0054eba3 JE 0x54ec58 */
    c->eip = 0x54eba3u; recomp_jump(c, 0x54eba9u); return;
}
__attribute__((noinline)) void fn_0054eba9(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)(rd16((c->r[1] + 0x20au)));  /* 0054eba9 MOVZX EBP,word ptr [ECX + 0x20a] */
    {   /* 0054ebb0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054ebb2 CMP EBP,EBX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54ebb4u; recomp_jump(c, 0x54ebfdu); return; }  /* 0054ebb4 JBE 0x54ebfd */
    c->eip = 0x54ebb4u; recomp_jump(c, 0x54ebb6u); return;
}
__attribute__((noinline)) void fn_0054ebb6(X86 *RECOMP_CTX c) {
    c->eip = 0x54ebb6u; recomp_jump(c, 0x54ebc0u); return;  /* 0054ebb6 JMP 0x54ebc0 */
}
__attribute__((noinline)) void fn_0054ebc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0054ebc0 MOV EAX,dword ptr [EAX + 0xc] */
    c->r[1] = (uint32_t)(rd16((c->r[0] + 0x20au)));  /* 0054ebc3 MOVZX ECX,word ptr [EAX + 0x20a] */
    {   /* 0054ebca CMP ECX,EDI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54ebccu; recomp_jump(c, 0x54ebe2u); return; }  /* 0054ebcc JBE 0x54ebe2 */
    c->eip = 0x54ebccu; recomp_jump(c, 0x54ebceu); return;
}
__attribute__((noinline)) void fn_0054ebce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x204u));  /* 0054ebce MOV EDX,dword ptr [EAX + 0x204] */
    c->r[1] = rd32((c->r[2] + c->r[7] * 4u));  /* 0054ebd4 MOV ECX,dword ptr [EDX + EDI*0x4] */
    {   /* 0054ebd7 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54ebd9u; recomp_jump(c, 0x54ebe2u); return; }  /* 0054ebd9 JE 0x54ebe2 */
    c->eip = 0x54ebd9u; recomp_jump(c, 0x54ebdbu); return;
}
__attribute__((noinline)) void fn_0054ebdb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0054ebdb MOV EAX,dword ptr [ECX] */
    {   /* 0054ebdd CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x54ebe0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54ebddu; recomp_jump(c, 0x54ebe0u); return;
}
__attribute__((noinline)) void fn_0054ebe0(X86 *RECOMP_CTX c) {
    c->eip = 0x54ebe0u; recomp_jump(c, 0x54ebe4u); return;  /* 0054ebe0 JMP 0x54ebe4 */
}
__attribute__((noinline)) void fn_0054ebe2(X86 *RECOMP_CTX c) {
    {   /* 0054ebe2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54ebe2u; recomp_jump(c, 0x54ebe4u); return;
}
__attribute__((noinline)) void fn_0054ebe4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054ebe4 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0054ebe7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ebe8 ADD ECX,0x10 */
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
    {   /* 0054ebeb CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ebf0u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x54ebebu; recomp_jump(c, 0x54ebf0u); return;
}
__attribute__((noinline)) void fn_0054ebf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054ebf0 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0054ebf3 CMP dword ptr [EAX + 0x10],EBX */
        uint32_t ad_ = (c->r[0] + 0x10u);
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
    if (!c->eflags_zf) { c->eip = 0x54ebf6u; recomp_jump(c, 0x54ebfdu); return; }  /* 0054ebf6 JNE 0x54ebfd */
    c->eip = 0x54ebf6u; recomp_jump(c, 0x54ebf8u); return;
}
__attribute__((noinline)) void fn_0054ebf8(X86 *RECOMP_CTX c) {
    {   /* 0054ebf8 INC EDI */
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
    {   /* 0054ebf9 CMP EDI,EBP */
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
    if (c->eflags_cf) { c->eip = 0x54ebfbu; recomp_jump(c, 0x54ebc0u); return; }  /* 0054ebfb JB 0x54ebc0 */
    c->eip = 0x54ebfbu; recomp_jump(c, 0x54ebfdu); return;
}
__attribute__((noinline)) void fn_0054ebfd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054ebfd MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0054ec00 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0054ec03 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54ec05u; recomp_jump(c, 0x54ec58u); return; }  /* 0054ec05 JE 0x54ec58 */
    c->eip = 0x54ec05u; recomp_jump(c, 0x54ec07u); return;
}
__attribute__((noinline)) void fn_0054ec07(X86 *RECOMP_CTX c) {
    {   /* 0054ec07 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x54u);  /* 0054ec09 LEA EDX,dword ptr [ESP + 0x54] */
    {   /* 0054ec0d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ec0e CALL 0x6fe270 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ec13u);
        recomp_call(c, 0x6fe270u);
    }
    c->eip = 0x54ec0eu; recomp_jump(c, 0x54ec13u); return;
}
__attribute__((noinline)) void fn_0054ec13(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x50u);  /* 0054ec13 LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0054ec17 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ec1cu);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x54ec17u; recomp_jump(c, 0x54ec1cu); return;
}
__attribute__((noinline)) void fn_0054ec1c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054ec1c MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0054ec1f MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0054ec22 CALL 0x6f20f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ec27u);
        recomp_call(c, 0x6f20f0u);
    }
    c->eip = 0x54ec22u; recomp_jump(c, 0x54ec27u); return;
}
__attribute__((noinline)) void fn_0054ec27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054ec27 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[1] + 0x10u));  /* 0054ec2a MOV ECX,dword ptr [ECX + 0x10] */
    {   /* 0054ec2d CALL 0x6f1cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ec32u);
        recomp_call(c, 0x6f1cc0u);
    }
    c->eip = 0x54ec2du; recomp_jump(c, 0x54ec32u); return;
}
__attribute__((noinline)) void fn_0054ec32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054ec32 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0054ec35 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0054ec38 CMP dword ptr [ECX + 0x20c],EBX */
        uint32_t ad_ = (c->r[1] + 0x20cu);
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
    if (c->eflags_zf) { c->eip = 0x54ec3eu; recomp_jump(c, 0x54ec4bu); return; }  /* 0054ec3e JE 0x54ec4b */
    c->eip = 0x54ec3eu; recomp_jump(c, 0x54ec40u); return;
}
__attribute__((noinline)) void fn_0054ec40(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0054ec40 MOV EAX,ECX */
    c->r[1] = rd32((c->r[0] + 0x20cu));  /* 0054ec42 MOV ECX,dword ptr [EAX + 0x20c] */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[0]));  /* 0054ec48 MOV dword ptr [ECX + 0x10],EAX */
    c->eip = 0x54ec48u; recomp_jump(c, 0x54ec4bu); return;
}
__attribute__((noinline)) void fn_0054ec4b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0054ec4b MOV EDX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[2] + 0x10u));  /* 0054ec4e MOV EAX,dword ptr [EDX + 0x10] */
    {   /* 0054ec51 OR byte ptr [EAX + 0x100],0x2 */
        uint32_t ad_ = (c->r[0] + 0x100u);
        uint32_t r_ = (rd8(ad_) | 0x2u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54ec51u; recomp_jump(c, 0x54ec58u); return;
}
__attribute__((noinline)) void fn_0054ec58(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0054ec58 LEA ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x48u), (uint8_t)(0x2u));  /* 0054ec5c MOV byte ptr [ESP + 0x48],0x2 */
    {   /* 0054ec61 CALL 0x439ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ec66u);
        recomp_call(c, 0x439ff0u);
    }
    c->eip = 0x54ec61u; recomp_jump(c, 0x54ec66u); return;
}
__attribute__((noinline)) void fn_0054ec66(X86 *RECOMP_CTX c) {
    {   /* 0054ec66 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 0054ec67 MOV dword ptr [ESP + 0x4c],0xffffffff */
    {   /* 0054ec6f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ec74u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54ec6fu; recomp_jump(c, 0x54ec74u); return;
}
__attribute__((noinline)) void fn_0054ec74(X86 *RECOMP_CTX c) {
    {   /* 0054ec74 ADD ESP,0x4 */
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
    c->eip = 0x54ec74u; recomp_jump(c, 0x54ec77u); return;
}
__attribute__((noinline)) void fn_0054ec77(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x58u));  /* 0054ec77 MOV EDI,dword ptr [ESP + 0x58] */
    {   /* 0054ec7b CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54ec7du; recomp_jump(c, 0x54ef37u); return; }  /* 0054ec7d JE 0x54ef37 */
    c->eip = 0x54ec7du; recomp_jump(c, 0x54ec83u); return;
}
__attribute__((noinline)) void fn_0054ec83(X86 *RECOMP_CTX c) {
    {   /* 0054ec83 PUSH 0xa0 */
        uint32_t v_ = 0xa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ec88 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ec8du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54ec88u; recomp_jump(c, 0x54ec8du); return;
}
__attribute__((noinline)) void fn_0054ec8d(X86 *RECOMP_CTX c) {
    {   /* 0054ec8d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 0054ec90 MOV dword ptr [ESP + 0x50],EAX */
    {   /* 0054ec94 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 0054ec96 MOV dword ptr [ESP + 0x48],0x4 */
    if (c->eflags_zf) { c->eip = 0x54ec9eu; recomp_jump(c, 0x54ed16u); return; }  /* 0054ec9e JE 0x54ed16 */
    c->eip = 0x54ec9eu; recomp_jump(c, 0x54eca0u); return;
}
__attribute__((noinline)) void fn_0054eca0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0054eca0 MOV ECX,EAX */
    {   /* 0054eca2 CALL 0x54cd50 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eca7u);
        recomp_call(c, 0x54cd50u);
    }
    c->eip = 0x54eca2u; recomp_jump(c, 0x54eca7u); return;
}
__attribute__((noinline)) void fn_0054eca7(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0054eca7 MOV EBP,EAX */
    c->eip = 0x54eca9u; recomp_jump(c, 0x54ed18u); return;  /* 0054eca9 JMP 0x54ed18 */
}
__attribute__((noinline)) void fn_0054ecab(X86 *RECOMP_CTX c) {
    {   /* 0054ecab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ecac PUSH 0xa21050 */
        uint32_t v_ = 0xa21050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ecb1 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ecb6u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x54ecb1u; recomp_jump(c, 0x54ecb6u); return;
}
__attribute__((noinline)) void fn_0054ecb6(X86 *RECOMP_CTX c) {
    {   /* 0054ecb6 ADD ESP,0x8 */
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
    c->r[1] = (c->r[4] + 0x10u);  /* 0054ecb9 LEA ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x48u), (uint8_t)(0x2u));  /* 0054ecbd MOV byte ptr [ESP + 0x48],0x2 */
    {   /* 0054ecc2 CALL 0x439ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ecc7u);
        recomp_call(c, 0x439ff0u);
    }
    c->eip = 0x54ecc2u; recomp_jump(c, 0x54ecc7u); return;
}
__attribute__((noinline)) void fn_0054ecc7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 0054ecc7 LEA ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x48u), (uint32_t)(0xffffffffu));  /* 0054eccb MOV dword ptr [ESP + 0x48],0xffffffff */
    {   /* 0054ecd3 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ecd8u);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x54ecd3u; recomp_jump(c, 0x54ecd8u); return;
}
__attribute__((noinline)) void fn_0054ecd8(X86 *RECOMP_CTX c) {
    {   /* 0054ecd8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054ecd9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054ecda POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054ecdb XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054ecdd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0054ecde MOV ECX,dword ptr [ESP + 0x30] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054ece2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054ece9 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054ecec RET 0x10 */
}
__attribute__((noinline)) void fn_0054ecef(X86 *RECOMP_CTX c) {
    {   /* 0054ecef PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ecf0 PUSH 0xa21018 */
        uint32_t v_ = 0xa21018u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ecf5 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ecfau);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x54ecf5u; recomp_jump(c, 0x54ecfau); return;
}
__attribute__((noinline)) void fn_0054ecfa(X86 *RECOMP_CTX c) {
    {   /* 0054ecfa ADD ESP,0x8 */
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
    c->r[1] = (c->r[4] + 0x10u);  /* 0054ecfd LEA ECX,dword ptr [ESP + 0x10] */
    wr8((c->r[4] + 0x48u), (uint8_t)(0x2u));  /* 0054ed01 MOV byte ptr [ESP + 0x48],0x2 */
    {   /* 0054ed06 CALL 0x439ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ed0bu);
        recomp_call(c, 0x439ff0u);
    }
    c->eip = 0x54ed06u; recomp_jump(c, 0x54ed0bu); return;
}
__attribute__((noinline)) void fn_0054ed0b(X86 *RECOMP_CTX c) {
    {   /* 0054ed0b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ed0c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ed11u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54ed0cu; recomp_jump(c, 0x54ed11u); return;
}
__attribute__((noinline)) void fn_0054ed11(X86 *RECOMP_CTX c) {
    {   /* 0054ed11 ADD ESP,0x4 */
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
    c->eip = 0x54ed14u; recomp_jump(c, 0x54ecd8u); return;  /* 0054ed14 JMP 0x54ecd8 */
}
__attribute__((noinline)) void fn_0054ed16(X86 *RECOMP_CTX c) {
    {   /* 0054ed16 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54ed16u; recomp_jump(c, 0x54ed18u); return;
}
__attribute__((noinline)) void fn_0054ed18(X86 *RECOMP_CTX c) {
    {   /* 0054ed18 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 0054ed19 LEA ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 0054ed1d MOV dword ptr [ESP + 0x4c],0xffffffff */
    {   /* 0054ed25 CALL 0x414050 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ed2au);
        recomp_call(c, 0x414050u);
    }
    c->eip = 0x54ed25u; recomp_jump(c, 0x54ed2au); return;
}
__attribute__((noinline)) void fn_0054ed2a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x24u);  /* 0054ed2a LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0054ed2e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ed2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x50u), (uint32_t)(0x5u));  /* 0054ed30 MOV dword ptr [ESP + 0x50],0x5 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0054ed38 MOV dword ptr [ESP + 0x18],0x1 */
    {   /* 0054ed40 CALL 0x95c350 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ed45u);
        recomp_call(c, 0x95c350u);
    }
    c->eip = 0x54ed40u; recomp_jump(c, 0x54ed45u); return;
}
__attribute__((noinline)) void fn_0054ed45(X86 *RECOMP_CTX c) {
    {   /* 0054ed45 ADD ESP,0x8 */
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
    {   /* 0054ed48 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54ed4au; recomp_jump(c, 0x54ed6eu); return; }  /* 0054ed4a JE 0x54ed6e */
    c->eip = 0x54ed4au; recomp_jump(c, 0x54ed4cu); return;
}
__attribute__((noinline)) void fn_0054ed4c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054ed4c MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 0054ed4f MOV EAX,dword ptr [ECX + 0x10] */
    c->r[0] = rd32((c->r[0] + 0x208u));  /* 0054ed52 MOV EAX,dword ptr [EAX + 0x208] */
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 0054ed58 MOV DI,word ptr [EAX + 0x8] */
    c->r[1] = c->r[5];  /* 0054ed5c MOV ECX,EBP */
    {   /* 0054ed5e CALL 0x54bbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ed63u);
        recomp_call(c, 0x54bbb0u);
    }
    c->eip = 0x54ed5eu; recomp_jump(c, 0x54ed63u); return;
}
__attribute__((noinline)) void fn_0054ed63(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[7]);  /* 0054ed63 MOVZX EDX,DI */
    {   /* 0054ed66 CMP EDX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x54ed68u; recomp_jump(c, 0x54ed6eu); return; }  /* 0054ed68 JNE 0x54ed6e */
    c->eip = 0x54ed68u; recomp_jump(c, 0x54ed6au); return;
}
__attribute__((noinline)) void fn_0054ed6a(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0054ed6a MOV BL,0x1 */
    c->eip = 0x54ed6cu; recomp_jump(c, 0x54ed70u); return;  /* 0054ed6c JMP 0x54ed70 */
}
__attribute__((noinline)) void fn_0054ed6e(X86 *RECOMP_CTX c) {
    {   /* 0054ed6e XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54ed6eu; recomp_jump(c, 0x54ed70u); return;
}
__attribute__((noinline)) void fn_0054ed70(X86 *RECOMP_CTX c) {
    {   /* 0054ed70 OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0054ed73 LEA ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 0054ed77 MOV dword ptr [ESP + 0x48],EDI */
    {   /* 0054ed7b CALL 0x935310 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ed80u);
        recomp_call(c, 0x935310u);
    }
    c->eip = 0x54ed7bu; recomp_jump(c, 0x54ed80u); return;
}
__attribute__((noinline)) void fn_0054ed80(X86 *RECOMP_CTX c) {
    {   /* 0054ed80 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54ed82u; recomp_jump(c, 0x54ef21u); return; }  /* 0054ed82 JE 0x54ef21 */
    c->eip = 0x54ed82u; recomp_jump(c, 0x54ed88u); return;
}
__attribute__((noinline)) void fn_0054ed88(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x5cu))) & 0xffu);  /* 0054ed88 MOV AL,byte ptr [ESP + 0x5c] */
    {   /* 0054ed8c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54ed8eu; recomp_jump(c, 0x54edcbu); return; }  /* 0054ed8e JE 0x54edcb */
    c->eip = 0x54ed8eu; recomp_jump(c, 0x54ed90u); return;
}
__attribute__((noinline)) void fn_0054ed90(X86 *RECOMP_CTX c) {
    {   /* 0054ed90 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ed92 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ed97u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54ed92u; recomp_jump(c, 0x54ed97u); return;
}
__attribute__((noinline)) void fn_0054ed97(X86 *RECOMP_CTX c) {
    {   /* 0054ed97 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0054ed9a MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 0054ed9e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x6u));  /* 0054eda0 MOV dword ptr [ESP + 0x48],0x6 */
    if (c->eflags_zf) { c->eip = 0x54eda8u; recomp_jump(c, 0x54edb4u); return; }  /* 0054eda8 JE 0x54edb4 */
    c->eip = 0x54eda8u; recomp_jump(c, 0x54edaau); return;
}
__attribute__((noinline)) void fn_0054edaa(X86 *RECOMP_CTX c) {
    {   /* 0054edaa PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054edab MOV ECX,EAX */
    {   /* 0054edad CALL 0x5511e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54edb2u);
        recomp_call(c, 0x5511e0u);
    }
    c->eip = 0x54edadu; recomp_jump(c, 0x54edb2u); return;
}
__attribute__((noinline)) void fn_0054edb2(X86 *RECOMP_CTX c) {
    c->eip = 0x54edb2u; recomp_jump(c, 0x54edb6u); return;  /* 0054edb2 JMP 0x54edb6 */
}
__attribute__((noinline)) void fn_0054edb4(X86 *RECOMP_CTX c) {
    {   /* 0054edb4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54edb4u; recomp_jump(c, 0x54edb6u); return;
}
__attribute__((noinline)) void fn_0054edb6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054edb6 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0054edb9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054edba ADD ECX,0x1c */
        uint32_t a_ = c->r[1], b_ = 0x1cu;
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[7]));  /* 0054edbd MOV dword ptr [ESP + 0x4c],EDI */
    {   /* 0054edc1 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x54edc6u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x54edc1u; recomp_jump(c, 0x54edc6u); return;
}
__attribute__((noinline)) void fn_0054edc6(X86 *RECOMP_CTX c) {
    c->eip = 0x54edc6u; recomp_jump(c, 0x54ef21u); return;  /* 0054edc6 JMP 0x54ef21 */
}
__attribute__((noinline)) void fn_0054edcb(X86 *RECOMP_CTX c) {
    {   /* 0054edcb PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054edcd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54edd2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54edcdu; recomp_jump(c, 0x54edd2u); return;
}
__attribute__((noinline)) void fn_0054edd2(X86 *RECOMP_CTX c) {
    {   /* 0054edd2 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0054edd5 MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 0054edd9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x7u));  /* 0054eddb MOV dword ptr [ESP + 0x48],0x7 */
    if (c->eflags_zf) { c->eip = 0x54ede3u; recomp_jump(c, 0x54edefu); return; }  /* 0054ede3 JE 0x54edef */
    c->eip = 0x54ede3u; recomp_jump(c, 0x54ede5u); return;
}
__attribute__((noinline)) void fn_0054ede5(X86 *RECOMP_CTX c) {
    {   /* 0054ede5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054ede6 MOV ECX,EAX */
    {   /* 0054ede8 CALL 0x550160 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ededu);
        recomp_call(c, 0x550160u);
    }
    c->eip = 0x54ede8u; recomp_jump(c, 0x54ededu); return;
}
__attribute__((noinline)) void fn_0054eded(X86 *RECOMP_CTX c) {
    c->eip = 0x54ededu; recomp_jump(c, 0x54edf1u); return;  /* 0054eded JMP 0x54edf1 */
}
__attribute__((noinline)) void fn_0054edef(X86 *RECOMP_CTX c) {
    {   /* 0054edef XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54edefu; recomp_jump(c, 0x54edf1u); return;
}
__attribute__((noinline)) void fn_0054edf1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054edf1 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0054edf4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054edf5 ADD ECX,0x1c */
        uint32_t a_ = c->r[1], b_ = 0x1cu;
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[7]));  /* 0054edf8 MOV dword ptr [ESP + 0x4c],EDI */
    {   /* 0054edfc CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ee01u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x54edfcu; recomp_jump(c, 0x54ee01u); return;
}
__attribute__((noinline)) void fn_0054ee01(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0054ee01 MOV EDI,dword ptr [ESI + 0x8] */
    c->r[3] = rd32((c->r[7] + 0x10u));  /* 0054ee04 MOV EBX,dword ptr [EDI + 0x10] */
    c->r[0] = rd32((c->r[3] + 0x208u));  /* 0054ee07 MOV EAX,dword ptr [EBX + 0x208] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 0054ee0d MOV AX,word ptr [EAX + 0x8] */
    c->r[1] = c->r[5];  /* 0054ee11 MOV ECX,EBP */
    wr16((c->r[4] + 0x5cu), (uint16_t)((uint16_t)c->r[0]));  /* 0054ee13 MOV word ptr [ESP + 0x5c],AX */
    {   /* 0054ee18 CALL 0x959180 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ee1du);
        recomp_call(c, 0x959180u);
    }
    c->eip = 0x54ee18u; recomp_jump(c, 0x54ee1du); return;
}
__attribute__((noinline)) void fn_0054ee1d(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x5cu)));  /* 0054ee1d MOVZX ECX,word ptr [ESP + 0x5c] */
    {   /* 0054ee22 CMP EAX,ECX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54ee24u; recomp_jump(c, 0x54ef21u); return; }  /* 0054ee24 JBE 0x54ef21 */
    c->eip = 0x54ee24u; recomp_jump(c, 0x54ee2au); return;
}
__attribute__((noinline)) void fn_0054ee2a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x208u));  /* 0054ee2a MOV EBX,dword ptr [EBX + 0x208] */
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16((c->r[3] + 0x8u))) & 0xffffu);  /* 0054ee30 MOV BX,word ptr [EBX + 0x8] */
    c->r[1] = c->r[5];  /* 0054ee34 MOV ECX,EBP */
    {   /* 0054ee36 CALL 0x959180 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ee3bu);
        recomp_call(c, 0x959180u);
    }
    c->eip = 0x54ee36u; recomp_jump(c, 0x54ee3bu); return;
}
__attribute__((noinline)) void fn_0054ee3b(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[3]);  /* 0054ee3b MOVZX EDX,BX */
    {   /* 0054ee3e SUB EAX,EDX */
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
    wr32((c->r[7] + 0x18u), (uint32_t)(c->r[0]));  /* 0054ee40 MOV dword ptr [EDI + 0x18],EAX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054ee43 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[3] = rd32((c->r[0] + 0x18u));  /* 0054ee46 MOV EBX,dword ptr [EAX + 0x18] */
    c->r[1] = (c->r[3] + c->r[3] * 2u);  /* 0054ee49 LEA ECX,dword ptr [EBX + EBX*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 0054ee4c SHL ECX,0x2 */
    {   /* 0054ee4f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ee50 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ee55u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54ee50u; recomp_jump(c, 0x54ee55u); return;
}
__attribute__((noinline)) void fn_0054ee55(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0054ee55 MOV EDI,EAX */
    {   /* 0054ee57 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[7]));  /* 0054ee5a MOV dword ptr [ESP + 0x5c],EDI */
    {   /* 0054ee5e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x8u));  /* 0054ee60 MOV dword ptr [ESP + 0x48],0x8 */
    if (c->eflags_zf) { c->eip = 0x54ee68u; recomp_jump(c, 0x54ee7au); return; }  /* 0054ee68 JE 0x54ee7a */
    c->eip = 0x54ee68u; recomp_jump(c, 0x54ee6au); return;
}
__attribute__((noinline)) void fn_0054ee6a(X86 *RECOMP_CTX c) {
    {   /* 0054ee6a PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ee6f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ee70 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ee72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ee73 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ee78u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x54ee73u; recomp_jump(c, 0x54ee78u); return;
}
__attribute__((noinline)) void fn_0054ee78(X86 *RECOMP_CTX c) {
    c->eip = 0x54ee78u; recomp_jump(c, 0x54ee7cu); return;  /* 0054ee78 JMP 0x54ee7c */
}
__attribute__((noinline)) void fn_0054ee7a(X86 *RECOMP_CTX c) {
    {   /* 0054ee7a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54ee7au; recomp_jump(c, 0x54ee7cu); return;
}
__attribute__((noinline)) void fn_0054ee7c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0054ee7c MOV EDX,dword ptr [ESI + 0x8] */
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[7]));  /* 0054ee7f MOV dword ptr [EDX + 0x14],EDI */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054ee82 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x18u));  /* 0054ee85 MOV ECX,dword ptr [EAX + 0x18] */
    {   /* 0054ee88 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054ee8a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54ee8cu; recomp_jump(c, 0x54ef21u); return; }  /* 0054ee8c JBE 0x54ef21 */
    c->eip = 0x54ee8cu; recomp_jump(c, 0x54ee92u); return;
}
__attribute__((noinline)) void fn_0054ee92(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[7]));  /* 0054ee92 MOV dword ptr [ESP + 0x5c],EDI */
    c->eip = 0x54ee92u; recomp_jump(c, 0x54ee96u); return;
}
__attribute__((noinline)) void fn_0054ee96(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x4u));  /* 0054ee96 MOV EBX,dword ptr [EBP + 0x4] */
    c->r[1] = c->r[5];  /* 0054ee99 MOV ECX,EBP */
    {   /* 0054ee9b CALL 0x54bbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eea0u);
        recomp_call(c, 0x54bbb0u);
    }
    c->eip = 0x54ee9bu; recomp_jump(c, 0x54eea0u); return;
}
__attribute__((noinline)) void fn_0054eea0(X86 *RECOMP_CTX c) {
    {   /* 0054eea0 ADD EAX,EDI */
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
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 0054eea2 LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[2] = (c->r[3] + c->r[1] * 4u);  /* 0054eea5 LEA EDX,dword ptr [EBX + ECX*0x4] */
    c->r[1] = c->r[5];  /* 0054eea8 MOV ECX,EBP */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[2]));  /* 0054eeaa MOV dword ptr [ESP + 0x54],EDX */
    {   /* 0054eeae CALL 0x54bbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eeb3u);
        recomp_call(c, 0x54bbb0u);
    }
    c->eip = 0x54eeaeu; recomp_jump(c, 0x54eeb3u); return;
}
__attribute__((noinline)) void fn_0054eeb3(X86 *RECOMP_CTX c) {
    {   /* 0054eeb3 ADD EAX,EDI */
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
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0054eeb5 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[1] = (c->r[3] + c->r[0] * 4u);  /* 0054eeb8 LEA ECX,dword ptr [EBX + EAX*0x4] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[1]));  /* 0054eebb MOV dword ptr [ESP + 0x50],ECX */
    c->r[1] = c->r[5];  /* 0054eebf MOV ECX,EBP */
    {   /* 0054eec1 CALL 0x54bbb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54eec6u);
        recomp_call(c, 0x54bbb0u);
    }
    c->eip = 0x54eec1u; recomp_jump(c, 0x54eec6u); return;
}
__attribute__((noinline)) void fn_0054eec6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0054eec6 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 0054eeca ADD EAX,EDI */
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
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 0054eecc LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[3] + c->r[2] * 4u));  /* 0054eecf MOV EAX,dword ptr [EBX + EDX*0x4] */
    c->r[3] = (c->r[3] + c->r[2] * 4u);  /* 0054eed2 LEA EBX,dword ptr [EBX + EDX*0x4] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054eed5 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0054eed8 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 0054eedc MOV EAX,dword ptr [ESP + 0x54] */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0054eee0 MOV ECX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x5cu));  /* 0054eee3 MOV EAX,dword ptr [ESP + 0x5c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0054eee7 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0054eeeb MOV EDX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0054eeee MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = rd32((c->r[2] + 0x14u));  /* 0054eef2 MOV ECX,dword ptr [EDX + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054eef5 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0054eef9 ADD ECX,EAX */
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0054eefb MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0054eefd MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0054ef01 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0054ef04 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0054ef08 ADD EAX,0xc */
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0054ef0b MOV dword ptr [ECX + 0x8],EDX */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 0054ef0e MOV dword ptr [ESP + 0x5c],EAX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054ef12 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x18u));  /* 0054ef15 MOV ECX,dword ptr [EAX + 0x18] */
    {   /* 0054ef18 INC EDI */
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
    {   /* 0054ef19 CMP EDI,ECX */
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
    if (c->eflags_cf) { c->eip = 0x54ef1bu; recomp_jump(c, 0x54ee96u); return; }  /* 0054ef1b JB 0x54ee96 */
    c->eip = 0x54ef1bu; recomp_jump(c, 0x54ef21u); return;
}
__attribute__((noinline)) void fn_0054ef21(X86 *RECOMP_CTX c) {
    {   /* 0054ef21 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54ef23u; recomp_jump(c, 0x54ef35u); return; }  /* 0054ef23 JE 0x54ef35 */
    c->eip = 0x54ef23u; recomp_jump(c, 0x54ef25u); return;
}
__attribute__((noinline)) void fn_0054ef25(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0054ef25 MOV ECX,EBP */
    {   /* 0054ef27 CALL 0x54d060 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ef2cu);
        recomp_call(c, 0x54d060u);
    }
    c->eip = 0x54ef27u; recomp_jump(c, 0x54ef2cu); return;
}
__attribute__((noinline)) void fn_0054ef2c(X86 *RECOMP_CTX c) {
    {   /* 0054ef2c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ef2d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ef32u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54ef2du; recomp_jump(c, 0x54ef32u); return;
}
__attribute__((noinline)) void fn_0054ef32(X86 *RECOMP_CTX c) {
    {   /* 0054ef32 ADD ESP,0x4 */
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
    c->eip = 0x54ef32u; recomp_jump(c, 0x54ef35u); return;
}
__attribute__((noinline)) void fn_0054ef35(X86 *RECOMP_CTX c) {
    {   /* 0054ef35 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54ef35u; recomp_jump(c, 0x54ef37u); return;
}
__attribute__((noinline)) void fn_0054ef37(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0054ef37 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 0054ef3a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54ef3cu; recomp_jump(c, 0x54ef81u); return; }  /* 0054ef3c JE 0x54ef81 */
    c->eip = 0x54ef3cu; recomp_jump(c, 0x54ef3eu); return;
}
__attribute__((noinline)) void fn_0054ef3e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0054ef3e MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0054ef41 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54ef43u; recomp_jump(c, 0x54ef81u); return; }  /* 0054ef43 JE 0x54ef81 */
    c->eip = 0x54ef43u; recomp_jump(c, 0x54ef45u); return;
}
__attribute__((noinline)) void fn_0054ef45(X86 *RECOMP_CTX c) {
    {   /* 0054ef45 CMP dword ptr [ESI + 0x1c],EBX */
        uint32_t ad_ = (c->r[6] + 0x1cu);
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
    c->r[0] = rd32((c->r[0] + 0x208u));  /* 0054ef48 MOV EAX,dword ptr [EAX + 0x208] */
    if (c->eflags_zf) { c->eip = 0x54ef4eu; recomp_jump(c, 0x54ef7du); return; }  /* 0054ef4e JE 0x54ef7d */
    c->eip = 0x54ef4eu; recomp_jump(c, 0x54ef50u); return;
}
__attribute__((noinline)) void fn_0054ef50(X86 *RECOMP_CTX c) {
    {   /* 0054ef50 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] + 0x2eu))) & 0xffffu);  /* 0054ef52 MOV CX,word ptr [EAX + 0x2e] */
    {   /* 0054ef56 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054ef57 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054ef58 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054ef59 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0054ef5a AND ECX,0xfff */
        uint32_t r_ = (c->r[1] & 0xfffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054ef60 OR ECX,0x8000 */
        uint32_t r_ = (c->r[1] | 0x8000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[0] + 0x2eu), (uint16_t)((uint16_t)c->r[1]));  /* 0054ef66 MOV word ptr [EAX + 0x2e],CX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0054ef6a MOV AL,0x1 */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0054ef6c MOV ECX,dword ptr [ESP + 0x30] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054ef70 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054ef77 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054ef7a RET 0x10 */
}
__attribute__((noinline)) void fn_0054ef7d(X86 *RECOMP_CTX c) {
    {   /* 0054ef7d AND byte ptr [EAX + 0x2f],0xf */
        uint32_t ad_ = (c->r[0] + 0x2fu);
        uint32_t r_ = (rd8(ad_) & 0xfu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54ef7du; recomp_jump(c, 0x54ef81u); return;
}
__attribute__((noinline)) void fn_0054ef81(X86 *RECOMP_CTX c) {
    {   /* 0054ef81 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054ef82 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054ef83 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0054ef84 MOV AL,0x1 */
    {   /* 0054ef86 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0054ef87 MOV ECX,dword ptr [ESP + 0x30] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054ef8b MOV dword ptr FS:[0x0],ECX */
    {   /* 0054ef92 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054ef95 RET 0x10 */
}
__attribute__((noinline)) void fn_0054ef98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0054ef98 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0054ef9c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054ef9d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0054ef9e MOV AL,0x1 */
    {   /* 0054efa0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054efa1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054efa8 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054efab RET 0x10 */
}
__attribute__((noinline)) void fn_0054efb0(X86 *RECOMP_CTX c) {
    {   /* 0054efb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054efb1 MOV ESI,ECX */
    {   /* 0054efb3 CALL 0x54ea00 */
        c->r[4] -= 4; wr32(c->r[4], 0x54efb8u);
        recomp_call(c, 0x54ea00u);
    }
    c->eip = 0x54efb3u; recomp_jump(c, 0x54efb8u); return;
}
__attribute__((noinline)) void fn_0054efb8(X86 *RECOMP_CTX c) {
    {   /* 0054efb8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54efbdu; recomp_jump(c, 0x54efc8u); return; }  /* 0054efbd JE 0x54efc8 */
    c->eip = 0x54efbdu; recomp_jump(c, 0x54efbfu); return;
}
__attribute__((noinline)) void fn_0054efbf(X86 *RECOMP_CTX c) {
    {   /* 0054efbf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054efc0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54efc5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54efc0u; recomp_jump(c, 0x54efc5u); return;
}
__attribute__((noinline)) void fn_0054efc5(X86 *RECOMP_CTX c) {
    {   /* 0054efc5 ADD ESP,0x4 */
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
    c->eip = 0x54efc5u; recomp_jump(c, 0x54efc8u); return;
}
__attribute__((noinline)) void fn_0054efc8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0054efc8 MOV EAX,ESI */
    {   /* 0054efca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054efcb RET 0x4 */
}
__attribute__((noinline)) void fn_0054efd0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae0178u)) & 0xffu);  /* 0054efd0 MOV AL,byte ptr [0xae0178] */
    {   /* 0054efd5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054efd7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054efd8 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x54efdau; recomp_jump(c, 0x54efe2u); return; }  /* 0054efda JNE 0x54efe2 */
    c->eip = 0x54efdau; recomp_jump(c, 0x54efdcu); return;
}
__attribute__((noinline)) void fn_0054efdc(X86 *RECOMP_CTX c) {
    {   /* 0054efdc XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054efde POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054efdf RET 0x14 */
}
__attribute__((noinline)) void fn_0054efe2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0054efe2 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054efe6 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0054efea MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0054efee PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054efef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0054eff0 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0054eff4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054eff5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054eff6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054eff7 MOV ECX,ESI */
    {   /* 0054eff9 CALL 0x54ea80 */
        c->r[4] -= 4; wr32(c->r[4], 0x54effeu);
        recomp_call(c, 0x54ea80u);
    }
    c->eip = 0x54eff9u; recomp_jump(c, 0x54effeu); return;
}
__attribute__((noinline)) void fn_0054effe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0054effe MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0054f002 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054f003 MOV ECX,ESI */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0054f005 MOV BL,AL */
    {   /* 0054f007 CALL 0x54bd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f00cu);
        recomp_call(c, 0x54bd10u);
    }
    c->eip = 0x54f007u; recomp_jump(c, 0x54f00cu); return;
}
__attribute__((noinline)) void fn_0054f00c(X86 *RECOMP_CTX c) {
    {   /* 0054f00c OR AL,BL */
        uint32_t r_ = ((uint8_t)c->r[0] | (uint8_t)c->r[3]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054f00e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0054f00f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054f010 RET 0x14 */
}
__attribute__((noinline)) void fn_0054f030(X86 *RECOMP_CTX c) {
    {   /* 0054f030 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f032 PUSH 0x97ff83 */
        uint32_t v_ = 0x97ff83u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054f037 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054f03d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054f03e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054f045 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f046 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f047 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0054f048 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0054f04a MOV dword ptr [ESP + 0x8],EDI */
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0054f04e MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 0054f052 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0054f054 MOV dword ptr [ESP + 0x14],0x0 */
    wr32(c->r[7], (uint32_t)(0xa210b8u));  /* 0054f05c MOV dword ptr [EDI],0xa210b8 */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0054f062 MOV dword ptr [EDI + 0x8],ESI */
    if (c->eflags_zf) { c->eip = 0x54f065u; recomp_jump(c, 0x54f0c8u); return; }  /* 0054f065 JE 0x54f0c8 */
    c->eip = 0x54f065u; recomp_jump(c, 0x54f067u); return;
}
__attribute__((noinline)) void fn_0054f067(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + c->r[6] * 2u);  /* 0054f067 LEA EAX,dword ptr [ESI + ESI*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0054f06a SHL EAX,0x2 */
    {   /* 0054f06d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f06e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f06f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f074u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54f06fu; recomp_jump(c, 0x54f074u); return;
}
__attribute__((noinline)) void fn_0054f074(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0054f074 MOV EBX,EAX */
    {   /* 0054f076 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0054f079 MOV dword ptr [ESP + 0x20],EBX */
    {   /* 0054f07d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 0054f07f MOV byte ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x54f084u; recomp_jump(c, 0x54f0adu); return; }  /* 0054f084 JE 0x54f0ad */
    c->eip = 0x54f084u; recomp_jump(c, 0x54f086u); return;
}
__attribute__((noinline)) void fn_0054f086(X86 *RECOMP_CTX c) {
    {   /* 0054f086 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f08b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f08c PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f08e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f08f CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f094u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x54f08fu; recomp_jump(c, 0x54f094u); return;
}
__attribute__((noinline)) void fn_0054f094(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 0054f094 MOV dword ptr [EDI + 0x4],EBX */
    {   /* 0054f097 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = c->r[7];  /* 0054f098 MOV EAX,EDI */
    {   /* 0054f09a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054f09b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054f09c MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054f0a0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054f0a7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054f0aa RET 0x4 */
}
__attribute__((noinline)) void fn_0054f0ad(X86 *RECOMP_CTX c) {
    {   /* 0054f0ad XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 0054f0af MOV dword ptr [EDI + 0x4],EBX */
    {   /* 0054f0b2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = c->r[7];  /* 0054f0b3 MOV EAX,EDI */
    {   /* 0054f0b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054f0b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054f0b7 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054f0bb MOV dword ptr FS:[0x0],ECX */
    {   /* 0054f0c2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054f0c5 RET 0x4 */
}
__attribute__((noinline)) void fn_0054f0c8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0054f0c8 MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[7] + 0x4u), (uint32_t)(0x0u));  /* 0054f0cc MOV dword ptr [EDI + 0x4],0x0 */
    c->r[0] = c->r[7];  /* 0054f0d3 MOV EAX,EDI */
    {   /* 0054f0d5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054f0d6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054f0d7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054f0de ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054f0e1 RET 0x4 */
}
__attribute__((noinline)) void fn_0054f0f0(X86 *RECOMP_CTX c) {
    {   /* 0054f0f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054f0f1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0054f0f3 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0054f0f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa210b8u));  /* 0054f0f8 MOV dword ptr [ESI],0xa210b8 */
    if (c->eflags_zf) { c->eip = 0x54f0feu; recomp_jump(c, 0x54f109u); return; }  /* 0054f0fe JE 0x54f109 */
    c->eip = 0x54f0feu; recomp_jump(c, 0x54f100u); return;
}
__attribute__((noinline)) void fn_0054f100(X86 *RECOMP_CTX c) {
    {   /* 0054f100 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f101 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f106u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54f101u; recomp_jump(c, 0x54f106u); return;
}
__attribute__((noinline)) void fn_0054f106(X86 *RECOMP_CTX c) {
    {   /* 0054f106 ADD ESP,0x4 */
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
    c->eip = 0x54f106u; recomp_jump(c, 0x54f109u); return;
}
__attribute__((noinline)) void fn_0054f109(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa210a8u));  /* 0054f109 MOV dword ptr [ESI],0xa210a8 */
    {   /* 0054f10f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054f110 RET */
}
__attribute__((noinline)) void fn_0054f120(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0054f120 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0054f124 SUB ESP,0x14 */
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
    {   /* 0054f127 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f129u; recomp_jump(c, 0x54f313u); return; }  /* 0054f129 JE 0x54f313 */
    c->eip = 0x54f129u; recomp_jump(c, 0x54f12fu); return;
}
__attribute__((noinline)) void fn_0054f12f(X86 *RECOMP_CTX c) {
    {   /* 0054f12f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0054f130 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0054f134 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f136u; recomp_jump(c, 0x54f312u); return; }  /* 0054f136 JE 0x54f312 */
    c->eip = 0x54f136u; recomp_jump(c, 0x54f13cu); return;
}
__attribute__((noinline)) void fn_0054f13c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0054f13c FLD float ptr [ESP + 0x28] */
    {   /* 0054f140 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054f146 FNSTSW AX */
    {   /* 0054f148 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x54f14bu; recomp_jump(c, 0x54f312u); return; }  /* 0054f14b JNP 0x54f312 */
    c->eip = 0x54f14bu; recomp_jump(c, 0x54f151u); return;
}
__attribute__((noinline)) void fn_0054f151(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0054f151 FLD float ptr [ESP + 0x28] */
    {   /* 0054f155 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054f15b FNSTSW AX */
    {   /* 0054f15d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f160u; recomp_jump(c, 0x54f312u); return; }  /* 0054f160 JE 0x54f312 */
    c->eip = 0x54f160u; recomp_jump(c, 0x54f166u); return;
}
__attribute__((noinline)) void fn_0054f166(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0054f166 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0054f169 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f16bu; recomp_jump(c, 0x54f312u); return; }  /* 0054f16b JE 0x54f312 */
    c->eip = 0x54f16bu; recomp_jump(c, 0x54f171u); return;
}
__attribute__((noinline)) void fn_0054f171(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0054f171 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0054f174 CMP EDI,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x54f176u; recomp_jump(c, 0x54f17eu); return; }  /* 0054f176 JAE 0x54f17e */
    c->eip = 0x54f176u; recomp_jump(c, 0x54f178u); return;
}
__attribute__((noinline)) void fn_0054f178(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 0054f178 MOV dword ptr [ESP + 0x20],EDI */
    c->eip = 0x54f17cu; recomp_jump(c, 0x54f184u); return;  /* 0054f17c JMP 0x54f184 */
}
__attribute__((noinline)) void fn_0054f17e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0054f17e MOV dword ptr [ESP + 0x20],EAX */
    c->r[7] = c->r[0];  /* 0054f182 MOV EDI,EAX */
    c->eip = 0x54f182u; recomp_jump(c, 0x54f184u); return;
}
__attribute__((noinline)) void fn_0054f184(X86 *RECOMP_CTX c) {
    {   /* 0054f184 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f185 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f186 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f187 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054f189 CMP EDI,0x4 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x54f18cu; recomp_jump(c, 0x54f2b9u); return; }  /* 0054f18c JL 0x54f2b9 */
    c->eip = 0x54f18cu; recomp_jump(c, 0x54f192u); return;
}
__attribute__((noinline)) void fn_0054f192(X86 *RECOMP_CTX c) {
    {   /* 0054f192 ADD EDI,-0x4 */
        uint32_t a_ = c->r[7], b_ = 0xfffffffcu;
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
    c->r[3] = 0x4u;  /* 0054f195 MOV EBX,0x4 */
    c->r[5] = 0x10u;  /* 0054f19a MOV EBP,0x10 */
    c->r[6] = 0xffffffecu;  /* 0054f19f MOV ESI,0xffffffec */
    {   /* 0054f1a4 SUB ESI,EDX */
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
    {   /* 0054f1a6 SUB EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    {   /* 0054f1a8 SUB EBP,EDX */
        uint32_t a_ = c->r[5], b_ = c->r[2];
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
    c->r[7] = shr32_f(c, c->r[7], 0x2u);  /* 0054f1aa SHR EDI,0x2 */
    {   /* 0054f1ad INC EDI */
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
    c->r[0] = (c->r[2] + 0x14u);  /* 0054f1ae LEA EAX,dword ptr [EDX + 0x14] */
    c->r[2] = c->r[7] * 4u;  /* 0054f1b1 LEA EDX,dword ptr [EDI*0x4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0054f1b8 MOV dword ptr [ESP + 0x10],ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0054f1bc MOV dword ptr [ESP + 0x14],EDX */
    c->eip = 0x54f1c0u; recomp_jump(c, 0x54f1c6u); return;  /* 0054f1c0 JMP 0x54f1c6 */
}
__attribute__((noinline)) void fn_0054f1c2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0054f1c2 MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x54f1c2u; recomp_jump(c, 0x54f1c6u); return;
}
__attribute__((noinline)) void fn_0054f1c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054f1c6 MOV EDX,dword ptr [ECX + 0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0054f1c9 FLD float ptr [ESP + 0x34] */
    {   /* 0054f1cd ADD ESI,EAX */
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
    {   /* 0054f1cf FMUL float ptr [EDX + ESI*0x1] */
        double v_ = (double)rdf32((c->r[2] + c->r[6]));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054f1d2 ADD EDX,ESI */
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
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0054f1e2 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f1e6 FXCH ST0,ST1 */
    {   /* 0054f1e8 FADD float ptr [EAX + -0x14] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffecu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f1eb FSTP float ptr [EAX + -0x14] */
        wrf32((c->r[0] + 0xffffffecu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0054f1ee FADD float ptr [EAX + -0x10] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffff0u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f1f1 FSTP float ptr [EAX + -0x10] */
        wrf32((c->r[0] + 0xfffffff0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xfffffff4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f1fb FSTP float ptr [EAX + -0xc] */
        wrf32((c->r[0] + 0xfffffff4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054f1fe MOV EDX,dword ptr [ECX + 0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0054f201 FLD float ptr [ESP + 0x34] */
    c->r[2] = (c->r[6] + c->r[2] + 0xcu);  /* 0054f205 LEA EDX,dword ptr [ESI + EDX*0x1 + 0xc] */
    {   /* 0054f209 FMUL float ptr [EDX] */
        double v_ = (double)rdf32(c->r[2]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = (c->r[3] + c->r[0]);  /* 0054f219 LEA EDX,dword ptr [EBX + EAX*0x1] */
    {   /* 0054f21c FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f220 FXCH ST0,ST1 */
    {   /* 0054f222 FADD float ptr [EAX + -0x8] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffff8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f225 FSTP float ptr [EAX + -0x8] */
        wrf32((c->r[0] + 0xfffffff8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0054f228 FADD float ptr [EAX + -0x4] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f22b FSTP float ptr [EAX + -0x4] */
        wrf32((c->r[0] + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f234 FSTP float ptr [EAX] */
        wrf32(c->r[0], reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0054f236 MOV ESI,dword ptr [ECX + 0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0054f239 FLD float ptr [ESP + 0x34] */
    {   /* 0054f23d ADD EDX,ESI */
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
    {   /* 0054f23f FMUL float ptr [EDX] */
        double v_ = (double)rdf32(c->r[2]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = (c->r[0] + c->r[5]);  /* 0054f24f LEA EDX,dword ptr [EAX + EBP*0x1] */
    {   /* 0054f252 ADD EAX,0x30 */
        uint32_t a_ = c->r[0], b_ = 0x30u;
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
    {   /* 0054f255 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f259 FXCH ST0,ST1 */
    {   /* 0054f25b FADD float ptr [EAX + -0x2c] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffd4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f25e FSTP float ptr [EAX + -0x2c] */
        wrf32((c->r[0] + 0xffffffd4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0054f261 FADD float ptr [EAX + -0x28] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffd8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f264 FSTP float ptr [EAX + -0x28] */
        wrf32((c->r[0] + 0xffffffd8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xffffffdcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f26e FSTP float ptr [EAX + -0x24] */
        wrf32((c->r[0] + 0xffffffdcu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0054f271 MOV ESI,dword ptr [ECX + 0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0054f274 FLD float ptr [ESP + 0x34] */
    {   /* 0054f278 ADD EDX,ESI */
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
    {   /* 0054f27a DEC EDI */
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
    {   /* 0054f27b FMUL float ptr [EDX] */
        double v_ = (double)rdf32(c->r[2]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0054f28b FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f28f FXCH ST0,ST1 */
    {   /* 0054f291 FADD float ptr [EAX + -0x20] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffe0u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f294 FSTP float ptr [EAX + -0x20] */
        wrf32((c->r[0] + 0xffffffe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0054f297 FADD float ptr [EAX + -0x1c] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffe4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f29a FSTP float ptr [EAX + -0x1c] */
        wrf32((c->r[0] + 0xffffffe4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xffffffe8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f2a4 FSTP float ptr [EAX + -0x18] */
        wrf32((c->r[0] + 0xffffffe8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { c->eip = 0x54f2a7u; recomp_jump(c, 0x54f1c2u); return; }  /* 0054f2a7 JNE 0x54f1c2 */
    c->eip = 0x54f2a7u; recomp_jump(c, 0x54f2adu); return;
}
__attribute__((noinline)) void fn_0054f2ad(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 0054f2ad MOV EDI,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0054f2b1 MOV EDX,dword ptr [ESP + 0x28] */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0054f2b5 MOV ESI,dword ptr [ESP + 0x14] */
    c->eip = 0x54f2b5u; recomp_jump(c, 0x54f2b9u); return;
}
__attribute__((noinline)) void fn_0054f2b9(X86 *RECOMP_CTX c) {
    {   /* 0054f2b9 CMP ESI,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x54f2bbu; recomp_jump(c, 0x54f30fu); return; }  /* 0054f2bb JAE 0x54f30f */
    c->eip = 0x54f2bbu; recomp_jump(c, 0x54f2bdu); return;
}
__attribute__((noinline)) void fn_0054f2bd(X86 *RECOMP_CTX c) {
    c->r[3] = 0xfffffff8u;  /* 0054f2bd MOV EBX,0xfffffff8 */
    c->r[0] = (c->r[6] + c->r[6] * 2u);  /* 0054f2c2 LEA EAX,dword ptr [ESI + ESI*0x2] */
    {   /* 0054f2c5 SUB EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    c->r[0] = (c->r[2] + c->r[0] * 4u + 0x8u);  /* 0054f2c7 LEA EAX,dword ptr [EDX + EAX*0x4 + 0x8] */
    {   /* 0054f2cb SUB EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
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
    c->r[1] = c->r[1];  /* 0054f2cd LEA ECX,dword ptr [ECX] */
    c->eip = 0x54f2cdu; recomp_jump(c, 0x54f2d0u); return;
}
__attribute__((noinline)) void fn_0054f2d0(X86 *RECOMP_CTX c) {
L_0054f2d0: ;
    c->r[5] = rd32((c->r[1] + 0x4u));  /* 0054f2d0 MOV EBP,dword ptr [ECX + 0x4] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0054f2d3 FLD float ptr [ESP + 0x34] */
    c->r[2] = (c->r[3] + c->r[0]);  /* 0054f2d7 LEA EDX,dword ptr [EBX + EAX*0x1] */
    {   /* 0054f2da FMUL float ptr [EDX + EBP*0x1] */
        double v_ = (double)rdf32((c->r[2] + c->r[5]));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054f2dd ADD EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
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
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0054f2df FLD float ptr [ESP + 0x34] */
    {   /* 0054f2e3 ADD EAX,0xc */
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
    {   /* 0054f2e6 DEC EDI */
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
    {   /* 0054f2e7 FMUL float ptr [EDX + 0x4] */
        double v_ = (double)rdf32((c->r[2] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0054f2f1 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f2f5 FXCH ST0,ST1 */
    {   /* 0054f2f7 FADD float ptr [EAX + -0x14] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffecu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f2fa FSTP float ptr [EAX + -0x14] */
        wrf32((c->r[0] + 0xffffffecu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0054f2fd FADD float ptr [EAX + -0x10] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffff0u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f300 FSTP float ptr [EAX + -0x10] */
        wrf32((c->r[0] + 0xfffffff0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xfffffff4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f30a FSTP float ptr [EAX + -0xc] */
        wrf32((c->r[0] + 0xfffffff4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0054f2d0u); }  /* 0054f30d JNE 0x54f2d0 */
    c->eip = 0x54f30du; recomp_jump(c, 0x54f30fu); return;
}
__attribute__((noinline)) void fn_0054f30f(X86 *RECOMP_CTX c) {
    {   /* 0054f30f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054f310 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054f311 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x54f311u; recomp_jump(c, 0x54f312u); return;
}
__attribute__((noinline)) void fn_0054f312(X86 *RECOMP_CTX c) {
    {   /* 0054f312 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x54f312u; recomp_jump(c, 0x54f313u); return;
}
__attribute__((noinline)) void fn_0054f313(X86 *RECOMP_CTX c) {
    {   /* 0054f313 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054f316 RET 0x10 */
}
__attribute__((noinline)) void fn_0054f320(X86 *RECOMP_CTX c) {
    {   /* 0054f320 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f322 PUSH 0x97ff98 */
        uint32_t v_ = 0x97ff98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054f327 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054f32d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054f32e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054f335 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f336 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054f337 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0054f339 MOV dword ptr [ESP + 0x4],ESI */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0054f33d MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0054f341 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0054f345 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054f347 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0054f349 MOV dword ptr [ESP + 0x10],ECX */
    wr32(c->r[6], (uint32_t)(0xa210c8u));  /* 0054f34d MOV dword ptr [ESI],0xa210c8 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054f353 MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 0054f356 MOV dword ptr [ESI + 0xc],EDX */
    if (c->eflags_zf) { c->eip = 0x54f359u; recomp_jump(c, 0x54f37eu); return; }  /* 0054f359 JE 0x54f37e */
    c->eip = 0x54f359u; recomp_jump(c, 0x54f35bu); return;
}
__attribute__((noinline)) void fn_0054f35b(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0054f35b SHL EAX,0x2 */
    {   /* 0054f35e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f35f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f364u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54f35fu; recomp_jump(c, 0x54f364u); return;
}
__attribute__((noinline)) void fn_0054f364(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0054f364 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0054f367 ADD ESP,0x4 */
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
    c->r[0] = c->r[6];  /* 0054f36a MOV EAX,ESI */
    {   /* 0054f36c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054f36d MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054f371 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054f378 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054f37b RET 0x8 */
}
__attribute__((noinline)) void fn_0054f37e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0054f37e MOV dword ptr [ESI + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0054f381 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 0054f385 MOV EAX,ESI */
    {   /* 0054f387 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054f388 MOV dword ptr FS:[0x0],ECX */
    {   /* 0054f38f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054f392 RET 0x8 */
}
__attribute__((noinline)) void fn_0054f3a0(X86 *RECOMP_CTX c) {
    {   /* 0054f3a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054f3a1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0054f3a3 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0054f3a6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa210c8u));  /* 0054f3a8 MOV dword ptr [ESI],0xa210c8 */
    if (c->eflags_zf) { c->eip = 0x54f3aeu; recomp_jump(c, 0x54f3b9u); return; }  /* 0054f3ae JE 0x54f3b9 */
    c->eip = 0x54f3aeu; recomp_jump(c, 0x54f3b0u); return;
}
__attribute__((noinline)) void fn_0054f3b0(X86 *RECOMP_CTX c) {
    {   /* 0054f3b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f3b1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f3b6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54f3b1u; recomp_jump(c, 0x54f3b6u); return;
}
__attribute__((noinline)) void fn_0054f3b6(X86 *RECOMP_CTX c) {
    {   /* 0054f3b6 ADD ESP,0x4 */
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
    c->eip = 0x54f3b6u; recomp_jump(c, 0x54f3b9u); return;
}
__attribute__((noinline)) void fn_0054f3b9(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa210a8u));  /* 0054f3b9 MOV dword ptr [ESI],0xa210a8 */
    {   /* 0054f3bf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054f3c0 RET */
}
__attribute__((noinline)) void fn_0054f3d0(X86 *RECOMP_CTX c) {
    {   /* 0054f3d0 SUB ESP,0x18 */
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
    {   /* 0054f3d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f3d4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0054f3d5 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 0054f3d9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 0054f3db MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x54f3ddu; recomp_jump(c, 0x54f4bau); return; }  /* 0054f3dd JE 0x54f4ba */
    c->eip = 0x54f3ddu; recomp_jump(c, 0x54f3e3u); return;
}
__attribute__((noinline)) void fn_0054f3e3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0054f3e3 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0054f3e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f3e9u; recomp_jump(c, 0x54f4bau); return; }  /* 0054f3e9 JE 0x54f4ba */
    c->eip = 0x54f3e9u; recomp_jump(c, 0x54f3efu); return;
}
__attribute__((noinline)) void fn_0054f3ef(X86 *RECOMP_CTX c) {
    {   /* 0054f3ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x30u));  /* 0054f3f0 MOV ESI,dword ptr [ESP + 0x30] */
    {   /* 0054f3f4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f3f6u; recomp_jump(c, 0x54f4b9u); return; }  /* 0054f3f6 JE 0x54f4b9 */
    c->eip = 0x54f3f6u; recomp_jump(c, 0x54f3fcu); return;
}
__attribute__((noinline)) void fn_0054f3fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0054f3fc MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0054f3fe MOV ECX,ESI */
    {   /* 0054f400 CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x54f403u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54f400u; recomp_jump(c, 0x54f403u); return;
}
__attribute__((noinline)) void fn_0054f403(X86 *RECOMP_CTX c) {
    {   /* 0054f403 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f405u; recomp_jump(c, 0x54f4b9u); return; }  /* 0054f405 JE 0x54f4b9 */
    c->eip = 0x54f405u; recomp_jump(c, 0x54f40bu); return;
}
__attribute__((noinline)) void fn_0054f40b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0054f40b FLD float ptr [ESP + 0x34] */
    {   /* 0054f40f FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054f415 FNSTSW AX */
    {   /* 0054f417 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x54f41au; recomp_jump(c, 0x54f4b9u); return; }  /* 0054f41a JNP 0x54f4b9 */
    c->eip = 0x54f41au; recomp_jump(c, 0x54f420u); return;
}
__attribute__((noinline)) void fn_0054f420(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0054f420 FLD float ptr [ESP + 0x34] */
    {   /* 0054f424 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054f42a FNSTSW AX */
    {   /* 0054f42c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f42fu; recomp_jump(c, 0x54f4b9u); return; }  /* 0054f42f JE 0x54f4b9 */
    c->eip = 0x54f42fu; recomp_jump(c, 0x54f435u); return;
}
__attribute__((noinline)) void fn_0054f435(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054f435 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054f438 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f43au; recomp_jump(c, 0x54f4b9u); return; }  /* 0054f43a JE 0x54f4b9 */
    c->eip = 0x54f43au; recomp_jump(c, 0x54f43cu); return;
}
__attribute__((noinline)) void fn_0054f43c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0054f43c MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0054f43e MOV ECX,ESI */
    {   /* 0054f440 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x54f443u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54f440u; recomp_jump(c, 0x54f443u); return;
}
__attribute__((noinline)) void fn_0054f443(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0054f443 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0054f446 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054f448 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54f44au; recomp_jump(c, 0x54f4b9u); return; }  /* 0054f44a JBE 0x54f4b9 */
    c->eip = 0x54f44au; recomp_jump(c, 0x54f44cu); return;
}
__attribute__((noinline)) void fn_0054f44c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0054f44c LEA ESP,dword ptr [ESP] */
    c->eip = 0x54f44cu; recomp_jump(c, 0x54f450u); return;
}
__attribute__((noinline)) void fn_0054f450(X86 *RECOMP_CTX c) {
L_0054f450: ;
    c->r[2] = rd32((c->r[3] + 0xcu));  /* 0054f450 MOV EDX,dword ptr [EBX + 0xc] */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0054f453 MOV ECX,dword ptr [EBX + 0x4] */
    c->r[1] = rd32((c->r[1] + c->r[6] * 4u));  /* 0054f456 MOV ECX,dword ptr [ECX + ESI*0x4] */
    {   /* 0054f459 ADD EDX,ESI */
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
    c->r[1] = (c->r[1] + c->r[1] * 2u);  /* 0054f45b LEA ECX,dword ptr [ECX + ECX*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 0054f45e SHL ECX,0x2 */
    c->r[2] = (c->r[2] + c->r[2] * 2u);  /* 0054f461 LEA EDX,dword ptr [EDX + EDX*0x2] */
    fpush(c, (double)rdf32((c->r[0] + c->r[2] * 4u)));  /* 0054f464 FLD float ptr [EAX + EDX*0x4] */
    c->r[2] = (c->r[0] + c->r[2] * 4u);  /* 0054f467 LEA EDX,dword ptr [EAX + EDX*0x4] */
    {   /* 0054f46a FSUB float ptr [ECX + EAX*0x1] */
        double v_ = (double)rdf32((c->r[1] + c->r[0]));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0054f46d INC ESI */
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
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0054f46e FLD float ptr [EDX + 0x4] */
    {   /* 0054f471 FSUB float ptr [ECX + EAX*0x1 + 0x4] */
        double v_ = (double)rdf32((c->r[1] + c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 0054f475 FLD float ptr [EDX + 0x8] */
    {   /* 0054f478 FSUB float ptr [ECX + EAX*0x1 + 0x8] */
        double v_ = (double)rdf32((c->r[1] + c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0054f47c FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f480 FXCH ST0,ST1 */
    {   /* 0054f482 FMUL float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054f486 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0054f48a FMUL float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x34u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + c->r[7]));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f49d FSTP float ptr [ECX + EDI*0x1] */
        wrf32((c->r[1] + c->r[7]), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f4a0 FXCH ST0,ST1 */
    {   /* 0054f4a2 FADD float ptr [ECX + EDI*0x1 + 0x4] */
        double v_ = (double)rdf32((c->r[1] + c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f4a6 FSTP float ptr [ECX + EDI*0x1 + 0x4] */
        wrf32((c->r[1] + c->r[7] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[1] + c->r[7] + 0x8u);  /* 0054f4aa LEA ECX,dword ptr [ECX + EDI*0x1 + 0x8] */
    {   /* 0054f4ae FADD float ptr [ECX] */
        double v_ = (double)rdf32(c->r[1]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f4b0 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0054f4b2 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0054f4b5 CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { recomp_jump(c, 0x0054f450u); }  /* 0054f4b7 JB 0x54f450 */
    c->eip = 0x54f4b7u; recomp_jump(c, 0x54f4b9u); return;
}
__attribute__((noinline)) void fn_0054f4b9(X86 *RECOMP_CTX c) {
    {   /* 0054f4b9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x54f4b9u; recomp_jump(c, 0x54f4bau); return;
}
__attribute__((noinline)) void fn_0054f4ba(X86 *RECOMP_CTX c) {
    {   /* 0054f4ba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054f4bb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0054f4bc ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054f4bf RET 0x10 */
}
__attribute__((noinline)) void fn_0054f4d0(X86 *RECOMP_CTX c) {
    {   /* 0054f4d0 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054f4d5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054f4d6 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa210a8u));  /* 0054f4d8 MOV dword ptr [ESI],0xa210a8 */
    if (c->eflags_zf) { c->eip = 0x54f4deu; recomp_jump(c, 0x54f4e9u); return; }  /* 0054f4de JE 0x54f4e9 */
    c->eip = 0x54f4deu; recomp_jump(c, 0x54f4e0u); return;
}
__attribute__((noinline)) void fn_0054f4e0(X86 *RECOMP_CTX c) {
    {   /* 0054f4e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f4e1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f4e6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54f4e1u; recomp_jump(c, 0x54f4e6u); return;
}
__attribute__((noinline)) void fn_0054f4e6(X86 *RECOMP_CTX c) {
    {   /* 0054f4e6 ADD ESP,0x4 */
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
    c->eip = 0x54f4e6u; recomp_jump(c, 0x54f4e9u); return;
}
__attribute__((noinline)) void fn_0054f4e9(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0054f4e9 MOV EAX,ESI */
    {   /* 0054f4eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054f4ec RET 0x4 */
}
__attribute__((noinline)) void fn_0054f4f0(X86 *RECOMP_CTX c) {
    {   /* 0054f4f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054f4f1 MOV ESI,ECX */
    {   /* 0054f4f3 CALL 0x54f0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f4f8u);
        recomp_call(c, 0x54f0f0u);
    }
    c->eip = 0x54f4f3u; recomp_jump(c, 0x54f4f8u); return;
}
__attribute__((noinline)) void fn_0054f4f8(X86 *RECOMP_CTX c) {
    {   /* 0054f4f8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f4fdu; recomp_jump(c, 0x54f508u); return; }  /* 0054f4fd JE 0x54f508 */
    c->eip = 0x54f4fdu; recomp_jump(c, 0x54f4ffu); return;
}
__attribute__((noinline)) void fn_0054f4ff(X86 *RECOMP_CTX c) {
    {   /* 0054f4ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f500 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f505u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54f500u; recomp_jump(c, 0x54f505u); return;
}
__attribute__((noinline)) void fn_0054f505(X86 *RECOMP_CTX c) {
    {   /* 0054f505 ADD ESP,0x4 */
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
    c->eip = 0x54f505u; recomp_jump(c, 0x54f508u); return;
}
__attribute__((noinline)) void fn_0054f508(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0054f508 MOV EAX,ESI */
    {   /* 0054f50a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054f50b RET 0x4 */
}
__attribute__((noinline)) void fn_0054f510(X86 *RECOMP_CTX c) {
    {   /* 0054f510 SUB ESP,0x1c */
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
    {   /* 0054f513 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0054f514 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 0054f518 CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x54f51bu; recomp_jump(c, 0x54f7fbu); return; }  /* 0054f51b JE 0x54f7fb */
    c->eip = 0x54f51bu; recomp_jump(c, 0x54f521u); return;
}
__attribute__((noinline)) void fn_0054f521(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0054f521 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0054f525 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f527u; recomp_jump(c, 0x54f7fbu); return; }  /* 0054f527 JE 0x54f7fb */
    c->eip = 0x54f527u; recomp_jump(c, 0x54f52du); return;
}
__attribute__((noinline)) void fn_0054f52d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0054f52d FLD float ptr [ESP + 0x30] */
    {   /* 0054f531 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054f537 FNSTSW AX */
    {   /* 0054f539 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x54f53cu; recomp_jump(c, 0x54f7fbu); return; }  /* 0054f53c JNP 0x54f7fb */
    c->eip = 0x54f53cu; recomp_jump(c, 0x54f542u); return;
}
__attribute__((noinline)) void fn_0054f542(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0054f542 FLD float ptr [ESP + 0x30] */
    {   /* 0054f546 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054f54c FNSTSW AX */
    {   /* 0054f54e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f551u; recomp_jump(c, 0x54f7fbu); return; }  /* 0054f551 JE 0x54f7fb */
    c->eip = 0x54f551u; recomp_jump(c, 0x54f557u); return;
}
__attribute__((noinline)) void fn_0054f557(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0054f557 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0054f55a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f55cu; recomp_jump(c, 0x54f7fbu); return; }  /* 0054f55c JE 0x54f7fb */
    c->eip = 0x54f55cu; recomp_jump(c, 0x54f562u); return;
}
__attribute__((noinline)) void fn_0054f562(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0054f562 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0054f565 CMP EDX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x54f567u; recomp_jump(c, 0x54f56bu); return; }  /* 0054f567 JB 0x54f56b */
    c->eip = 0x54f567u; recomp_jump(c, 0x54f569u); return;
}
__attribute__((noinline)) void fn_0054f569(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 0054f569 MOV EDX,EAX */
    c->eip = 0x54f569u; recomp_jump(c, 0x54f56bu); return;
}
__attribute__((noinline)) void fn_0054f56b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0054f56b MOV EAX,dword ptr [EDI] */
    {   /* 0054f56d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f56e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f56f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0054f570 MOV ESI,dword ptr [EDI + 0x4] */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054f573 MOV EDI,dword ptr [EDI + 0x8] */
    {   /* 0054f576 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054f578 CMP EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0054f57b MOV dword ptr [ESP + 0x34],EDX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 0054f57f MOV dword ptr [ESP + 0x28],EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x54f583u; recomp_jump(c, 0x54f776u); return; }  /* 0054f583 JL 0x54f776 */
    c->eip = 0x54f583u; recomp_jump(c, 0x54f589u); return;
}
__attribute__((noinline)) void fn_0054f589(X86 *RECOMP_CTX c) {
    {   /* 0054f589 ADD EDX,-0x4 */
        uint32_t a_ = c->r[2], b_ = 0xfffffffcu;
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
    c->r[2] = shr32_f(c, c->r[2], 0x2u);  /* 0054f58c SHR EDX,0x2 */
    {   /* 0054f58f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054f591 INC EDX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0054f592 MOV dword ptr [ESP + 0x30],EDX */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0054f596 SHL EDX,0x2 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0054f599 MOV dword ptr [ESP + 0x10],EDX */
    c->r[1] = c->r[1];  /* 0054f59d LEA ECX,dword ptr [ECX] */
    c->eip = 0x54f59du; recomp_jump(c, 0x54f5a0u); return;
}
__attribute__((noinline)) void fn_0054f5a0(X86 *RECOMP_CTX c) {
L_0054f5a0: ;
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f5a0 FLD float ptr [ESP + 0x3c] */
    c->r[2] = c->r[0];  /* 0054f5a4 MOV EDX,EAX */
    c->r[3] = rd32(c->r[2]);  /* 0054f5a6 MOV EBX,dword ptr [EDX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0054f5a8 MOV dword ptr [ESP + 0x14],EBX */
    c->r[3] = rd32((c->r[2] + 0x4u));  /* 0054f5ac MOV EBX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0054f5af MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0054f5b2 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054f5b6 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0054f5b9 FMUL float ptr [EDX + EDI*0x1] */
        double v_ = (double)rdf32((c->r[2] + c->r[7]));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054f5bc ADD EDX,EDI */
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
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f5be FLD float ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0054f5c2 MOV dword ptr [ESP + 0x18],EBX */
    {   /* 0054f5c6 FMUL float ptr [EDX + 0x4] */
        double v_ = (double)rdf32((c->r[2] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = c->r[0];  /* 0054f5d0 MOV EDX,EAX */
    {   /* 0054f5d2 ADD EAX,ESI */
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
    {   /* 0054f5d4 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f5d8 FXCH ST0,ST1 */
    {   /* 0054f5da FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f5de FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0054f5e2 MOV EBX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0054f5e6 FLD float ptr [ESP + 0x18] */
    wr32(c->r[2], (uint32_t)(c->r[3]));  /* 0054f5ea MOV dword ptr [EDX],EBX */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0054f5ec FADD ST1 */
    {   /* 0054f5ee FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0054f5f2 MOV EBX,dword ptr [ESP + 0x18] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[3]));  /* 0054f5f6 MOV dword ptr [EDX + 0x4],EBX */
    fdrop(c);  /* 0054f5f9 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f603 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0054f607 MOV EBX,dword ptr [ESP + 0x1c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[3]));  /* 0054f60b MOV dword ptr [EDX + 0x8],EBX */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f60e FLD float ptr [ESP + 0x3c] */
    c->r[2] = c->r[0];  /* 0054f612 MOV EDX,EAX */
    c->r[3] = rd32(c->r[2]);  /* 0054f614 MOV EBX,dword ptr [EDX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0054f616 MOV dword ptr [ESP + 0x14],EBX */
    c->r[3] = rd32((c->r[2] + 0x4u));  /* 0054f61a MOV EBX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0054f61d MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0054f620 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054f624 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0054f627 FMUL float ptr [EDX + EDI*0x1 + 0xc] */
        double v_ = (double)rdf32((c->r[2] + c->r[7] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = (c->r[2] + c->r[7] + 0xcu);  /* 0054f62b LEA EDX,dword ptr [EDX + EDI*0x1 + 0xc] */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f62f FLD float ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0054f633 MOV dword ptr [ESP + 0x18],EBX */
    {   /* 0054f637 FMUL float ptr [EDX + 0x4] */
        double v_ = (double)rdf32((c->r[2] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = c->r[0];  /* 0054f641 MOV EDX,EAX */
    {   /* 0054f643 ADD EAX,ESI */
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
    {   /* 0054f645 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f649 FXCH ST0,ST1 */
    {   /* 0054f64b FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f64f FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0054f653 MOV EBX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0054f657 FLD float ptr [ESP + 0x18] */
    wr32(c->r[2], (uint32_t)(c->r[3]));  /* 0054f65b MOV dword ptr [EDX],EBX */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0054f65d FADD ST1 */
    {   /* 0054f65f FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0054f663 MOV EBX,dword ptr [ESP + 0x18] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[3]));  /* 0054f667 MOV dword ptr [EDX + 0x4],EBX */
    fdrop(c);  /* 0054f66a FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f674 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0054f678 MOV EBX,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f67c FLD float ptr [ESP + 0x3c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[3]));  /* 0054f680 MOV dword ptr [EDX + 0x8],EBX */
    c->r[2] = c->r[0];  /* 0054f683 MOV EDX,EAX */
    c->r[3] = rd32(c->r[2]);  /* 0054f685 MOV EBX,dword ptr [EDX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0054f687 MOV dword ptr [ESP + 0x14],EBX */
    c->r[3] = rd32((c->r[2] + 0x4u));  /* 0054f68b MOV EBX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0054f68e MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0054f691 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054f695 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0054f698 MOV dword ptr [ESP + 0x18],EBX */
    c->r[3] = (c->r[7] + 0x24u);  /* 0054f69c LEA EBX,dword ptr [EDI + 0x24] */
    {   /* 0054f69f FMUL float ptr [EDX + EBX*0x1 + -0xc] */
        double v_ = (double)rdf32((c->r[2] + c->r[3] + 0xfffffff4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = (c->r[2] + c->r[3] + 0xfffffff4u);  /* 0054f6a3 LEA EDX,dword ptr [EDX + EBX*0x1 + -0xc] */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0054f6ae ADD EDI,0x30 */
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
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = c->r[0];  /* 0054f6b8 MOV EDX,EAX */
    {   /* 0054f6ba ADD EAX,ESI */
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
    {   /* 0054f6bc FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f6c0 FXCH ST0,ST1 */
    {   /* 0054f6c2 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f6c6 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0054f6ca MOV EBP,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0054f6ce FLD float ptr [ESP + 0x18] */
    wr32(c->r[2], (uint32_t)(c->r[5]));  /* 0054f6d2 MOV dword ptr [EDX],EBP */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0054f6d4 FADD ST1 */
    {   /* 0054f6d6 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0054f6da MOV EBP,dword ptr [ESP + 0x18] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[5]));  /* 0054f6de MOV dword ptr [EDX + 0x4],EBP */
    fdrop(c);  /* 0054f6e1 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f6eb FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0054f6ef MOV EBP,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f6f3 FLD float ptr [ESP + 0x3c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[5]));  /* 0054f6f7 MOV dword ptr [EDX + 0x8],EBP */
    c->r[2] = c->r[0];  /* 0054f6fa MOV EDX,EAX */
    c->r[5] = rd32(c->r[2]);  /* 0054f6fc MOV EBP,dword ptr [EDX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0054f6fe MOV dword ptr [ESP + 0x14],EBP */
    c->r[5] = rd32((c->r[2] + 0x4u));  /* 0054f702 MOV EBP,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0054f705 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0054f708 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054f70c MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0054f70f FMUL float ptr [EDX + EBX*0x1] */
        double v_ = (double)rdf32((c->r[2] + c->r[3]));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054f712 ADD EDX,EBX */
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
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f714 FLD float ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 0054f718 MOV dword ptr [ESP + 0x18],EBP */
    {   /* 0054f71c FMUL float ptr [EDX + 0x4] */
        double v_ = (double)rdf32((c->r[2] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = c->r[0];  /* 0054f726 MOV EDX,EAX */
    {   /* 0054f728 ADD EAX,ESI */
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
    {   /* 0054f72a FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f72e FXCH ST0,ST1 */
    {   /* 0054f730 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f734 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0054f738 MOV EBX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0054f73c FLD float ptr [ESP + 0x18] */
    wr32(c->r[2], (uint32_t)(c->r[3]));  /* 0054f740 MOV dword ptr [EDX],EBX */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0054f742 FADD ST1 */
    {   /* 0054f744 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0054f748 MOV EBX,dword ptr [ESP + 0x18] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[3]));  /* 0054f74c MOV dword ptr [EDX + 0x4],EBX */
    fdrop(c);  /* 0054f74f FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f759 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0054f75d MOV EBX,dword ptr [ESP + 0x1c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[3]));  /* 0054f761 MOV dword ptr [EDX + 0x8],EBX */
    {   /* 0054f764 DEC dword ptr [ESP + 0x30] */
        uint32_t ad_ = (c->r[4] + 0x30u);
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
    if (!c->eflags_zf) { recomp_jump(c, 0x0054f5a0u); }  /* 0054f768 JNE 0x54f5a0 */
    c->eip = 0x54f768u; recomp_jump(c, 0x54f76eu); return;
}
__attribute__((noinline)) void fn_0054f76e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0054f76e MOV EBX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0054f772 MOV EDX,dword ptr [ESP + 0x34] */
    c->eip = 0x54f772u; recomp_jump(c, 0x54f776u); return;
}
__attribute__((noinline)) void fn_0054f776(X86 *RECOMP_CTX c) {
    {   /* 0054f776 CMP EBX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x54f778u; recomp_jump(c, 0x54f7f8u); return; }  /* 0054f778 JAE 0x54f7f8 */
    c->eip = 0x54f778u; recomp_jump(c, 0x54f77au); return;
}
__attribute__((noinline)) void fn_0054f77a(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[3] + c->r[3] * 2u);  /* 0054f77a LEA EDI,dword ptr [EBX + EBX*0x2] */
    c->r[7] = shl32_f(c, c->r[7], 0x2u);  /* 0054f77d SHL EDI,0x2 */
    {   /* 0054f780 SUB EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    c->r[3] = c->r[2];  /* 0054f782 MOV EBX,EDX */
    c->eip = 0x54f782u; recomp_jump(c, 0x54f784u); return;
}
__attribute__((noinline)) void fn_0054f784(X86 *RECOMP_CTX c) {
L_0054f784: ;
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f784 FLD float ptr [ESP + 0x3c] */
    c->r[2] = c->r[0];  /* 0054f788 MOV EDX,EAX */
    c->r[5] = rd32(c->r[2]);  /* 0054f78a MOV EBP,dword ptr [EDX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0054f78c MOV dword ptr [ESP + 0x14],EBP */
    c->r[5] = rd32((c->r[2] + 0x4u));  /* 0054f790 MOV EBP,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0054f793 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0054f796 MOV dword ptr [ESP + 0x1c],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0054f79a MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0054f79d FMUL float ptr [EDX + EDI*0x1] */
        double v_ = (double)rdf32((c->r[2] + c->r[7]));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054f7a0 ADD EDX,EDI */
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
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f7a2 FLD float ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 0054f7a6 MOV dword ptr [ESP + 0x18],EBP */
    {   /* 0054f7aa FMUL float ptr [EDX + 0x4] */
        double v_ = (double)rdf32((c->r[2] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054f7ad ADD EDI,0xc */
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
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[2] = c->r[0];  /* 0054f7b7 MOV EDX,EAX */
    {   /* 0054f7b9 ADD EAX,ESI */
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
    {   /* 0054f7bb DEC EBX */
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
    {   /* 0054f7bc FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f7c0 FXCH ST0,ST1 */
    {   /* 0054f7c2 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0054f7c6 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0054f7ca MOV EBP,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0054f7ce FLD float ptr [ESP + 0x18] */
    wr32(c->r[2], (uint32_t)(c->r[5]));  /* 0054f7d2 MOV dword ptr [EDX],EBP */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0054f7d4 FADD ST1 */
    {   /* 0054f7d6 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0054f7da MOV EBP,dword ptr [ESP + 0x18] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[5]));  /* 0054f7de MOV dword ptr [EDX + 0x4],EBP */
    fdrop(c);  /* 0054f7e1 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f7eb FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0054f7ef MOV EBP,dword ptr [ESP + 0x1c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[5]));  /* 0054f7f3 MOV dword ptr [EDX + 0x8],EBP */
    if (!c->eflags_zf) { recomp_jump(c, 0x0054f784u); }  /* 0054f7f6 JNE 0x54f784 */
    c->eip = 0x54f7f6u; recomp_jump(c, 0x54f7f8u); return;
}
__attribute__((noinline)) void fn_0054f7f8(X86 *RECOMP_CTX c) {
    {   /* 0054f7f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054f7f9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054f7fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x54f7fau; recomp_jump(c, 0x54f7fbu); return;
}
__attribute__((noinline)) void fn_0054f7fb(X86 *RECOMP_CTX c) {
    {   /* 0054f7fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054f7fc ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054f7ff RET 0x10 */
}
__attribute__((noinline)) void fn_0054f810(X86 *RECOMP_CTX c) {
    {   /* 0054f810 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054f811 MOV ESI,ECX */
    {   /* 0054f813 CALL 0x54f3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f818u);
        recomp_call(c, 0x54f3a0u);
    }
    c->eip = 0x54f813u; recomp_jump(c, 0x54f818u); return;
}
__attribute__((noinline)) void fn_0054f818(X86 *RECOMP_CTX c) {
    {   /* 0054f818 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f81du; recomp_jump(c, 0x54f828u); return; }  /* 0054f81d JE 0x54f828 */
    c->eip = 0x54f81du; recomp_jump(c, 0x54f81fu); return;
}
__attribute__((noinline)) void fn_0054f81f(X86 *RECOMP_CTX c) {
    {   /* 0054f81f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f820 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f825u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54f820u; recomp_jump(c, 0x54f825u); return;
}
__attribute__((noinline)) void fn_0054f825(X86 *RECOMP_CTX c) {
    {   /* 0054f825 ADD ESP,0x4 */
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
    c->eip = 0x54f825u; recomp_jump(c, 0x54f828u); return;
}
__attribute__((noinline)) void fn_0054f828(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0054f828 MOV EAX,ESI */
    {   /* 0054f82a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054f82b RET 0x4 */
}
__attribute__((noinline)) void fn_0054f830(X86 *RECOMP_CTX c) {
    {   /* 0054f830 SUB ESP,0x24 */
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
    {   /* 0054f833 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f834 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 0054f835 MOV EDI,dword ptr [ESP + 0x30] */
    {   /* 0054f839 CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    c->r[3] = c->r[1];  /* 0054f83c MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x54f83eu; recomp_jump(c, 0x54f95au); return; }  /* 0054f83e JE 0x54f95a */
    c->eip = 0x54f83eu; recomp_jump(c, 0x54f844u); return;
}
__attribute__((noinline)) void fn_0054f844(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0054f844 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0054f848 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f84au; recomp_jump(c, 0x54f95au); return; }  /* 0054f84a JE 0x54f95a */
    c->eip = 0x54f84au; recomp_jump(c, 0x54f850u); return;
}
__attribute__((noinline)) void fn_0054f850(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0054f850 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 0054f854 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f856u; recomp_jump(c, 0x54f95au); return; }  /* 0054f856 JE 0x54f95a */
    c->eip = 0x54f856u; recomp_jump(c, 0x54f85cu); return;
}
__attribute__((noinline)) void fn_0054f85c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f85c FLD float ptr [ESP + 0x3c] */
    {   /* 0054f860 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054f866 FNSTSW AX */
    {   /* 0054f868 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x54f86bu; recomp_jump(c, 0x54f95au); return; }  /* 0054f86b JNP 0x54f95a */
    c->eip = 0x54f86bu; recomp_jump(c, 0x54f871u); return;
}
__attribute__((noinline)) void fn_0054f871(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0054f871 FLD float ptr [ESP + 0x3c] */
    {   /* 0054f875 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054f87b FNSTSW AX */
    {   /* 0054f87d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f880u; recomp_jump(c, 0x54f95au); return; }  /* 0054f880 JE 0x54f95a */
    c->eip = 0x54f880u; recomp_jump(c, 0x54f886u); return;
}
__attribute__((noinline)) void fn_0054f886(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054f886 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054f889 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f88bu; recomp_jump(c, 0x54f95au); return; }  /* 0054f88b JE 0x54f95a */
    c->eip = 0x54f88bu; recomp_jump(c, 0x54f891u); return;
}
__attribute__((noinline)) void fn_0054f891(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0054f891 MOV EAX,dword ptr [ECX] */
    {   /* 0054f893 CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x54f896u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54f893u; recomp_jump(c, 0x54f896u); return;
}
__attribute__((noinline)) void fn_0054f896(X86 *RECOMP_CTX c) {
    {   /* 0054f896 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f898u; recomp_jump(c, 0x54f95au); return; }  /* 0054f898 JE 0x54f95a */
    c->eip = 0x54f898u; recomp_jump(c, 0x54f89eu); return;
}
__attribute__((noinline)) void fn_0054f89e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0054f89e MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0054f8a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f8a2 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054f8a4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54f8a6u; recomp_jump(c, 0x54f959u); return; }  /* 0054f8a6 JBE 0x54f959 */
    c->eip = 0x54f8a6u; recomp_jump(c, 0x54f8acu); return;
}
__attribute__((noinline)) void fn_0054f8ac(X86 *RECOMP_CTX c) {
    {   /* 0054f8ac PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x54f8adu; recomp_jump(c, 0x54f8b3u); return;  /* 0054f8ad JMP 0x54f8b3 */
}
__attribute__((noinline)) void fn_0054f8af(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 0054f8af MOV EDI,dword ptr [ESP + 0x38] */
    c->eip = 0x54f8afu; recomp_jump(c, 0x54f8b3u); return;
}
__attribute__((noinline)) void fn_0054f8b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0054f8b3 MOV ECX,dword ptr [EBX + 0x4] */
    c->r[2] = rd32((c->r[1] + c->r[6] * 4u));  /* 0054f8b6 MOV EDX,dword ptr [ECX + ESI*0x4] */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0054f8b9 MOV ECX,dword ptr [EDI + 0x4] */
    c->r[7] = rd32(c->r[7]);  /* 0054f8bc MOV EDI,dword ptr [EDI] */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[2]);  /* 0054f8be IMUL ECX,EDX */
    {   /* 0054f8c1 ADD ECX,EDI */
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
    c->r[7] = c->r[1];  /* 0054f8c3 MOV EDI,ECX */
    c->r[5] = rd32(c->r[7]);  /* 0054f8c5 MOV EBP,dword ptr [EDI] */
    c->r[2] = (c->r[2] + c->r[2] * 2u);  /* 0054f8c7 LEA EDX,dword ptr [EDX + EDX*0x2] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0054f8ca MOV dword ptr [ESP + 0x10],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0054f8ce MOV EBP,dword ptr [EDI + 0x4] */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054f8d1 MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0054f8d4 MOV dword ptr [ESP + 0x18],EDI */
    c->r[7] = (c->r[0] + c->r[2] * 4u);  /* 0054f8d8 LEA EDI,dword ptr [EAX + EDX*0x4] */
    c->r[2] = rd32((c->r[3] + 0xcu));  /* 0054f8db MOV EDX,dword ptr [EBX + 0xc] */
    {   /* 0054f8de ADD EDX,ESI */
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
    c->r[2] = (c->r[2] + c->r[2] * 2u);  /* 0054f8e0 LEA EDX,dword ptr [EDX + EDX*0x2] */
    c->r[2] = (c->r[0] + c->r[2] * 4u);  /* 0054f8e3 LEA EDX,dword ptr [EAX + EDX*0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0054f8e6 MOV dword ptr [ESP + 0x14],EBP */
    {   /* 0054f8ea INC ESI */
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
    fpush(c, (double)rdf32(c->r[2]));  /* 0054f8eb FLD float ptr [EDX] */
    {   /* 0054f8ed FSUB float ptr [EDI] */
        double v_ = (double)rdf32(c->r[7]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0x4u)));  /* 0054f8ef FLD float ptr [EDX + 0x4] */
    {   /* 0054f8f2 FSUB float ptr [EDI + 0x4] */
        double v_ = (double)rdf32((c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[2] + 0x8u)));  /* 0054f8f5 FLD float ptr [EDX + 0x8] */
    {   /* 0054f8f8 FSUB float ptr [EDI + 0x8] */
        double v_ = (double)rdf32((c->r[7] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0054f8fb FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0054f8ff FXCH ST0,ST1 */
    {   /* 0054f901 FMUL float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0054f905 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0054f909 FMUL float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x44u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0054f91d FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0054f921 MOV EDX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0054f925 FLD float ptr [ESP + 0x14] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0054f929 MOV dword ptr [ECX],EDX */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 0054f92b FADD ST2 */
    {   /* 0054f92d FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054f931 MOV EDX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0054f935 FLD float ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0054f939 MOV dword ptr [ECX + 0x4],EDX */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0054f93c FADD ST1 */
    {   /* 0054f93e FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054f942 MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0054f946 MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0054f949 MOV ECX,dword ptr [EBX + 0x8] */
    fdrop(c);  /* 0054f94c FSTP ST0 */
    {   /* 0054f94e CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fdrop(c);  /* 0054f950 FSTP ST0 */
    if (c->eflags_cf) { c->eip = 0x54f952u; recomp_jump(c, 0x54f8afu); return; }  /* 0054f952 JB 0x54f8af */
    c->eip = 0x54f952u; recomp_jump(c, 0x54f958u); return;
}
__attribute__((noinline)) void fn_0054f958(X86 *RECOMP_CTX c) {
    {   /* 0054f958 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x54f958u; recomp_jump(c, 0x54f959u); return;
}
__attribute__((noinline)) void fn_0054f959(X86 *RECOMP_CTX c) {
    {   /* 0054f959 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x54f959u; recomp_jump(c, 0x54f95au); return;
}
__attribute__((noinline)) void fn_0054f95a(X86 *RECOMP_CTX c) {
    {   /* 0054f95a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054f95b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0054f95c ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0054f95f RET 0x10 */
}
__attribute__((noinline)) void fn_0054f970(X86 *RECOMP_CTX c) {
    {   /* 0054f970 PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(0x9fba10u));  /* 0054f975 MOV dword ptr [ECX],0x9fba10 */
    {   /* 0054f97b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x54f981u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54f97bu; recomp_jump(c, 0x54f981u); return;
}
__attribute__((noinline)) void fn_0054f981(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054f981 RET */
}
__attribute__((noinline)) void fn_0054f990(X86 *RECOMP_CTX c) {
    {   /* 0054f990 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f992 PUSH 0x97ffb8 */
        uint32_t v_ = 0x97ffb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054f997 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054f99d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054f99e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054f9a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f9a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054f9a7 MOV ESI,ECX */
    {   /* 0054f9a9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0054f9aa MOV dword ptr [ESP + 0x8],ESI */
    wr32(c->r[6], (uint32_t)(0xa210e4u));  /* 0054f9ae MOV dword ptr [ESI],0xa210e4 */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054f9b4 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0054f9b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0054f9b9 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x54f9c1u; recomp_jump(c, 0x54f9e9u); return; }  /* 0054f9c1 JE 0x54f9e9 */
    c->eip = 0x54f9c1u; recomp_jump(c, 0x54f9c3u); return;
}
__attribute__((noinline)) void fn_0054f9c3(X86 *RECOMP_CTX c) {
    {   /* 0054f9c3 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54f9c3u; recomp_jump(c, 0x54f9c5u); return;
}
__attribute__((noinline)) void fn_0054f9c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054f9c5 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[7] + c->r[0]));  /* 0054f9c8 MOV ECX,dword ptr [EDI + EAX*0x1] */
    {   /* 0054f9cb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f9cdu; recomp_jump(c, 0x54f9d5u); return; }  /* 0054f9cd JE 0x54f9d5 */
    c->eip = 0x54f9cdu; recomp_jump(c, 0x54f9cfu); return;
}
__attribute__((noinline)) void fn_0054f9cf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0054f9cf MOV EDX,dword ptr [ECX] */
    {   /* 0054f9d1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f9d3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54f9d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54f9d3u; recomp_jump(c, 0x54f9d5u); return;
}
__attribute__((noinline)) void fn_0054f9d5(X86 *RECOMP_CTX c) {
    {   /* 0054f9d5 ADD EDI,0x4 */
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
    {   /* 0054f9d8 CMP EDI,0x34 */
        uint32_t a_ = c->r[7], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x54f9dbu; recomp_jump(c, 0x54f9c5u); return; }  /* 0054f9db JB 0x54f9c5 */
    c->eip = 0x54f9dbu; recomp_jump(c, 0x54f9ddu); return;
}
__attribute__((noinline)) void fn_0054f9dd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054f9dd MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0054f9e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054f9e1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54f9e6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54f9e1u; recomp_jump(c, 0x54f9e6u); return;
}
__attribute__((noinline)) void fn_0054f9e6(X86 *RECOMP_CTX c) {
    {   /* 0054f9e6 ADD ESP,0x4 */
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
    c->eip = 0x54f9e6u; recomp_jump(c, 0x54f9e9u); return;
}
__attribute__((noinline)) void fn_0054f9e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0054f9e9 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0054f9ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f9eeu; recomp_jump(c, 0x54fa16u); return; }  /* 0054f9ee JE 0x54fa16 */
    c->eip = 0x54f9eeu; recomp_jump(c, 0x54f9f0u); return;
}
__attribute__((noinline)) void fn_0054f9f0(X86 *RECOMP_CTX c) {
    {   /* 0054f9f0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54f9f0u; recomp_jump(c, 0x54f9f2u); return;
}
__attribute__((noinline)) void fn_0054f9f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0054f9f2 MOV ECX,dword ptr [ESI + 0xc] */
    c->r[1] = rd32((c->r[7] + c->r[1]));  /* 0054f9f5 MOV ECX,dword ptr [EDI + ECX*0x1] */
    {   /* 0054f9f8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54f9fau; recomp_jump(c, 0x54fa02u); return; }  /* 0054f9fa JE 0x54fa02 */
    c->eip = 0x54f9fau; recomp_jump(c, 0x54f9fcu); return;
}
__attribute__((noinline)) void fn_0054f9fc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0054f9fc MOV EDX,dword ptr [ECX] */
    {   /* 0054f9fe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fa00 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54fa02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fa00u; recomp_jump(c, 0x54fa02u); return;
}
__attribute__((noinline)) void fn_0054fa02(X86 *RECOMP_CTX c) {
    {   /* 0054fa02 ADD EDI,0x4 */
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
    {   /* 0054fa05 CMP EDI,0x44 */
        uint32_t a_ = c->r[7], b_ = 0x44u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x54fa08u; recomp_jump(c, 0x54f9f2u); return; }  /* 0054fa08 JB 0x54f9f2 */
    c->eip = 0x54fa08u; recomp_jump(c, 0x54fa0au); return;
}
__attribute__((noinline)) void fn_0054fa0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0054fa0a MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0054fa0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fa0e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54fa13u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54fa0eu; recomp_jump(c, 0x54fa13u); return;
}
__attribute__((noinline)) void fn_0054fa13(X86 *RECOMP_CTX c) {
    {   /* 0054fa13 ADD ESP,0x4 */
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
    c->eip = 0x54fa13u; recomp_jump(c, 0x54fa16u); return;
}
__attribute__((noinline)) void fn_0054fa16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0054fa16 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0054fa19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fa1bu; recomp_jump(c, 0x54fa44u); return; }  /* 0054fa1b JE 0x54fa44 */
    c->eip = 0x54fa1bu; recomp_jump(c, 0x54fa1du); return;
}
__attribute__((noinline)) void fn_0054fa1d(X86 *RECOMP_CTX c) {
    {   /* 0054fa1d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    ;  /* 0054fa1f NOP */
    c->eip = 0x54fa1fu; recomp_jump(c, 0x54fa20u); return;
}
__attribute__((noinline)) void fn_0054fa20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0054fa20 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[1] = rd32((c->r[7] + c->r[1]));  /* 0054fa23 MOV ECX,dword ptr [EDI + ECX*0x1] */
    {   /* 0054fa26 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fa28u; recomp_jump(c, 0x54fa30u); return; }  /* 0054fa28 JE 0x54fa30 */
    c->eip = 0x54fa28u; recomp_jump(c, 0x54fa2au); return;
}
__attribute__((noinline)) void fn_0054fa2a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0054fa2a MOV EDX,dword ptr [ECX] */
    {   /* 0054fa2c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fa2e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54fa30u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fa2eu; recomp_jump(c, 0x54fa30u); return;
}
__attribute__((noinline)) void fn_0054fa30(X86 *RECOMP_CTX c) {
    {   /* 0054fa30 ADD EDI,0x4 */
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
    {   /* 0054fa33 CMP EDI,0x40 */
        uint32_t a_ = c->r[7], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x54fa36u; recomp_jump(c, 0x54fa20u); return; }  /* 0054fa36 JB 0x54fa20 */
    c->eip = 0x54fa36u; recomp_jump(c, 0x54fa38u); return;
}
__attribute__((noinline)) void fn_0054fa38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0054fa38 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0054fa3b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fa3c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54fa41u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54fa3cu; recomp_jump(c, 0x54fa41u); return;
}
__attribute__((noinline)) void fn_0054fa41(X86 *RECOMP_CTX c) {
    {   /* 0054fa41 ADD ESP,0x4 */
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
    c->eip = 0x54fa41u; recomp_jump(c, 0x54fa44u); return;
}
__attribute__((noinline)) void fn_0054fa44(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0054fa44 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0054fa47 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fa49u; recomp_jump(c, 0x54fa63u); return; }  /* 0054fa49 JE 0x54fa63 */
    c->eip = 0x54fa49u; recomp_jump(c, 0x54fa4bu); return;
}
__attribute__((noinline)) void fn_0054fa4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0054fa4b MOV ECX,dword ptr [EAX] */
    {   /* 0054fa4d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fa4fu; recomp_jump(c, 0x54fa57u); return; }  /* 0054fa4f JE 0x54fa57 */
    c->eip = 0x54fa4fu; recomp_jump(c, 0x54fa51u); return;
}
__attribute__((noinline)) void fn_0054fa51(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0054fa51 MOV EDX,dword ptr [ECX] */
    {   /* 0054fa53 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fa55 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x54fa57u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fa55u; recomp_jump(c, 0x54fa57u); return;
}
__attribute__((noinline)) void fn_0054fa57(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0054fa57 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0054fa5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fa5b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54fa60u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54fa5bu; recomp_jump(c, 0x54fa60u); return;
}
__attribute__((noinline)) void fn_0054fa60(X86 *RECOMP_CTX c) {
    {   /* 0054fa60 ADD ESP,0x4 */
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
    c->eip = 0x54fa60u; recomp_jump(c, 0x54fa63u); return;
}
__attribute__((noinline)) void fn_0054fa63(X86 *RECOMP_CTX c) {
    {   /* 0054fa63 PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 0054fa68 MOV dword ptr [ESI],0x9fba10 */
    {   /* 0054fa6e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x54fa74u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fa6eu; recomp_jump(c, 0x54fa74u); return;
}
__attribute__((noinline)) void fn_0054fa74(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0054fa74 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0054fa78 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054fa79 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054fa7a MOV dword ptr FS:[0x0],ECX */
    {   /* 0054fa81 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054fa84 RET */
}
__attribute__((noinline)) void fn_0054fa90(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae06acu;  /* 0054fa90 MOV EAX,0xae06ac */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054fa95 RET */
}
__attribute__((noinline)) void fn_0054faa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0054faa0 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0054faa3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54faa5u; recomp_jump(c, 0x54fabbu); return; }  /* 0054faa5 JE 0x54fabb */
    c->eip = 0x54faa5u; recomp_jump(c, 0x54faa7u); return;
}
__attribute__((noinline)) void fn_0054faa7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054faa7 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0054faab CMP ECX,-0x1 */
        uint32_t a_ = c->r[1], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x54faaeu; recomp_jump(c, 0x54fabbu); return; }  /* 0054faae JLE 0x54fabb */
    c->eip = 0x54faaeu; recomp_jump(c, 0x54fab0u); return;
}
__attribute__((noinline)) void fn_0054fab0(X86 *RECOMP_CTX c) {
    {   /* 0054fab0 CMP ECX,0xd */
        uint32_t a_ = c->r[1], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x54fab3u; recomp_jump(c, 0x54fabbu); return; }  /* 0054fab3 JGE 0x54fabb */
    c->eip = 0x54fab3u; recomp_jump(c, 0x54fab5u); return;
}
__attribute__((noinline)) void fn_0054fab5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[1] * 4u));  /* 0054fab5 MOV EAX,dword ptr [EAX + ECX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054fab8 RET 0x4 */
}
__attribute__((noinline)) void fn_0054fabb(X86 *RECOMP_CTX c) {
    {   /* 0054fabb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054fabd RET 0x4 */
}
__attribute__((noinline)) void fn_0054fac0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0054fac0 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0054fac3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fac5u; recomp_jump(c, 0x54fadbu); return; }  /* 0054fac5 JE 0x54fadb */
    c->eip = 0x54fac5u; recomp_jump(c, 0x54fac7u); return;
}
__attribute__((noinline)) void fn_0054fac7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054fac7 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0054facb CMP ECX,-0x1 */
        uint32_t a_ = c->r[1], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x54faceu; recomp_jump(c, 0x54fadbu); return; }  /* 0054face JLE 0x54fadb */
    c->eip = 0x54faceu; recomp_jump(c, 0x54fad0u); return;
}
__attribute__((noinline)) void fn_0054fad0(X86 *RECOMP_CTX c) {
    {   /* 0054fad0 CMP ECX,0x11 */
        uint32_t a_ = c->r[1], b_ = 0x11u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x54fad3u; recomp_jump(c, 0x54fadbu); return; }  /* 0054fad3 JGE 0x54fadb */
    c->eip = 0x54fad3u; recomp_jump(c, 0x54fad5u); return;
}
__attribute__((noinline)) void fn_0054fad5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[1] * 4u));  /* 0054fad5 MOV EAX,dword ptr [EAX + ECX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054fad8 RET 0x4 */
}
__attribute__((noinline)) void fn_0054fadb(X86 *RECOMP_CTX c) {
    {   /* 0054fadb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054fadd RET 0x4 */
}
__attribute__((noinline)) void fn_0054fae0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 0054fae0 MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 0054fae3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fae5u; recomp_jump(c, 0x54fafbu); return; }  /* 0054fae5 JE 0x54fafb */
    c->eip = 0x54fae5u; recomp_jump(c, 0x54fae7u); return;
}
__attribute__((noinline)) void fn_0054fae7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054fae7 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0054faeb CMP ECX,-0x1 */
        uint32_t a_ = c->r[1], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x54faeeu; recomp_jump(c, 0x54fafbu); return; }  /* 0054faee JLE 0x54fafb */
    c->eip = 0x54faeeu; recomp_jump(c, 0x54faf0u); return;
}
__attribute__((noinline)) void fn_0054faf0(X86 *RECOMP_CTX c) {
    {   /* 0054faf0 CMP ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x54faf3u; recomp_jump(c, 0x54fafbu); return; }  /* 0054faf3 JGE 0x54fafb */
    c->eip = 0x54faf3u; recomp_jump(c, 0x54faf5u); return;
}
__attribute__((noinline)) void fn_0054faf5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[1] * 4u));  /* 0054faf5 MOV EAX,dword ptr [EAX + ECX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054faf8 RET 0x4 */
}
__attribute__((noinline)) void fn_0054fafb(X86 *RECOMP_CTX c) {
    {   /* 0054fafb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054fafd RET 0x4 */
}
__attribute__((noinline)) void fn_0054fb00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 0054fb00 MOV EAX,dword ptr [ECX + 0x14] */
    {   /* 0054fb03 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fb05u; recomp_jump(c, 0x54fb1bu); return; }  /* 0054fb05 JE 0x54fb1b */
    c->eip = 0x54fb05u; recomp_jump(c, 0x54fb07u); return;
}
__attribute__((noinline)) void fn_0054fb07(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0054fb07 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0054fb0b CMP ECX,-0x1 */
        uint32_t a_ = c->r[1], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x54fb0eu; recomp_jump(c, 0x54fb1bu); return; }  /* 0054fb0e JLE 0x54fb1b */
    c->eip = 0x54fb0eu; recomp_jump(c, 0x54fb10u); return;
}
__attribute__((noinline)) void fn_0054fb10(X86 *RECOMP_CTX c) {
    {   /* 0054fb10 CMP ECX,0x1 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x54fb13u; recomp_jump(c, 0x54fb1bu); return; }  /* 0054fb13 JGE 0x54fb1b */
    c->eip = 0x54fb13u; recomp_jump(c, 0x54fb15u); return;
}
__attribute__((noinline)) void fn_0054fb15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + c->r[1] * 4u));  /* 0054fb15 MOV EAX,dword ptr [EAX + ECX*0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054fb18 RET 0x4 */
}
__attribute__((noinline)) void fn_0054fb1b(X86 *RECOMP_CTX c) {
    {   /* 0054fb1b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054fb1d RET 0x4 */
}
__attribute__((noinline)) void fn_0054fb20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054fb20 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0054fb24 CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x54fb27u; recomp_jump(c, 0x54fbb5u); return; }  /* 0054fb27 JA 0x54fbb5 */
    c->eip = 0x54fb27u; recomp_jump(c, 0x54fb2du); return;
}
__attribute__((noinline)) void fn_0054fb2d(X86 *RECOMP_CTX c) {
    {   /* 0054fb2d JMP dword ptr [EAX*0x4 + 0x54fbb8] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x54fbb8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0054fb34(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054fb34 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 0054fb38 MOV EAX,dword ptr [ECX] */
    {   /* 0054fb3a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb3b MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb3f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb40 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb44 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb45 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb49 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb4a MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb4e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fb4f CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fb52u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fb4fu; recomp_jump(c, 0x54fb52u); return;
}
__attribute__((noinline)) void fn_0054fb52(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0054fb52 RET 0x18 */
}
__attribute__((noinline)) void fn_0054fb55(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054fb55 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 0054fb59 MOV EAX,dword ptr [ECX] */
    {   /* 0054fb5b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb5c MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb60 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb61 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb65 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb66 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb6a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb6b MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb6f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fb70 CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x54fb73u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fb70u; recomp_jump(c, 0x54fb73u); return;
}
__attribute__((noinline)) void fn_0054fb73(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0054fb73 RET 0x18 */
}
__attribute__((noinline)) void fn_0054fb76(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054fb76 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 0054fb7a MOV EAX,dword ptr [ECX] */
    {   /* 0054fb7c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb7d MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb81 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb82 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb86 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb87 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb8b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb8c MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fb90 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fb91 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fb94u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fb91u; recomp_jump(c, 0x54fb94u); return;
}
__attribute__((noinline)) void fn_0054fb94(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0054fb94 RET 0x18 */
}
__attribute__((noinline)) void fn_0054fb97(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054fb97 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 0054fb9b MOV EAX,dword ptr [ECX] */
    {   /* 0054fb9d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fb9e MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fba2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fba3 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fba7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fba8 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fbac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fbad MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fbb1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fbb2 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x54fbb5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fbb2u; recomp_jump(c, 0x54fbb5u); return;
}
__attribute__((noinline)) void fn_0054fbb5(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0054fbb5 RET 0x18 */
}
__attribute__((noinline)) void fn_0054fbd0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fbd0 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0054fbd4 MOV EAX,dword ptr [ECX] */
    {   /* 0054fbd6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fbd7 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fbdau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fbd7u; recomp_jump(c, 0x54fbdau); return;
}
__attribute__((noinline)) void fn_0054fbda(X86 *RECOMP_CTX c) {
    {   /* 0054fbda TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fbdcu; recomp_jump(c, 0x54fbf9u); return; }  /* 0054fbdc JE 0x54fbf9 */
    c->eip = 0x54fbdcu; recomp_jump(c, 0x54fbdeu); return;
}
__attribute__((noinline)) void fn_0054fbde(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fbde MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[0]);  /* 0054fbe2 MOV EDX,dword ptr [EAX] */
    {   /* 0054fbe4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fbe5 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fbe9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fbea MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fbee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fbef MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fbf3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054fbf4 MOV ECX,EAX */
    {   /* 0054fbf6 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fbf9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fbf6u; recomp_jump(c, 0x54fbf9u); return;
}
__attribute__((noinline)) void fn_0054fbf9(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054fbf9 RET 0x14 */
}
__attribute__((noinline)) void fn_0054fc00(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fc00 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0054fc04 MOV EAX,dword ptr [ECX] */
    {   /* 0054fc06 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fc07 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x54fc0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fc07u; recomp_jump(c, 0x54fc0au); return;
}
__attribute__((noinline)) void fn_0054fc0a(X86 *RECOMP_CTX c) {
    {   /* 0054fc0a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fc0cu; recomp_jump(c, 0x54fc29u); return; }  /* 0054fc0c JE 0x54fc29 */
    c->eip = 0x54fc0cu; recomp_jump(c, 0x54fc0eu); return;
}
__attribute__((noinline)) void fn_0054fc0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc0e MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[0]);  /* 0054fc12 MOV EDX,dword ptr [EAX] */
    {   /* 0054fc14 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc15 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fc19 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc1a MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fc1e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc1f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fc23 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054fc24 MOV ECX,EAX */
    {   /* 0054fc26 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fc29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fc26u; recomp_jump(c, 0x54fc29u); return;
}
__attribute__((noinline)) void fn_0054fc29(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054fc29 RET 0x14 */
}
__attribute__((noinline)) void fn_0054fc30(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fc30 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0054fc34 MOV EAX,dword ptr [ECX] */
    {   /* 0054fc36 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fc37 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fc3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fc37u; recomp_jump(c, 0x54fc3au); return;
}
__attribute__((noinline)) void fn_0054fc3a(X86 *RECOMP_CTX c) {
    {   /* 0054fc3a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fc3cu; recomp_jump(c, 0x54fc59u); return; }  /* 0054fc3c JE 0x54fc59 */
    c->eip = 0x54fc3cu; recomp_jump(c, 0x54fc3eu); return;
}
__attribute__((noinline)) void fn_0054fc3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc3e MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[0]);  /* 0054fc42 MOV EDX,dword ptr [EAX] */
    {   /* 0054fc44 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc45 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fc49 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc4a MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fc4e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc4f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fc53 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054fc54 MOV ECX,EAX */
    {   /* 0054fc56 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fc59u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fc56u; recomp_jump(c, 0x54fc59u); return;
}
__attribute__((noinline)) void fn_0054fc59(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054fc59 RET 0x14 */
}
__attribute__((noinline)) void fn_0054fc60(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fc60 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0054fc64 MOV EAX,dword ptr [ECX] */
    {   /* 0054fc66 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fc67 CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fc6au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fc67u; recomp_jump(c, 0x54fc6au); return;
}
__attribute__((noinline)) void fn_0054fc6a(X86 *RECOMP_CTX c) {
    {   /* 0054fc6a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fc6cu; recomp_jump(c, 0x54fc89u); return; }  /* 0054fc6c JE 0x54fc89 */
    c->eip = 0x54fc6cu; recomp_jump(c, 0x54fc6eu); return;
}
__attribute__((noinline)) void fn_0054fc6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc6e MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[0]);  /* 0054fc72 MOV EDX,dword ptr [EAX] */
    {   /* 0054fc74 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc75 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fc79 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc7a MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fc7e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fc7f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fc83 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054fc84 MOV ECX,EAX */
    {   /* 0054fc86 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fc89u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fc86u; recomp_jump(c, 0x54fc89u); return;
}
__attribute__((noinline)) void fn_0054fc89(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054fc89 RET 0x14 */
}
__attribute__((noinline)) void fn_0054fc90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0054fc90 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0054fc94 CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x54fc97u; recomp_jump(c, 0x54fd25u); return; }  /* 0054fc97 JA 0x54fd25 */
    c->eip = 0x54fc97u; recomp_jump(c, 0x54fc9du); return;
}
__attribute__((noinline)) void fn_0054fc9d(X86 *RECOMP_CTX c) {
    {   /* 0054fc9d JMP dword ptr [EAX*0x4 + 0x54fd28] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x54fd28u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0054fca4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054fca4 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 0054fca8 MOV EAX,dword ptr [ECX] */
    {   /* 0054fcaa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcab MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcaf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcb0 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcb4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcb5 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcb9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcba MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcbe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fcbf CALL dword ptr [EAX + 0x30] */
        uint32_t t_ = rd32((c->r[0] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fcc2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fcbfu; recomp_jump(c, 0x54fcc2u); return;
}
__attribute__((noinline)) void fn_0054fcc2(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0054fcc2 RET 0x18 */
}
__attribute__((noinline)) void fn_0054fcc5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054fcc5 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 0054fcc9 MOV EAX,dword ptr [ECX] */
    {   /* 0054fccb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fccc MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcd0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcd1 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcd5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcd6 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcda PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcdb MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcdf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fce0 CALL dword ptr [EAX + 0x38] */
        uint32_t t_ = rd32((c->r[0] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fce3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fce0u; recomp_jump(c, 0x54fce3u); return;
}
__attribute__((noinline)) void fn_0054fce3(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0054fce3 RET 0x18 */
}
__attribute__((noinline)) void fn_0054fce6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054fce6 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 0054fcea MOV EAX,dword ptr [ECX] */
    {   /* 0054fcec PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fced MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcf1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcf2 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcf6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcf7 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fcfb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fcfc MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fd00 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fd01 CALL dword ptr [EAX + 0x40] */
        uint32_t t_ = rd32((c->r[0] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fd04u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fd01u; recomp_jump(c, 0x54fd04u); return;
}
__attribute__((noinline)) void fn_0054fd04(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0054fd04 RET 0x18 */
}
__attribute__((noinline)) void fn_0054fd07(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0054fd07 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 0054fd0b MOV EAX,dword ptr [ECX] */
    {   /* 0054fd0d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fd0e MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fd12 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fd13 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fd17 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fd18 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fd1c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fd1d MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 0054fd21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fd22 CALL dword ptr [EAX + 0x48] */
        uint32_t t_ = rd32((c->r[0] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fd25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fd22u; recomp_jump(c, 0x54fd25u); return;
}
__attribute__((noinline)) void fn_0054fd25(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 0054fd25 RET 0x18 */
}
__attribute__((noinline)) void fn_0054fd40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fd40 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0054fd44 MOV EAX,dword ptr [ECX] */
    {   /* 0054fd46 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fd47 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fd4au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fd47u; recomp_jump(c, 0x54fd4au); return;
}
__attribute__((noinline)) void fn_0054fd4a(X86 *RECOMP_CTX c) {
    {   /* 0054fd4a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fd4cu; recomp_jump(c, 0x54fd69u); return; }  /* 0054fd4c JE 0x54fd69 */
    c->eip = 0x54fd4cu; recomp_jump(c, 0x54fd4eu); return;
}
__attribute__((noinline)) void fn_0054fd4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fd4e MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[0]);  /* 0054fd52 MOV EDX,dword ptr [EAX] */
    {   /* 0054fd54 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fd55 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fd59 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fd5a MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fd5e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fd5f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fd63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054fd64 MOV ECX,EAX */
    {   /* 0054fd66 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fd69u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fd66u; recomp_jump(c, 0x54fd69u); return;
}
__attribute__((noinline)) void fn_0054fd69(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054fd69 RET 0x14 */
}
__attribute__((noinline)) void fn_0054fd70(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fd70 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0054fd74 MOV EAX,dword ptr [ECX] */
    {   /* 0054fd76 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fd77 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x54fd7au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fd77u; recomp_jump(c, 0x54fd7au); return;
}
__attribute__((noinline)) void fn_0054fd7a(X86 *RECOMP_CTX c) {
    {   /* 0054fd7a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fd7cu; recomp_jump(c, 0x54fd99u); return; }  /* 0054fd7c JE 0x54fd99 */
    c->eip = 0x54fd7cu; recomp_jump(c, 0x54fd7eu); return;
}
__attribute__((noinline)) void fn_0054fd7e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fd7e MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[0]);  /* 0054fd82 MOV EDX,dword ptr [EAX] */
    {   /* 0054fd84 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fd85 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fd89 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fd8a MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fd8e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fd8f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fd93 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054fd94 MOV ECX,EAX */
    {   /* 0054fd96 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fd99u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fd96u; recomp_jump(c, 0x54fd99u); return;
}
__attribute__((noinline)) void fn_0054fd99(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054fd99 RET 0x14 */
}
__attribute__((noinline)) void fn_0054fda0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fda0 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0054fda4 MOV EAX,dword ptr [ECX] */
    {   /* 0054fda6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fda7 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fdaau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fda7u; recomp_jump(c, 0x54fdaau); return;
}
__attribute__((noinline)) void fn_0054fdaa(X86 *RECOMP_CTX c) {
    {   /* 0054fdaa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fdacu; recomp_jump(c, 0x54fdc9u); return; }  /* 0054fdac JE 0x54fdc9 */
    c->eip = 0x54fdacu; recomp_jump(c, 0x54fdaeu); return;
}
__attribute__((noinline)) void fn_0054fdae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fdae MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[0]);  /* 0054fdb2 MOV EDX,dword ptr [EAX] */
    {   /* 0054fdb4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fdb5 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fdb9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fdba MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fdbe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fdbf MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fdc3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054fdc4 MOV ECX,EAX */
    {   /* 0054fdc6 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fdc9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fdc6u; recomp_jump(c, 0x54fdc9u); return;
}
__attribute__((noinline)) void fn_0054fdc9(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054fdc9 RET 0x14 */
}
__attribute__((noinline)) void fn_0054fdd0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0054fdd0 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0054fdd4 MOV EAX,dword ptr [ECX] */
    {   /* 0054fdd6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fdd7 CALL dword ptr [EAX + 0x24] */
        uint32_t t_ = rd32((c->r[0] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fddau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fdd7u; recomp_jump(c, 0x54fddau); return;
}
__attribute__((noinline)) void fn_0054fdda(X86 *RECOMP_CTX c) {
    {   /* 0054fdda TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fddcu; recomp_jump(c, 0x54fdf9u); return; }  /* 0054fddc JE 0x54fdf9 */
    c->eip = 0x54fddcu; recomp_jump(c, 0x54fddeu); return;
}
__attribute__((noinline)) void fn_0054fdde(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fdde MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[0]);  /* 0054fde2 MOV EDX,dword ptr [EAX] */
    {   /* 0054fde4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fde5 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fde9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fdea MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fdee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0054fdef MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0054fdf3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0054fdf4 MOV ECX,EAX */
    {   /* 0054fdf6 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x54fdf9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fdf6u; recomp_jump(c, 0x54fdf9u); return;
}
__attribute__((noinline)) void fn_0054fdf9(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0054fdf9 RET 0x14 */
}
__attribute__((noinline)) void fn_0054fe00(X86 *RECOMP_CTX c) {
    {   /* 0054fe00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fe02 PUSH 0x97ffb8 */
        uint32_t v_ = 0x97ffb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054fe07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054fe0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054fe0e MOV dword ptr FS:[0x0],ESP */
    {   /* 0054fe15 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fe16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054fe17 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 0054fe19 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa21138u));  /* 0054fe1d MOV dword ptr [ESI],0xa21138 */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0054fe23 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0054fe26 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0054fe28 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x54fe30u; recomp_jump(c, 0x54fe38u); return; }  /* 0054fe30 JE 0x54fe38 */
    c->eip = 0x54fe30u; recomp_jump(c, 0x54fe32u); return;
}
__attribute__((noinline)) void fn_0054fe32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0054fe32 MOV EAX,dword ptr [ECX] */
    {   /* 0054fe34 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fe36 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x54fe38u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fe36u; recomp_jump(c, 0x54fe38u); return;
}
__attribute__((noinline)) void fn_0054fe38(X86 *RECOMP_CTX c) {
    {   /* 0054fe38 PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 0054fe3d MOV dword ptr [ESI],0x9fba10 */
    {   /* 0054fe43 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x54fe49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fe43u; recomp_jump(c, 0x54fe49u); return;
}
__attribute__((noinline)) void fn_0054fe49(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0054fe49 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0054fe4d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054fe4e MOV dword ptr FS:[0x0],ECX */
    {   /* 0054fe55 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054fe58 RET */
}
__attribute__((noinline)) void fn_0054fe60(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae06e8u;  /* 0054fe60 MOV EAX,0xae06e8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054fe65 RET */
}
__attribute__((noinline)) void fn_0054fe70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0054fe70 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0054fe73 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fe75u; recomp_jump(c, 0x54feadu); return; }  /* 0054fe75 JE 0x54fead */
    c->eip = 0x54fe75u; recomp_jump(c, 0x54fe77u); return;
}
__attribute__((noinline)) void fn_0054fe77(X86 *RECOMP_CTX c) {
    {   /* 0054fe77 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0054fe78 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0054fe7c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fe7eu; recomp_jump(c, 0x54feacu); return; }  /* 0054fe7e JE 0x54feac */
    c->eip = 0x54fe7eu; recomp_jump(c, 0x54fe80u); return;
}
__attribute__((noinline)) void fn_0054fe80(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0054fe80 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0054fe84 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fe86u; recomp_jump(c, 0x54feacu); return; }  /* 0054fe86 JE 0x54feac */
    c->eip = 0x54fe86u; recomp_jump(c, 0x54fe88u); return;
}
__attribute__((noinline)) void fn_0054fe88(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0054fe88 FLD float ptr [ESP + 0x10] */
    {   /* 0054fe8c FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054fe92 FNSTSW AX */
    {   /* 0054fe94 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x54fe97u; recomp_jump(c, 0x54feacu); return; }  /* 0054fe97 JNP 0x54feac */
    c->eip = 0x54fe97u; recomp_jump(c, 0x54fe99u); return;
}
__attribute__((noinline)) void fn_0054fe99(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0054fe99 MOV ECX,dword ptr [ECX + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0054fe9c MOV EAX,dword ptr [ECX] */
    {   /* 0054fe9e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0054fe9f MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0054fea3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fea4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fea6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fea7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fea8 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x54feabu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54fea8u; recomp_jump(c, 0x54feabu); return;
}
__attribute__((noinline)) void fn_0054feab(X86 *RECOMP_CTX c) {
    {   /* 0054feab POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x54feabu; recomp_jump(c, 0x54feacu); return;
}
__attribute__((noinline)) void fn_0054feac(X86 *RECOMP_CTX c) {
    {   /* 0054feac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x54feacu; recomp_jump(c, 0x54feadu); return;
}
__attribute__((noinline)) void fn_0054fead(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0054fead RET 0xc */
}
__attribute__((noinline)) void fn_0054feb0(X86 *RECOMP_CTX c) {
    {   /* 0054feb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054feb1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0054feb3 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0054feb6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa2115cu));  /* 0054feb8 MOV dword ptr [ESI],0xa2115c */
    if (c->eflags_zf) { c->eip = 0x54febeu; recomp_jump(c, 0x54fec9u); return; }  /* 0054febe JE 0x54fec9 */
    c->eip = 0x54febeu; recomp_jump(c, 0x54fec0u); return;
}
__attribute__((noinline)) void fn_0054fec0(X86 *RECOMP_CTX c) {
    {   /* 0054fec0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054fec1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54fec6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54fec1u; recomp_jump(c, 0x54fec6u); return;
}
__attribute__((noinline)) void fn_0054fec6(X86 *RECOMP_CTX c) {
    {   /* 0054fec6 ADD ESP,0x4 */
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
    c->eip = 0x54fec6u; recomp_jump(c, 0x54fec9u); return;
}
__attribute__((noinline)) void fn_0054fec9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054fec9 MOV ECX,ESI */
    {   /* 0054fecb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x54feccu; recomp_jump(c, 0x73f610u); return;  /* 0054fecc JMP 0x73f610 */
}
__attribute__((noinline)) void fn_0054fee0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae06b4u;  /* 0054fee0 MOV EAX,0xae06b4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054fee5 RET */
}
__attribute__((noinline)) void fn_0054fef0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 0054fef0 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 0054fef4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54fef6u; recomp_jump(c, 0x54fefeu); return; }  /* 0054fef6 JE 0x54fefe */
    c->eip = 0x54fef6u; recomp_jump(c, 0x54fef8u); return;
}
__attribute__((noinline)) void fn_0054fef8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 0054fef8 MOV EAX,dword ptr [ECX + 0x14] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054fefb RET 0x4 */
}
__attribute__((noinline)) void fn_0054fefe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 0054fefe MOV EAX,dword ptr [ECX + 0x10] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054ff01 RET 0x4 */
}
__attribute__((noinline)) void fn_0054ff10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0054ff10 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0054ff13 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54ff15u; recomp_jump(c, 0x54ff18u); return; }  /* 0054ff15 JNE 0x54ff18 */
    c->eip = 0x54ff15u; recomp_jump(c, 0x54ff17u); return;
}
__attribute__((noinline)) void fn_0054ff17(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054ff17 RET */
}
__attribute__((noinline)) void fn_0054ff18(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0054ff18 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0054ff1b SUB ECX,EAX */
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
    c->r[0] = 0x2e8ba2e9u;  /* 0054ff1d MOV EAX,0x2e8ba2e9 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0054ff22 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0054ff24 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0054ff27 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0054ff29 SHR EAX,0x1f */
    {   /* 0054ff2c ADD EAX,EDX */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0054ff2e RET */
}
__attribute__((noinline)) void fn_0054ff30(X86 *RECOMP_CTX c) {
    {   /* 0054ff30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054ff31 MOV ESI,ECX */
    {   /* 0054ff33 CALL 0x54f990 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ff38u);
        recomp_call(c, 0x54f990u);
    }
    c->eip = 0x54ff33u; recomp_jump(c, 0x54ff38u); return;
}
__attribute__((noinline)) void fn_0054ff38(X86 *RECOMP_CTX c) {
    {   /* 0054ff38 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54ff3du; recomp_jump(c, 0x54ff48u); return; }  /* 0054ff3d JE 0x54ff48 */
    c->eip = 0x54ff3du; recomp_jump(c, 0x54ff3fu); return;
}
__attribute__((noinline)) void fn_0054ff3f(X86 *RECOMP_CTX c) {
    {   /* 0054ff3f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ff40 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ff45u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54ff40u; recomp_jump(c, 0x54ff45u); return;
}
__attribute__((noinline)) void fn_0054ff45(X86 *RECOMP_CTX c) {
    {   /* 0054ff45 ADD ESP,0x4 */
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
    c->eip = 0x54ff45u; recomp_jump(c, 0x54ff48u); return;
}
__attribute__((noinline)) void fn_0054ff48(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0054ff48 MOV EAX,ESI */
    {   /* 0054ff4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054ff4b RET 0x4 */
}
__attribute__((noinline)) void fn_0054ff50(X86 *RECOMP_CTX c) {
    {   /* 0054ff50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054ff51 MOV ESI,ECX */
    {   /* 0054ff53 CALL 0x54fe00 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ff58u);
        recomp_call(c, 0x54fe00u);
    }
    c->eip = 0x54ff53u; recomp_jump(c, 0x54ff58u); return;
}
__attribute__((noinline)) void fn_0054ff58(X86 *RECOMP_CTX c) {
    {   /* 0054ff58 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54ff5du; recomp_jump(c, 0x54ff68u); return; }  /* 0054ff5d JE 0x54ff68 */
    c->eip = 0x54ff5du; recomp_jump(c, 0x54ff5fu); return;
}
__attribute__((noinline)) void fn_0054ff5f(X86 *RECOMP_CTX c) {
    {   /* 0054ff5f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ff60 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ff65u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54ff60u; recomp_jump(c, 0x54ff65u); return;
}
__attribute__((noinline)) void fn_0054ff65(X86 *RECOMP_CTX c) {
    {   /* 0054ff65 ADD ESP,0x4 */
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
    c->eip = 0x54ff65u; recomp_jump(c, 0x54ff68u); return;
}
__attribute__((noinline)) void fn_0054ff68(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0054ff68 MOV EAX,ESI */
    {   /* 0054ff6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054ff6b RET 0x4 */
}
__attribute__((noinline)) void fn_0054ff70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0054ff70 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0054ff73 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54ff75u; recomp_jump(c, 0x54ffaeu); return; }  /* 0054ff75 JE 0x54ffae */
    c->eip = 0x54ff75u; recomp_jump(c, 0x54ff77u); return;
}
__attribute__((noinline)) void fn_0054ff77(X86 *RECOMP_CTX c) {
    {   /* 0054ff77 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0054ff78 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0054ff7c CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x54ff7fu; recomp_jump(c, 0x54ffadu); return; }  /* 0054ff7f JE 0x54ffad */
    c->eip = 0x54ff7fu; recomp_jump(c, 0x54ff81u); return;
}
__attribute__((noinline)) void fn_0054ff81(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0054ff81 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 0054ff85 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54ff87u; recomp_jump(c, 0x54ffadu); return; }  /* 0054ff87 JE 0x54ffad */
    c->eip = 0x54ff87u; recomp_jump(c, 0x54ff89u); return;
}
__attribute__((noinline)) void fn_0054ff89(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0054ff89 FLD float ptr [ESP + 0x10] */
    {   /* 0054ff8d FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0054ff93 FNSTSW AX */
    {   /* 0054ff95 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x54ff98u; recomp_jump(c, 0x54ffadu); return; }  /* 0054ff98 JNP 0x54ffad */
    c->eip = 0x54ff98u; recomp_jump(c, 0x54ff9au); return;
}
__attribute__((noinline)) void fn_0054ff9a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0054ff9a MOV ECX,dword ptr [ECX + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0054ff9d MOV EAX,dword ptr [ECX] */
    {   /* 0054ff9f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0054ffa0 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0054ffa4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ffa5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ffa7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ffa8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ffa9 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x54ffacu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x54ffa9u; recomp_jump(c, 0x54ffacu); return;
}
__attribute__((noinline)) void fn_0054ffac(X86 *RECOMP_CTX c) {
    {   /* 0054ffac POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x54ffacu; recomp_jump(c, 0x54ffadu); return;
}
__attribute__((noinline)) void fn_0054ffad(X86 *RECOMP_CTX c) {
    {   /* 0054ffad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x54ffadu; recomp_jump(c, 0x54ffaeu); return;
}
__attribute__((noinline)) void fn_0054ffae(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0054ffae RET 0xc */
}
__attribute__((noinline)) void fn_0054ffc0(X86 *RECOMP_CTX c) {
    {   /* 0054ffc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ffc2 PUSH 0x97ffe3 */
        uint32_t v_ = 0x97ffe3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0054ffc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0054ffcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0054ffce MOV dword ptr FS:[0x0],ESP */
    {   /* 0054ffd5 SUB ESP,0x14 */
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
    {   /* 0054ffd8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054ffd9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0054ffda MOV EBP,ECX */
    {   /* 0054ffdc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[5]));  /* 0054ffdd MOV dword ptr [ESP + 0xc],EBP */
    {   /* 0054ffe1 CALL 0x73f560 */
        c->r[4] -= 4; wr32(c->r[4], 0x54ffe6u);
        recomp_call(c, 0x73f560u);
    }
    c->eip = 0x54ffe1u; recomp_jump(c, 0x54ffe6u); return;
}
__attribute__((noinline)) void fn_0054ffe6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x30u));  /* 0054ffe6 MOV ESI,dword ptr [ESP + 0x30] */
    {   /* 0054ffea XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054ffec CMP ESI,EBX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0054ffee MOV dword ptr [ESP + 0x28],EBX */
    wr32(c->r[5], (uint32_t)(0xa2115cu));  /* 0054fff2 MOV dword ptr [EBP],0xa2115c */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0054fff9 MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0054fffd MOV dword ptr [ESP + 0x18],EBX */
    wr8((c->r[4] + 0x1cu), (uint8_t)((uint8_t)c->r[3]));  /* 00550001 MOV byte ptr [ESP + 0x1c],BL */
    if (c->eflags_zf) { c->eip = 0x550005u; recomp_jump(c, 0x55011du); return; }  /* 00550005 JE 0x55011d */
    c->eip = 0x550005u; recomp_jump(c, 0x55000bu); return;
}
bool unit_0054c6ab(X86* c, uint32_t va) {
    switch (va) {
    case 0x54c6ab: fn_0054c6ab(c); return true;
    case 0x54c6b1: fn_0054c6b1(c); return true;
    case 0x54c6c0: fn_0054c6c0(c); return true;
    case 0x54c6ce: fn_0054c6ce(c); return true;
    case 0x54c6d3: fn_0054c6d3(c); return true;
    case 0x54c6ea: fn_0054c6ea(c); return true;
    case 0x54c6ee: fn_0054c6ee(c); return true;
    case 0x54c6f4: fn_0054c6f4(c); return true;
    case 0x54c700: fn_0054c700(c); return true;
    case 0x54c70d: fn_0054c70d(c); return true;
    case 0x54c714: fn_0054c714(c); return true;
    case 0x54c740: fn_0054c740(c); return true;
    case 0x54c74b: fn_0054c74b(c); return true;
    case 0x54c759: fn_0054c759(c); return true;
    case 0x54c75f: fn_0054c75f(c); return true;
    case 0x54c766: fn_0054c766(c); return true;
    case 0x54c770: fn_0054c770(c); return true;
    case 0x54c799: fn_0054c799(c); return true;
    case 0x54c7ce: fn_0054c7ce(c); return true;
    case 0x54c7e0: fn_0054c7e0(c); return true;
    case 0x54c7eb: fn_0054c7eb(c); return true;
    case 0x54c7f3: fn_0054c7f3(c); return true;
    case 0x54c7fa: fn_0054c7fa(c); return true;
    case 0x54c801: fn_0054c801(c); return true;
    case 0x54c80a: fn_0054c80a(c); return true;
    case 0x54c80e: fn_0054c80e(c); return true;
    case 0x54c830: fn_0054c830(c); return true;
    case 0x54c83b: fn_0054c83b(c); return true;
    case 0x54c843: fn_0054c843(c); return true;
    case 0x54c84a: fn_0054c84a(c); return true;
    case 0x54c851: fn_0054c851(c); return true;
    case 0x54c85a: fn_0054c85a(c); return true;
    case 0x54c85e: fn_0054c85e(c); return true;
    case 0x54c880: fn_0054c880(c); return true;
    case 0x54c88e: fn_0054c88e(c); return true;
    case 0x54c893: fn_0054c893(c); return true;
    case 0x54c8a3: fn_0054c8a3(c); return true;
    case 0x54c8ad: fn_0054c8ad(c); return true;
    case 0x54c8b3: fn_0054c8b3(c); return true;
    case 0x54c8c0: fn_0054c8c0(c); return true;
    case 0x54c8ce: fn_0054c8ce(c); return true;
    case 0x54c8d3: fn_0054c8d3(c); return true;
    case 0x54c8db: fn_0054c8db(c); return true;
    case 0x54c8e5: fn_0054c8e5(c); return true;
    case 0x54c8eb: fn_0054c8eb(c); return true;
    case 0x54c900: fn_0054c900(c); return true;
    case 0x54c930: fn_0054c930(c); return true;
    case 0x54c935: fn_0054c935(c); return true;
    case 0x54c940: fn_0054c940(c); return true;
    case 0x54c950: fn_0054c950(c); return true;
    case 0x54c99b: fn_0054c99b(c); return true;
    case 0x54c9d0: fn_0054c9d0(c); return true;
    case 0x54c9de: fn_0054c9de(c); return true;
    case 0x54c9e0: fn_0054c9e0(c); return true;
    case 0x54c9e7: fn_0054c9e7(c); return true;
    case 0x54c9ee: fn_0054c9ee(c); return true;
    case 0x54ca00: fn_0054ca00(c); return true;
    case 0x54ca0e: fn_0054ca0e(c); return true;
    case 0x54ca10: fn_0054ca10(c); return true;
    case 0x54ca17: fn_0054ca17(c); return true;
    case 0x54ca1e: fn_0054ca1e(c); return true;
    case 0x54ca30: fn_0054ca30(c); return true;
    case 0x54ca3e: fn_0054ca3e(c); return true;
    case 0x54ca40: fn_0054ca40(c); return true;
    case 0x54ca47: fn_0054ca47(c); return true;
    case 0x54ca4e: fn_0054ca4e(c); return true;
    case 0x54ca60: fn_0054ca60(c); return true;
    case 0x54ca6e: fn_0054ca6e(c); return true;
    case 0x54ca70: fn_0054ca70(c); return true;
    case 0x54ca77: fn_0054ca77(c); return true;
    case 0x54ca7e: fn_0054ca7e(c); return true;
    case 0x54ca90: fn_0054ca90(c); return true;
    case 0x54cac4: fn_0054cac4(c); return true;
    case 0x54cac8: fn_0054cac8(c); return true;
    case 0x54cacf: fn_0054cacf(c); return true;
    case 0x54cb09: fn_0054cb09(c); return true;
    case 0x54cb20: fn_0054cb20(c); return true;
    case 0x54cb2b: fn_0054cb2b(c); return true;
    case 0x54cb33: fn_0054cb33(c); return true;
    case 0x54cb3a: fn_0054cb3a(c); return true;
    case 0x54cb41: fn_0054cb41(c); return true;
    case 0x54cb4a: fn_0054cb4a(c); return true;
    case 0x54cb4e: fn_0054cb4e(c); return true;
    case 0x54cb70: fn_0054cb70(c); return true;
    case 0x54cb7b: fn_0054cb7b(c); return true;
    case 0x54cb83: fn_0054cb83(c); return true;
    case 0x54cb8a: fn_0054cb8a(c); return true;
    case 0x54cb91: fn_0054cb91(c); return true;
    case 0x54cb9a: fn_0054cb9a(c); return true;
    case 0x54cb9e: fn_0054cb9e(c); return true;
    case 0x54cbc0: fn_0054cbc0(c); return true;
    case 0x54cbcb: fn_0054cbcb(c); return true;
    case 0x54cbd3: fn_0054cbd3(c); return true;
    case 0x54cbda: fn_0054cbda(c); return true;
    case 0x54cbe1: fn_0054cbe1(c); return true;
    case 0x54cbea: fn_0054cbea(c); return true;
    case 0x54cbee: fn_0054cbee(c); return true;
    case 0x54cc10: fn_0054cc10(c); return true;
    case 0x54cc1b: fn_0054cc1b(c); return true;
    case 0x54cc23: fn_0054cc23(c); return true;
    case 0x54cc2a: fn_0054cc2a(c); return true;
    case 0x54cc31: fn_0054cc31(c); return true;
    case 0x54cc3a: fn_0054cc3a(c); return true;
    case 0x54cc3e: fn_0054cc3e(c); return true;
    case 0x54cc60: fn_0054cc60(c); return true;
    case 0x54cc6f: fn_0054cc6f(c); return true;
    case 0x54cc82: fn_0054cc82(c); return true;
    case 0x54cc90: fn_0054cc90(c); return true;
    case 0x54cc97: fn_0054cc97(c); return true;
    case 0x54cc9e: fn_0054cc9e(c); return true;
    case 0x54cca8: fn_0054cca8(c); return true;
    case 0x54ccc0: fn_0054ccc0(c); return true;
    case 0x54cccf: fn_0054cccf(c); return true;
    case 0x54cce2: fn_0054cce2(c); return true;
    case 0x54ccf0: fn_0054ccf0(c); return true;
    case 0x54ccf7: fn_0054ccf7(c); return true;
    case 0x54ccfe: fn_0054ccfe(c); return true;
    case 0x54cd08: fn_0054cd08(c); return true;
    case 0x54cd30: fn_0054cd30(c); return true;
    case 0x54cd40: fn_0054cd40(c); return true;
    case 0x54cd50: fn_0054cd50(c); return true;
    case 0x54cdf0: fn_0054cdf0(c); return true;
    case 0x54ce28: fn_0054ce28(c); return true;
    case 0x54ce50: fn_0054ce50(c); return true;
    case 0x54ce57: fn_0054ce57(c); return true;
    case 0x54ce64: fn_0054ce64(c); return true;
    case 0x54ce79: fn_0054ce79(c); return true;
    case 0x54ce85: fn_0054ce85(c); return true;
    case 0x54ce8f: fn_0054ce8f(c); return true;
    case 0x54ce92: fn_0054ce92(c); return true;
    case 0x54ceb0: fn_0054ceb0(c); return true;
    case 0x54cebe: fn_0054cebe(c); return true;
    case 0x54cec6: fn_0054cec6(c); return true;
    case 0x54ced5: fn_0054ced5(c); return true;
    case 0x54cee0: fn_0054cee0(c); return true;
    case 0x54cf18: fn_0054cf18(c); return true;
    case 0x54cf40: fn_0054cf40(c); return true;
    case 0x54cf47: fn_0054cf47(c); return true;
    case 0x54cf54: fn_0054cf54(c); return true;
    case 0x54cf69: fn_0054cf69(c); return true;
    case 0x54cf75: fn_0054cf75(c); return true;
    case 0x54cf7f: fn_0054cf7f(c); return true;
    case 0x54cf82: fn_0054cf82(c); return true;
    case 0x54cfa0: fn_0054cfa0(c); return true;
    case 0x54cfd0: fn_0054cfd0(c); return true;
    case 0x54cfd8: fn_0054cfd8(c); return true;
    case 0x54cfef: fn_0054cfef(c); return true;
    case 0x54d000: fn_0054d000(c); return true;
    case 0x54d01d: fn_0054d01d(c); return true;
    case 0x54d02f: fn_0054d02f(c); return true;
    case 0x54d03b: fn_0054d03b(c); return true;
    case 0x54d04a: fn_0054d04a(c); return true;
    case 0x54d060: fn_0054d060(c); return true;
    case 0x54d06f: fn_0054d06f(c); return true;
    case 0x54d07a: fn_0054d07a(c); return true;
    case 0x54d082: fn_0054d082(c); return true;
    case 0x54d08a: fn_0054d08a(c); return true;
    case 0x54d093: fn_0054d093(c); return true;
    case 0x54d099: fn_0054d099(c); return true;
    case 0x54d09c: fn_0054d09c(c); return true;
    case 0x54d0ac: fn_0054d0ac(c); return true;
    case 0x54d0b2: fn_0054d0b2(c); return true;
    case 0x54d0b5: fn_0054d0b5(c); return true;
    case 0x54d0c5: fn_0054d0c5(c); return true;
    case 0x54d0cb: fn_0054d0cb(c); return true;
    case 0x54d0ce: fn_0054d0ce(c); return true;
    case 0x54d0de: fn_0054d0de(c); return true;
    case 0x54d0e4: fn_0054d0e4(c); return true;
    case 0x54d0e7: fn_0054d0e7(c); return true;
    case 0x54d0f7: fn_0054d0f7(c); return true;
    case 0x54d0fd: fn_0054d0fd(c); return true;
    case 0x54d100: fn_0054d100(c); return true;
    case 0x54d110: fn_0054d110(c); return true;
    case 0x54d116: fn_0054d116(c); return true;
    case 0x54d119: fn_0054d119(c); return true;
    case 0x54d130: fn_0054d130(c); return true;
    case 0x54d15c: fn_0054d15c(c); return true;
    case 0x54d16e: fn_0054d16e(c); return true;
    case 0x54d174: fn_0054d174(c); return true;
    case 0x54d179: fn_0054d179(c); return true;
    case 0x54d185: fn_0054d185(c); return true;
    case 0x54d196: fn_0054d196(c); return true;
    case 0x54d1a0: fn_0054d1a0(c); return true;
    case 0x54d1a7: fn_0054d1a7(c); return true;
    case 0x54d1ab: fn_0054d1ab(c); return true;
    case 0x54d1bb: fn_0054d1bb(c); return true;
    case 0x54d1bf: fn_0054d1bf(c); return true;
    case 0x54d1c6: fn_0054d1c6(c); return true;
    case 0x54d1ca: fn_0054d1ca(c); return true;
    case 0x54d1d1: fn_0054d1d1(c); return true;
    case 0x54d1dd: fn_0054d1dd(c); return true;
    case 0x54d1e3: fn_0054d1e3(c); return true;
    case 0x54d1ed: fn_0054d1ed(c); return true;
    case 0x54d204: fn_0054d204(c); return true;
    case 0x54d20e: fn_0054d20e(c); return true;
    case 0x54d215: fn_0054d215(c); return true;
    case 0x54d21d: fn_0054d21d(c); return true;
    case 0x54d222: fn_0054d222(c); return true;
    case 0x54d22a: fn_0054d22a(c); return true;
    case 0x54d231: fn_0054d231(c); return true;
    case 0x54d240: fn_0054d240(c); return true;
    case 0x54d24d: fn_0054d24d(c); return true;
    case 0x54d24f: fn_0054d24f(c); return true;
    case 0x54d251: fn_0054d251(c); return true;
    case 0x54d25f: fn_0054d25f(c); return true;
    case 0x54d26b: fn_0054d26b(c); return true;
    case 0x54d284: fn_0054d284(c); return true;
    case 0x54d28e: fn_0054d28e(c); return true;
    case 0x54d292: fn_0054d292(c); return true;
    case 0x54d2b6: fn_0054d2b6(c); return true;
    case 0x54d2bc: fn_0054d2bc(c); return true;
    case 0x54d2c0: fn_0054d2c0(c); return true;
    case 0x54d2c6: fn_0054d2c6(c); return true;
    case 0x54d2d9: fn_0054d2d9(c); return true;
    case 0x54d2e1: fn_0054d2e1(c); return true;
    case 0x54d2e9: fn_0054d2e9(c); return true;
    case 0x54d311: fn_0054d311(c); return true;
    case 0x54d330: fn_0054d330(c); return true;
    case 0x54d349: fn_0054d349(c); return true;
    case 0x54d34d: fn_0054d34d(c); return true;
    case 0x54d352: fn_0054d352(c); return true;
    case 0x54d357: fn_0054d357(c); return true;
    case 0x54d35a: fn_0054d35a(c); return true;
    case 0x54d371: fn_0054d371(c); return true;
    case 0x54d378: fn_0054d378(c); return true;
    case 0x54d38e: fn_0054d38e(c); return true;
    case 0x54d3a2: fn_0054d3a2(c); return true;
    case 0x54d3b0: fn_0054d3b0(c); return true;
    case 0x54d3fc: fn_0054d3fc(c); return true;
    case 0x54d41f: fn_0054d41f(c); return true;
    case 0x54d427: fn_0054d427(c); return true;
    case 0x54d430: fn_0054d430(c); return true;
    case 0x54d441: fn_0054d441(c); return true;
    case 0x54d608: fn_0054d608(c); return true;
    case 0x54d60c: fn_0054d60c(c); return true;
    case 0x54d614: fn_0054d614(c); return true;
    case 0x54d622: fn_0054d622(c); return true;
    case 0x54d69d: fn_0054d69d(c); return true;
    case 0x54d6a1: fn_0054d6a1(c); return true;
    case 0x54d6a9: fn_0054d6a9(c); return true;
    case 0x54d6b0: fn_0054d6b0(c); return true;
    case 0x54d6f9: fn_0054d6f9(c); return true;
    case 0x54d6fe: fn_0054d6fe(c); return true;
    case 0x54d707: fn_0054d707(c); return true;
    case 0x54d710: fn_0054d710(c); return true;
    case 0x54d8c9: fn_0054d8c9(c); return true;
    case 0x54d8d1: fn_0054d8d1(c); return true;
    case 0x54d8e0: fn_0054d8e0(c); return true;
    case 0x54d950: fn_0054d950(c); return true;
    case 0x54d955: fn_0054d955(c); return true;
    case 0x54d95d: fn_0054d95d(c); return true;
    case 0x54d966: fn_0054d966(c); return true;
    case 0x54d980: fn_0054d980(c); return true;
    case 0x54db4a: fn_0054db4a(c); return true;
    case 0x54db4e: fn_0054db4e(c); return true;
    case 0x54db56: fn_0054db56(c); return true;
    case 0x54db64: fn_0054db64(c); return true;
    case 0x54dbe0: fn_0054dbe0(c); return true;
    case 0x54dbe4: fn_0054dbe4(c); return true;
    case 0x54dbec: fn_0054dbec(c); return true;
    case 0x54dbf0: fn_0054dbf0(c); return true;
    case 0x54dc3a: fn_0054dc3a(c); return true;
    case 0x54dc3f: fn_0054dc3f(c); return true;
    case 0x54dc48: fn_0054dc48(c); return true;
    case 0x54dc50: fn_0054dc50(c); return true;
    case 0x54de6d: fn_0054de6d(c); return true;
    case 0x54de75: fn_0054de75(c); return true;
    case 0x54deff: fn_0054deff(c); return true;
    case 0x54df1f: fn_0054df1f(c); return true;
    case 0x54df3e: fn_0054df3e(c); return true;
    case 0x54df4f: fn_0054df4f(c); return true;
    case 0x54df53: fn_0054df53(c); return true;
    case 0x54df5e: fn_0054df5e(c); return true;
    case 0x54df80: fn_0054df80(c); return true;
    case 0x54dfa0: fn_0054dfa0(c); return true;
    case 0x54dfa7: fn_0054dfa7(c); return true;
    case 0x54dfb2: fn_0054dfb2(c); return true;
    case 0x54dfb7: fn_0054dfb7(c); return true;
    case 0x54dfbe: fn_0054dfbe(c); return true;
    case 0x54dfc2: fn_0054dfc2(c); return true;
    case 0x54dfc5: fn_0054dfc5(c); return true;
    case 0x54dfc9: fn_0054dfc9(c); return true;
    case 0x54dfdb: fn_0054dfdb(c); return true;
    case 0x54dfe2: fn_0054dfe2(c); return true;
    case 0x54dff5: fn_0054dff5(c); return true;
    case 0x54e002: fn_0054e002(c); return true;
    case 0x54e004: fn_0054e004(c); return true;
    case 0x54e006: fn_0054e006(c); return true;
    case 0x54e00c: fn_0054e00c(c); return true;
    case 0x54e020: fn_0054e020(c); return true;
    case 0x54e02a: fn_0054e02a(c); return true;
    case 0x54e032: fn_0054e032(c); return true;
    case 0x54e039: fn_0054e039(c); return true;
    case 0x54e03f: fn_0054e03f(c); return true;
    case 0x54e04c: fn_0054e04c(c); return true;
    case 0x54e04d: fn_0054e04d(c); return true;
    case 0x54e050: fn_0054e050(c); return true;
    case 0x54e05a: fn_0054e05a(c); return true;
    case 0x54e062: fn_0054e062(c); return true;
    case 0x54e069: fn_0054e069(c); return true;
    case 0x54e06f: fn_0054e06f(c); return true;
    case 0x54e07c: fn_0054e07c(c); return true;
    case 0x54e07d: fn_0054e07d(c); return true;
    case 0x54e080: fn_0054e080(c); return true;
    case 0x54e08c: fn_0054e08c(c); return true;
    case 0x54e0a0: fn_0054e0a0(c); return true;
    case 0x54e0c5: fn_0054e0c5(c); return true;
    case 0x54e0dd: fn_0054e0dd(c); return true;
    case 0x54e0e7: fn_0054e0e7(c); return true;
    case 0x54e0f2: fn_0054e0f2(c); return true;
    case 0x54e0f7: fn_0054e0f7(c); return true;
    case 0x54e0fe: fn_0054e0fe(c); return true;
    case 0x54e102: fn_0054e102(c); return true;
    case 0x54e10c: fn_0054e10c(c); return true;
    case 0x54e11f: fn_0054e11f(c); return true;
    case 0x54e12e: fn_0054e12e(c); return true;
    case 0x54e142: fn_0054e142(c); return true;
    case 0x54e14f: fn_0054e14f(c); return true;
    case 0x54e156: fn_0054e156(c); return true;
    case 0x54e160: fn_0054e160(c); return true;
    case 0x54e170: fn_0054e170(c); return true;
    case 0x54e190: fn_0054e190(c); return true;
    case 0x54e1c7: fn_0054e1c7(c); return true;
    case 0x54e1cd: fn_0054e1cd(c); return true;
    case 0x54e1d1: fn_0054e1d1(c); return true;
    case 0x54e1d5: fn_0054e1d5(c); return true;
    case 0x54e1dd: fn_0054e1dd(c); return true;
    case 0x54e1e0: fn_0054e1e0(c); return true;
    case 0x54e1e7: fn_0054e1e7(c); return true;
    case 0x54e1ed: fn_0054e1ed(c); return true;
    case 0x54e1f1: fn_0054e1f1(c); return true;
    case 0x54e1f5: fn_0054e1f5(c); return true;
    case 0x54e1fd: fn_0054e1fd(c); return true;
    case 0x54e200: fn_0054e200(c); return true;
    case 0x54e207: fn_0054e207(c); return true;
    case 0x54e20d: fn_0054e20d(c); return true;
    case 0x54e211: fn_0054e211(c); return true;
    case 0x54e215: fn_0054e215(c); return true;
    case 0x54e21d: fn_0054e21d(c); return true;
    case 0x54e220: fn_0054e220(c); return true;
    case 0x54e227: fn_0054e227(c); return true;
    case 0x54e22d: fn_0054e22d(c); return true;
    case 0x54e231: fn_0054e231(c); return true;
    case 0x54e235: fn_0054e235(c); return true;
    case 0x54e23d: fn_0054e23d(c); return true;
    case 0x54e240: fn_0054e240(c); return true;
    case 0x54e247: fn_0054e247(c); return true;
    case 0x54e24d: fn_0054e24d(c); return true;
    case 0x54e250: fn_0054e250(c); return true;
    case 0x54e257: fn_0054e257(c); return true;
    case 0x54e261: fn_0054e261(c); return true;
    case 0x54e269: fn_0054e269(c); return true;
    case 0x54e278: fn_0054e278(c); return true;
    case 0x54e27e: fn_0054e27e(c); return true;
    case 0x54e287: fn_0054e287(c); return true;
    case 0x54e293: fn_0054e293(c); return true;
    case 0x54e299: fn_0054e299(c); return true;
    case 0x54e29d: fn_0054e29d(c); return true;
    case 0x54e2a1: fn_0054e2a1(c); return true;
    case 0x54e2a9: fn_0054e2a9(c); return true;
    case 0x54e2b5: fn_0054e2b5(c); return true;
    case 0x54e2bb: fn_0054e2bb(c); return true;
    case 0x54e2bf: fn_0054e2bf(c); return true;
    case 0x54e2c3: fn_0054e2c3(c); return true;
    case 0x54e2cb: fn_0054e2cb(c); return true;
    case 0x54e2d7: fn_0054e2d7(c); return true;
    case 0x54e2dd: fn_0054e2dd(c); return true;
    case 0x54e2e1: fn_0054e2e1(c); return true;
    case 0x54e2e5: fn_0054e2e5(c); return true;
    case 0x54e2ed: fn_0054e2ed(c); return true;
    case 0x54e2f8: fn_0054e2f8(c); return true;
    case 0x54e2fe: fn_0054e2fe(c); return true;
    case 0x54e302: fn_0054e302(c); return true;
    case 0x54e306: fn_0054e306(c); return true;
    case 0x54e30e: fn_0054e30e(c); return true;
    case 0x54e316: fn_0054e316(c); return true;
    case 0x54e340: fn_0054e340(c); return true;
    case 0x54e36d: fn_0054e36d(c); return true;
    case 0x54e374: fn_0054e374(c); return true;
    case 0x54e37a: fn_0054e37a(c); return true;
    case 0x54e37d: fn_0054e37d(c); return true;
    case 0x54e385: fn_0054e385(c); return true;
    case 0x54e3b0: fn_0054e3b0(c); return true;
    case 0x54e3bc: fn_0054e3bc(c); return true;
    case 0x54e3c3: fn_0054e3c3(c); return true;
    case 0x54e3d0: fn_0054e3d0(c); return true;
    case 0x54e3d4: fn_0054e3d4(c); return true;
    case 0x54e3e6: fn_0054e3e6(c); return true;
    case 0x54e3ea: fn_0054e3ea(c); return true;
    case 0x54e3f0: fn_0054e3f0(c); return true;
    case 0x54e3fa: fn_0054e3fa(c); return true;
    case 0x54e3fe: fn_0054e3fe(c); return true;
    case 0x54e402: fn_0054e402(c); return true;
    case 0x54e40a: fn_0054e40a(c); return true;
    case 0x54e410: fn_0054e410(c); return true;
    case 0x54e418: fn_0054e418(c); return true;
    case 0x54e420: fn_0054e420(c); return true;
    case 0x54e451: fn_0054e451(c); return true;
    case 0x54e45e: fn_0054e45e(c); return true;
    case 0x54e462: fn_0054e462(c); return true;
    case 0x54e46c: fn_0054e46c(c); return true;
    case 0x54e470: fn_0054e470(c); return true;
    case 0x54e474: fn_0054e474(c); return true;
    case 0x54e47c: fn_0054e47c(c); return true;
    case 0x54e483: fn_0054e483(c); return true;
    case 0x54e48d: fn_0054e48d(c); return true;
    case 0x54e494: fn_0054e494(c); return true;
    case 0x54e49c: fn_0054e49c(c); return true;
    case 0x54e4a1: fn_0054e4a1(c); return true;
    case 0x54e4a7: fn_0054e4a7(c); return true;
    case 0x54e4ad: fn_0054e4ad(c); return true;
    case 0x54e4b4: fn_0054e4b4(c); return true;
    case 0x54e4be: fn_0054e4be(c); return true;
    case 0x54e4c5: fn_0054e4c5(c); return true;
    case 0x54e4c9: fn_0054e4c9(c); return true;
    case 0x54e4d1: fn_0054e4d1(c); return true;
    case 0x54e4da: fn_0054e4da(c); return true;
    case 0x54e4e4: fn_0054e4e4(c); return true;
    case 0x54e4f5: fn_0054e4f5(c); return true;
    case 0x54e50c: fn_0054e50c(c); return true;
    case 0x54e523: fn_0054e523(c); return true;
    case 0x54e527: fn_0054e527(c); return true;
    case 0x54e533: fn_0054e533(c); return true;
    case 0x54e53b: fn_0054e53b(c); return true;
    case 0x54e547: fn_0054e547(c); return true;
    case 0x54e553: fn_0054e553(c); return true;
    case 0x54e57a: fn_0054e57a(c); return true;
    case 0x54e58a: fn_0054e58a(c); return true;
    case 0x54e593: fn_0054e593(c); return true;
    case 0x54e595: fn_0054e595(c); return true;
    case 0x54e59f: fn_0054e59f(c); return true;
    case 0x54e5a7: fn_0054e5a7(c); return true;
    case 0x54e5a9: fn_0054e5a9(c); return true;
    case 0x54e5b8: fn_0054e5b8(c); return true;
    case 0x54e5cb: fn_0054e5cb(c); return true;
    case 0x54e5df: fn_0054e5df(c); return true;
    case 0x54e5eb: fn_0054e5eb(c); return true;
    case 0x54e610: fn_0054e610(c); return true;
    case 0x54e625: fn_0054e625(c); return true;
    case 0x54e629: fn_0054e629(c); return true;
    case 0x54e631: fn_0054e631(c); return true;
    case 0x54e635: fn_0054e635(c); return true;
    case 0x54e63c: fn_0054e63c(c); return true;
    case 0x54e640: fn_0054e640(c); return true;
    case 0x54e64a: fn_0054e64a(c); return true;
    case 0x54e65e: fn_0054e65e(c); return true;
    case 0x54e662: fn_0054e662(c); return true;
    case 0x54e673: fn_0054e673(c); return true;
    case 0x54e678: fn_0054e678(c); return true;
    case 0x54e67c: fn_0054e67c(c); return true;
    case 0x54e68c: fn_0054e68c(c); return true;
    case 0x54e690: fn_0054e690(c); return true;
    case 0x54e6a6: fn_0054e6a6(c); return true;
    case 0x54e6b5: fn_0054e6b5(c); return true;
    case 0x54e6b8: fn_0054e6b8(c); return true;
    case 0x54e6ce: fn_0054e6ce(c); return true;
    case 0x54e6dd: fn_0054e6dd(c); return true;
    case 0x54e6e0: fn_0054e6e0(c); return true;
    case 0x54e6ff: fn_0054e6ff(c); return true;
    case 0x54e70b: fn_0054e70b(c); return true;
    case 0x54e736: fn_0054e736(c); return true;
    case 0x54e751: fn_0054e751(c); return true;
    case 0x54e76c: fn_0054e76c(c); return true;
    case 0x54e786: fn_0054e786(c); return true;
    case 0x54e78c: fn_0054e78c(c); return true;
    case 0x54e790: fn_0054e790(c); return true;
    case 0x54e7a1: fn_0054e7a1(c); return true;
    case 0x54e7a9: fn_0054e7a9(c); return true;
    case 0x54e7ba: fn_0054e7ba(c); return true;
    case 0x54e7d9: fn_0054e7d9(c); return true;
    case 0x54e7f1: fn_0054e7f1(c); return true;
    case 0x54e7f3: fn_0054e7f3(c); return true;
    case 0x54e80a: fn_0054e80a(c); return true;
    case 0x54e840: fn_0054e840(c); return true;
    case 0x54e847: fn_0054e847(c); return true;
    case 0x54e860: fn_0054e860(c); return true;
    case 0x54e898: fn_0054e898(c); return true;
    case 0x54e89c: fn_0054e89c(c); return true;
    case 0x54e8c0: fn_0054e8c0(c); return true;
    case 0x54e8d4: fn_0054e8d4(c); return true;
    case 0x54e901: fn_0054e901(c); return true;
    case 0x54e90b: fn_0054e90b(c); return true;
    case 0x54e915: fn_0054e915(c); return true;
    case 0x54e937: fn_0054e937(c); return true;
    case 0x54e944: fn_0054e944(c); return true;
    case 0x54e948: fn_0054e948(c); return true;
    case 0x54e952: fn_0054e952(c); return true;
    case 0x54e956: fn_0054e956(c); return true;
    case 0x54e95a: fn_0054e95a(c); return true;
    case 0x54e962: fn_0054e962(c); return true;
    case 0x54e969: fn_0054e969(c); return true;
    case 0x54e973: fn_0054e973(c); return true;
    case 0x54e985: fn_0054e985(c); return true;
    case 0x54e989: fn_0054e989(c); return true;
    case 0x54e991: fn_0054e991(c); return true;
    case 0x54e9b0: fn_0054e9b0(c); return true;
    case 0x54e9ba: fn_0054e9ba(c); return true;
    case 0x54e9c1: fn_0054e9c1(c); return true;
    case 0x54e9cb: fn_0054e9cb(c); return true;
    case 0x54e9d1: fn_0054e9d1(c); return true;
    case 0x54e9d8: fn_0054e9d8(c); return true;
    case 0x54e9dd: fn_0054e9dd(c); return true;
    case 0x54e9e0: fn_0054e9e0(c); return true;
    case 0x54e9e4: fn_0054e9e4(c); return true;
    case 0x54e9e8: fn_0054e9e8(c); return true;
    case 0x54e9f0: fn_0054e9f0(c); return true;
    case 0x54e9f9: fn_0054e9f9(c); return true;
    case 0x54ea00: fn_0054ea00(c); return true;
    case 0x54ea33: fn_0054ea33(c); return true;
    case 0x54ea3a: fn_0054ea3a(c); return true;
    case 0x54ea40: fn_0054ea40(c); return true;
    case 0x54ea43: fn_0054ea43(c); return true;
    case 0x54ea4a: fn_0054ea4a(c); return true;
    case 0x54ea51: fn_0054ea51(c); return true;
    case 0x54ea57: fn_0054ea57(c); return true;
    case 0x54ea5a: fn_0054ea5a(c); return true;
    case 0x54ea6b: fn_0054ea6b(c); return true;
    case 0x54ea80: fn_0054ea80(c); return true;
    case 0x54eaac: fn_0054eaac(c); return true;
    case 0x54eab8: fn_0054eab8(c); return true;
    case 0x54eabf: fn_0054eabf(c); return true;
    case 0x54eace: fn_0054eace(c); return true;
    case 0x54ead5: fn_0054ead5(c); return true;
    case 0x54ead7: fn_0054ead7(c); return true;
    case 0x54ead9: fn_0054ead9(c); return true;
    case 0x54eaec: fn_0054eaec(c); return true;
    case 0x54eb01: fn_0054eb01(c); return true;
    case 0x54eb08: fn_0054eb08(c); return true;
    case 0x54eb13: fn_0054eb13(c); return true;
    case 0x54eb15: fn_0054eb15(c); return true;
    case 0x54eb29: fn_0054eb29(c); return true;
    case 0x54eb33: fn_0054eb33(c); return true;
    case 0x54eb3f: fn_0054eb3f(c); return true;
    case 0x54eb5e: fn_0054eb5e(c); return true;
    case 0x54eb6e: fn_0054eb6e(c); return true;
    case 0x54eb76: fn_0054eb76(c); return true;
    case 0x54eb87: fn_0054eb87(c); return true;
    case 0x54eb9b: fn_0054eb9b(c); return true;
    case 0x54eba9: fn_0054eba9(c); return true;
    case 0x54ebb6: fn_0054ebb6(c); return true;
    case 0x54ebc0: fn_0054ebc0(c); return true;
    case 0x54ebce: fn_0054ebce(c); return true;
    case 0x54ebdb: fn_0054ebdb(c); return true;
    case 0x54ebe0: fn_0054ebe0(c); return true;
    case 0x54ebe2: fn_0054ebe2(c); return true;
    case 0x54ebe4: fn_0054ebe4(c); return true;
    case 0x54ebf0: fn_0054ebf0(c); return true;
    case 0x54ebf8: fn_0054ebf8(c); return true;
    case 0x54ebfd: fn_0054ebfd(c); return true;
    case 0x54ec07: fn_0054ec07(c); return true;
    case 0x54ec13: fn_0054ec13(c); return true;
    case 0x54ec1c: fn_0054ec1c(c); return true;
    case 0x54ec27: fn_0054ec27(c); return true;
    case 0x54ec32: fn_0054ec32(c); return true;
    case 0x54ec40: fn_0054ec40(c); return true;
    case 0x54ec4b: fn_0054ec4b(c); return true;
    case 0x54ec58: fn_0054ec58(c); return true;
    case 0x54ec66: fn_0054ec66(c); return true;
    case 0x54ec74: fn_0054ec74(c); return true;
    case 0x54ec77: fn_0054ec77(c); return true;
    case 0x54ec83: fn_0054ec83(c); return true;
    case 0x54ec8d: fn_0054ec8d(c); return true;
    case 0x54eca0: fn_0054eca0(c); return true;
    case 0x54eca7: fn_0054eca7(c); return true;
    case 0x54ecab: fn_0054ecab(c); return true;
    case 0x54ecb6: fn_0054ecb6(c); return true;
    case 0x54ecc7: fn_0054ecc7(c); return true;
    case 0x54ecd8: fn_0054ecd8(c); return true;
    case 0x54ecef: fn_0054ecef(c); return true;
    case 0x54ecfa: fn_0054ecfa(c); return true;
    case 0x54ed0b: fn_0054ed0b(c); return true;
    case 0x54ed11: fn_0054ed11(c); return true;
    case 0x54ed16: fn_0054ed16(c); return true;
    case 0x54ed18: fn_0054ed18(c); return true;
    case 0x54ed2a: fn_0054ed2a(c); return true;
    case 0x54ed45: fn_0054ed45(c); return true;
    case 0x54ed4c: fn_0054ed4c(c); return true;
    case 0x54ed63: fn_0054ed63(c); return true;
    case 0x54ed6a: fn_0054ed6a(c); return true;
    case 0x54ed6e: fn_0054ed6e(c); return true;
    case 0x54ed70: fn_0054ed70(c); return true;
    case 0x54ed80: fn_0054ed80(c); return true;
    case 0x54ed88: fn_0054ed88(c); return true;
    case 0x54ed90: fn_0054ed90(c); return true;
    case 0x54ed97: fn_0054ed97(c); return true;
    case 0x54edaa: fn_0054edaa(c); return true;
    case 0x54edb2: fn_0054edb2(c); return true;
    case 0x54edb4: fn_0054edb4(c); return true;
    case 0x54edb6: fn_0054edb6(c); return true;
    case 0x54edc6: fn_0054edc6(c); return true;
    case 0x54edcb: fn_0054edcb(c); return true;
    case 0x54edd2: fn_0054edd2(c); return true;
    case 0x54ede5: fn_0054ede5(c); return true;
    case 0x54eded: fn_0054eded(c); return true;
    case 0x54edef: fn_0054edef(c); return true;
    case 0x54edf1: fn_0054edf1(c); return true;
    case 0x54ee01: fn_0054ee01(c); return true;
    case 0x54ee1d: fn_0054ee1d(c); return true;
    case 0x54ee2a: fn_0054ee2a(c); return true;
    case 0x54ee3b: fn_0054ee3b(c); return true;
    case 0x54ee55: fn_0054ee55(c); return true;
    case 0x54ee6a: fn_0054ee6a(c); return true;
    case 0x54ee78: fn_0054ee78(c); return true;
    case 0x54ee7a: fn_0054ee7a(c); return true;
    case 0x54ee7c: fn_0054ee7c(c); return true;
    case 0x54ee92: fn_0054ee92(c); return true;
    case 0x54ee96: fn_0054ee96(c); return true;
    case 0x54eea0: fn_0054eea0(c); return true;
    case 0x54eeb3: fn_0054eeb3(c); return true;
    case 0x54eec6: fn_0054eec6(c); return true;
    case 0x54ef21: fn_0054ef21(c); return true;
    case 0x54ef25: fn_0054ef25(c); return true;
    case 0x54ef2c: fn_0054ef2c(c); return true;
    case 0x54ef32: fn_0054ef32(c); return true;
    case 0x54ef35: fn_0054ef35(c); return true;
    case 0x54ef37: fn_0054ef37(c); return true;
    case 0x54ef3e: fn_0054ef3e(c); return true;
    case 0x54ef45: fn_0054ef45(c); return true;
    case 0x54ef50: fn_0054ef50(c); return true;
    case 0x54ef7d: fn_0054ef7d(c); return true;
    case 0x54ef81: fn_0054ef81(c); return true;
    case 0x54ef98: fn_0054ef98(c); return true;
    case 0x54efb0: fn_0054efb0(c); return true;
    case 0x54efb8: fn_0054efb8(c); return true;
    case 0x54efbf: fn_0054efbf(c); return true;
    case 0x54efc5: fn_0054efc5(c); return true;
    case 0x54efc8: fn_0054efc8(c); return true;
    case 0x54efd0: fn_0054efd0(c); return true;
    case 0x54efdc: fn_0054efdc(c); return true;
    case 0x54efe2: fn_0054efe2(c); return true;
    case 0x54effe: fn_0054effe(c); return true;
    case 0x54f00c: fn_0054f00c(c); return true;
    case 0x54f030: fn_0054f030(c); return true;
    case 0x54f067: fn_0054f067(c); return true;
    case 0x54f074: fn_0054f074(c); return true;
    case 0x54f086: fn_0054f086(c); return true;
    case 0x54f094: fn_0054f094(c); return true;
    case 0x54f0ad: fn_0054f0ad(c); return true;
    case 0x54f0c8: fn_0054f0c8(c); return true;
    case 0x54f0f0: fn_0054f0f0(c); return true;
    case 0x54f100: fn_0054f100(c); return true;
    case 0x54f106: fn_0054f106(c); return true;
    case 0x54f109: fn_0054f109(c); return true;
    case 0x54f120: fn_0054f120(c); return true;
    case 0x54f12f: fn_0054f12f(c); return true;
    case 0x54f13c: fn_0054f13c(c); return true;
    case 0x54f151: fn_0054f151(c); return true;
    case 0x54f166: fn_0054f166(c); return true;
    case 0x54f171: fn_0054f171(c); return true;
    case 0x54f178: fn_0054f178(c); return true;
    case 0x54f17e: fn_0054f17e(c); return true;
    case 0x54f184: fn_0054f184(c); return true;
    case 0x54f192: fn_0054f192(c); return true;
    case 0x54f1c2: fn_0054f1c2(c); return true;
    case 0x54f1c6: fn_0054f1c6(c); return true;
    case 0x54f2ad: fn_0054f2ad(c); return true;
    case 0x54f2b9: fn_0054f2b9(c); return true;
    case 0x54f2bd: fn_0054f2bd(c); return true;
    case 0x54f2d0: fn_0054f2d0(c); return true;
    case 0x54f30f: fn_0054f30f(c); return true;
    case 0x54f312: fn_0054f312(c); return true;
    case 0x54f313: fn_0054f313(c); return true;
    case 0x54f320: fn_0054f320(c); return true;
    case 0x54f35b: fn_0054f35b(c); return true;
    case 0x54f364: fn_0054f364(c); return true;
    case 0x54f37e: fn_0054f37e(c); return true;
    case 0x54f3a0: fn_0054f3a0(c); return true;
    case 0x54f3b0: fn_0054f3b0(c); return true;
    case 0x54f3b6: fn_0054f3b6(c); return true;
    case 0x54f3b9: fn_0054f3b9(c); return true;
    case 0x54f3d0: fn_0054f3d0(c); return true;
    case 0x54f3e3: fn_0054f3e3(c); return true;
    case 0x54f3ef: fn_0054f3ef(c); return true;
    case 0x54f3fc: fn_0054f3fc(c); return true;
    case 0x54f403: fn_0054f403(c); return true;
    case 0x54f40b: fn_0054f40b(c); return true;
    case 0x54f420: fn_0054f420(c); return true;
    case 0x54f435: fn_0054f435(c); return true;
    case 0x54f43c: fn_0054f43c(c); return true;
    case 0x54f443: fn_0054f443(c); return true;
    case 0x54f44c: fn_0054f44c(c); return true;
    case 0x54f450: fn_0054f450(c); return true;
    case 0x54f4b9: fn_0054f4b9(c); return true;
    case 0x54f4ba: fn_0054f4ba(c); return true;
    case 0x54f4d0: fn_0054f4d0(c); return true;
    case 0x54f4e0: fn_0054f4e0(c); return true;
    case 0x54f4e6: fn_0054f4e6(c); return true;
    case 0x54f4e9: fn_0054f4e9(c); return true;
    case 0x54f4f0: fn_0054f4f0(c); return true;
    case 0x54f4f8: fn_0054f4f8(c); return true;
    case 0x54f4ff: fn_0054f4ff(c); return true;
    case 0x54f505: fn_0054f505(c); return true;
    case 0x54f508: fn_0054f508(c); return true;
    case 0x54f510: fn_0054f510(c); return true;
    case 0x54f521: fn_0054f521(c); return true;
    case 0x54f52d: fn_0054f52d(c); return true;
    case 0x54f542: fn_0054f542(c); return true;
    case 0x54f557: fn_0054f557(c); return true;
    case 0x54f562: fn_0054f562(c); return true;
    case 0x54f569: fn_0054f569(c); return true;
    case 0x54f56b: fn_0054f56b(c); return true;
    case 0x54f589: fn_0054f589(c); return true;
    case 0x54f5a0: fn_0054f5a0(c); return true;
    case 0x54f76e: fn_0054f76e(c); return true;
    case 0x54f776: fn_0054f776(c); return true;
    case 0x54f77a: fn_0054f77a(c); return true;
    case 0x54f784: fn_0054f784(c); return true;
    case 0x54f7f8: fn_0054f7f8(c); return true;
    case 0x54f7fb: fn_0054f7fb(c); return true;
    case 0x54f810: fn_0054f810(c); return true;
    case 0x54f818: fn_0054f818(c); return true;
    case 0x54f81f: fn_0054f81f(c); return true;
    case 0x54f825: fn_0054f825(c); return true;
    case 0x54f828: fn_0054f828(c); return true;
    case 0x54f830: fn_0054f830(c); return true;
    case 0x54f844: fn_0054f844(c); return true;
    case 0x54f850: fn_0054f850(c); return true;
    case 0x54f85c: fn_0054f85c(c); return true;
    case 0x54f871: fn_0054f871(c); return true;
    case 0x54f886: fn_0054f886(c); return true;
    case 0x54f891: fn_0054f891(c); return true;
    case 0x54f896: fn_0054f896(c); return true;
    case 0x54f89e: fn_0054f89e(c); return true;
    case 0x54f8ac: fn_0054f8ac(c); return true;
    case 0x54f8af: fn_0054f8af(c); return true;
    case 0x54f8b3: fn_0054f8b3(c); return true;
    case 0x54f958: fn_0054f958(c); return true;
    case 0x54f959: fn_0054f959(c); return true;
    case 0x54f95a: fn_0054f95a(c); return true;
    case 0x54f970: fn_0054f970(c); return true;
    case 0x54f981: fn_0054f981(c); return true;
    case 0x54f990: fn_0054f990(c); return true;
    case 0x54f9c3: fn_0054f9c3(c); return true;
    case 0x54f9c5: fn_0054f9c5(c); return true;
    case 0x54f9cf: fn_0054f9cf(c); return true;
    case 0x54f9d5: fn_0054f9d5(c); return true;
    case 0x54f9dd: fn_0054f9dd(c); return true;
    case 0x54f9e6: fn_0054f9e6(c); return true;
    case 0x54f9e9: fn_0054f9e9(c); return true;
    case 0x54f9f0: fn_0054f9f0(c); return true;
    case 0x54f9f2: fn_0054f9f2(c); return true;
    case 0x54f9fc: fn_0054f9fc(c); return true;
    case 0x54fa02: fn_0054fa02(c); return true;
    case 0x54fa0a: fn_0054fa0a(c); return true;
    case 0x54fa13: fn_0054fa13(c); return true;
    case 0x54fa16: fn_0054fa16(c); return true;
    case 0x54fa1d: fn_0054fa1d(c); return true;
    case 0x54fa20: fn_0054fa20(c); return true;
    case 0x54fa2a: fn_0054fa2a(c); return true;
    case 0x54fa30: fn_0054fa30(c); return true;
    case 0x54fa38: fn_0054fa38(c); return true;
    case 0x54fa41: fn_0054fa41(c); return true;
    case 0x54fa44: fn_0054fa44(c); return true;
    case 0x54fa4b: fn_0054fa4b(c); return true;
    case 0x54fa51: fn_0054fa51(c); return true;
    case 0x54fa57: fn_0054fa57(c); return true;
    case 0x54fa60: fn_0054fa60(c); return true;
    case 0x54fa63: fn_0054fa63(c); return true;
    case 0x54fa74: fn_0054fa74(c); return true;
    case 0x54fa90: fn_0054fa90(c); return true;
    case 0x54faa0: fn_0054faa0(c); return true;
    case 0x54faa7: fn_0054faa7(c); return true;
    case 0x54fab0: fn_0054fab0(c); return true;
    case 0x54fab5: fn_0054fab5(c); return true;
    case 0x54fabb: fn_0054fabb(c); return true;
    case 0x54fac0: fn_0054fac0(c); return true;
    case 0x54fac7: fn_0054fac7(c); return true;
    case 0x54fad0: fn_0054fad0(c); return true;
    case 0x54fad5: fn_0054fad5(c); return true;
    case 0x54fadb: fn_0054fadb(c); return true;
    case 0x54fae0: fn_0054fae0(c); return true;
    case 0x54fae7: fn_0054fae7(c); return true;
    case 0x54faf0: fn_0054faf0(c); return true;
    case 0x54faf5: fn_0054faf5(c); return true;
    case 0x54fafb: fn_0054fafb(c); return true;
    case 0x54fb00: fn_0054fb00(c); return true;
    case 0x54fb07: fn_0054fb07(c); return true;
    case 0x54fb10: fn_0054fb10(c); return true;
    case 0x54fb15: fn_0054fb15(c); return true;
    case 0x54fb1b: fn_0054fb1b(c); return true;
    case 0x54fb20: fn_0054fb20(c); return true;
    case 0x54fb2d: fn_0054fb2d(c); return true;
    case 0x54fb34: fn_0054fb34(c); return true;
    case 0x54fb52: fn_0054fb52(c); return true;
    case 0x54fb55: fn_0054fb55(c); return true;
    case 0x54fb73: fn_0054fb73(c); return true;
    case 0x54fb76: fn_0054fb76(c); return true;
    case 0x54fb94: fn_0054fb94(c); return true;
    case 0x54fb97: fn_0054fb97(c); return true;
    case 0x54fbb5: fn_0054fbb5(c); return true;
    case 0x54fbd0: fn_0054fbd0(c); return true;
    case 0x54fbda: fn_0054fbda(c); return true;
    case 0x54fbde: fn_0054fbde(c); return true;
    case 0x54fbf9: fn_0054fbf9(c); return true;
    case 0x54fc00: fn_0054fc00(c); return true;
    case 0x54fc0a: fn_0054fc0a(c); return true;
    case 0x54fc0e: fn_0054fc0e(c); return true;
    case 0x54fc29: fn_0054fc29(c); return true;
    case 0x54fc30: fn_0054fc30(c); return true;
    case 0x54fc3a: fn_0054fc3a(c); return true;
    case 0x54fc3e: fn_0054fc3e(c); return true;
    case 0x54fc59: fn_0054fc59(c); return true;
    case 0x54fc60: fn_0054fc60(c); return true;
    case 0x54fc6a: fn_0054fc6a(c); return true;
    case 0x54fc6e: fn_0054fc6e(c); return true;
    case 0x54fc89: fn_0054fc89(c); return true;
    case 0x54fc90: fn_0054fc90(c); return true;
    case 0x54fc9d: fn_0054fc9d(c); return true;
    case 0x54fca4: fn_0054fca4(c); return true;
    case 0x54fcc2: fn_0054fcc2(c); return true;
    case 0x54fcc5: fn_0054fcc5(c); return true;
    case 0x54fce3: fn_0054fce3(c); return true;
    case 0x54fce6: fn_0054fce6(c); return true;
    case 0x54fd04: fn_0054fd04(c); return true;
    case 0x54fd07: fn_0054fd07(c); return true;
    case 0x54fd25: fn_0054fd25(c); return true;
    case 0x54fd40: fn_0054fd40(c); return true;
    case 0x54fd4a: fn_0054fd4a(c); return true;
    case 0x54fd4e: fn_0054fd4e(c); return true;
    case 0x54fd69: fn_0054fd69(c); return true;
    case 0x54fd70: fn_0054fd70(c); return true;
    case 0x54fd7a: fn_0054fd7a(c); return true;
    case 0x54fd7e: fn_0054fd7e(c); return true;
    case 0x54fd99: fn_0054fd99(c); return true;
    case 0x54fda0: fn_0054fda0(c); return true;
    case 0x54fdaa: fn_0054fdaa(c); return true;
    case 0x54fdae: fn_0054fdae(c); return true;
    case 0x54fdc9: fn_0054fdc9(c); return true;
    case 0x54fdd0: fn_0054fdd0(c); return true;
    case 0x54fdda: fn_0054fdda(c); return true;
    case 0x54fdde: fn_0054fdde(c); return true;
    case 0x54fdf9: fn_0054fdf9(c); return true;
    case 0x54fe00: fn_0054fe00(c); return true;
    case 0x54fe32: fn_0054fe32(c); return true;
    case 0x54fe38: fn_0054fe38(c); return true;
    case 0x54fe49: fn_0054fe49(c); return true;
    case 0x54fe60: fn_0054fe60(c); return true;
    case 0x54fe70: fn_0054fe70(c); return true;
    case 0x54fe77: fn_0054fe77(c); return true;
    case 0x54fe80: fn_0054fe80(c); return true;
    case 0x54fe88: fn_0054fe88(c); return true;
    case 0x54fe99: fn_0054fe99(c); return true;
    case 0x54feab: fn_0054feab(c); return true;
    case 0x54feac: fn_0054feac(c); return true;
    case 0x54fead: fn_0054fead(c); return true;
    case 0x54feb0: fn_0054feb0(c); return true;
    case 0x54fec0: fn_0054fec0(c); return true;
    case 0x54fec6: fn_0054fec6(c); return true;
    case 0x54fec9: fn_0054fec9(c); return true;
    case 0x54fee0: fn_0054fee0(c); return true;
    case 0x54fef0: fn_0054fef0(c); return true;
    case 0x54fef8: fn_0054fef8(c); return true;
    case 0x54fefe: fn_0054fefe(c); return true;
    case 0x54ff10: fn_0054ff10(c); return true;
    case 0x54ff17: fn_0054ff17(c); return true;
    case 0x54ff18: fn_0054ff18(c); return true;
    case 0x54ff30: fn_0054ff30(c); return true;
    case 0x54ff38: fn_0054ff38(c); return true;
    case 0x54ff3f: fn_0054ff3f(c); return true;
    case 0x54ff45: fn_0054ff45(c); return true;
    case 0x54ff48: fn_0054ff48(c); return true;
    case 0x54ff50: fn_0054ff50(c); return true;
    case 0x54ff58: fn_0054ff58(c); return true;
    case 0x54ff5f: fn_0054ff5f(c); return true;
    case 0x54ff65: fn_0054ff65(c); return true;
    case 0x54ff68: fn_0054ff68(c); return true;
    case 0x54ff70: fn_0054ff70(c); return true;
    case 0x54ff77: fn_0054ff77(c); return true;
    case 0x54ff81: fn_0054ff81(c); return true;
    case 0x54ff89: fn_0054ff89(c); return true;
    case 0x54ff9a: fn_0054ff9a(c); return true;
    case 0x54ffac: fn_0054ffac(c); return true;
    case 0x54ffad: fn_0054ffad(c); return true;
    case 0x54ffae: fn_0054ffae(c); return true;
    case 0x54ffc0: fn_0054ffc0(c); return true;
    case 0x54ffe6: fn_0054ffe6(c); return true;
    default: return false;
    }
}
