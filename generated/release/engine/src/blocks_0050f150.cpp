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
__attribute__((noinline)) void fn_0090f150(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f150 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f153 MOV ECX,EAX */
    {   /* 0090f155 ADD EAX,0x5c */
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
    {   /* 0090f158 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f159 MOV EDX,EDI */
    {   /* 0090f15b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f15d MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f15fu; recomp_jump(c, 0x90f166u); return; }  /* 0090f15f JNE 0x90f166 */
    c->eip = 0x90f15fu; recomp_jump(c, 0x90f161u); return;
}
__attribute__((noinline)) void fn_0090f161(X86 *RECOMP_CTX c) {
    {   /* 0090f161 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f166u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f161u; recomp_jump(c, 0x90f166u); return;
}
__attribute__((noinline)) void fn_0090f166(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f166 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f16a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f16c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f16e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f170 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f171 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f176u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f171u; recomp_jump(c, 0x90f176u); return;
}
__attribute__((noinline)) void fn_0090f176(X86 *RECOMP_CTX c) {
    {   /* 0090f176 ADD ESP,0x10 */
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
    {   /* 0090f179 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f17a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f17c MOV ECX,ESI */
    {   /* 0090f17e CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f183u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f17eu; recomp_jump(c, 0x90f183u); return;
}
__attribute__((noinline)) void fn_0090f183(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0090f183 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0090f187 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f188 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f18du);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f188u; recomp_jump(c, 0x90f18du); return;
}
__attribute__((noinline)) void fn_0090f18d(X86 *RECOMP_CTX c) {
    {   /* 0090f18d ADD ESP,0x4 */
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
    {   /* 0090f190 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f191 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x61u));  /* 0090f195 MOV byte ptr [ESP + 0x2c],0x61 */
    {   /* 0090f19a CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f19fu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f19au; recomp_jump(c, 0x90f19fu); return;
}
__attribute__((noinline)) void fn_0090f19f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f19f MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f1a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f1a5 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f1aau; recomp_jump(c, 0x90f1c2u); return; }  /* 0090f1aa JE 0x90f1c2 */
    c->eip = 0x90f1aau; recomp_jump(c, 0x90f1acu); return;
}
__attribute__((noinline)) void fn_0090f1ac(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f1ac MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f1af MOV ECX,EAX */
    {   /* 0090f1b1 ADD EAX,0x5c */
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
    {   /* 0090f1b4 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f1b5 MOV EDX,EDI */
    {   /* 0090f1b7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f1b9 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f1bbu; recomp_jump(c, 0x90f1c2u); return; }  /* 0090f1bb JNE 0x90f1c2 */
    c->eip = 0x90f1bbu; recomp_jump(c, 0x90f1bdu); return;
}
__attribute__((noinline)) void fn_0090f1bd(X86 *RECOMP_CTX c) {
    {   /* 0090f1bd CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f1c2u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f1bdu; recomp_jump(c, 0x90f1c2u); return;
}
__attribute__((noinline)) void fn_0090f1c2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f1c2 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f1c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f1c8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f1ca PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f1cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f1cd CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f1d2u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f1cdu; recomp_jump(c, 0x90f1d2u); return;
}
__attribute__((noinline)) void fn_0090f1d2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f420u);  /* 0090f1d2 MOV EDX,dword ptr [0xb4f420] */
    {   /* 0090f1d8 ADD ESP,0x10 */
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
    {   /* 0090f1db PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0090f1dc MOV ECX,EDI */
    {   /* 0090f1de CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f1e3u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x90f1deu; recomp_jump(c, 0x90f1e3u); return;
}
__attribute__((noinline)) void fn_0090f1e3(X86 *RECOMP_CTX c) {
    {   /* 0090f1e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f1e4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f1e6 MOV ECX,ESI */
    {   /* 0090f1e8 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f1edu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f1e8u; recomp_jump(c, 0x90f1edu); return;
}
__attribute__((noinline)) void fn_0090f1ed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0090f1ed LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f1f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f1f2 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f1f7u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f1f2u; recomp_jump(c, 0x90f1f7u); return;
}
__attribute__((noinline)) void fn_0090f1f7(X86 *RECOMP_CTX c) {
    {   /* 0090f1f7 ADD ESP,0x4 */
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
    {   /* 0090f1fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f1fb LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x62u));  /* 0090f1ff MOV byte ptr [ESP + 0x2c],0x62 */
    {   /* 0090f204 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f209u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f204u; recomp_jump(c, 0x90f209u); return;
}
__attribute__((noinline)) void fn_0090f209(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f209 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f20d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f20f MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f214u; recomp_jump(c, 0x90f22cu); return; }  /* 0090f214 JE 0x90f22c */
    c->eip = 0x90f214u; recomp_jump(c, 0x90f216u); return;
}
__attribute__((noinline)) void fn_0090f216(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f216 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f219 MOV ECX,EAX */
    {   /* 0090f21b ADD EAX,0x5c */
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
    {   /* 0090f21e DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f21f MOV EDX,EDI */
    {   /* 0090f221 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f223 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f225u; recomp_jump(c, 0x90f22cu); return; }  /* 0090f225 JNE 0x90f22c */
    c->eip = 0x90f225u; recomp_jump(c, 0x90f227u); return;
}
__attribute__((noinline)) void fn_0090f227(X86 *RECOMP_CTX c) {
    {   /* 0090f227 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f22cu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f227u; recomp_jump(c, 0x90f22cu); return;
}
__attribute__((noinline)) void fn_0090f22c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f22c MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f230 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f232 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f234 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f236 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f237 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f23cu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f237u; recomp_jump(c, 0x90f23cu); return;
}
__attribute__((noinline)) void fn_0090f23c(X86 *RECOMP_CTX c) {
    {   /* 0090f23c ADD ESP,0x10 */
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
    {   /* 0090f23f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f240 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f242 MOV ECX,ESI */
    {   /* 0090f244 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f249u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f244u; recomp_jump(c, 0x90f249u); return;
}
__attribute__((noinline)) void fn_0090f249(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0090f249 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0090f24d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f24e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f253u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f24eu; recomp_jump(c, 0x90f253u); return;
}
__attribute__((noinline)) void fn_0090f253(X86 *RECOMP_CTX c) {
    {   /* 0090f253 ADD ESP,0x4 */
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
    {   /* 0090f256 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f257 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x63u));  /* 0090f25b MOV byte ptr [ESP + 0x2c],0x63 */
    {   /* 0090f260 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f265u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f260u; recomp_jump(c, 0x90f265u); return;
}
__attribute__((noinline)) void fn_0090f265(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f265 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f269 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f26b MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f270u; recomp_jump(c, 0x90f288u); return; }  /* 0090f270 JE 0x90f288 */
    c->eip = 0x90f270u; recomp_jump(c, 0x90f272u); return;
}
__attribute__((noinline)) void fn_0090f272(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f272 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f275 MOV ECX,EAX */
    {   /* 0090f277 ADD EAX,0x5c */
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
    {   /* 0090f27a DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f27b MOV EDX,EDI */
    {   /* 0090f27d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f27f MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f281u; recomp_jump(c, 0x90f288u); return; }  /* 0090f281 JNE 0x90f288 */
    c->eip = 0x90f281u; recomp_jump(c, 0x90f283u); return;
}
__attribute__((noinline)) void fn_0090f283(X86 *RECOMP_CTX c) {
    {   /* 0090f283 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f288u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f283u; recomp_jump(c, 0x90f288u); return;
}
__attribute__((noinline)) void fn_0090f288(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f288 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f28c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f28e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f290 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f292 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f293 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f298u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f293u; recomp_jump(c, 0x90f298u); return;
}
__attribute__((noinline)) void fn_0090f298(X86 *RECOMP_CTX c) {
    {   /* 0090f298 ADD ESP,0x10 */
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
    {   /* 0090f29b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f29c PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f29e MOV ECX,ESI */
    {   /* 0090f2a0 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f2a5u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f2a0u; recomp_jump(c, 0x90f2a5u); return;
}
__attribute__((noinline)) void fn_0090f2a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xf4u));  /* 0090f2a5 MOV EAX,dword ptr [EBX + 0xf4] */
    {   /* 0090f2ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f2ac MOV ECX,ESI */
    {   /* 0090f2ae CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f2b3u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x90f2aeu; recomp_jump(c, 0x90f2b3u); return;
}
__attribute__((noinline)) void fn_0090f2b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x178u));  /* 0090f2b3 MOV EAX,dword ptr [EBX + 0x178] */
    {   /* 0090f2b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f2ba MOV ECX,ESI */
    {   /* 0090f2bc CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f2c1u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x90f2bcu; recomp_jump(c, 0x90f2c1u); return;
}
__attribute__((noinline)) void fn_0090f2c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f2c1 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f2c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f2c6u; recomp_jump(c, 0x90f2d0u); return; }  /* 0090f2c6 JNE 0x90f2d0 */
    c->eip = 0x90f2c6u; recomp_jump(c, 0x90f2c8u); return;
}
__attribute__((noinline)) void fn_0090f2c8(X86 *RECOMP_CTX c) {
    {   /* 0090f2c8 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f2cdu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f2c8u; recomp_jump(c, 0x90f2cdu); return;
}
__attribute__((noinline)) void fn_0090f2cd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f2cd MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f2cdu; recomp_jump(c, 0x90f2d0u); return;
}
__attribute__((noinline)) void fn_0090f2d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f2d0 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f2d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f2d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f2d7 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f2d9 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f2deu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f2d9u; recomp_jump(c, 0x90f2deu); return;
}
__attribute__((noinline)) void fn_0090f2de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f2de MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f2e1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f2e3u; recomp_jump(c, 0x90f2edu); return; }  /* 0090f2e3 JNE 0x90f2ed */
    c->eip = 0x90f2e3u; recomp_jump(c, 0x90f2e5u); return;
}
__attribute__((noinline)) void fn_0090f2e5(X86 *RECOMP_CTX c) {
    {   /* 0090f2e5 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f2eau);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f2e5u; recomp_jump(c, 0x90f2eau); return;
}
__attribute__((noinline)) void fn_0090f2ea(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f2ea MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f2eau; recomp_jump(c, 0x90f2edu); return;
}
__attribute__((noinline)) void fn_0090f2ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f2ed MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f2f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f2f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f2f4 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f2f6 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f2fbu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f2f6u; recomp_jump(c, 0x90f2fbu); return;
}
__attribute__((noinline)) void fn_0090f2fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f2fb MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f2fe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f300u; recomp_jump(c, 0x90f30au); return; }  /* 0090f300 JNE 0x90f30a */
    c->eip = 0x90f300u; recomp_jump(c, 0x90f302u); return;
}
__attribute__((noinline)) void fn_0090f302(X86 *RECOMP_CTX c) {
    {   /* 0090f302 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f307u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f302u; recomp_jump(c, 0x90f307u); return;
}
__attribute__((noinline)) void fn_0090f307(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f307 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f307u; recomp_jump(c, 0x90f30au); return;
}
__attribute__((noinline)) void fn_0090f30a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f30a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f30d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f30f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f311 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f313 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f318u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f313u; recomp_jump(c, 0x90f318u); return;
}
__attribute__((noinline)) void fn_0090f318(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f318 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f31b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f31du; recomp_jump(c, 0x90f327u); return; }  /* 0090f31d JNE 0x90f327 */
    c->eip = 0x90f31du; recomp_jump(c, 0x90f31fu); return;
}
__attribute__((noinline)) void fn_0090f31f(X86 *RECOMP_CTX c) {
    {   /* 0090f31f CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f324u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f31fu; recomp_jump(c, 0x90f324u); return;
}
__attribute__((noinline)) void fn_0090f324(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f324 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f324u; recomp_jump(c, 0x90f327u); return;
}
__attribute__((noinline)) void fn_0090f327(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f327 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f32a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f32c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f32e PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f330 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f335u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f330u; recomp_jump(c, 0x90f335u); return;
}
__attribute__((noinline)) void fn_0090f335(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f335 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f338 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f33au; recomp_jump(c, 0x90f344u); return; }  /* 0090f33a JNE 0x90f344 */
    c->eip = 0x90f33au; recomp_jump(c, 0x90f33cu); return;
}
__attribute__((noinline)) void fn_0090f33c(X86 *RECOMP_CTX c) {
    {   /* 0090f33c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f341u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f33cu; recomp_jump(c, 0x90f341u); return;
}
__attribute__((noinline)) void fn_0090f341(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f341 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f341u; recomp_jump(c, 0x90f344u); return;
}
__attribute__((noinline)) void fn_0090f344(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f344 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f347 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f349 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f34b PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f34d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f352u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f34du; recomp_jump(c, 0x90f352u); return;
}
__attribute__((noinline)) void fn_0090f352(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f352 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f355 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f357u; recomp_jump(c, 0x90f361u); return; }  /* 0090f357 JNE 0x90f361 */
    c->eip = 0x90f357u; recomp_jump(c, 0x90f359u); return;
}
__attribute__((noinline)) void fn_0090f359(X86 *RECOMP_CTX c) {
    {   /* 0090f359 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f35eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f359u; recomp_jump(c, 0x90f35eu); return;
}
__attribute__((noinline)) void fn_0090f35e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f35e MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f35eu; recomp_jump(c, 0x90f361u); return;
}
__attribute__((noinline)) void fn_0090f361(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f361 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f364 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f366 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f368 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f36a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f36fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f36au; recomp_jump(c, 0x90f36fu); return;
}
__attribute__((noinline)) void fn_0090f36f(X86 *RECOMP_CTX c) {
    {   /* 0090f36f CMP ESI,dword ptr [0xb53948] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb53948u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb501d0u, (uint32_t)(c->r[5]));  /* 0090f375 MOV dword ptr [0xb501d0],EBP */
    wr32(0xb50858u, (uint32_t)(0x1bcu));  /* 0090f37b MOV dword ptr [0xb50858],0x1bc */
    if (c->eflags_zf) { c->eip = 0x90f385u; recomp_jump(c, 0x90f3a4u); return; }  /* 0090f385 JE 0x90f3a4 */
    c->eip = 0x90f385u; recomp_jump(c, 0x90f387u); return;
}
__attribute__((noinline)) void fn_0090f387(X86 *RECOMP_CTX c) {
    {   /* 0090f387 DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x90f38au; recomp_jump(c, 0x90f393u); return; }  /* 0090f38a JNE 0x90f393 */
    c->eip = 0x90f38au; recomp_jump(c, 0x90f38cu); return;
}
__attribute__((noinline)) void fn_0090f38c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0090f38c MOV ECX,ESI */
    {   /* 0090f38e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f393u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x90f38eu; recomp_jump(c, 0x90f393u); return;
}
__attribute__((noinline)) void fn_0090f393(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb53948u);  /* 0090f393 MOV ESI,dword ptr [0xb53948] */
    {   /* 0090f399 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0090f39b MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x90f39fu; recomp_jump(c, 0x90f3a4u); return; }  /* 0090f39f JE 0x90f3a4 */
    c->eip = 0x90f39fu; recomp_jump(c, 0x90f3a1u); return;
}
__attribute__((noinline)) void fn_0090f3a1(X86 *RECOMP_CTX c) {
    {   /* 0090f3a1 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x90f3a1u; recomp_jump(c, 0x90f3a4u); return;
}
__attribute__((noinline)) void fn_0090f3a4(X86 *RECOMP_CTX c) {
    {   /* 0090f3a4 CMP dword ptr [ESI + 0x18],0x7 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x90f3a8u; recomp_jump(c, 0x90f640u); return; }  /* 0090f3a8 JAE 0x90f640 */
    c->eip = 0x90f3a8u; recomp_jump(c, 0x90f3aeu); return;
}
__attribute__((noinline)) void fn_0090f3ae(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0090f3ae LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0090f3b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f3b3 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f3b8u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f3b3u; recomp_jump(c, 0x90f3b8u); return;
}
__attribute__((noinline)) void fn_0090f3b8(X86 *RECOMP_CTX c) {
    {   /* 0090f3b8 ADD ESP,0x4 */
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
    {   /* 0090f3bb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f3bc LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x64u));  /* 0090f3c0 MOV byte ptr [ESP + 0x2c],0x64 */
    {   /* 0090f3c5 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f3cau);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f3c5u; recomp_jump(c, 0x90f3cau); return;
}
__attribute__((noinline)) void fn_0090f3ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f3ca MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f3ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f3d0 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f3d5u; recomp_jump(c, 0x90f3edu); return; }  /* 0090f3d5 JE 0x90f3ed */
    c->eip = 0x90f3d5u; recomp_jump(c, 0x90f3d7u); return;
}
__attribute__((noinline)) void fn_0090f3d7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f3d7 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f3da MOV ECX,EAX */
    {   /* 0090f3dc ADD EAX,0x5c */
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
    {   /* 0090f3df DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f3e0 MOV EDX,EDI */
    {   /* 0090f3e2 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f3e4 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f3e6u; recomp_jump(c, 0x90f3edu); return; }  /* 0090f3e6 JNE 0x90f3ed */
    c->eip = 0x90f3e6u; recomp_jump(c, 0x90f3e8u); return;
}
__attribute__((noinline)) void fn_0090f3e8(X86 *RECOMP_CTX c) {
    {   /* 0090f3e8 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f3edu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f3e8u; recomp_jump(c, 0x90f3edu); return;
}
__attribute__((noinline)) void fn_0090f3ed(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f3ed MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f3f1 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f3f3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f3f5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f3f7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f3f8 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f3fdu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f3f8u; recomp_jump(c, 0x90f3fdu); return;
}
__attribute__((noinline)) void fn_0090f3fd(X86 *RECOMP_CTX c) {
    {   /* 0090f3fd ADD ESP,0x10 */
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
    {   /* 0090f400 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f401 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f403 MOV ECX,ESI */
    {   /* 0090f405 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f40au);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f405u; recomp_jump(c, 0x90f40au); return;
}
__attribute__((noinline)) void fn_0090f40a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0090f40a LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f40e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f40f CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f414u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f40fu; recomp_jump(c, 0x90f414u); return;
}
__attribute__((noinline)) void fn_0090f414(X86 *RECOMP_CTX c) {
    {   /* 0090f414 ADD ESP,0x4 */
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
    {   /* 0090f417 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f418 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x65u));  /* 0090f41c MOV byte ptr [ESP + 0x2c],0x65 */
    {   /* 0090f421 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f426u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f421u; recomp_jump(c, 0x90f426u); return;
}
__attribute__((noinline)) void fn_0090f426(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f426 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f42a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f42c MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f431u; recomp_jump(c, 0x90f449u); return; }  /* 0090f431 JE 0x90f449 */
    c->eip = 0x90f431u; recomp_jump(c, 0x90f433u); return;
}
__attribute__((noinline)) void fn_0090f433(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f433 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f436 MOV ECX,EAX */
    {   /* 0090f438 ADD EAX,0x5c */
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
    {   /* 0090f43b DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f43c MOV EDX,EDI */
    {   /* 0090f43e TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f440 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f442u; recomp_jump(c, 0x90f449u); return; }  /* 0090f442 JNE 0x90f449 */
    c->eip = 0x90f442u; recomp_jump(c, 0x90f444u); return;
}
__attribute__((noinline)) void fn_0090f444(X86 *RECOMP_CTX c) {
    {   /* 0090f444 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f449u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f444u; recomp_jump(c, 0x90f449u); return;
}
__attribute__((noinline)) void fn_0090f449(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f449 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f44d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f44f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f451 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f453 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f454 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f459u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f454u; recomp_jump(c, 0x90f459u); return;
}
__attribute__((noinline)) void fn_0090f459(X86 *RECOMP_CTX c) {
    {   /* 0090f459 ADD ESP,0x10 */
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
    {   /* 0090f45c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f45d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f45f MOV ECX,ESI */
    {   /* 0090f461 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f466u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f461u; recomp_jump(c, 0x90f466u); return;
}
__attribute__((noinline)) void fn_0090f466(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0090f466 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0090f46a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f46b CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f470u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f46bu; recomp_jump(c, 0x90f470u); return;
}
__attribute__((noinline)) void fn_0090f470(X86 *RECOMP_CTX c) {
    {   /* 0090f470 ADD ESP,0x4 */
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
    {   /* 0090f473 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f474 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x66u));  /* 0090f478 MOV byte ptr [ESP + 0x2c],0x66 */
    {   /* 0090f47d CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f482u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f47du; recomp_jump(c, 0x90f482u); return;
}
__attribute__((noinline)) void fn_0090f482(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f482 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f486 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f488 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f48du; recomp_jump(c, 0x90f4a5u); return; }  /* 0090f48d JE 0x90f4a5 */
    c->eip = 0x90f48du; recomp_jump(c, 0x90f48fu); return;
}
__attribute__((noinline)) void fn_0090f48f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f48f MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f492 MOV ECX,EAX */
    {   /* 0090f494 ADD EAX,0x5c */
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
    {   /* 0090f497 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f498 MOV EDX,EDI */
    {   /* 0090f49a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f49c MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f49eu; recomp_jump(c, 0x90f4a5u); return; }  /* 0090f49e JNE 0x90f4a5 */
    c->eip = 0x90f49eu; recomp_jump(c, 0x90f4a0u); return;
}
__attribute__((noinline)) void fn_0090f4a0(X86 *RECOMP_CTX c) {
    {   /* 0090f4a0 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f4a5u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f4a0u; recomp_jump(c, 0x90f4a5u); return;
}
__attribute__((noinline)) void fn_0090f4a5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f4a5 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f4a9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f4ab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f4ad PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f4af PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f4b0 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f4b5u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f4b0u; recomp_jump(c, 0x90f4b5u); return;
}
__attribute__((noinline)) void fn_0090f4b5(X86 *RECOMP_CTX c) {
    {   /* 0090f4b5 ADD ESP,0x10 */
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
    {   /* 0090f4b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f4b9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f4bb MOV ECX,ESI */
    {   /* 0090f4bd CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f4c2u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f4bdu; recomp_jump(c, 0x90f4c2u); return;
}
__attribute__((noinline)) void fn_0090f4c2(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0090f4c2 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0090f4c6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f4c7 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f4ccu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f4c7u; recomp_jump(c, 0x90f4ccu); return;
}
__attribute__((noinline)) void fn_0090f4cc(X86 *RECOMP_CTX c) {
    {   /* 0090f4cc ADD ESP,0x4 */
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
    {   /* 0090f4cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f4d0 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x67u));  /* 0090f4d4 MOV byte ptr [ESP + 0x2c],0x67 */
    {   /* 0090f4d9 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f4deu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f4d9u; recomp_jump(c, 0x90f4deu); return;
}
__attribute__((noinline)) void fn_0090f4de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f4de MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f4e2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f4e4 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f4e9u; recomp_jump(c, 0x90f501u); return; }  /* 0090f4e9 JE 0x90f501 */
    c->eip = 0x90f4e9u; recomp_jump(c, 0x90f4ebu); return;
}
__attribute__((noinline)) void fn_0090f4eb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f4eb MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f4ee MOV ECX,EAX */
    {   /* 0090f4f0 ADD EAX,0x5c */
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
    {   /* 0090f4f3 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f4f4 MOV EDX,EDI */
    {   /* 0090f4f6 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f4f8 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f4fau; recomp_jump(c, 0x90f501u); return; }  /* 0090f4fa JNE 0x90f501 */
    c->eip = 0x90f4fau; recomp_jump(c, 0x90f4fcu); return;
}
__attribute__((noinline)) void fn_0090f4fc(X86 *RECOMP_CTX c) {
    {   /* 0090f4fc CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f501u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f4fcu; recomp_jump(c, 0x90f501u); return;
}
__attribute__((noinline)) void fn_0090f501(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f501 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f505 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f507 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f509 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f50b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f50c CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f511u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f50cu; recomp_jump(c, 0x90f511u); return;
}
__attribute__((noinline)) void fn_0090f511(X86 *RECOMP_CTX c) {
    {   /* 0090f511 ADD ESP,0x10 */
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
    {   /* 0090f514 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f515 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f517 MOV ECX,ESI */
    {   /* 0090f519 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f51eu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f519u; recomp_jump(c, 0x90f51eu); return;
}
__attribute__((noinline)) void fn_0090f51e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0090f51e LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f522 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f523 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f528u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f523u; recomp_jump(c, 0x90f528u); return;
}
__attribute__((noinline)) void fn_0090f528(X86 *RECOMP_CTX c) {
    {   /* 0090f528 ADD ESP,0x4 */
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
    {   /* 0090f52b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f52c LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x68u));  /* 0090f530 MOV byte ptr [ESP + 0x2c],0x68 */
    {   /* 0090f535 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f53au);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f535u; recomp_jump(c, 0x90f53au); return;
}
__attribute__((noinline)) void fn_0090f53a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f53a MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f53e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f540 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f545u; recomp_jump(c, 0x90f55du); return; }  /* 0090f545 JE 0x90f55d */
    c->eip = 0x90f545u; recomp_jump(c, 0x90f547u); return;
}
__attribute__((noinline)) void fn_0090f547(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f547 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f54a MOV ECX,EAX */
    {   /* 0090f54c ADD EAX,0x5c */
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
    {   /* 0090f54f DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f550 MOV EDX,EDI */
    {   /* 0090f552 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f554 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f556u; recomp_jump(c, 0x90f55du); return; }  /* 0090f556 JNE 0x90f55d */
    c->eip = 0x90f556u; recomp_jump(c, 0x90f558u); return;
}
__attribute__((noinline)) void fn_0090f558(X86 *RECOMP_CTX c) {
    {   /* 0090f558 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f55du);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f558u; recomp_jump(c, 0x90f55du); return;
}
__attribute__((noinline)) void fn_0090f55d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f55d MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f561 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f563 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f565 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f567 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f568 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f56du);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f568u; recomp_jump(c, 0x90f56du); return;
}
__attribute__((noinline)) void fn_0090f56d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f420u);  /* 0090f56d MOV ECX,dword ptr [0xb4f420] */
    {   /* 0090f573 ADD ESP,0x10 */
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
    {   /* 0090f576 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0090f577 MOV ECX,EDI */
    {   /* 0090f579 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f57eu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x90f579u; recomp_jump(c, 0x90f57eu); return;
}
__attribute__((noinline)) void fn_0090f57e(X86 *RECOMP_CTX c) {
    {   /* 0090f57e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f57f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f581 MOV ECX,ESI */
    {   /* 0090f583 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f588u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f583u; recomp_jump(c, 0x90f588u); return;
}
__attribute__((noinline)) void fn_0090f588(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0090f588 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0090f58c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f58d CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f592u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f58du; recomp_jump(c, 0x90f592u); return;
}
__attribute__((noinline)) void fn_0090f592(X86 *RECOMP_CTX c) {
    {   /* 0090f592 ADD ESP,0x4 */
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
    {   /* 0090f595 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f596 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x69u));  /* 0090f59a MOV byte ptr [ESP + 0x2c],0x69 */
    {   /* 0090f59f CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f5a4u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f59fu; recomp_jump(c, 0x90f5a4u); return;
}
__attribute__((noinline)) void fn_0090f5a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f5a4 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f5a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f5aa MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f5afu; recomp_jump(c, 0x90f5c7u); return; }  /* 0090f5af JE 0x90f5c7 */
    c->eip = 0x90f5afu; recomp_jump(c, 0x90f5b1u); return;
}
__attribute__((noinline)) void fn_0090f5b1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f5b1 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f5b4 MOV ECX,EAX */
    {   /* 0090f5b6 ADD EAX,0x5c */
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
    {   /* 0090f5b9 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f5ba MOV EDX,EDI */
    {   /* 0090f5bc TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f5be MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f5c0u; recomp_jump(c, 0x90f5c7u); return; }  /* 0090f5c0 JNE 0x90f5c7 */
    c->eip = 0x90f5c0u; recomp_jump(c, 0x90f5c2u); return;
}
__attribute__((noinline)) void fn_0090f5c2(X86 *RECOMP_CTX c) {
    {   /* 0090f5c2 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f5c7u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f5c2u; recomp_jump(c, 0x90f5c7u); return;
}
__attribute__((noinline)) void fn_0090f5c7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f5c7 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f5cb PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f5cd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f5cf PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f5d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f5d2 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f5d7u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f5d2u; recomp_jump(c, 0x90f5d7u); return;
}
__attribute__((noinline)) void fn_0090f5d7(X86 *RECOMP_CTX c) {
    {   /* 0090f5d7 ADD ESP,0x10 */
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
    {   /* 0090f5da PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f5db PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f5dd MOV ECX,ESI */
    {   /* 0090f5df CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f5e4u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f5dfu; recomp_jump(c, 0x90f5e4u); return;
}
__attribute__((noinline)) void fn_0090f5e4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0090f5e4 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f5e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f5e9 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f5eeu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f5e9u; recomp_jump(c, 0x90f5eeu); return;
}
__attribute__((noinline)) void fn_0090f5ee(X86 *RECOMP_CTX c) {
    {   /* 0090f5ee ADD ESP,0x4 */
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
    {   /* 0090f5f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f5f2 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6au));  /* 0090f5f6 MOV byte ptr [ESP + 0x2c],0x6a */
    {   /* 0090f5fb CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f600u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f5fbu; recomp_jump(c, 0x90f600u); return;
}
__attribute__((noinline)) void fn_0090f600(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f600 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f604 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f606 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f60bu; recomp_jump(c, 0x90f623u); return; }  /* 0090f60b JE 0x90f623 */
    c->eip = 0x90f60bu; recomp_jump(c, 0x90f60du); return;
}
__attribute__((noinline)) void fn_0090f60d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f60d MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f610 MOV ECX,EAX */
    {   /* 0090f612 ADD EAX,0x5c */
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
    {   /* 0090f615 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f616 MOV EDX,EDI */
    {   /* 0090f618 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f61a MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f61cu; recomp_jump(c, 0x90f623u); return; }  /* 0090f61c JNE 0x90f623 */
    c->eip = 0x90f61cu; recomp_jump(c, 0x90f61eu); return;
}
__attribute__((noinline)) void fn_0090f61e(X86 *RECOMP_CTX c) {
    {   /* 0090f61e CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f623u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f61eu; recomp_jump(c, 0x90f623u); return;
}
__attribute__((noinline)) void fn_0090f623(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f623 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f627 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f629 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f62b PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f62d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f62e CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f633u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f62eu; recomp_jump(c, 0x90f633u); return;
}
__attribute__((noinline)) void fn_0090f633(X86 *RECOMP_CTX c) {
    {   /* 0090f633 ADD ESP,0x10 */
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
    {   /* 0090f636 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f637 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f639 MOV ECX,ESI */
    {   /* 0090f63b CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f640u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f63bu; recomp_jump(c, 0x90f640u); return;
}
__attribute__((noinline)) void fn_0090f640(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xf8u));  /* 0090f640 MOV EAX,dword ptr [EBX + 0xf8] */
    {   /* 0090f646 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f647 MOV ECX,ESI */
    {   /* 0090f649 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f64eu);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x90f649u; recomp_jump(c, 0x90f64eu); return;
}
__attribute__((noinline)) void fn_0090f64e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x174u));  /* 0090f64e MOV EAX,dword ptr [EBX + 0x174] */
    {   /* 0090f654 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f655 MOV ECX,ESI */
    {   /* 0090f657 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f65cu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x90f657u; recomp_jump(c, 0x90f65cu); return;
}
__attribute__((noinline)) void fn_0090f65c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f65c MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f65f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f661u; recomp_jump(c, 0x90f66bu); return; }  /* 0090f661 JNE 0x90f66b */
    c->eip = 0x90f661u; recomp_jump(c, 0x90f663u); return;
}
__attribute__((noinline)) void fn_0090f663(X86 *RECOMP_CTX c) {
    {   /* 0090f663 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f668u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f663u; recomp_jump(c, 0x90f668u); return;
}
__attribute__((noinline)) void fn_0090f668(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f668 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f668u; recomp_jump(c, 0x90f66bu); return;
}
__attribute__((noinline)) void fn_0090f66b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f66b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f66e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f670 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f672 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f674 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f679u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f674u; recomp_jump(c, 0x90f679u); return;
}
__attribute__((noinline)) void fn_0090f679(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f679 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f67c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f67eu; recomp_jump(c, 0x90f688u); return; }  /* 0090f67e JNE 0x90f688 */
    c->eip = 0x90f67eu; recomp_jump(c, 0x90f680u); return;
}
__attribute__((noinline)) void fn_0090f680(X86 *RECOMP_CTX c) {
    {   /* 0090f680 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f685u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f680u; recomp_jump(c, 0x90f685u); return;
}
__attribute__((noinline)) void fn_0090f685(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f685 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f685u; recomp_jump(c, 0x90f688u); return;
}
__attribute__((noinline)) void fn_0090f688(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f688 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f68b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f68d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f68f PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f691 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f696u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f691u; recomp_jump(c, 0x90f696u); return;
}
__attribute__((noinline)) void fn_0090f696(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f696 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f699 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f69bu; recomp_jump(c, 0x90f6a5u); return; }  /* 0090f69b JNE 0x90f6a5 */
    c->eip = 0x90f69bu; recomp_jump(c, 0x90f69du); return;
}
__attribute__((noinline)) void fn_0090f69d(X86 *RECOMP_CTX c) {
    {   /* 0090f69d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f6a2u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f69du; recomp_jump(c, 0x90f6a2u); return;
}
__attribute__((noinline)) void fn_0090f6a2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f6a2 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f6a2u; recomp_jump(c, 0x90f6a5u); return;
}
__attribute__((noinline)) void fn_0090f6a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f6a5 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f6a8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f6aa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f6ac PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f6ae CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f6b3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f6aeu; recomp_jump(c, 0x90f6b3u); return;
}
__attribute__((noinline)) void fn_0090f6b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f6b3 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f6b6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f6b8u; recomp_jump(c, 0x90f6c2u); return; }  /* 0090f6b8 JNE 0x90f6c2 */
    c->eip = 0x90f6b8u; recomp_jump(c, 0x90f6bau); return;
}
__attribute__((noinline)) void fn_0090f6ba(X86 *RECOMP_CTX c) {
    {   /* 0090f6ba CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f6bfu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f6bau; recomp_jump(c, 0x90f6bfu); return;
}
__attribute__((noinline)) void fn_0090f6bf(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f6bf MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f6bfu; recomp_jump(c, 0x90f6c2u); return;
}
__attribute__((noinline)) void fn_0090f6c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f6c2 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f6c5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f6c7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f6c9 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f6cb CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f6d0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f6cbu; recomp_jump(c, 0x90f6d0u); return;
}
__attribute__((noinline)) void fn_0090f6d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f6d0 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f6d3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f6d5u; recomp_jump(c, 0x90f6dfu); return; }  /* 0090f6d5 JNE 0x90f6df */
    c->eip = 0x90f6d5u; recomp_jump(c, 0x90f6d7u); return;
}
__attribute__((noinline)) void fn_0090f6d7(X86 *RECOMP_CTX c) {
    {   /* 0090f6d7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f6dcu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f6d7u; recomp_jump(c, 0x90f6dcu); return;
}
__attribute__((noinline)) void fn_0090f6dc(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f6dc MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f6dcu; recomp_jump(c, 0x90f6dfu); return;
}
__attribute__((noinline)) void fn_0090f6df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f6df MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f6e2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f6e4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f6e6 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f6e8 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f6edu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f6e8u; recomp_jump(c, 0x90f6edu); return;
}
__attribute__((noinline)) void fn_0090f6ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f6ed MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f6f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f6f2u; recomp_jump(c, 0x90f6fcu); return; }  /* 0090f6f2 JNE 0x90f6fc */
    c->eip = 0x90f6f2u; recomp_jump(c, 0x90f6f4u); return;
}
__attribute__((noinline)) void fn_0090f6f4(X86 *RECOMP_CTX c) {
    {   /* 0090f6f4 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f6f9u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f6f4u; recomp_jump(c, 0x90f6f9u); return;
}
__attribute__((noinline)) void fn_0090f6f9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f6f9 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f6f9u; recomp_jump(c, 0x90f6fcu); return;
}
__attribute__((noinline)) void fn_0090f6fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f6fc MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f6ff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f701 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f703 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f705 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f70au);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90f705u; recomp_jump(c, 0x90f70au); return;
}
__attribute__((noinline)) void fn_0090f70a(X86 *RECOMP_CTX c) {
    c->r[5] = 0x7b0f8u;  /* 0090f70a MOV EBP,0x7b0f8 */
    {   /* 0090f70f PUSH 0xb5394c */
        uint32_t v_ = 0xb5394cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0090f714 LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb501dcu, (uint32_t)(c->r[5]));  /* 0090f718 MOV dword ptr [0xb501dc],EBP */
    wr32(0xb50864u, (uint32_t)(0x13cu));  /* 0090f71e MOV dword ptr [0xb50864],0x13c */
    {   /* 0090f728 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f72du);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x90f728u; recomp_jump(c, 0x90f72du); return;
}
__attribute__((noinline)) void fn_0090f72d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0090f72d MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0090f731 CMP dword ptr [ESI + 0x18],0x7 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x90f735u; recomp_jump(c, 0x90f9ccu); return; }  /* 0090f735 JAE 0x90f9cc */
    c->eip = 0x90f735u; recomp_jump(c, 0x90f73bu); return;
}
__attribute__((noinline)) void fn_0090f73b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0090f73b LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0090f73f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f740 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f745u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f740u; recomp_jump(c, 0x90f745u); return;
}
__attribute__((noinline)) void fn_0090f745(X86 *RECOMP_CTX c) {
    {   /* 0090f745 ADD ESP,0x4 */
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
    {   /* 0090f748 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f749 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6bu));  /* 0090f74d MOV byte ptr [ESP + 0x2c],0x6b */
    {   /* 0090f752 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f757u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f752u; recomp_jump(c, 0x90f757u); return;
}
__attribute__((noinline)) void fn_0090f757(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f757 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f75b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f75d MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f762u; recomp_jump(c, 0x90f77au); return; }  /* 0090f762 JE 0x90f77a */
    c->eip = 0x90f762u; recomp_jump(c, 0x90f764u); return;
}
__attribute__((noinline)) void fn_0090f764(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f764 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f767 MOV ECX,EAX */
    {   /* 0090f769 ADD EAX,0x5c */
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
    {   /* 0090f76c DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f76d MOV EDX,EDI */
    {   /* 0090f76f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f771 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f773u; recomp_jump(c, 0x90f77au); return; }  /* 0090f773 JNE 0x90f77a */
    c->eip = 0x90f773u; recomp_jump(c, 0x90f775u); return;
}
__attribute__((noinline)) void fn_0090f775(X86 *RECOMP_CTX c) {
    {   /* 0090f775 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f77au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f775u; recomp_jump(c, 0x90f77au); return;
}
__attribute__((noinline)) void fn_0090f77a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f77a MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f77e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f780 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f782 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f784 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f785 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f78au);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f785u; recomp_jump(c, 0x90f78au); return;
}
__attribute__((noinline)) void fn_0090f78a(X86 *RECOMP_CTX c) {
    {   /* 0090f78a ADD ESP,0x10 */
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
    {   /* 0090f78d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f78e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f790 MOV ECX,ESI */
    {   /* 0090f792 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f797u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f792u; recomp_jump(c, 0x90f797u); return;
}
__attribute__((noinline)) void fn_0090f797(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0090f797 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0090f79b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f79c CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f7a1u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f79cu; recomp_jump(c, 0x90f7a1u); return;
}
__attribute__((noinline)) void fn_0090f7a1(X86 *RECOMP_CTX c) {
    {   /* 0090f7a1 ADD ESP,0x4 */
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
    {   /* 0090f7a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f7a5 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6cu));  /* 0090f7a9 MOV byte ptr [ESP + 0x2c],0x6c */
    {   /* 0090f7ae CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f7b3u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f7aeu; recomp_jump(c, 0x90f7b3u); return;
}
__attribute__((noinline)) void fn_0090f7b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f7b3 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f7b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f7b9 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f7beu; recomp_jump(c, 0x90f7d6u); return; }  /* 0090f7be JE 0x90f7d6 */
    c->eip = 0x90f7beu; recomp_jump(c, 0x90f7c0u); return;
}
__attribute__((noinline)) void fn_0090f7c0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f7c0 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f7c3 MOV ECX,EAX */
    {   /* 0090f7c5 ADD EAX,0x5c */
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
    {   /* 0090f7c8 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f7c9 MOV EDX,EDI */
    {   /* 0090f7cb TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f7cd MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f7cfu; recomp_jump(c, 0x90f7d6u); return; }  /* 0090f7cf JNE 0x90f7d6 */
    c->eip = 0x90f7cfu; recomp_jump(c, 0x90f7d1u); return;
}
__attribute__((noinline)) void fn_0090f7d1(X86 *RECOMP_CTX c) {
    {   /* 0090f7d1 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f7d6u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f7d1u; recomp_jump(c, 0x90f7d6u); return;
}
__attribute__((noinline)) void fn_0090f7d6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f7d6 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f7da PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f7dc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f7de PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f7e0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f7e1 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f7e6u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f7e1u; recomp_jump(c, 0x90f7e6u); return;
}
__attribute__((noinline)) void fn_0090f7e6(X86 *RECOMP_CTX c) {
    {   /* 0090f7e6 ADD ESP,0x10 */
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
    {   /* 0090f7e9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f7ea PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f7ec MOV ECX,ESI */
    {   /* 0090f7ee CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f7f3u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f7eeu; recomp_jump(c, 0x90f7f3u); return;
}
__attribute__((noinline)) void fn_0090f7f3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0090f7f3 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f7f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f7f8 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f7fdu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f7f8u; recomp_jump(c, 0x90f7fdu); return;
}
__attribute__((noinline)) void fn_0090f7fd(X86 *RECOMP_CTX c) {
    {   /* 0090f7fd ADD ESP,0x4 */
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
    {   /* 0090f800 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f801 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6du));  /* 0090f805 MOV byte ptr [ESP + 0x2c],0x6d */
    {   /* 0090f80a CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f80fu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f80au; recomp_jump(c, 0x90f80fu); return;
}
__attribute__((noinline)) void fn_0090f80f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f80f MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f813 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f815 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f81au; recomp_jump(c, 0x90f832u); return; }  /* 0090f81a JE 0x90f832 */
    c->eip = 0x90f81au; recomp_jump(c, 0x90f81cu); return;
}
__attribute__((noinline)) void fn_0090f81c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f81c MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f81f MOV ECX,EAX */
    {   /* 0090f821 ADD EAX,0x5c */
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
    {   /* 0090f824 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f825 MOV EDX,EDI */
    {   /* 0090f827 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f829 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f82bu; recomp_jump(c, 0x90f832u); return; }  /* 0090f82b JNE 0x90f832 */
    c->eip = 0x90f82bu; recomp_jump(c, 0x90f82du); return;
}
__attribute__((noinline)) void fn_0090f82d(X86 *RECOMP_CTX c) {
    {   /* 0090f82d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f832u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f82du; recomp_jump(c, 0x90f832u); return;
}
__attribute__((noinline)) void fn_0090f832(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f832 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f836 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f838 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f83a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f83c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f83d CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f842u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f83du; recomp_jump(c, 0x90f842u); return;
}
__attribute__((noinline)) void fn_0090f842(X86 *RECOMP_CTX c) {
    {   /* 0090f842 ADD ESP,0x10 */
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
    {   /* 0090f845 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f846 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f848 MOV ECX,ESI */
    {   /* 0090f84a CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f84fu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f84au; recomp_jump(c, 0x90f84fu); return;
}
__attribute__((noinline)) void fn_0090f84f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0090f84f LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0090f853 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f854 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f859u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f854u; recomp_jump(c, 0x90f859u); return;
}
__attribute__((noinline)) void fn_0090f859(X86 *RECOMP_CTX c) {
    {   /* 0090f859 ADD ESP,0x4 */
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
    {   /* 0090f85c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f85d LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6eu));  /* 0090f861 MOV byte ptr [ESP + 0x2c],0x6e */
    {   /* 0090f866 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f86bu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f866u; recomp_jump(c, 0x90f86bu); return;
}
__attribute__((noinline)) void fn_0090f86b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f86b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f86f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f871 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f876u; recomp_jump(c, 0x90f88eu); return; }  /* 0090f876 JE 0x90f88e */
    c->eip = 0x90f876u; recomp_jump(c, 0x90f878u); return;
}
__attribute__((noinline)) void fn_0090f878(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f878 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f87b MOV ECX,EAX */
    {   /* 0090f87d ADD EAX,0x5c */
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
    {   /* 0090f880 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f881 MOV EDX,EDI */
    {   /* 0090f883 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f885 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f887u; recomp_jump(c, 0x90f88eu); return; }  /* 0090f887 JNE 0x90f88e */
    c->eip = 0x90f887u; recomp_jump(c, 0x90f889u); return;
}
__attribute__((noinline)) void fn_0090f889(X86 *RECOMP_CTX c) {
    {   /* 0090f889 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f88eu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f889u; recomp_jump(c, 0x90f88eu); return;
}
__attribute__((noinline)) void fn_0090f88e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f88e MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f892 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f894 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f896 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f898 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f899 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f89eu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f899u; recomp_jump(c, 0x90f89eu); return;
}
__attribute__((noinline)) void fn_0090f89e(X86 *RECOMP_CTX c) {
    {   /* 0090f89e ADD ESP,0x10 */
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
    {   /* 0090f8a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f8a2 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f8a4 MOV ECX,ESI */
    {   /* 0090f8a6 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f8abu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f8a6u; recomp_jump(c, 0x90f8abu); return;
}
__attribute__((noinline)) void fn_0090f8ab(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0090f8ab LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0090f8af PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f8b0 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f8b5u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f8b0u; recomp_jump(c, 0x90f8b5u); return;
}
__attribute__((noinline)) void fn_0090f8b5(X86 *RECOMP_CTX c) {
    {   /* 0090f8b5 ADD ESP,0x4 */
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
    {   /* 0090f8b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f8b9 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6fu));  /* 0090f8bd MOV byte ptr [ESP + 0x2c],0x6f */
    {   /* 0090f8c2 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f8c7u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f8c2u; recomp_jump(c, 0x90f8c7u); return;
}
__attribute__((noinline)) void fn_0090f8c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f8c7 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f8cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f8cd MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f8d2u; recomp_jump(c, 0x90f8eau); return; }  /* 0090f8d2 JE 0x90f8ea */
    c->eip = 0x90f8d2u; recomp_jump(c, 0x90f8d4u); return;
}
__attribute__((noinline)) void fn_0090f8d4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f8d4 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f8d7 MOV ECX,EAX */
    {   /* 0090f8d9 ADD EAX,0x5c */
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
    {   /* 0090f8dc DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f8dd MOV EDX,EDI */
    {   /* 0090f8df TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f8e1 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f8e3u; recomp_jump(c, 0x90f8eau); return; }  /* 0090f8e3 JNE 0x90f8ea */
    c->eip = 0x90f8e3u; recomp_jump(c, 0x90f8e5u); return;
}
__attribute__((noinline)) void fn_0090f8e5(X86 *RECOMP_CTX c) {
    {   /* 0090f8e5 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f8eau);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f8e5u; recomp_jump(c, 0x90f8eau); return;
}
__attribute__((noinline)) void fn_0090f8ea(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f8ea MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f8ee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f8f0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f8f2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f8f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f8f5 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f8fau);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f8f5u; recomp_jump(c, 0x90f8fau); return;
}
__attribute__((noinline)) void fn_0090f8fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f420u);  /* 0090f8fa MOV EAX,dword ptr [0xb4f420] */
    {   /* 0090f8ff ADD ESP,0x10 */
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
    {   /* 0090f902 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0090f903 MOV ECX,EDI */
    {   /* 0090f905 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f90au);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x90f905u; recomp_jump(c, 0x90f90au); return;
}
__attribute__((noinline)) void fn_0090f90a(X86 *RECOMP_CTX c) {
    {   /* 0090f90a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f90b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f90d MOV ECX,ESI */
    {   /* 0090f90f CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f914u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f90fu; recomp_jump(c, 0x90f914u); return;
}
__attribute__((noinline)) void fn_0090f914(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0090f914 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0090f918 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f919 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f91eu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f919u; recomp_jump(c, 0x90f91eu); return;
}
__attribute__((noinline)) void fn_0090f91e(X86 *RECOMP_CTX c) {
    {   /* 0090f91e ADD ESP,0x4 */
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
    {   /* 0090f921 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f922 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x70u));  /* 0090f926 MOV byte ptr [ESP + 0x2c],0x70 */
    {   /* 0090f92b CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f930u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f92bu; recomp_jump(c, 0x90f930u); return;
}
__attribute__((noinline)) void fn_0090f930(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f930 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f934 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f936 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f93bu; recomp_jump(c, 0x90f953u); return; }  /* 0090f93b JE 0x90f953 */
    c->eip = 0x90f93bu; recomp_jump(c, 0x90f93du); return;
}
__attribute__((noinline)) void fn_0090f93d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f93d MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f940 MOV ECX,EAX */
    {   /* 0090f942 ADD EAX,0x5c */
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
    {   /* 0090f945 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f946 MOV EDX,EDI */
    {   /* 0090f948 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f94a MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f94cu; recomp_jump(c, 0x90f953u); return; }  /* 0090f94c JNE 0x90f953 */
    c->eip = 0x90f94cu; recomp_jump(c, 0x90f94eu); return;
}
__attribute__((noinline)) void fn_0090f94e(X86 *RECOMP_CTX c) {
    {   /* 0090f94e CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f953u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f94eu; recomp_jump(c, 0x90f953u); return;
}
__attribute__((noinline)) void fn_0090f953(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f953 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f957 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f959 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f95b PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f95d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f95e CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f963u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f95eu; recomp_jump(c, 0x90f963u); return;
}
__attribute__((noinline)) void fn_0090f963(X86 *RECOMP_CTX c) {
    {   /* 0090f963 ADD ESP,0x10 */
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
    {   /* 0090f966 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f967 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f969 MOV ECX,ESI */
    {   /* 0090f96b CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f970u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f96bu; recomp_jump(c, 0x90f970u); return;
}
__attribute__((noinline)) void fn_0090f970(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0090f970 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0090f974 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f975 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f97au);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90f975u; recomp_jump(c, 0x90f97au); return;
}
__attribute__((noinline)) void fn_0090f97a(X86 *RECOMP_CTX c) {
    {   /* 0090f97a ADD ESP,0x4 */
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
    {   /* 0090f97d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0090f97e LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x71u));  /* 0090f982 MOV byte ptr [ESP + 0x2c],0x71 */
    {   /* 0090f987 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f98cu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x90f987u; recomp_jump(c, 0x90f98cu); return;
}
__attribute__((noinline)) void fn_0090f98c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090f98c MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090f990 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090f992 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90f997u; recomp_jump(c, 0x90f9afu); return; }  /* 0090f997 JE 0x90f9af */
    c->eip = 0x90f997u; recomp_jump(c, 0x90f999u); return;
}
__attribute__((noinline)) void fn_0090f999(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0090f999 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090f99c MOV ECX,EAX */
    {   /* 0090f99e ADD EAX,0x5c */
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
    {   /* 0090f9a1 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0090f9a2 MOV EDX,EDI */
    {   /* 0090f9a4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0090f9a6 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x90f9a8u; recomp_jump(c, 0x90f9afu); return; }  /* 0090f9a8 JNE 0x90f9af */
    c->eip = 0x90f9a8u; recomp_jump(c, 0x90f9aau); return;
}
__attribute__((noinline)) void fn_0090f9aa(X86 *RECOMP_CTX c) {
    {   /* 0090f9aa CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f9afu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90f9aau; recomp_jump(c, 0x90f9afu); return;
}
__attribute__((noinline)) void fn_0090f9af(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0090f9af MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0090f9b3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f9b5 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f9b7 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f9b9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f9ba CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f9bfu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90f9bau; recomp_jump(c, 0x90f9bfu); return;
}
__attribute__((noinline)) void fn_0090f9bf(X86 *RECOMP_CTX c) {
    {   /* 0090f9bf ADD ESP,0x10 */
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
    {   /* 0090f9c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f9c3 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f9c5 MOV ECX,ESI */
    {   /* 0090f9c7 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f9ccu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90f9c7u; recomp_jump(c, 0x90f9ccu); return;
}
__attribute__((noinline)) void fn_0090f9cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xf8u));  /* 0090f9cc MOV EAX,dword ptr [EBX + 0xf8] */
    {   /* 0090f9d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f9d3 MOV ECX,ESI */
    {   /* 0090f9d5 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f9dau);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x90f9d5u; recomp_jump(c, 0x90f9dau); return;
}
__attribute__((noinline)) void fn_0090f9da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x178u));  /* 0090f9da MOV EAX,dword ptr [EBX + 0x178] */
    {   /* 0090f9e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090f9e1 MOV ECX,ESI */
    {   /* 0090f9e3 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f9e8u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x90f9e3u; recomp_jump(c, 0x90f9e8u); return;
}
__attribute__((noinline)) void fn_0090f9e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090f9e8 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090f9eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90f9edu; recomp_jump(c, 0x90f9f7u); return; }  /* 0090f9ed JNE 0x90f9f7 */
    c->eip = 0x90f9edu; recomp_jump(c, 0x90f9efu); return;
}
__attribute__((noinline)) void fn_0090f9ef(X86 *RECOMP_CTX c) {
    {   /* 0090f9ef CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90f9f4u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90f9efu; recomp_jump(c, 0x90f9f4u); return;
}
__attribute__((noinline)) void fn_0090f9f4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090f9f4 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90f9f4u; recomp_jump(c, 0x90f9f7u); return;
}
__attribute__((noinline)) void fn_0090f9f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090f9f7 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090f9fa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f9fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090f9fe PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa00 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa05u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90fa00u; recomp_jump(c, 0x90fa05u); return;
}
__attribute__((noinline)) void fn_0090fa05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090fa05 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090fa08 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90fa0au; recomp_jump(c, 0x90fa14u); return; }  /* 0090fa0a JNE 0x90fa14 */
    c->eip = 0x90fa0au; recomp_jump(c, 0x90fa0cu); return;
}
__attribute__((noinline)) void fn_0090fa0c(X86 *RECOMP_CTX c) {
    {   /* 0090fa0c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa11u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90fa0cu; recomp_jump(c, 0x90fa11u); return;
}
__attribute__((noinline)) void fn_0090fa11(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090fa11 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90fa11u; recomp_jump(c, 0x90fa14u); return;
}
__attribute__((noinline)) void fn_0090fa14(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090fa14 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090fa17 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa1b PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa1d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa22u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90fa1du; recomp_jump(c, 0x90fa22u); return;
}
__attribute__((noinline)) void fn_0090fa22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090fa22 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090fa25 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90fa27u; recomp_jump(c, 0x90fa31u); return; }  /* 0090fa27 JNE 0x90fa31 */
    c->eip = 0x90fa27u; recomp_jump(c, 0x90fa29u); return;
}
__attribute__((noinline)) void fn_0090fa29(X86 *RECOMP_CTX c) {
    {   /* 0090fa29 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa2eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90fa29u; recomp_jump(c, 0x90fa2eu); return;
}
__attribute__((noinline)) void fn_0090fa2e(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090fa2e MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90fa2eu; recomp_jump(c, 0x90fa31u); return;
}
__attribute__((noinline)) void fn_0090fa31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090fa31 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090fa34 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa36 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa38 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa3a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa3fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90fa3au; recomp_jump(c, 0x90fa3fu); return;
}
__attribute__((noinline)) void fn_0090fa3f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090fa3f MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090fa42 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90fa44u; recomp_jump(c, 0x90fa4eu); return; }  /* 0090fa44 JNE 0x90fa4e */
    c->eip = 0x90fa44u; recomp_jump(c, 0x90fa46u); return;
}
__attribute__((noinline)) void fn_0090fa46(X86 *RECOMP_CTX c) {
    {   /* 0090fa46 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa4bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90fa46u; recomp_jump(c, 0x90fa4bu); return;
}
__attribute__((noinline)) void fn_0090fa4b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090fa4b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90fa4bu; recomp_jump(c, 0x90fa4eu); return;
}
__attribute__((noinline)) void fn_0090fa4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090fa4e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090fa51 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa53 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa55 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa57 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa5cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90fa57u; recomp_jump(c, 0x90fa5cu); return;
}
__attribute__((noinline)) void fn_0090fa5c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090fa5c MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090fa5f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90fa61u; recomp_jump(c, 0x90fa6bu); return; }  /* 0090fa61 JNE 0x90fa6b */
    c->eip = 0x90fa61u; recomp_jump(c, 0x90fa63u); return;
}
__attribute__((noinline)) void fn_0090fa63(X86 *RECOMP_CTX c) {
    {   /* 0090fa63 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa68u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90fa63u; recomp_jump(c, 0x90fa68u); return;
}
__attribute__((noinline)) void fn_0090fa68(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090fa68 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90fa68u; recomp_jump(c, 0x90fa6bu); return;
}
__attribute__((noinline)) void fn_0090fa6b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090fa6b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090fa6e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa70 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa72 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa74 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa79u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90fa74u; recomp_jump(c, 0x90fa79u); return;
}
__attribute__((noinline)) void fn_0090fa79(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090fa79 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090fa7c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90fa7eu; recomp_jump(c, 0x90fa88u); return; }  /* 0090fa7e JNE 0x90fa88 */
    c->eip = 0x90fa7eu; recomp_jump(c, 0x90fa80u); return;
}
__attribute__((noinline)) void fn_0090fa80(X86 *RECOMP_CTX c) {
    {   /* 0090fa80 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa85u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90fa80u; recomp_jump(c, 0x90fa85u); return;
}
__attribute__((noinline)) void fn_0090fa85(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090fa85 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90fa85u; recomp_jump(c, 0x90fa88u); return;
}
__attribute__((noinline)) void fn_0090fa88(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090fa88 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090fa8b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa8d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa8f PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fa91 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fa96u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90fa91u; recomp_jump(c, 0x90fa96u); return;
}
__attribute__((noinline)) void fn_0090fa96(X86 *RECOMP_CTX c) {
    {   /* 0090fa96 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb501e4u, (uint32_t)(c->r[5]));  /* 0090fa98 MOV dword ptr [0xb501e4],EBP */
    {   /* 0090fa9e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(0xb5086cu, (uint32_t)(0x1bcu));  /* 0090fa9f MOV dword ptr [0xb5086c],0x1bc */
    wr8((c->r[4] + 0x24u), (uint8_t)(0x0u));  /* 0090faa9 MOV byte ptr [ESP + 0x24],0x0 */
    {   /* 0090faae POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x90faafu; recomp_jump(c, 0x90fabdu); return; }  /* 0090faaf JE 0x90fabd */
    c->eip = 0x90faafu; recomp_jump(c, 0x90fab1u); return;
}
__attribute__((noinline)) void fn_0090fab1(X86 *RECOMP_CTX c) {
    {   /* 0090fab1 DEC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x90fab4u; recomp_jump(c, 0x90fabdu); return; }  /* 0090fab4 JNE 0x90fabd */
    c->eip = 0x90fab4u; recomp_jump(c, 0x90fab6u); return;
}
__attribute__((noinline)) void fn_0090fab6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0090fab6 MOV ECX,EDI */
    {   /* 0090fab8 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fabdu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fab8u; recomp_jump(c, 0x90fabdu); return;
}
__attribute__((noinline)) void fn_0090fabd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0090fabd MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 0090fac0 DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0090fac1 MOV dword ptr [ESP + 0x20],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 0090fac9 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x90faccu; recomp_jump(c, 0x90fad5u); return; }  /* 0090facc JNE 0x90fad5 */
    c->eip = 0x90faccu; recomp_jump(c, 0x90faceu); return;
}
__attribute__((noinline)) void fn_0090face(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0090face MOV ECX,ESI */
    {   /* 0090fad0 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fad5u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x90fad0u; recomp_jump(c, 0x90fad5u); return;
}
__attribute__((noinline)) void fn_0090fad5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0090fad5 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0090fad9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0090fada POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0090fadb MOV dword ptr FS:[0x0],ECX */
    {   /* 0090fae2 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0090fae5 RET */
}
__attribute__((noinline)) void fn_0090faf0(X86 *RECOMP_CTX c) {
    {   /* 0090faf0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090faf2 PUSH 0x9950f0 */
        uint32_t v_ = 0x9950f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0090faf7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0090fafd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0090fafe MOV dword ptr FS:[0x0],ESP */
    {   /* 0090fb05 SUB ESP,0x10 */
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
    {   /* 0090fb08 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fb09 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0090fb0b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0090fb0c MOV dword ptr [ESP + 0xc],ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0090fb10 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0090fb14 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 0090fb16 MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 0090fb1a MOV dword ptr [ESP + 0x8],EDI */
    c->r[0] = rd32(0xb53950u);  /* 0090fb1e MOV EAX,dword ptr [0xb53950] */
    {   /* 0090fb23 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 0090fb25 MOV byte ptr [ESP + 0x20],0x1 */
    if (c->eflags_zf) { c->eip = 0x90fb2au; recomp_jump(c, 0x90fb39u); return; }  /* 0090fb2a JE 0x90fb39 */
    c->eip = 0x90fb2au; recomp_jump(c, 0x90fb2cu); return;
}
__attribute__((noinline)) void fn_0090fb2c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0090fb2c MOV ESI,EAX */
    {   /* 0090fb2e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0090fb30 MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x90fb34u; recomp_jump(c, 0x90fb39u); return; }  /* 0090fb34 JE 0x90fb39 */
    c->eip = 0x90fb34u; recomp_jump(c, 0x90fb36u); return;
}
__attribute__((noinline)) void fn_0090fb36(X86 *RECOMP_CTX c) {
    {   /* 0090fb36 INC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    c->eip = 0x90fb36u; recomp_jump(c, 0x90fb39u); return;
}
__attribute__((noinline)) void fn_0090fb39(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0090fb39 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0090fb3c CMP EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0090fb3f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fb40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x90fb41u; recomp_jump(c, 0x90ff06u); return; }  /* 0090fb41 JAE 0x90ff06 */
    c->eip = 0x90fb41u; recomp_jump(c, 0x90fb47u); return;
}
__attribute__((noinline)) void fn_0090fb47(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0090fb47 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fb4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fb4c CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fb51u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90fb4cu; recomp_jump(c, 0x90fb51u); return;
}
__attribute__((noinline)) void fn_0090fb51(X86 *RECOMP_CTX c) {
    {   /* 0090fb51 ADD ESP,0x4 */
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
    c->r[0] = rd32(c->r[0]);  /* 0090fb54 MOV EAX,dword ptr [EAX] */
    {   /* 0090fb56 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90fb58u; recomp_jump(c, 0x90fb67u); return; }  /* 0090fb58 JE 0x90fb67 */
    c->eip = 0x90fb58u; recomp_jump(c, 0x90fb5au); return;
}
__attribute__((noinline)) void fn_0090fb5a(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0090fb5a MOV EDI,EAX */
    c->r[0] = rd32((c->r[7] + 0x5cu));  /* 0090fb5c MOV EAX,dword ptr [EDI + 0x5c] */
    {   /* 0090fb5f INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0090fb60 MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[7] + 0x5cu), (uint32_t)(c->r[0]));  /* 0090fb64 MOV dword ptr [EDI + 0x5c],EAX */
    c->eip = 0x90fb64u; recomp_jump(c, 0x90fb67u); return;
}
__attribute__((noinline)) void fn_0090fb67(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090fb67 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fb6b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090fb6d MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90fb72u; recomp_jump(c, 0x90fb8au); return; }  /* 0090fb72 JE 0x90fb8a */
    c->eip = 0x90fb72u; recomp_jump(c, 0x90fb74u); return;
}
__attribute__((noinline)) void fn_0090fb74(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0090fb74 MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090fb77 MOV ECX,EAX */
    {   /* 0090fb79 ADD EAX,0x5c */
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
    {   /* 0090fb7c DEC EBX */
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
    c->r[2] = c->r[3];  /* 0090fb7d MOV EDX,EBX */
    {   /* 0090fb7f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0090fb81 MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x90fb83u; recomp_jump(c, 0x90fb8au); return; }  /* 0090fb83 JNE 0x90fb8a */
    c->eip = 0x90fb83u; recomp_jump(c, 0x90fb85u); return;
}
__attribute__((noinline)) void fn_0090fb85(X86 *RECOMP_CTX c) {
    {   /* 0090fb85 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fb8au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fb85u; recomp_jump(c, 0x90fb8au); return;
}
__attribute__((noinline)) void fn_0090fb8a(X86 *RECOMP_CTX c) {
    {   /* 0090fb8a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fb8c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fb8e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fb90 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fb91 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fb96u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90fb91u; recomp_jump(c, 0x90fb96u); return;
}
__attribute__((noinline)) void fn_0090fb96(X86 *RECOMP_CTX c) {
    {   /* 0090fb96 ADD ESP,0x10 */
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
    {   /* 0090fb99 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fb9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090fb9c MOV ECX,ESI */
    {   /* 0090fb9e CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fba3u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90fb9eu; recomp_jump(c, 0x90fba3u); return;
}
__attribute__((noinline)) void fn_0090fba3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0090fba3 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0090fba7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fba8 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fbadu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90fba8u; recomp_jump(c, 0x90fbadu); return;
}
__attribute__((noinline)) void fn_0090fbad(X86 *RECOMP_CTX c) {
    {   /* 0090fbad ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 0090fbb0 MOV EBP,EAX */
    {   /* 0090fbb2 CMP EDI,dword ptr [EBP] */
        uint32_t a_ = c->r[7], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x3u));  /* 0090fbb5 MOV byte ptr [ESP + 0x28],0x3 */
    if (c->eflags_zf) { c->eip = 0x90fbbau; recomp_jump(c, 0x90fbdau); return; }  /* 0090fbba JE 0x90fbda */
    c->eip = 0x90fbbau; recomp_jump(c, 0x90fbbcu); return;
}
__attribute__((noinline)) void fn_0090fbbc(X86 *RECOMP_CTX c) {
    {   /* 0090fbbc TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90fbbeu; recomp_jump(c, 0x90fbccu); return; }  /* 0090fbbe JE 0x90fbcc */
    c->eip = 0x90fbbeu; recomp_jump(c, 0x90fbc0u); return;
}
__attribute__((noinline)) void fn_0090fbc0(X86 *RECOMP_CTX c) {
    {   /* 0090fbc0 DEC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x90fbc3u; recomp_jump(c, 0x90fbccu); return; }  /* 0090fbc3 JNE 0x90fbcc */
    c->eip = 0x90fbc3u; recomp_jump(c, 0x90fbc5u); return;
}
__attribute__((noinline)) void fn_0090fbc5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0090fbc5 MOV ECX,EDI */
    {   /* 0090fbc7 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fbccu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fbc7u; recomp_jump(c, 0x90fbccu); return;
}
__attribute__((noinline)) void fn_0090fbcc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0090fbcc MOV EDI,dword ptr [EBP] */
    {   /* 0090fbcf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0090fbd1 MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x90fbd5u; recomp_jump(c, 0x90fbdau); return; }  /* 0090fbd5 JE 0x90fbda */
    c->eip = 0x90fbd5u; recomp_jump(c, 0x90fbd7u); return;
}
__attribute__((noinline)) void fn_0090fbd7(X86 *RECOMP_CTX c) {
    {   /* 0090fbd7 INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x90fbd7u; recomp_jump(c, 0x90fbdau); return;
}
__attribute__((noinline)) void fn_0090fbda(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090fbda MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fbde TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090fbe0 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90fbe5u; recomp_jump(c, 0x90fbfdu); return; }  /* 0090fbe5 JE 0x90fbfd */
    c->eip = 0x90fbe5u; recomp_jump(c, 0x90fbe7u); return;
}
__attribute__((noinline)) void fn_0090fbe7(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0090fbe7 MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090fbea MOV ECX,EAX */
    {   /* 0090fbec ADD EAX,0x5c */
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
    {   /* 0090fbef DEC EBX */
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
    c->r[2] = c->r[3];  /* 0090fbf0 MOV EDX,EBX */
    {   /* 0090fbf2 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0090fbf4 MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x90fbf6u; recomp_jump(c, 0x90fbfdu); return; }  /* 0090fbf6 JNE 0x90fbfd */
    c->eip = 0x90fbf6u; recomp_jump(c, 0x90fbf8u); return;
}
__attribute__((noinline)) void fn_0090fbf8(X86 *RECOMP_CTX c) {
    {   /* 0090fbf8 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fbfdu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fbf8u; recomp_jump(c, 0x90fbfdu); return;
}
__attribute__((noinline)) void fn_0090fbfd(X86 *RECOMP_CTX c) {
    {   /* 0090fbfd PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fbff PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc01 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc03 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc04 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fc09u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90fc04u; recomp_jump(c, 0x90fc09u); return;
}
__attribute__((noinline)) void fn_0090fc09(X86 *RECOMP_CTX c) {
    {   /* 0090fc09 ADD ESP,0x10 */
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
    {   /* 0090fc0c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc0d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090fc0f MOV ECX,ESI */
    {   /* 0090fc11 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fc16u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90fc11u; recomp_jump(c, 0x90fc16u); return;
}
__attribute__((noinline)) void fn_0090fc16(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0090fc16 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0090fc1a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc1b CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fc20u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90fc1bu; recomp_jump(c, 0x90fc20u); return;
}
__attribute__((noinline)) void fn_0090fc20(X86 *RECOMP_CTX c) {
    {   /* 0090fc20 ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 0090fc23 MOV EBP,EAX */
    {   /* 0090fc25 CMP EDI,dword ptr [EBP] */
        uint32_t a_ = c->r[7], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x4u));  /* 0090fc28 MOV byte ptr [ESP + 0x28],0x4 */
    if (c->eflags_zf) { c->eip = 0x90fc2du; recomp_jump(c, 0x90fc4du); return; }  /* 0090fc2d JE 0x90fc4d */
    c->eip = 0x90fc2du; recomp_jump(c, 0x90fc2fu); return;
}
__attribute__((noinline)) void fn_0090fc2f(X86 *RECOMP_CTX c) {
    {   /* 0090fc2f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90fc31u; recomp_jump(c, 0x90fc3fu); return; }  /* 0090fc31 JE 0x90fc3f */
    c->eip = 0x90fc31u; recomp_jump(c, 0x90fc33u); return;
}
__attribute__((noinline)) void fn_0090fc33(X86 *RECOMP_CTX c) {
    {   /* 0090fc33 DEC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x90fc36u; recomp_jump(c, 0x90fc3fu); return; }  /* 0090fc36 JNE 0x90fc3f */
    c->eip = 0x90fc36u; recomp_jump(c, 0x90fc38u); return;
}
__attribute__((noinline)) void fn_0090fc38(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0090fc38 MOV ECX,EDI */
    {   /* 0090fc3a CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fc3fu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fc3au; recomp_jump(c, 0x90fc3fu); return;
}
__attribute__((noinline)) void fn_0090fc3f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0090fc3f MOV EDI,dword ptr [EBP] */
    {   /* 0090fc42 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0090fc44 MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x90fc48u; recomp_jump(c, 0x90fc4du); return; }  /* 0090fc48 JE 0x90fc4d */
    c->eip = 0x90fc48u; recomp_jump(c, 0x90fc4au); return;
}
__attribute__((noinline)) void fn_0090fc4a(X86 *RECOMP_CTX c) {
    {   /* 0090fc4a INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x90fc4au; recomp_jump(c, 0x90fc4du); return;
}
__attribute__((noinline)) void fn_0090fc4d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090fc4d MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fc51 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090fc53 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90fc58u; recomp_jump(c, 0x90fc70u); return; }  /* 0090fc58 JE 0x90fc70 */
    c->eip = 0x90fc58u; recomp_jump(c, 0x90fc5au); return;
}
__attribute__((noinline)) void fn_0090fc5a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0090fc5a MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090fc5d MOV ECX,EAX */
    {   /* 0090fc5f ADD EAX,0x5c */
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
    {   /* 0090fc62 DEC EBX */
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
    c->r[2] = c->r[3];  /* 0090fc63 MOV EDX,EBX */
    {   /* 0090fc65 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0090fc67 MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x90fc69u; recomp_jump(c, 0x90fc70u); return; }  /* 0090fc69 JNE 0x90fc70 */
    c->eip = 0x90fc69u; recomp_jump(c, 0x90fc6bu); return;
}
__attribute__((noinline)) void fn_0090fc6b(X86 *RECOMP_CTX c) {
    {   /* 0090fc6b CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fc70u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fc6bu; recomp_jump(c, 0x90fc70u); return;
}
__attribute__((noinline)) void fn_0090fc70(X86 *RECOMP_CTX c) {
    {   /* 0090fc70 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc72 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc74 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc76 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc77 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fc7cu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90fc77u; recomp_jump(c, 0x90fc7cu); return;
}
__attribute__((noinline)) void fn_0090fc7c(X86 *RECOMP_CTX c) {
    {   /* 0090fc7c ADD ESP,0x10 */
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
    {   /* 0090fc7f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc80 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090fc82 MOV ECX,ESI */
    {   /* 0090fc84 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fc89u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90fc84u; recomp_jump(c, 0x90fc89u); return;
}
__attribute__((noinline)) void fn_0090fc89(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0090fc89 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fc8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fc8e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fc93u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90fc8eu; recomp_jump(c, 0x90fc93u); return;
}
__attribute__((noinline)) void fn_0090fc93(X86 *RECOMP_CTX c) {
    {   /* 0090fc93 ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 0090fc96 MOV EBP,EAX */
    {   /* 0090fc98 CMP EDI,dword ptr [EBP] */
        uint32_t a_ = c->r[7], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x5u));  /* 0090fc9b MOV byte ptr [ESP + 0x28],0x5 */
    if (c->eflags_zf) { c->eip = 0x90fca0u; recomp_jump(c, 0x90fcc0u); return; }  /* 0090fca0 JE 0x90fcc0 */
    c->eip = 0x90fca0u; recomp_jump(c, 0x90fca2u); return;
}
__attribute__((noinline)) void fn_0090fca2(X86 *RECOMP_CTX c) {
    {   /* 0090fca2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90fca4u; recomp_jump(c, 0x90fcb2u); return; }  /* 0090fca4 JE 0x90fcb2 */
    c->eip = 0x90fca4u; recomp_jump(c, 0x90fca6u); return;
}
__attribute__((noinline)) void fn_0090fca6(X86 *RECOMP_CTX c) {
    {   /* 0090fca6 DEC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x90fca9u; recomp_jump(c, 0x90fcb2u); return; }  /* 0090fca9 JNE 0x90fcb2 */
    c->eip = 0x90fca9u; recomp_jump(c, 0x90fcabu); return;
}
__attribute__((noinline)) void fn_0090fcab(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0090fcab MOV ECX,EDI */
    {   /* 0090fcad CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fcb2u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fcadu; recomp_jump(c, 0x90fcb2u); return;
}
__attribute__((noinline)) void fn_0090fcb2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0090fcb2 MOV EDI,dword ptr [EBP] */
    {   /* 0090fcb5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0090fcb7 MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x90fcbbu; recomp_jump(c, 0x90fcc0u); return; }  /* 0090fcbb JE 0x90fcc0 */
    c->eip = 0x90fcbbu; recomp_jump(c, 0x90fcbdu); return;
}
__attribute__((noinline)) void fn_0090fcbd(X86 *RECOMP_CTX c) {
    {   /* 0090fcbd INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x90fcbdu; recomp_jump(c, 0x90fcc0u); return;
}
__attribute__((noinline)) void fn_0090fcc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090fcc0 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fcc4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090fcc6 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90fccbu; recomp_jump(c, 0x90fce3u); return; }  /* 0090fccb JE 0x90fce3 */
    c->eip = 0x90fccbu; recomp_jump(c, 0x90fccdu); return;
}
__attribute__((noinline)) void fn_0090fccd(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0090fccd MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090fcd0 MOV ECX,EAX */
    {   /* 0090fcd2 ADD EAX,0x5c */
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
    {   /* 0090fcd5 DEC EBX */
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
    c->r[2] = c->r[3];  /* 0090fcd6 MOV EDX,EBX */
    {   /* 0090fcd8 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0090fcda MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x90fcdcu; recomp_jump(c, 0x90fce3u); return; }  /* 0090fcdc JNE 0x90fce3 */
    c->eip = 0x90fcdcu; recomp_jump(c, 0x90fcdeu); return;
}
__attribute__((noinline)) void fn_0090fcde(X86 *RECOMP_CTX c) {
    {   /* 0090fcde CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fce3u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fcdeu; recomp_jump(c, 0x90fce3u); return;
}
__attribute__((noinline)) void fn_0090fce3(X86 *RECOMP_CTX c) {
    {   /* 0090fce3 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fce5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fce7 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fce9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fcea CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fcefu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90fceau; recomp_jump(c, 0x90fcefu); return;
}
__attribute__((noinline)) void fn_0090fcef(X86 *RECOMP_CTX c) {
    {   /* 0090fcef ADD ESP,0x10 */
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
    {   /* 0090fcf2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fcf3 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090fcf5 MOV ECX,ESI */
    {   /* 0090fcf7 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fcfcu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90fcf7u; recomp_jump(c, 0x90fcfcu); return;
}
__attribute__((noinline)) void fn_0090fcfc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0090fcfc LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0090fd00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fd01 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fd06u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90fd01u; recomp_jump(c, 0x90fd06u); return;
}
__attribute__((noinline)) void fn_0090fd06(X86 *RECOMP_CTX c) {
    {   /* 0090fd06 ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 0090fd09 MOV EBP,EAX */
    {   /* 0090fd0b CMP EDI,dword ptr [EBP] */
        uint32_t a_ = c->r[7], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x6u));  /* 0090fd0e MOV byte ptr [ESP + 0x28],0x6 */
    if (c->eflags_zf) { c->eip = 0x90fd13u; recomp_jump(c, 0x90fd33u); return; }  /* 0090fd13 JE 0x90fd33 */
    c->eip = 0x90fd13u; recomp_jump(c, 0x90fd15u); return;
}
__attribute__((noinline)) void fn_0090fd15(X86 *RECOMP_CTX c) {
    {   /* 0090fd15 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90fd17u; recomp_jump(c, 0x90fd25u); return; }  /* 0090fd17 JE 0x90fd25 */
    c->eip = 0x90fd17u; recomp_jump(c, 0x90fd19u); return;
}
__attribute__((noinline)) void fn_0090fd19(X86 *RECOMP_CTX c) {
    {   /* 0090fd19 DEC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x90fd1cu; recomp_jump(c, 0x90fd25u); return; }  /* 0090fd1c JNE 0x90fd25 */
    c->eip = 0x90fd1cu; recomp_jump(c, 0x90fd1eu); return;
}
__attribute__((noinline)) void fn_0090fd1e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0090fd1e MOV ECX,EDI */
    {   /* 0090fd20 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fd25u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fd20u; recomp_jump(c, 0x90fd25u); return;
}
__attribute__((noinline)) void fn_0090fd25(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0090fd25 MOV EDI,dword ptr [EBP] */
    {   /* 0090fd28 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0090fd2a MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x90fd2eu; recomp_jump(c, 0x90fd33u); return; }  /* 0090fd2e JE 0x90fd33 */
    c->eip = 0x90fd2eu; recomp_jump(c, 0x90fd30u); return;
}
__attribute__((noinline)) void fn_0090fd30(X86 *RECOMP_CTX c) {
    {   /* 0090fd30 INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x90fd30u; recomp_jump(c, 0x90fd33u); return;
}
__attribute__((noinline)) void fn_0090fd33(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090fd33 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fd37 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090fd39 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90fd3eu; recomp_jump(c, 0x90fd56u); return; }  /* 0090fd3e JE 0x90fd56 */
    c->eip = 0x90fd3eu; recomp_jump(c, 0x90fd40u); return;
}
__attribute__((noinline)) void fn_0090fd40(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0090fd40 MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090fd43 MOV ECX,EAX */
    {   /* 0090fd45 ADD EAX,0x5c */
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
    {   /* 0090fd48 DEC EBX */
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
    c->r[2] = c->r[3];  /* 0090fd49 MOV EDX,EBX */
    {   /* 0090fd4b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0090fd4d MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x90fd4fu; recomp_jump(c, 0x90fd56u); return; }  /* 0090fd4f JNE 0x90fd56 */
    c->eip = 0x90fd4fu; recomp_jump(c, 0x90fd51u); return;
}
__attribute__((noinline)) void fn_0090fd51(X86 *RECOMP_CTX c) {
    {   /* 0090fd51 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fd56u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fd51u; recomp_jump(c, 0x90fd56u); return;
}
__attribute__((noinline)) void fn_0090fd56(X86 *RECOMP_CTX c) {
    {   /* 0090fd56 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fd58 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fd5a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fd5c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fd5d CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fd62u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90fd5du; recomp_jump(c, 0x90fd62u); return;
}
__attribute__((noinline)) void fn_0090fd62(X86 *RECOMP_CTX c) {
    {   /* 0090fd62 ADD ESP,0x10 */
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
    {   /* 0090fd65 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fd66 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090fd68 MOV ECX,ESI */
    {   /* 0090fd6a CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fd6fu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90fd6au; recomp_jump(c, 0x90fd6fu); return;
}
__attribute__((noinline)) void fn_0090fd6f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0090fd6f LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0090fd73 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fd74 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fd79u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90fd74u; recomp_jump(c, 0x90fd79u); return;
}
__attribute__((noinline)) void fn_0090fd79(X86 *RECOMP_CTX c) {
    {   /* 0090fd79 ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 0090fd7c MOV EBP,EAX */
    {   /* 0090fd7e CMP EDI,dword ptr [EBP] */
        uint32_t a_ = c->r[7], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x7u));  /* 0090fd81 MOV byte ptr [ESP + 0x28],0x7 */
    if (c->eflags_zf) { c->eip = 0x90fd86u; recomp_jump(c, 0x90fda6u); return; }  /* 0090fd86 JE 0x90fda6 */
    c->eip = 0x90fd86u; recomp_jump(c, 0x90fd88u); return;
}
__attribute__((noinline)) void fn_0090fd88(X86 *RECOMP_CTX c) {
    {   /* 0090fd88 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90fd8au; recomp_jump(c, 0x90fd98u); return; }  /* 0090fd8a JE 0x90fd98 */
    c->eip = 0x90fd8au; recomp_jump(c, 0x90fd8cu); return;
}
__attribute__((noinline)) void fn_0090fd8c(X86 *RECOMP_CTX c) {
    {   /* 0090fd8c DEC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x90fd8fu; recomp_jump(c, 0x90fd98u); return; }  /* 0090fd8f JNE 0x90fd98 */
    c->eip = 0x90fd8fu; recomp_jump(c, 0x90fd91u); return;
}
__attribute__((noinline)) void fn_0090fd91(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0090fd91 MOV ECX,EDI */
    {   /* 0090fd93 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fd98u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fd93u; recomp_jump(c, 0x90fd98u); return;
}
__attribute__((noinline)) void fn_0090fd98(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0090fd98 MOV EDI,dword ptr [EBP] */
    {   /* 0090fd9b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0090fd9d MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x90fda1u; recomp_jump(c, 0x90fda6u); return; }  /* 0090fda1 JE 0x90fda6 */
    c->eip = 0x90fda1u; recomp_jump(c, 0x90fda3u); return;
}
__attribute__((noinline)) void fn_0090fda3(X86 *RECOMP_CTX c) {
    {   /* 0090fda3 INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x90fda3u; recomp_jump(c, 0x90fda6u); return;
}
__attribute__((noinline)) void fn_0090fda6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090fda6 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fdaa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090fdac MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90fdb1u; recomp_jump(c, 0x90fdc9u); return; }  /* 0090fdb1 JE 0x90fdc9 */
    c->eip = 0x90fdb1u; recomp_jump(c, 0x90fdb3u); return;
}
__attribute__((noinline)) void fn_0090fdb3(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0090fdb3 MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090fdb6 MOV ECX,EAX */
    {   /* 0090fdb8 ADD EAX,0x5c */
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
    {   /* 0090fdbb DEC EBX */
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
    c->r[2] = c->r[3];  /* 0090fdbc MOV EDX,EBX */
    {   /* 0090fdbe TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0090fdc0 MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x90fdc2u; recomp_jump(c, 0x90fdc9u); return; }  /* 0090fdc2 JNE 0x90fdc9 */
    c->eip = 0x90fdc2u; recomp_jump(c, 0x90fdc4u); return;
}
__attribute__((noinline)) void fn_0090fdc4(X86 *RECOMP_CTX c) {
    {   /* 0090fdc4 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fdc9u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fdc4u; recomp_jump(c, 0x90fdc9u); return;
}
__attribute__((noinline)) void fn_0090fdc9(X86 *RECOMP_CTX c) {
    {   /* 0090fdc9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fdcb PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fdcd PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fdcf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fdd0 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fdd5u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90fdd0u; recomp_jump(c, 0x90fdd5u); return;
}
__attribute__((noinline)) void fn_0090fdd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f420u);  /* 0090fdd5 MOV EAX,dword ptr [0xb4f420] */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0090fdda MOV EBP,dword ptr [EDI + 0x4] */
    {   /* 0090fddd ADD ESP,0x10 */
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
    {   /* 0090fde0 CMP EBP,EAX */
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
    c->r[3] = c->r[0];  /* 0090fde2 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x90fde4u; recomp_jump(c, 0x90fe16u); return; }  /* 0090fde4 JE 0x90fe16 */
    c->eip = 0x90fde4u; recomp_jump(c, 0x90fde6u); return;
}
__attribute__((noinline)) void fn_0090fde6(X86 *RECOMP_CTX c) {
    {   /* 0090fde6 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90fde8u; recomp_jump(c, 0x90fe05u); return; }  /* 0090fde8 JE 0x90fe05 */
    c->eip = 0x90fde8u; recomp_jump(c, 0x90fdeau); return;
}
__attribute__((noinline)) void fn_0090fdea(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 0090fdea LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 0090fded PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fdee CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x90fdf4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x90fdeeu; recomp_jump(c, 0x90fdf4u); return;
}
__attribute__((noinline)) void fn_0090fdf4(X86 *RECOMP_CTX c) {
    {   /* 0090fdf4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90fdf6u; recomp_jump(c, 0x90fe05u); return; }  /* 0090fdf6 JNE 0x90fe05 */
    c->eip = 0x90fdf6u; recomp_jump(c, 0x90fdf8u); return;
}
__attribute__((noinline)) void fn_0090fdf8(X86 *RECOMP_CTX c) {
    {   /* 0090fdf8 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90fdfau; recomp_jump(c, 0x90fe05u); return; }  /* 0090fdfa JE 0x90fe05 */
    c->eip = 0x90fdfau; recomp_jump(c, 0x90fdfcu); return;
}
__attribute__((noinline)) void fn_0090fdfc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0090fdfc MOV EDX,dword ptr [EBP] */
    {   /* 0090fdff PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0090fe01 MOV ECX,EBP */
    {   /* 0090fe03 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x90fe05u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x90fe03u; recomp_jump(c, 0x90fe05u); return;
}
__attribute__((noinline)) void fn_0090fe05(X86 *RECOMP_CTX c) {
    {   /* 0090fe05 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 0090fe07 MOV dword ptr [EDI + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x90fe0au; recomp_jump(c, 0x90fe16u); return; }  /* 0090fe0a JE 0x90fe16 */
    c->eip = 0x90fe0au; recomp_jump(c, 0x90fe0cu); return;
}
__attribute__((noinline)) void fn_0090fe0c(X86 *RECOMP_CTX c) {
    {   /* 0090fe0c ADD EBX,0x4 */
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
    {   /* 0090fe0f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fe10 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x90fe16u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x90fe10u; recomp_jump(c, 0x90fe16u); return;
}
__attribute__((noinline)) void fn_0090fe16(X86 *RECOMP_CTX c) {
    {   /* 0090fe16 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fe17 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090fe19 MOV ECX,ESI */
    {   /* 0090fe1b CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fe20u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90fe1bu; recomp_jump(c, 0x90fe20u); return;
}
__attribute__((noinline)) void fn_0090fe20(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0090fe20 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fe24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fe25 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fe2au);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90fe25u; recomp_jump(c, 0x90fe2au); return;
}
__attribute__((noinline)) void fn_0090fe2a(X86 *RECOMP_CTX c) {
    {   /* 0090fe2a ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 0090fe2d MOV EBP,EAX */
    {   /* 0090fe2f CMP EDI,dword ptr [EBP] */
        uint32_t a_ = c->r[7], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x8u));  /* 0090fe32 MOV byte ptr [ESP + 0x28],0x8 */
    if (c->eflags_zf) { c->eip = 0x90fe37u; recomp_jump(c, 0x90fe57u); return; }  /* 0090fe37 JE 0x90fe57 */
    c->eip = 0x90fe37u; recomp_jump(c, 0x90fe39u); return;
}
__attribute__((noinline)) void fn_0090fe39(X86 *RECOMP_CTX c) {
    {   /* 0090fe39 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90fe3bu; recomp_jump(c, 0x90fe49u); return; }  /* 0090fe3b JE 0x90fe49 */
    c->eip = 0x90fe3bu; recomp_jump(c, 0x90fe3du); return;
}
__attribute__((noinline)) void fn_0090fe3d(X86 *RECOMP_CTX c) {
    {   /* 0090fe3d DEC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x90fe40u; recomp_jump(c, 0x90fe49u); return; }  /* 0090fe40 JNE 0x90fe49 */
    c->eip = 0x90fe40u; recomp_jump(c, 0x90fe42u); return;
}
__attribute__((noinline)) void fn_0090fe42(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0090fe42 MOV ECX,EDI */
    {   /* 0090fe44 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fe49u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fe44u; recomp_jump(c, 0x90fe49u); return;
}
__attribute__((noinline)) void fn_0090fe49(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0090fe49 MOV EDI,dword ptr [EBP] */
    {   /* 0090fe4c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0090fe4e MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x90fe52u; recomp_jump(c, 0x90fe57u); return; }  /* 0090fe52 JE 0x90fe57 */
    c->eip = 0x90fe52u; recomp_jump(c, 0x90fe54u); return;
}
__attribute__((noinline)) void fn_0090fe54(X86 *RECOMP_CTX c) {
    {   /* 0090fe54 INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x90fe54u; recomp_jump(c, 0x90fe57u); return;
}
__attribute__((noinline)) void fn_0090fe57(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090fe57 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fe5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090fe5d MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90fe62u; recomp_jump(c, 0x90fe7au); return; }  /* 0090fe62 JE 0x90fe7a */
    c->eip = 0x90fe62u; recomp_jump(c, 0x90fe64u); return;
}
__attribute__((noinline)) void fn_0090fe64(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0090fe64 MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090fe67 MOV ECX,EAX */
    {   /* 0090fe69 ADD EAX,0x5c */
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
    {   /* 0090fe6c DEC EBX */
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
    c->r[2] = c->r[3];  /* 0090fe6d MOV EDX,EBX */
    {   /* 0090fe6f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0090fe71 MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x90fe73u; recomp_jump(c, 0x90fe7au); return; }  /* 0090fe73 JNE 0x90fe7a */
    c->eip = 0x90fe73u; recomp_jump(c, 0x90fe75u); return;
}
__attribute__((noinline)) void fn_0090fe75(X86 *RECOMP_CTX c) {
    {   /* 0090fe75 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fe7au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fe75u; recomp_jump(c, 0x90fe7au); return;
}
__attribute__((noinline)) void fn_0090fe7a(X86 *RECOMP_CTX c) {
    {   /* 0090fe7a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fe7c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fe7e PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fe80 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fe81 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fe86u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90fe81u; recomp_jump(c, 0x90fe86u); return;
}
__attribute__((noinline)) void fn_0090fe86(X86 *RECOMP_CTX c) {
    {   /* 0090fe86 ADD ESP,0x10 */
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
    {   /* 0090fe89 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fe8a PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090fe8c MOV ECX,ESI */
    {   /* 0090fe8e CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fe93u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90fe8eu; recomp_jump(c, 0x90fe93u); return;
}
__attribute__((noinline)) void fn_0090fe93(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0090fe93 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0090fe97 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fe98 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fe9du);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x90fe98u; recomp_jump(c, 0x90fe9du); return;
}
__attribute__((noinline)) void fn_0090fe9d(X86 *RECOMP_CTX c) {
    {   /* 0090fe9d ADD ESP,0x4 */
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
    c->r[5] = c->r[0];  /* 0090fea0 MOV EBP,EAX */
    {   /* 0090fea2 CMP EDI,dword ptr [EBP] */
        uint32_t a_ = c->r[7], b_ = rd32(c->r[5]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x9u));  /* 0090fea5 MOV byte ptr [ESP + 0x28],0x9 */
    if (c->eflags_zf) { c->eip = 0x90feaau; recomp_jump(c, 0x90fecau); return; }  /* 0090feaa JE 0x90feca */
    c->eip = 0x90feaau; recomp_jump(c, 0x90feacu); return;
}
__attribute__((noinline)) void fn_0090feac(X86 *RECOMP_CTX c) {
    {   /* 0090feac TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90feaeu; recomp_jump(c, 0x90febcu); return; }  /* 0090feae JE 0x90febc */
    c->eip = 0x90feaeu; recomp_jump(c, 0x90feb0u); return;
}
__attribute__((noinline)) void fn_0090feb0(X86 *RECOMP_CTX c) {
    {   /* 0090feb0 DEC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x90feb3u; recomp_jump(c, 0x90febcu); return; }  /* 0090feb3 JNE 0x90febc */
    c->eip = 0x90feb3u; recomp_jump(c, 0x90feb5u); return;
}
__attribute__((noinline)) void fn_0090feb5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0090feb5 MOV ECX,EDI */
    {   /* 0090feb7 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90febcu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90feb7u; recomp_jump(c, 0x90febcu); return;
}
__attribute__((noinline)) void fn_0090febc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0090febc MOV EDI,dword ptr [EBP] */
    {   /* 0090febf TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0090fec1 MOV dword ptr [ESP + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x90fec5u; recomp_jump(c, 0x90fecau); return; }  /* 0090fec5 JE 0x90feca */
    c->eip = 0x90fec5u; recomp_jump(c, 0x90fec7u); return;
}
__attribute__((noinline)) void fn_0090fec7(X86 *RECOMP_CTX c) {
    {   /* 0090fec7 INC dword ptr [EDI + 0x5c] */
        uint32_t ad_ = (c->r[7] + 0x5cu);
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
    c->eip = 0x90fec7u; recomp_jump(c, 0x90fecau); return;
}
__attribute__((noinline)) void fn_0090feca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0090feca MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0090fece TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0090fed0 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x90fed5u; recomp_jump(c, 0x90feedu); return; }  /* 0090fed5 JE 0x90feed */
    c->eip = 0x90fed5u; recomp_jump(c, 0x90fed7u); return;
}
__attribute__((noinline)) void fn_0090fed7(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0090fed7 MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0090feda MOV ECX,EAX */
    {   /* 0090fedc ADD EAX,0x5c */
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
    {   /* 0090fedf DEC EBX */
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
    c->r[2] = c->r[3];  /* 0090fee0 MOV EDX,EBX */
    {   /* 0090fee2 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0090fee4 MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x90fee6u; recomp_jump(c, 0x90feedu); return; }  /* 0090fee6 JNE 0x90feed */
    c->eip = 0x90fee6u; recomp_jump(c, 0x90fee8u); return;
}
__attribute__((noinline)) void fn_0090fee8(X86 *RECOMP_CTX c) {
    {   /* 0090fee8 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x90feedu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x90fee8u; recomp_jump(c, 0x90feedu); return;
}
__attribute__((noinline)) void fn_0090feed(X86 *RECOMP_CTX c) {
    {   /* 0090feed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090feef PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fef1 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fef3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fef4 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fef9u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x90fef4u; recomp_jump(c, 0x90fef9u); return;
}
__attribute__((noinline)) void fn_0090fef9(X86 *RECOMP_CTX c) {
    {   /* 0090fef9 ADD ESP,0x10 */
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
    {   /* 0090fefc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fefd PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0090feff MOV ECX,ESI */
    {   /* 0090ff01 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90ff06u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x90ff01u; recomp_jump(c, 0x90ff06u); return;
}
__attribute__((noinline)) void fn_0090ff06(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0090ff06 MOV EDX,dword ptr [ESP + 0x14] */
    c->r[3] = rd32((c->r[2] + 0x9cu));  /* 0090ff0a MOV EBX,dword ptr [EDX + 0x9c] */
    c->r[5] = rd32((c->r[6] + 0x58u));  /* 0090ff10 MOV EBP,dword ptr [ESI + 0x58] */
    {   /* 0090ff13 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x90ff15u; recomp_jump(c, 0x90ff47u); return; }  /* 0090ff15 JE 0x90ff47 */
    c->eip = 0x90ff15u; recomp_jump(c, 0x90ff17u); return;
}
__attribute__((noinline)) void fn_0090ff17(X86 *RECOMP_CTX c) {
    {   /* 0090ff17 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90ff19u; recomp_jump(c, 0x90ff36u); return; }  /* 0090ff19 JE 0x90ff36 */
    c->eip = 0x90ff19u; recomp_jump(c, 0x90ff1bu); return;
}
__attribute__((noinline)) void fn_0090ff1b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 0090ff1b LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 0090ff1e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ff1f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x90ff25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x90ff1fu; recomp_jump(c, 0x90ff25u); return;
}
__attribute__((noinline)) void fn_0090ff25(X86 *RECOMP_CTX c) {
    {   /* 0090ff25 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90ff27u; recomp_jump(c, 0x90ff36u); return; }  /* 0090ff27 JNE 0x90ff36 */
    c->eip = 0x90ff27u; recomp_jump(c, 0x90ff29u); return;
}
__attribute__((noinline)) void fn_0090ff29(X86 *RECOMP_CTX c) {
    {   /* 0090ff29 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90ff2bu; recomp_jump(c, 0x90ff36u); return; }  /* 0090ff2b JE 0x90ff36 */
    c->eip = 0x90ff2bu; recomp_jump(c, 0x90ff2du); return;
}
__attribute__((noinline)) void fn_0090ff2d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0090ff2d MOV EDX,dword ptr [EBP] */
    {   /* 0090ff30 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0090ff32 MOV ECX,EBP */
    {   /* 0090ff34 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x90ff36u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x90ff34u; recomp_jump(c, 0x90ff36u); return;
}
__attribute__((noinline)) void fn_0090ff36(X86 *RECOMP_CTX c) {
    {   /* 0090ff36 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 0090ff38 MOV dword ptr [ESI + 0x58],EBX */
    if (c->eflags_zf) { c->eip = 0x90ff3bu; recomp_jump(c, 0x90ff47u); return; }  /* 0090ff3b JE 0x90ff47 */
    c->eip = 0x90ff3bu; recomp_jump(c, 0x90ff3du); return;
}
__attribute__((noinline)) void fn_0090ff3d(X86 *RECOMP_CTX c) {
    {   /* 0090ff3d ADD EBX,0x4 */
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
    {   /* 0090ff40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ff41 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x90ff47u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x90ff41u; recomp_jump(c, 0x90ff47u); return;
}
__attribute__((noinline)) void fn_0090ff47(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0090ff47 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[3] = rd32((c->r[0] + 0x12cu));  /* 0090ff4b MOV EBX,dword ptr [EAX + 0x12c] */
    c->r[5] = rd32((c->r[6] + 0x44u));  /* 0090ff51 MOV EBP,dword ptr [ESI + 0x44] */
    {   /* 0090ff54 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x90ff56u; recomp_jump(c, 0x90ff88u); return; }  /* 0090ff56 JE 0x90ff88 */
    c->eip = 0x90ff56u; recomp_jump(c, 0x90ff58u); return;
}
__attribute__((noinline)) void fn_0090ff58(X86 *RECOMP_CTX c) {
    {   /* 0090ff58 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90ff5au; recomp_jump(c, 0x90ff77u); return; }  /* 0090ff5a JE 0x90ff77 */
    c->eip = 0x90ff5au; recomp_jump(c, 0x90ff5cu); return;
}
__attribute__((noinline)) void fn_0090ff5c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 0090ff5c LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 0090ff5f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ff60 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x90ff66u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x90ff60u; recomp_jump(c, 0x90ff66u); return;
}
__attribute__((noinline)) void fn_0090ff66(X86 *RECOMP_CTX c) {
    {   /* 0090ff66 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90ff68u; recomp_jump(c, 0x90ff77u); return; }  /* 0090ff68 JNE 0x90ff77 */
    c->eip = 0x90ff68u; recomp_jump(c, 0x90ff6au); return;
}
__attribute__((noinline)) void fn_0090ff6a(X86 *RECOMP_CTX c) {
    {   /* 0090ff6a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x90ff6cu; recomp_jump(c, 0x90ff77u); return; }  /* 0090ff6c JE 0x90ff77 */
    c->eip = 0x90ff6cu; recomp_jump(c, 0x90ff6eu); return;
}
__attribute__((noinline)) void fn_0090ff6e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0090ff6e MOV EDX,dword ptr [EBP] */
    {   /* 0090ff71 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0090ff73 MOV ECX,EBP */
    {   /* 0090ff75 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x90ff77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x90ff75u; recomp_jump(c, 0x90ff77u); return;
}
__attribute__((noinline)) void fn_0090ff77(X86 *RECOMP_CTX c) {
    {   /* 0090ff77 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 0090ff79 MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x90ff7cu; recomp_jump(c, 0x90ff88u); return; }  /* 0090ff7c JE 0x90ff88 */
    c->eip = 0x90ff7cu; recomp_jump(c, 0x90ff7eu); return;
}
__attribute__((noinline)) void fn_0090ff7e(X86 *RECOMP_CTX c) {
    {   /* 0090ff7e ADD EBX,0x4 */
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
    {   /* 0090ff81 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ff82 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x90ff88u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x90ff82u; recomp_jump(c, 0x90ff88u); return;
}
__attribute__((noinline)) void fn_0090ff88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090ff88 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090ff8b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90ff8du; recomp_jump(c, 0x90ff97u); return; }  /* 0090ff8d JNE 0x90ff97 */
    c->eip = 0x90ff8du; recomp_jump(c, 0x90ff8fu); return;
}
__attribute__((noinline)) void fn_0090ff8f(X86 *RECOMP_CTX c) {
    {   /* 0090ff8f CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90ff94u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90ff8fu; recomp_jump(c, 0x90ff94u); return;
}
__attribute__((noinline)) void fn_0090ff94(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090ff94 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90ff94u; recomp_jump(c, 0x90ff97u); return;
}
__attribute__((noinline)) void fn_0090ff97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090ff97 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090ff9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ff9c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ff9e PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ffa0 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90ffa5u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90ffa0u; recomp_jump(c, 0x90ffa5u); return;
}
__attribute__((noinline)) void fn_0090ffa5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090ffa5 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090ffa8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90ffaau; recomp_jump(c, 0x90ffb4u); return; }  /* 0090ffaa JNE 0x90ffb4 */
    c->eip = 0x90ffaau; recomp_jump(c, 0x90ffacu); return;
}
__attribute__((noinline)) void fn_0090ffac(X86 *RECOMP_CTX c) {
    {   /* 0090ffac CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90ffb1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90ffacu; recomp_jump(c, 0x90ffb1u); return;
}
__attribute__((noinline)) void fn_0090ffb1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090ffb1 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90ffb1u; recomp_jump(c, 0x90ffb4u); return;
}
__attribute__((noinline)) void fn_0090ffb4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090ffb4 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090ffb7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ffb9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ffbb PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ffbd CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90ffc2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90ffbdu; recomp_jump(c, 0x90ffc2u); return;
}
__attribute__((noinline)) void fn_0090ffc2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090ffc2 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090ffc5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90ffc7u; recomp_jump(c, 0x90ffd1u); return; }  /* 0090ffc7 JNE 0x90ffd1 */
    c->eip = 0x90ffc7u; recomp_jump(c, 0x90ffc9u); return;
}
__attribute__((noinline)) void fn_0090ffc9(X86 *RECOMP_CTX c) {
    {   /* 0090ffc9 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90ffceu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90ffc9u; recomp_jump(c, 0x90ffceu); return;
}
__attribute__((noinline)) void fn_0090ffce(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090ffce MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90ffceu; recomp_jump(c, 0x90ffd1u); return;
}
__attribute__((noinline)) void fn_0090ffd1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090ffd1 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090ffd4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ffd6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ffd8 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090ffda CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90ffdfu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90ffdau; recomp_jump(c, 0x90ffdfu); return;
}
__attribute__((noinline)) void fn_0090ffdf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090ffdf MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090ffe2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x90ffe4u; recomp_jump(c, 0x90ffeeu); return; }  /* 0090ffe4 JNE 0x90ffee */
    c->eip = 0x90ffe4u; recomp_jump(c, 0x90ffe6u); return;
}
__attribute__((noinline)) void fn_0090ffe6(X86 *RECOMP_CTX c) {
    {   /* 0090ffe6 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x90ffebu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x90ffe6u; recomp_jump(c, 0x90ffebu); return;
}
__attribute__((noinline)) void fn_0090ffeb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0090ffeb MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x90ffebu; recomp_jump(c, 0x90ffeeu); return;
}
__attribute__((noinline)) void fn_0090ffee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0090ffee MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0090fff1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fff3 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fff5 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0090fff7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x90fffcu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x90fff7u; recomp_jump(c, 0x90fffcu); return;
}
__attribute__((noinline)) void fn_0090fffc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0090fffc MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0090ffff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x910001u; recomp_jump(c, 0x91000bu); return; }  /* 00910001 JNE 0x91000b */
    c->eip = 0x910001u; recomp_jump(c, 0x910003u); return;
}
bool unit_0090f150(X86* c, uint32_t va) {
    switch (va) {
    case 0x90f150: fn_0090f150(c); return true;
    case 0x90f161: fn_0090f161(c); return true;
    case 0x90f166: fn_0090f166(c); return true;
    case 0x90f176: fn_0090f176(c); return true;
    case 0x90f183: fn_0090f183(c); return true;
    case 0x90f18d: fn_0090f18d(c); return true;
    case 0x90f19f: fn_0090f19f(c); return true;
    case 0x90f1ac: fn_0090f1ac(c); return true;
    case 0x90f1bd: fn_0090f1bd(c); return true;
    case 0x90f1c2: fn_0090f1c2(c); return true;
    case 0x90f1d2: fn_0090f1d2(c); return true;
    case 0x90f1e3: fn_0090f1e3(c); return true;
    case 0x90f1ed: fn_0090f1ed(c); return true;
    case 0x90f1f7: fn_0090f1f7(c); return true;
    case 0x90f209: fn_0090f209(c); return true;
    case 0x90f216: fn_0090f216(c); return true;
    case 0x90f227: fn_0090f227(c); return true;
    case 0x90f22c: fn_0090f22c(c); return true;
    case 0x90f23c: fn_0090f23c(c); return true;
    case 0x90f249: fn_0090f249(c); return true;
    case 0x90f253: fn_0090f253(c); return true;
    case 0x90f265: fn_0090f265(c); return true;
    case 0x90f272: fn_0090f272(c); return true;
    case 0x90f283: fn_0090f283(c); return true;
    case 0x90f288: fn_0090f288(c); return true;
    case 0x90f298: fn_0090f298(c); return true;
    case 0x90f2a5: fn_0090f2a5(c); return true;
    case 0x90f2b3: fn_0090f2b3(c); return true;
    case 0x90f2c1: fn_0090f2c1(c); return true;
    case 0x90f2c8: fn_0090f2c8(c); return true;
    case 0x90f2cd: fn_0090f2cd(c); return true;
    case 0x90f2d0: fn_0090f2d0(c); return true;
    case 0x90f2de: fn_0090f2de(c); return true;
    case 0x90f2e5: fn_0090f2e5(c); return true;
    case 0x90f2ea: fn_0090f2ea(c); return true;
    case 0x90f2ed: fn_0090f2ed(c); return true;
    case 0x90f2fb: fn_0090f2fb(c); return true;
    case 0x90f302: fn_0090f302(c); return true;
    case 0x90f307: fn_0090f307(c); return true;
    case 0x90f30a: fn_0090f30a(c); return true;
    case 0x90f318: fn_0090f318(c); return true;
    case 0x90f31f: fn_0090f31f(c); return true;
    case 0x90f324: fn_0090f324(c); return true;
    case 0x90f327: fn_0090f327(c); return true;
    case 0x90f335: fn_0090f335(c); return true;
    case 0x90f33c: fn_0090f33c(c); return true;
    case 0x90f341: fn_0090f341(c); return true;
    case 0x90f344: fn_0090f344(c); return true;
    case 0x90f352: fn_0090f352(c); return true;
    case 0x90f359: fn_0090f359(c); return true;
    case 0x90f35e: fn_0090f35e(c); return true;
    case 0x90f361: fn_0090f361(c); return true;
    case 0x90f36f: fn_0090f36f(c); return true;
    case 0x90f387: fn_0090f387(c); return true;
    case 0x90f38c: fn_0090f38c(c); return true;
    case 0x90f393: fn_0090f393(c); return true;
    case 0x90f3a1: fn_0090f3a1(c); return true;
    case 0x90f3a4: fn_0090f3a4(c); return true;
    case 0x90f3ae: fn_0090f3ae(c); return true;
    case 0x90f3b8: fn_0090f3b8(c); return true;
    case 0x90f3ca: fn_0090f3ca(c); return true;
    case 0x90f3d7: fn_0090f3d7(c); return true;
    case 0x90f3e8: fn_0090f3e8(c); return true;
    case 0x90f3ed: fn_0090f3ed(c); return true;
    case 0x90f3fd: fn_0090f3fd(c); return true;
    case 0x90f40a: fn_0090f40a(c); return true;
    case 0x90f414: fn_0090f414(c); return true;
    case 0x90f426: fn_0090f426(c); return true;
    case 0x90f433: fn_0090f433(c); return true;
    case 0x90f444: fn_0090f444(c); return true;
    case 0x90f449: fn_0090f449(c); return true;
    case 0x90f459: fn_0090f459(c); return true;
    case 0x90f466: fn_0090f466(c); return true;
    case 0x90f470: fn_0090f470(c); return true;
    case 0x90f482: fn_0090f482(c); return true;
    case 0x90f48f: fn_0090f48f(c); return true;
    case 0x90f4a0: fn_0090f4a0(c); return true;
    case 0x90f4a5: fn_0090f4a5(c); return true;
    case 0x90f4b5: fn_0090f4b5(c); return true;
    case 0x90f4c2: fn_0090f4c2(c); return true;
    case 0x90f4cc: fn_0090f4cc(c); return true;
    case 0x90f4de: fn_0090f4de(c); return true;
    case 0x90f4eb: fn_0090f4eb(c); return true;
    case 0x90f4fc: fn_0090f4fc(c); return true;
    case 0x90f501: fn_0090f501(c); return true;
    case 0x90f511: fn_0090f511(c); return true;
    case 0x90f51e: fn_0090f51e(c); return true;
    case 0x90f528: fn_0090f528(c); return true;
    case 0x90f53a: fn_0090f53a(c); return true;
    case 0x90f547: fn_0090f547(c); return true;
    case 0x90f558: fn_0090f558(c); return true;
    case 0x90f55d: fn_0090f55d(c); return true;
    case 0x90f56d: fn_0090f56d(c); return true;
    case 0x90f57e: fn_0090f57e(c); return true;
    case 0x90f588: fn_0090f588(c); return true;
    case 0x90f592: fn_0090f592(c); return true;
    case 0x90f5a4: fn_0090f5a4(c); return true;
    case 0x90f5b1: fn_0090f5b1(c); return true;
    case 0x90f5c2: fn_0090f5c2(c); return true;
    case 0x90f5c7: fn_0090f5c7(c); return true;
    case 0x90f5d7: fn_0090f5d7(c); return true;
    case 0x90f5e4: fn_0090f5e4(c); return true;
    case 0x90f5ee: fn_0090f5ee(c); return true;
    case 0x90f600: fn_0090f600(c); return true;
    case 0x90f60d: fn_0090f60d(c); return true;
    case 0x90f61e: fn_0090f61e(c); return true;
    case 0x90f623: fn_0090f623(c); return true;
    case 0x90f633: fn_0090f633(c); return true;
    case 0x90f640: fn_0090f640(c); return true;
    case 0x90f64e: fn_0090f64e(c); return true;
    case 0x90f65c: fn_0090f65c(c); return true;
    case 0x90f663: fn_0090f663(c); return true;
    case 0x90f668: fn_0090f668(c); return true;
    case 0x90f66b: fn_0090f66b(c); return true;
    case 0x90f679: fn_0090f679(c); return true;
    case 0x90f680: fn_0090f680(c); return true;
    case 0x90f685: fn_0090f685(c); return true;
    case 0x90f688: fn_0090f688(c); return true;
    case 0x90f696: fn_0090f696(c); return true;
    case 0x90f69d: fn_0090f69d(c); return true;
    case 0x90f6a2: fn_0090f6a2(c); return true;
    case 0x90f6a5: fn_0090f6a5(c); return true;
    case 0x90f6b3: fn_0090f6b3(c); return true;
    case 0x90f6ba: fn_0090f6ba(c); return true;
    case 0x90f6bf: fn_0090f6bf(c); return true;
    case 0x90f6c2: fn_0090f6c2(c); return true;
    case 0x90f6d0: fn_0090f6d0(c); return true;
    case 0x90f6d7: fn_0090f6d7(c); return true;
    case 0x90f6dc: fn_0090f6dc(c); return true;
    case 0x90f6df: fn_0090f6df(c); return true;
    case 0x90f6ed: fn_0090f6ed(c); return true;
    case 0x90f6f4: fn_0090f6f4(c); return true;
    case 0x90f6f9: fn_0090f6f9(c); return true;
    case 0x90f6fc: fn_0090f6fc(c); return true;
    case 0x90f70a: fn_0090f70a(c); return true;
    case 0x90f72d: fn_0090f72d(c); return true;
    case 0x90f73b: fn_0090f73b(c); return true;
    case 0x90f745: fn_0090f745(c); return true;
    case 0x90f757: fn_0090f757(c); return true;
    case 0x90f764: fn_0090f764(c); return true;
    case 0x90f775: fn_0090f775(c); return true;
    case 0x90f77a: fn_0090f77a(c); return true;
    case 0x90f78a: fn_0090f78a(c); return true;
    case 0x90f797: fn_0090f797(c); return true;
    case 0x90f7a1: fn_0090f7a1(c); return true;
    case 0x90f7b3: fn_0090f7b3(c); return true;
    case 0x90f7c0: fn_0090f7c0(c); return true;
    case 0x90f7d1: fn_0090f7d1(c); return true;
    case 0x90f7d6: fn_0090f7d6(c); return true;
    case 0x90f7e6: fn_0090f7e6(c); return true;
    case 0x90f7f3: fn_0090f7f3(c); return true;
    case 0x90f7fd: fn_0090f7fd(c); return true;
    case 0x90f80f: fn_0090f80f(c); return true;
    case 0x90f81c: fn_0090f81c(c); return true;
    case 0x90f82d: fn_0090f82d(c); return true;
    case 0x90f832: fn_0090f832(c); return true;
    case 0x90f842: fn_0090f842(c); return true;
    case 0x90f84f: fn_0090f84f(c); return true;
    case 0x90f859: fn_0090f859(c); return true;
    case 0x90f86b: fn_0090f86b(c); return true;
    case 0x90f878: fn_0090f878(c); return true;
    case 0x90f889: fn_0090f889(c); return true;
    case 0x90f88e: fn_0090f88e(c); return true;
    case 0x90f89e: fn_0090f89e(c); return true;
    case 0x90f8ab: fn_0090f8ab(c); return true;
    case 0x90f8b5: fn_0090f8b5(c); return true;
    case 0x90f8c7: fn_0090f8c7(c); return true;
    case 0x90f8d4: fn_0090f8d4(c); return true;
    case 0x90f8e5: fn_0090f8e5(c); return true;
    case 0x90f8ea: fn_0090f8ea(c); return true;
    case 0x90f8fa: fn_0090f8fa(c); return true;
    case 0x90f90a: fn_0090f90a(c); return true;
    case 0x90f914: fn_0090f914(c); return true;
    case 0x90f91e: fn_0090f91e(c); return true;
    case 0x90f930: fn_0090f930(c); return true;
    case 0x90f93d: fn_0090f93d(c); return true;
    case 0x90f94e: fn_0090f94e(c); return true;
    case 0x90f953: fn_0090f953(c); return true;
    case 0x90f963: fn_0090f963(c); return true;
    case 0x90f970: fn_0090f970(c); return true;
    case 0x90f97a: fn_0090f97a(c); return true;
    case 0x90f98c: fn_0090f98c(c); return true;
    case 0x90f999: fn_0090f999(c); return true;
    case 0x90f9aa: fn_0090f9aa(c); return true;
    case 0x90f9af: fn_0090f9af(c); return true;
    case 0x90f9bf: fn_0090f9bf(c); return true;
    case 0x90f9cc: fn_0090f9cc(c); return true;
    case 0x90f9da: fn_0090f9da(c); return true;
    case 0x90f9e8: fn_0090f9e8(c); return true;
    case 0x90f9ef: fn_0090f9ef(c); return true;
    case 0x90f9f4: fn_0090f9f4(c); return true;
    case 0x90f9f7: fn_0090f9f7(c); return true;
    case 0x90fa05: fn_0090fa05(c); return true;
    case 0x90fa0c: fn_0090fa0c(c); return true;
    case 0x90fa11: fn_0090fa11(c); return true;
    case 0x90fa14: fn_0090fa14(c); return true;
    case 0x90fa22: fn_0090fa22(c); return true;
    case 0x90fa29: fn_0090fa29(c); return true;
    case 0x90fa2e: fn_0090fa2e(c); return true;
    case 0x90fa31: fn_0090fa31(c); return true;
    case 0x90fa3f: fn_0090fa3f(c); return true;
    case 0x90fa46: fn_0090fa46(c); return true;
    case 0x90fa4b: fn_0090fa4b(c); return true;
    case 0x90fa4e: fn_0090fa4e(c); return true;
    case 0x90fa5c: fn_0090fa5c(c); return true;
    case 0x90fa63: fn_0090fa63(c); return true;
    case 0x90fa68: fn_0090fa68(c); return true;
    case 0x90fa6b: fn_0090fa6b(c); return true;
    case 0x90fa79: fn_0090fa79(c); return true;
    case 0x90fa80: fn_0090fa80(c); return true;
    case 0x90fa85: fn_0090fa85(c); return true;
    case 0x90fa88: fn_0090fa88(c); return true;
    case 0x90fa96: fn_0090fa96(c); return true;
    case 0x90fab1: fn_0090fab1(c); return true;
    case 0x90fab6: fn_0090fab6(c); return true;
    case 0x90fabd: fn_0090fabd(c); return true;
    case 0x90face: fn_0090face(c); return true;
    case 0x90fad5: fn_0090fad5(c); return true;
    case 0x90faf0: fn_0090faf0(c); return true;
    case 0x90fb2c: fn_0090fb2c(c); return true;
    case 0x90fb36: fn_0090fb36(c); return true;
    case 0x90fb39: fn_0090fb39(c); return true;
    case 0x90fb47: fn_0090fb47(c); return true;
    case 0x90fb51: fn_0090fb51(c); return true;
    case 0x90fb5a: fn_0090fb5a(c); return true;
    case 0x90fb67: fn_0090fb67(c); return true;
    case 0x90fb74: fn_0090fb74(c); return true;
    case 0x90fb85: fn_0090fb85(c); return true;
    case 0x90fb8a: fn_0090fb8a(c); return true;
    case 0x90fb96: fn_0090fb96(c); return true;
    case 0x90fba3: fn_0090fba3(c); return true;
    case 0x90fbad: fn_0090fbad(c); return true;
    case 0x90fbbc: fn_0090fbbc(c); return true;
    case 0x90fbc0: fn_0090fbc0(c); return true;
    case 0x90fbc5: fn_0090fbc5(c); return true;
    case 0x90fbcc: fn_0090fbcc(c); return true;
    case 0x90fbd7: fn_0090fbd7(c); return true;
    case 0x90fbda: fn_0090fbda(c); return true;
    case 0x90fbe7: fn_0090fbe7(c); return true;
    case 0x90fbf8: fn_0090fbf8(c); return true;
    case 0x90fbfd: fn_0090fbfd(c); return true;
    case 0x90fc09: fn_0090fc09(c); return true;
    case 0x90fc16: fn_0090fc16(c); return true;
    case 0x90fc20: fn_0090fc20(c); return true;
    case 0x90fc2f: fn_0090fc2f(c); return true;
    case 0x90fc33: fn_0090fc33(c); return true;
    case 0x90fc38: fn_0090fc38(c); return true;
    case 0x90fc3f: fn_0090fc3f(c); return true;
    case 0x90fc4a: fn_0090fc4a(c); return true;
    case 0x90fc4d: fn_0090fc4d(c); return true;
    case 0x90fc5a: fn_0090fc5a(c); return true;
    case 0x90fc6b: fn_0090fc6b(c); return true;
    case 0x90fc70: fn_0090fc70(c); return true;
    case 0x90fc7c: fn_0090fc7c(c); return true;
    case 0x90fc89: fn_0090fc89(c); return true;
    case 0x90fc93: fn_0090fc93(c); return true;
    case 0x90fca2: fn_0090fca2(c); return true;
    case 0x90fca6: fn_0090fca6(c); return true;
    case 0x90fcab: fn_0090fcab(c); return true;
    case 0x90fcb2: fn_0090fcb2(c); return true;
    case 0x90fcbd: fn_0090fcbd(c); return true;
    case 0x90fcc0: fn_0090fcc0(c); return true;
    case 0x90fccd: fn_0090fccd(c); return true;
    case 0x90fcde: fn_0090fcde(c); return true;
    case 0x90fce3: fn_0090fce3(c); return true;
    case 0x90fcef: fn_0090fcef(c); return true;
    case 0x90fcfc: fn_0090fcfc(c); return true;
    case 0x90fd06: fn_0090fd06(c); return true;
    case 0x90fd15: fn_0090fd15(c); return true;
    case 0x90fd19: fn_0090fd19(c); return true;
    case 0x90fd1e: fn_0090fd1e(c); return true;
    case 0x90fd25: fn_0090fd25(c); return true;
    case 0x90fd30: fn_0090fd30(c); return true;
    case 0x90fd33: fn_0090fd33(c); return true;
    case 0x90fd40: fn_0090fd40(c); return true;
    case 0x90fd51: fn_0090fd51(c); return true;
    case 0x90fd56: fn_0090fd56(c); return true;
    case 0x90fd62: fn_0090fd62(c); return true;
    case 0x90fd6f: fn_0090fd6f(c); return true;
    case 0x90fd79: fn_0090fd79(c); return true;
    case 0x90fd88: fn_0090fd88(c); return true;
    case 0x90fd8c: fn_0090fd8c(c); return true;
    case 0x90fd91: fn_0090fd91(c); return true;
    case 0x90fd98: fn_0090fd98(c); return true;
    case 0x90fda3: fn_0090fda3(c); return true;
    case 0x90fda6: fn_0090fda6(c); return true;
    case 0x90fdb3: fn_0090fdb3(c); return true;
    case 0x90fdc4: fn_0090fdc4(c); return true;
    case 0x90fdc9: fn_0090fdc9(c); return true;
    case 0x90fdd5: fn_0090fdd5(c); return true;
    case 0x90fde6: fn_0090fde6(c); return true;
    case 0x90fdea: fn_0090fdea(c); return true;
    case 0x90fdf4: fn_0090fdf4(c); return true;
    case 0x90fdf8: fn_0090fdf8(c); return true;
    case 0x90fdfc: fn_0090fdfc(c); return true;
    case 0x90fe05: fn_0090fe05(c); return true;
    case 0x90fe0c: fn_0090fe0c(c); return true;
    case 0x90fe16: fn_0090fe16(c); return true;
    case 0x90fe20: fn_0090fe20(c); return true;
    case 0x90fe2a: fn_0090fe2a(c); return true;
    case 0x90fe39: fn_0090fe39(c); return true;
    case 0x90fe3d: fn_0090fe3d(c); return true;
    case 0x90fe42: fn_0090fe42(c); return true;
    case 0x90fe49: fn_0090fe49(c); return true;
    case 0x90fe54: fn_0090fe54(c); return true;
    case 0x90fe57: fn_0090fe57(c); return true;
    case 0x90fe64: fn_0090fe64(c); return true;
    case 0x90fe75: fn_0090fe75(c); return true;
    case 0x90fe7a: fn_0090fe7a(c); return true;
    case 0x90fe86: fn_0090fe86(c); return true;
    case 0x90fe93: fn_0090fe93(c); return true;
    case 0x90fe9d: fn_0090fe9d(c); return true;
    case 0x90feac: fn_0090feac(c); return true;
    case 0x90feb0: fn_0090feb0(c); return true;
    case 0x90feb5: fn_0090feb5(c); return true;
    case 0x90febc: fn_0090febc(c); return true;
    case 0x90fec7: fn_0090fec7(c); return true;
    case 0x90feca: fn_0090feca(c); return true;
    case 0x90fed7: fn_0090fed7(c); return true;
    case 0x90fee8: fn_0090fee8(c); return true;
    case 0x90feed: fn_0090feed(c); return true;
    case 0x90fef9: fn_0090fef9(c); return true;
    case 0x90ff06: fn_0090ff06(c); return true;
    case 0x90ff17: fn_0090ff17(c); return true;
    case 0x90ff1b: fn_0090ff1b(c); return true;
    case 0x90ff25: fn_0090ff25(c); return true;
    case 0x90ff29: fn_0090ff29(c); return true;
    case 0x90ff2d: fn_0090ff2d(c); return true;
    case 0x90ff36: fn_0090ff36(c); return true;
    case 0x90ff3d: fn_0090ff3d(c); return true;
    case 0x90ff47: fn_0090ff47(c); return true;
    case 0x90ff58: fn_0090ff58(c); return true;
    case 0x90ff5c: fn_0090ff5c(c); return true;
    case 0x90ff66: fn_0090ff66(c); return true;
    case 0x90ff6a: fn_0090ff6a(c); return true;
    case 0x90ff6e: fn_0090ff6e(c); return true;
    case 0x90ff77: fn_0090ff77(c); return true;
    case 0x90ff7e: fn_0090ff7e(c); return true;
    case 0x90ff88: fn_0090ff88(c); return true;
    case 0x90ff8f: fn_0090ff8f(c); return true;
    case 0x90ff94: fn_0090ff94(c); return true;
    case 0x90ff97: fn_0090ff97(c); return true;
    case 0x90ffa5: fn_0090ffa5(c); return true;
    case 0x90ffac: fn_0090ffac(c); return true;
    case 0x90ffb1: fn_0090ffb1(c); return true;
    case 0x90ffb4: fn_0090ffb4(c); return true;
    case 0x90ffc2: fn_0090ffc2(c); return true;
    case 0x90ffc9: fn_0090ffc9(c); return true;
    case 0x90ffce: fn_0090ffce(c); return true;
    case 0x90ffd1: fn_0090ffd1(c); return true;
    case 0x90ffdf: fn_0090ffdf(c); return true;
    case 0x90ffe6: fn_0090ffe6(c); return true;
    case 0x90ffeb: fn_0090ffeb(c); return true;
    case 0x90ffee: fn_0090ffee(c); return true;
    case 0x90fffc: fn_0090fffc(c); return true;
    default: return false;
    }
}
