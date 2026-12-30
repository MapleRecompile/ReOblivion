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
__attribute__((noinline)) void fn_009572df(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 009572df MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 009572e2 SUB EDX,EBX */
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
    c->r[0] = 0x4ec4ec4fu;  /* 009572e4 MOV EAX,0x4ec4ec4f */
    imul32(c, (uint32_t)(c->r[2]));  /* 009572e9 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 009572eb SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 009572ee MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 009572f0 SHR EAX,0x1f */
    {   /* 009572f3 ADD EAX,EDX */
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
    c->eip = 0x9572f3u; recomp_jump(c, 0x9572f5u); return;
}
__attribute__((noinline)) void fn_009572f5(X86 *RECOMP_CTX c) {
    c->r[2] = 0x4ec4ec4u;  /* 009572f5 MOV EDX,0x4ec4ec4 */
    {   /* 009572fa SUB EDX,EAX */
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
    {   /* 009572fc CMP EDX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x9572feu; recomp_jump(c, 0x957307u); return; }  /* 009572fe JAE 0x957307 */
    c->eip = 0x9572feu; recomp_jump(c, 0x957300u); return;
}
__attribute__((noinline)) void fn_00957300(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00957300 MOV ECX,ESI */
    {   /* 00957302 CALL 0x5463f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x957307u);
        recomp_call(c, 0x5463f0u);
    }
    c->eip = 0x957302u; recomp_jump(c, 0x957307u); return;
}
__attribute__((noinline)) void fn_00957307(X86 *RECOMP_CTX c) {
    {   /* 00957307 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x957309u; recomp_jump(c, 0x95730fu); return; }  /* 00957309 JNE 0x95730f */
    c->eip = 0x957309u; recomp_jump(c, 0x95730bu); return;
}
__attribute__((noinline)) void fn_0095730b(X86 *RECOMP_CTX c) {
    {   /* 0095730b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95730du; recomp_jump(c, 0x957325u); return;  /* 0095730d JMP 0x957325 */
}
__attribute__((noinline)) void fn_0095730f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0095730f MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 00957312 SUB EDX,EBX */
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
    c->r[0] = 0x4ec4ec4fu;  /* 00957314 MOV EAX,0x4ec4ec4f */
    imul32(c, (uint32_t)(c->r[2]));  /* 00957319 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0095731b SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0095731e MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 00957320 SHR EAX,0x1f */
    {   /* 00957323 ADD EAX,EDX */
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
    c->eip = 0x957323u; recomp_jump(c, 0x957325u); return;
}
__attribute__((noinline)) void fn_00957325(X86 *RECOMP_CTX c) {
    {   /* 00957325 ADD EAX,EDI */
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
    {   /* 00957327 CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x957329u; recomp_jump(c, 0x957452u); return; }  /* 00957329 JAE 0x957452 */
    c->eip = 0x957329u; recomp_jump(c, 0x95732fu); return;
}
__attribute__((noinline)) void fn_0095732f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0095732f MOV EAX,ECX */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 00957331 SHR EAX,0x1 */
    c->r[2] = 0x4ec4ec4u;  /* 00957333 MOV EDX,0x4ec4ec4 */
    {   /* 00957338 SUB EDX,EAX */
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
    {   /* 0095733a CMP EDX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x95733cu; recomp_jump(c, 0x957342u); return; }  /* 0095733c JAE 0x957342 */
    c->eip = 0x95733cu; recomp_jump(c, 0x95733eu); return;
}
__attribute__((noinline)) void fn_0095733e(X86 *RECOMP_CTX c) {
    {   /* 0095733e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x957340u; recomp_jump(c, 0x957344u); return;  /* 00957340 JMP 0x957344 */
}
__attribute__((noinline)) void fn_00957342(X86 *RECOMP_CTX c) {
    {   /* 00957342 ADD ECX,EAX */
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
    c->eip = 0x957342u; recomp_jump(c, 0x957344u); return;
}
__attribute__((noinline)) void fn_00957344(X86 *RECOMP_CTX c) {
    {   /* 00957344 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x957346u; recomp_jump(c, 0x95734cu); return; }  /* 00957346 JNE 0x95734c */
    c->eip = 0x957346u; recomp_jump(c, 0x957348u); return;
}
__attribute__((noinline)) void fn_00957348(X86 *RECOMP_CTX c) {
    {   /* 00957348 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x95734au; recomp_jump(c, 0x957362u); return;  /* 0095734a JMP 0x957362 */
}
__attribute__((noinline)) void fn_0095734c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0095734c MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0095734f SUB EDX,EBX */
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
    c->r[0] = 0x4ec4ec4fu;  /* 00957351 MOV EAX,0x4ec4ec4f */
    imul32(c, (uint32_t)(c->r[2]));  /* 00957356 IMUL EDX */
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 00957358 SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0095735b MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0095735d SHR EAX,0x1f */
    {   /* 00957360 ADD EAX,EDX */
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
    c->eip = 0x957360u; recomp_jump(c, 0x957362u); return;
}
__attribute__((noinline)) void fn_00957362(X86 *RECOMP_CTX c) {
    {   /* 00957362 ADD EAX,EDI */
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
    {   /* 00957364 CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x957366u; recomp_jump(c, 0x957373u); return; }  /* 00957366 JAE 0x957373 */
    c->eip = 0x957366u; recomp_jump(c, 0x957368u); return;
}
__attribute__((noinline)) void fn_00957368(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00957368 MOV ECX,ESI */
    {   /* 0095736a CALL 0x543490 */
        c->r[4] -= 4; wr32(c->r[4], 0x95736fu);
        recomp_call(c, 0x543490u);
    }
    c->eip = 0x95736au; recomp_jump(c, 0x95736fu); return;
}
__attribute__((noinline)) void fn_0095736f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0095736f MOV ECX,EAX */
    {   /* 00957371 ADD ECX,EDI */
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
    c->eip = 0x957371u; recomp_jump(c, 0x957373u); return;
}
__attribute__((noinline)) void fn_00957373(X86 *RECOMP_CTX c) {
    c->r[1] = imul2_32_f(c, c->r[1], 0x34u);  /* 00957373 IMUL ECX,ECX,0x34 */
    {   /* 00957376 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[1]));  /* 00957377 MOV dword ptr [EBP + 0xc],ECX */
    {   /* 0095737a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95737fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x95737au; recomp_jump(c, 0x95737fu); return;
}
__attribute__((noinline)) void fn_0095737f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0095737f MOV ECX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 00957382 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 00957385 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 00957386 MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00957388 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0095738b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095738c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095738d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0095738e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffacu), (uint32_t)(c->r[3]));  /* 0095738f MOV dword ptr [EBP + -0x54],EBX */
    wr32((c->r[5] + 0xffffffb4u), (uint32_t)(c->r[3]));  /* 00957392 MOV dword ptr [EBP + -0x4c],EBX */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 00957395 MOV byte ptr [EBP + -0x4],0x1 */
    {   /* 00957399 CALL 0x9568b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x95739eu);
        recomp_call(c, 0x9568b0u);
    }
    c->eip = 0x957399u; recomp_jump(c, 0x95739eu); return;
}
bool unit_009572df(X86* c, uint32_t va) {
    switch (va) {
    case 0x9572df: fn_009572df(c); return true;
    case 0x9572f5: fn_009572f5(c); return true;
    case 0x957300: fn_00957300(c); return true;
    case 0x957307: fn_00957307(c); return true;
    case 0x95730b: fn_0095730b(c); return true;
    case 0x95730f: fn_0095730f(c); return true;
    case 0x957325: fn_00957325(c); return true;
    case 0x95732f: fn_0095732f(c); return true;
    case 0x95733e: fn_0095733e(c); return true;
    case 0x957342: fn_00957342(c); return true;
    case 0x957344: fn_00957344(c); return true;
    case 0x957348: fn_00957348(c); return true;
    case 0x95734c: fn_0095734c(c); return true;
    case 0x957362: fn_00957362(c); return true;
    case 0x957368: fn_00957368(c); return true;
    case 0x95736f: fn_0095736f(c); return true;
    case 0x957373: fn_00957373(c); return true;
    case 0x95737f: fn_0095737f(c); return true;
    default: return false;
    }
}
