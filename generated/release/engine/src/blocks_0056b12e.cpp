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
__attribute__((noinline)) void fn_0096b12e(X86 *RECOMP_CTX c) {
    {   /* 0096b12e CMP dword ptr [0xb55d24],0x0 */
        uint32_t ad_ = 0xb55d24u;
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
    if (!c->eflags_zf) { c->eip = 0x96b135u; recomp_jump(c, 0x96b149u); return; }  /* 0096b135 JNE 0x96b149 */
    c->eip = 0x96b135u; recomp_jump(c, 0x96b137u); return;
}
__attribute__((noinline)) void fn_0096b137(X86 *RECOMP_CTX c) {
    {   /* 0096b137 PUSH -0x3 */
        uint32_t v_ = 0xfffffffdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b139 CALL 0x96afde */
        c->r[4] -= 4; wr32(c->r[4], 0x96b13eu);
        recomp_call(c, 0x96afdeu);
    }
    c->eip = 0x96b139u; recomp_jump(c, 0x96b13eu); return;
}
__attribute__((noinline)) void fn_0096b13e(X86 *RECOMP_CTX c) {
    {   /* 0096b13e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32(0xb55d24u, (uint32_t)(0x1u));  /* 0096b13f MOV dword ptr [0xb55d24],0x1 */
    c->eip = 0x96b13fu; recomp_jump(c, 0x96b149u); return;
}
__attribute__((noinline)) void fn_0096b149(X86 *RECOMP_CTX c) {
    {   /* 0096b149 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b14b RET */
}
__attribute__((noinline)) void fn_0096b150(X86 *RECOMP_CTX c) {
    {   /* 0096b150 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0096b151 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0096b155 OR EAX,EAX */
        uint32_t r_ = (c->r[0] | c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b157u; recomp_jump(c, 0x96b181u); return; }  /* 0096b157 JNE 0x96b181 */
    c->eip = 0x96b157u; recomp_jump(c, 0x96b159u); return;
}
__attribute__((noinline)) void fn_0096b159(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0096b159 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0096b15d MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0096b161 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b163 DIV ECX */
        div32(c, (uint32_t)(c->r[1]), 0x96b163u);
        if (reob_fault) return;
    }
    c->r[3] = c->r[0];  /* 0096b165 MOV EBX,EAX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0096b167 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0096b16b DIV ECX */
        div32(c, (uint32_t)(c->r[1]), 0x96b16bu);
        if (reob_fault) return;
    }
    c->r[6] = c->r[0];  /* 0096b16d MOV ESI,EAX */
    c->r[0] = c->r[3];  /* 0096b16f MOV EAX,EBX */
    mul32(c, (uint32_t)(rd32((c->r[4] + 0x10u))));  /* 0096b171 MUL dword ptr [ESP + 0x10] */
    c->r[1] = c->r[0];  /* 0096b175 MOV ECX,EAX */
    c->r[0] = c->r[6];  /* 0096b177 MOV EAX,ESI */
    mul32(c, (uint32_t)(rd32((c->r[4] + 0x10u))));  /* 0096b179 MUL dword ptr [ESP + 0x10] */
    {   /* 0096b17d ADD EDX,ECX */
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
    c->eip = 0x96b17fu; recomp_jump(c, 0x96b1c8u); return;  /* 0096b17f JMP 0x96b1c8 */
}
__attribute__((noinline)) void fn_0096b181(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0096b181 MOV ECX,EAX */
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0096b183 MOV EBX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0096b187 MOV EDX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0096b18b MOV EAX,dword ptr [ESP + 0x8] */
    c->eip = 0x96b18bu; recomp_jump(c, 0x96b18fu); return;
}
__attribute__((noinline)) void fn_0096b18f(X86 *RECOMP_CTX c) {
L_0096b18f: ;
    c->r[1] = shr32_f(c, c->r[1], 0x1u);  /* 0096b18f SHR ECX,0x1 */
    c->r[3] = rcr32_f(c, c->r[3], 0x1u);  /* 0096b191 RCR EBX,0x1 */
    c->r[2] = shr32_f(c, c->r[2], 0x1u);  /* 0096b193 SHR EDX,0x1 */
    c->r[0] = rcr32_f(c, c->r[0], 0x1u);  /* 0096b195 RCR EAX,0x1 */
    {   /* 0096b197 OR ECX,ECX */
        uint32_t r_ = (c->r[1] | c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0096b18fu); }  /* 0096b199 JNE 0x96b18f */
    c->eip = 0x96b199u; recomp_jump(c, 0x96b19bu); return;
}
__attribute__((noinline)) void fn_0096b19b(X86 *RECOMP_CTX c) {
    {   /* 0096b19b DIV EBX */
        div32(c, (uint32_t)(c->r[3]), 0x96b19bu);
        if (reob_fault) return;
    }
    c->r[6] = c->r[0];  /* 0096b19d MOV ESI,EAX */
    mul32(c, (uint32_t)(rd32((c->r[4] + 0x14u))));  /* 0096b19f MUL dword ptr [ESP + 0x14] */
    c->r[1] = c->r[0];  /* 0096b1a3 MOV ECX,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0096b1a5 MOV EAX,dword ptr [ESP + 0x10] */
    mul32(c, (uint32_t)(c->r[6]));  /* 0096b1a9 MUL ESI */
    {   /* 0096b1ab ADD EDX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x96b1adu; recomp_jump(c, 0x96b1bdu); return; }  /* 0096b1ad JB 0x96b1bd */
    c->eip = 0x96b1adu; recomp_jump(c, 0x96b1afu); return;
}
__attribute__((noinline)) void fn_0096b1af(X86 *RECOMP_CTX c) {
    {   /* 0096b1af CMP EDX,dword ptr [ESP + 0xc] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[4] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x96b1b3u; recomp_jump(c, 0x96b1bdu); return; }  /* 0096b1b3 JA 0x96b1bd */
    c->eip = 0x96b1b3u; recomp_jump(c, 0x96b1b5u); return;
}
__attribute__((noinline)) void fn_0096b1b5(X86 *RECOMP_CTX c) {
    if (c->eflags_cf) { c->eip = 0x96b1b5u; recomp_jump(c, 0x96b1c6u); return; }  /* 0096b1b5 JB 0x96b1c6 */
    c->eip = 0x96b1b5u; recomp_jump(c, 0x96b1b7u); return;
}
__attribute__((noinline)) void fn_0096b1b7(X86 *RECOMP_CTX c) {
    {   /* 0096b1b7 CMP EAX,dword ptr [ESP + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x8u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x96b1bbu; recomp_jump(c, 0x96b1c6u); return; }  /* 0096b1bb JBE 0x96b1c6 */
    c->eip = 0x96b1bbu; recomp_jump(c, 0x96b1bdu); return;
}
__attribute__((noinline)) void fn_0096b1bd(X86 *RECOMP_CTX c) {
    {   /* 0096b1bd DEC ESI */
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
    {   /* 0096b1be SUB EAX,dword ptr [ESP + 0x10] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x10u));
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
    {   /* 0096b1c2 SBB EDX,dword ptr [ESP + 0x14] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[4] + 0x14u));
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b1c2u; recomp_jump(c, 0x96b1c6u); return;
}
__attribute__((noinline)) void fn_0096b1c6(X86 *RECOMP_CTX c) {
    {   /* 0096b1c6 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b1c6u; recomp_jump(c, 0x96b1c8u); return;
}
__attribute__((noinline)) void fn_0096b1c8(X86 *RECOMP_CTX c) {
    {   /* 0096b1c8 SUB EAX,dword ptr [ESP + 0x8] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x8u));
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
    {   /* 0096b1cc SBB EDX,dword ptr [ESP + 0xc] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[4] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b1d0 NEG EDX */
        uint32_t b_ = c->r[2], a_ = 0u;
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
    {   /* 0096b1d2 NEG EAX */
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
    {   /* 0096b1d4 SBB EDX,0x0 */
        uint32_t a_ = c->r[2], b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[2];  /* 0096b1d7 MOV ECX,EDX */
    c->r[2] = c->r[3];  /* 0096b1d9 MOV EDX,EBX */
    c->r[3] = c->r[1];  /* 0096b1db MOV EBX,ECX */
    c->r[1] = c->r[0];  /* 0096b1dd MOV ECX,EAX */
    c->r[0] = c->r[6];  /* 0096b1df MOV EAX,ESI */
    {   /* 0096b1e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0096b1e2 RET 0x10 */
}
__attribute__((noinline)) void fn_0096b1e5(X86 *RECOMP_CTX c) {
    {   /* 0096b1e5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b1e6 MOV EBP,ESP */
    {   /* 0096b1e8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b1e9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0096b1ea MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0096b1ed XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b1ef CMP dword ptr [ESI + 0x8],EBX */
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
    if (!c->eflags_zf) { c->eip = 0x96b1f2u; recomp_jump(c, 0x96b203u); return; }  /* 0096b1f2 JNE 0x96b203 */
    c->eip = 0x96b1f2u; recomp_jump(c, 0x96b1f4u); return;
}
__attribute__((noinline)) void fn_0096b1f4(X86 *RECOMP_CTX c) {
    {   /* 0096b1f4 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b1f7 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b1fa CALL 0x963210 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b1ffu);
        recomp_call(c, 0x963210u);
    }
    c->eip = 0x96b1fau; recomp_jump(c, 0x96b1ffu); return;
}
__attribute__((noinline)) void fn_0096b1ff(X86 *RECOMP_CTX c) {
    {   /* 0096b1ff POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0096b200 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x96b201u; recomp_jump(c, 0x96b25du); return;  /* 0096b201 JMP 0x96b25d */
}
__attribute__((noinline)) void fn_0096b203(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0096b203 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 0096b206 CMP byte ptr [ECX],BL */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b208u; recomp_jump(c, 0x96b255u); return; }  /* 0096b208 JE 0x96b255 */
    c->eip = 0x96b208u; recomp_jump(c, 0x96b20au); return;
}
__attribute__((noinline)) void fn_0096b20a(X86 *RECOMP_CTX c) {
    {   /* 0096b20a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x96b20au; recomp_jump(c, 0x96b20bu); return;
}
__attribute__((noinline)) void fn_0096b20b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0096b20b MOV EAX,dword ptr [EBP + 0x10] */
    c->eip = 0x96b20eu; recomp_jump(c, 0x96b238u); return;  /* 0096b20e JMP 0x96b238 */
}
__attribute__((noinline)) void fn_0096b210(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0096b210 MOV DL,byte ptr [EAX] */
    c->r[7] = (uint32_t)((uint8_t)c->r[2]);  /* 0096b212 MOVZX EDI,DL */
    {   /* 0096b215 TEST byte ptr [EDI + ESI*0x1 + 0x1d],0x4 */
        uint32_t r_ = (rd8((c->r[7] + c->r[6] + 0x1du)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b21au; recomp_jump(c, 0x96b233u); return; }  /* 0096b21a JE 0x96b233 */
    c->eip = 0x96b21au; recomp_jump(c, 0x96b21cu); return;
}
__attribute__((noinline)) void fn_0096b21c(X86 *RECOMP_CTX c) {
    {   /* 0096b21c CMP DL,byte ptr [ECX] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b21eu; recomp_jump(c, 0x96b228u); return; }  /* 0096b21e JNE 0x96b228 */
    c->eip = 0x96b21eu; recomp_jump(c, 0x96b220u); return;
}
__attribute__((noinline)) void fn_0096b220(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 0096b220 MOV DL,byte ptr [EAX + 0x1] */
    {   /* 0096b223 CMP DL,byte ptr [ECX + 0x1] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8((c->r[1] + 0x1u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b226u; recomp_jump(c, 0x96b23cu); return; }  /* 0096b226 JE 0x96b23c */
    c->eip = 0x96b226u; recomp_jump(c, 0x96b228u); return;
}
__attribute__((noinline)) void fn_0096b228(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 0096b228 LEA EDX,dword ptr [EAX + 0x1] */
    {   /* 0096b22b CMP byte ptr [EDX],BL */
        uint32_t ad_ = c->r[2];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b22du; recomp_jump(c, 0x96b23cu); return; }  /* 0096b22d JE 0x96b23c */
    c->eip = 0x96b22du; recomp_jump(c, 0x96b22fu); return;
}
__attribute__((noinline)) void fn_0096b22f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0096b22f MOV EAX,EDX */
    c->eip = 0x96b231u; recomp_jump(c, 0x96b237u); return;  /* 0096b231 JMP 0x96b237 */
}
__attribute__((noinline)) void fn_0096b233(X86 *RECOMP_CTX c) {
    {   /* 0096b233 CMP DL,byte ptr [ECX] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b235u; recomp_jump(c, 0x96b23cu); return; }  /* 0096b235 JE 0x96b23c */
    c->eip = 0x96b235u; recomp_jump(c, 0x96b237u); return;
}
__attribute__((noinline)) void fn_0096b237(X86 *RECOMP_CTX c) {
    {   /* 0096b237 INC EAX */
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
    c->eip = 0x96b237u; recomp_jump(c, 0x96b238u); return;
}
__attribute__((noinline)) void fn_0096b238(X86 *RECOMP_CTX c) {
    {   /* 0096b238 CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b23au; recomp_jump(c, 0x96b210u); return; }  /* 0096b23a JNE 0x96b210 */
    c->eip = 0x96b23au; recomp_jump(c, 0x96b23cu); return;
}
__attribute__((noinline)) void fn_0096b23c(X86 *RECOMP_CTX c) {
    {   /* 0096b23c CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b23eu; recomp_jump(c, 0x96b254u); return; }  /* 0096b23e JNE 0x96b254 */
    c->eip = 0x96b23eu; recomp_jump(c, 0x96b240u); return;
}
__attribute__((noinline)) void fn_0096b240(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[1]));  /* 0096b240 MOVZX EAX,byte ptr [ECX] */
    {   /* 0096b243 TEST byte ptr [EAX + ESI*0x1 + 0x1d],0x4 */
        uint32_t r_ = (rd8((c->r[0] + c->r[6] + 0x1du)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b248u; recomp_jump(c, 0x96b24fu); return; }  /* 0096b248 JE 0x96b24f */
    c->eip = 0x96b248u; recomp_jump(c, 0x96b24au); return;
}
__attribute__((noinline)) void fn_0096b24a(X86 *RECOMP_CTX c) {
    {   /* 0096b24a INC ECX */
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
    {   /* 0096b24b CMP byte ptr [ECX],BL */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b24du; recomp_jump(c, 0x96b254u); return; }  /* 0096b24d JE 0x96b254 */
    c->eip = 0x96b24du; recomp_jump(c, 0x96b24fu); return;
}
__attribute__((noinline)) void fn_0096b24f(X86 *RECOMP_CTX c) {
    {   /* 0096b24f INC ECX */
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
    {   /* 0096b250 CMP byte ptr [ECX],BL */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b252u; recomp_jump(c, 0x96b20bu); return; }  /* 0096b252 JNE 0x96b20b */
    c->eip = 0x96b252u; recomp_jump(c, 0x96b254u); return;
}
__attribute__((noinline)) void fn_0096b254(X86 *RECOMP_CTX c) {
    {   /* 0096b254 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x96b254u; recomp_jump(c, 0x96b255u); return;
}
__attribute__((noinline)) void fn_0096b255(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0096b255 MOV AL,byte ptr [ECX] */
    {   /* 0096b257 NEG AL */
        uint32_t b_ = (uint8_t)c->r[0], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b259 SBB EAX,EAX */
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
    {   /* 0096b25b AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b25bu; recomp_jump(c, 0x96b25du); return;
}
__attribute__((noinline)) void fn_0096b25d(X86 *RECOMP_CTX c) {
    {   /* 0096b25d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0096b25e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0096b25f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b260 RET */
}
__attribute__((noinline)) void fn_0096b261(X86 *RECOMP_CTX c) {
    {   /* 0096b261 CALL 0x968038 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b266u);
        recomp_call(c, 0x968038u);
    }
    c->eip = 0x96b261u; recomp_jump(c, 0x96b266u); return;
}
__attribute__((noinline)) void fn_0096b266(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0096b266 MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0096b269 CMP EAX,dword ptr [0xb54a84] */
        uint32_t a_ = c->r[0], b_ = rd32(0xb54a84u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b26fu; recomp_jump(c, 0x96b276u); return; }  /* 0096b26f JE 0x96b276 */
    c->eip = 0x96b26fu; recomp_jump(c, 0x96b271u); return;
}
__attribute__((noinline)) void fn_0096b271(X86 *RECOMP_CTX c) {
    {   /* 0096b271 CALL 0x96addf */
        c->r[4] -= 4; wr32(c->r[4], 0x96b276u);
        recomp_call(c, 0x96addfu);
    }
    c->eip = 0x96b271u; recomp_jump(c, 0x96b276u); return;
}
__attribute__((noinline)) void fn_0096b276(X86 *RECOMP_CTX c) {
    {   /* 0096b276 PUSH dword ptr [ESP + 0x8] */
        uint32_t v_ = rd32((c->r[4] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b27a PUSH dword ptr [ESP + 0x8] */
        uint32_t v_ = rd32((c->r[4] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b27e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b27f CALL 0x96b1e5 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b284u);
        recomp_call(c, 0x96b1e5u);
    }
    c->eip = 0x96b27fu; recomp_jump(c, 0x96b284u); return;
}
__attribute__((noinline)) void fn_0096b284(X86 *RECOMP_CTX c) {
    {   /* 0096b284 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b287 RET */
}
__attribute__((noinline)) void fn_0096b288(X86 *RECOMP_CTX c) {
    {   /* 0096b288 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b289 MOV EBP,ESP */
    {   /* 0096b28b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b28c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0096b28d MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0096b290 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b292 CMP dword ptr [ESI + 0x8],EBX */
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
    if (!c->eflags_zf) { c->eip = 0x96b295u; recomp_jump(c, 0x96b2afu); return; }  /* 0096b295 JNE 0x96b2af */
    c->eip = 0x96b295u; recomp_jump(c, 0x96b297u); return;
}
__attribute__((noinline)) void fn_0096b297(X86 *RECOMP_CTX c) {
    {   /* 0096b297 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0096b29a MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 0096b29d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b29e CALL 0x972990 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b2a3u);
        recomp_call(c, 0x972990u);
    }
    c->eip = 0x96b29eu; recomp_jump(c, 0x96b2a3u); return;
}
__attribute__((noinline)) void fn_0096b2a3(X86 *RECOMP_CTX c) {
    {   /* 0096b2a3 ADD EAX,ESI */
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
    {   /* 0096b2a5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0096b2a6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0096b2a7 MOV CL,byte ptr [EAX] */
    {   /* 0096b2a9 NEG CL */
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
    {   /* 0096b2ab SBB ECX,ECX */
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
    c->eip = 0x96b2adu; recomp_jump(c, 0x96b307u); return;  /* 0096b2ad JMP 0x96b307 */
}
__attribute__((noinline)) void fn_0096b2af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0096b2af MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 0096b2b2 CMP byte ptr [ECX],BL */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b2b4u; recomp_jump(c, 0x96b301u); return; }  /* 0096b2b4 JE 0x96b301 */
    c->eip = 0x96b2b4u; recomp_jump(c, 0x96b2b6u); return;
}
__attribute__((noinline)) void fn_0096b2b6(X86 *RECOMP_CTX c) {
    {   /* 0096b2b6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x96b2b6u; recomp_jump(c, 0x96b2b7u); return;
}
__attribute__((noinline)) void fn_0096b2b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0096b2b7 MOV EAX,dword ptr [EBP + 0x10] */
    c->eip = 0x96b2bau; recomp_jump(c, 0x96b2e4u); return;  /* 0096b2ba JMP 0x96b2e4 */
}
__attribute__((noinline)) void fn_0096b2bc(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0096b2bc MOV DL,byte ptr [EAX] */
    c->r[7] = (uint32_t)((uint8_t)c->r[2]);  /* 0096b2be MOVZX EDI,DL */
    {   /* 0096b2c1 TEST byte ptr [EDI + ESI*0x1 + 0x1d],0x4 */
        uint32_t r_ = (rd8((c->r[7] + c->r[6] + 0x1du)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b2c6u; recomp_jump(c, 0x96b2dfu); return; }  /* 0096b2c6 JE 0x96b2df */
    c->eip = 0x96b2c6u; recomp_jump(c, 0x96b2c8u); return;
}
__attribute__((noinline)) void fn_0096b2c8(X86 *RECOMP_CTX c) {
    {   /* 0096b2c8 CMP DL,byte ptr [ECX] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b2cau; recomp_jump(c, 0x96b2d4u); return; }  /* 0096b2ca JNE 0x96b2d4 */
    c->eip = 0x96b2cau; recomp_jump(c, 0x96b2ccu); return;
}
__attribute__((noinline)) void fn_0096b2cc(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 0096b2cc MOV DL,byte ptr [EAX + 0x1] */
    {   /* 0096b2cf CMP DL,byte ptr [ECX + 0x1] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8((c->r[1] + 0x1u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b2d2u; recomp_jump(c, 0x96b2e8u); return; }  /* 0096b2d2 JE 0x96b2e8 */
    c->eip = 0x96b2d2u; recomp_jump(c, 0x96b2d4u); return;
}
__attribute__((noinline)) void fn_0096b2d4(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 0096b2d4 LEA EDX,dword ptr [EAX + 0x1] */
    {   /* 0096b2d7 CMP byte ptr [EDX],BL */
        uint32_t ad_ = c->r[2];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b2d9u; recomp_jump(c, 0x96b2e8u); return; }  /* 0096b2d9 JE 0x96b2e8 */
    c->eip = 0x96b2d9u; recomp_jump(c, 0x96b2dbu); return;
}
__attribute__((noinline)) void fn_0096b2db(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0096b2db MOV EAX,EDX */
    c->eip = 0x96b2ddu; recomp_jump(c, 0x96b2e3u); return;  /* 0096b2dd JMP 0x96b2e3 */
}
__attribute__((noinline)) void fn_0096b2df(X86 *RECOMP_CTX c) {
    {   /* 0096b2df CMP DL,byte ptr [ECX] */
        uint32_t a_ = (uint8_t)c->r[2], b_ = rd8(c->r[1]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b2e1u; recomp_jump(c, 0x96b2e8u); return; }  /* 0096b2e1 JE 0x96b2e8 */
    c->eip = 0x96b2e1u; recomp_jump(c, 0x96b2e3u); return;
}
__attribute__((noinline)) void fn_0096b2e3(X86 *RECOMP_CTX c) {
    {   /* 0096b2e3 INC EAX */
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
    c->eip = 0x96b2e3u; recomp_jump(c, 0x96b2e4u); return;
}
__attribute__((noinline)) void fn_0096b2e4(X86 *RECOMP_CTX c) {
    {   /* 0096b2e4 CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b2e6u; recomp_jump(c, 0x96b2bcu); return; }  /* 0096b2e6 JNE 0x96b2bc */
    c->eip = 0x96b2e6u; recomp_jump(c, 0x96b2e8u); return;
}
__attribute__((noinline)) void fn_0096b2e8(X86 *RECOMP_CTX c) {
    {   /* 0096b2e8 CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b2eau; recomp_jump(c, 0x96b300u); return; }  /* 0096b2ea JE 0x96b300 */
    c->eip = 0x96b2eau; recomp_jump(c, 0x96b2ecu); return;
}
__attribute__((noinline)) void fn_0096b2ec(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[1]));  /* 0096b2ec MOVZX EAX,byte ptr [ECX] */
    {   /* 0096b2ef TEST byte ptr [EAX + ESI*0x1 + 0x1d],0x4 */
        uint32_t r_ = (rd8((c->r[0] + c->r[6] + 0x1du)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b2f4u; recomp_jump(c, 0x96b2fbu); return; }  /* 0096b2f4 JE 0x96b2fb */
    c->eip = 0x96b2f4u; recomp_jump(c, 0x96b2f6u); return;
}
__attribute__((noinline)) void fn_0096b2f6(X86 *RECOMP_CTX c) {
    {   /* 0096b2f6 INC ECX */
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
    {   /* 0096b2f7 CMP byte ptr [ECX],BL */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b2f9u; recomp_jump(c, 0x96b300u); return; }  /* 0096b2f9 JE 0x96b300 */
    c->eip = 0x96b2f9u; recomp_jump(c, 0x96b2fbu); return;
}
__attribute__((noinline)) void fn_0096b2fb(X86 *RECOMP_CTX c) {
    {   /* 0096b2fb INC ECX */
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
    {   /* 0096b2fc CMP byte ptr [ECX],BL */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b2feu; recomp_jump(c, 0x96b2b7u); return; }  /* 0096b2fe JNE 0x96b2b7 */
    c->eip = 0x96b2feu; recomp_jump(c, 0x96b300u); return;
}
__attribute__((noinline)) void fn_0096b300(X86 *RECOMP_CTX c) {
    {   /* 0096b300 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x96b300u; recomp_jump(c, 0x96b301u); return;
}
__attribute__((noinline)) void fn_0096b301(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0096b301 MOV AL,byte ptr [ECX] */
    {   /* 0096b303 NEG AL */
        uint32_t b_ = (uint8_t)c->r[0], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b305 SBB EAX,EAX */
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
    c->eip = 0x96b305u; recomp_jump(c, 0x96b307u); return;
}
__attribute__((noinline)) void fn_0096b307(X86 *RECOMP_CTX c) {
    {   /* 0096b307 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0096b308 AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b30a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0096b30b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b30c RET */
}
__attribute__((noinline)) void fn_0096b30d(X86 *RECOMP_CTX c) {
    {   /* 0096b30d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b30e MOV EBP,ESP */
    {   /* 0096b310 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b311 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b313 CALL 0x968038 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b318u);
        recomp_call(c, 0x968038u);
    }
    c->eip = 0x96b313u; recomp_jump(c, 0x96b318u); return;
}
__attribute__((noinline)) void fn_0096b318(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0096b318 MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0096b31b CMP EAX,dword ptr [0xb54a84] */
        uint32_t a_ = c->r[0], b_ = rd32(0xb54a84u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b321u; recomp_jump(c, 0x96b328u); return; }  /* 0096b321 JE 0x96b328 */
    c->eip = 0x96b321u; recomp_jump(c, 0x96b323u); return;
}
__attribute__((noinline)) void fn_0096b323(X86 *RECOMP_CTX c) {
    {   /* 0096b323 CALL 0x96addf */
        c->r[4] -= 4; wr32(c->r[4], 0x96b328u);
        recomp_call(c, 0x96addfu);
    }
    c->eip = 0x96b323u; recomp_jump(c, 0x96b328u); return;
}
__attribute__((noinline)) void fn_0096b328(X86 *RECOMP_CTX c) {
    {   /* 0096b328 CMP dword ptr [EAX + 0x8],ESI */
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
    if (!c->eflags_zf) { c->eip = 0x96b32bu; recomp_jump(c, 0x96b334u); return; }  /* 0096b32b JNE 0x96b334 */
    c->eip = 0x96b32bu; recomp_jump(c, 0x96b32du); return;
}
__attribute__((noinline)) void fn_0096b32d(X86 *RECOMP_CTX c) {
    {   /* 0096b32d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0096b32e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x96b32fu; recomp_jump(c, 0x962650u); return;  /* 0096b32f JMP 0x962650 */
}
__attribute__((noinline)) void fn_0096b334(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0096b334 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0096b337 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b338 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x96b338u; recomp_jump(c, 0x96b339u); return;
}
__attribute__((noinline)) void fn_0096b339(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[2])) & 0xffu);  /* 0096b339 MOV BL,byte ptr [EDX] */
    c->r[1] = (uint32_t)((uint8_t)c->r[3]);  /* 0096b33b MOVZX ECX,BL */
    c->r[7] = (uint32_t)((uint8_t)c->r[1]);  /* 0096b33e MOVZX EDI,CL */
    {   /* 0096b341 TEST byte ptr [EDI + EAX*0x1 + 0x1d],0x4 */
        uint32_t r_ = (rd8((c->r[7] + c->r[0] + 0x1du)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b346u; recomp_jump(c, 0x96b365u); return; }  /* 0096b346 JE 0x96b365 */
    c->eip = 0x96b346u; recomp_jump(c, 0x96b348u); return;
}
__attribute__((noinline)) void fn_0096b348(X86 *RECOMP_CTX c) {
    {   /* 0096b348 INC EDX */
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
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[2])) & 0xffu);  /* 0096b349 MOV BL,byte ptr [EDX] */
    {   /* 0096b34b TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b34du; recomp_jump(c, 0x96b361u); return; }  /* 0096b34d JE 0x96b361 */
    c->eip = 0x96b34du; recomp_jump(c, 0x96b34fu); return;
}
__attribute__((noinline)) void fn_0096b34f(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)((uint8_t)c->r[3]);  /* 0096b34f MOVZX EDI,BL */
    c->r[1] = shl32_f(c, c->r[1], 0x8u);  /* 0096b352 SHL ECX,0x8 */
    {   /* 0096b355 OR ECX,EDI */
        uint32_t r_ = (c->r[1] | c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b357 CMP dword ptr [EBP + 0xc],ECX */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x96b35au; recomp_jump(c, 0x96b36cu); return; }  /* 0096b35a JNE 0x96b36c */
    c->eip = 0x96b35au; recomp_jump(c, 0x96b35cu); return;
}
__attribute__((noinline)) void fn_0096b35c(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[2] + 0xffffffffu);  /* 0096b35c LEA ESI,dword ptr [EDX + -0x1] */
    c->eip = 0x96b35fu; recomp_jump(c, 0x96b36cu); return;  /* 0096b35f JMP 0x96b36c */
}
__attribute__((noinline)) void fn_0096b361(X86 *RECOMP_CTX c) {
    {   /* 0096b361 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b363u; recomp_jump(c, 0x96b368u); return;  /* 0096b363 JMP 0x96b368 */
}
__attribute__((noinline)) void fn_0096b365(X86 *RECOMP_CTX c) {
    {   /* 0096b365 CMP dword ptr [EBP + 0xc],ECX */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    c->eip = 0x96b365u; recomp_jump(c, 0x96b368u); return;
}
__attribute__((noinline)) void fn_0096b368(X86 *RECOMP_CTX c) {
    if (!c->eflags_zf) { c->eip = 0x96b368u; recomp_jump(c, 0x96b36cu); return; }  /* 0096b368 JNE 0x96b36c */
    c->eip = 0x96b368u; recomp_jump(c, 0x96b36au); return;
}
__attribute__((noinline)) void fn_0096b36a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[2];  /* 0096b36a MOV ESI,EDX */
    c->eip = 0x96b36au; recomp_jump(c, 0x96b36cu); return;
}
__attribute__((noinline)) void fn_0096b36c(X86 *RECOMP_CTX c) {
    {   /* 0096b36c INC EDX */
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
    {   /* 0096b36d TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b36fu; recomp_jump(c, 0x96b339u); return; }  /* 0096b36f JNE 0x96b339 */
    c->eip = 0x96b36fu; recomp_jump(c, 0x96b371u); return;
}
__attribute__((noinline)) void fn_0096b371(X86 *RECOMP_CTX c) {
    {   /* 0096b371 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0096b372 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = c->r[6];  /* 0096b373 MOV EAX,ESI */
    {   /* 0096b375 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0096b376 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b377 RET */
}
__attribute__((noinline)) void fn_0096b378(X86 *RECOMP_CTX c) {
    {   /* 0096b378 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b379 MOV EBP,ESP */
    {   /* 0096b37b SUB ESP,0x24 */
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
    {   /* 0096b37e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0096b37f MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0096b382 SUB ESI,0x76c */
        uint32_t a_ = c->r[6], b_ = 0x76cu;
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
    {   /* 0096b388 CMP ESI,0x46 */
        uint32_t a_ = c->r[6], b_ = 0x46u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x96b38bu; recomp_jump(c, 0x96b480u); return; }  /* 0096b38b JL 0x96b480 */
    c->eip = 0x96b38bu; recomp_jump(c, 0x96b391u); return;
}
__attribute__((noinline)) void fn_0096b391(X86 *RECOMP_CTX c) {
    {   /* 0096b391 CMP ESI,0x8a */
        uint32_t a_ = c->r[6], b_ = 0x8au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x96b397u; recomp_jump(c, 0x96b480u); return; }  /* 0096b397 JG 0x96b480 */
    c->eip = 0x96b397u; recomp_jump(c, 0x96b39du); return;
}
__attribute__((noinline)) void fn_0096b39d(X86 *RECOMP_CTX c) {
    {   /* 0096b39d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b39e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[6];  /* 0096b39f MOV EAX,ESI */
    {   /* 0096b3a1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0096b3a3 CDQ */
    {   /* 0096b3a4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0096b3a5 IDIV EBX */
        idiv32(c, (uint32_t)(c->r[3]), 0x96b3a5u);
        if (reob_fault) return;
    }
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0096b3a7 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[7] = rd32((c->r[1] * 4u + 0xad44a0u));  /* 0096b3aa MOV EDI,dword ptr [ECX*0x4 + 0xad44a0] */
    {   /* 0096b3b1 ADD EDI,dword ptr [EBP + 0x10] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[5] + 0x10u));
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
    {   /* 0096b3b4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b3b6u; recomp_jump(c, 0x96b3c4u); return; }  /* 0096b3b6 JNE 0x96b3c4 */
    c->eip = 0x96b3b6u; recomp_jump(c, 0x96b3b8u); return;
}
__attribute__((noinline)) void fn_0096b3b8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0096b3b8 MOV EAX,ESI */
    {   /* 0096b3ba PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0096b3bc CDQ */
    {   /* 0096b3bd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0096b3be IDIV EBX */
        idiv32(c, (uint32_t)(c->r[3]), 0x96b3beu);
        if (reob_fault) return;
    }
    {   /* 0096b3c0 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b3c2u; recomp_jump(c, 0x96b3d6u); return; }  /* 0096b3c2 JNE 0x96b3d6 */
    c->eip = 0x96b3c2u; recomp_jump(c, 0x96b3c4u); return;
}
__attribute__((noinline)) void fn_0096b3c4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x76cu);  /* 0096b3c4 LEA EAX,dword ptr [ESI + 0x76c] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0096b3ca CDQ */
    c->r[3] = 0x190u;  /* 0096b3cb MOV EBX,0x190 */
    {   /* 0096b3d0 IDIV EBX */
        idiv32(c, (uint32_t)(c->r[3]), 0x96b3d0u);
        if (reob_fault) return;
    }
    {   /* 0096b3d2 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b3d4u; recomp_jump(c, 0x96b3dcu); return; }  /* 0096b3d4 JNE 0x96b3dc */
    c->eip = 0x96b3d4u; recomp_jump(c, 0x96b3d6u); return;
}
__attribute__((noinline)) void fn_0096b3d6(X86 *RECOMP_CTX c) {
    {   /* 0096b3d6 CMP ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x96b3d9u; recomp_jump(c, 0x96b3dcu); return; }  /* 0096b3d9 JLE 0x96b3dc */
    c->eip = 0x96b3d9u; recomp_jump(c, 0x96b3dbu); return;
}
__attribute__((noinline)) void fn_0096b3db(X86 *RECOMP_CTX c) {
    {   /* 0096b3db INC EDI */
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
    c->eip = 0x96b3dbu; recomp_jump(c, 0x96b3dcu); return;
}
__attribute__((noinline)) void fn_0096b3dc(X86 *RECOMP_CTX c) {
    {   /* 0096b3dc CALL 0x972fbd */
        c->r[4] -= 4; wr32(c->r[4], 0x96b3e1u);
        recomp_call(c, 0x972fbdu);
    }
    c->eip = 0x96b3dcu; recomp_jump(c, 0x96b3e1u); return;
}
__attribute__((noinline)) void fn_0096b3e1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x12bu);  /* 0096b3e1 LEA EAX,dword ptr [ESI + 0x12b] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0096b3e7 CDQ */
    c->r[3] = 0x190u;  /* 0096b3e8 MOV EBX,0x190 */
    {   /* 0096b3ed IDIV EBX */
        idiv32(c, (uint32_t)(c->r[3]), 0x96b3edu);
        if (reob_fault) return;
    }
    c->r[1] = (c->r[6] + 0xffffffffu);  /* 0096b3ef LEA ECX,dword ptr [ESI + -0x1] */
    {   /* 0096b3f2 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[6]));  /* 0096b3f4 MOV dword ptr [EBP + -0x10],ESI */
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[7]));  /* 0096b3f7 MOV dword ptr [EBP + -0x8],EDI */
    c->r[3] = c->r[0];  /* 0096b3fa MOV EBX,EAX */
    c->r[0] = c->r[1];  /* 0096b3fc MOV EAX,ECX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0096b3fe CDQ */
    {   /* 0096b3ff POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0096b400 IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x96b400u);
        if (reob_fault) return;
    }
    {   /* 0096b402 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b404 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 0096b405 SUB EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    c->r[0] = (c->r[6] + 0xffffffffu);  /* 0096b407 LEA EAX,dword ptr [ESI + -0x1] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0096b40a CDQ */
    {   /* 0096b40b IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x96b40bu);
        if (reob_fault) return;
    }
    c->r[2] = rd32((c->r[5] + 0x18u));  /* 0096b40d MOV EDX,dword ptr [EBP + 0x18] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[2]));  /* 0096b410 MOV dword ptr [EBP + -0x20],EDX */
    c->r[1] = c->r[0];  /* 0096b413 MOV ECX,EAX */
    c->r[0] = c->r[6];  /* 0096b415 MOV EAX,ESI */
    c->r[0] = imul2_32_f(c, c->r[0], 0x16du);  /* 0096b417 IMUL EAX,EAX,0x16d */
    {   /* 0096b41d ADD ECX,EDI */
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
    {   /* 0096b41f ADD ECX,EBX */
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
    {   /* 0096b421 ADD EAX,ECX */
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
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0096b423 MOV ESI,dword ptr [EBP + 0xc] */
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 0096b426 LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 0096b429 MOV EAX,dword ptr [EBP + 0x14] */
    c->r[3] = (c->r[0] + c->r[1] * 8u);  /* 0096b42c LEA EBX,dword ptr [EAX + ECX*0x8] */
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 0096b42f MOV ECX,dword ptr [EBP + 0x1c] */
    c->r[3] = imul2_32_f(c, c->r[3], 0x3cu);  /* 0096b432 IMUL EBX,EBX,0x3c */
    {   /* 0096b435 ADD EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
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
    c->r[3] = imul2_32_f(c, c->r[3], 0x3cu);  /* 0096b437 IMUL EBX,EBX,0x3c */
    {   /* 0096b43a ADD EBX,dword ptr [0xad43c0] */
        uint32_t a_ = c->r[3], b_ = rd32(0xad43c0u);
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
    {   /* 0096b440 DEC ESI */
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
    {   /* 0096b441 CMP dword ptr [EBP + 0x20],0x1 */
        uint32_t ad_ = (c->r[5] + 0x20u);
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
    c->r[3] = (c->r[3] + c->r[1] + 0x7c558180u);  /* 0096b445 LEA EBX,dword ptr [EBX + ECX*0x1 + 0x7c558180] */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0096b44c MOV dword ptr [EBP + -0x14],ESI */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 0096b44f MOV dword ptr [EBP + -0x1c],EAX */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[1]));  /* 0096b452 MOV dword ptr [EBP + -0x24],ECX */
    if (c->eflags_zf) { c->eip = 0x96b455u; recomp_jump(c, 0x96b474u); return; }  /* 0096b455 JE 0x96b474 */
    c->eip = 0x96b455u; recomp_jump(c, 0x96b457u); return;
}
__attribute__((noinline)) void fn_0096b457(X86 *RECOMP_CTX c) {
    {   /* 0096b457 CMP dword ptr [EBP + 0x20],-0x1 */
        uint32_t ad_ = (c->r[5] + 0x20u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b45bu; recomp_jump(c, 0x96b47au); return; }  /* 0096b45b JNE 0x96b47a */
    c->eip = 0x96b45bu; recomp_jump(c, 0x96b45du); return;
}
__attribute__((noinline)) void fn_0096b45d(X86 *RECOMP_CTX c) {
    {   /* 0096b45d CMP dword ptr [0xad43c4],0x0 */
        uint32_t ad_ = 0xad43c4u;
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
    if (c->eflags_zf) { c->eip = 0x96b464u; recomp_jump(c, 0x96b47au); return; }  /* 0096b464 JE 0x96b47a */
    c->eip = 0x96b464u; recomp_jump(c, 0x96b466u); return;
}
__attribute__((noinline)) void fn_0096b466(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffdcu);  /* 0096b466 LEA EAX,dword ptr [EBP + -0x24] */
    {   /* 0096b469 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b46a CALL 0x973009 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b46fu);
        recomp_call(c, 0x973009u);
    }
    c->eip = 0x96b46au; recomp_jump(c, 0x96b46fu); return;
}
__attribute__((noinline)) void fn_0096b46f(X86 *RECOMP_CTX c) {
    {   /* 0096b46f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b471 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x96b472u; recomp_jump(c, 0x96b47au); return; }  /* 0096b472 JE 0x96b47a */
    c->eip = 0x96b472u; recomp_jump(c, 0x96b474u); return;
}
__attribute__((noinline)) void fn_0096b474(X86 *RECOMP_CTX c) {
    {   /* 0096b474 ADD EBX,dword ptr [0xad43c8] */
        uint32_t a_ = c->r[3], b_ = rd32(0xad43c8u);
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
    c->eip = 0x96b474u; recomp_jump(c, 0x96b47au); return;
}
__attribute__((noinline)) void fn_0096b47a(X86 *RECOMP_CTX c) {
    {   /* 0096b47a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 0096b47b MOV EAX,EBX */
    {   /* 0096b47d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x96b47eu; recomp_jump(c, 0x96b483u); return;  /* 0096b47e JMP 0x96b483 */
}
__attribute__((noinline)) void fn_0096b480(X86 *RECOMP_CTX c) {
    {   /* 0096b480 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b480u; recomp_jump(c, 0x96b483u); return;
}
__attribute__((noinline)) void fn_0096b483(X86 *RECOMP_CTX c) {
    {   /* 0096b483 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0096b484 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b485 RET */
}
__attribute__((noinline)) void fn_0096b486(X86 *RECOMP_CTX c) {
    {   /* 0096b486 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b487 MOV EBP,ESP */
    {   /* 0096b489 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0096b48a MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0096b48d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b48f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x96b490u; recomp_jump(c, 0x96b51fu); return; }  /* 0096b490 JE 0x96b51f */
    c->eip = 0x96b490u; recomp_jump(c, 0x96b496u); return;
}
__attribute__((noinline)) void fn_0096b496(X86 *RECOMP_CTX c) {
    {   /* 0096b496 CMP byte ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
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
    if (c->eflags_zf) { c->eip = 0x96b499u; recomp_jump(c, 0x96b51fu); return; }  /* 0096b499 JE 0x96b51f */
    c->eip = 0x96b499u; recomp_jump(c, 0x96b49fu); return;
}
__attribute__((noinline)) void fn_0096b49f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0096b49f MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0096b4a2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b4a4u; recomp_jump(c, 0x96b4cbu); return; }  /* 0096b4a4 JNE 0x96b4cb */
    c->eip = 0x96b4a4u; recomp_jump(c, 0x96b4a6u); return;
}
__attribute__((noinline)) void fn_0096b4a6(X86 *RECOMP_CTX c) {
    {   /* 0096b4a6 PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b4ab CALL 0x9600a7 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b4b0u);
        recomp_call(c, 0x9600a7u);
    }
    c->eip = 0x96b4abu; recomp_jump(c, 0x96b4b0u); return;
}
__attribute__((noinline)) void fn_0096b4b0(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0096b4b0 MOV EDI,EAX */
    {   /* 0096b4b2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b4b4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x96b4b5u; recomp_jump(c, 0x96b4c4u); return; }  /* 0096b4b5 JNE 0x96b4c4 */
    c->eip = 0x96b4b5u; recomp_jump(c, 0x96b4b7u); return;
}
__attribute__((noinline)) void fn_0096b4b7(X86 *RECOMP_CTX c) {
    {   /* 0096b4b7 CALL 0x96315b */
        c->r[4] -= 4; wr32(c->r[4], 0x96b4bcu);
        recomp_call(c, 0x96315bu);
    }
    c->eip = 0x96b4b7u; recomp_jump(c, 0x96b4bcu); return;
}
__attribute__((noinline)) void fn_0096b4bc(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0xcu));  /* 0096b4bc MOV dword ptr [EAX],0xc */
    c->eip = 0x96b4c2u; recomp_jump(c, 0x96b4f7u); return;  /* 0096b4c2 JMP 0x96b4f7 */
}
__attribute__((noinline)) void fn_0096b4c4(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x10u), (uint32_t)(0x104u));  /* 0096b4c4 MOV dword ptr [EBP + 0x10],0x104 */
    c->eip = 0x96b4c4u; recomp_jump(c, 0x96b4cbu); return;
}
__attribute__((noinline)) void fn_0096b4cb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xcu);  /* 0096b4cb LEA EAX,dword ptr [EBP + 0xc] */
    {   /* 0096b4ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b4cf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b4d0 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b4d3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b4d4 CALL dword ptr [0x9eb1ec] */
        uint32_t t_ = rd32(0x9eb1ecu);
        c->r[4] -= 4; wr32(c->r[4], 0x96b4dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x96b4d4u; recomp_jump(c, 0x96b4dau); return;
}
__attribute__((noinline)) void fn_0096b4da(X86 *RECOMP_CTX c) {
    {   /* 0096b4da CMP EAX,dword ptr [EBP + 0x10] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0x10u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x96b4ddu; recomp_jump(c, 0x96b4fbu); return; }  /* 0096b4dd JB 0x96b4fb */
    c->eip = 0x96b4ddu; recomp_jump(c, 0x96b4dfu); return;
}
__attribute__((noinline)) void fn_0096b4df(X86 *RECOMP_CTX c) {
    {   /* 0096b4df CMP dword ptr [EBP + 0x8],0x0 */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x96b4e3u; recomp_jump(c, 0x96b4ecu); return; }  /* 0096b4e3 JNE 0x96b4ec */
    c->eip = 0x96b4e3u; recomp_jump(c, 0x96b4e5u); return;
}
__attribute__((noinline)) void fn_0096b4e5(X86 *RECOMP_CTX c) {
    {   /* 0096b4e5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b4e6 CALL 0x9600b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b4ebu);
        recomp_call(c, 0x9600b9u);
    }
    c->eip = 0x96b4e6u; recomp_jump(c, 0x96b4ebu); return;
}
__attribute__((noinline)) void fn_0096b4eb(X86 *RECOMP_CTX c) {
    {   /* 0096b4eb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x96b4ebu; recomp_jump(c, 0x96b4ecu); return;
}
__attribute__((noinline)) void fn_0096b4ec(X86 *RECOMP_CTX c) {
    {   /* 0096b4ec CALL 0x96315b */
        c->r[4] -= 4; wr32(c->r[4], 0x96b4f1u);
        recomp_call(c, 0x96315bu);
    }
    c->eip = 0x96b4ecu; recomp_jump(c, 0x96b4f1u); return;
}
__attribute__((noinline)) void fn_0096b4f1(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x22u));  /* 0096b4f1 MOV dword ptr [EAX],0x22 */
    c->eip = 0x96b4f1u; recomp_jump(c, 0x96b4f7u); return;
}
__attribute__((noinline)) void fn_0096b4f7(X86 *RECOMP_CTX c) {
    {   /* 0096b4f7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b4f9u; recomp_jump(c, 0x96b52cu); return;  /* 0096b4f9 JMP 0x96b52c */
}
__attribute__((noinline)) void fn_0096b4fb(X86 *RECOMP_CTX c) {
    {   /* 0096b4fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b4fdu; recomp_jump(c, 0x96b51bu); return; }  /* 0096b4fd JNE 0x96b51b */
    c->eip = 0x96b4fdu; recomp_jump(c, 0x96b4ffu); return;
}
__attribute__((noinline)) void fn_0096b4ff(X86 *RECOMP_CTX c) {
    {   /* 0096b4ff CMP dword ptr [EBP + 0x8],EAX */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x96b502u; recomp_jump(c, 0x96b50bu); return; }  /* 0096b502 JNE 0x96b50b */
    c->eip = 0x96b502u; recomp_jump(c, 0x96b504u); return;
}
__attribute__((noinline)) void fn_0096b504(X86 *RECOMP_CTX c) {
    {   /* 0096b504 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b505 CALL 0x9600b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b50au);
        recomp_call(c, 0x9600b9u);
    }
    c->eip = 0x96b505u; recomp_jump(c, 0x96b50au); return;
}
__attribute__((noinline)) void fn_0096b50a(X86 *RECOMP_CTX c) {
    {   /* 0096b50a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x96b50au; recomp_jump(c, 0x96b50bu); return;
}
__attribute__((noinline)) void fn_0096b50b(X86 *RECOMP_CTX c) {
    {   /* 0096b50b CALL dword ptr [0x9eb110] */
        uint32_t t_ = rd32(0x9eb110u);
        c->r[4] -= 4; wr32(c->r[4], 0x96b511u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x96b50bu; recomp_jump(c, 0x96b511u); return;
}
__attribute__((noinline)) void fn_0096b511(X86 *RECOMP_CTX c) {
    {   /* 0096b511 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b512 CALL 0x96316d */
        c->r[4] -= 4; wr32(c->r[4], 0x96b517u);
        recomp_call(c, 0x96316du);
    }
    c->eip = 0x96b512u; recomp_jump(c, 0x96b517u); return;
}
__attribute__((noinline)) void fn_0096b517(X86 *RECOMP_CTX c) {
    {   /* 0096b517 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b519u; recomp_jump(c, 0x96b52bu); return;  /* 0096b519 JMP 0x96b52b */
}
__attribute__((noinline)) void fn_0096b51b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0096b51b MOV EAX,EDI */
    c->eip = 0x96b51du; recomp_jump(c, 0x96b52cu); return;  /* 0096b51d JMP 0x96b52c */
}
__attribute__((noinline)) void fn_0096b51f(X86 *RECOMP_CTX c) {
    {   /* 0096b51f PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b522 PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b525 CALL 0x973169 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b52au);
        recomp_call(c, 0x973169u);
    }
    c->eip = 0x96b525u; recomp_jump(c, 0x96b52au); return;
}
__attribute__((noinline)) void fn_0096b52a(X86 *RECOMP_CTX c) {
    {   /* 0096b52a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x96b52au; recomp_jump(c, 0x96b52bu); return;
}
__attribute__((noinline)) void fn_0096b52b(X86 *RECOMP_CTX c) {
    {   /* 0096b52b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x96b52bu; recomp_jump(c, 0x96b52cu); return;
}
__attribute__((noinline)) void fn_0096b52c(X86 *RECOMP_CTX c) {
    {   /* 0096b52c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0096b52d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0096b52e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b52f RET */
}
__attribute__((noinline)) void fn_0096b530(X86 *RECOMP_CTX c) {
    {   /* 0096b530 PUSH 0x120 */
        uint32_t v_ = 0x120u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b535 PUSH 0xa61870 */
        uint32_t v_ = 0xa61870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b53a CALL 0x966478 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b53fu);
        recomp_call(c, 0x966478u);
    }
    c->eip = 0x96b53au; recomp_jump(c, 0x96b53fu); return;
}
__attribute__((noinline)) void fn_0096b53f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad3404u);  /* 0096b53f MOV EAX,dword ptr [0xad3404] */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 0096b544 MOV dword ptr [EBP + -0x1c],EAX */
    c->r[7] = (c->r[5] + 0xfffffedcu);  /* 0096b547 LEA EDI,dword ptr [EBP + -0x124] */
    {   /* 0096b54d AND dword ptr [EBP + -0x128],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffed8u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[7];  /* 0096b554 MOV EAX,EDI */
    {   /* 0096b556 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b557 PUSH 0x105 */
        uint32_t v_ = 0x105u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b55c CALL dword ptr [0x9eb100] */
        uint32_t t_ = rd32(0x9eb100u);
        c->r[4] -= 4; wr32(c->r[4], 0x96b562u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x96b55cu; recomp_jump(c, 0x96b562u); return;
}
__attribute__((noinline)) void fn_0096b562(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0096b562 MOV ESI,EAX */
    wr32((c->r[5] + 0xfffffed4u), (uint32_t)(c->r[6]));  /* 0096b564 MOV dword ptr [EBP + -0x12c],ESI */
    {   /* 0096b56a CMP ESI,0x104 */
        uint32_t a_ = c->r[6], b_ = 0x104u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x96b570u; recomp_jump(c, 0x96b5d4u); return; }  /* 0096b570 JLE 0x96b5d4 */
    c->eip = 0x96b570u; recomp_jump(c, 0x96b572u); return;
}
__attribute__((noinline)) void fn_0096b572(X86 *RECOMP_CTX c) {
    {   /* 0096b572 AND dword ptr [EBP + -0x4],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x1u);  /* 0096b576 LEA EAX,dword ptr [ESI + 0x1] */
    {   /* 0096b579 ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 0096b57c AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b57f CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b584u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x96b57fu; recomp_jump(c, 0x96b584u); return;
}
__attribute__((noinline)) void fn_0096b584(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[4]));  /* 0096b584 MOV dword ptr [EBP + -0x18],ESP */
    c->r[7] = c->r[4];  /* 0096b587 MOV EDI,ESP */
    wr32((c->r[5] + 0xfffffed0u), (uint32_t)(c->r[7]));  /* 0096b589 MOV dword ptr [EBP + -0x130],EDI */
    c->eip = 0x96b58fu; recomp_jump(c, 0x96b5c1u); return;  /* 0096b58f JMP 0x96b5c1 */
}
__attribute__((noinline)) void fn_0096b5c1(X86 *RECOMP_CTX c) {
    {   /* 0096b5c1 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b5c5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b5c7u; recomp_jump(c, 0x96b5d4u); return; }  /* 0096b5c7 JE 0x96b5d4 */
    c->eip = 0x96b5c7u; recomp_jump(c, 0x96b5c9u); return;
}
__attribute__((noinline)) void fn_0096b5c9(X86 *RECOMP_CTX c) {
    {   /* 0096b5c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b5ca INC ESI */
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
    {   /* 0096b5cb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b5cc CALL dword ptr [0x9eb100] */
        uint32_t t_ = rd32(0x9eb100u);
        c->r[4] -= 4; wr32(c->r[4], 0x96b5d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x96b5ccu; recomp_jump(c, 0x96b5d2u); return;
}
__attribute__((noinline)) void fn_0096b5d2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0096b5d2 MOV ESI,EAX */
    c->eip = 0x96b5d2u; recomp_jump(c, 0x96b5d4u); return;
}
__attribute__((noinline)) void fn_0096b5d4(X86 *RECOMP_CTX c) {
    {   /* 0096b5d4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b5d6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b5d8u; recomp_jump(c, 0x96b5efu); return; }  /* 0096b5d8 JE 0x96b5ef */
    c->eip = 0x96b5d8u; recomp_jump(c, 0x96b5dau); return;
}
__attribute__((noinline)) void fn_0096b5da(X86 *RECOMP_CTX c) {
    {   /* 0096b5da CMP byte ptr [EDI + 0x1],0x3a */
        uint32_t ad_ = (c->r[7] + 0x1u);
        uint32_t a_ = rd8(ad_), b_ = 0x3au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b5deu; recomp_jump(c, 0x96b5efu); return; }  /* 0096b5de JNE 0x96b5ef */
    c->eip = 0x96b5deu; recomp_jump(c, 0x96b5e0u); return;
}
__attribute__((noinline)) void fn_0096b5e0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8(c->r[7]));  /* 0096b5e0 MOVZX EAX,byte ptr [EDI] */
    {   /* 0096b5e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b5e4 CALL 0x9639a8 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b5e9u);
        recomp_call(c, 0x9639a8u);
    }
    c->eip = 0x96b5e4u; recomp_jump(c, 0x96b5e9u); return;
}
__attribute__((noinline)) void fn_0096b5e9(X86 *RECOMP_CTX c) {
    {   /* 0096b5e9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[3] = c->r[0];  /* 0096b5ea MOV EBX,EAX */
    {   /* 0096b5ec SUB EBX,0x40 */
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
    c->eip = 0x96b5ecu; recomp_jump(c, 0x96b5efu); return;
}
__attribute__((noinline)) void fn_0096b5ef(X86 *RECOMP_CTX c) {
    {   /* 0096b5ef CMP dword ptr [EBP + -0x128],0x0 */
        uint32_t ad_ = (c->r[5] + 0xfffffed8u);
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
    if (c->eflags_zf) { c->eip = 0x96b5f6u; recomp_jump(c, 0x96b5ffu); return; }  /* 0096b5f6 JE 0x96b5ff */
    c->eip = 0x96b5f6u; recomp_jump(c, 0x96b5f8u); return;
}
__attribute__((noinline)) void fn_0096b5f8(X86 *RECOMP_CTX c) {
    {   /* 0096b5f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b5f9 CALL 0x9600b9 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b5feu);
        recomp_call(c, 0x9600b9u);
    }
    c->eip = 0x96b5f9u; recomp_jump(c, 0x96b5feu); return;
}
__attribute__((noinline)) void fn_0096b5fe(X86 *RECOMP_CTX c) {
    {   /* 0096b5fe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x96b5feu; recomp_jump(c, 0x96b5ffu); return;
}
__attribute__((noinline)) void fn_0096b5ff(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0096b5ff MOV EAX,EBX */
    c->r[4] = (c->r[5] + 0xfffffec4u);  /* 0096b601 LEA ESP,dword ptr [EBP + -0x13c] */
    c->r[1] = rd32((c->r[5] + 0xffffffe4u));  /* 0096b607 MOV ECX,dword ptr [EBP + -0x1c] */
    {   /* 0096b60a CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x96b60fu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x96b60au; recomp_jump(c, 0x96b60fu); return;
}
__attribute__((noinline)) void fn_0096b60f(X86 *RECOMP_CTX c) {
    {   /* 0096b60f CALL 0x9664b3 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b614u);
        recomp_call(c, 0x9664b3u);
    }
    c->eip = 0x96b60fu; recomp_jump(c, 0x96b614u); return;
}
__attribute__((noinline)) void fn_0096b614(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b614 RET */
}
__attribute__((noinline)) void fn_0096b615(X86 *RECOMP_CTX c) {
    {   /* 0096b615 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b616 MOV EBP,ESP */
    {   /* 0096b618 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b619 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b61a CALL 0x968038 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b61fu);
        recomp_call(c, 0x968038u);
    }
    c->eip = 0x96b61au; recomp_jump(c, 0x96b61fu); return;
}
__attribute__((noinline)) void fn_0096b61f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0096b61f MOV EAX,dword ptr [EAX + 0x60] */
    {   /* 0096b622 CMP EAX,dword ptr [0xb54a84] */
        uint32_t a_ = c->r[0], b_ = rd32(0xb54a84u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b628u; recomp_jump(c, 0x96b62fu); return; }  /* 0096b628 JE 0x96b62f */
    c->eip = 0x96b628u; recomp_jump(c, 0x96b62au); return;
}
__attribute__((noinline)) void fn_0096b62a(X86 *RECOMP_CTX c) {
    {   /* 0096b62a CALL 0x96addf */
        c->r[4] -= 4; wr32(c->r[4], 0x96b62fu);
        recomp_call(c, 0x96addfu);
    }
    c->eip = 0x96b62au; recomp_jump(c, 0x96b62fu); return;
}
__attribute__((noinline)) void fn_0096b62f(X86 *RECOMP_CTX c) {
    {   /* 0096b62f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0096b630 MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 0096b633 CMP EBX,0xff */
        uint32_t a_ = c->r[3], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x96b639u; recomp_jump(c, 0x96b684u); return; }  /* 0096b639 JBE 0x96b684 */
    c->eip = 0x96b639u; recomp_jump(c, 0x96b63bu); return;
}
__attribute__((noinline)) void fn_0096b63b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0096b63b MOV ECX,EBX */
    c->r[1] = shr32_f(c, c->r[1], 0x8u);  /* 0096b63d SHR ECX,0x8 */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[1]));  /* 0096b640 MOV byte ptr [EBP + -0x4],CL */
    c->r[1] = (uint32_t)((uint8_t)c->r[1]);  /* 0096b643 MOVZX ECX,CL */
    wr8((c->r[5] + 0xfffffffdu), (uint8_t)((uint8_t)c->r[3]));  /* 0096b646 MOV byte ptr [EBP + -0x3],BL */
    {   /* 0096b649 TEST byte ptr [ECX + EAX*0x1 + 0x1d],0x4 */
        uint32_t r_ = (rd8((c->r[1] + c->r[0] + 0x1du)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b64eu; recomp_jump(c, 0x96b695u); return; }  /* 0096b64e JE 0x96b695 */
    c->eip = 0x96b64eu; recomp_jump(c, 0x96b650u); return;
}
__attribute__((noinline)) void fn_0096b650(X86 *RECOMP_CTX c) {
    {   /* 0096b650 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b652 PUSH dword ptr [EAX + 0x4] */
        uint32_t v_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xfffffff8u);  /* 0096b655 LEA ECX,dword ptr [EBP + -0x8] */
    {   /* 0096b658 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b65a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b65b PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xfffffffcu);  /* 0096b65d LEA ECX,dword ptr [EBP + -0x4] */
    {   /* 0096b660 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b661 PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b666 PUSH dword ptr [EAX + 0xc] */
        uint32_t v_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b669 CALL 0x967007 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b66eu);
        recomp_call(c, 0x967007u);
    }
    c->eip = 0x96b669u; recomp_jump(c, 0x96b66eu); return;
}
__attribute__((noinline)) void fn_0096b66e(X86 *RECOMP_CTX c) {
    {   /* 0096b66e ADD ESP,0x20 */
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
    {   /* 0096b671 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b673u; recomp_jump(c, 0x96b695u); return; }  /* 0096b673 JE 0x96b695 */
    c->eip = 0x96b673u; recomp_jump(c, 0x96b675u); return;
}
__attribute__((noinline)) void fn_0096b675(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[5] + 0xfffffff8u)));  /* 0096b675 MOVZX EAX,byte ptr [EBP + -0x8] */
    c->r[1] = (uint32_t)(rd8((c->r[5] + 0xfffffff9u)));  /* 0096b679 MOVZX ECX,byte ptr [EBP + -0x7] */
    c->r[0] = shl32_f(c, c->r[0], 0x8u);  /* 0096b67d SHL EAX,0x8 */
    {   /* 0096b680 ADD EAX,ECX */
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
    c->eip = 0x96b682u; recomp_jump(c, 0x96b697u); return;  /* 0096b682 JMP 0x96b697 */
}
__attribute__((noinline)) void fn_0096b684(X86 *RECOMP_CTX c) {
    {   /* 0096b684 ADD EAX,EBX */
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
    {   /* 0096b686 TEST byte ptr [EAX + 0x1d],0x10 */
        uint32_t r_ = (rd8((c->r[0] + 0x1du)) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b68au; recomp_jump(c, 0x96b695u); return; }  /* 0096b68a JE 0x96b695 */
    c->eip = 0x96b68au; recomp_jump(c, 0x96b68cu); return;
}
__attribute__((noinline)) void fn_0096b68c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x11du)));  /* 0096b68c MOVSX EAX,byte ptr [EAX + 0x11d] */
    c->eip = 0x96b693u; recomp_jump(c, 0x96b697u); return;  /* 0096b693 JMP 0x96b697 */
}
__attribute__((noinline)) void fn_0096b695(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0096b695 MOV EAX,EBX */
    c->eip = 0x96b695u; recomp_jump(c, 0x96b697u); return;
}
__attribute__((noinline)) void fn_0096b697(X86 *RECOMP_CTX c) {
    {   /* 0096b697 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0096b698 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b699 RET */
}
__attribute__((noinline)) void fn_0096b6a0(X86 *RECOMP_CTX c) {
    {   /* 0096b6a0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 0096b6a1 MOV EDI,dword ptr [ESP + 0x8] */
    c->eip = 0x96b6a5u; recomp_jump(c, 0x96b715u); return;  /* 0096b6a5 JMP 0x96b715 */
}
__attribute__((noinline)) void fn_0096b6b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0096b6b0 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0096b6b4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b6b5 TEST ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b6bbu; recomp_jump(c, 0x96b6d0u); return; }  /* 0096b6bb JE 0x96b6d0 */
    c->eip = 0x96b6bbu; recomp_jump(c, 0x96b6bdu); return;
}
__attribute__((noinline)) void fn_0096b6bd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0096b6bd MOV AL,byte ptr [ECX] */
    {   /* 0096b6bf ADD ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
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
    {   /* 0096b6c2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b6c4u; recomp_jump(c, 0x96b703u); return; }  /* 0096b6c4 JE 0x96b703 */
    c->eip = 0x96b6c4u; recomp_jump(c, 0x96b6c6u); return;
}
__attribute__((noinline)) void fn_0096b6c6(X86 *RECOMP_CTX c) {
    {   /* 0096b6c6 TEST ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b6ccu; recomp_jump(c, 0x96b6bdu); return; }  /* 0096b6cc JNE 0x96b6bd */
    c->eip = 0x96b6ccu; recomp_jump(c, 0x96b6ceu); return;
}
__attribute__((noinline)) void fn_0096b6ce(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0096b6ce MOV EDI,EDI */
    c->eip = 0x96b6ceu; recomp_jump(c, 0x96b6d0u); return;
}
__attribute__((noinline)) void fn_0096b6d0(X86 *RECOMP_CTX c) {
L_0096b6d0: ;
    c->r[0] = rd32(c->r[1]);  /* 0096b6d0 MOV EAX,dword ptr [ECX] */
    c->r[2] = 0x7efefeffu;  /* 0096b6d2 MOV EDX,0x7efefeff */
    {   /* 0096b6d7 ADD EDX,EAX */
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
    {   /* 0096b6d9 XOR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] ^ 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b6dc XOR EAX,EDX */
        uint32_t r_ = (c->r[0] ^ c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b6de ADD ECX,0x4 */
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
    {   /* 0096b6e1 TEST EAX,0x81010100 */
        uint32_t r_ = (c->r[0] & 0x81010100u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { recomp_jump(c, 0x0096b6d0u); }  /* 0096b6e6 JE 0x96b6d0 */
    c->eip = 0x96b6e6u; recomp_jump(c, 0x96b6e8u); return;
}
__attribute__((noinline)) void fn_0096b6e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xfffffffcu));  /* 0096b6e8 MOV EAX,dword ptr [ECX + -0x4] */
    {   /* 0096b6eb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b6edu; recomp_jump(c, 0x96b712u); return; }  /* 0096b6ed JE 0x96b712 */
    c->eip = 0x96b6edu; recomp_jump(c, 0x96b6efu); return;
}
__attribute__((noinline)) void fn_0096b6ef(X86 *RECOMP_CTX c) {
    {   /* 0096b6ef TEST AH,AH */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & (uint8_t)(c->r[0] >> 8)) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b6f1u; recomp_jump(c, 0x96b70du); return; }  /* 0096b6f1 JE 0x96b70d */
    c->eip = 0x96b6f1u; recomp_jump(c, 0x96b6f3u); return;
}
__attribute__((noinline)) void fn_0096b6f3(X86 *RECOMP_CTX c) {
    {   /* 0096b6f3 TEST EAX,0xff0000 */
        uint32_t r_ = (c->r[0] & 0xff0000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b6f8u; recomp_jump(c, 0x96b708u); return; }  /* 0096b6f8 JE 0x96b708 */
    c->eip = 0x96b6f8u; recomp_jump(c, 0x96b6fau); return;
}
__attribute__((noinline)) void fn_0096b6fa(X86 *RECOMP_CTX c) {
    {   /* 0096b6fa TEST EAX,0xff000000 */
        uint32_t r_ = (c->r[0] & 0xff000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b6ffu; recomp_jump(c, 0x96b703u); return; }  /* 0096b6ff JE 0x96b703 */
    c->eip = 0x96b6ffu; recomp_jump(c, 0x96b701u); return;
}
__attribute__((noinline)) void fn_0096b701(X86 *RECOMP_CTX c) {
    c->eip = 0x96b701u; recomp_jump(c, 0x96b6d0u); return;  /* 0096b701 JMP 0x96b6d0 */
}
__attribute__((noinline)) void fn_0096b703(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[1] + 0xffffffffu);  /* 0096b703 LEA EDI,dword ptr [ECX + -0x1] */
    c->eip = 0x96b706u; recomp_jump(c, 0x96b715u); return;  /* 0096b706 JMP 0x96b715 */
}
__attribute__((noinline)) void fn_0096b708(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[1] + 0xfffffffeu);  /* 0096b708 LEA EDI,dword ptr [ECX + -0x2] */
    c->eip = 0x96b70bu; recomp_jump(c, 0x96b715u); return;  /* 0096b70b JMP 0x96b715 */
}
__attribute__((noinline)) void fn_0096b70d(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[1] + 0xfffffffdu);  /* 0096b70d LEA EDI,dword ptr [ECX + -0x3] */
    c->eip = 0x96b710u; recomp_jump(c, 0x96b715u); return;  /* 0096b710 JMP 0x96b715 */
}
__attribute__((noinline)) void fn_0096b712(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[1] + 0xfffffffcu);  /* 0096b712 LEA EDI,dword ptr [ECX + -0x4] */
    c->eip = 0x96b712u; recomp_jump(c, 0x96b715u); return;
}
__attribute__((noinline)) void fn_0096b715(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0096b715 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0096b719 TEST ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b71fu; recomp_jump(c, 0x96b73eu); return; }  /* 0096b71f JE 0x96b73e */
    c->eip = 0x96b71fu; recomp_jump(c, 0x96b721u); return;
}
__attribute__((noinline)) void fn_0096b721(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0096b721 MOV DL,byte ptr [ECX] */
    {   /* 0096b723 ADD ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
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
    {   /* 0096b726 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b728u; recomp_jump(c, 0x96b790u); return; }  /* 0096b728 JE 0x96b790 */
    c->eip = 0x96b728u; recomp_jump(c, 0x96b72au); return;
}
__attribute__((noinline)) void fn_0096b72a(X86 *RECOMP_CTX c) {
    wr8(c->r[7], (uint8_t)((uint8_t)c->r[2]));  /* 0096b72a MOV byte ptr [EDI],DL */
    {   /* 0096b72c ADD EDI,0x1 */
        uint32_t a_ = c->r[7], b_ = 0x1u;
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
    {   /* 0096b72f TEST ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b735u; recomp_jump(c, 0x96b721u); return; }  /* 0096b735 JNE 0x96b721 */
    c->eip = 0x96b735u; recomp_jump(c, 0x96b737u); return;
}
__attribute__((noinline)) void fn_0096b737(X86 *RECOMP_CTX c) {
    c->eip = 0x96b737u; recomp_jump(c, 0x96b73eu); return;  /* 0096b737 JMP 0x96b73e */
}
__attribute__((noinline)) void fn_0096b739(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[2]));  /* 0096b739 MOV dword ptr [EDI],EDX */
    {   /* 0096b73b ADD EDI,0x4 */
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
    c->eip = 0x96b73bu; recomp_jump(c, 0x96b73eu); return;
}
__attribute__((noinline)) void fn_0096b73e(X86 *RECOMP_CTX c) {
    c->r[2] = 0x7efefeffu;  /* 0096b73e MOV EDX,0x7efefeff */
    c->r[0] = rd32(c->r[1]);  /* 0096b743 MOV EAX,dword ptr [ECX] */
    {   /* 0096b745 ADD EDX,EAX */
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
    {   /* 0096b747 XOR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] ^ 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b74a XOR EAX,EDX */
        uint32_t r_ = (c->r[0] ^ c->r[2]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(c->r[1]);  /* 0096b74c MOV EDX,dword ptr [ECX] */
    {   /* 0096b74e ADD ECX,0x4 */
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
    {   /* 0096b751 TEST EAX,0x81010100 */
        uint32_t r_ = (c->r[0] & 0x81010100u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b756u; recomp_jump(c, 0x96b739u); return; }  /* 0096b756 JE 0x96b739 */
    c->eip = 0x96b756u; recomp_jump(c, 0x96b758u); return;
}
__attribute__((noinline)) void fn_0096b758(X86 *RECOMP_CTX c) {
    {   /* 0096b758 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b75au; recomp_jump(c, 0x96b790u); return; }  /* 0096b75a JE 0x96b790 */
    c->eip = 0x96b75au; recomp_jump(c, 0x96b75cu); return;
}
__attribute__((noinline)) void fn_0096b75c(X86 *RECOMP_CTX c) {
    {   /* 0096b75c TEST DH,DH */
        uint32_t r_ = ((uint8_t)(c->r[2] >> 8) & (uint8_t)(c->r[2] >> 8)) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b75eu; recomp_jump(c, 0x96b787u); return; }  /* 0096b75e JE 0x96b787 */
    c->eip = 0x96b75eu; recomp_jump(c, 0x96b760u); return;
}
__attribute__((noinline)) void fn_0096b760(X86 *RECOMP_CTX c) {
    {   /* 0096b760 TEST EDX,0xff0000 */
        uint32_t r_ = (c->r[2] & 0xff0000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b766u; recomp_jump(c, 0x96b77au); return; }  /* 0096b766 JE 0x96b77a */
    c->eip = 0x96b766u; recomp_jump(c, 0x96b768u); return;
}
__attribute__((noinline)) void fn_0096b768(X86 *RECOMP_CTX c) {
    {   /* 0096b768 TEST EDX,0xff000000 */
        uint32_t r_ = (c->r[2] & 0xff000000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b76eu; recomp_jump(c, 0x96b772u); return; }  /* 0096b76e JE 0x96b772 */
    c->eip = 0x96b76eu; recomp_jump(c, 0x96b770u); return;
}
__attribute__((noinline)) void fn_0096b770(X86 *RECOMP_CTX c) {
    c->eip = 0x96b770u; recomp_jump(c, 0x96b739u); return;  /* 0096b770 JMP 0x96b739 */
}
__attribute__((noinline)) void fn_0096b772(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[2]));  /* 0096b772 MOV dword ptr [EDI],EDX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0096b774 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0096b778 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b779 RET */
}
__attribute__((noinline)) void fn_0096b77a(X86 *RECOMP_CTX c) {
    wr16(c->r[7], (uint16_t)((uint16_t)c->r[2]));  /* 0096b77a MOV word ptr [EDI],DX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0096b77d MOV EAX,dword ptr [ESP + 0x8] */
    wr8((c->r[7] + 0x2u), (uint8_t)(0x0u));  /* 0096b781 MOV byte ptr [EDI + 0x2],0x0 */
    {   /* 0096b785 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b786 RET */
}
__attribute__((noinline)) void fn_0096b787(X86 *RECOMP_CTX c) {
    wr16(c->r[7], (uint16_t)((uint16_t)c->r[2]));  /* 0096b787 MOV word ptr [EDI],DX */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0096b78a MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0096b78e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b78f RET */
}
__attribute__((noinline)) void fn_0096b790(X86 *RECOMP_CTX c) {
    wr8(c->r[7], (uint8_t)((uint8_t)c->r[2]));  /* 0096b790 MOV byte ptr [EDI],DL */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0096b792 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0096b796 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b797 RET */
}
__attribute__((noinline)) void fn_0096b7e6(X86 *RECOMP_CTX c) {
    {   /* 0096b7e6 PUSH 0x96b798 */
        uint32_t v_ = 0x96b798u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b7eb CALL dword ptr [0x9eb1f8] */
        uint32_t t_ = rd32(0x9eb1f8u);
        c->r[4] -= 4; wr32(c->r[4], 0x96b7f1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x96b7ebu; recomp_jump(c, 0x96b7f1u); return;
}
__attribute__((noinline)) void fn_0096b7f1(X86 *RECOMP_CTX c) {
    wr32(0xb54674u, (uint32_t)(c->r[0]));  /* 0096b7f1 MOV dword ptr [0xb54674],EAX */
    {   /* 0096b7f6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b7f8 RET */
}
__attribute__((noinline)) void fn_0096b806(X86 *RECOMP_CTX c) {
    {   /* 0096b806 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b807 MOV EBP,ESP */
    {   /* 0096b809 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b80a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0096b80b MOV EAX,dword ptr [EBP + 0x10] */
    fpush(c, rdf64((c->r[5] + 0x8u)));  /* 0096b80e FLD double ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0xeu));  /* 0096b811 MOV ECX,dword ptr [EBP + 0xe] */
    {   /* 0096b814 FSTP double ptr [EBP + -0x8] */
        wrf64((c->r[5] + 0xfffffff8u), ST(c, 0));
        fdrop(c);
    }
    {   /* 0096b817 ADD EAX,0x3fe */
        uint32_t a_ = c->r[0], b_ = 0x3feu;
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
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0096b81c SHL EAX,0x4 */
    {   /* 0096b81f AND ECX,0xffff800f */
        uint32_t r_ = (c->r[1] & 0xffff800fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b825 OR EAX,ECX */
        uint32_t r_ = (c->r[0] | c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[5] + 0xfffffffeu), (uint16_t)((uint16_t)c->r[0]));  /* 0096b827 MOV word ptr [EBP + -0x2],AX */
    fpush(c, rdf64((c->r[5] + 0xfffffff8u)));  /* 0096b82b FLD double ptr [EBP + -0x8] */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0096b82e LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b82f RET */
}
__attribute__((noinline)) void fn_0096b830(X86 *RECOMP_CTX c) {
    {   /* 0096b830 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b831 MOV EBP,ESP */
    {   /* 0096b833 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b835 CMP dword ptr [EBP + 0xc],0x7ff00000 */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0x7ff00000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b83cu; recomp_jump(c, 0x96b848u); return; }  /* 0096b83c JNE 0x96b848 */
    c->eip = 0x96b83cu; recomp_jump(c, 0x96b83eu); return;
}
__attribute__((noinline)) void fn_0096b83e(X86 *RECOMP_CTX c) {
    {   /* 0096b83e CMP dword ptr [EBP + 0x8],EDX */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x96b841u; recomp_jump(c, 0x96b85au); return; }  /* 0096b841 JNE 0x96b85a */
    c->eip = 0x96b841u; recomp_jump(c, 0x96b843u); return;
}
__attribute__((noinline)) void fn_0096b843(X86 *RECOMP_CTX c) {
    {   /* 0096b843 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b845 INC EAX */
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
    {   /* 0096b846 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b847 RET */
}
__attribute__((noinline)) void fn_0096b848(X86 *RECOMP_CTX c) {
    {   /* 0096b848 CMP dword ptr [EBP + 0xc],0xfff00000 */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0xfff00000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b84fu; recomp_jump(c, 0x96b85au); return; }  /* 0096b84f JNE 0x96b85a */
    c->eip = 0x96b84fu; recomp_jump(c, 0x96b851u); return;
}
__attribute__((noinline)) void fn_0096b851(X86 *RECOMP_CTX c) {
    {   /* 0096b851 CMP dword ptr [EBP + 0x8],EDX */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x96b854u; recomp_jump(c, 0x96b85au); return; }  /* 0096b854 JNE 0x96b85a */
    c->eip = 0x96b854u; recomp_jump(c, 0x96b856u); return;
}
__attribute__((noinline)) void fn_0096b856(X86 *RECOMP_CTX c) {
    {   /* 0096b856 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x96b858u; recomp_jump(c, 0x96b884u); return;  /* 0096b858 JMP 0x96b884 */
}
__attribute__((noinline)) void fn_0096b85a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xeu));  /* 0096b85a MOV ECX,dword ptr [EBP + 0xe] */
    c->r[0] = 0x7ff8u;  /* 0096b85d MOV EAX,0x7ff8 */
    {   /* 0096b862 AND ECX,EAX */
        uint32_t r_ = (c->r[1] & c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b864 CMP CX,AX */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b867u; recomp_jump(c, 0x96b86du); return; }  /* 0096b867 JNE 0x96b86d */
    c->eip = 0x96b867u; recomp_jump(c, 0x96b869u); return;
}
__attribute__((noinline)) void fn_0096b869(X86 *RECOMP_CTX c) {
    {   /* 0096b869 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x96b86bu; recomp_jump(c, 0x96b884u); return;  /* 0096b86b JMP 0x96b884 */
}
__attribute__((noinline)) void fn_0096b86d(X86 *RECOMP_CTX c) {
    {   /* 0096b86d CMP CX,0x7ff0 */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0x7ff0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b872u; recomp_jump(c, 0x96b887u); return; }  /* 0096b872 JNE 0x96b887 */
    c->eip = 0x96b872u; recomp_jump(c, 0x96b874u); return;
}
__attribute__((noinline)) void fn_0096b874(X86 *RECOMP_CTX c) {
    {   /* 0096b874 TEST dword ptr [EBP + 0xc],0x7ffff */
        uint32_t r_ = (rd32((c->r[5] + 0xcu)) & 0x7ffffu) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b87bu; recomp_jump(c, 0x96b882u); return; }  /* 0096b87b JNE 0x96b882 */
    c->eip = 0x96b87bu; recomp_jump(c, 0x96b87du); return;
}
__attribute__((noinline)) void fn_0096b87d(X86 *RECOMP_CTX c) {
    {   /* 0096b87d CMP dword ptr [EBP + 0x8],EDX */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x96b880u; recomp_jump(c, 0x96b887u); return; }  /* 0096b880 JE 0x96b887 */
    c->eip = 0x96b880u; recomp_jump(c, 0x96b882u); return;
}
__attribute__((noinline)) void fn_0096b882(X86 *RECOMP_CTX c) {
    {   /* 0096b882 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x96b882u; recomp_jump(c, 0x96b884u); return;
}
__attribute__((noinline)) void fn_0096b884(X86 *RECOMP_CTX c) {
    {   /* 0096b884 POP EAX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[0] = v_;
    }
    {   /* 0096b885 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b886 RET */
}
__attribute__((noinline)) void fn_0096b887(X86 *RECOMP_CTX c) {
    {   /* 0096b887 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b889 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b88a RET */
}
__attribute__((noinline)) void fn_0096b88b(X86 *RECOMP_CTX c) {
    {   /* 0096b88b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b88c MOV EBP,ESP */
    {   /* 0096b88e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b88f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(0x9fb158u));  /* 0096b890 FLD double ptr [0x9fb158] */
    fpush(c, rdf64((c->r[5] + 0x8u)));  /* 0096b896 FLD double ptr [EBP + 0x8] */
    {   /* 0096b899 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0096b89b FNSTSW AX */
    {   /* 0096b89d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x96b8a0u; recomp_jump(c, 0x96b8abu); return; }  /* 0096b8a0 JP 0x96b8ab */
    c->eip = 0x96b8a0u; recomp_jump(c, 0x96b8a2u); return;
}
__attribute__((noinline)) void fn_0096b8a2(X86 *RECOMP_CTX c) {
    fpush(c, 0.0);  /* 0096b8a2 FLDZ */
    {   /* 0096b8a4 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b8a6u; recomp_jump(c, 0x96b93au); return;  /* 0096b8a6 JMP 0x96b93a */
}
__attribute__((noinline)) void fn_0096b8ab(X86 *RECOMP_CTX c) {
    {   /* 0096b8ab XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b8ad TEST word ptr [EBP + 0xe],0x7ff0 */
        uint32_t r_ = (rd16((c->r[5] + 0xeu)) & 0x7ff0u) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b8b3u; recomp_jump(c, 0x96b917u); return; }  /* 0096b8b3 JNE 0x96b917 */
    c->eip = 0x96b8b3u; recomp_jump(c, 0x96b8b5u); return;
}
__attribute__((noinline)) void fn_0096b8b5(X86 *RECOMP_CTX c) {
    {   /* 0096b8b5 TEST dword ptr [EBP + 0xc],0xfffff */
        uint32_t r_ = (rd32((c->r[5] + 0xcu)) & 0xfffffu) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x96b8bcu; recomp_jump(c, 0x96b8c3u); return; }  /* 0096b8bc JNE 0x96b8c3 */
    c->eip = 0x96b8bcu; recomp_jump(c, 0x96b8beu); return;
}
__attribute__((noinline)) void fn_0096b8be(X86 *RECOMP_CTX c) {
    {   /* 0096b8be CMP dword ptr [EBP + 0x8],ECX */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x96b8c1u; recomp_jump(c, 0x96b917u); return; }  /* 0096b8c1 JE 0x96b917 */
    c->eip = 0x96b8c1u; recomp_jump(c, 0x96b8c3u); return;
}
__attribute__((noinline)) void fn_0096b8c3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64((c->r[5] + 0x8u)));  /* 0096b8c3 FLD double ptr [EBP + 0x8] */
    c->r[2] = 0xfffffc03u;  /* 0096b8c6 MOV EDX,0xfffffc03 */
    {   /* 0096b8cb FCOMP double ptr [0x9fb158] */
        fcom(c, ST(c, 0), rdf64(0x9fb158u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0096b8d1 FNSTSW AX */
    {   /* 0096b8d3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x96b8d6u; recomp_jump(c, 0x96b8ddu); return; }  /* 0096b8d6 JP 0x96b8dd */
    c->eip = 0x96b8d6u; recomp_jump(c, 0x96b8d8u); return;
}
__attribute__((noinline)) void fn_0096b8d8(X86 *RECOMP_CTX c) {
    {   /* 0096b8d8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b8da INC EAX */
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
    c->eip = 0x96b8dbu; recomp_jump(c, 0x96b8f2u); return;  /* 0096b8db JMP 0x96b8f2 */
}
__attribute__((noinline)) void fn_0096b8dd(X86 *RECOMP_CTX c) {
    {   /* 0096b8dd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b8dfu; recomp_jump(c, 0x96b8f2u); return;  /* 0096b8df JMP 0x96b8f2 */
}
__attribute__((noinline)) void fn_0096b8e1(X86 *RECOMP_CTX c) {
    {   /* 0096b8e1 SHL dword ptr [EBP + 0xc],0x1 */
        uint32_t ad_ = (c->r[5] + 0xcu);
        wr32(ad_, (uint32_t)(shl32_f(c, rd32(ad_), 0x1u)));
    }
    {   /* 0096b8e4 TEST byte ptr [EBP + 0xb],0x80 */
        uint32_t r_ = (rd8((c->r[5] + 0xbu)) & 0x80u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b8e8u; recomp_jump(c, 0x96b8eeu); return; }  /* 0096b8e8 JE 0x96b8ee */
    c->eip = 0x96b8e8u; recomp_jump(c, 0x96b8eau); return;
}
__attribute__((noinline)) void fn_0096b8ea(X86 *RECOMP_CTX c) {
    {   /* 0096b8ea OR dword ptr [EBP + 0xc],0x1 */
        uint32_t ad_ = (c->r[5] + 0xcu);
        uint32_t r_ = (rd32(ad_) | 0x1u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b8eau; recomp_jump(c, 0x96b8eeu); return;
}
__attribute__((noinline)) void fn_0096b8ee(X86 *RECOMP_CTX c) {
    {   /* 0096b8ee SHL dword ptr [EBP + 0x8],0x1 */
        uint32_t ad_ = (c->r[5] + 0x8u);
        wr32(ad_, (uint32_t)(shl32_f(c, rd32(ad_), 0x1u)));
    }
    {   /* 0096b8f1 DEC EDX */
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
    c->eip = 0x96b8f1u; recomp_jump(c, 0x96b8f2u); return;
}
__attribute__((noinline)) void fn_0096b8f2(X86 *RECOMP_CTX c) {
    {   /* 0096b8f2 TEST byte ptr [EBP + 0xe],0x10 */
        uint32_t r_ = (rd8((c->r[5] + 0xeu)) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b8f6u; recomp_jump(c, 0x96b8e1u); return; }  /* 0096b8f6 JE 0x96b8e1 */
    c->eip = 0x96b8f6u; recomp_jump(c, 0x96b8f8u); return;
}
__attribute__((noinline)) void fn_0096b8f8(X86 *RECOMP_CTX c) {
    {   /* 0096b8f8 AND byte ptr [EBP + 0xe],0xef */
        uint32_t ad_ = (c->r[5] + 0xeu);
        uint32_t r_ = (rd8(ad_) & 0xefu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b8fc CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x96b8feu; recomp_jump(c, 0x96b904u); return; }  /* 0096b8fe JE 0x96b904 */
    c->eip = 0x96b8feu; recomp_jump(c, 0x96b900u); return;
}
__attribute__((noinline)) void fn_0096b900(X86 *RECOMP_CTX c) {
    {   /* 0096b900 OR byte ptr [EBP + 0xf],0x80 */
        uint32_t ad_ = (c->r[5] + 0xfu);
        uint32_t r_ = (rd8(ad_) | 0x80u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96b900u; recomp_jump(c, 0x96b904u); return;
}
__attribute__((noinline)) void fn_0096b904(X86 *RECOMP_CTX c) {
    fpush(c, rdf64((c->r[5] + 0x8u)));  /* 0096b904 FLD double ptr [EBP + 0x8] */
    {   /* 0096b907 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b908 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b909 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b90a FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0096b90d CALL 0x96b806 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b912u);
        recomp_call(c, 0x96b806u);
    }
    c->eip = 0x96b90du; recomp_jump(c, 0x96b912u); return;
}
__attribute__((noinline)) void fn_0096b912(X86 *RECOMP_CTX c) {
    {   /* 0096b912 ADD ESP,0xc */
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
    c->eip = 0x96b915u; recomp_jump(c, 0x96b93au); return;  /* 0096b915 JMP 0x96b93a */
}
__attribute__((noinline)) void fn_0096b917(X86 *RECOMP_CTX c) {
    fpush(c, rdf64((c->r[5] + 0x8u)));  /* 0096b917 FLD double ptr [EBP + 0x8] */
    {   /* 0096b91a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b91b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b91c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b91d FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0096b920 CALL 0x96b806 */
        c->r[4] -= 4; wr32(c->r[4], 0x96b925u);
        recomp_call(c, 0x96b806u);
    }
    c->eip = 0x96b920u; recomp_jump(c, 0x96b925u); return;
}
__attribute__((noinline)) void fn_0096b925(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xeu));  /* 0096b925 MOV EDX,dword ptr [EBP + 0xe] */
    c->r[2] = shr32_f(c, c->r[2], 0x4u);  /* 0096b928 SHR EDX,0x4 */
    {   /* 0096b92b AND EDX,0x7ff */
        uint32_t r_ = (c->r[2] & 0x7ffu) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b931 ADD ESP,0xc */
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
    {   /* 0096b934 SUB EDX,0x3fe */
        uint32_t a_ = c->r[2], b_ = 0x3feu;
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
    c->eip = 0x96b934u; recomp_jump(c, 0x96b93au); return;
}
__attribute__((noinline)) void fn_0096b93a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0096b93a MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0096b93d FSTP double ptr [EBP + -0x8] */
        wrf64((c->r[5] + 0xfffffff8u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, rdf64((c->r[5] + 0xfffffff8u)));  /* 0096b940 FLD double ptr [EBP + -0x8] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0096b943 MOV dword ptr [EAX],EDX */
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0096b945 LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096b946 RET */
}
__attribute__((noinline)) void fn_0096b947(X86 *RECOMP_CTX c) {
    {   /* 0096b947 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0096b948 MOV EBP,ESP */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0096b94a MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0096b94d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0096b94f MOV dword ptr [ECX + 0x4],EAX */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0096b952 MOV ECX,dword ptr [EBP + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 0096b955 MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0096b958 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0096b95b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b95c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0096b95e MOV dword ptr [ECX + 0xc],EAX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[5] + 0x10u))) & 0xffu);  /* 0096b961 MOV CL,byte ptr [EBP + 0x10] */
    {   /* 0096b964 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b965 INC EBX */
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
    {   /* 0096b966 TEST CL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b969 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x96b96au; recomp_jump(c, 0x96b979u); return; }  /* 0096b96a JE 0x96b979 */
    c->eip = 0x96b96au; recomp_jump(c, 0x96b96cu); return;
}
__attribute__((noinline)) void fn_0096b96c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096b96c MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096b96f OR dword ptr [EAX + 0x4],EBX */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t r_ = (rd32(ad_) | c->r[3]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(0xc000008fu));  /* 0096b972 MOV dword ptr [EBP + 0x10],0xc000008f */
    c->eip = 0x96b972u; recomp_jump(c, 0x96b979u); return;
}
__attribute__((noinline)) void fn_0096b979(X86 *RECOMP_CTX c) {
    {   /* 0096b979 TEST CL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b97cu; recomp_jump(c, 0x96b98cu); return; }  /* 0096b97c JE 0x96b98c */
    c->eip = 0x96b97cu; recomp_jump(c, 0x96b97eu); return;
}
__attribute__((noinline)) void fn_0096b97e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096b97e MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096b981 OR dword ptr [EAX + 0x4],0x2 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t r_ = (rd32(ad_) | 0x2u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(0xc0000093u));  /* 0096b985 MOV dword ptr [EBP + 0x10],0xc0000093 */
    c->eip = 0x96b985u; recomp_jump(c, 0x96b98cu); return;
}
__attribute__((noinline)) void fn_0096b98c(X86 *RECOMP_CTX c) {
    {   /* 0096b98c TEST BL,CL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b98eu; recomp_jump(c, 0x96b99eu); return; }  /* 0096b98e JE 0x96b99e */
    c->eip = 0x96b98eu; recomp_jump(c, 0x96b990u); return;
}
__attribute__((noinline)) void fn_0096b990(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096b990 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096b993 OR dword ptr [EAX + 0x4],0x4 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t r_ = (rd32(ad_) | 0x4u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(0xc0000091u));  /* 0096b997 MOV dword ptr [EBP + 0x10],0xc0000091 */
    c->eip = 0x96b997u; recomp_jump(c, 0x96b99eu); return;
}
__attribute__((noinline)) void fn_0096b99e(X86 *RECOMP_CTX c) {
    {   /* 0096b99e TEST CL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b9a1u; recomp_jump(c, 0x96b9b1u); return; }  /* 0096b9a1 JE 0x96b9b1 */
    c->eip = 0x96b9a1u; recomp_jump(c, 0x96b9a3u); return;
}
__attribute__((noinline)) void fn_0096b9a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096b9a3 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096b9a6 OR dword ptr [EAX + 0x4],0x8 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t r_ = (rd32(ad_) | 0x8u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(0xc000008eu));  /* 0096b9aa MOV dword ptr [EBP + 0x10],0xc000008e */
    c->eip = 0x96b9aau; recomp_jump(c, 0x96b9b1u); return;
}
__attribute__((noinline)) void fn_0096b9b1(X86 *RECOMP_CTX c) {
    {   /* 0096b9b1 TEST CL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96b9b4u; recomp_jump(c, 0x96b9c4u); return; }  /* 0096b9b4 JE 0x96b9c4 */
    c->eip = 0x96b9b4u; recomp_jump(c, 0x96b9b6u); return;
}
__attribute__((noinline)) void fn_0096b9b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096b9b6 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096b9b9 OR dword ptr [EAX + 0x4],0x10 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t r_ = (rd32(ad_) | 0x10u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(0xc0000090u));  /* 0096b9bd MOV dword ptr [EBP + 0x10],0xc0000090 */
    c->eip = 0x96b9bdu; recomp_jump(c, 0x96b9c4u); return;
}
__attribute__((noinline)) void fn_0096b9c4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0096b9c4 MOV ESI,dword ptr [EBP + 0xc] */
    c->r[1] = rd32(c->r[6]);  /* 0096b9c7 MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096b9c9 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0096b9cc SHL ECX,0x4 */
    c->r[1] = ~c->r[1];  /* 0096b9cf NOT ECX */
    {   /* 0096b9d1 XOR ECX,dword ptr [EAX + 0x8] */
        uint32_t r_ = (c->r[1] ^ rd32((c->r[0] + 0x8u))) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b9d4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096b9d6 AND ECX,0x10 */
        uint32_t r_ = (c->r[1] & 0x10u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b9d9 XOR dword ptr [EAX + 0x8],ECX */
        uint32_t ad_ = (c->r[0] + 0x8u);
        uint32_t r_ = (rd32(ad_) ^ c->r[1]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[6]);  /* 0096b9dc MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096b9de MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = shl32_f(c, c->r[1], 0x1u);  /* 0096b9e1 SHL ECX,0x1 */
    c->r[1] = ~c->r[1];  /* 0096b9e3 NOT ECX */
    {   /* 0096b9e5 XOR ECX,dword ptr [EAX + 0x8] */
        uint32_t r_ = (c->r[1] ^ rd32((c->r[0] + 0x8u))) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b9e8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0096b9e9 AND ECX,0x8 */
        uint32_t r_ = (c->r[1] & 0x8u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b9ec XOR dword ptr [EAX + 0x8],ECX */
        uint32_t ad_ = (c->r[0] + 0x8u);
        uint32_t r_ = (rd32(ad_) ^ c->r[1]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[6]);  /* 0096b9ef MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096b9f1 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0x1u);  /* 0096b9f4 SHR ECX,0x1 */
    c->r[1] = ~c->r[1];  /* 0096b9f6 NOT ECX */
    {   /* 0096b9f8 XOR ECX,dword ptr [EAX + 0x8] */
        uint32_t r_ = (c->r[1] ^ rd32((c->r[0] + 0x8u))) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b9fb AND ECX,0x4 */
        uint32_t r_ = (c->r[1] & 0x4u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096b9fe XOR dword ptr [EAX + 0x8],ECX */
        uint32_t ad_ = (c->r[0] + 0x8u);
        uint32_t r_ = (rd32(ad_) ^ c->r[1]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[6]);  /* 0096ba01 MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096ba03 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0x3u);  /* 0096ba06 SHR ECX,0x3 */
    c->r[1] = ~c->r[1];  /* 0096ba09 NOT ECX */
    {   /* 0096ba0b XOR ECX,dword ptr [EAX + 0x8] */
        uint32_t r_ = (c->r[1] ^ rd32((c->r[0] + 0x8u))) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ba0e AND ECX,EDI */
        uint32_t r_ = (c->r[1] & c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ba10 XOR dword ptr [EAX + 0x8],ECX */
        uint32_t ad_ = (c->r[0] + 0x8u);
        uint32_t r_ = (rd32(ad_) ^ c->r[1]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[6]);  /* 0096ba13 MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096ba15 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0x5u);  /* 0096ba18 SHR ECX,0x5 */
    c->r[1] = ~c->r[1];  /* 0096ba1b NOT ECX */
    {   /* 0096ba1d XOR ECX,dword ptr [EAX + 0x8] */
        uint32_t r_ = (c->r[1] ^ rd32((c->r[0] + 0x8u))) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ba20 AND ECX,EBX */
        uint32_t r_ = (c->r[1] & c->r[3]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ba22 XOR dword ptr [EAX + 0x8],ECX */
        uint32_t ad_ = (c->r[0] + 0x8u);
        uint32_t r_ = (rd32(ad_) ^ c->r[1]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ba25 CALL 0x96c00e */
        c->r[4] -= 4; wr32(c->r[4], 0x96ba2au);
        recomp_call(c, 0x96c00eu);
    }
    c->eip = 0x96ba25u; recomp_jump(c, 0x96ba2au); return;
}
__attribute__((noinline)) void fn_0096ba2a(X86 *RECOMP_CTX c) {
    {   /* 0096ba2a TEST BL,AL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ba2cu; recomp_jump(c, 0x96ba35u); return; }  /* 0096ba2c JE 0x96ba35 */
    c->eip = 0x96ba2cu; recomp_jump(c, 0x96ba2eu); return;
}
__attribute__((noinline)) void fn_0096ba2e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0096ba2e MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0096ba31 OR dword ptr [ECX + 0xc],0x10 */
        uint32_t ad_ = (c->r[1] + 0xcu);
        uint32_t r_ = (rd32(ad_) | 0x10u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ba31u; recomp_jump(c, 0x96ba35u); return;
}
__attribute__((noinline)) void fn_0096ba35(X86 *RECOMP_CTX c) {
    {   /* 0096ba35 TEST AL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ba37u; recomp_jump(c, 0x96ba40u); return; }  /* 0096ba37 JE 0x96ba40 */
    c->eip = 0x96ba37u; recomp_jump(c, 0x96ba39u); return;
}
__attribute__((noinline)) void fn_0096ba39(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0096ba39 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0096ba3c OR dword ptr [ECX + 0xc],0x8 */
        uint32_t ad_ = (c->r[1] + 0xcu);
        uint32_t r_ = (rd32(ad_) | 0x8u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ba3cu; recomp_jump(c, 0x96ba40u); return;
}
__attribute__((noinline)) void fn_0096ba40(X86 *RECOMP_CTX c) {
    {   /* 0096ba40 TEST AL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ba42u; recomp_jump(c, 0x96ba4bu); return; }  /* 0096ba42 JE 0x96ba4b */
    c->eip = 0x96ba42u; recomp_jump(c, 0x96ba44u); return;
}
__attribute__((noinline)) void fn_0096ba44(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0096ba44 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0096ba47 OR dword ptr [ECX + 0xc],0x4 */
        uint32_t ad_ = (c->r[1] + 0xcu);
        uint32_t r_ = (rd32(ad_) | 0x4u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ba47u; recomp_jump(c, 0x96ba4bu); return;
}
__attribute__((noinline)) void fn_0096ba4b(X86 *RECOMP_CTX c) {
    {   /* 0096ba4b TEST AL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ba4du; recomp_jump(c, 0x96ba55u); return; }  /* 0096ba4d JE 0x96ba55 */
    c->eip = 0x96ba4du; recomp_jump(c, 0x96ba4fu); return;
}
__attribute__((noinline)) void fn_0096ba4f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0096ba4f MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0096ba52 OR dword ptr [ECX + 0xc],EDI */
        uint32_t ad_ = (c->r[1] + 0xcu);
        uint32_t r_ = (rd32(ad_) | c->r[7]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ba52u; recomp_jump(c, 0x96ba55u); return;
}
__attribute__((noinline)) void fn_0096ba55(X86 *RECOMP_CTX c) {
    {   /* 0096ba55 TEST AL,0x20 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ba57u; recomp_jump(c, 0x96ba5fu); return; }  /* 0096ba57 JE 0x96ba5f */
    c->eip = 0x96ba57u; recomp_jump(c, 0x96ba59u); return;
}
__attribute__((noinline)) void fn_0096ba59(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096ba59 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096ba5c OR dword ptr [EAX + 0xc],EBX */
        uint32_t ad_ = (c->r[0] + 0xcu);
        uint32_t r_ = (rd32(ad_) | c->r[3]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ba5cu; recomp_jump(c, 0x96ba5fu); return;
}
__attribute__((noinline)) void fn_0096ba5f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0096ba5f MOV EAX,dword ptr [ESI] */
    c->r[1] = 0xc00u;  /* 0096ba61 MOV ECX,0xc00 */
    {   /* 0096ba66 AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ba68u; recomp_jump(c, 0x96ba9eu); return; }  /* 0096ba68 JE 0x96ba9e */
    c->eip = 0x96ba68u; recomp_jump(c, 0x96ba6au); return;
}
__attribute__((noinline)) void fn_0096ba6a(X86 *RECOMP_CTX c) {
    {   /* 0096ba6a CMP EAX,0x400 */
        uint32_t a_ = c->r[0], b_ = 0x400u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ba6fu; recomp_jump(c, 0x96ba90u); return; }  /* 0096ba6f JE 0x96ba90 */
    c->eip = 0x96ba6fu; recomp_jump(c, 0x96ba71u); return;
}
__attribute__((noinline)) void fn_0096ba71(X86 *RECOMP_CTX c) {
    {   /* 0096ba71 CMP EAX,0x800 */
        uint32_t a_ = c->r[0], b_ = 0x800u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96ba76u; recomp_jump(c, 0x96ba84u); return; }  /* 0096ba76 JE 0x96ba84 */
    c->eip = 0x96ba76u; recomp_jump(c, 0x96ba78u); return;
}
__attribute__((noinline)) void fn_0096ba78(X86 *RECOMP_CTX c) {
    {   /* 0096ba78 CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x96ba7au; recomp_jump(c, 0x96baa4u); return; }  /* 0096ba7a JNE 0x96baa4 */
    c->eip = 0x96ba7au; recomp_jump(c, 0x96ba7cu); return;
}
__attribute__((noinline)) void fn_0096ba7c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096ba7c MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096ba7f OR dword ptr [EAX],0x3 */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) | 0x3u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ba82u; recomp_jump(c, 0x96baa4u); return;  /* 0096ba82 JMP 0x96baa4 */
}
__attribute__((noinline)) void fn_0096ba84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096ba84 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(c->r[0]);  /* 0096ba87 MOV ECX,dword ptr [EAX] */
    {   /* 0096ba89 AND ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] & 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ba8c OR ECX,EDI */
        uint32_t r_ = (c->r[1] | c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ba8eu; recomp_jump(c, 0x96ba9au); return;  /* 0096ba8e JMP 0x96ba9a */
}
__attribute__((noinline)) void fn_0096ba90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096ba90 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(c->r[0]);  /* 0096ba93 MOV ECX,dword ptr [EAX] */
    {   /* 0096ba95 AND ECX,0xfffffffd */
        uint32_t r_ = (c->r[1] & 0xfffffffdu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096ba98 OR ECX,EBX */
        uint32_t r_ = (c->r[1] | c->r[3]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96ba98u; recomp_jump(c, 0x96ba9au); return;
}
__attribute__((noinline)) void fn_0096ba9a(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0096ba9a MOV dword ptr [EAX],ECX */
    c->eip = 0x96ba9cu; recomp_jump(c, 0x96baa4u); return;  /* 0096ba9c JMP 0x96baa4 */
}
__attribute__((noinline)) void fn_0096ba9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096ba9e MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096baa1 AND dword ptr [EAX],0xfffffffc */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) & 0xfffffffcu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96baa1u; recomp_jump(c, 0x96baa4u); return;
}
__attribute__((noinline)) void fn_0096baa4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0096baa4 MOV EAX,dword ptr [ESI] */
    c->r[1] = 0x300u;  /* 0096baa6 MOV ECX,0x300 */
    {   /* 0096baab AND EAX,ECX */
        uint32_t r_ = (c->r[0] & c->r[1]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96baadu; recomp_jump(c, 0x96bacfu); return; }  /* 0096baad JE 0x96bacf */
    c->eip = 0x96baadu; recomp_jump(c, 0x96baafu); return;
}
__attribute__((noinline)) void fn_0096baaf(X86 *RECOMP_CTX c) {
    {   /* 0096baaf CMP EAX,0x200 */
        uint32_t a_ = c->r[0], b_ = 0x200u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96bab4u; recomp_jump(c, 0x96bac2u); return; }  /* 0096bab4 JE 0x96bac2 */
    c->eip = 0x96bab4u; recomp_jump(c, 0x96bab6u); return;
}
__attribute__((noinline)) void fn_0096bab6(X86 *RECOMP_CTX c) {
    {   /* 0096bab6 CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x96bab8u; recomp_jump(c, 0x96badcu); return; }  /* 0096bab8 JNE 0x96badc */
    c->eip = 0x96bab8u; recomp_jump(c, 0x96babau); return;
}
__attribute__((noinline)) void fn_0096baba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096baba MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096babd AND dword ptr [EAX],0xffffffe3 */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) & 0xffffffe3u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bac0u; recomp_jump(c, 0x96badcu); return;  /* 0096bac0 JMP 0x96badc */
}
__attribute__((noinline)) void fn_0096bac2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096bac2 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(c->r[0]);  /* 0096bac5 MOV ECX,dword ptr [EAX] */
    {   /* 0096bac7 AND ECX,0xffffffe7 */
        uint32_t r_ = (c->r[1] & 0xffffffe7u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096baca OR ECX,0x4 */
        uint32_t r_ = (c->r[1] | 0x4u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bacdu; recomp_jump(c, 0x96badau); return;  /* 0096bacd JMP 0x96bada */
}
__attribute__((noinline)) void fn_0096bacf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096bacf MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(c->r[0]);  /* 0096bad2 MOV ECX,dword ptr [EAX] */
    {   /* 0096bad4 AND ECX,0xffffffeb */
        uint32_t r_ = (c->r[1] & 0xffffffebu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096bad7 OR ECX,0x8 */
        uint32_t r_ = (c->r[1] | 0x8u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bad7u; recomp_jump(c, 0x96badau); return;
}
__attribute__((noinline)) void fn_0096bada(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0096bada MOV dword ptr [EAX],ECX */
    c->eip = 0x96badau; recomp_jump(c, 0x96badcu); return;
}
__attribute__((noinline)) void fn_0096badc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096badc MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 0096badf MOV ECX,dword ptr [EBP + 0x14] */
    c->r[1] = shl32_f(c, c->r[1], 0x5u);  /* 0096bae2 SHL ECX,0x5 */
    {   /* 0096bae5 XOR ECX,dword ptr [EAX] */
        uint32_t r_ = (c->r[1] ^ rd32(c->r[0])) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096bae7 AND ECX,0x1ffe0 */
        uint32_t r_ = (c->r[1] & 0x1ffe0u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096baed XOR dword ptr [EAX],ECX */
        uint32_t ad_ = c->r[0];
        uint32_t r_ = (rd32(ad_) ^ c->r[1]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096baef MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096baf2 OR dword ptr [EAX + 0x20],EBX */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t r_ = (rd32(ad_) | c->r[3]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096baf5 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0096baf8 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0096bafb AND ECX,0xffffffe3 */
        uint32_t r_ = (c->r[1] & 0xffffffe3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096bafe OR ECX,EDI */
        uint32_t r_ = (c->r[1] | c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[1]));  /* 0096bb00 MOV dword ptr [EAX + 0x20],ECX */
    c->r[0] = rd32((c->r[5] + 0x18u));  /* 0096bb03 MOV EAX,dword ptr [EBP + 0x18] */
    fpush(c, rdf64(c->r[0]));  /* 0096bb06 FLD double ptr [EAX] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096bb08 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096bb0b FSTP double ptr [EAX + 0x10] */
        wrf64((c->r[0] + 0x10u), ST(c, 0));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096bb0e MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096bb11 OR dword ptr [EAX + 0x60],EBX */
        uint32_t ad_ = (c->r[0] + 0x60u);
        uint32_t r_ = (rd32(ad_) | c->r[3]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096bb14 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x60u));  /* 0096bb17 MOV ECX,dword ptr [EAX + 0x60] */
    {   /* 0096bb1a AND ECX,0xffffffe3 */
        uint32_t r_ = (c->r[1] & 0xffffffe3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096bb1d OR ECX,EDI */
        uint32_t r_ = (c->r[1] | c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[5] + 0x1cu));  /* 0096bb1f MOV EDI,dword ptr [EBP + 0x1c] */
    wr32((c->r[0] + 0x60u), (uint32_t)(c->r[1]));  /* 0096bb22 MOV dword ptr [EAX + 0x60],ECX */
    fpush(c, rdf64(c->r[7]));  /* 0096bb25 FLD double ptr [EDI] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096bb27 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096bb2a FSTP double ptr [EAX + 0x50] */
        wrf64((c->r[0] + 0x50u), ST(c, 0));
        fdrop(c);
    }
    {   /* 0096bb2d CALL 0x96c019 */
        c->r[4] -= 4; wr32(c->r[4], 0x96bb32u);
        recomp_call(c, 0x96c019u);
    }
    c->eip = 0x96bb2du; recomp_jump(c, 0x96bb32u); return;
}
__attribute__((noinline)) void fn_0096bb32(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x8u);  /* 0096bb32 LEA EAX,dword ptr [EBP + 0x8] */
    {   /* 0096bb35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096bb36 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096bb37 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096bb39 PUSH dword ptr [EBP + 0x10] */
        uint32_t v_ = rd32((c->r[5] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0096bb3c CALL dword ptr [0x9eb16c] */
        uint32_t t_ = rd32(0x9eb16cu);
        c->r[4] -= 4; wr32(c->r[4], 0x96bb42u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x96bb3cu; recomp_jump(c, 0x96bb42u); return;
}
__attribute__((noinline)) void fn_0096bb42(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0096bb42 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0096bb45 TEST byte ptr [EAX + 0x8],0x10 */
        uint32_t r_ = (rd8((c->r[0] + 0x8u)) & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96bb49u; recomp_jump(c, 0x96bb4eu); return; }  /* 0096bb49 JE 0x96bb4e */
    c->eip = 0x96bb49u; recomp_jump(c, 0x96bb4bu); return;
}
__attribute__((noinline)) void fn_0096bb4b(X86 *RECOMP_CTX c) {
    {   /* 0096bb4b AND dword ptr [ESI],0xfffffffe */
        uint32_t ad_ = c->r[6];
        uint32_t r_ = (rd32(ad_) & 0xfffffffeu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bb4bu; recomp_jump(c, 0x96bb4eu); return;
}
__attribute__((noinline)) void fn_0096bb4e(X86 *RECOMP_CTX c) {
    {   /* 0096bb4e TEST byte ptr [EAX + 0x8],0x8 */
        uint32_t r_ = (rd8((c->r[0] + 0x8u)) & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96bb52u; recomp_jump(c, 0x96bb57u); return; }  /* 0096bb52 JE 0x96bb57 */
    c->eip = 0x96bb52u; recomp_jump(c, 0x96bb54u); return;
}
__attribute__((noinline)) void fn_0096bb54(X86 *RECOMP_CTX c) {
    {   /* 0096bb54 AND dword ptr [ESI],0xfffffffb */
        uint32_t ad_ = c->r[6];
        uint32_t r_ = (rd32(ad_) & 0xfffffffbu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bb54u; recomp_jump(c, 0x96bb57u); return;
}
__attribute__((noinline)) void fn_0096bb57(X86 *RECOMP_CTX c) {
    {   /* 0096bb57 TEST byte ptr [EAX + 0x8],0x4 */
        uint32_t r_ = (rd8((c->r[0] + 0x8u)) & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96bb5bu; recomp_jump(c, 0x96bb60u); return; }  /* 0096bb5b JE 0x96bb60 */
    c->eip = 0x96bb5bu; recomp_jump(c, 0x96bb5du); return;
}
__attribute__((noinline)) void fn_0096bb5d(X86 *RECOMP_CTX c) {
    {   /* 0096bb5d AND dword ptr [ESI],0xfffffff7 */
        uint32_t ad_ = c->r[6];
        uint32_t r_ = (rd32(ad_) & 0xfffffff7u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bb5du; recomp_jump(c, 0x96bb60u); return;
}
__attribute__((noinline)) void fn_0096bb60(X86 *RECOMP_CTX c) {
    {   /* 0096bb60 TEST byte ptr [EAX + 0x8],0x2 */
        uint32_t r_ = (rd8((c->r[0] + 0x8u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96bb64u; recomp_jump(c, 0x96bb69u); return; }  /* 0096bb64 JE 0x96bb69 */
    c->eip = 0x96bb64u; recomp_jump(c, 0x96bb66u); return;
}
__attribute__((noinline)) void fn_0096bb66(X86 *RECOMP_CTX c) {
    {   /* 0096bb66 AND dword ptr [ESI],0xffffffef */
        uint32_t ad_ = c->r[6];
        uint32_t r_ = (rd32(ad_) & 0xffffffefu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bb66u; recomp_jump(c, 0x96bb69u); return;
}
__attribute__((noinline)) void fn_0096bb69(X86 *RECOMP_CTX c) {
    {   /* 0096bb69 TEST byte ptr [EAX + 0x8],BL */
        uint32_t r_ = (rd8((c->r[0] + 0x8u)) & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x96bb6cu; recomp_jump(c, 0x96bb71u); return; }  /* 0096bb6c JE 0x96bb71 */
    c->eip = 0x96bb6cu; recomp_jump(c, 0x96bb6eu); return;
}
__attribute__((noinline)) void fn_0096bb6e(X86 *RECOMP_CTX c) {
    {   /* 0096bb6e AND dword ptr [ESI],0xffffffdf */
        uint32_t ad_ = c->r[6];
        uint32_t r_ = (rd32(ad_) & 0xffffffdfu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bb6eu; recomp_jump(c, 0x96bb71u); return;
}
__attribute__((noinline)) void fn_0096bb71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0096bb71 MOV ECX,dword ptr [EAX] */
    {   /* 0096bb73 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096bb76 SUB ECX,0x0 */
        uint32_t a_ = c->r[1], b_ = 0x0u;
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
    c->r[2] = 0xfffff3ffu;  /* 0096bb79 MOV EDX,0xfffff3ff */
    if (c->eflags_zf) { c->eip = 0x96bb7eu; recomp_jump(c, 0x96bbb1u); return; }  /* 0096bb7e JE 0x96bbb1 */
    c->eip = 0x96bb7eu; recomp_jump(c, 0x96bb80u); return;
}
__attribute__((noinline)) void fn_0096bb80(X86 *RECOMP_CTX c) {
    {   /* 0096bb80 DEC ECX */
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
    if (c->eflags_zf) { c->eip = 0x96bb81u; recomp_jump(c, 0x96bb9fu); return; }  /* 0096bb81 JE 0x96bb9f */
    c->eip = 0x96bb81u; recomp_jump(c, 0x96bb83u); return;
}
__attribute__((noinline)) void fn_0096bb83(X86 *RECOMP_CTX c) {
    {   /* 0096bb83 DEC ECX */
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
    if (c->eflags_zf) { c->eip = 0x96bb84u; recomp_jump(c, 0x96bb8fu); return; }  /* 0096bb84 JE 0x96bb8f */
    c->eip = 0x96bb84u; recomp_jump(c, 0x96bb86u); return;
}
__attribute__((noinline)) void fn_0096bb86(X86 *RECOMP_CTX c) {
    {   /* 0096bb86 DEC ECX */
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
    if (!c->eflags_zf) { c->eip = 0x96bb87u; recomp_jump(c, 0x96bbb3u); return; }  /* 0096bb87 JNE 0x96bbb3 */
    c->eip = 0x96bb87u; recomp_jump(c, 0x96bb89u); return;
}
__attribute__((noinline)) void fn_0096bb89(X86 *RECOMP_CTX c) {
    {   /* 0096bb89 OR byte ptr [ESI + 0x1],0xc */
        uint32_t ad_ = (c->r[6] + 0x1u);
        uint32_t r_ = (rd8(ad_) | 0xcu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bb8du; recomp_jump(c, 0x96bbb3u); return;  /* 0096bb8d JMP 0x96bbb3 */
}
__attribute__((noinline)) void fn_0096bb8f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0096bb8f MOV ECX,dword ptr [ESI] */
    {   /* 0096bb91 AND ECX,0xfffffbff */
        uint32_t r_ = (c->r[1] & 0xfffffbffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096bb97 OR ECX,0x800 */
        uint32_t r_ = (c->r[1] | 0x800u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bb9du; recomp_jump(c, 0x96bbadu); return;  /* 0096bb9d JMP 0x96bbad */
}
__attribute__((noinline)) void fn_0096bb9f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0096bb9f MOV ECX,dword ptr [ESI] */
    {   /* 0096bba1 AND ECX,0xfffff7ff */
        uint32_t r_ = (c->r[1] & 0xfffff7ffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096bba7 OR ECX,0x400 */
        uint32_t r_ = (c->r[1] | 0x400u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bba7u; recomp_jump(c, 0x96bbadu); return;
}
__attribute__((noinline)) void fn_0096bbad(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0096bbad MOV dword ptr [ESI],ECX */
    c->eip = 0x96bbafu; recomp_jump(c, 0x96bbb3u); return;  /* 0096bbaf JMP 0x96bbb3 */
}
__attribute__((noinline)) void fn_0096bbb1(X86 *RECOMP_CTX c) {
    {   /* 0096bbb1 AND dword ptr [ESI],EDX */
        uint32_t ad_ = c->r[6];
        uint32_t r_ = (rd32(ad_) & c->r[2]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x96bbb1u; recomp_jump(c, 0x96bbb3u); return;
}
bool unit_0096b12e(X86* c, uint32_t va) {
    switch (va) {
    case 0x96b12e: fn_0096b12e(c); return true;
    case 0x96b137: fn_0096b137(c); return true;
    case 0x96b13e: fn_0096b13e(c); return true;
    case 0x96b149: fn_0096b149(c); return true;
    case 0x96b150: fn_0096b150(c); return true;
    case 0x96b159: fn_0096b159(c); return true;
    case 0x96b181: fn_0096b181(c); return true;
    case 0x96b18f: fn_0096b18f(c); return true;
    case 0x96b19b: fn_0096b19b(c); return true;
    case 0x96b1af: fn_0096b1af(c); return true;
    case 0x96b1b5: fn_0096b1b5(c); return true;
    case 0x96b1b7: fn_0096b1b7(c); return true;
    case 0x96b1bd: fn_0096b1bd(c); return true;
    case 0x96b1c6: fn_0096b1c6(c); return true;
    case 0x96b1c8: fn_0096b1c8(c); return true;
    case 0x96b1e5: fn_0096b1e5(c); return true;
    case 0x96b1f4: fn_0096b1f4(c); return true;
    case 0x96b1ff: fn_0096b1ff(c); return true;
    case 0x96b203: fn_0096b203(c); return true;
    case 0x96b20a: fn_0096b20a(c); return true;
    case 0x96b20b: fn_0096b20b(c); return true;
    case 0x96b210: fn_0096b210(c); return true;
    case 0x96b21c: fn_0096b21c(c); return true;
    case 0x96b220: fn_0096b220(c); return true;
    case 0x96b228: fn_0096b228(c); return true;
    case 0x96b22f: fn_0096b22f(c); return true;
    case 0x96b233: fn_0096b233(c); return true;
    case 0x96b237: fn_0096b237(c); return true;
    case 0x96b238: fn_0096b238(c); return true;
    case 0x96b23c: fn_0096b23c(c); return true;
    case 0x96b240: fn_0096b240(c); return true;
    case 0x96b24a: fn_0096b24a(c); return true;
    case 0x96b24f: fn_0096b24f(c); return true;
    case 0x96b254: fn_0096b254(c); return true;
    case 0x96b255: fn_0096b255(c); return true;
    case 0x96b25d: fn_0096b25d(c); return true;
    case 0x96b261: fn_0096b261(c); return true;
    case 0x96b266: fn_0096b266(c); return true;
    case 0x96b271: fn_0096b271(c); return true;
    case 0x96b276: fn_0096b276(c); return true;
    case 0x96b284: fn_0096b284(c); return true;
    case 0x96b288: fn_0096b288(c); return true;
    case 0x96b297: fn_0096b297(c); return true;
    case 0x96b2a3: fn_0096b2a3(c); return true;
    case 0x96b2af: fn_0096b2af(c); return true;
    case 0x96b2b6: fn_0096b2b6(c); return true;
    case 0x96b2b7: fn_0096b2b7(c); return true;
    case 0x96b2bc: fn_0096b2bc(c); return true;
    case 0x96b2c8: fn_0096b2c8(c); return true;
    case 0x96b2cc: fn_0096b2cc(c); return true;
    case 0x96b2d4: fn_0096b2d4(c); return true;
    case 0x96b2db: fn_0096b2db(c); return true;
    case 0x96b2df: fn_0096b2df(c); return true;
    case 0x96b2e3: fn_0096b2e3(c); return true;
    case 0x96b2e4: fn_0096b2e4(c); return true;
    case 0x96b2e8: fn_0096b2e8(c); return true;
    case 0x96b2ec: fn_0096b2ec(c); return true;
    case 0x96b2f6: fn_0096b2f6(c); return true;
    case 0x96b2fb: fn_0096b2fb(c); return true;
    case 0x96b300: fn_0096b300(c); return true;
    case 0x96b301: fn_0096b301(c); return true;
    case 0x96b307: fn_0096b307(c); return true;
    case 0x96b30d: fn_0096b30d(c); return true;
    case 0x96b318: fn_0096b318(c); return true;
    case 0x96b323: fn_0096b323(c); return true;
    case 0x96b328: fn_0096b328(c); return true;
    case 0x96b32d: fn_0096b32d(c); return true;
    case 0x96b334: fn_0096b334(c); return true;
    case 0x96b339: fn_0096b339(c); return true;
    case 0x96b348: fn_0096b348(c); return true;
    case 0x96b34f: fn_0096b34f(c); return true;
    case 0x96b35c: fn_0096b35c(c); return true;
    case 0x96b361: fn_0096b361(c); return true;
    case 0x96b365: fn_0096b365(c); return true;
    case 0x96b368: fn_0096b368(c); return true;
    case 0x96b36a: fn_0096b36a(c); return true;
    case 0x96b36c: fn_0096b36c(c); return true;
    case 0x96b371: fn_0096b371(c); return true;
    case 0x96b378: fn_0096b378(c); return true;
    case 0x96b391: fn_0096b391(c); return true;
    case 0x96b39d: fn_0096b39d(c); return true;
    case 0x96b3b8: fn_0096b3b8(c); return true;
    case 0x96b3c4: fn_0096b3c4(c); return true;
    case 0x96b3d6: fn_0096b3d6(c); return true;
    case 0x96b3db: fn_0096b3db(c); return true;
    case 0x96b3dc: fn_0096b3dc(c); return true;
    case 0x96b3e1: fn_0096b3e1(c); return true;
    case 0x96b457: fn_0096b457(c); return true;
    case 0x96b45d: fn_0096b45d(c); return true;
    case 0x96b466: fn_0096b466(c); return true;
    case 0x96b46f: fn_0096b46f(c); return true;
    case 0x96b474: fn_0096b474(c); return true;
    case 0x96b47a: fn_0096b47a(c); return true;
    case 0x96b480: fn_0096b480(c); return true;
    case 0x96b483: fn_0096b483(c); return true;
    case 0x96b486: fn_0096b486(c); return true;
    case 0x96b496: fn_0096b496(c); return true;
    case 0x96b49f: fn_0096b49f(c); return true;
    case 0x96b4a6: fn_0096b4a6(c); return true;
    case 0x96b4b0: fn_0096b4b0(c); return true;
    case 0x96b4b7: fn_0096b4b7(c); return true;
    case 0x96b4bc: fn_0096b4bc(c); return true;
    case 0x96b4c4: fn_0096b4c4(c); return true;
    case 0x96b4cb: fn_0096b4cb(c); return true;
    case 0x96b4da: fn_0096b4da(c); return true;
    case 0x96b4df: fn_0096b4df(c); return true;
    case 0x96b4e5: fn_0096b4e5(c); return true;
    case 0x96b4eb: fn_0096b4eb(c); return true;
    case 0x96b4ec: fn_0096b4ec(c); return true;
    case 0x96b4f1: fn_0096b4f1(c); return true;
    case 0x96b4f7: fn_0096b4f7(c); return true;
    case 0x96b4fb: fn_0096b4fb(c); return true;
    case 0x96b4ff: fn_0096b4ff(c); return true;
    case 0x96b504: fn_0096b504(c); return true;
    case 0x96b50a: fn_0096b50a(c); return true;
    case 0x96b50b: fn_0096b50b(c); return true;
    case 0x96b511: fn_0096b511(c); return true;
    case 0x96b517: fn_0096b517(c); return true;
    case 0x96b51b: fn_0096b51b(c); return true;
    case 0x96b51f: fn_0096b51f(c); return true;
    case 0x96b52a: fn_0096b52a(c); return true;
    case 0x96b52b: fn_0096b52b(c); return true;
    case 0x96b52c: fn_0096b52c(c); return true;
    case 0x96b530: fn_0096b530(c); return true;
    case 0x96b53f: fn_0096b53f(c); return true;
    case 0x96b562: fn_0096b562(c); return true;
    case 0x96b572: fn_0096b572(c); return true;
    case 0x96b584: fn_0096b584(c); return true;
    case 0x96b5c1: fn_0096b5c1(c); return true;
    case 0x96b5c9: fn_0096b5c9(c); return true;
    case 0x96b5d2: fn_0096b5d2(c); return true;
    case 0x96b5d4: fn_0096b5d4(c); return true;
    case 0x96b5da: fn_0096b5da(c); return true;
    case 0x96b5e0: fn_0096b5e0(c); return true;
    case 0x96b5e9: fn_0096b5e9(c); return true;
    case 0x96b5ef: fn_0096b5ef(c); return true;
    case 0x96b5f8: fn_0096b5f8(c); return true;
    case 0x96b5fe: fn_0096b5fe(c); return true;
    case 0x96b5ff: fn_0096b5ff(c); return true;
    case 0x96b60f: fn_0096b60f(c); return true;
    case 0x96b614: fn_0096b614(c); return true;
    case 0x96b615: fn_0096b615(c); return true;
    case 0x96b61f: fn_0096b61f(c); return true;
    case 0x96b62a: fn_0096b62a(c); return true;
    case 0x96b62f: fn_0096b62f(c); return true;
    case 0x96b63b: fn_0096b63b(c); return true;
    case 0x96b650: fn_0096b650(c); return true;
    case 0x96b66e: fn_0096b66e(c); return true;
    case 0x96b675: fn_0096b675(c); return true;
    case 0x96b684: fn_0096b684(c); return true;
    case 0x96b68c: fn_0096b68c(c); return true;
    case 0x96b695: fn_0096b695(c); return true;
    case 0x96b697: fn_0096b697(c); return true;
    case 0x96b6a0: fn_0096b6a0(c); return true;
    case 0x96b6b0: fn_0096b6b0(c); return true;
    case 0x96b6bd: fn_0096b6bd(c); return true;
    case 0x96b6c6: fn_0096b6c6(c); return true;
    case 0x96b6ce: fn_0096b6ce(c); return true;
    case 0x96b6d0: fn_0096b6d0(c); return true;
    case 0x96b6e8: fn_0096b6e8(c); return true;
    case 0x96b6ef: fn_0096b6ef(c); return true;
    case 0x96b6f3: fn_0096b6f3(c); return true;
    case 0x96b6fa: fn_0096b6fa(c); return true;
    case 0x96b701: fn_0096b701(c); return true;
    case 0x96b703: fn_0096b703(c); return true;
    case 0x96b708: fn_0096b708(c); return true;
    case 0x96b70d: fn_0096b70d(c); return true;
    case 0x96b712: fn_0096b712(c); return true;
    case 0x96b715: fn_0096b715(c); return true;
    case 0x96b721: fn_0096b721(c); return true;
    case 0x96b72a: fn_0096b72a(c); return true;
    case 0x96b737: fn_0096b737(c); return true;
    case 0x96b739: fn_0096b739(c); return true;
    case 0x96b73e: fn_0096b73e(c); return true;
    case 0x96b758: fn_0096b758(c); return true;
    case 0x96b75c: fn_0096b75c(c); return true;
    case 0x96b760: fn_0096b760(c); return true;
    case 0x96b768: fn_0096b768(c); return true;
    case 0x96b770: fn_0096b770(c); return true;
    case 0x96b772: fn_0096b772(c); return true;
    case 0x96b77a: fn_0096b77a(c); return true;
    case 0x96b787: fn_0096b787(c); return true;
    case 0x96b790: fn_0096b790(c); return true;
    case 0x96b7e6: fn_0096b7e6(c); return true;
    case 0x96b7f1: fn_0096b7f1(c); return true;
    case 0x96b806: fn_0096b806(c); return true;
    case 0x96b830: fn_0096b830(c); return true;
    case 0x96b83e: fn_0096b83e(c); return true;
    case 0x96b843: fn_0096b843(c); return true;
    case 0x96b848: fn_0096b848(c); return true;
    case 0x96b851: fn_0096b851(c); return true;
    case 0x96b856: fn_0096b856(c); return true;
    case 0x96b85a: fn_0096b85a(c); return true;
    case 0x96b869: fn_0096b869(c); return true;
    case 0x96b86d: fn_0096b86d(c); return true;
    case 0x96b874: fn_0096b874(c); return true;
    case 0x96b87d: fn_0096b87d(c); return true;
    case 0x96b882: fn_0096b882(c); return true;
    case 0x96b884: fn_0096b884(c); return true;
    case 0x96b887: fn_0096b887(c); return true;
    case 0x96b88b: fn_0096b88b(c); return true;
    case 0x96b8a2: fn_0096b8a2(c); return true;
    case 0x96b8ab: fn_0096b8ab(c); return true;
    case 0x96b8b5: fn_0096b8b5(c); return true;
    case 0x96b8be: fn_0096b8be(c); return true;
    case 0x96b8c3: fn_0096b8c3(c); return true;
    case 0x96b8d8: fn_0096b8d8(c); return true;
    case 0x96b8dd: fn_0096b8dd(c); return true;
    case 0x96b8e1: fn_0096b8e1(c); return true;
    case 0x96b8ea: fn_0096b8ea(c); return true;
    case 0x96b8ee: fn_0096b8ee(c); return true;
    case 0x96b8f2: fn_0096b8f2(c); return true;
    case 0x96b8f8: fn_0096b8f8(c); return true;
    case 0x96b900: fn_0096b900(c); return true;
    case 0x96b904: fn_0096b904(c); return true;
    case 0x96b912: fn_0096b912(c); return true;
    case 0x96b917: fn_0096b917(c); return true;
    case 0x96b925: fn_0096b925(c); return true;
    case 0x96b93a: fn_0096b93a(c); return true;
    case 0x96b947: fn_0096b947(c); return true;
    case 0x96b96c: fn_0096b96c(c); return true;
    case 0x96b979: fn_0096b979(c); return true;
    case 0x96b97e: fn_0096b97e(c); return true;
    case 0x96b98c: fn_0096b98c(c); return true;
    case 0x96b990: fn_0096b990(c); return true;
    case 0x96b99e: fn_0096b99e(c); return true;
    case 0x96b9a3: fn_0096b9a3(c); return true;
    case 0x96b9b1: fn_0096b9b1(c); return true;
    case 0x96b9b6: fn_0096b9b6(c); return true;
    case 0x96b9c4: fn_0096b9c4(c); return true;
    case 0x96ba2a: fn_0096ba2a(c); return true;
    case 0x96ba2e: fn_0096ba2e(c); return true;
    case 0x96ba35: fn_0096ba35(c); return true;
    case 0x96ba39: fn_0096ba39(c); return true;
    case 0x96ba40: fn_0096ba40(c); return true;
    case 0x96ba44: fn_0096ba44(c); return true;
    case 0x96ba4b: fn_0096ba4b(c); return true;
    case 0x96ba4f: fn_0096ba4f(c); return true;
    case 0x96ba55: fn_0096ba55(c); return true;
    case 0x96ba59: fn_0096ba59(c); return true;
    case 0x96ba5f: fn_0096ba5f(c); return true;
    case 0x96ba6a: fn_0096ba6a(c); return true;
    case 0x96ba71: fn_0096ba71(c); return true;
    case 0x96ba78: fn_0096ba78(c); return true;
    case 0x96ba7c: fn_0096ba7c(c); return true;
    case 0x96ba84: fn_0096ba84(c); return true;
    case 0x96ba90: fn_0096ba90(c); return true;
    case 0x96ba9a: fn_0096ba9a(c); return true;
    case 0x96ba9e: fn_0096ba9e(c); return true;
    case 0x96baa4: fn_0096baa4(c); return true;
    case 0x96baaf: fn_0096baaf(c); return true;
    case 0x96bab6: fn_0096bab6(c); return true;
    case 0x96baba: fn_0096baba(c); return true;
    case 0x96bac2: fn_0096bac2(c); return true;
    case 0x96bacf: fn_0096bacf(c); return true;
    case 0x96bada: fn_0096bada(c); return true;
    case 0x96badc: fn_0096badc(c); return true;
    case 0x96bb32: fn_0096bb32(c); return true;
    case 0x96bb42: fn_0096bb42(c); return true;
    case 0x96bb4b: fn_0096bb4b(c); return true;
    case 0x96bb4e: fn_0096bb4e(c); return true;
    case 0x96bb54: fn_0096bb54(c); return true;
    case 0x96bb57: fn_0096bb57(c); return true;
    case 0x96bb5d: fn_0096bb5d(c); return true;
    case 0x96bb60: fn_0096bb60(c); return true;
    case 0x96bb66: fn_0096bb66(c); return true;
    case 0x96bb69: fn_0096bb69(c); return true;
    case 0x96bb6e: fn_0096bb6e(c); return true;
    case 0x96bb71: fn_0096bb71(c); return true;
    case 0x96bb80: fn_0096bb80(c); return true;
    case 0x96bb83: fn_0096bb83(c); return true;
    case 0x96bb86: fn_0096bb86(c); return true;
    case 0x96bb89: fn_0096bb89(c); return true;
    case 0x96bb8f: fn_0096bb8f(c); return true;
    case 0x96bb9f: fn_0096bb9f(c); return true;
    case 0x96bbad: fn_0096bbad(c); return true;
    case 0x96bbb1: fn_0096bbb1(c); return true;
    default: return false;
    }
}
