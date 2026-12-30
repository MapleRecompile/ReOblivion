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
__attribute__((noinline)) void fn_008cdeed(X86 *RECOMP_CTX c) {
    {   /* 008cdeed CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdef2u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cdeedu; recomp_jump(c, 0x8cdef2u); return;
}
__attribute__((noinline)) void fn_008cdef2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cdef2 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cdef6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdef8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdefa PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdefc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdefd CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdf02u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cdefdu; recomp_jump(c, 0x8cdf02u); return;
}
__attribute__((noinline)) void fn_008cdf02(X86 *RECOMP_CTX c) {
    {   /* 008cdf02 ADD ESP,0x10 */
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
    {   /* 008cdf05 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdf06 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cdf08 MOV ECX,ESI */
    {   /* 008cdf0a CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdf0fu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cdf0au; recomp_jump(c, 0x8cdf0fu); return;
}
__attribute__((noinline)) void fn_008cdf0f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x278u);  /* 008cdf0f LEA ECX,dword ptr [ESP + 0x278] */
    {   /* 008cdf16 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdf17 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdf1cu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cdf17u; recomp_jump(c, 0x8cdf1cu); return;
}
__attribute__((noinline)) void fn_008cdf1c(X86 *RECOMP_CTX c) {
    {   /* 008cdf1c ADD ESP,0x4 */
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
    {   /* 008cdf1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cdf20 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x56u));  /* 008cdf24 MOV byte ptr [ESP + 0x394],0x56 */
    {   /* 008cdf2c CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdf31u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cdf2cu; recomp_jump(c, 0x8cdf31u); return;
}
__attribute__((noinline)) void fn_008cdf31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x278u));  /* 008cdf31 MOV EAX,dword ptr [ESP + 0x278] */
    {   /* 008cdf38 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cdf3a MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cdf42u; recomp_jump(c, 0x8cdf5au); return; }  /* 008cdf42 JE 0x8cdf5a */
    c->eip = 0x8cdf42u; recomp_jump(c, 0x8cdf44u); return;
}
__attribute__((noinline)) void fn_008cdf44(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cdf44 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cdf47 MOV ECX,EAX */
    {   /* 008cdf49 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cdf4c DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cdf4d MOV EDX,EDI */
    {   /* 008cdf4f CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cdf51 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cdf53u; recomp_jump(c, 0x8cdf5au); return; }  /* 008cdf53 JNE 0x8cdf5a */
    c->eip = 0x8cdf53u; recomp_jump(c, 0x8cdf55u); return;
}
__attribute__((noinline)) void fn_008cdf55(X86 *RECOMP_CTX c) {
    {   /* 008cdf55 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdf5au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cdf55u; recomp_jump(c, 0x8cdf5au); return;
}
__attribute__((noinline)) void fn_008cdf5a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cdf5a MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cdf5e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdf60 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdf62 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdf64 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdf65 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdf6au);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cdf65u; recomp_jump(c, 0x8cdf6au); return;
}
__attribute__((noinline)) void fn_008cdf6a(X86 *RECOMP_CTX c) {
    {   /* 008cdf6a ADD ESP,0x10 */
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
    {   /* 008cdf6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdf6e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cdf70 MOV ECX,ESI */
    {   /* 008cdf72 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdf77u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cdf72u; recomp_jump(c, 0x8cdf77u); return;
}
__attribute__((noinline)) void fn_008cdf77(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x170u);  /* 008cdf77 LEA EDX,dword ptr [ESP + 0x170] */
    {   /* 008cdf7e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdf7f CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdf84u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cdf7fu; recomp_jump(c, 0x8cdf84u); return;
}
__attribute__((noinline)) void fn_008cdf84(X86 *RECOMP_CTX c) {
    {   /* 008cdf84 ADD ESP,0x4 */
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
    {   /* 008cdf87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cdf88 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x57u));  /* 008cdf8c MOV byte ptr [ESP + 0x394],0x57 */
    {   /* 008cdf94 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdf99u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cdf94u; recomp_jump(c, 0x8cdf99u); return;
}
__attribute__((noinline)) void fn_008cdf99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x170u));  /* 008cdf99 MOV EAX,dword ptr [ESP + 0x170] */
    {   /* 008cdfa0 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cdfa2 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cdfaau; recomp_jump(c, 0x8cdfc2u); return; }  /* 008cdfaa JE 0x8cdfc2 */
    c->eip = 0x8cdfaau; recomp_jump(c, 0x8cdfacu); return;
}
__attribute__((noinline)) void fn_008cdfac(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cdfac MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cdfaf MOV ECX,EAX */
    {   /* 008cdfb1 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cdfb4 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cdfb5 MOV EDX,EDI */
    {   /* 008cdfb7 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cdfb9 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cdfbbu; recomp_jump(c, 0x8cdfc2u); return; }  /* 008cdfbb JNE 0x8cdfc2 */
    c->eip = 0x8cdfbbu; recomp_jump(c, 0x8cdfbdu); return;
}
__attribute__((noinline)) void fn_008cdfbd(X86 *RECOMP_CTX c) {
    {   /* 008cdfbd CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdfc2u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cdfbdu; recomp_jump(c, 0x8cdfc2u); return;
}
__attribute__((noinline)) void fn_008cdfc2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cdfc2 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cdfc6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdfc7 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdfc9 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdfcb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdfcc CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdfd1u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cdfccu; recomp_jump(c, 0x8cdfd1u); return;
}
__attribute__((noinline)) void fn_008cdfd1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f420u);  /* 008cdfd1 MOV EAX,dword ptr [0xb4f420] */
    {   /* 008cdfd6 ADD ESP,0x10 */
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
    {   /* 008cdfd9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008cdfda MOV ECX,EDI */
    {   /* 008cdfdc CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdfe1u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8cdfdcu; recomp_jump(c, 0x8cdfe1u); return;
}
__attribute__((noinline)) void fn_008cdfe1(X86 *RECOMP_CTX c) {
    {   /* 008cdfe1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdfe2 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cdfe4 MOV ECX,ESI */
    {   /* 008cdfe6 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdfebu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cdfe6u; recomp_jump(c, 0x8cdfebu); return;
}
__attribute__((noinline)) void fn_008cdfeb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x300u);  /* 008cdfeb LEA ECX,dword ptr [ESP + 0x300] */
    {   /* 008cdff2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cdff3 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cdff8u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cdff3u; recomp_jump(c, 0x8cdff8u); return;
}
__attribute__((noinline)) void fn_008cdff8(X86 *RECOMP_CTX c) {
    {   /* 008cdff8 ADD ESP,0x4 */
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
    {   /* 008cdffb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cdffc LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x58u));  /* 008ce000 MOV byte ptr [ESP + 0x394],0x58 */
    {   /* 008ce008 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce00du);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce008u; recomp_jump(c, 0x8ce00du); return;
}
__attribute__((noinline)) void fn_008ce00d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x300u));  /* 008ce00d MOV EAX,dword ptr [ESP + 0x300] */
    {   /* 008ce014 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce016 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce01eu; recomp_jump(c, 0x8ce036u); return; }  /* 008ce01e JE 0x8ce036 */
    c->eip = 0x8ce01eu; recomp_jump(c, 0x8ce020u); return;
}
__attribute__((noinline)) void fn_008ce020(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce020 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce023 MOV ECX,EAX */
    {   /* 008ce025 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce028 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce029 MOV EDX,EDI */
    {   /* 008ce02b CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce02d MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce02fu; recomp_jump(c, 0x8ce036u); return; }  /* 008ce02f JNE 0x8ce036 */
    c->eip = 0x8ce02fu; recomp_jump(c, 0x8ce031u); return;
}
__attribute__((noinline)) void fn_008ce031(X86 *RECOMP_CTX c) {
    {   /* 008ce031 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce036u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce031u; recomp_jump(c, 0x8ce036u); return;
}
__attribute__((noinline)) void fn_008ce036(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce036 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce03a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce03c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce03e PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce040 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce041 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce046u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce041u; recomp_jump(c, 0x8ce046u); return;
}
__attribute__((noinline)) void fn_008ce046(X86 *RECOMP_CTX c) {
    {   /* 008ce046 ADD ESP,0x10 */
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
    {   /* 008ce049 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce04a PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce04c MOV ECX,ESI */
    {   /* 008ce04e CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce053u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce04eu; recomp_jump(c, 0x8ce053u); return;
}
__attribute__((noinline)) void fn_008ce053(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x178u);  /* 008ce053 LEA EDX,dword ptr [ESP + 0x178] */
    {   /* 008ce05a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce05b CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce060u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce05bu; recomp_jump(c, 0x8ce060u); return;
}
__attribute__((noinline)) void fn_008ce060(X86 *RECOMP_CTX c) {
    {   /* 008ce060 ADD ESP,0x4 */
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
    {   /* 008ce063 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce064 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x59u));  /* 008ce068 MOV byte ptr [ESP + 0x394],0x59 */
    {   /* 008ce070 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce075u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce070u; recomp_jump(c, 0x8ce075u); return;
}
__attribute__((noinline)) void fn_008ce075(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x178u));  /* 008ce075 MOV EAX,dword ptr [ESP + 0x178] */
    {   /* 008ce07c CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce07e MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce086u; recomp_jump(c, 0x8ce09eu); return; }  /* 008ce086 JE 0x8ce09e */
    c->eip = 0x8ce086u; recomp_jump(c, 0x8ce088u); return;
}
__attribute__((noinline)) void fn_008ce088(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce088 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce08b MOV ECX,EAX */
    {   /* 008ce08d ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce090 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce091 MOV EDX,EDI */
    {   /* 008ce093 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce095 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce097u; recomp_jump(c, 0x8ce09eu); return; }  /* 008ce097 JNE 0x8ce09e */
    c->eip = 0x8ce097u; recomp_jump(c, 0x8ce099u); return;
}
__attribute__((noinline)) void fn_008ce099(X86 *RECOMP_CTX c) {
    {   /* 008ce099 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce09eu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce099u; recomp_jump(c, 0x8ce09eu); return;
}
__attribute__((noinline)) void fn_008ce09e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce09e MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce0a2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce0a3 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce0a5 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce0a7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce0a8 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce0adu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce0a8u; recomp_jump(c, 0x8ce0adu); return;
}
__attribute__((noinline)) void fn_008ce0ad(X86 *RECOMP_CTX c) {
    {   /* 008ce0ad ADD ESP,0x10 */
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
    {   /* 008ce0b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce0b1 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce0b3 MOV ECX,ESI */
    {   /* 008ce0b5 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce0bau);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce0b5u; recomp_jump(c, 0x8ce0bau); return;
}
__attribute__((noinline)) void fn_008ce0ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51610u);  /* 008ce0ba MOV EAX,dword ptr [0xb51610] */
    {   /* 008ce0bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce0c0 MOV ECX,ESI */
    {   /* 008ce0c2 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce0c7u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8ce0c2u; recomp_jump(c, 0x8ce0c7u); return;
}
__attribute__((noinline)) void fn_008ce0c7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb51888u);  /* 008ce0c7 MOV ECX,dword ptr [0xb51888] */
    {   /* 008ce0cd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce0ce MOV ECX,ESI */
    {   /* 008ce0d0 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce0d5u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8ce0d0u; recomp_jump(c, 0x8ce0d5u); return;
}
__attribute__((noinline)) void fn_008ce0d5(X86 *RECOMP_CTX c) {
    {   /* 008ce0d5 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce0d8u; recomp_jump(c, 0x8ce0e2u); return; }  /* 008ce0d8 JNE 0x8ce0e2 */
    c->eip = 0x8ce0d8u; recomp_jump(c, 0x8ce0dau); return;
}
__attribute__((noinline)) void fn_008ce0da(X86 *RECOMP_CTX c) {
    {   /* 008ce0da CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce0dfu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce0dau; recomp_jump(c, 0x8ce0dfu); return;
}
__attribute__((noinline)) void fn_008ce0df(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce0df MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce0dfu; recomp_jump(c, 0x8ce0e2u); return;
}
__attribute__((noinline)) void fn_008ce0e2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce0e2 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce0e5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce0e6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce0e7 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce0e9 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce0eeu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce0e9u; recomp_jump(c, 0x8ce0eeu); return;
}
__attribute__((noinline)) void fn_008ce0ee(X86 *RECOMP_CTX c) {
    {   /* 008ce0ee CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce0f1u; recomp_jump(c, 0x8ce0fbu); return; }  /* 008ce0f1 JNE 0x8ce0fb */
    c->eip = 0x8ce0f1u; recomp_jump(c, 0x8ce0f3u); return;
}
__attribute__((noinline)) void fn_008ce0f3(X86 *RECOMP_CTX c) {
    {   /* 008ce0f3 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce0f8u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce0f3u; recomp_jump(c, 0x8ce0f8u); return;
}
__attribute__((noinline)) void fn_008ce0f8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce0f8 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce0f8u; recomp_jump(c, 0x8ce0fbu); return;
}
__attribute__((noinline)) void fn_008ce0fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce0fb MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce0fe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce0ff PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce100 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce102 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce107u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce102u; recomp_jump(c, 0x8ce107u); return;
}
__attribute__((noinline)) void fn_008ce107(X86 *RECOMP_CTX c) {
    {   /* 008ce107 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce10au; recomp_jump(c, 0x8ce114u); return; }  /* 008ce10a JNE 0x8ce114 */
    c->eip = 0x8ce10au; recomp_jump(c, 0x8ce10cu); return;
}
__attribute__((noinline)) void fn_008ce10c(X86 *RECOMP_CTX c) {
    {   /* 008ce10c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce111u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce10cu; recomp_jump(c, 0x8ce111u); return;
}
__attribute__((noinline)) void fn_008ce111(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce111 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce111u; recomp_jump(c, 0x8ce114u); return;
}
__attribute__((noinline)) void fn_008ce114(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce114 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce117 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce118 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce11a PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce11c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce121u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce11cu; recomp_jump(c, 0x8ce121u); return;
}
__attribute__((noinline)) void fn_008ce121(X86 *RECOMP_CTX c) {
    {   /* 008ce121 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce124u; recomp_jump(c, 0x8ce12eu); return; }  /* 008ce124 JNE 0x8ce12e */
    c->eip = 0x8ce124u; recomp_jump(c, 0x8ce126u); return;
}
__attribute__((noinline)) void fn_008ce126(X86 *RECOMP_CTX c) {
    {   /* 008ce126 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce12bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce126u; recomp_jump(c, 0x8ce12bu); return;
}
__attribute__((noinline)) void fn_008ce12b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce12b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce12bu; recomp_jump(c, 0x8ce12eu); return;
}
__attribute__((noinline)) void fn_008ce12e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce12e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce131 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce132 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce134 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce136 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce13bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce136u; recomp_jump(c, 0x8ce13bu); return;
}
__attribute__((noinline)) void fn_008ce13b(X86 *RECOMP_CTX c) {
    {   /* 008ce13b CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce13eu; recomp_jump(c, 0x8ce148u); return; }  /* 008ce13e JNE 0x8ce148 */
    c->eip = 0x8ce13eu; recomp_jump(c, 0x8ce140u); return;
}
__attribute__((noinline)) void fn_008ce140(X86 *RECOMP_CTX c) {
    {   /* 008ce140 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce145u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce140u; recomp_jump(c, 0x8ce145u); return;
}
__attribute__((noinline)) void fn_008ce145(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce145 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce145u; recomp_jump(c, 0x8ce148u); return;
}
__attribute__((noinline)) void fn_008ce148(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce148 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce14b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce14c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce14e PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce150 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce155u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce150u; recomp_jump(c, 0x8ce155u); return;
}
__attribute__((noinline)) void fn_008ce155(X86 *RECOMP_CTX c) {
    {   /* 008ce155 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce158u; recomp_jump(c, 0x8ce162u); return; }  /* 008ce158 JNE 0x8ce162 */
    c->eip = 0x8ce158u; recomp_jump(c, 0x8ce15au); return;
}
__attribute__((noinline)) void fn_008ce15a(X86 *RECOMP_CTX c) {
    {   /* 008ce15a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce15fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce15au; recomp_jump(c, 0x8ce15fu); return;
}
__attribute__((noinline)) void fn_008ce15f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce15f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce15fu; recomp_jump(c, 0x8ce162u); return;
}
__attribute__((noinline)) void fn_008ce162(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce162 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce165 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce166 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce167 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce169 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce16eu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce169u; recomp_jump(c, 0x8ce16eu); return;
}
__attribute__((noinline)) void fn_008ce16e(X86 *RECOMP_CTX c) {
    {   /* 008ce16e PUSH 0xb51ca0 */
        uint32_t v_ = 0xb51ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 008ce173 LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50230u, (uint32_t)(c->r[5]));  /* 008ce177 MOV dword ptr [0xb50230],EBP */
    wr32(0xb508b8u, (uint32_t)(0x18cu));  /* 008ce17d MOV dword ptr [0xb508b8],0x18c */
    wr32(0xb4fba8u, (uint32_t)(0x18060u));  /* 008ce187 MOV dword ptr [0xb4fba8],0x18060 */
    wr32(0xb50f40u, (uint32_t)(0xcu));  /* 008ce191 MOV dword ptr [0xb50f40],0xc */
    {   /* 008ce19b CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce1a0u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x8ce19bu; recomp_jump(c, 0x8ce1a0u); return;
}
__attribute__((noinline)) void fn_008ce1a0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008ce1a0 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 008ce1a4 CMP dword ptr [ESI + 0x18],0x8 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x8ce1a8u; recomp_jump(c, 0x8ce4f8u); return; }  /* 008ce1a8 JAE 0x8ce4f8 */
    c->eip = 0x8ce1a8u; recomp_jump(c, 0x8ce1aeu); return;
}
__attribute__((noinline)) void fn_008ce1ae(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x280u);  /* 008ce1ae LEA EDX,dword ptr [ESP + 0x280] */
    {   /* 008ce1b5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce1b6 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce1bbu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce1b6u; recomp_jump(c, 0x8ce1bbu); return;
}
__attribute__((noinline)) void fn_008ce1bb(X86 *RECOMP_CTX c) {
    {   /* 008ce1bb ADD ESP,0x4 */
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
    {   /* 008ce1be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce1bf LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x5au));  /* 008ce1c3 MOV byte ptr [ESP + 0x394],0x5a */
    {   /* 008ce1cb CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce1d0u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce1cbu; recomp_jump(c, 0x8ce1d0u); return;
}
__attribute__((noinline)) void fn_008ce1d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x280u));  /* 008ce1d0 MOV EAX,dword ptr [ESP + 0x280] */
    {   /* 008ce1d7 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce1d9 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce1e1u; recomp_jump(c, 0x8ce1f9u); return; }  /* 008ce1e1 JE 0x8ce1f9 */
    c->eip = 0x8ce1e1u; recomp_jump(c, 0x8ce1e3u); return;
}
__attribute__((noinline)) void fn_008ce1e3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce1e3 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce1e6 MOV ECX,EAX */
    {   /* 008ce1e8 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce1eb DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce1ec MOV EDX,EDI */
    {   /* 008ce1ee CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce1f0 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce1f2u; recomp_jump(c, 0x8ce1f9u); return; }  /* 008ce1f2 JNE 0x8ce1f9 */
    c->eip = 0x8ce1f2u; recomp_jump(c, 0x8ce1f4u); return;
}
__attribute__((noinline)) void fn_008ce1f4(X86 *RECOMP_CTX c) {
    {   /* 008ce1f4 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce1f9u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce1f4u; recomp_jump(c, 0x8ce1f9u); return;
}
__attribute__((noinline)) void fn_008ce1f9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce1f9 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce1fd PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce1ff PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce201 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce202 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce203 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce208u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce203u; recomp_jump(c, 0x8ce208u); return;
}
__attribute__((noinline)) void fn_008ce208(X86 *RECOMP_CTX c) {
    {   /* 008ce208 ADD ESP,0x10 */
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
    {   /* 008ce20b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce20c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce20d MOV ECX,ESI */
    {   /* 008ce20f CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce214u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce20fu; recomp_jump(c, 0x8ce214u); return;
}
__attribute__((noinline)) void fn_008ce214(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x180u);  /* 008ce214 LEA EAX,dword ptr [ESP + 0x180] */
    {   /* 008ce21b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce21c CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce221u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce21cu; recomp_jump(c, 0x8ce221u); return;
}
__attribute__((noinline)) void fn_008ce221(X86 *RECOMP_CTX c) {
    {   /* 008ce221 ADD ESP,0x4 */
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
    {   /* 008ce224 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce225 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x5bu));  /* 008ce229 MOV byte ptr [ESP + 0x394],0x5b */
    {   /* 008ce231 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce236u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce231u; recomp_jump(c, 0x8ce236u); return;
}
__attribute__((noinline)) void fn_008ce236(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x180u));  /* 008ce236 MOV EAX,dword ptr [ESP + 0x180] */
    {   /* 008ce23d CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce23f MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce247u; recomp_jump(c, 0x8ce25fu); return; }  /* 008ce247 JE 0x8ce25f */
    c->eip = 0x8ce247u; recomp_jump(c, 0x8ce249u); return;
}
__attribute__((noinline)) void fn_008ce249(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce249 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce24c MOV ECX,EAX */
    {   /* 008ce24e ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce251 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce252 MOV EDX,EDI */
    {   /* 008ce254 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce256 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce258u; recomp_jump(c, 0x8ce25fu); return; }  /* 008ce258 JNE 0x8ce25f */
    c->eip = 0x8ce258u; recomp_jump(c, 0x8ce25au); return;
}
__attribute__((noinline)) void fn_008ce25a(X86 *RECOMP_CTX c) {
    {   /* 008ce25a CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce25fu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce25au; recomp_jump(c, 0x8ce25fu); return;
}
__attribute__((noinline)) void fn_008ce25f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce25f MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce263 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce265 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce267 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce269 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce26a CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce26fu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce26au; recomp_jump(c, 0x8ce26fu); return;
}
__attribute__((noinline)) void fn_008ce26f(X86 *RECOMP_CTX c) {
    {   /* 008ce26f ADD ESP,0x10 */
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
    {   /* 008ce272 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce273 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce275 MOV ECX,ESI */
    {   /* 008ce277 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce27cu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce277u; recomp_jump(c, 0x8ce27cu); return;
}
__attribute__((noinline)) void fn_008ce27c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x380u);  /* 008ce27c LEA ECX,dword ptr [ESP + 0x380] */
    {   /* 008ce283 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce284 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce289u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce284u; recomp_jump(c, 0x8ce289u); return;
}
__attribute__((noinline)) void fn_008ce289(X86 *RECOMP_CTX c) {
    {   /* 008ce289 ADD ESP,0x4 */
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
    {   /* 008ce28c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce28d LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x5cu));  /* 008ce291 MOV byte ptr [ESP + 0x394],0x5c */
    {   /* 008ce299 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce29eu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce299u; recomp_jump(c, 0x8ce29eu); return;
}
__attribute__((noinline)) void fn_008ce29e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x380u));  /* 008ce29e MOV EAX,dword ptr [ESP + 0x380] */
    {   /* 008ce2a5 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce2a7 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce2afu; recomp_jump(c, 0x8ce2c7u); return; }  /* 008ce2af JE 0x8ce2c7 */
    c->eip = 0x8ce2afu; recomp_jump(c, 0x8ce2b1u); return;
}
__attribute__((noinline)) void fn_008ce2b1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce2b1 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce2b4 MOV ECX,EAX */
    {   /* 008ce2b6 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce2b9 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce2ba MOV EDX,EDI */
    {   /* 008ce2bc CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce2be MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce2c0u; recomp_jump(c, 0x8ce2c7u); return; }  /* 008ce2c0 JNE 0x8ce2c7 */
    c->eip = 0x8ce2c0u; recomp_jump(c, 0x8ce2c2u); return;
}
__attribute__((noinline)) void fn_008ce2c2(X86 *RECOMP_CTX c) {
    {   /* 008ce2c2 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce2c7u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce2c2u; recomp_jump(c, 0x8ce2c7u); return;
}
__attribute__((noinline)) void fn_008ce2c7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce2c7 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce2cb PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce2cd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce2cf PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce2d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce2d2 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce2d7u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce2d2u; recomp_jump(c, 0x8ce2d7u); return;
}
__attribute__((noinline)) void fn_008ce2d7(X86 *RECOMP_CTX c) {
    {   /* 008ce2d7 ADD ESP,0x10 */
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
    {   /* 008ce2da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce2db PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce2dd MOV ECX,ESI */
    {   /* 008ce2df CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce2e4u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce2dfu; recomp_jump(c, 0x8ce2e4u); return;
}
__attribute__((noinline)) void fn_008ce2e4(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x188u);  /* 008ce2e4 LEA EDX,dword ptr [ESP + 0x188] */
    {   /* 008ce2eb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce2ec CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce2f1u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce2ecu; recomp_jump(c, 0x8ce2f1u); return;
}
__attribute__((noinline)) void fn_008ce2f1(X86 *RECOMP_CTX c) {
    {   /* 008ce2f1 ADD ESP,0x4 */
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
    {   /* 008ce2f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce2f5 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x5du));  /* 008ce2f9 MOV byte ptr [ESP + 0x394],0x5d */
    {   /* 008ce301 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce306u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce301u; recomp_jump(c, 0x8ce306u); return;
}
__attribute__((noinline)) void fn_008ce306(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x188u));  /* 008ce306 MOV EAX,dword ptr [ESP + 0x188] */
    {   /* 008ce30d CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce30f MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce317u; recomp_jump(c, 0x8ce32fu); return; }  /* 008ce317 JE 0x8ce32f */
    c->eip = 0x8ce317u; recomp_jump(c, 0x8ce319u); return;
}
__attribute__((noinline)) void fn_008ce319(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce319 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce31c MOV ECX,EAX */
    {   /* 008ce31e ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce321 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce322 MOV EDX,EDI */
    {   /* 008ce324 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce326 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce328u; recomp_jump(c, 0x8ce32fu); return; }  /* 008ce328 JNE 0x8ce32f */
    c->eip = 0x8ce328u; recomp_jump(c, 0x8ce32au); return;
}
__attribute__((noinline)) void fn_008ce32a(X86 *RECOMP_CTX c) {
    {   /* 008ce32a CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce32fu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce32au; recomp_jump(c, 0x8ce32fu); return;
}
__attribute__((noinline)) void fn_008ce32f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce32f MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce333 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce335 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce337 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce339 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce33a CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce33fu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce33au; recomp_jump(c, 0x8ce33fu); return;
}
__attribute__((noinline)) void fn_008ce33f(X86 *RECOMP_CTX c) {
    {   /* 008ce33f ADD ESP,0x10 */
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
    {   /* 008ce342 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce343 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce345 MOV ECX,ESI */
    {   /* 008ce347 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce34cu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce347u; recomp_jump(c, 0x8ce34cu); return;
}
__attribute__((noinline)) void fn_008ce34c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x288u);  /* 008ce34c LEA EAX,dword ptr [ESP + 0x288] */
    {   /* 008ce353 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce354 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce359u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce354u; recomp_jump(c, 0x8ce359u); return;
}
__attribute__((noinline)) void fn_008ce359(X86 *RECOMP_CTX c) {
    {   /* 008ce359 ADD ESP,0x4 */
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
    {   /* 008ce35c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce35d LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x5eu));  /* 008ce361 MOV byte ptr [ESP + 0x394],0x5e */
    {   /* 008ce369 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce36eu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce369u; recomp_jump(c, 0x8ce36eu); return;
}
__attribute__((noinline)) void fn_008ce36e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x288u));  /* 008ce36e MOV EAX,dword ptr [ESP + 0x288] */
    {   /* 008ce375 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce377 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce37fu; recomp_jump(c, 0x8ce397u); return; }  /* 008ce37f JE 0x8ce397 */
    c->eip = 0x8ce37fu; recomp_jump(c, 0x8ce381u); return;
}
__attribute__((noinline)) void fn_008ce381(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce381 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce384 MOV ECX,EAX */
    {   /* 008ce386 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce389 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce38a MOV EDX,EDI */
    {   /* 008ce38c CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce38e MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce390u; recomp_jump(c, 0x8ce397u); return; }  /* 008ce390 JNE 0x8ce397 */
    c->eip = 0x8ce390u; recomp_jump(c, 0x8ce392u); return;
}
__attribute__((noinline)) void fn_008ce392(X86 *RECOMP_CTX c) {
    {   /* 008ce392 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce397u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce392u; recomp_jump(c, 0x8ce397u); return;
}
__attribute__((noinline)) void fn_008ce397(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce397 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce39b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce39d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce39f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce3a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce3a2 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce3a7u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce3a2u; recomp_jump(c, 0x8ce3a7u); return;
}
__attribute__((noinline)) void fn_008ce3a7(X86 *RECOMP_CTX c) {
    {   /* 008ce3a7 ADD ESP,0x10 */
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
    {   /* 008ce3aa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce3ab PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce3ad MOV ECX,ESI */
    {   /* 008ce3af CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce3b4u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce3afu; recomp_jump(c, 0x8ce3b4u); return;
}
__attribute__((noinline)) void fn_008ce3b4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x190u);  /* 008ce3b4 LEA ECX,dword ptr [ESP + 0x190] */
    {   /* 008ce3bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce3bc CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce3c1u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce3bcu; recomp_jump(c, 0x8ce3c1u); return;
}
__attribute__((noinline)) void fn_008ce3c1(X86 *RECOMP_CTX c) {
    {   /* 008ce3c1 ADD ESP,0x4 */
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
    {   /* 008ce3c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce3c5 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x5fu));  /* 008ce3c9 MOV byte ptr [ESP + 0x394],0x5f */
    {   /* 008ce3d1 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce3d6u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce3d1u; recomp_jump(c, 0x8ce3d6u); return;
}
__attribute__((noinline)) void fn_008ce3d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x190u));  /* 008ce3d6 MOV EAX,dword ptr [ESP + 0x190] */
    {   /* 008ce3dd CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce3df MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce3e7u; recomp_jump(c, 0x8ce3ffu); return; }  /* 008ce3e7 JE 0x8ce3ff */
    c->eip = 0x8ce3e7u; recomp_jump(c, 0x8ce3e9u); return;
}
__attribute__((noinline)) void fn_008ce3e9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce3e9 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce3ec MOV ECX,EAX */
    {   /* 008ce3ee ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce3f1 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce3f2 MOV EDX,EDI */
    {   /* 008ce3f4 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce3f6 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce3f8u; recomp_jump(c, 0x8ce3ffu); return; }  /* 008ce3f8 JNE 0x8ce3ff */
    c->eip = 0x8ce3f8u; recomp_jump(c, 0x8ce3fau); return;
}
__attribute__((noinline)) void fn_008ce3fa(X86 *RECOMP_CTX c) {
    {   /* 008ce3fa CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce3ffu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce3fau; recomp_jump(c, 0x8ce3ffu); return;
}
__attribute__((noinline)) void fn_008ce3ff(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce3ff MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce403 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce404 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce406 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce408 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce409 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce40eu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce409u; recomp_jump(c, 0x8ce40eu); return;
}
__attribute__((noinline)) void fn_008ce40e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f420u);  /* 008ce40e MOV EDX,dword ptr [0xb4f420] */
    {   /* 008ce414 ADD ESP,0x10 */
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
    {   /* 008ce417 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008ce418 MOV ECX,EDI */
    {   /* 008ce41a CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce41fu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8ce41au; recomp_jump(c, 0x8ce41fu); return;
}
__attribute__((noinline)) void fn_008ce41f(X86 *RECOMP_CTX c) {
    {   /* 008ce41f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce420 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce422 MOV ECX,ESI */
    {   /* 008ce424 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce429u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce424u; recomp_jump(c, 0x8ce429u); return;
}
__attribute__((noinline)) void fn_008ce429(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x308u);  /* 008ce429 LEA EAX,dword ptr [ESP + 0x308] */
    {   /* 008ce430 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce431 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce436u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce431u; recomp_jump(c, 0x8ce436u); return;
}
__attribute__((noinline)) void fn_008ce436(X86 *RECOMP_CTX c) {
    {   /* 008ce436 ADD ESP,0x4 */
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
    {   /* 008ce439 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce43a LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x60u));  /* 008ce43e MOV byte ptr [ESP + 0x394],0x60 */
    {   /* 008ce446 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce44bu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce446u; recomp_jump(c, 0x8ce44bu); return;
}
__attribute__((noinline)) void fn_008ce44b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x308u));  /* 008ce44b MOV EAX,dword ptr [ESP + 0x308] */
    {   /* 008ce452 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce454 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce45cu; recomp_jump(c, 0x8ce474u); return; }  /* 008ce45c JE 0x8ce474 */
    c->eip = 0x8ce45cu; recomp_jump(c, 0x8ce45eu); return;
}
__attribute__((noinline)) void fn_008ce45e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce45e MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce461 MOV ECX,EAX */
    {   /* 008ce463 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce466 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce467 MOV EDX,EDI */
    {   /* 008ce469 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce46b MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce46du; recomp_jump(c, 0x8ce474u); return; }  /* 008ce46d JNE 0x8ce474 */
    c->eip = 0x8ce46du; recomp_jump(c, 0x8ce46fu); return;
}
__attribute__((noinline)) void fn_008ce46f(X86 *RECOMP_CTX c) {
    {   /* 008ce46f CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce474u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce46fu; recomp_jump(c, 0x8ce474u); return;
}
__attribute__((noinline)) void fn_008ce474(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce474 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce478 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce47a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce47c PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce47e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce47f CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce484u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce47fu; recomp_jump(c, 0x8ce484u); return;
}
__attribute__((noinline)) void fn_008ce484(X86 *RECOMP_CTX c) {
    {   /* 008ce484 ADD ESP,0x10 */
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
    {   /* 008ce487 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce488 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce48a MOV ECX,ESI */
    {   /* 008ce48c CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce491u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce48cu; recomp_jump(c, 0x8ce491u); return;
}
__attribute__((noinline)) void fn_008ce491(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x198u);  /* 008ce491 LEA ECX,dword ptr [ESP + 0x198] */
    {   /* 008ce498 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce499 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce49eu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce499u; recomp_jump(c, 0x8ce49eu); return;
}
__attribute__((noinline)) void fn_008ce49e(X86 *RECOMP_CTX c) {
    {   /* 008ce49e ADD ESP,0x4 */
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
    {   /* 008ce4a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce4a2 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x61u));  /* 008ce4a6 MOV byte ptr [ESP + 0x394],0x61 */
    {   /* 008ce4ae CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce4b3u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce4aeu; recomp_jump(c, 0x8ce4b3u); return;
}
__attribute__((noinline)) void fn_008ce4b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x198u));  /* 008ce4b3 MOV EAX,dword ptr [ESP + 0x198] */
    {   /* 008ce4ba CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce4bc MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce4c4u; recomp_jump(c, 0x8ce4dcu); return; }  /* 008ce4c4 JE 0x8ce4dc */
    c->eip = 0x8ce4c4u; recomp_jump(c, 0x8ce4c6u); return;
}
__attribute__((noinline)) void fn_008ce4c6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce4c6 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce4c9 MOV ECX,EAX */
    {   /* 008ce4cb ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce4ce DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce4cf MOV EDX,EDI */
    {   /* 008ce4d1 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce4d3 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce4d5u; recomp_jump(c, 0x8ce4dcu); return; }  /* 008ce4d5 JNE 0x8ce4dc */
    c->eip = 0x8ce4d5u; recomp_jump(c, 0x8ce4d7u); return;
}
__attribute__((noinline)) void fn_008ce4d7(X86 *RECOMP_CTX c) {
    {   /* 008ce4d7 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce4dcu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce4d7u; recomp_jump(c, 0x8ce4dcu); return;
}
__attribute__((noinline)) void fn_008ce4dc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce4dc MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce4e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce4e1 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce4e3 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce4e5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce4e6 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce4ebu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce4e6u; recomp_jump(c, 0x8ce4ebu); return;
}
__attribute__((noinline)) void fn_008ce4eb(X86 *RECOMP_CTX c) {
    {   /* 008ce4eb ADD ESP,0x10 */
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
    {   /* 008ce4ee PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce4ef PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce4f1 MOV ECX,ESI */
    {   /* 008ce4f3 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce4f8u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce4f3u; recomp_jump(c, 0x8ce4f8u); return;
}
__attribute__((noinline)) void fn_008ce4f8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb51610u);  /* 008ce4f8 MOV EDX,dword ptr [0xb51610] */
    {   /* 008ce4fe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce4ff MOV ECX,ESI */
    {   /* 008ce501 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce506u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8ce501u; recomp_jump(c, 0x8ce506u); return;
}
__attribute__((noinline)) void fn_008ce506(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51894u);  /* 008ce506 MOV EAX,dword ptr [0xb51894] */
    {   /* 008ce50b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce50c MOV ECX,ESI */
    {   /* 008ce50e CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce513u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8ce50eu; recomp_jump(c, 0x8ce513u); return;
}
__attribute__((noinline)) void fn_008ce513(X86 *RECOMP_CTX c) {
    {   /* 008ce513 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce516u; recomp_jump(c, 0x8ce520u); return; }  /* 008ce516 JNE 0x8ce520 */
    c->eip = 0x8ce516u; recomp_jump(c, 0x8ce518u); return;
}
__attribute__((noinline)) void fn_008ce518(X86 *RECOMP_CTX c) {
    {   /* 008ce518 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce51du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce518u; recomp_jump(c, 0x8ce51du); return;
}
__attribute__((noinline)) void fn_008ce51d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce51d MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce51du; recomp_jump(c, 0x8ce520u); return;
}
__attribute__((noinline)) void fn_008ce520(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce520 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce523 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce524 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce525 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce527 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce52cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce527u; recomp_jump(c, 0x8ce52cu); return;
}
__attribute__((noinline)) void fn_008ce52c(X86 *RECOMP_CTX c) {
    {   /* 008ce52c CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce52fu; recomp_jump(c, 0x8ce539u); return; }  /* 008ce52f JNE 0x8ce539 */
    c->eip = 0x8ce52fu; recomp_jump(c, 0x8ce531u); return;
}
__attribute__((noinline)) void fn_008ce531(X86 *RECOMP_CTX c) {
    {   /* 008ce531 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce536u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce531u; recomp_jump(c, 0x8ce536u); return;
}
__attribute__((noinline)) void fn_008ce536(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce536 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce536u; recomp_jump(c, 0x8ce539u); return;
}
__attribute__((noinline)) void fn_008ce539(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce539 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce53c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce53d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce53e PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce540 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce545u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce540u; recomp_jump(c, 0x8ce545u); return;
}
__attribute__((noinline)) void fn_008ce545(X86 *RECOMP_CTX c) {
    {   /* 008ce545 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce548u; recomp_jump(c, 0x8ce552u); return; }  /* 008ce548 JNE 0x8ce552 */
    c->eip = 0x8ce548u; recomp_jump(c, 0x8ce54au); return;
}
__attribute__((noinline)) void fn_008ce54a(X86 *RECOMP_CTX c) {
    {   /* 008ce54a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce54fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce54au; recomp_jump(c, 0x8ce54fu); return;
}
__attribute__((noinline)) void fn_008ce54f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce54f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce54fu; recomp_jump(c, 0x8ce552u); return;
}
__attribute__((noinline)) void fn_008ce552(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce552 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce555 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce556 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce558 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce55a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce55fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce55au; recomp_jump(c, 0x8ce55fu); return;
}
__attribute__((noinline)) void fn_008ce55f(X86 *RECOMP_CTX c) {
    {   /* 008ce55f CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce562u; recomp_jump(c, 0x8ce56cu); return; }  /* 008ce562 JNE 0x8ce56c */
    c->eip = 0x8ce562u; recomp_jump(c, 0x8ce564u); return;
}
__attribute__((noinline)) void fn_008ce564(X86 *RECOMP_CTX c) {
    {   /* 008ce564 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce569u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce564u; recomp_jump(c, 0x8ce569u); return;
}
__attribute__((noinline)) void fn_008ce569(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce569 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce569u; recomp_jump(c, 0x8ce56cu); return;
}
__attribute__((noinline)) void fn_008ce56c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce56c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce56f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce570 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce572 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce574 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce579u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce574u; recomp_jump(c, 0x8ce579u); return;
}
__attribute__((noinline)) void fn_008ce579(X86 *RECOMP_CTX c) {
    {   /* 008ce579 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce57cu; recomp_jump(c, 0x8ce586u); return; }  /* 008ce57c JNE 0x8ce586 */
    c->eip = 0x8ce57cu; recomp_jump(c, 0x8ce57eu); return;
}
__attribute__((noinline)) void fn_008ce57e(X86 *RECOMP_CTX c) {
    {   /* 008ce57e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce583u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce57eu; recomp_jump(c, 0x8ce583u); return;
}
__attribute__((noinline)) void fn_008ce583(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce583 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce583u; recomp_jump(c, 0x8ce586u); return;
}
__attribute__((noinline)) void fn_008ce586(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce586 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce589 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce58a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce58c PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce58e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce593u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce58eu; recomp_jump(c, 0x8ce593u); return;
}
__attribute__((noinline)) void fn_008ce593(X86 *RECOMP_CTX c) {
    {   /* 008ce593 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce596u; recomp_jump(c, 0x8ce5a0u); return; }  /* 008ce596 JNE 0x8ce5a0 */
    c->eip = 0x8ce596u; recomp_jump(c, 0x8ce598u); return;
}
__attribute__((noinline)) void fn_008ce598(X86 *RECOMP_CTX c) {
    {   /* 008ce598 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce59du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce598u; recomp_jump(c, 0x8ce59du); return;
}
__attribute__((noinline)) void fn_008ce59d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce59d MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce59du; recomp_jump(c, 0x8ce5a0u); return;
}
__attribute__((noinline)) void fn_008ce5a0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce5a0 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce5a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce5a4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce5a5 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce5a7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce5acu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce5a7u; recomp_jump(c, 0x8ce5acu); return;
}
__attribute__((noinline)) void fn_008ce5ac(X86 *RECOMP_CTX c) {
    {   /* 008ce5ac PUSH 0xb51ca4 */
        uint32_t v_ = 0xb51ca4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 008ce5b1 LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50240u, (uint32_t)(c->r[5]));  /* 008ce5b5 MOV dword ptr [0xb50240],EBP */
    wr32(0xb508c8u, (uint32_t)(0x18cu));  /* 008ce5bb MOV dword ptr [0xb508c8],0x18c */
    wr32(0xb4fbb8u, (uint32_t)(0x18060u));  /* 008ce5c5 MOV dword ptr [0xb4fbb8],0x18060 */
    wr32(0xb50f50u, (uint32_t)(0xcu));  /* 008ce5cf MOV dword ptr [0xb50f50],0xc */
    {   /* 008ce5d9 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce5deu);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x8ce5d9u; recomp_jump(c, 0x8ce5deu); return;
}
__attribute__((noinline)) void fn_008ce5de(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008ce5de MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 008ce5e2 CMP dword ptr [ESI + 0x18],0x8 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x8ce5e6u; recomp_jump(c, 0x8ce936u); return; }  /* 008ce5e6 JAE 0x8ce936 */
    c->eip = 0x8ce5e6u; recomp_jump(c, 0x8ce5ecu); return;
}
__attribute__((noinline)) void fn_008ce5ec(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x290u);  /* 008ce5ec LEA ECX,dword ptr [ESP + 0x290] */
    {   /* 008ce5f3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce5f4 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce5f9u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce5f4u; recomp_jump(c, 0x8ce5f9u); return;
}
__attribute__((noinline)) void fn_008ce5f9(X86 *RECOMP_CTX c) {
    {   /* 008ce5f9 ADD ESP,0x4 */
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
    {   /* 008ce5fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce5fd LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x62u));  /* 008ce601 MOV byte ptr [ESP + 0x394],0x62 */
    {   /* 008ce609 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce60eu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce609u; recomp_jump(c, 0x8ce60eu); return;
}
__attribute__((noinline)) void fn_008ce60e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x290u));  /* 008ce60e MOV EAX,dword ptr [ESP + 0x290] */
    {   /* 008ce615 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce617 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce61fu; recomp_jump(c, 0x8ce637u); return; }  /* 008ce61f JE 0x8ce637 */
    c->eip = 0x8ce61fu; recomp_jump(c, 0x8ce621u); return;
}
__attribute__((noinline)) void fn_008ce621(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce621 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce624 MOV ECX,EAX */
    {   /* 008ce626 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce629 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce62a MOV EDX,EDI */
    {   /* 008ce62c CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce62e MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce630u; recomp_jump(c, 0x8ce637u); return; }  /* 008ce630 JNE 0x8ce637 */
    c->eip = 0x8ce630u; recomp_jump(c, 0x8ce632u); return;
}
__attribute__((noinline)) void fn_008ce632(X86 *RECOMP_CTX c) {
    {   /* 008ce632 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce637u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce632u; recomp_jump(c, 0x8ce637u); return;
}
__attribute__((noinline)) void fn_008ce637(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce637 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce63b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce63d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce63f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce640 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce641 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce646u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce641u; recomp_jump(c, 0x8ce646u); return;
}
__attribute__((noinline)) void fn_008ce646(X86 *RECOMP_CTX c) {
    {   /* 008ce646 ADD ESP,0x10 */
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
    {   /* 008ce649 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce64a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce64b MOV ECX,ESI */
    {   /* 008ce64d CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce652u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce64du; recomp_jump(c, 0x8ce652u); return;
}
__attribute__((noinline)) void fn_008ce652(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1a0u);  /* 008ce652 LEA EDX,dword ptr [ESP + 0x1a0] */
    {   /* 008ce659 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce65a CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce65fu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce65au; recomp_jump(c, 0x8ce65fu); return;
}
__attribute__((noinline)) void fn_008ce65f(X86 *RECOMP_CTX c) {
    {   /* 008ce65f ADD ESP,0x4 */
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
    {   /* 008ce662 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce663 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x63u));  /* 008ce667 MOV byte ptr [ESP + 0x394],0x63 */
    {   /* 008ce66f CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce674u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce66fu; recomp_jump(c, 0x8ce674u); return;
}
__attribute__((noinline)) void fn_008ce674(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1a0u));  /* 008ce674 MOV EAX,dword ptr [ESP + 0x1a0] */
    {   /* 008ce67b CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce67d MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce685u; recomp_jump(c, 0x8ce69du); return; }  /* 008ce685 JE 0x8ce69d */
    c->eip = 0x8ce685u; recomp_jump(c, 0x8ce687u); return;
}
__attribute__((noinline)) void fn_008ce687(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce687 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce68a MOV ECX,EAX */
    {   /* 008ce68c ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce68f DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce690 MOV EDX,EDI */
    {   /* 008ce692 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce694 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce696u; recomp_jump(c, 0x8ce69du); return; }  /* 008ce696 JNE 0x8ce69d */
    c->eip = 0x8ce696u; recomp_jump(c, 0x8ce698u); return;
}
__attribute__((noinline)) void fn_008ce698(X86 *RECOMP_CTX c) {
    {   /* 008ce698 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce69du);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce698u; recomp_jump(c, 0x8ce69du); return;
}
__attribute__((noinline)) void fn_008ce69d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce69d MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce6a1 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce6a3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce6a5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce6a7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce6a8 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce6adu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce6a8u; recomp_jump(c, 0x8ce6adu); return;
}
__attribute__((noinline)) void fn_008ce6ad(X86 *RECOMP_CTX c) {
    {   /* 008ce6ad ADD ESP,0x10 */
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
    {   /* 008ce6b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce6b1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce6b3 MOV ECX,ESI */
    {   /* 008ce6b5 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce6bau);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce6b5u; recomp_jump(c, 0x8ce6bau); return;
}
__attribute__((noinline)) void fn_008ce6ba(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x348u);  /* 008ce6ba LEA EAX,dword ptr [ESP + 0x348] */
    {   /* 008ce6c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce6c2 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce6c7u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce6c2u; recomp_jump(c, 0x8ce6c7u); return;
}
__attribute__((noinline)) void fn_008ce6c7(X86 *RECOMP_CTX c) {
    {   /* 008ce6c7 ADD ESP,0x4 */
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
    {   /* 008ce6ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce6cb LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x64u));  /* 008ce6cf MOV byte ptr [ESP + 0x394],0x64 */
    {   /* 008ce6d7 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce6dcu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce6d7u; recomp_jump(c, 0x8ce6dcu); return;
}
__attribute__((noinline)) void fn_008ce6dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x348u));  /* 008ce6dc MOV EAX,dword ptr [ESP + 0x348] */
    {   /* 008ce6e3 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce6e5 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce6edu; recomp_jump(c, 0x8ce705u); return; }  /* 008ce6ed JE 0x8ce705 */
    c->eip = 0x8ce6edu; recomp_jump(c, 0x8ce6efu); return;
}
__attribute__((noinline)) void fn_008ce6ef(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce6ef MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce6f2 MOV ECX,EAX */
    {   /* 008ce6f4 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce6f7 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce6f8 MOV EDX,EDI */
    {   /* 008ce6fa CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce6fc MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce6feu; recomp_jump(c, 0x8ce705u); return; }  /* 008ce6fe JNE 0x8ce705 */
    c->eip = 0x8ce6feu; recomp_jump(c, 0x8ce700u); return;
}
__attribute__((noinline)) void fn_008ce700(X86 *RECOMP_CTX c) {
    {   /* 008ce700 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce705u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce700u; recomp_jump(c, 0x8ce705u); return;
}
__attribute__((noinline)) void fn_008ce705(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce705 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce709 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce70b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce70d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce70f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce710 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce715u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce710u; recomp_jump(c, 0x8ce715u); return;
}
__attribute__((noinline)) void fn_008ce715(X86 *RECOMP_CTX c) {
    {   /* 008ce715 ADD ESP,0x10 */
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
    {   /* 008ce718 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce719 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce71b MOV ECX,ESI */
    {   /* 008ce71d CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce722u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce71du; recomp_jump(c, 0x8ce722u); return;
}
__attribute__((noinline)) void fn_008ce722(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1a8u);  /* 008ce722 LEA ECX,dword ptr [ESP + 0x1a8] */
    {   /* 008ce729 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce72a CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce72fu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce72au; recomp_jump(c, 0x8ce72fu); return;
}
__attribute__((noinline)) void fn_008ce72f(X86 *RECOMP_CTX c) {
    {   /* 008ce72f ADD ESP,0x4 */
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
    {   /* 008ce732 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce733 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x65u));  /* 008ce737 MOV byte ptr [ESP + 0x394],0x65 */
    {   /* 008ce73f CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce744u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce73fu; recomp_jump(c, 0x8ce744u); return;
}
__attribute__((noinline)) void fn_008ce744(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1a8u));  /* 008ce744 MOV EAX,dword ptr [ESP + 0x1a8] */
    {   /* 008ce74b CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce74d MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce755u; recomp_jump(c, 0x8ce76du); return; }  /* 008ce755 JE 0x8ce76d */
    c->eip = 0x8ce755u; recomp_jump(c, 0x8ce757u); return;
}
__attribute__((noinline)) void fn_008ce757(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce757 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce75a MOV ECX,EAX */
    {   /* 008ce75c ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce75f DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce760 MOV EDX,EDI */
    {   /* 008ce762 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce764 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce766u; recomp_jump(c, 0x8ce76du); return; }  /* 008ce766 JNE 0x8ce76d */
    c->eip = 0x8ce766u; recomp_jump(c, 0x8ce768u); return;
}
__attribute__((noinline)) void fn_008ce768(X86 *RECOMP_CTX c) {
    {   /* 008ce768 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce76du);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce768u; recomp_jump(c, 0x8ce76du); return;
}
__attribute__((noinline)) void fn_008ce76d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce76d MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce771 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce773 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce775 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce777 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce778 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce77du);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce778u; recomp_jump(c, 0x8ce77du); return;
}
__attribute__((noinline)) void fn_008ce77d(X86 *RECOMP_CTX c) {
    {   /* 008ce77d ADD ESP,0x10 */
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
    {   /* 008ce780 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce781 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce783 MOV ECX,ESI */
    {   /* 008ce785 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce78au);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce785u; recomp_jump(c, 0x8ce78au); return;
}
__attribute__((noinline)) void fn_008ce78a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x298u);  /* 008ce78a LEA EDX,dword ptr [ESP + 0x298] */
    {   /* 008ce791 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce792 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce797u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce792u; recomp_jump(c, 0x8ce797u); return;
}
__attribute__((noinline)) void fn_008ce797(X86 *RECOMP_CTX c) {
    {   /* 008ce797 ADD ESP,0x4 */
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
    {   /* 008ce79a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce79b LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x66u));  /* 008ce79f MOV byte ptr [ESP + 0x394],0x66 */
    {   /* 008ce7a7 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce7acu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce7a7u; recomp_jump(c, 0x8ce7acu); return;
}
__attribute__((noinline)) void fn_008ce7ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x298u));  /* 008ce7ac MOV EAX,dword ptr [ESP + 0x298] */
    {   /* 008ce7b3 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce7b5 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce7bdu; recomp_jump(c, 0x8ce7d5u); return; }  /* 008ce7bd JE 0x8ce7d5 */
    c->eip = 0x8ce7bdu; recomp_jump(c, 0x8ce7bfu); return;
}
__attribute__((noinline)) void fn_008ce7bf(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce7bf MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce7c2 MOV ECX,EAX */
    {   /* 008ce7c4 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce7c7 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce7c8 MOV EDX,EDI */
    {   /* 008ce7ca CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce7cc MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce7ceu; recomp_jump(c, 0x8ce7d5u); return; }  /* 008ce7ce JNE 0x8ce7d5 */
    c->eip = 0x8ce7ceu; recomp_jump(c, 0x8ce7d0u); return;
}
__attribute__((noinline)) void fn_008ce7d0(X86 *RECOMP_CTX c) {
    {   /* 008ce7d0 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce7d5u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce7d0u; recomp_jump(c, 0x8ce7d5u); return;
}
__attribute__((noinline)) void fn_008ce7d5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce7d5 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce7d9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce7db PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce7dd PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce7df PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce7e0 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce7e5u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce7e0u; recomp_jump(c, 0x8ce7e5u); return;
}
__attribute__((noinline)) void fn_008ce7e5(X86 *RECOMP_CTX c) {
    {   /* 008ce7e5 ADD ESP,0x10 */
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
    {   /* 008ce7e8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce7e9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce7eb MOV ECX,ESI */
    {   /* 008ce7ed CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce7f2u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce7edu; recomp_jump(c, 0x8ce7f2u); return;
}
__attribute__((noinline)) void fn_008ce7f2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1b0u);  /* 008ce7f2 LEA EAX,dword ptr [ESP + 0x1b0] */
    {   /* 008ce7f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce7fa CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce7ffu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce7fau; recomp_jump(c, 0x8ce7ffu); return;
}
__attribute__((noinline)) void fn_008ce7ff(X86 *RECOMP_CTX c) {
    {   /* 008ce7ff ADD ESP,0x4 */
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
    {   /* 008ce802 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce803 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x67u));  /* 008ce807 MOV byte ptr [ESP + 0x394],0x67 */
    {   /* 008ce80f CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce814u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce80fu; recomp_jump(c, 0x8ce814u); return;
}
__attribute__((noinline)) void fn_008ce814(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1b0u));  /* 008ce814 MOV EAX,dword ptr [ESP + 0x1b0] */
    {   /* 008ce81b CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce81d MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce825u; recomp_jump(c, 0x8ce83du); return; }  /* 008ce825 JE 0x8ce83d */
    c->eip = 0x8ce825u; recomp_jump(c, 0x8ce827u); return;
}
__attribute__((noinline)) void fn_008ce827(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce827 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce82a MOV ECX,EAX */
    {   /* 008ce82c ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce82f DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce830 MOV EDX,EDI */
    {   /* 008ce832 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce834 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce836u; recomp_jump(c, 0x8ce83du); return; }  /* 008ce836 JNE 0x8ce83d */
    c->eip = 0x8ce836u; recomp_jump(c, 0x8ce838u); return;
}
__attribute__((noinline)) void fn_008ce838(X86 *RECOMP_CTX c) {
    {   /* 008ce838 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce83du);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce838u; recomp_jump(c, 0x8ce83du); return;
}
__attribute__((noinline)) void fn_008ce83d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce83d MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce841 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce842 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce844 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce846 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce847 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce84cu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce847u; recomp_jump(c, 0x8ce84cu); return;
}
__attribute__((noinline)) void fn_008ce84c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f420u);  /* 008ce84c MOV ECX,dword ptr [0xb4f420] */
    {   /* 008ce852 ADD ESP,0x10 */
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
    {   /* 008ce855 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008ce856 MOV ECX,EDI */
    {   /* 008ce858 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce85du);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8ce858u; recomp_jump(c, 0x8ce85du); return;
}
__attribute__((noinline)) void fn_008ce85d(X86 *RECOMP_CTX c) {
    {   /* 008ce85d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce85e PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce860 MOV ECX,ESI */
    {   /* 008ce862 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce867u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce862u; recomp_jump(c, 0x8ce867u); return;
}
__attribute__((noinline)) void fn_008ce867(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x310u);  /* 008ce867 LEA EDX,dword ptr [ESP + 0x310] */
    {   /* 008ce86e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce86f CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce874u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce86fu; recomp_jump(c, 0x8ce874u); return;
}
__attribute__((noinline)) void fn_008ce874(X86 *RECOMP_CTX c) {
    {   /* 008ce874 ADD ESP,0x4 */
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
    {   /* 008ce877 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce878 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x68u));  /* 008ce87c MOV byte ptr [ESP + 0x394],0x68 */
    {   /* 008ce884 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce889u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce884u; recomp_jump(c, 0x8ce889u); return;
}
__attribute__((noinline)) void fn_008ce889(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x310u));  /* 008ce889 MOV EAX,dword ptr [ESP + 0x310] */
    {   /* 008ce890 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce892 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce89au; recomp_jump(c, 0x8ce8b2u); return; }  /* 008ce89a JE 0x8ce8b2 */
    c->eip = 0x8ce89au; recomp_jump(c, 0x8ce89cu); return;
}
__attribute__((noinline)) void fn_008ce89c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce89c MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce89f MOV ECX,EAX */
    {   /* 008ce8a1 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce8a4 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce8a5 MOV EDX,EDI */
    {   /* 008ce8a7 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce8a9 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce8abu; recomp_jump(c, 0x8ce8b2u); return; }  /* 008ce8ab JNE 0x8ce8b2 */
    c->eip = 0x8ce8abu; recomp_jump(c, 0x8ce8adu); return;
}
__attribute__((noinline)) void fn_008ce8ad(X86 *RECOMP_CTX c) {
    {   /* 008ce8ad CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce8b2u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce8adu; recomp_jump(c, 0x8ce8b2u); return;
}
__attribute__((noinline)) void fn_008ce8b2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce8b2 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce8b6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce8b8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce8ba PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce8bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce8bd CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce8c2u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce8bdu; recomp_jump(c, 0x8ce8c2u); return;
}
__attribute__((noinline)) void fn_008ce8c2(X86 *RECOMP_CTX c) {
    {   /* 008ce8c2 ADD ESP,0x10 */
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
    {   /* 008ce8c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce8c6 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce8c8 MOV ECX,ESI */
    {   /* 008ce8ca CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce8cfu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce8cau; recomp_jump(c, 0x8ce8cfu); return;
}
__attribute__((noinline)) void fn_008ce8cf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1b8u);  /* 008ce8cf LEA EAX,dword ptr [ESP + 0x1b8] */
    {   /* 008ce8d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce8d7 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce8dcu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ce8d7u; recomp_jump(c, 0x8ce8dcu); return;
}
__attribute__((noinline)) void fn_008ce8dc(X86 *RECOMP_CTX c) {
    {   /* 008ce8dc ADD ESP,0x4 */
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
    {   /* 008ce8df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ce8e0 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x69u));  /* 008ce8e4 MOV byte ptr [ESP + 0x394],0x69 */
    {   /* 008ce8ec CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce8f1u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ce8ecu; recomp_jump(c, 0x8ce8f1u); return;
}
__attribute__((noinline)) void fn_008ce8f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1b8u));  /* 008ce8f1 MOV EAX,dword ptr [ESP + 0x1b8] */
    {   /* 008ce8f8 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ce8fa MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ce902u; recomp_jump(c, 0x8ce91au); return; }  /* 008ce902 JE 0x8ce91a */
    c->eip = 0x8ce902u; recomp_jump(c, 0x8ce904u); return;
}
__attribute__((noinline)) void fn_008ce904(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ce904 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ce907 MOV ECX,EAX */
    {   /* 008ce909 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ce90c DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ce90d MOV EDX,EDI */
    {   /* 008ce90f CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ce911 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ce913u; recomp_jump(c, 0x8ce91au); return; }  /* 008ce913 JNE 0x8ce91a */
    c->eip = 0x8ce913u; recomp_jump(c, 0x8ce915u); return;
}
__attribute__((noinline)) void fn_008ce915(X86 *RECOMP_CTX c) {
    {   /* 008ce915 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce91au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ce915u; recomp_jump(c, 0x8ce91au); return;
}
__attribute__((noinline)) void fn_008ce91a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ce91a MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ce91e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce91f PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce921 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce923 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce924 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce929u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ce924u; recomp_jump(c, 0x8ce929u); return;
}
__attribute__((noinline)) void fn_008ce929(X86 *RECOMP_CTX c) {
    {   /* 008ce929 ADD ESP,0x10 */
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
    {   /* 008ce92c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce92d PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce92f MOV ECX,ESI */
    {   /* 008ce931 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce936u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ce931u; recomp_jump(c, 0x8ce936u); return;
}
__attribute__((noinline)) void fn_008ce936(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb51618u);  /* 008ce936 MOV ECX,dword ptr [0xb51618] */
    {   /* 008ce93c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce93d MOV ECX,ESI */
    {   /* 008ce93f CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce944u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8ce93fu; recomp_jump(c, 0x8ce944u); return;
}
__attribute__((noinline)) void fn_008ce944(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb51880u);  /* 008ce944 MOV EDX,dword ptr [0xb51880] */
    {   /* 008ce94a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ce94b MOV ECX,ESI */
    {   /* 008ce94d CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce952u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8ce94du; recomp_jump(c, 0x8ce952u); return;
}
__attribute__((noinline)) void fn_008ce952(X86 *RECOMP_CTX c) {
    {   /* 008ce952 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce955u; recomp_jump(c, 0x8ce95fu); return; }  /* 008ce955 JNE 0x8ce95f */
    c->eip = 0x8ce955u; recomp_jump(c, 0x8ce957u); return;
}
__attribute__((noinline)) void fn_008ce957(X86 *RECOMP_CTX c) {
    {   /* 008ce957 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce95cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce957u; recomp_jump(c, 0x8ce95cu); return;
}
__attribute__((noinline)) void fn_008ce95c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce95c MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce95cu; recomp_jump(c, 0x8ce95fu); return;
}
__attribute__((noinline)) void fn_008ce95f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce95f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce962 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce963 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce964 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce966 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce96bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce966u; recomp_jump(c, 0x8ce96bu); return;
}
__attribute__((noinline)) void fn_008ce96b(X86 *RECOMP_CTX c) {
    {   /* 008ce96b CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce96eu; recomp_jump(c, 0x8ce978u); return; }  /* 008ce96e JNE 0x8ce978 */
    c->eip = 0x8ce96eu; recomp_jump(c, 0x8ce970u); return;
}
__attribute__((noinline)) void fn_008ce970(X86 *RECOMP_CTX c) {
    {   /* 008ce970 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce975u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce970u; recomp_jump(c, 0x8ce975u); return;
}
__attribute__((noinline)) void fn_008ce975(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce975 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce975u; recomp_jump(c, 0x8ce978u); return;
}
__attribute__((noinline)) void fn_008ce978(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce978 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce97b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce97c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce97d PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce97f CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce984u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce97fu; recomp_jump(c, 0x8ce984u); return;
}
__attribute__((noinline)) void fn_008ce984(X86 *RECOMP_CTX c) {
    {   /* 008ce984 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce987u; recomp_jump(c, 0x8ce991u); return; }  /* 008ce987 JNE 0x8ce991 */
    c->eip = 0x8ce987u; recomp_jump(c, 0x8ce989u); return;
}
__attribute__((noinline)) void fn_008ce989(X86 *RECOMP_CTX c) {
    {   /* 008ce989 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce98eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce989u; recomp_jump(c, 0x8ce98eu); return;
}
__attribute__((noinline)) void fn_008ce98e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce98e MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce98eu; recomp_jump(c, 0x8ce991u); return;
}
__attribute__((noinline)) void fn_008ce991(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce991 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce994 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce995 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce997 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce999 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce99eu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce999u; recomp_jump(c, 0x8ce99eu); return;
}
__attribute__((noinline)) void fn_008ce99e(X86 *RECOMP_CTX c) {
    {   /* 008ce99e CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce9a1u; recomp_jump(c, 0x8ce9abu); return; }  /* 008ce9a1 JNE 0x8ce9ab */
    c->eip = 0x8ce9a1u; recomp_jump(c, 0x8ce9a3u); return;
}
__attribute__((noinline)) void fn_008ce9a3(X86 *RECOMP_CTX c) {
    {   /* 008ce9a3 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce9a8u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce9a3u; recomp_jump(c, 0x8ce9a8u); return;
}
__attribute__((noinline)) void fn_008ce9a8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce9a8 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce9a8u; recomp_jump(c, 0x8ce9abu); return;
}
__attribute__((noinline)) void fn_008ce9ab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce9ab MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce9ae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce9af PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce9b1 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce9b3 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce9b8u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce9b3u; recomp_jump(c, 0x8ce9b8u); return;
}
__attribute__((noinline)) void fn_008ce9b8(X86 *RECOMP_CTX c) {
    {   /* 008ce9b8 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce9bbu; recomp_jump(c, 0x8ce9c5u); return; }  /* 008ce9bb JNE 0x8ce9c5 */
    c->eip = 0x8ce9bbu; recomp_jump(c, 0x8ce9bdu); return;
}
__attribute__((noinline)) void fn_008ce9bd(X86 *RECOMP_CTX c) {
    {   /* 008ce9bd CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce9c2u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce9bdu; recomp_jump(c, 0x8ce9c2u); return;
}
__attribute__((noinline)) void fn_008ce9c2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce9c2 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce9c2u; recomp_jump(c, 0x8ce9c5u); return;
}
__attribute__((noinline)) void fn_008ce9c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce9c5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce9c8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce9c9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce9cb PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce9cd CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce9d2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce9cdu; recomp_jump(c, 0x8ce9d2u); return;
}
__attribute__((noinline)) void fn_008ce9d2(X86 *RECOMP_CTX c) {
    {   /* 008ce9d2 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ce9d5u; recomp_jump(c, 0x8ce9dfu); return; }  /* 008ce9d5 JNE 0x8ce9df */
    c->eip = 0x8ce9d5u; recomp_jump(c, 0x8ce9d7u); return;
}
__attribute__((noinline)) void fn_008ce9d7(X86 *RECOMP_CTX c) {
    {   /* 008ce9d7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce9dcu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ce9d7u; recomp_jump(c, 0x8ce9dcu); return;
}
__attribute__((noinline)) void fn_008ce9dc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ce9dc MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ce9dcu; recomp_jump(c, 0x8ce9dfu); return;
}
__attribute__((noinline)) void fn_008ce9df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ce9df MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ce9e2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce9e3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce9e4 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ce9e6 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ce9ebu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ce9e6u; recomp_jump(c, 0x8ce9ebu); return;
}
__attribute__((noinline)) void fn_008ce9eb(X86 *RECOMP_CTX c) {
    c->r[5] = 0x580f8u;  /* 008ce9eb MOV EBP,0x580f8 */
    {   /* 008ce9f0 PUSH 0xb51ca8 */
        uint32_t v_ = 0xb51ca8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 008ce9f5 LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50244u, (uint32_t)(c->r[5]));  /* 008ce9f9 MOV dword ptr [0xb50244],EBP */
    wr32(0xb508ccu, (uint32_t)(0x10cu));  /* 008ce9ff MOV dword ptr [0xb508cc],0x10c */
    wr32(0xb4fbbcu, (uint32_t)(0x18060u));  /* 008cea09 MOV dword ptr [0xb4fbbc],0x18060 */
    wr32(0xb50f54u, (uint32_t)(0x8u));  /* 008cea13 MOV dword ptr [0xb50f54],0x8 */
    {   /* 008cea1d CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cea22u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x8cea1du; recomp_jump(c, 0x8cea22u); return;
}
__attribute__((noinline)) void fn_008cea22(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008cea22 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 008cea26 CMP dword ptr [ESI + 0x18],0x8 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x8cea2au; recomp_jump(c, 0x8ced67u); return; }  /* 008cea2a JAE 0x8ced67 */
    c->eip = 0x8cea2au; recomp_jump(c, 0x8cea30u); return;
}
__attribute__((noinline)) void fn_008cea30(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x2a0u);  /* 008cea30 LEA EAX,dword ptr [ESP + 0x2a0] */
    {   /* 008cea37 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cea38 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cea3du);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cea38u; recomp_jump(c, 0x8cea3du); return;
}
__attribute__((noinline)) void fn_008cea3d(X86 *RECOMP_CTX c) {
    {   /* 008cea3d ADD ESP,0x4 */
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
    {   /* 008cea40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cea41 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x6au));  /* 008cea45 MOV byte ptr [ESP + 0x394],0x6a */
    {   /* 008cea4d CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cea52u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cea4du; recomp_jump(c, 0x8cea52u); return;
}
__attribute__((noinline)) void fn_008cea52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2a0u));  /* 008cea52 MOV EAX,dword ptr [ESP + 0x2a0] */
    {   /* 008cea59 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cea5b MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cea63u; recomp_jump(c, 0x8cea7bu); return; }  /* 008cea63 JE 0x8cea7b */
    c->eip = 0x8cea63u; recomp_jump(c, 0x8cea65u); return;
}
__attribute__((noinline)) void fn_008cea65(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cea65 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cea68 MOV ECX,EAX */
    {   /* 008cea6a ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cea6d DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cea6e MOV EDX,EDI */
    {   /* 008cea70 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cea72 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cea74u; recomp_jump(c, 0x8cea7bu); return; }  /* 008cea74 JNE 0x8cea7b */
    c->eip = 0x8cea74u; recomp_jump(c, 0x8cea76u); return;
}
__attribute__((noinline)) void fn_008cea76(X86 *RECOMP_CTX c) {
    {   /* 008cea76 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cea7bu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cea76u; recomp_jump(c, 0x8cea7bu); return;
}
__attribute__((noinline)) void fn_008cea7b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cea7b MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cea7f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cea81 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cea83 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cea84 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cea85 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cea8au);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cea85u; recomp_jump(c, 0x8cea8au); return;
}
__attribute__((noinline)) void fn_008cea8a(X86 *RECOMP_CTX c) {
    {   /* 008cea8a ADD ESP,0x10 */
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
    {   /* 008cea8d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cea8e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cea8f MOV ECX,ESI */
    {   /* 008cea91 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cea96u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cea91u; recomp_jump(c, 0x8cea96u); return;
}
__attribute__((noinline)) void fn_008cea96(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1c0u);  /* 008cea96 LEA ECX,dword ptr [ESP + 0x1c0] */
    {   /* 008cea9d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cea9e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceaa3u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cea9eu; recomp_jump(c, 0x8ceaa3u); return;
}
__attribute__((noinline)) void fn_008ceaa3(X86 *RECOMP_CTX c) {
    {   /* 008ceaa3 ADD ESP,0x4 */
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
    {   /* 008ceaa6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ceaa7 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x6bu));  /* 008ceaab MOV byte ptr [ESP + 0x394],0x6b */
    {   /* 008ceab3 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceab8u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ceab3u; recomp_jump(c, 0x8ceab8u); return;
}
__attribute__((noinline)) void fn_008ceab8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1c0u));  /* 008ceab8 MOV EAX,dword ptr [ESP + 0x1c0] */
    {   /* 008ceabf CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ceac1 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ceac9u; recomp_jump(c, 0x8ceae1u); return; }  /* 008ceac9 JE 0x8ceae1 */
    c->eip = 0x8ceac9u; recomp_jump(c, 0x8ceacbu); return;
}
__attribute__((noinline)) void fn_008ceacb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ceacb MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ceace MOV ECX,EAX */
    {   /* 008cead0 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cead3 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cead4 MOV EDX,EDI */
    {   /* 008cead6 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cead8 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ceadau; recomp_jump(c, 0x8ceae1u); return; }  /* 008ceada JNE 0x8ceae1 */
    c->eip = 0x8ceadau; recomp_jump(c, 0x8ceadcu); return;
}
__attribute__((noinline)) void fn_008ceadc(X86 *RECOMP_CTX c) {
    {   /* 008ceadc CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceae1u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ceadcu; recomp_jump(c, 0x8ceae1u); return;
}
__attribute__((noinline)) void fn_008ceae1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ceae1 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ceae5 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceae7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceae9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceaeb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceaec CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceaf1u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ceaecu; recomp_jump(c, 0x8ceaf1u); return;
}
__attribute__((noinline)) void fn_008ceaf1(X86 *RECOMP_CTX c) {
    {   /* 008ceaf1 ADD ESP,0x10 */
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
    {   /* 008ceaf4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceaf5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ceaf7 MOV ECX,ESI */
    {   /* 008ceaf9 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceafeu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ceaf9u; recomp_jump(c, 0x8ceafeu); return;
}
__attribute__((noinline)) void fn_008ceafe(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x368u);  /* 008ceafe LEA EDX,dword ptr [ESP + 0x368] */
    {   /* 008ceb05 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceb06 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceb0bu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ceb06u; recomp_jump(c, 0x8ceb0bu); return;
}
__attribute__((noinline)) void fn_008ceb0b(X86 *RECOMP_CTX c) {
    {   /* 008ceb0b ADD ESP,0x4 */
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
    {   /* 008ceb0e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ceb0f LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x6cu));  /* 008ceb13 MOV byte ptr [ESP + 0x394],0x6c */
    {   /* 008ceb1b CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceb20u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ceb1bu; recomp_jump(c, 0x8ceb20u); return;
}
__attribute__((noinline)) void fn_008ceb20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x368u));  /* 008ceb20 MOV EAX,dword ptr [ESP + 0x368] */
    {   /* 008ceb27 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ceb29 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ceb31u; recomp_jump(c, 0x8ceb49u); return; }  /* 008ceb31 JE 0x8ceb49 */
    c->eip = 0x8ceb31u; recomp_jump(c, 0x8ceb33u); return;
}
__attribute__((noinline)) void fn_008ceb33(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ceb33 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ceb36 MOV ECX,EAX */
    {   /* 008ceb38 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ceb3b DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ceb3c MOV EDX,EDI */
    {   /* 008ceb3e CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ceb40 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ceb42u; recomp_jump(c, 0x8ceb49u); return; }  /* 008ceb42 JNE 0x8ceb49 */
    c->eip = 0x8ceb42u; recomp_jump(c, 0x8ceb44u); return;
}
__attribute__((noinline)) void fn_008ceb44(X86 *RECOMP_CTX c) {
    {   /* 008ceb44 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceb49u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ceb44u; recomp_jump(c, 0x8ceb49u); return;
}
__attribute__((noinline)) void fn_008ceb49(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ceb49 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ceb4d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceb4f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceb51 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceb53 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceb54 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceb59u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ceb54u; recomp_jump(c, 0x8ceb59u); return;
}
__attribute__((noinline)) void fn_008ceb59(X86 *RECOMP_CTX c) {
    {   /* 008ceb59 ADD ESP,0x10 */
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
    {   /* 008ceb5c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceb5d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ceb5f MOV ECX,ESI */
    {   /* 008ceb61 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceb66u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ceb61u; recomp_jump(c, 0x8ceb66u); return;
}
__attribute__((noinline)) void fn_008ceb66(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1c8u);  /* 008ceb66 LEA EAX,dword ptr [ESP + 0x1c8] */
    {   /* 008ceb6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceb6e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceb73u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ceb6eu; recomp_jump(c, 0x8ceb73u); return;
}
__attribute__((noinline)) void fn_008ceb73(X86 *RECOMP_CTX c) {
    {   /* 008ceb73 ADD ESP,0x4 */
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
    {   /* 008ceb76 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ceb77 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x6du));  /* 008ceb7b MOV byte ptr [ESP + 0x394],0x6d */
    {   /* 008ceb83 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceb88u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ceb83u; recomp_jump(c, 0x8ceb88u); return;
}
__attribute__((noinline)) void fn_008ceb88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1c8u));  /* 008ceb88 MOV EAX,dword ptr [ESP + 0x1c8] */
    {   /* 008ceb8f CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ceb91 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ceb99u; recomp_jump(c, 0x8cebb1u); return; }  /* 008ceb99 JE 0x8cebb1 */
    c->eip = 0x8ceb99u; recomp_jump(c, 0x8ceb9bu); return;
}
__attribute__((noinline)) void fn_008ceb9b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ceb9b MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ceb9e MOV ECX,EAX */
    {   /* 008ceba0 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ceba3 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ceba4 MOV EDX,EDI */
    {   /* 008ceba6 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ceba8 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cebaau; recomp_jump(c, 0x8cebb1u); return; }  /* 008cebaa JNE 0x8cebb1 */
    c->eip = 0x8cebaau; recomp_jump(c, 0x8cebacu); return;
}
__attribute__((noinline)) void fn_008cebac(X86 *RECOMP_CTX c) {
    {   /* 008cebac CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cebb1u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cebacu; recomp_jump(c, 0x8cebb1u); return;
}
__attribute__((noinline)) void fn_008cebb1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cebb1 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cebb5 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cebb7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cebb9 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cebbb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cebbc CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cebc1u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cebbcu; recomp_jump(c, 0x8cebc1u); return;
}
__attribute__((noinline)) void fn_008cebc1(X86 *RECOMP_CTX c) {
    {   /* 008cebc1 ADD ESP,0x10 */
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
    {   /* 008cebc4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cebc5 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cebc7 MOV ECX,ESI */
    {   /* 008cebc9 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cebceu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cebc9u; recomp_jump(c, 0x8cebceu); return;
}
__attribute__((noinline)) void fn_008cebce(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 008cebce LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 008cebd2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cebd3 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cebd8u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cebd3u; recomp_jump(c, 0x8cebd8u); return;
}
__attribute__((noinline)) void fn_008cebd8(X86 *RECOMP_CTX c) {
    {   /* 008cebd8 ADD ESP,0x4 */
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
    {   /* 008cebdb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cebdc LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x6eu));  /* 008cebe0 MOV byte ptr [ESP + 0x394],0x6e */
    {   /* 008cebe8 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cebedu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cebe8u; recomp_jump(c, 0x8cebedu); return;
}
__attribute__((noinline)) void fn_008cebed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 008cebed MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 008cebf1 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cebf3 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cebfbu; recomp_jump(c, 0x8cec13u); return; }  /* 008cebfb JE 0x8cec13 */
    c->eip = 0x8cebfbu; recomp_jump(c, 0x8cebfdu); return;
}
__attribute__((noinline)) void fn_008cebfd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cebfd MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cec00 MOV ECX,EAX */
    {   /* 008cec02 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cec05 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cec06 MOV EDX,EDI */
    {   /* 008cec08 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cec0a MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cec0cu; recomp_jump(c, 0x8cec13u); return; }  /* 008cec0c JNE 0x8cec13 */
    c->eip = 0x8cec0cu; recomp_jump(c, 0x8cec0eu); return;
}
__attribute__((noinline)) void fn_008cec0e(X86 *RECOMP_CTX c) {
    {   /* 008cec0e CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cec13u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cec0eu; recomp_jump(c, 0x8cec13u); return;
}
__attribute__((noinline)) void fn_008cec13(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cec13 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cec17 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec19 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec1b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec1d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec1e CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cec23u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cec1eu; recomp_jump(c, 0x8cec23u); return;
}
__attribute__((noinline)) void fn_008cec23(X86 *RECOMP_CTX c) {
    {   /* 008cec23 ADD ESP,0x10 */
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
    {   /* 008cec26 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec27 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cec29 MOV ECX,ESI */
    {   /* 008cec2b CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cec30u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cec2bu; recomp_jump(c, 0x8cec30u); return;
}
__attribute__((noinline)) void fn_008cec30(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1d0u);  /* 008cec30 LEA EDX,dword ptr [ESP + 0x1d0] */
    {   /* 008cec37 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec38 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cec3du);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cec38u; recomp_jump(c, 0x8cec3du); return;
}
__attribute__((noinline)) void fn_008cec3d(X86 *RECOMP_CTX c) {
    {   /* 008cec3d ADD ESP,0x4 */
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
    {   /* 008cec40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cec41 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x6fu));  /* 008cec45 MOV byte ptr [ESP + 0x394],0x6f */
    {   /* 008cec4d CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cec52u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cec4du; recomp_jump(c, 0x8cec52u); return;
}
__attribute__((noinline)) void fn_008cec52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1d0u));  /* 008cec52 MOV EAX,dword ptr [ESP + 0x1d0] */
    {   /* 008cec59 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cec5b MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cec63u; recomp_jump(c, 0x8cec7bu); return; }  /* 008cec63 JE 0x8cec7b */
    c->eip = 0x8cec63u; recomp_jump(c, 0x8cec65u); return;
}
__attribute__((noinline)) void fn_008cec65(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cec65 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cec68 MOV ECX,EAX */
    {   /* 008cec6a ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cec6d DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cec6e MOV EDX,EDI */
    {   /* 008cec70 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cec72 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cec74u; recomp_jump(c, 0x8cec7bu); return; }  /* 008cec74 JNE 0x8cec7b */
    c->eip = 0x8cec74u; recomp_jump(c, 0x8cec76u); return;
}
__attribute__((noinline)) void fn_008cec76(X86 *RECOMP_CTX c) {
    {   /* 008cec76 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cec7bu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cec76u; recomp_jump(c, 0x8cec7bu); return;
}
__attribute__((noinline)) void fn_008cec7b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cec7b MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cec7f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec80 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec82 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec84 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec85 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cec8au);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cec85u; recomp_jump(c, 0x8cec8au); return;
}
__attribute__((noinline)) void fn_008cec8a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f420u);  /* 008cec8a MOV EAX,dword ptr [0xb4f420] */
    {   /* 008cec8f ADD ESP,0x10 */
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
    {   /* 008cec92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008cec93 MOV ECX,EDI */
    {   /* 008cec95 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cec9au);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8cec95u; recomp_jump(c, 0x8cec9au); return;
}
__attribute__((noinline)) void fn_008cec9a(X86 *RECOMP_CTX c) {
    {   /* 008cec9a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cec9b PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cec9d MOV ECX,ESI */
    {   /* 008cec9f CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceca4u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cec9fu; recomp_jump(c, 0x8ceca4u); return;
}
__attribute__((noinline)) void fn_008ceca4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 008ceca4 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 008ceca8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceca9 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cecaeu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ceca9u; recomp_jump(c, 0x8cecaeu); return;
}
__attribute__((noinline)) void fn_008cecae(X86 *RECOMP_CTX c) {
    {   /* 008cecae ADD ESP,0x4 */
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
    {   /* 008cecb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cecb2 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x70u));  /* 008cecb6 MOV byte ptr [ESP + 0x394],0x70 */
    {   /* 008cecbe CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cecc3u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cecbeu; recomp_jump(c, 0x8cecc3u); return;
}
__attribute__((noinline)) void fn_008cecc3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 008cecc3 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 008cecc7 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cecc9 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cecd1u; recomp_jump(c, 0x8cece9u); return; }  /* 008cecd1 JE 0x8cece9 */
    c->eip = 0x8cecd1u; recomp_jump(c, 0x8cecd3u); return;
}
__attribute__((noinline)) void fn_008cecd3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cecd3 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cecd6 MOV ECX,EAX */
    {   /* 008cecd8 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cecdb DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cecdc MOV EDX,EDI */
    {   /* 008cecde CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cece0 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cece2u; recomp_jump(c, 0x8cece9u); return; }  /* 008cece2 JNE 0x8cece9 */
    c->eip = 0x8cece2u; recomp_jump(c, 0x8cece4u); return;
}
__attribute__((noinline)) void fn_008cece4(X86 *RECOMP_CTX c) {
    {   /* 008cece4 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cece9u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cece4u; recomp_jump(c, 0x8cece9u); return;
}
__attribute__((noinline)) void fn_008cece9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cece9 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ceced PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cecef PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cecf1 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cecf3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cecf4 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cecf9u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cecf4u; recomp_jump(c, 0x8cecf9u); return;
}
__attribute__((noinline)) void fn_008cecf9(X86 *RECOMP_CTX c) {
    {   /* 008cecf9 ADD ESP,0x10 */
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
    {   /* 008cecfc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cecfd PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cecff MOV ECX,ESI */
    {   /* 008ced01 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced06u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ced01u; recomp_jump(c, 0x8ced06u); return;
}
__attribute__((noinline)) void fn_008ced06(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x24u);  /* 008ced06 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 008ced0a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ced0b CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced10u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ced0bu; recomp_jump(c, 0x8ced10u); return;
}
__attribute__((noinline)) void fn_008ced10(X86 *RECOMP_CTX c) {
    {   /* 008ced10 ADD ESP,0x4 */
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
    {   /* 008ced13 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ced14 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x71u));  /* 008ced18 MOV byte ptr [ESP + 0x394],0x71 */
    {   /* 008ced20 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced25u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ced20u; recomp_jump(c, 0x8ced25u); return;
}
__attribute__((noinline)) void fn_008ced25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 008ced25 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 008ced29 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ced2b MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ced33u; recomp_jump(c, 0x8ced4bu); return; }  /* 008ced33 JE 0x8ced4b */
    c->eip = 0x8ced33u; recomp_jump(c, 0x8ced35u); return;
}
__attribute__((noinline)) void fn_008ced35(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ced35 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ced38 MOV ECX,EAX */
    {   /* 008ced3a ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ced3d DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ced3e MOV EDX,EDI */
    {   /* 008ced40 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ced42 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ced44u; recomp_jump(c, 0x8ced4bu); return; }  /* 008ced44 JNE 0x8ced4b */
    c->eip = 0x8ced44u; recomp_jump(c, 0x8ced46u); return;
}
__attribute__((noinline)) void fn_008ced46(X86 *RECOMP_CTX c) {
    {   /* 008ced46 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced4bu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ced46u; recomp_jump(c, 0x8ced4bu); return;
}
__attribute__((noinline)) void fn_008ced4b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ced4b MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ced4f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ced50 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ced52 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ced54 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ced55 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced5au);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ced55u; recomp_jump(c, 0x8ced5au); return;
}
__attribute__((noinline)) void fn_008ced5a(X86 *RECOMP_CTX c) {
    {   /* 008ced5a ADD ESP,0x10 */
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
    {   /* 008ced5d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ced5e PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ced60 MOV ECX,ESI */
    {   /* 008ced62 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced67u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ced62u; recomp_jump(c, 0x8ced67u); return;
}
__attribute__((noinline)) void fn_008ced67(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51618u);  /* 008ced67 MOV EAX,dword ptr [0xb51618] */
    {   /* 008ced6c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ced6d MOV ECX,ESI */
    {   /* 008ced6f CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced74u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8ced6fu; recomp_jump(c, 0x8ced74u); return;
}
__attribute__((noinline)) void fn_008ced74(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb51888u);  /* 008ced74 MOV ECX,dword ptr [0xb51888] */
    {   /* 008ced7a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ced7b MOV ECX,ESI */
    {   /* 008ced7d CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced82u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8ced7du; recomp_jump(c, 0x8ced82u); return;
}
__attribute__((noinline)) void fn_008ced82(X86 *RECOMP_CTX c) {
    {   /* 008ced82 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ced85u; recomp_jump(c, 0x8ced8fu); return; }  /* 008ced85 JNE 0x8ced8f */
    c->eip = 0x8ced85u; recomp_jump(c, 0x8ced87u); return;
}
__attribute__((noinline)) void fn_008ced87(X86 *RECOMP_CTX c) {
    {   /* 008ced87 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced8cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ced87u; recomp_jump(c, 0x8ced8cu); return;
}
__attribute__((noinline)) void fn_008ced8c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ced8c MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ced8cu; recomp_jump(c, 0x8ced8fu); return;
}
__attribute__((noinline)) void fn_008ced8f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ced8f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008ced92 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ced93 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ced94 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ced96 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ced9bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8ced96u; recomp_jump(c, 0x8ced9bu); return;
}
__attribute__((noinline)) void fn_008ced9b(X86 *RECOMP_CTX c) {
    {   /* 008ced9b CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8ced9eu; recomp_jump(c, 0x8ceda8u); return; }  /* 008ced9e JNE 0x8ceda8 */
    c->eip = 0x8ced9eu; recomp_jump(c, 0x8ceda0u); return;
}
__attribute__((noinline)) void fn_008ceda0(X86 *RECOMP_CTX c) {
    {   /* 008ceda0 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceda5u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8ceda0u; recomp_jump(c, 0x8ceda5u); return;
}
__attribute__((noinline)) void fn_008ceda5(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008ceda5 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8ceda5u; recomp_jump(c, 0x8ceda8u); return;
}
__attribute__((noinline)) void fn_008ceda8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ceda8 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cedab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cedac PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cedad PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cedaf CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cedb4u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cedafu; recomp_jump(c, 0x8cedb4u); return;
}
__attribute__((noinline)) void fn_008cedb4(X86 *RECOMP_CTX c) {
    {   /* 008cedb4 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cedb7u; recomp_jump(c, 0x8cedc1u); return; }  /* 008cedb7 JNE 0x8cedc1 */
    c->eip = 0x8cedb7u; recomp_jump(c, 0x8cedb9u); return;
}
__attribute__((noinline)) void fn_008cedb9(X86 *RECOMP_CTX c) {
    {   /* 008cedb9 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cedbeu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cedb9u; recomp_jump(c, 0x8cedbeu); return;
}
__attribute__((noinline)) void fn_008cedbe(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cedbe MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cedbeu; recomp_jump(c, 0x8cedc1u); return;
}
__attribute__((noinline)) void fn_008cedc1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cedc1 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cedc4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cedc5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cedc7 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cedc9 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cedceu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cedc9u; recomp_jump(c, 0x8cedceu); return;
}
__attribute__((noinline)) void fn_008cedce(X86 *RECOMP_CTX c) {
    {   /* 008cedce CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cedd1u; recomp_jump(c, 0x8ceddbu); return; }  /* 008cedd1 JNE 0x8ceddb */
    c->eip = 0x8cedd1u; recomp_jump(c, 0x8cedd3u); return;
}
__attribute__((noinline)) void fn_008cedd3(X86 *RECOMP_CTX c) {
    {   /* 008cedd3 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cedd8u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cedd3u; recomp_jump(c, 0x8cedd8u); return;
}
__attribute__((noinline)) void fn_008cedd8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cedd8 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cedd8u; recomp_jump(c, 0x8ceddbu); return;
}
__attribute__((noinline)) void fn_008ceddb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008ceddb MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cedde PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceddf PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cede1 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cede3 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cede8u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cede3u; recomp_jump(c, 0x8cede8u); return;
}
__attribute__((noinline)) void fn_008cede8(X86 *RECOMP_CTX c) {
    {   /* 008cede8 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cedebu; recomp_jump(c, 0x8cedf5u); return; }  /* 008cedeb JNE 0x8cedf5 */
    c->eip = 0x8cedebu; recomp_jump(c, 0x8cededu); return;
}
__attribute__((noinline)) void fn_008ceded(X86 *RECOMP_CTX c) {
    {   /* 008ceded CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cedf2u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cededu; recomp_jump(c, 0x8cedf2u); return;
}
__attribute__((noinline)) void fn_008cedf2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cedf2 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cedf2u; recomp_jump(c, 0x8cedf5u); return;
}
__attribute__((noinline)) void fn_008cedf5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cedf5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cedf8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cedf9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cedfb PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cedfd CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cee02u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cedfdu; recomp_jump(c, 0x8cee02u); return;
}
__attribute__((noinline)) void fn_008cee02(X86 *RECOMP_CTX c) {
    {   /* 008cee02 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cee05u; recomp_jump(c, 0x8cee0fu); return; }  /* 008cee05 JNE 0x8cee0f */
    c->eip = 0x8cee05u; recomp_jump(c, 0x8cee07u); return;
}
__attribute__((noinline)) void fn_008cee07(X86 *RECOMP_CTX c) {
    {   /* 008cee07 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cee0cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cee07u; recomp_jump(c, 0x8cee0cu); return;
}
__attribute__((noinline)) void fn_008cee0c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cee0c MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cee0cu; recomp_jump(c, 0x8cee0fu); return;
}
__attribute__((noinline)) void fn_008cee0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cee0f MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cee12 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cee13 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cee14 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cee16 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cee1bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cee16u; recomp_jump(c, 0x8cee1bu); return;
}
__attribute__((noinline)) void fn_008cee1b(X86 *RECOMP_CTX c) {
    {   /* 008cee1b PUSH 0xb51cbc */
        uint32_t v_ = 0xb51cbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 008cee20 LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50248u, (uint32_t)(c->r[5]));  /* 008cee24 MOV dword ptr [0xb50248],EBP */
    wr32(0xb508d0u, (uint32_t)(0x18cu));  /* 008cee2a MOV dword ptr [0xb508d0],0x18c */
    wr32(0xb4fbc0u, (uint32_t)(0x18060u));  /* 008cee34 MOV dword ptr [0xb4fbc0],0x18060 */
    wr32(0xb50f58u, (uint32_t)(0xcu));  /* 008cee3e MOV dword ptr [0xb50f58],0xc */
    {   /* 008cee48 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cee4du);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x8cee48u; recomp_jump(c, 0x8cee4du); return;
}
__attribute__((noinline)) void fn_008cee4d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008cee4d MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 008cee51 CMP dword ptr [ESI + 0x18],0x8 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x8cee55u; recomp_jump(c, 0x8cf175u); return; }  /* 008cee55 JAE 0x8cf175 */
    c->eip = 0x8cee55u; recomp_jump(c, 0x8cee5bu); return;
}
__attribute__((noinline)) void fn_008cee5b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x2cu);  /* 008cee5b LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 008cee5f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cee60 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cee65u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cee60u; recomp_jump(c, 0x8cee65u); return;
}
__attribute__((noinline)) void fn_008cee65(X86 *RECOMP_CTX c) {
    {   /* 008cee65 ADD ESP,0x4 */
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
    {   /* 008cee68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cee69 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x72u));  /* 008cee6d MOV byte ptr [ESP + 0x394],0x72 */
    {   /* 008cee75 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cee7au);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cee75u; recomp_jump(c, 0x8cee7au); return;
}
__attribute__((noinline)) void fn_008cee7a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 008cee7a MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 008cee7e CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cee80 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cee88u; recomp_jump(c, 0x8ceea0u); return; }  /* 008cee88 JE 0x8ceea0 */
    c->eip = 0x8cee88u; recomp_jump(c, 0x8cee8au); return;
}
__attribute__((noinline)) void fn_008cee8a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cee8a MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cee8d MOV ECX,EAX */
    {   /* 008cee8f ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cee92 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cee93 MOV EDX,EDI */
    {   /* 008cee95 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cee97 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cee99u; recomp_jump(c, 0x8ceea0u); return; }  /* 008cee99 JNE 0x8ceea0 */
    c->eip = 0x8cee99u; recomp_jump(c, 0x8cee9bu); return;
}
__attribute__((noinline)) void fn_008cee9b(X86 *RECOMP_CTX c) {
    {   /* 008cee9b CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceea0u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cee9bu; recomp_jump(c, 0x8ceea0u); return;
}
__attribute__((noinline)) void fn_008ceea0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008ceea0 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008ceea4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceea6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceea8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceea9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceeaa CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceeafu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8ceeaau; recomp_jump(c, 0x8ceeafu); return;
}
__attribute__((noinline)) void fn_008ceeaf(X86 *RECOMP_CTX c) {
    {   /* 008ceeaf ADD ESP,0x10 */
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
    {   /* 008ceeb2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceeb3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008ceeb4 MOV ECX,ESI */
    {   /* 008ceeb6 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceebbu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8ceeb6u; recomp_jump(c, 0x8ceebbu); return;
}
__attribute__((noinline)) void fn_008ceebb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x34u);  /* 008ceebb LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 008ceebf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008ceec0 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceec5u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8ceec0u; recomp_jump(c, 0x8ceec5u); return;
}
__attribute__((noinline)) void fn_008ceec5(X86 *RECOMP_CTX c) {
    {   /* 008ceec5 ADD ESP,0x4 */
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
    {   /* 008ceec8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008ceec9 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x73u));  /* 008ceecd MOV byte ptr [ESP + 0x394],0x73 */
    {   /* 008ceed5 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8ceedau);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ceed5u; recomp_jump(c, 0x8ceedau); return;
}
__attribute__((noinline)) void fn_008ceeda(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 008ceeda MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 008ceede CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008ceee0 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8ceee8u; recomp_jump(c, 0x8cef00u); return; }  /* 008ceee8 JE 0x8cef00 */
    c->eip = 0x8ceee8u; recomp_jump(c, 0x8ceeeau); return;
}
__attribute__((noinline)) void fn_008ceeea(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008ceeea MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008ceeed MOV ECX,EAX */
    {   /* 008ceeef ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008ceef2 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008ceef3 MOV EDX,EDI */
    {   /* 008ceef5 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008ceef7 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8ceef9u; recomp_jump(c, 0x8cef00u); return; }  /* 008ceef9 JNE 0x8cef00 */
    c->eip = 0x8ceef9u; recomp_jump(c, 0x8ceefbu); return;
}
__attribute__((noinline)) void fn_008ceefb(X86 *RECOMP_CTX c) {
    {   /* 008ceefb CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef00u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8ceefbu; recomp_jump(c, 0x8cef00u); return;
}
__attribute__((noinline)) void fn_008cef00(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cef00 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cef04 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef06 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef08 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef0a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef0b CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef10u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cef0bu; recomp_jump(c, 0x8cef10u); return;
}
__attribute__((noinline)) void fn_008cef10(X86 *RECOMP_CTX c) {
    {   /* 008cef10 ADD ESP,0x10 */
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
    {   /* 008cef13 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef14 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cef16 MOV ECX,ESI */
    {   /* 008cef18 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef1du);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cef18u; recomp_jump(c, 0x8cef1du); return;
}
__attribute__((noinline)) void fn_008cef1d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x3cu);  /* 008cef1d LEA ECX,dword ptr [ESP + 0x3c] */
    {   /* 008cef21 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef22 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef27u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cef22u; recomp_jump(c, 0x8cef27u); return;
}
__attribute__((noinline)) void fn_008cef27(X86 *RECOMP_CTX c) {
    {   /* 008cef27 ADD ESP,0x4 */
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
    {   /* 008cef2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cef2b LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x74u));  /* 008cef2f MOV byte ptr [ESP + 0x394],0x74 */
    {   /* 008cef37 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef3cu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cef37u; recomp_jump(c, 0x8cef3cu); return;
}
__attribute__((noinline)) void fn_008cef3c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 008cef3c MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 008cef40 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cef42 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cef4au; recomp_jump(c, 0x8cef62u); return; }  /* 008cef4a JE 0x8cef62 */
    c->eip = 0x8cef4au; recomp_jump(c, 0x8cef4cu); return;
}
__attribute__((noinline)) void fn_008cef4c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cef4c MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cef4f MOV ECX,EAX */
    {   /* 008cef51 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cef54 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cef55 MOV EDX,EDI */
    {   /* 008cef57 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cef59 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cef5bu; recomp_jump(c, 0x8cef62u); return; }  /* 008cef5b JNE 0x8cef62 */
    c->eip = 0x8cef5bu; recomp_jump(c, 0x8cef5du); return;
}
__attribute__((noinline)) void fn_008cef5d(X86 *RECOMP_CTX c) {
    {   /* 008cef5d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef62u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cef5du; recomp_jump(c, 0x8cef62u); return;
}
__attribute__((noinline)) void fn_008cef62(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cef62 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cef66 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef68 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef6a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef6c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef6d CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef72u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cef6du; recomp_jump(c, 0x8cef72u); return;
}
__attribute__((noinline)) void fn_008cef72(X86 *RECOMP_CTX c) {
    {   /* 008cef72 ADD ESP,0x10 */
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
    {   /* 008cef75 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef76 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cef78 MOV ECX,ESI */
    {   /* 008cef7a CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef7fu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cef7au; recomp_jump(c, 0x8cef7fu); return;
}
__attribute__((noinline)) void fn_008cef7f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x44u);  /* 008cef7f LEA EDX,dword ptr [ESP + 0x44] */
    {   /* 008cef83 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cef84 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef89u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cef84u; recomp_jump(c, 0x8cef89u); return;
}
__attribute__((noinline)) void fn_008cef89(X86 *RECOMP_CTX c) {
    {   /* 008cef89 ADD ESP,0x4 */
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
    {   /* 008cef8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cef8d LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x75u));  /* 008cef91 MOV byte ptr [ESP + 0x394],0x75 */
    {   /* 008cef99 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cef9eu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cef99u; recomp_jump(c, 0x8cef9eu); return;
}
__attribute__((noinline)) void fn_008cef9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 008cef9e MOV EAX,dword ptr [ESP + 0x44] */
    {   /* 008cefa2 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cefa4 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cefacu; recomp_jump(c, 0x8cefc4u); return; }  /* 008cefac JE 0x8cefc4 */
    c->eip = 0x8cefacu; recomp_jump(c, 0x8cefaeu); return;
}
__attribute__((noinline)) void fn_008cefae(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cefae MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cefb1 MOV ECX,EAX */
    {   /* 008cefb3 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cefb6 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cefb7 MOV EDX,EDI */
    {   /* 008cefb9 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cefbb MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cefbdu; recomp_jump(c, 0x8cefc4u); return; }  /* 008cefbd JNE 0x8cefc4 */
    c->eip = 0x8cefbdu; recomp_jump(c, 0x8cefbfu); return;
}
__attribute__((noinline)) void fn_008cefbf(X86 *RECOMP_CTX c) {
    {   /* 008cefbf CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cefc4u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cefbfu; recomp_jump(c, 0x8cefc4u); return;
}
__attribute__((noinline)) void fn_008cefc4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cefc4 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cefc8 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cefca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cefcc PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cefce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cefcf CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cefd4u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cefcfu; recomp_jump(c, 0x8cefd4u); return;
}
__attribute__((noinline)) void fn_008cefd4(X86 *RECOMP_CTX c) {
    {   /* 008cefd4 ADD ESP,0x10 */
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
    {   /* 008cefd7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cefd8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cefda MOV ECX,ESI */
    {   /* 008cefdc CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cefe1u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cefdcu; recomp_jump(c, 0x8cefe1u); return;
}
__attribute__((noinline)) void fn_008cefe1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x4cu);  /* 008cefe1 LEA EAX,dword ptr [ESP + 0x4c] */
    {   /* 008cefe5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cefe6 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cefebu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cefe6u; recomp_jump(c, 0x8cefebu); return;
}
__attribute__((noinline)) void fn_008cefeb(X86 *RECOMP_CTX c) {
    {   /* 008cefeb ADD ESP,0x4 */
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
    {   /* 008cefee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cefef LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x76u));  /* 008ceff3 MOV byte ptr [ESP + 0x394],0x76 */
    {   /* 008ceffb CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf000u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8ceffbu; recomp_jump(c, 0x8cf000u); return;
}
__attribute__((noinline)) void fn_008cf000(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 008cf000 MOV EAX,dword ptr [ESP + 0x4c] */
    {   /* 008cf004 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf006 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf00eu; recomp_jump(c, 0x8cf026u); return; }  /* 008cf00e JE 0x8cf026 */
    c->eip = 0x8cf00eu; recomp_jump(c, 0x8cf010u); return;
}
__attribute__((noinline)) void fn_008cf010(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf010 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf013 MOV ECX,EAX */
    {   /* 008cf015 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf018 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf019 MOV EDX,EDI */
    {   /* 008cf01b CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf01d MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf01fu; recomp_jump(c, 0x8cf026u); return; }  /* 008cf01f JNE 0x8cf026 */
    c->eip = 0x8cf01fu; recomp_jump(c, 0x8cf021u); return;
}
__attribute__((noinline)) void fn_008cf021(X86 *RECOMP_CTX c) {
    {   /* 008cf021 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf026u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf021u; recomp_jump(c, 0x8cf026u); return;
}
__attribute__((noinline)) void fn_008cf026(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf026 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf02a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf02c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf02e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf030 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf031 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf036u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf031u; recomp_jump(c, 0x8cf036u); return;
}
__attribute__((noinline)) void fn_008cf036(X86 *RECOMP_CTX c) {
    {   /* 008cf036 ADD ESP,0x10 */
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
    {   /* 008cf039 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf03a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf03c MOV ECX,ESI */
    {   /* 008cf03e CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf043u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf03eu; recomp_jump(c, 0x8cf043u); return;
}
__attribute__((noinline)) void fn_008cf043(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x54u);  /* 008cf043 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 008cf047 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf048 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf04du);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf048u; recomp_jump(c, 0x8cf04du); return;
}
__attribute__((noinline)) void fn_008cf04d(X86 *RECOMP_CTX c) {
    {   /* 008cf04d ADD ESP,0x4 */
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
    {   /* 008cf050 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf051 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x77u));  /* 008cf055 MOV byte ptr [ESP + 0x394],0x77 */
    {   /* 008cf05d CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf062u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf05du; recomp_jump(c, 0x8cf062u); return;
}
__attribute__((noinline)) void fn_008cf062(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 008cf062 MOV EAX,dword ptr [ESP + 0x54] */
    {   /* 008cf066 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf068 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf070u; recomp_jump(c, 0x8cf088u); return; }  /* 008cf070 JE 0x8cf088 */
    c->eip = 0x8cf070u; recomp_jump(c, 0x8cf072u); return;
}
__attribute__((noinline)) void fn_008cf072(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf072 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf075 MOV ECX,EAX */
    {   /* 008cf077 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf07a DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf07b MOV EDX,EDI */
    {   /* 008cf07d CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf07f MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf081u; recomp_jump(c, 0x8cf088u); return; }  /* 008cf081 JNE 0x8cf088 */
    c->eip = 0x8cf081u; recomp_jump(c, 0x8cf083u); return;
}
__attribute__((noinline)) void fn_008cf083(X86 *RECOMP_CTX c) {
    {   /* 008cf083 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf088u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf083u; recomp_jump(c, 0x8cf088u); return;
}
__attribute__((noinline)) void fn_008cf088(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf088 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf08c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf08d PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf08f PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf091 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf092 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf097u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf092u; recomp_jump(c, 0x8cf097u); return;
}
__attribute__((noinline)) void fn_008cf097(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f420u);  /* 008cf097 MOV EDX,dword ptr [0xb4f420] */
    {   /* 008cf09d ADD ESP,0x10 */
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
    {   /* 008cf0a0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008cf0a1 MOV ECX,EDI */
    {   /* 008cf0a3 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf0a8u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8cf0a3u; recomp_jump(c, 0x8cf0a8u); return;
}
__attribute__((noinline)) void fn_008cf0a8(X86 *RECOMP_CTX c) {
    {   /* 008cf0a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf0a9 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf0ab MOV ECX,ESI */
    {   /* 008cf0ad CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf0b2u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf0adu; recomp_jump(c, 0x8cf0b2u); return;
}
__attribute__((noinline)) void fn_008cf0b2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x5cu);  /* 008cf0b2 LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 008cf0b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf0b7 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf0bcu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf0b7u; recomp_jump(c, 0x8cf0bcu); return;
}
__attribute__((noinline)) void fn_008cf0bc(X86 *RECOMP_CTX c) {
    {   /* 008cf0bc ADD ESP,0x4 */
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
    {   /* 008cf0bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf0c0 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x78u));  /* 008cf0c4 MOV byte ptr [ESP + 0x394],0x78 */
    {   /* 008cf0cc CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf0d1u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf0ccu; recomp_jump(c, 0x8cf0d1u); return;
}
__attribute__((noinline)) void fn_008cf0d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x5cu));  /* 008cf0d1 MOV EAX,dword ptr [ESP + 0x5c] */
    {   /* 008cf0d5 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf0d7 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf0dfu; recomp_jump(c, 0x8cf0f7u); return; }  /* 008cf0df JE 0x8cf0f7 */
    c->eip = 0x8cf0dfu; recomp_jump(c, 0x8cf0e1u); return;
}
__attribute__((noinline)) void fn_008cf0e1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf0e1 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf0e4 MOV ECX,EAX */
    {   /* 008cf0e6 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf0e9 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf0ea MOV EDX,EDI */
    {   /* 008cf0ec CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf0ee MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf0f0u; recomp_jump(c, 0x8cf0f7u); return; }  /* 008cf0f0 JNE 0x8cf0f7 */
    c->eip = 0x8cf0f0u; recomp_jump(c, 0x8cf0f2u); return;
}
__attribute__((noinline)) void fn_008cf0f2(X86 *RECOMP_CTX c) {
    {   /* 008cf0f2 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf0f7u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf0f2u; recomp_jump(c, 0x8cf0f7u); return;
}
__attribute__((noinline)) void fn_008cf0f7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf0f7 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf0fb PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf0fd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf0ff PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf101 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf102 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf107u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf102u; recomp_jump(c, 0x8cf107u); return;
}
__attribute__((noinline)) void fn_008cf107(X86 *RECOMP_CTX c) {
    {   /* 008cf107 ADD ESP,0x10 */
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
    {   /* 008cf10a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf10b PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf10d MOV ECX,ESI */
    {   /* 008cf10f CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf114u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf10fu; recomp_jump(c, 0x8cf114u); return;
}
__attribute__((noinline)) void fn_008cf114(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x64u);  /* 008cf114 LEA ECX,dword ptr [ESP + 0x64] */
    {   /* 008cf118 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf119 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf11eu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf119u; recomp_jump(c, 0x8cf11eu); return;
}
__attribute__((noinline)) void fn_008cf11e(X86 *RECOMP_CTX c) {
    {   /* 008cf11e ADD ESP,0x4 */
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
    {   /* 008cf121 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf122 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x79u));  /* 008cf126 MOV byte ptr [ESP + 0x394],0x79 */
    {   /* 008cf12e CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf133u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf12eu; recomp_jump(c, 0x8cf133u); return;
}
__attribute__((noinline)) void fn_008cf133(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 008cf133 MOV EAX,dword ptr [ESP + 0x64] */
    {   /* 008cf137 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf139 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf141u; recomp_jump(c, 0x8cf159u); return; }  /* 008cf141 JE 0x8cf159 */
    c->eip = 0x8cf141u; recomp_jump(c, 0x8cf143u); return;
}
__attribute__((noinline)) void fn_008cf143(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf143 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf146 MOV ECX,EAX */
    {   /* 008cf148 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf14b DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf14c MOV EDX,EDI */
    {   /* 008cf14e CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf150 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf152u; recomp_jump(c, 0x8cf159u); return; }  /* 008cf152 JNE 0x8cf159 */
    c->eip = 0x8cf152u; recomp_jump(c, 0x8cf154u); return;
}
__attribute__((noinline)) void fn_008cf154(X86 *RECOMP_CTX c) {
    {   /* 008cf154 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf159u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf154u; recomp_jump(c, 0x8cf159u); return;
}
__attribute__((noinline)) void fn_008cf159(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf159 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf15d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf15e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf160 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf162 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf163 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf168u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf163u; recomp_jump(c, 0x8cf168u); return;
}
__attribute__((noinline)) void fn_008cf168(X86 *RECOMP_CTX c) {
    {   /* 008cf168 ADD ESP,0x10 */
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
    {   /* 008cf16b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf16c PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf16e MOV ECX,ESI */
    {   /* 008cf170 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf175u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf170u; recomp_jump(c, 0x8cf175u); return;
}
__attribute__((noinline)) void fn_008cf175(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb51618u);  /* 008cf175 MOV EDX,dword ptr [0xb51618] */
    {   /* 008cf17b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf17c MOV ECX,ESI */
    {   /* 008cf17e CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf183u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8cf17eu; recomp_jump(c, 0x8cf183u); return;
}
__attribute__((noinline)) void fn_008cf183(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51894u);  /* 008cf183 MOV EAX,dword ptr [0xb51894] */
    {   /* 008cf188 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf189 MOV ECX,ESI */
    {   /* 008cf18b CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf190u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8cf18bu; recomp_jump(c, 0x8cf190u); return;
}
__attribute__((noinline)) void fn_008cf190(X86 *RECOMP_CTX c) {
    {   /* 008cf190 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf193u; recomp_jump(c, 0x8cf19du); return; }  /* 008cf193 JNE 0x8cf19d */
    c->eip = 0x8cf193u; recomp_jump(c, 0x8cf195u); return;
}
__attribute__((noinline)) void fn_008cf195(X86 *RECOMP_CTX c) {
    {   /* 008cf195 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf19au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf195u; recomp_jump(c, 0x8cf19au); return;
}
__attribute__((noinline)) void fn_008cf19a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf19a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf19au; recomp_jump(c, 0x8cf19du); return;
}
__attribute__((noinline)) void fn_008cf19d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf19d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf1a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1a1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1a2 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1a4 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf1a9u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf1a4u; recomp_jump(c, 0x8cf1a9u); return;
}
__attribute__((noinline)) void fn_008cf1a9(X86 *RECOMP_CTX c) {
    {   /* 008cf1a9 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf1acu; recomp_jump(c, 0x8cf1b6u); return; }  /* 008cf1ac JNE 0x8cf1b6 */
    c->eip = 0x8cf1acu; recomp_jump(c, 0x8cf1aeu); return;
}
__attribute__((noinline)) void fn_008cf1ae(X86 *RECOMP_CTX c) {
    {   /* 008cf1ae CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf1b3u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf1aeu; recomp_jump(c, 0x8cf1b3u); return;
}
__attribute__((noinline)) void fn_008cf1b3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf1b3 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf1b3u; recomp_jump(c, 0x8cf1b6u); return;
}
__attribute__((noinline)) void fn_008cf1b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf1b6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf1b9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1ba PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1bb PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1bd CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf1c2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf1bdu; recomp_jump(c, 0x8cf1c2u); return;
}
__attribute__((noinline)) void fn_008cf1c2(X86 *RECOMP_CTX c) {
    {   /* 008cf1c2 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf1c5u; recomp_jump(c, 0x8cf1cfu); return; }  /* 008cf1c5 JNE 0x8cf1cf */
    c->eip = 0x8cf1c5u; recomp_jump(c, 0x8cf1c7u); return;
}
__attribute__((noinline)) void fn_008cf1c7(X86 *RECOMP_CTX c) {
    {   /* 008cf1c7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf1ccu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf1c7u; recomp_jump(c, 0x8cf1ccu); return;
}
__attribute__((noinline)) void fn_008cf1cc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf1cc MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf1ccu; recomp_jump(c, 0x8cf1cfu); return;
}
__attribute__((noinline)) void fn_008cf1cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf1cf MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf1d2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1d5 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1d7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf1dcu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf1d7u; recomp_jump(c, 0x8cf1dcu); return;
}
__attribute__((noinline)) void fn_008cf1dc(X86 *RECOMP_CTX c) {
    {   /* 008cf1dc CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf1dfu; recomp_jump(c, 0x8cf1e9u); return; }  /* 008cf1df JNE 0x8cf1e9 */
    c->eip = 0x8cf1dfu; recomp_jump(c, 0x8cf1e1u); return;
}
__attribute__((noinline)) void fn_008cf1e1(X86 *RECOMP_CTX c) {
    {   /* 008cf1e1 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf1e6u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf1e1u; recomp_jump(c, 0x8cf1e6u); return;
}
__attribute__((noinline)) void fn_008cf1e6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf1e6 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf1e6u; recomp_jump(c, 0x8cf1e9u); return;
}
__attribute__((noinline)) void fn_008cf1e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf1e9 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf1ec PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1ed PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1ef PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf1f1 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf1f6u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf1f1u; recomp_jump(c, 0x8cf1f6u); return;
}
__attribute__((noinline)) void fn_008cf1f6(X86 *RECOMP_CTX c) {
    {   /* 008cf1f6 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf1f9u; recomp_jump(c, 0x8cf203u); return; }  /* 008cf1f9 JNE 0x8cf203 */
    c->eip = 0x8cf1f9u; recomp_jump(c, 0x8cf1fbu); return;
}
__attribute__((noinline)) void fn_008cf1fb(X86 *RECOMP_CTX c) {
    {   /* 008cf1fb CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf200u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf1fbu; recomp_jump(c, 0x8cf200u); return;
}
__attribute__((noinline)) void fn_008cf200(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf200 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf200u; recomp_jump(c, 0x8cf203u); return;
}
__attribute__((noinline)) void fn_008cf203(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf203 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf206 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf207 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf209 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf20b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf210u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf20bu; recomp_jump(c, 0x8cf210u); return;
}
__attribute__((noinline)) void fn_008cf210(X86 *RECOMP_CTX c) {
    {   /* 008cf210 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf213u; recomp_jump(c, 0x8cf21du); return; }  /* 008cf213 JNE 0x8cf21d */
    c->eip = 0x8cf213u; recomp_jump(c, 0x8cf215u); return;
}
__attribute__((noinline)) void fn_008cf215(X86 *RECOMP_CTX c) {
    {   /* 008cf215 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf21au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf215u; recomp_jump(c, 0x8cf21au); return;
}
__attribute__((noinline)) void fn_008cf21a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf21a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf21au; recomp_jump(c, 0x8cf21du); return;
}
__attribute__((noinline)) void fn_008cf21d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf21d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf220 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf221 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf222 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf224 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf229u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf224u; recomp_jump(c, 0x8cf229u); return;
}
__attribute__((noinline)) void fn_008cf229(X86 *RECOMP_CTX c) {
    {   /* 008cf229 PUSH 0xb51cc0 */
        uint32_t v_ = 0xb51cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 008cf22e LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb5025cu, (uint32_t)(c->r[5]));  /* 008cf232 MOV dword ptr [0xb5025c],EBP */
    wr32(0xb508e4u, (uint32_t)(0x18cu));  /* 008cf238 MOV dword ptr [0xb508e4],0x18c */
    wr32(0xb4fbd4u, (uint32_t)(0x18060u));  /* 008cf242 MOV dword ptr [0xb4fbd4],0x18060 */
    wr32(0xb50f6cu, (uint32_t)(0xcu));  /* 008cf24c MOV dword ptr [0xb50f6c],0xc */
    {   /* 008cf256 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf25bu);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x8cf256u; recomp_jump(c, 0x8cf25bu); return;
}
__attribute__((noinline)) void fn_008cf25b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008cf25b MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 008cf25f CMP dword ptr [ESI + 0x18],0x8 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x8cf263u; recomp_jump(c, 0x8cf5a1u); return; }  /* 008cf263 JAE 0x8cf5a1 */
    c->eip = 0x8cf263u; recomp_jump(c, 0x8cf269u); return;
}
__attribute__((noinline)) void fn_008cf269(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x6cu);  /* 008cf269 LEA ECX,dword ptr [ESP + 0x6c] */
    {   /* 008cf26d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf26e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf273u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf26eu; recomp_jump(c, 0x8cf273u); return;
}
__attribute__((noinline)) void fn_008cf273(X86 *RECOMP_CTX c) {
    {   /* 008cf273 ADD ESP,0x4 */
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
    {   /* 008cf276 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf277 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x7au));  /* 008cf27b MOV byte ptr [ESP + 0x394],0x7a */
    {   /* 008cf283 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf288u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf283u; recomp_jump(c, 0x8cf288u); return;
}
__attribute__((noinline)) void fn_008cf288(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x6cu));  /* 008cf288 MOV EAX,dword ptr [ESP + 0x6c] */
    {   /* 008cf28c CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf28e MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf296u; recomp_jump(c, 0x8cf2aeu); return; }  /* 008cf296 JE 0x8cf2ae */
    c->eip = 0x8cf296u; recomp_jump(c, 0x8cf298u); return;
}
__attribute__((noinline)) void fn_008cf298(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf298 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf29b MOV ECX,EAX */
    {   /* 008cf29d ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf2a0 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf2a1 MOV EDX,EDI */
    {   /* 008cf2a3 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf2a5 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf2a7u; recomp_jump(c, 0x8cf2aeu); return; }  /* 008cf2a7 JNE 0x8cf2ae */
    c->eip = 0x8cf2a7u; recomp_jump(c, 0x8cf2a9u); return;
}
__attribute__((noinline)) void fn_008cf2a9(X86 *RECOMP_CTX c) {
    {   /* 008cf2a9 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf2aeu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf2a9u; recomp_jump(c, 0x8cf2aeu); return;
}
__attribute__((noinline)) void fn_008cf2ae(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf2ae MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf2b2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf2b4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf2b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf2b7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf2b8 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf2bdu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf2b8u; recomp_jump(c, 0x8cf2bdu); return;
}
__attribute__((noinline)) void fn_008cf2bd(X86 *RECOMP_CTX c) {
    {   /* 008cf2bd ADD ESP,0x10 */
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
    {   /* 008cf2c0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf2c1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf2c2 MOV ECX,ESI */
    {   /* 008cf2c4 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf2c9u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf2c4u; recomp_jump(c, 0x8cf2c9u); return;
}
__attribute__((noinline)) void fn_008cf2c9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x74u);  /* 008cf2c9 LEA EDX,dword ptr [ESP + 0x74] */
    {   /* 008cf2cd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf2ce CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf2d3u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf2ceu; recomp_jump(c, 0x8cf2d3u); return;
}
__attribute__((noinline)) void fn_008cf2d3(X86 *RECOMP_CTX c) {
    {   /* 008cf2d3 ADD ESP,0x4 */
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
    {   /* 008cf2d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf2d7 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x7bu));  /* 008cf2db MOV byte ptr [ESP + 0x394],0x7b */
    {   /* 008cf2e3 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf2e8u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf2e3u; recomp_jump(c, 0x8cf2e8u); return;
}
__attribute__((noinline)) void fn_008cf2e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x74u));  /* 008cf2e8 MOV EAX,dword ptr [ESP + 0x74] */
    {   /* 008cf2ec CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf2ee MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf2f6u; recomp_jump(c, 0x8cf30eu); return; }  /* 008cf2f6 JE 0x8cf30e */
    c->eip = 0x8cf2f6u; recomp_jump(c, 0x8cf2f8u); return;
}
__attribute__((noinline)) void fn_008cf2f8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf2f8 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf2fb MOV ECX,EAX */
    {   /* 008cf2fd ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf300 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf301 MOV EDX,EDI */
    {   /* 008cf303 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf305 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf307u; recomp_jump(c, 0x8cf30eu); return; }  /* 008cf307 JNE 0x8cf30e */
    c->eip = 0x8cf307u; recomp_jump(c, 0x8cf309u); return;
}
__attribute__((noinline)) void fn_008cf309(X86 *RECOMP_CTX c) {
    {   /* 008cf309 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf30eu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf309u; recomp_jump(c, 0x8cf30eu); return;
}
__attribute__((noinline)) void fn_008cf30e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf30e MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf312 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf314 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf316 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf318 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf319 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf31eu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf319u; recomp_jump(c, 0x8cf31eu); return;
}
__attribute__((noinline)) void fn_008cf31e(X86 *RECOMP_CTX c) {
    {   /* 008cf31e ADD ESP,0x10 */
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
    {   /* 008cf321 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf322 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf324 MOV ECX,ESI */
    {   /* 008cf326 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf32bu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf326u; recomp_jump(c, 0x8cf32bu); return;
}
__attribute__((noinline)) void fn_008cf32b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x7cu);  /* 008cf32b LEA EAX,dword ptr [ESP + 0x7c] */
    {   /* 008cf32f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf330 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf335u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf330u; recomp_jump(c, 0x8cf335u); return;
}
__attribute__((noinline)) void fn_008cf335(X86 *RECOMP_CTX c) {
    {   /* 008cf335 ADD ESP,0x4 */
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
    {   /* 008cf338 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf339 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x7cu));  /* 008cf33d MOV byte ptr [ESP + 0x394],0x7c */
    {   /* 008cf345 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf34au);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf345u; recomp_jump(c, 0x8cf34au); return;
}
__attribute__((noinline)) void fn_008cf34a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x7cu));  /* 008cf34a MOV EAX,dword ptr [ESP + 0x7c] */
    {   /* 008cf34e CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf350 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf358u; recomp_jump(c, 0x8cf370u); return; }  /* 008cf358 JE 0x8cf370 */
    c->eip = 0x8cf358u; recomp_jump(c, 0x8cf35au); return;
}
__attribute__((noinline)) void fn_008cf35a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf35a MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf35d MOV ECX,EAX */
    {   /* 008cf35f ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf362 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf363 MOV EDX,EDI */
    {   /* 008cf365 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf367 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf369u; recomp_jump(c, 0x8cf370u); return; }  /* 008cf369 JNE 0x8cf370 */
    c->eip = 0x8cf369u; recomp_jump(c, 0x8cf36bu); return;
}
__attribute__((noinline)) void fn_008cf36b(X86 *RECOMP_CTX c) {
    {   /* 008cf36b CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf370u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf36bu; recomp_jump(c, 0x8cf370u); return;
}
__attribute__((noinline)) void fn_008cf370(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf370 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf374 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf376 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf378 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf37a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf37b CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf380u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf37bu; recomp_jump(c, 0x8cf380u); return;
}
__attribute__((noinline)) void fn_008cf380(X86 *RECOMP_CTX c) {
    {   /* 008cf380 ADD ESP,0x10 */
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
    {   /* 008cf383 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf384 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf386 MOV ECX,ESI */
    {   /* 008cf388 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf38du);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf388u; recomp_jump(c, 0x8cf38du); return;
}
__attribute__((noinline)) void fn_008cf38d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x84u);  /* 008cf38d LEA ECX,dword ptr [ESP + 0x84] */
    {   /* 008cf394 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf395 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf39au);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf395u; recomp_jump(c, 0x8cf39au); return;
}
__attribute__((noinline)) void fn_008cf39a(X86 *RECOMP_CTX c) {
    {   /* 008cf39a ADD ESP,0x4 */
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
    {   /* 008cf39d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf39e LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x7du));  /* 008cf3a2 MOV byte ptr [ESP + 0x394],0x7d */
    {   /* 008cf3aa CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf3afu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf3aau; recomp_jump(c, 0x8cf3afu); return;
}
__attribute__((noinline)) void fn_008cf3af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x84u));  /* 008cf3af MOV EAX,dword ptr [ESP + 0x84] */
    {   /* 008cf3b6 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf3b8 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf3c0u; recomp_jump(c, 0x8cf3d8u); return; }  /* 008cf3c0 JE 0x8cf3d8 */
    c->eip = 0x8cf3c0u; recomp_jump(c, 0x8cf3c2u); return;
}
__attribute__((noinline)) void fn_008cf3c2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf3c2 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf3c5 MOV ECX,EAX */
    {   /* 008cf3c7 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf3ca DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf3cb MOV EDX,EDI */
    {   /* 008cf3cd CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf3cf MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf3d1u; recomp_jump(c, 0x8cf3d8u); return; }  /* 008cf3d1 JNE 0x8cf3d8 */
    c->eip = 0x8cf3d1u; recomp_jump(c, 0x8cf3d3u); return;
}
__attribute__((noinline)) void fn_008cf3d3(X86 *RECOMP_CTX c) {
    {   /* 008cf3d3 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf3d8u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf3d3u; recomp_jump(c, 0x8cf3d8u); return;
}
__attribute__((noinline)) void fn_008cf3d8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf3d8 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf3dc PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf3de PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf3e0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf3e2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf3e3 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf3e8u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf3e3u; recomp_jump(c, 0x8cf3e8u); return;
}
__attribute__((noinline)) void fn_008cf3e8(X86 *RECOMP_CTX c) {
    {   /* 008cf3e8 ADD ESP,0x10 */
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
    {   /* 008cf3eb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf3ec PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf3ee MOV ECX,ESI */
    {   /* 008cf3f0 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf3f5u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf3f0u; recomp_jump(c, 0x8cf3f5u); return;
}
__attribute__((noinline)) void fn_008cf3f5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x8cu);  /* 008cf3f5 LEA EDX,dword ptr [ESP + 0x8c] */
    {   /* 008cf3fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf3fd CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf402u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf3fdu; recomp_jump(c, 0x8cf402u); return;
}
__attribute__((noinline)) void fn_008cf402(X86 *RECOMP_CTX c) {
    {   /* 008cf402 ADD ESP,0x4 */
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
    {   /* 008cf405 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf406 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x7eu));  /* 008cf40a MOV byte ptr [ESP + 0x394],0x7e */
    {   /* 008cf412 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf417u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf412u; recomp_jump(c, 0x8cf417u); return;
}
__attribute__((noinline)) void fn_008cf417(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8cu));  /* 008cf417 MOV EAX,dword ptr [ESP + 0x8c] */
    {   /* 008cf41e CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf420 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf428u; recomp_jump(c, 0x8cf440u); return; }  /* 008cf428 JE 0x8cf440 */
    c->eip = 0x8cf428u; recomp_jump(c, 0x8cf42au); return;
}
__attribute__((noinline)) void fn_008cf42a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf42a MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf42d MOV ECX,EAX */
    {   /* 008cf42f ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf432 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf433 MOV EDX,EDI */
    {   /* 008cf435 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf437 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf439u; recomp_jump(c, 0x8cf440u); return; }  /* 008cf439 JNE 0x8cf440 */
    c->eip = 0x8cf439u; recomp_jump(c, 0x8cf43bu); return;
}
__attribute__((noinline)) void fn_008cf43b(X86 *RECOMP_CTX c) {
    {   /* 008cf43b CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf440u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf43bu; recomp_jump(c, 0x8cf440u); return;
}
__attribute__((noinline)) void fn_008cf440(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf440 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf444 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf446 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf448 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf44a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf44b CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf450u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf44bu; recomp_jump(c, 0x8cf450u); return;
}
__attribute__((noinline)) void fn_008cf450(X86 *RECOMP_CTX c) {
    {   /* 008cf450 ADD ESP,0x10 */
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
    {   /* 008cf453 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf454 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf456 MOV ECX,ESI */
    {   /* 008cf458 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf45du);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf458u; recomp_jump(c, 0x8cf45du); return;
}
__attribute__((noinline)) void fn_008cf45d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x94u);  /* 008cf45d LEA EAX,dword ptr [ESP + 0x94] */
    {   /* 008cf464 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf465 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf46au);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf465u; recomp_jump(c, 0x8cf46au); return;
}
__attribute__((noinline)) void fn_008cf46a(X86 *RECOMP_CTX c) {
    {   /* 008cf46a ADD ESP,0x4 */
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
    {   /* 008cf46d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf46e LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x7fu));  /* 008cf472 MOV byte ptr [ESP + 0x394],0x7f */
    {   /* 008cf47a CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf47fu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf47au; recomp_jump(c, 0x8cf47fu); return;
}
__attribute__((noinline)) void fn_008cf47f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x94u));  /* 008cf47f MOV EAX,dword ptr [ESP + 0x94] */
    {   /* 008cf486 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf488 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf490u; recomp_jump(c, 0x8cf4a8u); return; }  /* 008cf490 JE 0x8cf4a8 */
    c->eip = 0x8cf490u; recomp_jump(c, 0x8cf492u); return;
}
__attribute__((noinline)) void fn_008cf492(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf492 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf495 MOV ECX,EAX */
    {   /* 008cf497 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf49a DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf49b MOV EDX,EDI */
    {   /* 008cf49d CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf49f MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf4a1u; recomp_jump(c, 0x8cf4a8u); return; }  /* 008cf4a1 JNE 0x8cf4a8 */
    c->eip = 0x8cf4a1u; recomp_jump(c, 0x8cf4a3u); return;
}
__attribute__((noinline)) void fn_008cf4a3(X86 *RECOMP_CTX c) {
    {   /* 008cf4a3 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf4a8u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf4a3u; recomp_jump(c, 0x8cf4a8u); return;
}
__attribute__((noinline)) void fn_008cf4a8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf4a8 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf4ac PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf4ad PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf4af PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf4b1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf4b2 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf4b7u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf4b2u; recomp_jump(c, 0x8cf4b7u); return;
}
__attribute__((noinline)) void fn_008cf4b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f420u);  /* 008cf4b7 MOV ECX,dword ptr [0xb4f420] */
    {   /* 008cf4bd ADD ESP,0x10 */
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
    {   /* 008cf4c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008cf4c1 MOV ECX,EDI */
    {   /* 008cf4c3 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf4c8u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8cf4c3u; recomp_jump(c, 0x8cf4c8u); return;
}
__attribute__((noinline)) void fn_008cf4c8(X86 *RECOMP_CTX c) {
    {   /* 008cf4c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf4c9 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf4cb MOV ECX,ESI */
    {   /* 008cf4cd CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf4d2u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf4cdu; recomp_jump(c, 0x8cf4d2u); return;
}
__attribute__((noinline)) void fn_008cf4d2(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x9cu);  /* 008cf4d2 LEA EDX,dword ptr [ESP + 0x9c] */
    {   /* 008cf4d9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf4da CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf4dfu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf4dau; recomp_jump(c, 0x8cf4dfu); return;
}
__attribute__((noinline)) void fn_008cf4df(X86 *RECOMP_CTX c) {
    {   /* 008cf4df ADD ESP,0x4 */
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
    {   /* 008cf4e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf4e3 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x80u));  /* 008cf4e7 MOV byte ptr [ESP + 0x394],0x80 */
    {   /* 008cf4ef CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf4f4u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf4efu; recomp_jump(c, 0x8cf4f4u); return;
}
__attribute__((noinline)) void fn_008cf4f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x9cu));  /* 008cf4f4 MOV EAX,dword ptr [ESP + 0x9c] */
    {   /* 008cf4fb CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf4fd MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf505u; recomp_jump(c, 0x8cf51du); return; }  /* 008cf505 JE 0x8cf51d */
    c->eip = 0x8cf505u; recomp_jump(c, 0x8cf507u); return;
}
__attribute__((noinline)) void fn_008cf507(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf507 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf50a MOV ECX,EAX */
    {   /* 008cf50c ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf50f DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf510 MOV EDX,EDI */
    {   /* 008cf512 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf514 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf516u; recomp_jump(c, 0x8cf51du); return; }  /* 008cf516 JNE 0x8cf51d */
    c->eip = 0x8cf516u; recomp_jump(c, 0x8cf518u); return;
}
__attribute__((noinline)) void fn_008cf518(X86 *RECOMP_CTX c) {
    {   /* 008cf518 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf51du);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf518u; recomp_jump(c, 0x8cf51du); return;
}
__attribute__((noinline)) void fn_008cf51d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf51d MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf521 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf523 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf525 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf527 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf528 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf52du);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf528u; recomp_jump(c, 0x8cf52du); return;
}
__attribute__((noinline)) void fn_008cf52d(X86 *RECOMP_CTX c) {
    {   /* 008cf52d ADD ESP,0x10 */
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
    {   /* 008cf530 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf531 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf533 MOV ECX,ESI */
    {   /* 008cf535 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf53au);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf535u; recomp_jump(c, 0x8cf53au); return;
}
__attribute__((noinline)) void fn_008cf53a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xa4u);  /* 008cf53a LEA EAX,dword ptr [ESP + 0xa4] */
    {   /* 008cf541 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf542 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf547u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf542u; recomp_jump(c, 0x8cf547u); return;
}
__attribute__((noinline)) void fn_008cf547(X86 *RECOMP_CTX c) {
    {   /* 008cf547 ADD ESP,0x4 */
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
    {   /* 008cf54a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf54b LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x81u));  /* 008cf54f MOV byte ptr [ESP + 0x394],0x81 */
    {   /* 008cf557 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf55cu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf557u; recomp_jump(c, 0x8cf55cu); return;
}
__attribute__((noinline)) void fn_008cf55c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xa4u));  /* 008cf55c MOV EAX,dword ptr [ESP + 0xa4] */
    {   /* 008cf563 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf565 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf56du; recomp_jump(c, 0x8cf585u); return; }  /* 008cf56d JE 0x8cf585 */
    c->eip = 0x8cf56du; recomp_jump(c, 0x8cf56fu); return;
}
__attribute__((noinline)) void fn_008cf56f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf56f MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf572 MOV ECX,EAX */
    {   /* 008cf574 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf577 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf578 MOV EDX,EDI */
    {   /* 008cf57a CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf57c MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf57eu; recomp_jump(c, 0x8cf585u); return; }  /* 008cf57e JNE 0x8cf585 */
    c->eip = 0x8cf57eu; recomp_jump(c, 0x8cf580u); return;
}
__attribute__((noinline)) void fn_008cf580(X86 *RECOMP_CTX c) {
    {   /* 008cf580 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf585u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf580u; recomp_jump(c, 0x8cf585u); return;
}
__attribute__((noinline)) void fn_008cf585(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf585 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf589 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf58a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf58c PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf58e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf58f CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf594u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf58fu; recomp_jump(c, 0x8cf594u); return;
}
__attribute__((noinline)) void fn_008cf594(X86 *RECOMP_CTX c) {
    {   /* 008cf594 ADD ESP,0x10 */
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
    {   /* 008cf597 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf598 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf59a MOV ECX,ESI */
    {   /* 008cf59c CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf5a1u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf59cu; recomp_jump(c, 0x8cf5a1u); return;
}
__attribute__((noinline)) void fn_008cf5a1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb51620u);  /* 008cf5a1 MOV ECX,dword ptr [0xb51620] */
    {   /* 008cf5a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf5a8 MOV ECX,ESI */
    {   /* 008cf5aa CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf5afu);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8cf5aau; recomp_jump(c, 0x8cf5afu); return;
}
__attribute__((noinline)) void fn_008cf5af(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb51898u);  /* 008cf5af MOV EDX,dword ptr [0xb51898] */
    {   /* 008cf5b5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf5b6 MOV ECX,ESI */
    {   /* 008cf5b8 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf5bdu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8cf5b8u; recomp_jump(c, 0x8cf5bdu); return;
}
__attribute__((noinline)) void fn_008cf5bd(X86 *RECOMP_CTX c) {
    {   /* 008cf5bd CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf5c0u; recomp_jump(c, 0x8cf5cau); return; }  /* 008cf5c0 JNE 0x8cf5ca */
    c->eip = 0x8cf5c0u; recomp_jump(c, 0x8cf5c2u); return;
}
__attribute__((noinline)) void fn_008cf5c2(X86 *RECOMP_CTX c) {
    {   /* 008cf5c2 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf5c7u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf5c2u; recomp_jump(c, 0x8cf5c7u); return;
}
__attribute__((noinline)) void fn_008cf5c7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf5c7 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf5c7u; recomp_jump(c, 0x8cf5cau); return;
}
__attribute__((noinline)) void fn_008cf5ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf5ca MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf5cd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf5ce PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf5cf PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf5d1 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf5d6u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf5d1u; recomp_jump(c, 0x8cf5d6u); return;
}
__attribute__((noinline)) void fn_008cf5d6(X86 *RECOMP_CTX c) {
    {   /* 008cf5d6 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf5d9u; recomp_jump(c, 0x8cf5e3u); return; }  /* 008cf5d9 JNE 0x8cf5e3 */
    c->eip = 0x8cf5d9u; recomp_jump(c, 0x8cf5dbu); return;
}
__attribute__((noinline)) void fn_008cf5db(X86 *RECOMP_CTX c) {
    {   /* 008cf5db CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf5e0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf5dbu; recomp_jump(c, 0x8cf5e0u); return;
}
__attribute__((noinline)) void fn_008cf5e0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf5e0 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf5e0u; recomp_jump(c, 0x8cf5e3u); return;
}
__attribute__((noinline)) void fn_008cf5e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf5e3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf5e6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf5e7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf5e8 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf5ea CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf5efu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf5eau; recomp_jump(c, 0x8cf5efu); return;
}
__attribute__((noinline)) void fn_008cf5ef(X86 *RECOMP_CTX c) {
    {   /* 008cf5ef CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf5f2u; recomp_jump(c, 0x8cf5fcu); return; }  /* 008cf5f2 JNE 0x8cf5fc */
    c->eip = 0x8cf5f2u; recomp_jump(c, 0x8cf5f4u); return;
}
__attribute__((noinline)) void fn_008cf5f4(X86 *RECOMP_CTX c) {
    {   /* 008cf5f4 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf5f9u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf5f4u; recomp_jump(c, 0x8cf5f9u); return;
}
__attribute__((noinline)) void fn_008cf5f9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf5f9 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf5f9u; recomp_jump(c, 0x8cf5fcu); return;
}
__attribute__((noinline)) void fn_008cf5fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf5fc MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf5ff PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf600 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf602 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf604 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf609u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf604u; recomp_jump(c, 0x8cf609u); return;
}
__attribute__((noinline)) void fn_008cf609(X86 *RECOMP_CTX c) {
    {   /* 008cf609 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf60cu; recomp_jump(c, 0x8cf616u); return; }  /* 008cf60c JNE 0x8cf616 */
    c->eip = 0x8cf60cu; recomp_jump(c, 0x8cf60eu); return;
}
__attribute__((noinline)) void fn_008cf60e(X86 *RECOMP_CTX c) {
    {   /* 008cf60e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf613u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf60eu; recomp_jump(c, 0x8cf613u); return;
}
__attribute__((noinline)) void fn_008cf613(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf613 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf613u; recomp_jump(c, 0x8cf616u); return;
}
__attribute__((noinline)) void fn_008cf616(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf616 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf619 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf61a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf61c PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf61e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf623u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf61eu; recomp_jump(c, 0x8cf623u); return;
}
__attribute__((noinline)) void fn_008cf623(X86 *RECOMP_CTX c) {
    {   /* 008cf623 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf626u; recomp_jump(c, 0x8cf630u); return; }  /* 008cf626 JNE 0x8cf630 */
    c->eip = 0x8cf626u; recomp_jump(c, 0x8cf628u); return;
}
__attribute__((noinline)) void fn_008cf628(X86 *RECOMP_CTX c) {
    {   /* 008cf628 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf62du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf628u; recomp_jump(c, 0x8cf62du); return;
}
__attribute__((noinline)) void fn_008cf62d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf62d MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf62du; recomp_jump(c, 0x8cf630u); return;
}
__attribute__((noinline)) void fn_008cf630(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf630 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf633 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf634 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf636 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf638 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf63du);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf638u; recomp_jump(c, 0x8cf63du); return;
}
__attribute__((noinline)) void fn_008cf63d(X86 *RECOMP_CTX c) {
    {   /* 008cf63d CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cf640u; recomp_jump(c, 0x8cf64au); return; }  /* 008cf640 JNE 0x8cf64a */
    c->eip = 0x8cf640u; recomp_jump(c, 0x8cf642u); return;
}
__attribute__((noinline)) void fn_008cf642(X86 *RECOMP_CTX c) {
    {   /* 008cf642 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf647u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cf642u; recomp_jump(c, 0x8cf647u); return;
}
__attribute__((noinline)) void fn_008cf647(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cf647 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cf647u; recomp_jump(c, 0x8cf64au); return;
}
__attribute__((noinline)) void fn_008cf64a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cf64a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cf64d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf64e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf64f PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf651 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf656u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cf651u; recomp_jump(c, 0x8cf656u); return;
}
__attribute__((noinline)) void fn_008cf656(X86 *RECOMP_CTX c) {
    c->r[5] = 0x19082u;  /* 008cf656 MOV EBP,0x19082 */
    {   /* 008cf65b PUSH 0xb51cc4 */
        uint32_t v_ = 0xb51cc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 008cf660 LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50260u, (uint32_t)(c->r[5]));  /* 008cf664 MOV dword ptr [0xb50260],EBP */
    wr32(0xb508e8u, (uint32_t)(0x11cu));  /* 008cf66a MOV dword ptr [0xb508e8],0x11c */
    wr32(0xb4fbd8u, (uint32_t)(0x18000u));  /* 008cf674 MOV dword ptr [0xb4fbd8],0x18000 */
    wr32(0xb50f70u, (uint32_t)(0x8u));  /* 008cf67e MOV dword ptr [0xb50f70],0x8 */
    {   /* 008cf688 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf68du);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x8cf688u; recomp_jump(c, 0x8cf68du); return;
}
__attribute__((noinline)) void fn_008cf68d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008cf68d MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 008cf691 CMP dword ptr [ESI + 0x18],0x8 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x8cf695u; recomp_jump(c, 0x8cf9e4u); return; }  /* 008cf695 JAE 0x8cf9e4 */
    c->eip = 0x8cf695u; recomp_jump(c, 0x8cf69bu); return;
}
__attribute__((noinline)) void fn_008cf69b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xacu);  /* 008cf69b LEA EAX,dword ptr [ESP + 0xac] */
    {   /* 008cf6a2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf6a3 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf6a8u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf6a3u; recomp_jump(c, 0x8cf6a8u); return;
}
__attribute__((noinline)) void fn_008cf6a8(X86 *RECOMP_CTX c) {
    {   /* 008cf6a8 ADD ESP,0x4 */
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
    {   /* 008cf6ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf6ac LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x82u));  /* 008cf6b0 MOV byte ptr [ESP + 0x394],0x82 */
    {   /* 008cf6b8 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf6bdu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf6b8u; recomp_jump(c, 0x8cf6bdu); return;
}
__attribute__((noinline)) void fn_008cf6bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xacu));  /* 008cf6bd MOV EAX,dword ptr [ESP + 0xac] */
    {   /* 008cf6c4 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf6c6 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf6ceu; recomp_jump(c, 0x8cf6e6u); return; }  /* 008cf6ce JE 0x8cf6e6 */
    c->eip = 0x8cf6ceu; recomp_jump(c, 0x8cf6d0u); return;
}
__attribute__((noinline)) void fn_008cf6d0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf6d0 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf6d3 MOV ECX,EAX */
    {   /* 008cf6d5 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf6d8 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf6d9 MOV EDX,EDI */
    {   /* 008cf6db CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf6dd MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf6dfu; recomp_jump(c, 0x8cf6e6u); return; }  /* 008cf6df JNE 0x8cf6e6 */
    c->eip = 0x8cf6dfu; recomp_jump(c, 0x8cf6e1u); return;
}
__attribute__((noinline)) void fn_008cf6e1(X86 *RECOMP_CTX c) {
    {   /* 008cf6e1 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf6e6u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf6e1u; recomp_jump(c, 0x8cf6e6u); return;
}
__attribute__((noinline)) void fn_008cf6e6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf6e6 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf6ea PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf6ec PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf6ee PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf6ef PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf6f0 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf6f5u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf6f0u; recomp_jump(c, 0x8cf6f5u); return;
}
__attribute__((noinline)) void fn_008cf6f5(X86 *RECOMP_CTX c) {
    {   /* 008cf6f5 ADD ESP,0x10 */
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
    {   /* 008cf6f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf6f9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf6fa MOV ECX,ESI */
    {   /* 008cf6fc CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf701u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf6fcu; recomp_jump(c, 0x8cf701u); return;
}
__attribute__((noinline)) void fn_008cf701(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xb4u);  /* 008cf701 LEA ECX,dword ptr [ESP + 0xb4] */
    {   /* 008cf708 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf709 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf70eu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf709u; recomp_jump(c, 0x8cf70eu); return;
}
__attribute__((noinline)) void fn_008cf70e(X86 *RECOMP_CTX c) {
    {   /* 008cf70e ADD ESP,0x4 */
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
    {   /* 008cf711 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf712 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x83u));  /* 008cf716 MOV byte ptr [ESP + 0x394],0x83 */
    {   /* 008cf71e CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf723u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf71eu; recomp_jump(c, 0x8cf723u); return;
}
__attribute__((noinline)) void fn_008cf723(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xb4u));  /* 008cf723 MOV EAX,dword ptr [ESP + 0xb4] */
    {   /* 008cf72a CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf72c MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf734u; recomp_jump(c, 0x8cf74cu); return; }  /* 008cf734 JE 0x8cf74c */
    c->eip = 0x8cf734u; recomp_jump(c, 0x8cf736u); return;
}
__attribute__((noinline)) void fn_008cf736(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf736 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf739 MOV ECX,EAX */
    {   /* 008cf73b ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf73e DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf73f MOV EDX,EDI */
    {   /* 008cf741 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf743 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf745u; recomp_jump(c, 0x8cf74cu); return; }  /* 008cf745 JNE 0x8cf74c */
    c->eip = 0x8cf745u; recomp_jump(c, 0x8cf747u); return;
}
__attribute__((noinline)) void fn_008cf747(X86 *RECOMP_CTX c) {
    {   /* 008cf747 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf74cu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf747u; recomp_jump(c, 0x8cf74cu); return;
}
__attribute__((noinline)) void fn_008cf74c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf74c MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf750 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf752 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf754 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf756 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf757 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf75cu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf757u; recomp_jump(c, 0x8cf75cu); return;
}
__attribute__((noinline)) void fn_008cf75c(X86 *RECOMP_CTX c) {
    {   /* 008cf75c ADD ESP,0x10 */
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
    {   /* 008cf75f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf760 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf762 MOV ECX,ESI */
    {   /* 008cf764 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf769u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf764u; recomp_jump(c, 0x8cf769u); return;
}
__attribute__((noinline)) void fn_008cf769(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xbcu);  /* 008cf769 LEA EDX,dword ptr [ESP + 0xbc] */
    {   /* 008cf770 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf771 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf776u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf771u; recomp_jump(c, 0x8cf776u); return;
}
__attribute__((noinline)) void fn_008cf776(X86 *RECOMP_CTX c) {
    {   /* 008cf776 ADD ESP,0x4 */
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
    {   /* 008cf779 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf77a LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x84u));  /* 008cf77e MOV byte ptr [ESP + 0x394],0x84 */
    {   /* 008cf786 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf78bu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf786u; recomp_jump(c, 0x8cf78bu); return;
}
__attribute__((noinline)) void fn_008cf78b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xbcu));  /* 008cf78b MOV EAX,dword ptr [ESP + 0xbc] */
    {   /* 008cf792 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf794 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf79cu; recomp_jump(c, 0x8cf7b4u); return; }  /* 008cf79c JE 0x8cf7b4 */
    c->eip = 0x8cf79cu; recomp_jump(c, 0x8cf79eu); return;
}
__attribute__((noinline)) void fn_008cf79e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf79e MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf7a1 MOV ECX,EAX */
    {   /* 008cf7a3 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf7a6 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf7a7 MOV EDX,EDI */
    {   /* 008cf7a9 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf7ab MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf7adu; recomp_jump(c, 0x8cf7b4u); return; }  /* 008cf7ad JNE 0x8cf7b4 */
    c->eip = 0x8cf7adu; recomp_jump(c, 0x8cf7afu); return;
}
__attribute__((noinline)) void fn_008cf7af(X86 *RECOMP_CTX c) {
    {   /* 008cf7af CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf7b4u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf7afu; recomp_jump(c, 0x8cf7b4u); return;
}
__attribute__((noinline)) void fn_008cf7b4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf7b4 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf7b8 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf7ba PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf7bc PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf7be PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf7bf CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf7c4u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf7bfu; recomp_jump(c, 0x8cf7c4u); return;
}
__attribute__((noinline)) void fn_008cf7c4(X86 *RECOMP_CTX c) {
    {   /* 008cf7c4 ADD ESP,0x10 */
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
    {   /* 008cf7c7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf7c8 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf7ca MOV ECX,ESI */
    {   /* 008cf7cc CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf7d1u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf7ccu; recomp_jump(c, 0x8cf7d1u); return;
}
__attribute__((noinline)) void fn_008cf7d1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xc4u);  /* 008cf7d1 LEA EAX,dword ptr [ESP + 0xc4] */
    {   /* 008cf7d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf7d9 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf7deu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf7d9u; recomp_jump(c, 0x8cf7deu); return;
}
__attribute__((noinline)) void fn_008cf7de(X86 *RECOMP_CTX c) {
    {   /* 008cf7de ADD ESP,0x4 */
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
    {   /* 008cf7e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf7e2 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x85u));  /* 008cf7e6 MOV byte ptr [ESP + 0x394],0x85 */
    {   /* 008cf7ee CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf7f3u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf7eeu; recomp_jump(c, 0x8cf7f3u); return;
}
__attribute__((noinline)) void fn_008cf7f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xc4u));  /* 008cf7f3 MOV EAX,dword ptr [ESP + 0xc4] */
    {   /* 008cf7fa CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf7fc MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf804u; recomp_jump(c, 0x8cf81cu); return; }  /* 008cf804 JE 0x8cf81c */
    c->eip = 0x8cf804u; recomp_jump(c, 0x8cf806u); return;
}
__attribute__((noinline)) void fn_008cf806(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf806 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf809 MOV ECX,EAX */
    {   /* 008cf80b ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf80e DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf80f MOV EDX,EDI */
    {   /* 008cf811 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf813 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf815u; recomp_jump(c, 0x8cf81cu); return; }  /* 008cf815 JNE 0x8cf81c */
    c->eip = 0x8cf815u; recomp_jump(c, 0x8cf817u); return;
}
__attribute__((noinline)) void fn_008cf817(X86 *RECOMP_CTX c) {
    {   /* 008cf817 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf81cu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf817u; recomp_jump(c, 0x8cf81cu); return;
}
__attribute__((noinline)) void fn_008cf81c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf81c MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf820 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf822 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf824 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf826 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf827 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf82cu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf827u; recomp_jump(c, 0x8cf82cu); return;
}
__attribute__((noinline)) void fn_008cf82c(X86 *RECOMP_CTX c) {
    {   /* 008cf82c ADD ESP,0x10 */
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
    {   /* 008cf82f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf830 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf832 MOV ECX,ESI */
    {   /* 008cf834 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf839u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf834u; recomp_jump(c, 0x8cf839u); return;
}
__attribute__((noinline)) void fn_008cf839(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xccu);  /* 008cf839 LEA ECX,dword ptr [ESP + 0xcc] */
    {   /* 008cf840 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf841 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf846u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf841u; recomp_jump(c, 0x8cf846u); return;
}
__attribute__((noinline)) void fn_008cf846(X86 *RECOMP_CTX c) {
    {   /* 008cf846 ADD ESP,0x4 */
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
    {   /* 008cf849 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf84a LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x86u));  /* 008cf84e MOV byte ptr [ESP + 0x394],0x86 */
    {   /* 008cf856 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf85bu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf856u; recomp_jump(c, 0x8cf85bu); return;
}
__attribute__((noinline)) void fn_008cf85b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xccu));  /* 008cf85b MOV EAX,dword ptr [ESP + 0xcc] */
    {   /* 008cf862 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf864 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf86cu; recomp_jump(c, 0x8cf884u); return; }  /* 008cf86c JE 0x8cf884 */
    c->eip = 0x8cf86cu; recomp_jump(c, 0x8cf86eu); return;
}
__attribute__((noinline)) void fn_008cf86e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf86e MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf871 MOV ECX,EAX */
    {   /* 008cf873 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf876 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf877 MOV EDX,EDI */
    {   /* 008cf879 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf87b MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf87du; recomp_jump(c, 0x8cf884u); return; }  /* 008cf87d JNE 0x8cf884 */
    c->eip = 0x8cf87du; recomp_jump(c, 0x8cf87fu); return;
}
__attribute__((noinline)) void fn_008cf87f(X86 *RECOMP_CTX c) {
    {   /* 008cf87f CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf884u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf87fu; recomp_jump(c, 0x8cf884u); return;
}
__attribute__((noinline)) void fn_008cf884(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf884 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf888 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf88a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf88c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf88e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf88f CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf894u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf88fu; recomp_jump(c, 0x8cf894u); return;
}
__attribute__((noinline)) void fn_008cf894(X86 *RECOMP_CTX c) {
    {   /* 008cf894 ADD ESP,0x10 */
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
    {   /* 008cf897 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf898 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf89a MOV ECX,ESI */
    {   /* 008cf89c CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf8a1u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf89cu; recomp_jump(c, 0x8cf8a1u); return;
}
__attribute__((noinline)) void fn_008cf8a1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xd4u);  /* 008cf8a1 LEA EDX,dword ptr [ESP + 0xd4] */
    {   /* 008cf8a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf8a9 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf8aeu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf8a9u; recomp_jump(c, 0x8cf8aeu); return;
}
__attribute__((noinline)) void fn_008cf8ae(X86 *RECOMP_CTX c) {
    {   /* 008cf8ae ADD ESP,0x4 */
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
    {   /* 008cf8b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf8b2 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x87u));  /* 008cf8b6 MOV byte ptr [ESP + 0x394],0x87 */
    {   /* 008cf8be CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf8c3u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf8beu; recomp_jump(c, 0x8cf8c3u); return;
}
__attribute__((noinline)) void fn_008cf8c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xd4u));  /* 008cf8c3 MOV EAX,dword ptr [ESP + 0xd4] */
    {   /* 008cf8ca CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf8cc MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf8d4u; recomp_jump(c, 0x8cf8ecu); return; }  /* 008cf8d4 JE 0x8cf8ec */
    c->eip = 0x8cf8d4u; recomp_jump(c, 0x8cf8d6u); return;
}
__attribute__((noinline)) void fn_008cf8d6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf8d6 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf8d9 MOV ECX,EAX */
    {   /* 008cf8db ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf8de DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf8df MOV EDX,EDI */
    {   /* 008cf8e1 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf8e3 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf8e5u; recomp_jump(c, 0x8cf8ecu); return; }  /* 008cf8e5 JNE 0x8cf8ec */
    c->eip = 0x8cf8e5u; recomp_jump(c, 0x8cf8e7u); return;
}
__attribute__((noinline)) void fn_008cf8e7(X86 *RECOMP_CTX c) {
    {   /* 008cf8e7 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf8ecu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf8e7u; recomp_jump(c, 0x8cf8ecu); return;
}
__attribute__((noinline)) void fn_008cf8ec(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf8ec MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf8f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf8f1 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf8f3 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf8f5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf8f6 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf8fbu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf8f6u; recomp_jump(c, 0x8cf8fbu); return;
}
__attribute__((noinline)) void fn_008cf8fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f420u);  /* 008cf8fb MOV EAX,dword ptr [0xb4f420] */
    {   /* 008cf900 ADD ESP,0x10 */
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
    {   /* 008cf903 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008cf904 MOV ECX,EDI */
    {   /* 008cf906 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf90bu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8cf906u; recomp_jump(c, 0x8cf90bu); return;
}
__attribute__((noinline)) void fn_008cf90b(X86 *RECOMP_CTX c) {
    {   /* 008cf90b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf90c PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf90e MOV ECX,ESI */
    {   /* 008cf910 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf915u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf910u; recomp_jump(c, 0x8cf915u); return;
}
__attribute__((noinline)) void fn_008cf915(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xdcu);  /* 008cf915 LEA ECX,dword ptr [ESP + 0xdc] */
    {   /* 008cf91c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf91d CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf922u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf91du; recomp_jump(c, 0x8cf922u); return;
}
__attribute__((noinline)) void fn_008cf922(X86 *RECOMP_CTX c) {
    {   /* 008cf922 ADD ESP,0x4 */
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
    {   /* 008cf925 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf926 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x88u));  /* 008cf92a MOV byte ptr [ESP + 0x394],0x88 */
    {   /* 008cf932 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf937u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf932u; recomp_jump(c, 0x8cf937u); return;
}
__attribute__((noinline)) void fn_008cf937(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xdcu));  /* 008cf937 MOV EAX,dword ptr [ESP + 0xdc] */
    {   /* 008cf93e CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf940 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf948u; recomp_jump(c, 0x8cf960u); return; }  /* 008cf948 JE 0x8cf960 */
    c->eip = 0x8cf948u; recomp_jump(c, 0x8cf94au); return;
}
__attribute__((noinline)) void fn_008cf94a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf94a MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf94d MOV ECX,EAX */
    {   /* 008cf94f ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf952 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf953 MOV EDX,EDI */
    {   /* 008cf955 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf957 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf959u; recomp_jump(c, 0x8cf960u); return; }  /* 008cf959 JNE 0x8cf960 */
    c->eip = 0x8cf959u; recomp_jump(c, 0x8cf95bu); return;
}
__attribute__((noinline)) void fn_008cf95b(X86 *RECOMP_CTX c) {
    {   /* 008cf95b CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf960u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf95bu; recomp_jump(c, 0x8cf960u); return;
}
__attribute__((noinline)) void fn_008cf960(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf960 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf964 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf966 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf968 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf96a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf96b CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf970u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf96bu; recomp_jump(c, 0x8cf970u); return;
}
__attribute__((noinline)) void fn_008cf970(X86 *RECOMP_CTX c) {
    {   /* 008cf970 ADD ESP,0x10 */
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
    {   /* 008cf973 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf974 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf976 MOV ECX,ESI */
    {   /* 008cf978 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf97du);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf978u; recomp_jump(c, 0x8cf97du); return;
}
__attribute__((noinline)) void fn_008cf97d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xe4u);  /* 008cf97d LEA EDX,dword ptr [ESP + 0xe4] */
    {   /* 008cf984 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf985 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf98au);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cf985u; recomp_jump(c, 0x8cf98au); return;
}
__attribute__((noinline)) void fn_008cf98a(X86 *RECOMP_CTX c) {
    {   /* 008cf98a ADD ESP,0x4 */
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
    {   /* 008cf98d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cf98e LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x89u));  /* 008cf992 MOV byte ptr [ESP + 0x394],0x89 */
    {   /* 008cf99a CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf99fu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cf99au; recomp_jump(c, 0x8cf99fu); return;
}
__attribute__((noinline)) void fn_008cf99f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xe4u));  /* 008cf99f MOV EAX,dword ptr [ESP + 0xe4] */
    {   /* 008cf9a6 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cf9a8 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cf9b0u; recomp_jump(c, 0x8cf9c8u); return; }  /* 008cf9b0 JE 0x8cf9c8 */
    c->eip = 0x8cf9b0u; recomp_jump(c, 0x8cf9b2u); return;
}
__attribute__((noinline)) void fn_008cf9b2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cf9b2 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cf9b5 MOV ECX,EAX */
    {   /* 008cf9b7 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cf9ba DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cf9bb MOV EDX,EDI */
    {   /* 008cf9bd CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cf9bf MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cf9c1u; recomp_jump(c, 0x8cf9c8u); return; }  /* 008cf9c1 JNE 0x8cf9c8 */
    c->eip = 0x8cf9c1u; recomp_jump(c, 0x8cf9c3u); return;
}
__attribute__((noinline)) void fn_008cf9c3(X86 *RECOMP_CTX c) {
    {   /* 008cf9c3 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf9c8u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cf9c3u; recomp_jump(c, 0x8cf9c8u); return;
}
__attribute__((noinline)) void fn_008cf9c8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cf9c8 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cf9cc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf9cd PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf9cf PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf9d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf9d2 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf9d7u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cf9d2u; recomp_jump(c, 0x8cf9d7u); return;
}
__attribute__((noinline)) void fn_008cf9d7(X86 *RECOMP_CTX c) {
    {   /* 008cf9d7 ADD ESP,0x10 */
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
    {   /* 008cf9da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cf9db PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf9dd MOV ECX,ESI */
    {   /* 008cf9df CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf9e4u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cf9dfu; recomp_jump(c, 0x8cf9e4u); return;
}
__attribute__((noinline)) void fn_008cf9e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb51620u);  /* 008cf9e4 MOV EAX,dword ptr [0xb51620] */
    {   /* 008cf9e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf9ea MOV ECX,ESI */
    {   /* 008cf9ec CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf9f1u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8cf9ecu; recomp_jump(c, 0x8cf9f1u); return;
}
__attribute__((noinline)) void fn_008cf9f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb5189cu);  /* 008cf9f1 MOV ECX,dword ptr [0xb5189c] */
    {   /* 008cf9f7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cf9f8 MOV ECX,ESI */
    {   /* 008cf9fa CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cf9ffu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8cf9fau; recomp_jump(c, 0x8cf9ffu); return;
}
__attribute__((noinline)) void fn_008cf9ff(X86 *RECOMP_CTX c) {
    {   /* 008cf9ff CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfa02u; recomp_jump(c, 0x8cfa0cu); return; }  /* 008cfa02 JNE 0x8cfa0c */
    c->eip = 0x8cfa02u; recomp_jump(c, 0x8cfa04u); return;
}
__attribute__((noinline)) void fn_008cfa04(X86 *RECOMP_CTX c) {
    {   /* 008cfa04 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa09u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfa04u; recomp_jump(c, 0x8cfa09u); return;
}
__attribute__((noinline)) void fn_008cfa09(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfa09 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfa09u; recomp_jump(c, 0x8cfa0cu); return;
}
__attribute__((noinline)) void fn_008cfa0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfa0c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfa0f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa11 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa13 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa18u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfa13u; recomp_jump(c, 0x8cfa18u); return;
}
__attribute__((noinline)) void fn_008cfa18(X86 *RECOMP_CTX c) {
    {   /* 008cfa18 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfa1bu; recomp_jump(c, 0x8cfa25u); return; }  /* 008cfa1b JNE 0x8cfa25 */
    c->eip = 0x8cfa1bu; recomp_jump(c, 0x8cfa1du); return;
}
__attribute__((noinline)) void fn_008cfa1d(X86 *RECOMP_CTX c) {
    {   /* 008cfa1d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa22u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfa1du; recomp_jump(c, 0x8cfa22u); return;
}
__attribute__((noinline)) void fn_008cfa22(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfa22 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfa22u; recomp_jump(c, 0x8cfa25u); return;
}
__attribute__((noinline)) void fn_008cfa25(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfa25 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfa28 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa29 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa2a PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa2c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa31u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfa2cu; recomp_jump(c, 0x8cfa31u); return;
}
__attribute__((noinline)) void fn_008cfa31(X86 *RECOMP_CTX c) {
    {   /* 008cfa31 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfa34u; recomp_jump(c, 0x8cfa3eu); return; }  /* 008cfa34 JNE 0x8cfa3e */
    c->eip = 0x8cfa34u; recomp_jump(c, 0x8cfa36u); return;
}
__attribute__((noinline)) void fn_008cfa36(X86 *RECOMP_CTX c) {
    {   /* 008cfa36 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa3bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfa36u; recomp_jump(c, 0x8cfa3bu); return;
}
__attribute__((noinline)) void fn_008cfa3b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfa3b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfa3bu; recomp_jump(c, 0x8cfa3eu); return;
}
__attribute__((noinline)) void fn_008cfa3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfa3e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfa41 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa42 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa44 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa46 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa4bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfa46u; recomp_jump(c, 0x8cfa4bu); return;
}
__attribute__((noinline)) void fn_008cfa4b(X86 *RECOMP_CTX c) {
    {   /* 008cfa4b CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfa4eu; recomp_jump(c, 0x8cfa58u); return; }  /* 008cfa4e JNE 0x8cfa58 */
    c->eip = 0x8cfa4eu; recomp_jump(c, 0x8cfa50u); return;
}
__attribute__((noinline)) void fn_008cfa50(X86 *RECOMP_CTX c) {
    {   /* 008cfa50 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa55u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfa50u; recomp_jump(c, 0x8cfa55u); return;
}
__attribute__((noinline)) void fn_008cfa55(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfa55 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfa55u; recomp_jump(c, 0x8cfa58u); return;
}
__attribute__((noinline)) void fn_008cfa58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfa58 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfa5b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa5c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa5e PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa60 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa65u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfa60u; recomp_jump(c, 0x8cfa65u); return;
}
__attribute__((noinline)) void fn_008cfa65(X86 *RECOMP_CTX c) {
    {   /* 008cfa65 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfa68u; recomp_jump(c, 0x8cfa72u); return; }  /* 008cfa68 JNE 0x8cfa72 */
    c->eip = 0x8cfa68u; recomp_jump(c, 0x8cfa6au); return;
}
__attribute__((noinline)) void fn_008cfa6a(X86 *RECOMP_CTX c) {
    {   /* 008cfa6a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa6fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfa6au; recomp_jump(c, 0x8cfa6fu); return;
}
__attribute__((noinline)) void fn_008cfa6f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfa6f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfa6fu; recomp_jump(c, 0x8cfa72u); return;
}
__attribute__((noinline)) void fn_008cfa72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfa72 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfa75 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa76 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa78 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa7a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa7fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfa7au; recomp_jump(c, 0x8cfa7fu); return;
}
__attribute__((noinline)) void fn_008cfa7f(X86 *RECOMP_CTX c) {
    {   /* 008cfa7f CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfa82u; recomp_jump(c, 0x8cfa8cu); return; }  /* 008cfa82 JNE 0x8cfa8c */
    c->eip = 0x8cfa82u; recomp_jump(c, 0x8cfa84u); return;
}
__attribute__((noinline)) void fn_008cfa84(X86 *RECOMP_CTX c) {
    {   /* 008cfa84 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa89u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfa84u; recomp_jump(c, 0x8cfa89u); return;
}
__attribute__((noinline)) void fn_008cfa89(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfa89 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfa89u; recomp_jump(c, 0x8cfa8cu); return;
}
__attribute__((noinline)) void fn_008cfa8c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfa8c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfa8f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa91 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfa93 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfa98u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfa93u; recomp_jump(c, 0x8cfa98u); return;
}
__attribute__((noinline)) void fn_008cfa98(X86 *RECOMP_CTX c) {
    {   /* 008cfa98 PUSH 0xb51cd4 */
        uint32_t v_ = 0xb51cd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 008cfa9d LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50264u, (uint32_t)(c->r[5]));  /* 008cfaa1 MOV dword ptr [0xb50264],EBP */
    wr32(0xb508ecu, (uint32_t)(0x19cu));  /* 008cfaa7 MOV dword ptr [0xb508ec],0x19c */
    wr32(0xb4fbdcu, (uint32_t)(0x18000u));  /* 008cfab1 MOV dword ptr [0xb4fbdc],0x18000 */
    wr32(0xb50f74u, (uint32_t)(0xcu));  /* 008cfabb MOV dword ptr [0xb50f74],0xc */
    {   /* 008cfac5 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfacau);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x8cfac5u; recomp_jump(c, 0x8cfacau); return;
}
__attribute__((noinline)) void fn_008cfaca(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008cfaca MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 008cface CMP dword ptr [ESI + 0x18],0x8 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x8cfad2u; recomp_jump(c, 0x8cfe22u); return; }  /* 008cfad2 JAE 0x8cfe22 */
    c->eip = 0x8cfad2u; recomp_jump(c, 0x8cfad8u); return;
}
__attribute__((noinline)) void fn_008cfad8(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0xecu);  /* 008cfad8 LEA EDX,dword ptr [ESP + 0xec] */
    {   /* 008cfadf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfae0 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfae5u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cfae0u; recomp_jump(c, 0x8cfae5u); return;
}
__attribute__((noinline)) void fn_008cfae5(X86 *RECOMP_CTX c) {
    {   /* 008cfae5 ADD ESP,0x4 */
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
    {   /* 008cfae8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cfae9 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x8au));  /* 008cfaed MOV byte ptr [ESP + 0x394],0x8a */
    {   /* 008cfaf5 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfafau);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cfaf5u; recomp_jump(c, 0x8cfafau); return;
}
__attribute__((noinline)) void fn_008cfafa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xecu));  /* 008cfafa MOV EAX,dword ptr [ESP + 0xec] */
    {   /* 008cfb01 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cfb03 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cfb0bu; recomp_jump(c, 0x8cfb23u); return; }  /* 008cfb0b JE 0x8cfb23 */
    c->eip = 0x8cfb0bu; recomp_jump(c, 0x8cfb0du); return;
}
__attribute__((noinline)) void fn_008cfb0d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cfb0d MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cfb10 MOV ECX,EAX */
    {   /* 008cfb12 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cfb15 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cfb16 MOV EDX,EDI */
    {   /* 008cfb18 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cfb1a MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cfb1cu; recomp_jump(c, 0x8cfb23u); return; }  /* 008cfb1c JNE 0x8cfb23 */
    c->eip = 0x8cfb1cu; recomp_jump(c, 0x8cfb1eu); return;
}
__attribute__((noinline)) void fn_008cfb1e(X86 *RECOMP_CTX c) {
    {   /* 008cfb1e CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfb23u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cfb1eu; recomp_jump(c, 0x8cfb23u); return;
}
__attribute__((noinline)) void fn_008cfb23(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cfb23 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cfb27 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb29 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb2b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb2c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb2d CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfb32u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cfb2du; recomp_jump(c, 0x8cfb32u); return;
}
__attribute__((noinline)) void fn_008cfb32(X86 *RECOMP_CTX c) {
    {   /* 008cfb32 ADD ESP,0x10 */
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
    {   /* 008cfb35 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb36 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfb37 MOV ECX,ESI */
    {   /* 008cfb39 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfb3eu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cfb39u; recomp_jump(c, 0x8cfb3eu); return;
}
__attribute__((noinline)) void fn_008cfb3e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xf4u);  /* 008cfb3e LEA EAX,dword ptr [ESP + 0xf4] */
    {   /* 008cfb45 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb46 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfb4bu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cfb46u; recomp_jump(c, 0x8cfb4bu); return;
}
__attribute__((noinline)) void fn_008cfb4b(X86 *RECOMP_CTX c) {
    {   /* 008cfb4b ADD ESP,0x4 */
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
    {   /* 008cfb4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cfb4f LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x8bu));  /* 008cfb53 MOV byte ptr [ESP + 0x394],0x8b */
    {   /* 008cfb5b CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfb60u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cfb5bu; recomp_jump(c, 0x8cfb60u); return;
}
__attribute__((noinline)) void fn_008cfb60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xf4u));  /* 008cfb60 MOV EAX,dword ptr [ESP + 0xf4] */
    {   /* 008cfb67 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cfb69 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cfb71u; recomp_jump(c, 0x8cfb89u); return; }  /* 008cfb71 JE 0x8cfb89 */
    c->eip = 0x8cfb71u; recomp_jump(c, 0x8cfb73u); return;
}
__attribute__((noinline)) void fn_008cfb73(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cfb73 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cfb76 MOV ECX,EAX */
    {   /* 008cfb78 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cfb7b DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cfb7c MOV EDX,EDI */
    {   /* 008cfb7e CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cfb80 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cfb82u; recomp_jump(c, 0x8cfb89u); return; }  /* 008cfb82 JNE 0x8cfb89 */
    c->eip = 0x8cfb82u; recomp_jump(c, 0x8cfb84u); return;
}
__attribute__((noinline)) void fn_008cfb84(X86 *RECOMP_CTX c) {
    {   /* 008cfb84 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfb89u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cfb84u; recomp_jump(c, 0x8cfb89u); return;
}
__attribute__((noinline)) void fn_008cfb89(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cfb89 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cfb8d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb8f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb91 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb93 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb94 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfb99u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cfb94u; recomp_jump(c, 0x8cfb99u); return;
}
__attribute__((noinline)) void fn_008cfb99(X86 *RECOMP_CTX c) {
    {   /* 008cfb99 ADD ESP,0x10 */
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
    {   /* 008cfb9c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfb9d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfb9f MOV ECX,ESI */
    {   /* 008cfba1 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfba6u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cfba1u; recomp_jump(c, 0x8cfba6u); return;
}
__attribute__((noinline)) void fn_008cfba6(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xfcu);  /* 008cfba6 LEA ECX,dword ptr [ESP + 0xfc] */
    {   /* 008cfbad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfbae CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfbb3u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cfbaeu; recomp_jump(c, 0x8cfbb3u); return;
}
__attribute__((noinline)) void fn_008cfbb3(X86 *RECOMP_CTX c) {
    {   /* 008cfbb3 ADD ESP,0x4 */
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
    {   /* 008cfbb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cfbb7 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x8cu));  /* 008cfbbb MOV byte ptr [ESP + 0x394],0x8c */
    {   /* 008cfbc3 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfbc8u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cfbc3u; recomp_jump(c, 0x8cfbc8u); return;
}
__attribute__((noinline)) void fn_008cfbc8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xfcu));  /* 008cfbc8 MOV EAX,dword ptr [ESP + 0xfc] */
    {   /* 008cfbcf CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cfbd1 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cfbd9u; recomp_jump(c, 0x8cfbf1u); return; }  /* 008cfbd9 JE 0x8cfbf1 */
    c->eip = 0x8cfbd9u; recomp_jump(c, 0x8cfbdbu); return;
}
__attribute__((noinline)) void fn_008cfbdb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cfbdb MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cfbde MOV ECX,EAX */
    {   /* 008cfbe0 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cfbe3 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cfbe4 MOV EDX,EDI */
    {   /* 008cfbe6 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cfbe8 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cfbeau; recomp_jump(c, 0x8cfbf1u); return; }  /* 008cfbea JNE 0x8cfbf1 */
    c->eip = 0x8cfbeau; recomp_jump(c, 0x8cfbecu); return;
}
__attribute__((noinline)) void fn_008cfbec(X86 *RECOMP_CTX c) {
    {   /* 008cfbec CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfbf1u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cfbecu; recomp_jump(c, 0x8cfbf1u); return;
}
__attribute__((noinline)) void fn_008cfbf1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cfbf1 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cfbf5 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfbf7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfbf9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfbfb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfbfc CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfc01u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cfbfcu; recomp_jump(c, 0x8cfc01u); return;
}
__attribute__((noinline)) void fn_008cfc01(X86 *RECOMP_CTX c) {
    {   /* 008cfc01 ADD ESP,0x10 */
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
    {   /* 008cfc04 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfc05 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfc07 MOV ECX,ESI */
    {   /* 008cfc09 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfc0eu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cfc09u; recomp_jump(c, 0x8cfc0eu); return;
}
__attribute__((noinline)) void fn_008cfc0e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x104u);  /* 008cfc0e LEA EDX,dword ptr [ESP + 0x104] */
    {   /* 008cfc15 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfc16 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfc1bu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cfc16u; recomp_jump(c, 0x8cfc1bu); return;
}
__attribute__((noinline)) void fn_008cfc1b(X86 *RECOMP_CTX c) {
    {   /* 008cfc1b ADD ESP,0x4 */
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
    {   /* 008cfc1e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cfc1f LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x8du));  /* 008cfc23 MOV byte ptr [ESP + 0x394],0x8d */
    {   /* 008cfc2b CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfc30u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cfc2bu; recomp_jump(c, 0x8cfc30u); return;
}
__attribute__((noinline)) void fn_008cfc30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x104u));  /* 008cfc30 MOV EAX,dword ptr [ESP + 0x104] */
    {   /* 008cfc37 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cfc39 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cfc41u; recomp_jump(c, 0x8cfc59u); return; }  /* 008cfc41 JE 0x8cfc59 */
    c->eip = 0x8cfc41u; recomp_jump(c, 0x8cfc43u); return;
}
__attribute__((noinline)) void fn_008cfc43(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cfc43 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cfc46 MOV ECX,EAX */
    {   /* 008cfc48 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cfc4b DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cfc4c MOV EDX,EDI */
    {   /* 008cfc4e CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cfc50 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cfc52u; recomp_jump(c, 0x8cfc59u); return; }  /* 008cfc52 JNE 0x8cfc59 */
    c->eip = 0x8cfc52u; recomp_jump(c, 0x8cfc54u); return;
}
__attribute__((noinline)) void fn_008cfc54(X86 *RECOMP_CTX c) {
    {   /* 008cfc54 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfc59u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cfc54u; recomp_jump(c, 0x8cfc59u); return;
}
__attribute__((noinline)) void fn_008cfc59(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cfc59 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cfc5d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfc5f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfc61 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfc63 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfc64 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfc69u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cfc64u; recomp_jump(c, 0x8cfc69u); return;
}
__attribute__((noinline)) void fn_008cfc69(X86 *RECOMP_CTX c) {
    {   /* 008cfc69 ADD ESP,0x10 */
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
    {   /* 008cfc6c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfc6d PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfc6f MOV ECX,ESI */
    {   /* 008cfc71 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfc76u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cfc71u; recomp_jump(c, 0x8cfc76u); return;
}
__attribute__((noinline)) void fn_008cfc76(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10cu);  /* 008cfc76 LEA EAX,dword ptr [ESP + 0x10c] */
    {   /* 008cfc7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfc7e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfc83u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cfc7eu; recomp_jump(c, 0x8cfc83u); return;
}
__attribute__((noinline)) void fn_008cfc83(X86 *RECOMP_CTX c) {
    {   /* 008cfc83 ADD ESP,0x4 */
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
    {   /* 008cfc86 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cfc87 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x8eu));  /* 008cfc8b MOV byte ptr [ESP + 0x394],0x8e */
    {   /* 008cfc93 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfc98u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cfc93u; recomp_jump(c, 0x8cfc98u); return;
}
__attribute__((noinline)) void fn_008cfc98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10cu));  /* 008cfc98 MOV EAX,dword ptr [ESP + 0x10c] */
    {   /* 008cfc9f CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cfca1 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cfca9u; recomp_jump(c, 0x8cfcc1u); return; }  /* 008cfca9 JE 0x8cfcc1 */
    c->eip = 0x8cfca9u; recomp_jump(c, 0x8cfcabu); return;
}
__attribute__((noinline)) void fn_008cfcab(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cfcab MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cfcae MOV ECX,EAX */
    {   /* 008cfcb0 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cfcb3 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cfcb4 MOV EDX,EDI */
    {   /* 008cfcb6 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cfcb8 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cfcbau; recomp_jump(c, 0x8cfcc1u); return; }  /* 008cfcba JNE 0x8cfcc1 */
    c->eip = 0x8cfcbau; recomp_jump(c, 0x8cfcbcu); return;
}
__attribute__((noinline)) void fn_008cfcbc(X86 *RECOMP_CTX c) {
    {   /* 008cfcbc CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfcc1u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cfcbcu; recomp_jump(c, 0x8cfcc1u); return;
}
__attribute__((noinline)) void fn_008cfcc1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cfcc1 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cfcc5 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfcc7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfcc9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfccb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfccc CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfcd1u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cfcccu; recomp_jump(c, 0x8cfcd1u); return;
}
__attribute__((noinline)) void fn_008cfcd1(X86 *RECOMP_CTX c) {
    {   /* 008cfcd1 ADD ESP,0x10 */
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
    {   /* 008cfcd4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfcd5 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfcd7 MOV ECX,ESI */
    {   /* 008cfcd9 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfcdeu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cfcd9u; recomp_jump(c, 0x8cfcdeu); return;
}
__attribute__((noinline)) void fn_008cfcde(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x114u);  /* 008cfcde LEA ECX,dword ptr [ESP + 0x114] */
    {   /* 008cfce5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfce6 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfcebu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cfce6u; recomp_jump(c, 0x8cfcebu); return;
}
__attribute__((noinline)) void fn_008cfceb(X86 *RECOMP_CTX c) {
    {   /* 008cfceb ADD ESP,0x4 */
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
    {   /* 008cfcee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cfcef LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x8fu));  /* 008cfcf3 MOV byte ptr [ESP + 0x394],0x8f */
    {   /* 008cfcfb CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfd00u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cfcfbu; recomp_jump(c, 0x8cfd00u); return;
}
__attribute__((noinline)) void fn_008cfd00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x114u));  /* 008cfd00 MOV EAX,dword ptr [ESP + 0x114] */
    {   /* 008cfd07 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cfd09 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cfd11u; recomp_jump(c, 0x8cfd29u); return; }  /* 008cfd11 JE 0x8cfd29 */
    c->eip = 0x8cfd11u; recomp_jump(c, 0x8cfd13u); return;
}
__attribute__((noinline)) void fn_008cfd13(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cfd13 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cfd16 MOV ECX,EAX */
    {   /* 008cfd18 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cfd1b DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cfd1c MOV EDX,EDI */
    {   /* 008cfd1e CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cfd20 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cfd22u; recomp_jump(c, 0x8cfd29u); return; }  /* 008cfd22 JNE 0x8cfd29 */
    c->eip = 0x8cfd22u; recomp_jump(c, 0x8cfd24u); return;
}
__attribute__((noinline)) void fn_008cfd24(X86 *RECOMP_CTX c) {
    {   /* 008cfd24 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfd29u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cfd24u; recomp_jump(c, 0x8cfd29u); return;
}
__attribute__((noinline)) void fn_008cfd29(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cfd29 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cfd2d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfd2e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfd30 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfd32 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfd33 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfd38u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cfd33u; recomp_jump(c, 0x8cfd38u); return;
}
__attribute__((noinline)) void fn_008cfd38(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f420u);  /* 008cfd38 MOV EDX,dword ptr [0xb4f420] */
    {   /* 008cfd3e ADD ESP,0x10 */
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
    {   /* 008cfd41 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008cfd42 MOV ECX,EDI */
    {   /* 008cfd44 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfd49u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x8cfd44u; recomp_jump(c, 0x8cfd49u); return;
}
__attribute__((noinline)) void fn_008cfd49(X86 *RECOMP_CTX c) {
    {   /* 008cfd49 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfd4a PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfd4c MOV ECX,ESI */
    {   /* 008cfd4e CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfd53u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cfd4eu; recomp_jump(c, 0x8cfd53u); return;
}
__attribute__((noinline)) void fn_008cfd53(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x11cu);  /* 008cfd53 LEA EAX,dword ptr [ESP + 0x11c] */
    {   /* 008cfd5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfd5b CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfd60u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cfd5bu; recomp_jump(c, 0x8cfd60u); return;
}
__attribute__((noinline)) void fn_008cfd60(X86 *RECOMP_CTX c) {
    {   /* 008cfd60 ADD ESP,0x4 */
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
    {   /* 008cfd63 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cfd64 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x90u));  /* 008cfd68 MOV byte ptr [ESP + 0x394],0x90 */
    {   /* 008cfd70 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfd75u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cfd70u; recomp_jump(c, 0x8cfd75u); return;
}
__attribute__((noinline)) void fn_008cfd75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x11cu));  /* 008cfd75 MOV EAX,dword ptr [ESP + 0x11c] */
    {   /* 008cfd7c CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cfd7e MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cfd86u; recomp_jump(c, 0x8cfd9eu); return; }  /* 008cfd86 JE 0x8cfd9e */
    c->eip = 0x8cfd86u; recomp_jump(c, 0x8cfd88u); return;
}
__attribute__((noinline)) void fn_008cfd88(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cfd88 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cfd8b MOV ECX,EAX */
    {   /* 008cfd8d ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cfd90 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cfd91 MOV EDX,EDI */
    {   /* 008cfd93 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cfd95 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cfd97u; recomp_jump(c, 0x8cfd9eu); return; }  /* 008cfd97 JNE 0x8cfd9e */
    c->eip = 0x8cfd97u; recomp_jump(c, 0x8cfd99u); return;
}
__attribute__((noinline)) void fn_008cfd99(X86 *RECOMP_CTX c) {
    {   /* 008cfd99 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfd9eu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cfd99u; recomp_jump(c, 0x8cfd9eu); return;
}
__attribute__((noinline)) void fn_008cfd9e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cfd9e MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cfda2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfda4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfda6 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfda8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfda9 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfdaeu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cfda9u; recomp_jump(c, 0x8cfdaeu); return;
}
__attribute__((noinline)) void fn_008cfdae(X86 *RECOMP_CTX c) {
    {   /* 008cfdae ADD ESP,0x10 */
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
    {   /* 008cfdb1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfdb2 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfdb4 MOV ECX,ESI */
    {   /* 008cfdb6 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfdbbu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cfdb6u; recomp_jump(c, 0x8cfdbbu); return;
}
__attribute__((noinline)) void fn_008cfdbb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x124u);  /* 008cfdbb LEA ECX,dword ptr [ESP + 0x124] */
    {   /* 008cfdc2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfdc3 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfdc8u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cfdc3u; recomp_jump(c, 0x8cfdc8u); return;
}
__attribute__((noinline)) void fn_008cfdc8(X86 *RECOMP_CTX c) {
    {   /* 008cfdc8 ADD ESP,0x4 */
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
    {   /* 008cfdcb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cfdcc LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x91u));  /* 008cfdd0 MOV byte ptr [ESP + 0x394],0x91 */
    {   /* 008cfdd8 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfdddu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cfdd8u; recomp_jump(c, 0x8cfdddu); return;
}
__attribute__((noinline)) void fn_008cfddd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x124u));  /* 008cfddd MOV EAX,dword ptr [ESP + 0x124] */
    {   /* 008cfde4 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cfde6 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cfdeeu; recomp_jump(c, 0x8cfe06u); return; }  /* 008cfdee JE 0x8cfe06 */
    c->eip = 0x8cfdeeu; recomp_jump(c, 0x8cfdf0u); return;
}
__attribute__((noinline)) void fn_008cfdf0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cfdf0 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cfdf3 MOV ECX,EAX */
    {   /* 008cfdf5 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cfdf8 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cfdf9 MOV EDX,EDI */
    {   /* 008cfdfb CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cfdfd MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cfdffu; recomp_jump(c, 0x8cfe06u); return; }  /* 008cfdff JNE 0x8cfe06 */
    c->eip = 0x8cfdffu; recomp_jump(c, 0x8cfe01u); return;
}
__attribute__((noinline)) void fn_008cfe01(X86 *RECOMP_CTX c) {
    {   /* 008cfe01 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe06u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cfe01u; recomp_jump(c, 0x8cfe06u); return;
}
__attribute__((noinline)) void fn_008cfe06(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cfe06 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cfe0a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe0b PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe0d PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe0f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe10 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe15u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cfe10u; recomp_jump(c, 0x8cfe15u); return;
}
__attribute__((noinline)) void fn_008cfe15(X86 *RECOMP_CTX c) {
    {   /* 008cfe15 ADD ESP,0x10 */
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
    {   /* 008cfe18 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe19 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfe1b MOV ECX,ESI */
    {   /* 008cfe1d CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe22u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cfe1du; recomp_jump(c, 0x8cfe22u); return;
}
__attribute__((noinline)) void fn_008cfe22(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb51620u);  /* 008cfe22 MOV EDX,dword ptr [0xb51620] */
    {   /* 008cfe28 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfe29 MOV ECX,ESI */
    {   /* 008cfe2b CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe30u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x8cfe2bu; recomp_jump(c, 0x8cfe30u); return;
}
__attribute__((noinline)) void fn_008cfe30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb518a0u);  /* 008cfe30 MOV EAX,dword ptr [0xb518a0] */
    {   /* 008cfe35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cfe36 MOV ECX,ESI */
    {   /* 008cfe38 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe3du);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x8cfe38u; recomp_jump(c, 0x8cfe3du); return;
}
__attribute__((noinline)) void fn_008cfe3d(X86 *RECOMP_CTX c) {
    {   /* 008cfe3d CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfe40u; recomp_jump(c, 0x8cfe4au); return; }  /* 008cfe40 JNE 0x8cfe4a */
    c->eip = 0x8cfe40u; recomp_jump(c, 0x8cfe42u); return;
}
__attribute__((noinline)) void fn_008cfe42(X86 *RECOMP_CTX c) {
    {   /* 008cfe42 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe47u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfe42u; recomp_jump(c, 0x8cfe47u); return;
}
__attribute__((noinline)) void fn_008cfe47(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfe47 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfe47u; recomp_jump(c, 0x8cfe4au); return;
}
__attribute__((noinline)) void fn_008cfe4a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfe4a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfe4d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe4e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe4f PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe51 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe56u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfe51u; recomp_jump(c, 0x8cfe56u); return;
}
__attribute__((noinline)) void fn_008cfe56(X86 *RECOMP_CTX c) {
    {   /* 008cfe56 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfe59u; recomp_jump(c, 0x8cfe63u); return; }  /* 008cfe59 JNE 0x8cfe63 */
    c->eip = 0x8cfe59u; recomp_jump(c, 0x8cfe5bu); return;
}
__attribute__((noinline)) void fn_008cfe5b(X86 *RECOMP_CTX c) {
    {   /* 008cfe5b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe60u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfe5bu; recomp_jump(c, 0x8cfe60u); return;
}
__attribute__((noinline)) void fn_008cfe60(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfe60 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfe60u; recomp_jump(c, 0x8cfe63u); return;
}
__attribute__((noinline)) void fn_008cfe63(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfe63 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfe66 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe67 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe68 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe6a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe6fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfe6au; recomp_jump(c, 0x8cfe6fu); return;
}
__attribute__((noinline)) void fn_008cfe6f(X86 *RECOMP_CTX c) {
    {   /* 008cfe6f CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfe72u; recomp_jump(c, 0x8cfe7cu); return; }  /* 008cfe72 JNE 0x8cfe7c */
    c->eip = 0x8cfe72u; recomp_jump(c, 0x8cfe74u); return;
}
__attribute__((noinline)) void fn_008cfe74(X86 *RECOMP_CTX c) {
    {   /* 008cfe74 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe79u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfe74u; recomp_jump(c, 0x8cfe79u); return;
}
__attribute__((noinline)) void fn_008cfe79(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfe79 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfe79u; recomp_jump(c, 0x8cfe7cu); return;
}
__attribute__((noinline)) void fn_008cfe7c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfe7c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfe7f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe82 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe84 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe89u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfe84u; recomp_jump(c, 0x8cfe89u); return;
}
__attribute__((noinline)) void fn_008cfe89(X86 *RECOMP_CTX c) {
    {   /* 008cfe89 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfe8cu; recomp_jump(c, 0x8cfe96u); return; }  /* 008cfe8c JNE 0x8cfe96 */
    c->eip = 0x8cfe8cu; recomp_jump(c, 0x8cfe8eu); return;
}
__attribute__((noinline)) void fn_008cfe8e(X86 *RECOMP_CTX c) {
    {   /* 008cfe8e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfe93u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfe8eu; recomp_jump(c, 0x8cfe93u); return;
}
__attribute__((noinline)) void fn_008cfe93(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfe93 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfe93u; recomp_jump(c, 0x8cfe96u); return;
}
__attribute__((noinline)) void fn_008cfe96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfe96 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfe99 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe9a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe9c PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfe9e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfea3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfe9eu; recomp_jump(c, 0x8cfea3u); return;
}
__attribute__((noinline)) void fn_008cfea3(X86 *RECOMP_CTX c) {
    {   /* 008cfea3 CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfea6u; recomp_jump(c, 0x8cfeb0u); return; }  /* 008cfea6 JNE 0x8cfeb0 */
    c->eip = 0x8cfea6u; recomp_jump(c, 0x8cfea8u); return;
}
__attribute__((noinline)) void fn_008cfea8(X86 *RECOMP_CTX c) {
    {   /* 008cfea8 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfeadu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfea8u; recomp_jump(c, 0x8cfeadu); return;
}
__attribute__((noinline)) void fn_008cfead(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfead MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfeadu; recomp_jump(c, 0x8cfeb0u); return;
}
__attribute__((noinline)) void fn_008cfeb0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfeb0 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfeb3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfeb4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfeb6 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfeb8 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfebdu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfeb8u; recomp_jump(c, 0x8cfebdu); return;
}
__attribute__((noinline)) void fn_008cfebd(X86 *RECOMP_CTX c) {
    {   /* 008cfebd CMP dword ptr [ESI + 0x30],EBX */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    if (!c->eflags_zf) { c->eip = 0x8cfec0u; recomp_jump(c, 0x8cfecau); return; }  /* 008cfec0 JNE 0x8cfeca */
    c->eip = 0x8cfec0u; recomp_jump(c, 0x8cfec2u); return;
}
__attribute__((noinline)) void fn_008cfec2(X86 *RECOMP_CTX c) {
    {   /* 008cfec2 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfec7u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x8cfec2u; recomp_jump(c, 0x8cfec7u); return;
}
__attribute__((noinline)) void fn_008cfec7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 008cfec7 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x8cfec7u; recomp_jump(c, 0x8cfecau); return;
}
__attribute__((noinline)) void fn_008cfeca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 008cfeca MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 008cfecd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfece PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfecf PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cfed1 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfed6u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x8cfed1u; recomp_jump(c, 0x8cfed6u); return;
}
__attribute__((noinline)) void fn_008cfed6(X86 *RECOMP_CTX c) {
    {   /* 008cfed6 PUSH 0xb51cd8 */
        uint32_t v_ = 0xb51cd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 008cfedb LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50274u, (uint32_t)(c->r[5]));  /* 008cfedf MOV dword ptr [0xb50274],EBP */
    wr32(0xb508fcu, (uint32_t)(0x19cu));  /* 008cfee5 MOV dword ptr [0xb508fc],0x19c */
    wr32(0xb4fbecu, (uint32_t)(0x18000u));  /* 008cfeef MOV dword ptr [0xb4fbec],0x18000 */
    wr32(0xb50f84u, (uint32_t)(0xcu));  /* 008cfef9 MOV dword ptr [0xb50f84],0xc */
    {   /* 008cff03 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cff08u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x8cff03u; recomp_jump(c, 0x8cff08u); return;
}
__attribute__((noinline)) void fn_008cff08(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 008cff08 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 008cff0c CMP dword ptr [ESI + 0x18],0x8 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x8cff10u; recomp_jump(c, 0x8d0260u); return; }  /* 008cff10 JAE 0x8d0260 */
    c->eip = 0x8cff10u; recomp_jump(c, 0x8cff16u); return;
}
__attribute__((noinline)) void fn_008cff16(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x12cu);  /* 008cff16 LEA ECX,dword ptr [ESP + 0x12c] */
    {   /* 008cff1d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cff1e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cff23u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cff1eu; recomp_jump(c, 0x8cff23u); return;
}
__attribute__((noinline)) void fn_008cff23(X86 *RECOMP_CTX c) {
    {   /* 008cff23 ADD ESP,0x4 */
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
    {   /* 008cff26 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cff27 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x92u));  /* 008cff2b MOV byte ptr [ESP + 0x394],0x92 */
    {   /* 008cff33 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cff38u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cff33u; recomp_jump(c, 0x8cff38u); return;
}
__attribute__((noinline)) void fn_008cff38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x12cu));  /* 008cff38 MOV EAX,dword ptr [ESP + 0x12c] */
    {   /* 008cff3f CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cff41 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cff49u; recomp_jump(c, 0x8cff61u); return; }  /* 008cff49 JE 0x8cff61 */
    c->eip = 0x8cff49u; recomp_jump(c, 0x8cff4bu); return;
}
__attribute__((noinline)) void fn_008cff4b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cff4b MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cff4e MOV ECX,EAX */
    {   /* 008cff50 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cff53 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cff54 MOV EDX,EDI */
    {   /* 008cff56 CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cff58 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cff5au; recomp_jump(c, 0x8cff61u); return; }  /* 008cff5a JNE 0x8cff61 */
    c->eip = 0x8cff5au; recomp_jump(c, 0x8cff5cu); return;
}
__attribute__((noinline)) void fn_008cff5c(X86 *RECOMP_CTX c) {
    {   /* 008cff5c CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cff61u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cff5cu; recomp_jump(c, 0x8cff61u); return;
}
__attribute__((noinline)) void fn_008cff61(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cff61 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cff65 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cff67 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cff69 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cff6a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cff6b CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cff70u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cff6bu; recomp_jump(c, 0x8cff70u); return;
}
__attribute__((noinline)) void fn_008cff70(X86 *RECOMP_CTX c) {
    {   /* 008cff70 ADD ESP,0x10 */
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
    {   /* 008cff73 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cff74 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cff75 MOV ECX,ESI */
    {   /* 008cff77 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cff7cu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cff77u; recomp_jump(c, 0x8cff7cu); return;
}
__attribute__((noinline)) void fn_008cff7c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x134u);  /* 008cff7c LEA EDX,dword ptr [ESP + 0x134] */
    {   /* 008cff83 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cff84 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cff89u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cff84u; recomp_jump(c, 0x8cff89u); return;
}
__attribute__((noinline)) void fn_008cff89(X86 *RECOMP_CTX c) {
    {   /* 008cff89 ADD ESP,0x4 */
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
    {   /* 008cff8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cff8d LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x93u));  /* 008cff91 MOV byte ptr [ESP + 0x394],0x93 */
    {   /* 008cff99 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cff9eu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8cff99u; recomp_jump(c, 0x8cff9eu); return;
}
__attribute__((noinline)) void fn_008cff9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x134u));  /* 008cff9e MOV EAX,dword ptr [ESP + 0x134] */
    {   /* 008cffa5 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x390u), (uint8_t)(0x1u));  /* 008cffa7 MOV byte ptr [ESP + 0x390],0x1 */
    if (c->eflags_zf) { c->eip = 0x8cffafu; recomp_jump(c, 0x8cffc7u); return; }  /* 008cffaf JE 0x8cffc7 */
    c->eip = 0x8cffafu; recomp_jump(c, 0x8cffb1u); return;
}
__attribute__((noinline)) void fn_008cffb1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 008cffb1 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 008cffb4 MOV ECX,EAX */
    {   /* 008cffb6 ADD EAX,0x5c */
        uint32_t a_ = c->r[0], b_ = 0x5cu;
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
    {   /* 008cffb9 DEC EDI */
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
    c->r[2] = c->r[7];  /* 008cffba MOV EDX,EDI */
    {   /* 008cffbc CMP EDX,EBX */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 008cffbe MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x8cffc0u; recomp_jump(c, 0x8cffc7u); return; }  /* 008cffc0 JNE 0x8cffc7 */
    c->eip = 0x8cffc0u; recomp_jump(c, 0x8cffc2u); return;
}
__attribute__((noinline)) void fn_008cffc2(X86 *RECOMP_CTX c) {
    {   /* 008cffc2 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cffc7u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x8cffc2u; recomp_jump(c, 0x8cffc7u); return;
}
__attribute__((noinline)) void fn_008cffc7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 008cffc7 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 008cffcb PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cffcd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cffcf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cffd1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cffd2 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cffd7u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x8cffd2u; recomp_jump(c, 0x8cffd7u); return;
}
__attribute__((noinline)) void fn_008cffd7(X86 *RECOMP_CTX c) {
    {   /* 008cffd7 ADD ESP,0x10 */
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
    {   /* 008cffda PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cffdb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008cffdd MOV ECX,ESI */
    {   /* 008cffdf CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cffe4u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x8cffdfu; recomp_jump(c, 0x8cffe4u); return;
}
__attribute__((noinline)) void fn_008cffe4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x13cu);  /* 008cffe4 LEA EAX,dword ptr [ESP + 0x13c] */
    {   /* 008cffeb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008cffec CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x8cfff1u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x8cffecu; recomp_jump(c, 0x8cfff1u); return;
}
__attribute__((noinline)) void fn_008cfff1(X86 *RECOMP_CTX c) {
    {   /* 008cfff1 ADD ESP,0x4 */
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
    {   /* 008cfff4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 008cfff5 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x394u), (uint8_t)(0x94u));  /* 008cfff9 MOV byte ptr [ESP + 0x394],0x94 */
    {   /* 008d0001 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x8d0006u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x8d0001u; recomp_jump(c, 0x8d0006u); return;
}
bool unit_008cdeed(X86* c, uint32_t va) {
    switch (va) {
    case 0x8cdeed: fn_008cdeed(c); return true;
    case 0x8cdef2: fn_008cdef2(c); return true;
    case 0x8cdf02: fn_008cdf02(c); return true;
    case 0x8cdf0f: fn_008cdf0f(c); return true;
    case 0x8cdf1c: fn_008cdf1c(c); return true;
    case 0x8cdf31: fn_008cdf31(c); return true;
    case 0x8cdf44: fn_008cdf44(c); return true;
    case 0x8cdf55: fn_008cdf55(c); return true;
    case 0x8cdf5a: fn_008cdf5a(c); return true;
    case 0x8cdf6a: fn_008cdf6a(c); return true;
    case 0x8cdf77: fn_008cdf77(c); return true;
    case 0x8cdf84: fn_008cdf84(c); return true;
    case 0x8cdf99: fn_008cdf99(c); return true;
    case 0x8cdfac: fn_008cdfac(c); return true;
    case 0x8cdfbd: fn_008cdfbd(c); return true;
    case 0x8cdfc2: fn_008cdfc2(c); return true;
    case 0x8cdfd1: fn_008cdfd1(c); return true;
    case 0x8cdfe1: fn_008cdfe1(c); return true;
    case 0x8cdfeb: fn_008cdfeb(c); return true;
    case 0x8cdff8: fn_008cdff8(c); return true;
    case 0x8ce00d: fn_008ce00d(c); return true;
    case 0x8ce020: fn_008ce020(c); return true;
    case 0x8ce031: fn_008ce031(c); return true;
    case 0x8ce036: fn_008ce036(c); return true;
    case 0x8ce046: fn_008ce046(c); return true;
    case 0x8ce053: fn_008ce053(c); return true;
    case 0x8ce060: fn_008ce060(c); return true;
    case 0x8ce075: fn_008ce075(c); return true;
    case 0x8ce088: fn_008ce088(c); return true;
    case 0x8ce099: fn_008ce099(c); return true;
    case 0x8ce09e: fn_008ce09e(c); return true;
    case 0x8ce0ad: fn_008ce0ad(c); return true;
    case 0x8ce0ba: fn_008ce0ba(c); return true;
    case 0x8ce0c7: fn_008ce0c7(c); return true;
    case 0x8ce0d5: fn_008ce0d5(c); return true;
    case 0x8ce0da: fn_008ce0da(c); return true;
    case 0x8ce0df: fn_008ce0df(c); return true;
    case 0x8ce0e2: fn_008ce0e2(c); return true;
    case 0x8ce0ee: fn_008ce0ee(c); return true;
    case 0x8ce0f3: fn_008ce0f3(c); return true;
    case 0x8ce0f8: fn_008ce0f8(c); return true;
    case 0x8ce0fb: fn_008ce0fb(c); return true;
    case 0x8ce107: fn_008ce107(c); return true;
    case 0x8ce10c: fn_008ce10c(c); return true;
    case 0x8ce111: fn_008ce111(c); return true;
    case 0x8ce114: fn_008ce114(c); return true;
    case 0x8ce121: fn_008ce121(c); return true;
    case 0x8ce126: fn_008ce126(c); return true;
    case 0x8ce12b: fn_008ce12b(c); return true;
    case 0x8ce12e: fn_008ce12e(c); return true;
    case 0x8ce13b: fn_008ce13b(c); return true;
    case 0x8ce140: fn_008ce140(c); return true;
    case 0x8ce145: fn_008ce145(c); return true;
    case 0x8ce148: fn_008ce148(c); return true;
    case 0x8ce155: fn_008ce155(c); return true;
    case 0x8ce15a: fn_008ce15a(c); return true;
    case 0x8ce15f: fn_008ce15f(c); return true;
    case 0x8ce162: fn_008ce162(c); return true;
    case 0x8ce16e: fn_008ce16e(c); return true;
    case 0x8ce1a0: fn_008ce1a0(c); return true;
    case 0x8ce1ae: fn_008ce1ae(c); return true;
    case 0x8ce1bb: fn_008ce1bb(c); return true;
    case 0x8ce1d0: fn_008ce1d0(c); return true;
    case 0x8ce1e3: fn_008ce1e3(c); return true;
    case 0x8ce1f4: fn_008ce1f4(c); return true;
    case 0x8ce1f9: fn_008ce1f9(c); return true;
    case 0x8ce208: fn_008ce208(c); return true;
    case 0x8ce214: fn_008ce214(c); return true;
    case 0x8ce221: fn_008ce221(c); return true;
    case 0x8ce236: fn_008ce236(c); return true;
    case 0x8ce249: fn_008ce249(c); return true;
    case 0x8ce25a: fn_008ce25a(c); return true;
    case 0x8ce25f: fn_008ce25f(c); return true;
    case 0x8ce26f: fn_008ce26f(c); return true;
    case 0x8ce27c: fn_008ce27c(c); return true;
    case 0x8ce289: fn_008ce289(c); return true;
    case 0x8ce29e: fn_008ce29e(c); return true;
    case 0x8ce2b1: fn_008ce2b1(c); return true;
    case 0x8ce2c2: fn_008ce2c2(c); return true;
    case 0x8ce2c7: fn_008ce2c7(c); return true;
    case 0x8ce2d7: fn_008ce2d7(c); return true;
    case 0x8ce2e4: fn_008ce2e4(c); return true;
    case 0x8ce2f1: fn_008ce2f1(c); return true;
    case 0x8ce306: fn_008ce306(c); return true;
    case 0x8ce319: fn_008ce319(c); return true;
    case 0x8ce32a: fn_008ce32a(c); return true;
    case 0x8ce32f: fn_008ce32f(c); return true;
    case 0x8ce33f: fn_008ce33f(c); return true;
    case 0x8ce34c: fn_008ce34c(c); return true;
    case 0x8ce359: fn_008ce359(c); return true;
    case 0x8ce36e: fn_008ce36e(c); return true;
    case 0x8ce381: fn_008ce381(c); return true;
    case 0x8ce392: fn_008ce392(c); return true;
    case 0x8ce397: fn_008ce397(c); return true;
    case 0x8ce3a7: fn_008ce3a7(c); return true;
    case 0x8ce3b4: fn_008ce3b4(c); return true;
    case 0x8ce3c1: fn_008ce3c1(c); return true;
    case 0x8ce3d6: fn_008ce3d6(c); return true;
    case 0x8ce3e9: fn_008ce3e9(c); return true;
    case 0x8ce3fa: fn_008ce3fa(c); return true;
    case 0x8ce3ff: fn_008ce3ff(c); return true;
    case 0x8ce40e: fn_008ce40e(c); return true;
    case 0x8ce41f: fn_008ce41f(c); return true;
    case 0x8ce429: fn_008ce429(c); return true;
    case 0x8ce436: fn_008ce436(c); return true;
    case 0x8ce44b: fn_008ce44b(c); return true;
    case 0x8ce45e: fn_008ce45e(c); return true;
    case 0x8ce46f: fn_008ce46f(c); return true;
    case 0x8ce474: fn_008ce474(c); return true;
    case 0x8ce484: fn_008ce484(c); return true;
    case 0x8ce491: fn_008ce491(c); return true;
    case 0x8ce49e: fn_008ce49e(c); return true;
    case 0x8ce4b3: fn_008ce4b3(c); return true;
    case 0x8ce4c6: fn_008ce4c6(c); return true;
    case 0x8ce4d7: fn_008ce4d7(c); return true;
    case 0x8ce4dc: fn_008ce4dc(c); return true;
    case 0x8ce4eb: fn_008ce4eb(c); return true;
    case 0x8ce4f8: fn_008ce4f8(c); return true;
    case 0x8ce506: fn_008ce506(c); return true;
    case 0x8ce513: fn_008ce513(c); return true;
    case 0x8ce518: fn_008ce518(c); return true;
    case 0x8ce51d: fn_008ce51d(c); return true;
    case 0x8ce520: fn_008ce520(c); return true;
    case 0x8ce52c: fn_008ce52c(c); return true;
    case 0x8ce531: fn_008ce531(c); return true;
    case 0x8ce536: fn_008ce536(c); return true;
    case 0x8ce539: fn_008ce539(c); return true;
    case 0x8ce545: fn_008ce545(c); return true;
    case 0x8ce54a: fn_008ce54a(c); return true;
    case 0x8ce54f: fn_008ce54f(c); return true;
    case 0x8ce552: fn_008ce552(c); return true;
    case 0x8ce55f: fn_008ce55f(c); return true;
    case 0x8ce564: fn_008ce564(c); return true;
    case 0x8ce569: fn_008ce569(c); return true;
    case 0x8ce56c: fn_008ce56c(c); return true;
    case 0x8ce579: fn_008ce579(c); return true;
    case 0x8ce57e: fn_008ce57e(c); return true;
    case 0x8ce583: fn_008ce583(c); return true;
    case 0x8ce586: fn_008ce586(c); return true;
    case 0x8ce593: fn_008ce593(c); return true;
    case 0x8ce598: fn_008ce598(c); return true;
    case 0x8ce59d: fn_008ce59d(c); return true;
    case 0x8ce5a0: fn_008ce5a0(c); return true;
    case 0x8ce5ac: fn_008ce5ac(c); return true;
    case 0x8ce5de: fn_008ce5de(c); return true;
    case 0x8ce5ec: fn_008ce5ec(c); return true;
    case 0x8ce5f9: fn_008ce5f9(c); return true;
    case 0x8ce60e: fn_008ce60e(c); return true;
    case 0x8ce621: fn_008ce621(c); return true;
    case 0x8ce632: fn_008ce632(c); return true;
    case 0x8ce637: fn_008ce637(c); return true;
    case 0x8ce646: fn_008ce646(c); return true;
    case 0x8ce652: fn_008ce652(c); return true;
    case 0x8ce65f: fn_008ce65f(c); return true;
    case 0x8ce674: fn_008ce674(c); return true;
    case 0x8ce687: fn_008ce687(c); return true;
    case 0x8ce698: fn_008ce698(c); return true;
    case 0x8ce69d: fn_008ce69d(c); return true;
    case 0x8ce6ad: fn_008ce6ad(c); return true;
    case 0x8ce6ba: fn_008ce6ba(c); return true;
    case 0x8ce6c7: fn_008ce6c7(c); return true;
    case 0x8ce6dc: fn_008ce6dc(c); return true;
    case 0x8ce6ef: fn_008ce6ef(c); return true;
    case 0x8ce700: fn_008ce700(c); return true;
    case 0x8ce705: fn_008ce705(c); return true;
    case 0x8ce715: fn_008ce715(c); return true;
    case 0x8ce722: fn_008ce722(c); return true;
    case 0x8ce72f: fn_008ce72f(c); return true;
    case 0x8ce744: fn_008ce744(c); return true;
    case 0x8ce757: fn_008ce757(c); return true;
    case 0x8ce768: fn_008ce768(c); return true;
    case 0x8ce76d: fn_008ce76d(c); return true;
    case 0x8ce77d: fn_008ce77d(c); return true;
    case 0x8ce78a: fn_008ce78a(c); return true;
    case 0x8ce797: fn_008ce797(c); return true;
    case 0x8ce7ac: fn_008ce7ac(c); return true;
    case 0x8ce7bf: fn_008ce7bf(c); return true;
    case 0x8ce7d0: fn_008ce7d0(c); return true;
    case 0x8ce7d5: fn_008ce7d5(c); return true;
    case 0x8ce7e5: fn_008ce7e5(c); return true;
    case 0x8ce7f2: fn_008ce7f2(c); return true;
    case 0x8ce7ff: fn_008ce7ff(c); return true;
    case 0x8ce814: fn_008ce814(c); return true;
    case 0x8ce827: fn_008ce827(c); return true;
    case 0x8ce838: fn_008ce838(c); return true;
    case 0x8ce83d: fn_008ce83d(c); return true;
    case 0x8ce84c: fn_008ce84c(c); return true;
    case 0x8ce85d: fn_008ce85d(c); return true;
    case 0x8ce867: fn_008ce867(c); return true;
    case 0x8ce874: fn_008ce874(c); return true;
    case 0x8ce889: fn_008ce889(c); return true;
    case 0x8ce89c: fn_008ce89c(c); return true;
    case 0x8ce8ad: fn_008ce8ad(c); return true;
    case 0x8ce8b2: fn_008ce8b2(c); return true;
    case 0x8ce8c2: fn_008ce8c2(c); return true;
    case 0x8ce8cf: fn_008ce8cf(c); return true;
    case 0x8ce8dc: fn_008ce8dc(c); return true;
    case 0x8ce8f1: fn_008ce8f1(c); return true;
    case 0x8ce904: fn_008ce904(c); return true;
    case 0x8ce915: fn_008ce915(c); return true;
    case 0x8ce91a: fn_008ce91a(c); return true;
    case 0x8ce929: fn_008ce929(c); return true;
    case 0x8ce936: fn_008ce936(c); return true;
    case 0x8ce944: fn_008ce944(c); return true;
    case 0x8ce952: fn_008ce952(c); return true;
    case 0x8ce957: fn_008ce957(c); return true;
    case 0x8ce95c: fn_008ce95c(c); return true;
    case 0x8ce95f: fn_008ce95f(c); return true;
    case 0x8ce96b: fn_008ce96b(c); return true;
    case 0x8ce970: fn_008ce970(c); return true;
    case 0x8ce975: fn_008ce975(c); return true;
    case 0x8ce978: fn_008ce978(c); return true;
    case 0x8ce984: fn_008ce984(c); return true;
    case 0x8ce989: fn_008ce989(c); return true;
    case 0x8ce98e: fn_008ce98e(c); return true;
    case 0x8ce991: fn_008ce991(c); return true;
    case 0x8ce99e: fn_008ce99e(c); return true;
    case 0x8ce9a3: fn_008ce9a3(c); return true;
    case 0x8ce9a8: fn_008ce9a8(c); return true;
    case 0x8ce9ab: fn_008ce9ab(c); return true;
    case 0x8ce9b8: fn_008ce9b8(c); return true;
    case 0x8ce9bd: fn_008ce9bd(c); return true;
    case 0x8ce9c2: fn_008ce9c2(c); return true;
    case 0x8ce9c5: fn_008ce9c5(c); return true;
    case 0x8ce9d2: fn_008ce9d2(c); return true;
    case 0x8ce9d7: fn_008ce9d7(c); return true;
    case 0x8ce9dc: fn_008ce9dc(c); return true;
    case 0x8ce9df: fn_008ce9df(c); return true;
    case 0x8ce9eb: fn_008ce9eb(c); return true;
    case 0x8cea22: fn_008cea22(c); return true;
    case 0x8cea30: fn_008cea30(c); return true;
    case 0x8cea3d: fn_008cea3d(c); return true;
    case 0x8cea52: fn_008cea52(c); return true;
    case 0x8cea65: fn_008cea65(c); return true;
    case 0x8cea76: fn_008cea76(c); return true;
    case 0x8cea7b: fn_008cea7b(c); return true;
    case 0x8cea8a: fn_008cea8a(c); return true;
    case 0x8cea96: fn_008cea96(c); return true;
    case 0x8ceaa3: fn_008ceaa3(c); return true;
    case 0x8ceab8: fn_008ceab8(c); return true;
    case 0x8ceacb: fn_008ceacb(c); return true;
    case 0x8ceadc: fn_008ceadc(c); return true;
    case 0x8ceae1: fn_008ceae1(c); return true;
    case 0x8ceaf1: fn_008ceaf1(c); return true;
    case 0x8ceafe: fn_008ceafe(c); return true;
    case 0x8ceb0b: fn_008ceb0b(c); return true;
    case 0x8ceb20: fn_008ceb20(c); return true;
    case 0x8ceb33: fn_008ceb33(c); return true;
    case 0x8ceb44: fn_008ceb44(c); return true;
    case 0x8ceb49: fn_008ceb49(c); return true;
    case 0x8ceb59: fn_008ceb59(c); return true;
    case 0x8ceb66: fn_008ceb66(c); return true;
    case 0x8ceb73: fn_008ceb73(c); return true;
    case 0x8ceb88: fn_008ceb88(c); return true;
    case 0x8ceb9b: fn_008ceb9b(c); return true;
    case 0x8cebac: fn_008cebac(c); return true;
    case 0x8cebb1: fn_008cebb1(c); return true;
    case 0x8cebc1: fn_008cebc1(c); return true;
    case 0x8cebce: fn_008cebce(c); return true;
    case 0x8cebd8: fn_008cebd8(c); return true;
    case 0x8cebed: fn_008cebed(c); return true;
    case 0x8cebfd: fn_008cebfd(c); return true;
    case 0x8cec0e: fn_008cec0e(c); return true;
    case 0x8cec13: fn_008cec13(c); return true;
    case 0x8cec23: fn_008cec23(c); return true;
    case 0x8cec30: fn_008cec30(c); return true;
    case 0x8cec3d: fn_008cec3d(c); return true;
    case 0x8cec52: fn_008cec52(c); return true;
    case 0x8cec65: fn_008cec65(c); return true;
    case 0x8cec76: fn_008cec76(c); return true;
    case 0x8cec7b: fn_008cec7b(c); return true;
    case 0x8cec8a: fn_008cec8a(c); return true;
    case 0x8cec9a: fn_008cec9a(c); return true;
    case 0x8ceca4: fn_008ceca4(c); return true;
    case 0x8cecae: fn_008cecae(c); return true;
    case 0x8cecc3: fn_008cecc3(c); return true;
    case 0x8cecd3: fn_008cecd3(c); return true;
    case 0x8cece4: fn_008cece4(c); return true;
    case 0x8cece9: fn_008cece9(c); return true;
    case 0x8cecf9: fn_008cecf9(c); return true;
    case 0x8ced06: fn_008ced06(c); return true;
    case 0x8ced10: fn_008ced10(c); return true;
    case 0x8ced25: fn_008ced25(c); return true;
    case 0x8ced35: fn_008ced35(c); return true;
    case 0x8ced46: fn_008ced46(c); return true;
    case 0x8ced4b: fn_008ced4b(c); return true;
    case 0x8ced5a: fn_008ced5a(c); return true;
    case 0x8ced67: fn_008ced67(c); return true;
    case 0x8ced74: fn_008ced74(c); return true;
    case 0x8ced82: fn_008ced82(c); return true;
    case 0x8ced87: fn_008ced87(c); return true;
    case 0x8ced8c: fn_008ced8c(c); return true;
    case 0x8ced8f: fn_008ced8f(c); return true;
    case 0x8ced9b: fn_008ced9b(c); return true;
    case 0x8ceda0: fn_008ceda0(c); return true;
    case 0x8ceda5: fn_008ceda5(c); return true;
    case 0x8ceda8: fn_008ceda8(c); return true;
    case 0x8cedb4: fn_008cedb4(c); return true;
    case 0x8cedb9: fn_008cedb9(c); return true;
    case 0x8cedbe: fn_008cedbe(c); return true;
    case 0x8cedc1: fn_008cedc1(c); return true;
    case 0x8cedce: fn_008cedce(c); return true;
    case 0x8cedd3: fn_008cedd3(c); return true;
    case 0x8cedd8: fn_008cedd8(c); return true;
    case 0x8ceddb: fn_008ceddb(c); return true;
    case 0x8cede8: fn_008cede8(c); return true;
    case 0x8ceded: fn_008ceded(c); return true;
    case 0x8cedf2: fn_008cedf2(c); return true;
    case 0x8cedf5: fn_008cedf5(c); return true;
    case 0x8cee02: fn_008cee02(c); return true;
    case 0x8cee07: fn_008cee07(c); return true;
    case 0x8cee0c: fn_008cee0c(c); return true;
    case 0x8cee0f: fn_008cee0f(c); return true;
    case 0x8cee1b: fn_008cee1b(c); return true;
    case 0x8cee4d: fn_008cee4d(c); return true;
    case 0x8cee5b: fn_008cee5b(c); return true;
    case 0x8cee65: fn_008cee65(c); return true;
    case 0x8cee7a: fn_008cee7a(c); return true;
    case 0x8cee8a: fn_008cee8a(c); return true;
    case 0x8cee9b: fn_008cee9b(c); return true;
    case 0x8ceea0: fn_008ceea0(c); return true;
    case 0x8ceeaf: fn_008ceeaf(c); return true;
    case 0x8ceebb: fn_008ceebb(c); return true;
    case 0x8ceec5: fn_008ceec5(c); return true;
    case 0x8ceeda: fn_008ceeda(c); return true;
    case 0x8ceeea: fn_008ceeea(c); return true;
    case 0x8ceefb: fn_008ceefb(c); return true;
    case 0x8cef00: fn_008cef00(c); return true;
    case 0x8cef10: fn_008cef10(c); return true;
    case 0x8cef1d: fn_008cef1d(c); return true;
    case 0x8cef27: fn_008cef27(c); return true;
    case 0x8cef3c: fn_008cef3c(c); return true;
    case 0x8cef4c: fn_008cef4c(c); return true;
    case 0x8cef5d: fn_008cef5d(c); return true;
    case 0x8cef62: fn_008cef62(c); return true;
    case 0x8cef72: fn_008cef72(c); return true;
    case 0x8cef7f: fn_008cef7f(c); return true;
    case 0x8cef89: fn_008cef89(c); return true;
    case 0x8cef9e: fn_008cef9e(c); return true;
    case 0x8cefae: fn_008cefae(c); return true;
    case 0x8cefbf: fn_008cefbf(c); return true;
    case 0x8cefc4: fn_008cefc4(c); return true;
    case 0x8cefd4: fn_008cefd4(c); return true;
    case 0x8cefe1: fn_008cefe1(c); return true;
    case 0x8cefeb: fn_008cefeb(c); return true;
    case 0x8cf000: fn_008cf000(c); return true;
    case 0x8cf010: fn_008cf010(c); return true;
    case 0x8cf021: fn_008cf021(c); return true;
    case 0x8cf026: fn_008cf026(c); return true;
    case 0x8cf036: fn_008cf036(c); return true;
    case 0x8cf043: fn_008cf043(c); return true;
    case 0x8cf04d: fn_008cf04d(c); return true;
    case 0x8cf062: fn_008cf062(c); return true;
    case 0x8cf072: fn_008cf072(c); return true;
    case 0x8cf083: fn_008cf083(c); return true;
    case 0x8cf088: fn_008cf088(c); return true;
    case 0x8cf097: fn_008cf097(c); return true;
    case 0x8cf0a8: fn_008cf0a8(c); return true;
    case 0x8cf0b2: fn_008cf0b2(c); return true;
    case 0x8cf0bc: fn_008cf0bc(c); return true;
    case 0x8cf0d1: fn_008cf0d1(c); return true;
    case 0x8cf0e1: fn_008cf0e1(c); return true;
    case 0x8cf0f2: fn_008cf0f2(c); return true;
    case 0x8cf0f7: fn_008cf0f7(c); return true;
    case 0x8cf107: fn_008cf107(c); return true;
    case 0x8cf114: fn_008cf114(c); return true;
    case 0x8cf11e: fn_008cf11e(c); return true;
    case 0x8cf133: fn_008cf133(c); return true;
    case 0x8cf143: fn_008cf143(c); return true;
    case 0x8cf154: fn_008cf154(c); return true;
    case 0x8cf159: fn_008cf159(c); return true;
    case 0x8cf168: fn_008cf168(c); return true;
    case 0x8cf175: fn_008cf175(c); return true;
    case 0x8cf183: fn_008cf183(c); return true;
    case 0x8cf190: fn_008cf190(c); return true;
    case 0x8cf195: fn_008cf195(c); return true;
    case 0x8cf19a: fn_008cf19a(c); return true;
    case 0x8cf19d: fn_008cf19d(c); return true;
    case 0x8cf1a9: fn_008cf1a9(c); return true;
    case 0x8cf1ae: fn_008cf1ae(c); return true;
    case 0x8cf1b3: fn_008cf1b3(c); return true;
    case 0x8cf1b6: fn_008cf1b6(c); return true;
    case 0x8cf1c2: fn_008cf1c2(c); return true;
    case 0x8cf1c7: fn_008cf1c7(c); return true;
    case 0x8cf1cc: fn_008cf1cc(c); return true;
    case 0x8cf1cf: fn_008cf1cf(c); return true;
    case 0x8cf1dc: fn_008cf1dc(c); return true;
    case 0x8cf1e1: fn_008cf1e1(c); return true;
    case 0x8cf1e6: fn_008cf1e6(c); return true;
    case 0x8cf1e9: fn_008cf1e9(c); return true;
    case 0x8cf1f6: fn_008cf1f6(c); return true;
    case 0x8cf1fb: fn_008cf1fb(c); return true;
    case 0x8cf200: fn_008cf200(c); return true;
    case 0x8cf203: fn_008cf203(c); return true;
    case 0x8cf210: fn_008cf210(c); return true;
    case 0x8cf215: fn_008cf215(c); return true;
    case 0x8cf21a: fn_008cf21a(c); return true;
    case 0x8cf21d: fn_008cf21d(c); return true;
    case 0x8cf229: fn_008cf229(c); return true;
    case 0x8cf25b: fn_008cf25b(c); return true;
    case 0x8cf269: fn_008cf269(c); return true;
    case 0x8cf273: fn_008cf273(c); return true;
    case 0x8cf288: fn_008cf288(c); return true;
    case 0x8cf298: fn_008cf298(c); return true;
    case 0x8cf2a9: fn_008cf2a9(c); return true;
    case 0x8cf2ae: fn_008cf2ae(c); return true;
    case 0x8cf2bd: fn_008cf2bd(c); return true;
    case 0x8cf2c9: fn_008cf2c9(c); return true;
    case 0x8cf2d3: fn_008cf2d3(c); return true;
    case 0x8cf2e8: fn_008cf2e8(c); return true;
    case 0x8cf2f8: fn_008cf2f8(c); return true;
    case 0x8cf309: fn_008cf309(c); return true;
    case 0x8cf30e: fn_008cf30e(c); return true;
    case 0x8cf31e: fn_008cf31e(c); return true;
    case 0x8cf32b: fn_008cf32b(c); return true;
    case 0x8cf335: fn_008cf335(c); return true;
    case 0x8cf34a: fn_008cf34a(c); return true;
    case 0x8cf35a: fn_008cf35a(c); return true;
    case 0x8cf36b: fn_008cf36b(c); return true;
    case 0x8cf370: fn_008cf370(c); return true;
    case 0x8cf380: fn_008cf380(c); return true;
    case 0x8cf38d: fn_008cf38d(c); return true;
    case 0x8cf39a: fn_008cf39a(c); return true;
    case 0x8cf3af: fn_008cf3af(c); return true;
    case 0x8cf3c2: fn_008cf3c2(c); return true;
    case 0x8cf3d3: fn_008cf3d3(c); return true;
    case 0x8cf3d8: fn_008cf3d8(c); return true;
    case 0x8cf3e8: fn_008cf3e8(c); return true;
    case 0x8cf3f5: fn_008cf3f5(c); return true;
    case 0x8cf402: fn_008cf402(c); return true;
    case 0x8cf417: fn_008cf417(c); return true;
    case 0x8cf42a: fn_008cf42a(c); return true;
    case 0x8cf43b: fn_008cf43b(c); return true;
    case 0x8cf440: fn_008cf440(c); return true;
    case 0x8cf450: fn_008cf450(c); return true;
    case 0x8cf45d: fn_008cf45d(c); return true;
    case 0x8cf46a: fn_008cf46a(c); return true;
    case 0x8cf47f: fn_008cf47f(c); return true;
    case 0x8cf492: fn_008cf492(c); return true;
    case 0x8cf4a3: fn_008cf4a3(c); return true;
    case 0x8cf4a8: fn_008cf4a8(c); return true;
    case 0x8cf4b7: fn_008cf4b7(c); return true;
    case 0x8cf4c8: fn_008cf4c8(c); return true;
    case 0x8cf4d2: fn_008cf4d2(c); return true;
    case 0x8cf4df: fn_008cf4df(c); return true;
    case 0x8cf4f4: fn_008cf4f4(c); return true;
    case 0x8cf507: fn_008cf507(c); return true;
    case 0x8cf518: fn_008cf518(c); return true;
    case 0x8cf51d: fn_008cf51d(c); return true;
    case 0x8cf52d: fn_008cf52d(c); return true;
    case 0x8cf53a: fn_008cf53a(c); return true;
    case 0x8cf547: fn_008cf547(c); return true;
    case 0x8cf55c: fn_008cf55c(c); return true;
    case 0x8cf56f: fn_008cf56f(c); return true;
    case 0x8cf580: fn_008cf580(c); return true;
    case 0x8cf585: fn_008cf585(c); return true;
    case 0x8cf594: fn_008cf594(c); return true;
    case 0x8cf5a1: fn_008cf5a1(c); return true;
    case 0x8cf5af: fn_008cf5af(c); return true;
    case 0x8cf5bd: fn_008cf5bd(c); return true;
    case 0x8cf5c2: fn_008cf5c2(c); return true;
    case 0x8cf5c7: fn_008cf5c7(c); return true;
    case 0x8cf5ca: fn_008cf5ca(c); return true;
    case 0x8cf5d6: fn_008cf5d6(c); return true;
    case 0x8cf5db: fn_008cf5db(c); return true;
    case 0x8cf5e0: fn_008cf5e0(c); return true;
    case 0x8cf5e3: fn_008cf5e3(c); return true;
    case 0x8cf5ef: fn_008cf5ef(c); return true;
    case 0x8cf5f4: fn_008cf5f4(c); return true;
    case 0x8cf5f9: fn_008cf5f9(c); return true;
    case 0x8cf5fc: fn_008cf5fc(c); return true;
    case 0x8cf609: fn_008cf609(c); return true;
    case 0x8cf60e: fn_008cf60e(c); return true;
    case 0x8cf613: fn_008cf613(c); return true;
    case 0x8cf616: fn_008cf616(c); return true;
    case 0x8cf623: fn_008cf623(c); return true;
    case 0x8cf628: fn_008cf628(c); return true;
    case 0x8cf62d: fn_008cf62d(c); return true;
    case 0x8cf630: fn_008cf630(c); return true;
    case 0x8cf63d: fn_008cf63d(c); return true;
    case 0x8cf642: fn_008cf642(c); return true;
    case 0x8cf647: fn_008cf647(c); return true;
    case 0x8cf64a: fn_008cf64a(c); return true;
    case 0x8cf656: fn_008cf656(c); return true;
    case 0x8cf68d: fn_008cf68d(c); return true;
    case 0x8cf69b: fn_008cf69b(c); return true;
    case 0x8cf6a8: fn_008cf6a8(c); return true;
    case 0x8cf6bd: fn_008cf6bd(c); return true;
    case 0x8cf6d0: fn_008cf6d0(c); return true;
    case 0x8cf6e1: fn_008cf6e1(c); return true;
    case 0x8cf6e6: fn_008cf6e6(c); return true;
    case 0x8cf6f5: fn_008cf6f5(c); return true;
    case 0x8cf701: fn_008cf701(c); return true;
    case 0x8cf70e: fn_008cf70e(c); return true;
    case 0x8cf723: fn_008cf723(c); return true;
    case 0x8cf736: fn_008cf736(c); return true;
    case 0x8cf747: fn_008cf747(c); return true;
    case 0x8cf74c: fn_008cf74c(c); return true;
    case 0x8cf75c: fn_008cf75c(c); return true;
    case 0x8cf769: fn_008cf769(c); return true;
    case 0x8cf776: fn_008cf776(c); return true;
    case 0x8cf78b: fn_008cf78b(c); return true;
    case 0x8cf79e: fn_008cf79e(c); return true;
    case 0x8cf7af: fn_008cf7af(c); return true;
    case 0x8cf7b4: fn_008cf7b4(c); return true;
    case 0x8cf7c4: fn_008cf7c4(c); return true;
    case 0x8cf7d1: fn_008cf7d1(c); return true;
    case 0x8cf7de: fn_008cf7de(c); return true;
    case 0x8cf7f3: fn_008cf7f3(c); return true;
    case 0x8cf806: fn_008cf806(c); return true;
    case 0x8cf817: fn_008cf817(c); return true;
    case 0x8cf81c: fn_008cf81c(c); return true;
    case 0x8cf82c: fn_008cf82c(c); return true;
    case 0x8cf839: fn_008cf839(c); return true;
    case 0x8cf846: fn_008cf846(c); return true;
    case 0x8cf85b: fn_008cf85b(c); return true;
    case 0x8cf86e: fn_008cf86e(c); return true;
    case 0x8cf87f: fn_008cf87f(c); return true;
    case 0x8cf884: fn_008cf884(c); return true;
    case 0x8cf894: fn_008cf894(c); return true;
    case 0x8cf8a1: fn_008cf8a1(c); return true;
    case 0x8cf8ae: fn_008cf8ae(c); return true;
    case 0x8cf8c3: fn_008cf8c3(c); return true;
    case 0x8cf8d6: fn_008cf8d6(c); return true;
    case 0x8cf8e7: fn_008cf8e7(c); return true;
    case 0x8cf8ec: fn_008cf8ec(c); return true;
    case 0x8cf8fb: fn_008cf8fb(c); return true;
    case 0x8cf90b: fn_008cf90b(c); return true;
    case 0x8cf915: fn_008cf915(c); return true;
    case 0x8cf922: fn_008cf922(c); return true;
    case 0x8cf937: fn_008cf937(c); return true;
    case 0x8cf94a: fn_008cf94a(c); return true;
    case 0x8cf95b: fn_008cf95b(c); return true;
    case 0x8cf960: fn_008cf960(c); return true;
    case 0x8cf970: fn_008cf970(c); return true;
    case 0x8cf97d: fn_008cf97d(c); return true;
    case 0x8cf98a: fn_008cf98a(c); return true;
    case 0x8cf99f: fn_008cf99f(c); return true;
    case 0x8cf9b2: fn_008cf9b2(c); return true;
    case 0x8cf9c3: fn_008cf9c3(c); return true;
    case 0x8cf9c8: fn_008cf9c8(c); return true;
    case 0x8cf9d7: fn_008cf9d7(c); return true;
    case 0x8cf9e4: fn_008cf9e4(c); return true;
    case 0x8cf9f1: fn_008cf9f1(c); return true;
    case 0x8cf9ff: fn_008cf9ff(c); return true;
    case 0x8cfa04: fn_008cfa04(c); return true;
    case 0x8cfa09: fn_008cfa09(c); return true;
    case 0x8cfa0c: fn_008cfa0c(c); return true;
    case 0x8cfa18: fn_008cfa18(c); return true;
    case 0x8cfa1d: fn_008cfa1d(c); return true;
    case 0x8cfa22: fn_008cfa22(c); return true;
    case 0x8cfa25: fn_008cfa25(c); return true;
    case 0x8cfa31: fn_008cfa31(c); return true;
    case 0x8cfa36: fn_008cfa36(c); return true;
    case 0x8cfa3b: fn_008cfa3b(c); return true;
    case 0x8cfa3e: fn_008cfa3e(c); return true;
    case 0x8cfa4b: fn_008cfa4b(c); return true;
    case 0x8cfa50: fn_008cfa50(c); return true;
    case 0x8cfa55: fn_008cfa55(c); return true;
    case 0x8cfa58: fn_008cfa58(c); return true;
    case 0x8cfa65: fn_008cfa65(c); return true;
    case 0x8cfa6a: fn_008cfa6a(c); return true;
    case 0x8cfa6f: fn_008cfa6f(c); return true;
    case 0x8cfa72: fn_008cfa72(c); return true;
    case 0x8cfa7f: fn_008cfa7f(c); return true;
    case 0x8cfa84: fn_008cfa84(c); return true;
    case 0x8cfa89: fn_008cfa89(c); return true;
    case 0x8cfa8c: fn_008cfa8c(c); return true;
    case 0x8cfa98: fn_008cfa98(c); return true;
    case 0x8cfaca: fn_008cfaca(c); return true;
    case 0x8cfad8: fn_008cfad8(c); return true;
    case 0x8cfae5: fn_008cfae5(c); return true;
    case 0x8cfafa: fn_008cfafa(c); return true;
    case 0x8cfb0d: fn_008cfb0d(c); return true;
    case 0x8cfb1e: fn_008cfb1e(c); return true;
    case 0x8cfb23: fn_008cfb23(c); return true;
    case 0x8cfb32: fn_008cfb32(c); return true;
    case 0x8cfb3e: fn_008cfb3e(c); return true;
    case 0x8cfb4b: fn_008cfb4b(c); return true;
    case 0x8cfb60: fn_008cfb60(c); return true;
    case 0x8cfb73: fn_008cfb73(c); return true;
    case 0x8cfb84: fn_008cfb84(c); return true;
    case 0x8cfb89: fn_008cfb89(c); return true;
    case 0x8cfb99: fn_008cfb99(c); return true;
    case 0x8cfba6: fn_008cfba6(c); return true;
    case 0x8cfbb3: fn_008cfbb3(c); return true;
    case 0x8cfbc8: fn_008cfbc8(c); return true;
    case 0x8cfbdb: fn_008cfbdb(c); return true;
    case 0x8cfbec: fn_008cfbec(c); return true;
    case 0x8cfbf1: fn_008cfbf1(c); return true;
    case 0x8cfc01: fn_008cfc01(c); return true;
    case 0x8cfc0e: fn_008cfc0e(c); return true;
    case 0x8cfc1b: fn_008cfc1b(c); return true;
    case 0x8cfc30: fn_008cfc30(c); return true;
    case 0x8cfc43: fn_008cfc43(c); return true;
    case 0x8cfc54: fn_008cfc54(c); return true;
    case 0x8cfc59: fn_008cfc59(c); return true;
    case 0x8cfc69: fn_008cfc69(c); return true;
    case 0x8cfc76: fn_008cfc76(c); return true;
    case 0x8cfc83: fn_008cfc83(c); return true;
    case 0x8cfc98: fn_008cfc98(c); return true;
    case 0x8cfcab: fn_008cfcab(c); return true;
    case 0x8cfcbc: fn_008cfcbc(c); return true;
    case 0x8cfcc1: fn_008cfcc1(c); return true;
    case 0x8cfcd1: fn_008cfcd1(c); return true;
    case 0x8cfcde: fn_008cfcde(c); return true;
    case 0x8cfceb: fn_008cfceb(c); return true;
    case 0x8cfd00: fn_008cfd00(c); return true;
    case 0x8cfd13: fn_008cfd13(c); return true;
    case 0x8cfd24: fn_008cfd24(c); return true;
    case 0x8cfd29: fn_008cfd29(c); return true;
    case 0x8cfd38: fn_008cfd38(c); return true;
    case 0x8cfd49: fn_008cfd49(c); return true;
    case 0x8cfd53: fn_008cfd53(c); return true;
    case 0x8cfd60: fn_008cfd60(c); return true;
    case 0x8cfd75: fn_008cfd75(c); return true;
    case 0x8cfd88: fn_008cfd88(c); return true;
    case 0x8cfd99: fn_008cfd99(c); return true;
    case 0x8cfd9e: fn_008cfd9e(c); return true;
    case 0x8cfdae: fn_008cfdae(c); return true;
    case 0x8cfdbb: fn_008cfdbb(c); return true;
    case 0x8cfdc8: fn_008cfdc8(c); return true;
    case 0x8cfddd: fn_008cfddd(c); return true;
    case 0x8cfdf0: fn_008cfdf0(c); return true;
    case 0x8cfe01: fn_008cfe01(c); return true;
    case 0x8cfe06: fn_008cfe06(c); return true;
    case 0x8cfe15: fn_008cfe15(c); return true;
    case 0x8cfe22: fn_008cfe22(c); return true;
    case 0x8cfe30: fn_008cfe30(c); return true;
    case 0x8cfe3d: fn_008cfe3d(c); return true;
    case 0x8cfe42: fn_008cfe42(c); return true;
    case 0x8cfe47: fn_008cfe47(c); return true;
    case 0x8cfe4a: fn_008cfe4a(c); return true;
    case 0x8cfe56: fn_008cfe56(c); return true;
    case 0x8cfe5b: fn_008cfe5b(c); return true;
    case 0x8cfe60: fn_008cfe60(c); return true;
    case 0x8cfe63: fn_008cfe63(c); return true;
    case 0x8cfe6f: fn_008cfe6f(c); return true;
    case 0x8cfe74: fn_008cfe74(c); return true;
    case 0x8cfe79: fn_008cfe79(c); return true;
    case 0x8cfe7c: fn_008cfe7c(c); return true;
    case 0x8cfe89: fn_008cfe89(c); return true;
    case 0x8cfe8e: fn_008cfe8e(c); return true;
    case 0x8cfe93: fn_008cfe93(c); return true;
    case 0x8cfe96: fn_008cfe96(c); return true;
    case 0x8cfea3: fn_008cfea3(c); return true;
    case 0x8cfea8: fn_008cfea8(c); return true;
    case 0x8cfead: fn_008cfead(c); return true;
    case 0x8cfeb0: fn_008cfeb0(c); return true;
    case 0x8cfebd: fn_008cfebd(c); return true;
    case 0x8cfec2: fn_008cfec2(c); return true;
    case 0x8cfec7: fn_008cfec7(c); return true;
    case 0x8cfeca: fn_008cfeca(c); return true;
    case 0x8cfed6: fn_008cfed6(c); return true;
    case 0x8cff08: fn_008cff08(c); return true;
    case 0x8cff16: fn_008cff16(c); return true;
    case 0x8cff23: fn_008cff23(c); return true;
    case 0x8cff38: fn_008cff38(c); return true;
    case 0x8cff4b: fn_008cff4b(c); return true;
    case 0x8cff5c: fn_008cff5c(c); return true;
    case 0x8cff61: fn_008cff61(c); return true;
    case 0x8cff70: fn_008cff70(c); return true;
    case 0x8cff7c: fn_008cff7c(c); return true;
    case 0x8cff89: fn_008cff89(c); return true;
    case 0x8cff9e: fn_008cff9e(c); return true;
    case 0x8cffb1: fn_008cffb1(c); return true;
    case 0x8cffc2: fn_008cffc2(c); return true;
    case 0x8cffc7: fn_008cffc7(c); return true;
    case 0x8cffd7: fn_008cffd7(c); return true;
    case 0x8cffe4: fn_008cffe4(c); return true;
    case 0x8cfff1: fn_008cfff1(c); return true;
    default: return false;
    }
}
