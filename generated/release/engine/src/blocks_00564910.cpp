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
__attribute__((noinline)) void fn_00964910(X86 *RECOMP_CTX c) {
    {   /* 00964910 INC EDX */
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
    c->eip = 0x964910u; recomp_jump(c, 0x964911u); return;
}
__attribute__((noinline)) void fn_00964911(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[2])) & 0xffu);  /* 00964911 MOV AL,byte ptr [EDX] */
    c->r[6] = (uint32_t)((uint8_t)c->r[0]);  /* 00964913 MOVZX ESI,AL */
    {   /* 00964916 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 00964918 MOV ECX,ESI */
    {   /* 0096491a AND ECX,EDI */
        uint32_t r_ = (c->r[1] & c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0096491c INC EBX */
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
    c->r[3] = shl32_f(c, c->r[3], (uint32_t)(uint8_t)c->r[1]);  /* 0096491d SHL EBX,CL */
    c->r[6] = shr32_f(c, c->r[6], 0x3u);  /* 0096491f SHR ESI,0x3 */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[5] + c->r[6] + 0xffffffdcu))) & 0xffu);  /* 00964922 MOV CL,byte ptr [EBP + ESI*0x1 + -0x24] */
    {   /* 00964926 TEST CL,BL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x964928u; recomp_jump(c, 0x96490cu); return; }  /* 00964928 JNE 0x96490c */
    c->eip = 0x964928u; recomp_jump(c, 0x96492au); return;
}
__attribute__((noinline)) void fn_0096492a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[2];  /* 0096492a MOV EBX,EDX */
    c->eip = 0x96492cu; recomp_jump(c, 0x964946u); return;  /* 0096492c JMP 0x964946 */
}
__attribute__((noinline)) void fn_0096492e(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd8(c->r[2]));  /* 0096492e MOVZX ESI,byte ptr [EDX] */
    {   /* 00964931 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 00964933 MOV ECX,ESI */
    {   /* 00964935 AND ECX,EDI */
        uint32_t r_ = (c->r[1] & c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964937 INC EAX */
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
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 00964938 SHL EAX,CL */
    c->r[6] = shr32_f(c, c->r[6], 0x3u);  /* 0096493a SHR ESI,0x3 */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[5] + c->r[6] + 0xffffffdcu))) & 0xffu);  /* 0096493d MOV CL,byte ptr [EBP + ESI*0x1 + -0x24] */
    {   /* 00964941 TEST CL,AL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x964943u; recomp_jump(c, 0x96494du); return; }  /* 00964943 JNE 0x96494d */
    c->eip = 0x964943u; recomp_jump(c, 0x964945u); return;
}
__attribute__((noinline)) void fn_00964945(X86 *RECOMP_CTX c) {
    {   /* 00964945 INC EDX */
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
    c->eip = 0x964945u; recomp_jump(c, 0x964946u); return;
}
__attribute__((noinline)) void fn_00964946(X86 *RECOMP_CTX c) {
    {   /* 00964946 CMP byte ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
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
    if (!c->eflags_zf) { c->eip = 0x964949u; recomp_jump(c, 0x96492eu); return; }  /* 00964949 JNE 0x96492e */
    c->eip = 0x964949u; recomp_jump(c, 0x96494bu); return;
}
__attribute__((noinline)) void fn_0096494b(X86 *RECOMP_CTX c) {
    c->eip = 0x96494bu; recomp_jump(c, 0x964951u); return;  /* 0096494b JMP 0x964951 */
}
__attribute__((noinline)) void fn_0096494d(X86 *RECOMP_CTX c) {
    wr8(c->r[2], (uint8_t)(0x0u));  /* 0096494d MOV byte ptr [EDX],0x0 */
    {   /* 00964950 INC EDX */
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
    c->eip = 0x964950u; recomp_jump(c, 0x964951u); return;
}
__attribute__((noinline)) void fn_00964951(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffd8u));  /* 00964951 MOV EAX,dword ptr [EBP + -0x28] */
    c->r[1] = rd32((c->r[5] + 0xfffffffcu));  /* 00964954 MOV ECX,dword ptr [EBP + -0x4] */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[2]));  /* 00964957 MOV dword ptr [EAX + 0x18],EDX */
    c->r[0] = c->r[3];  /* 0096495a MOV EAX,EBX */
    {   /* 0096495c SUB EAX,EDX */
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
    {   /* 0096495e NEG EAX */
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
    {   /* 00964960 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00964961 SBB EAX,EAX */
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
    {   /* 00964963 AND EAX,EBX */
        uint32_t r_ = (c->r[0] & c->r[3]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964965 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00964966 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00964967 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x96496cu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x964967u; recomp_jump(c, 0x96496cu); return;
}
__attribute__((noinline)) void fn_0096496c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[5]; c->r[5] = rd32(c->r[4]); c->r[4] += 4;  /* 0096496c LEAVE */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0096496d RET */
}
__attribute__((noinline)) void fn_00964a11(X86 *RECOMP_CTX c) {
    {   /* 00964a11 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 00964a12 MOV EBP,ESP */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 00964a14 MOV EAX,dword ptr [EBP + 0x10] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 00964a17 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 00964a1a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964a1b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964a1c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0xffffffffu);  /* 00964a1d LEA EDI,dword ptr [EAX + -0x1] */
    c->r[7] = imul2_32_f(c, c->r[7], rd32((c->r[5] + 0x14u)));  /* 00964a20 IMUL EDI,dword ptr [EBP + 0x14] */
    {   /* 00964a24 ADD EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    {   /* 00964a26 CMP ECX,EDI */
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[1]));  /* 00964a28 MOV dword ptr [EBP + 0xc],ECX */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x964a2bu; recomp_jump(c, 0x964a78u); return; }  /* 00964a2b JA 0x964a78 */
    c->eip = 0x964a2bu; recomp_jump(c, 0x964a2du); return;
}
__attribute__((noinline)) void fn_00964a2d(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00964a2d MOV EBX,EAX */
    c->r[3] = shr32_f(c, c->r[3], 0x1u);  /* 00964a2f SHR EBX,0x1 */
    if (c->eflags_zf) { c->eip = 0x964a31u; recomp_jump(c, 0x964a83u); return; }  /* 00964a31 JE 0x964a83 */
    c->eip = 0x964a31u; recomp_jump(c, 0x964a33u); return;
}
__attribute__((noinline)) void fn_00964a33(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 00964a33 MOV dword ptr [EBP + 0x10],EAX */
    {   /* 00964a36 AND dword ptr [EBP + 0x10],0x1 */
        uint32_t ad_ = (c->r[5] + 0x10u);
        uint32_t r_ = (rd32(ad_) & 0x1u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[3];  /* 00964a3a MOV EAX,EBX */
    if (!c->eflags_zf) { c->eip = 0x964a3cu; recomp_jump(c, 0x964a41u); return; }  /* 00964a3c JNE 0x964a41 */
    c->eip = 0x964a3cu; recomp_jump(c, 0x964a3eu); return;
}
__attribute__((noinline)) void fn_00964a3e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0xffffffffu);  /* 00964a3e LEA EAX,dword ptr [EBX + -0x1] */
    c->eip = 0x964a3eu; recomp_jump(c, 0x964a41u); return;
}
__attribute__((noinline)) void fn_00964a41(X86 *RECOMP_CTX c) {
    c->r[0] = imul2_32_f(c, c->r[0], rd32((c->r[5] + 0x14u)));  /* 00964a41 IMUL EAX,dword ptr [EBP + 0x14] */
    {   /* 00964a45 ADD EAX,dword ptr [EBP + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[5] + 0xcu));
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
    c->r[6] = c->r[0];  /* 00964a48 MOV ESI,EAX */
    {   /* 00964a4a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964a4b PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964a4e CALL dword ptr [EBP + 0x18] */
        uint32_t t_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x964a51u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x964a4eu; recomp_jump(c, 0x964a51u); return;
}
__attribute__((noinline)) void fn_00964a51(X86 *RECOMP_CTX c) {
    {   /* 00964a51 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964a53 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00964a54 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x964a55u; recomp_jump(c, 0x964a7fu); return; }  /* 00964a55 JE 0x964a7f */
    c->eip = 0x964a55u; recomp_jump(c, 0x964a57u); return;
}
__attribute__((noinline)) void fn_00964a57(X86 *RECOMP_CTX c) {
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x964a57u; recomp_jump(c, 0x964a69u); return; }  /* 00964a57 JGE 0x964a69 */
    c->eip = 0x964a57u; recomp_jump(c, 0x964a59u); return;
}
__attribute__((noinline)) void fn_00964a59(X86 *RECOMP_CTX c) {
    {   /* 00964a59 SUB ESI,dword ptr [EBP + 0x14] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0x14u));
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
    {   /* 00964a5c CMP dword ptr [EBP + 0x10],0x0 */
        uint32_t ad_ = (c->r[5] + 0x10u);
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
    c->r[7] = c->r[6];  /* 00964a60 MOV EDI,ESI */
    if (!c->eflags_zf) { c->eip = 0x964a62u; recomp_jump(c, 0x964a71u); return; }  /* 00964a62 JNE 0x964a71 */
    c->eip = 0x964a62u; recomp_jump(c, 0x964a64u); return;
}
__attribute__((noinline)) void fn_00964a64(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0xffffffffu);  /* 00964a64 LEA EAX,dword ptr [EBX + -0x1] */
    c->eip = 0x964a67u; recomp_jump(c, 0x964a73u); return;  /* 00964a67 JMP 0x964a73 */
}
__attribute__((noinline)) void fn_00964a69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 00964a69 MOV EAX,dword ptr [EBP + 0x14] */
    {   /* 00964a6c ADD ESI,EAX */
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[6]));  /* 00964a6e MOV dword ptr [EBP + 0xc],ESI */
    c->eip = 0x964a6eu; recomp_jump(c, 0x964a71u); return;
}
__attribute__((noinline)) void fn_00964a71(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 00964a71 MOV EAX,EBX */
    c->eip = 0x964a71u; recomp_jump(c, 0x964a73u); return;
}
__attribute__((noinline)) void fn_00964a73(X86 *RECOMP_CTX c) {
    {   /* 00964a73 CMP dword ptr [EBP + 0xc],EDI */
        uint32_t ad_ = (c->r[5] + 0xcu);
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x964a76u; recomp_jump(c, 0x964a2du); return; }  /* 00964a76 JBE 0x964a2d */
    c->eip = 0x964a76u; recomp_jump(c, 0x964a78u); return;
}
__attribute__((noinline)) void fn_00964a78(X86 *RECOMP_CTX c) {
    {   /* 00964a78 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x964a78u; recomp_jump(c, 0x964a7au); return;
}
__attribute__((noinline)) void fn_00964a7a(X86 *RECOMP_CTX c) {
    {   /* 00964a7a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00964a7b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00964a7c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00964a7d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964a7e RET */
}
__attribute__((noinline)) void fn_00964a7f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00964a7f MOV EAX,ESI */
    c->eip = 0x964a81u; recomp_jump(c, 0x964a7au); return;  /* 00964a81 JMP 0x964a7a */
}
__attribute__((noinline)) void fn_00964a83(X86 *RECOMP_CTX c) {
    {   /* 00964a83 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x964a85u; recomp_jump(c, 0x964a78u); return; }  /* 00964a85 JE 0x964a78 */
    c->eip = 0x964a85u; recomp_jump(c, 0x964a87u); return;
}
__attribute__((noinline)) void fn_00964a87(X86 *RECOMP_CTX c) {
    {   /* 00964a87 PUSH dword ptr [EBP + 0xc] */
        uint32_t v_ = rd32((c->r[5] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964a8a PUSH dword ptr [EBP + 0x8] */
        uint32_t v_ = rd32((c->r[5] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964a8d CALL dword ptr [EBP + 0x18] */
        uint32_t t_ = rd32((c->r[5] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x964a90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x964a8du; recomp_jump(c, 0x964a90u); return;
}
__attribute__((noinline)) void fn_00964a90(X86 *RECOMP_CTX c) {
    {   /* 00964a90 NEG EAX */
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
    {   /* 00964a92 SBB EAX,EAX */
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
    {   /* 00964a94 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->r[0] = ~c->r[0];  /* 00964a95 NOT EAX */
    {   /* 00964a97 AND EAX,dword ptr [EBP + 0xc] */
        uint32_t r_ = (c->r[0] & rd32((c->r[5] + 0xcu))) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964a9a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = 0x964a9bu; recomp_jump(c, 0x964a7au); return;  /* 00964a9b JMP 0x964a7a */
}
__attribute__((noinline)) void fn_00964aa0(X86 *RECOMP_CTX c) {
    {   /* 00964aa0 CMP dword ptr [0xb5495c],0x0 */
        uint32_t ad_ = 0xb5495cu;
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
    if (c->eflags_zf) { c->eip = 0x964aa7u; recomp_jump(c, 0x96f75du); return; }  /* 00964aa7 JE 0x96f75d */
    c->eip = 0x964aa7u; recomp_jump(c, 0x964aadu); return;
}
__attribute__((noinline)) void fn_00964aad(X86 *RECOMP_CTX c) {
    {   /* 00964aad SUB ESP,0x8 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(sse_mxcsr(c)));  /* 00964ab0 STMXCSR dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00964ab5 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00964ab9 AND EAX,0x1f80 */
        uint32_t r_ = (c->r[0] & 0x1f80u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964abe CMP EAX,0x1f80 */
        uint32_t a_ = c->r[0], b_ = 0x1f80u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x964ac3u; recomp_jump(c, 0x964ad4u); return; }  /* 00964ac3 JNE 0x964ad4 */
    c->eip = 0x964ac3u; recomp_jump(c, 0x964ac5u); return;
}
__attribute__((noinline)) void fn_00964ac5(X86 *RECOMP_CTX c) {
    wr16(c->r[4], c->fpu_cw);  /* 00964ac5 FNSTCW word ptr [ESP] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(c->r[4])) & 0xffffu);  /* 00964ac8 MOV AX,word ptr [ESP] */
    {   /* 00964acc AND AX,0x7f */
        uint32_t r_ = ((uint16_t)c->r[0] & 0x7fu) & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964ad0 CMP AX,0x7f */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x7fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x964ad0u; recomp_jump(c, 0x964ad4u); return;
}
__attribute__((noinline)) void fn_00964ad4(X86 *RECOMP_CTX c) {
    c->r[4] = (c->r[4] + 0x8u);  /* 00964ad4 LEA ESP,dword ptr [ESP + 0x8] */
    if (!c->eflags_zf) { c->eip = 0x964ad8u; recomp_jump(c, 0x96f75du); return; }  /* 00964ad8 JNE 0x96f75d */
    c->eip = 0x964ad8u; recomp_jump(c, 0x964adeu); return;
}
__attribute__((noinline)) void fn_00964ade(X86 *RECOMP_CTX c) {
    c->eip = 0x964adeu; recomp_jump(c, 0x964ae0u); return;  /* 00964ade JMP 0x964ae0 */
}
__attribute__((noinline)) void fn_00964ae0(X86 *RECOMP_CTX c) {
    {   /* 00964ae0 MOVQ XMM0,qword ptr [ESP + 0x4] */
        uint32_t s0_ = rd32((c->r[4] + 0x4u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x4u) + 4u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 00964ae6 MOVAPD XMM2,xmmword ptr [0xa60cb0] */
        uint32_t d0_ = c->xmm[2][0];
        uint32_t d1_ = c->xmm[2][1];
        uint32_t d2_ = c->xmm[2][2];
        uint32_t d3_ = c->xmm[2][3];
        uint32_t s0_ = rd32(0xa60cb0u + 0u);
        uint32_t s1_ = rd32(0xa60cb0u + 4u);
        uint32_t s2_ = rd32(0xa60cb0u + 8u);
        uint32_t s3_ = rd32(0xa60cb0u + 12u);
        c->xmm[2][0] = s0_;
        c->xmm[2][1] = s1_;
        c->xmm[2][2] = s2_;
        c->xmm[2][3] = s3_;
    }
    {   /* 00964aee MOVAPD XMM1,XMM0 */
        uint32_t d0_ = c->xmm[1][0];
        uint32_t d1_ = c->xmm[1][1];
        uint32_t d2_ = c->xmm[1][2];
        uint32_t d3_ = c->xmm[1][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[1][0] = s0_;
        c->xmm[1][1] = s1_;
        c->xmm[1][2] = s2_;
        c->xmm[1][3] = s3_;
    }
    {   /* 00964af2 MOVAPD XMM7,XMM0 */
        uint32_t d0_ = c->xmm[7][0];
        uint32_t d1_ = c->xmm[7][1];
        uint32_t d2_ = c->xmm[7][2];
        uint32_t d3_ = c->xmm[7][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[7][0] = s0_;
        c->xmm[7][1] = s1_;
        c->xmm[7][2] = s2_;
        c->xmm[7][3] = s3_;
    }
    {   /* 00964af6 PSRLQ XMM0,0x34 */
        uint64_t n_ = 52u, q_[2];
        memcpy(q_, c->xmm[0], 16);
        for (auto &x_ : q_) x_ = n_ < 64 ? x_ >> n_ : 0;
        memcpy(c->xmm[0], q_, 16);
    }
    c->r[0] = c->xmm[0][0];  /* 00964afb MOVD EAX,XMM0 */
    {   /* 00964aff ANDPD XMM0,xmmword ptr [0xa60cd0] */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = rd32(0xa60cd0u + 0u);
        uint32_t s1_ = rd32(0xa60cd0u + 4u);
        uint32_t s2_ = rd32(0xa60cd0u + 8u);
        uint32_t s3_ = rd32(0xa60cd0u + 12u);
        c->xmm[0][0] = d0_ & s0_;
        c->xmm[0][1] = d1_ & s1_;
        c->xmm[0][2] = d2_ & s2_;
        c->xmm[0][3] = d3_ & s3_;
    }
    {   /* 00964b07 PSUBD XMM2,XMM0 */
        uint32_t x_[4], y_[4];
        memcpy(x_, c->xmm[2], 16);
        memcpy(y_, c->xmm[0], 16);
        for (unsigned i_=0; i_<4; ++i_) x_[i_] = x_[i_] - y_[i_];
        memcpy(c->xmm[2], x_, 16);
    }
    {   /* 00964b0b PSRLQ XMM1,XMM2 */
        uint64_t n_ = (uint64_t(c->xmm[2][1]) << 32) | c->xmm[2][0], q_[2];
        memcpy(q_, c->xmm[1], 16);
        for (auto &x_ : q_) x_ = n_ < 64 ? x_ >> n_ : 0;
        memcpy(c->xmm[1], q_, 16);
    }
    {   /* 00964b0f TEST EAX,0x800 */
        uint32_t r_ = (c->r[0] & 0x800u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x964b14u; recomp_jump(c, 0x964b62u); return; }  /* 00964b14 JE 0x964b62 */
    c->eip = 0x964b14u; recomp_jump(c, 0x964b16u); return;
}
__attribute__((noinline)) void fn_00964b16(X86 *RECOMP_CTX c) {
    {   /* 00964b16 CMP EAX,0xbff */
        uint32_t a_ = c->r[0], b_ = 0xbffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x964b1bu; recomp_jump(c, 0x964b9au); return; }  /* 00964b1b JL 0x964b9a */
    c->eip = 0x964b1bu; recomp_jump(c, 0x964b1du); return;
}
__attribute__((noinline)) void fn_00964b1d(X86 *RECOMP_CTX c) {
    {   /* 00964b1d PSLLQ XMM1,XMM2 */
        uint64_t n_ = (uint64_t(c->xmm[2][1]) << 32) | c->xmm[2][0], q_[2];
        memcpy(q_, c->xmm[1], 16);
        for (auto &x_ : q_) x_ = n_ < 64 ? x_ << n_ : 0;
        memcpy(c->xmm[1], q_, 16);
    }
    {   /* 00964b21 CMP EAX,0xc32 */
        uint32_t a_ = c->r[0], b_ = 0xc32u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x964b26u; recomp_jump(c, 0x964b33u); return; }  /* 00964b26 JG 0x964b33 */
    c->eip = 0x964b26u; recomp_jump(c, 0x964b28u); return;
}
__attribute__((noinline)) void fn_00964b28(X86 *RECOMP_CTX c) {
    {   /* 00964b28 MOVQ qword ptr [ESP + 0x4],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        wr32((c->r[4] + 0x4u) + 0u, s0_);
        wr32((c->r[4] + 0x4u) + 4u, s1_);
    }
    fpush(c, rdf64((c->r[4] + 0x4u)));  /* 00964b2e FLD double ptr [ESP + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964b32 RET */
}
__attribute__((noinline)) void fn_00964b33(X86 *RECOMP_CTX c) {
    recomp_comis(c, xmm_f64(c, 7), xmm_f64(c, 7));  /* 00964b33 UCOMISD XMM7,XMM7 */
    if (!c->eflags_pf) { c->eip = 0x964b37u; recomp_jump(c, 0x964b5du); return; }  /* 00964b37 JNP 0x964b5d */
    c->eip = 0x964b37u; recomp_jump(c, 0x964b39u); return;
}
__attribute__((noinline)) void fn_00964b39(X86 *RECOMP_CTX c) {
    c->r[2] = 0x3ecu;  /* 00964b39 MOV EDX,0x3ec */
    {   /* 00964b3e SUB ESP,0x10 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 00964b41 MOV dword ptr [ESP + 0xc],EDX */
    c->r[2] = c->r[4];  /* 00964b45 MOV EDX,ESP */
    {   /* 00964b47 ADD EDX,0x14 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 00964b4a MOV dword ptr [ESP + 0x8],EDX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 00964b4e MOV dword ptr [ESP + 0x4],EDX */
    wr32(c->r[4], (uint32_t)(c->r[2]));  /* 00964b52 MOV dword ptr [ESP],EDX */
    {   /* 00964b55 CALL 0x96c6dc */
        c->r[4] -= 4; wr32(c->r[4], 0x964b5au);
        recomp_call(c, 0x96c6dcu);
    }
    c->eip = 0x964b55u; recomp_jump(c, 0x964b5au); return;
}
__attribute__((noinline)) void fn_00964b5a(X86 *RECOMP_CTX c) {
    {   /* 00964b5a ADD ESP,0x10 */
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
    c->eip = 0x964b5au; recomp_jump(c, 0x964b5du); return;
}
__attribute__((noinline)) void fn_00964b5d(X86 *RECOMP_CTX c) {
    fpush(c, rdf64((c->r[4] + 0x4u)));  /* 00964b5d FLD double ptr [ESP + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964b61 RET */
}
__attribute__((noinline)) void fn_00964b62(X86 *RECOMP_CTX c) {
    {   /* 00964b62 MOVQ XMM0,qword ptr [ESP + 0x4] */
        uint32_t s0_ = rd32((c->r[4] + 0x4u) + 0u);
        uint32_t s1_ = rd32((c->r[4] + 0x4u) + 4u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = 0u;
        c->xmm[0][3] = 0u;
    }
    {   /* 00964b68 PSLLQ XMM1,XMM2 */
        uint64_t n_ = (uint64_t(c->xmm[2][1]) << 32) | c->xmm[2][0], q_[2];
        memcpy(q_, c->xmm[1], 16);
        for (auto &x_ : q_) x_ = n_ < 64 ? x_ << n_ : 0;
        memcpy(c->xmm[1], q_, 16);
    }
    {   /* 00964b6c MOVAPD XMM3,XMM0 */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        c->xmm[3][0] = s0_;
        c->xmm[3][1] = s1_;
        c->xmm[3][2] = s2_;
        c->xmm[3][3] = s3_;
    }
    {   /* 00964b70 CMPNLEPD XMM0,XMM1 */
        double a0_ = sse_double((uint64_t)c->xmm[0][0] | (uint64_t)c->xmm[0][1] << 32);
        double b0_ = sse_double((uint64_t)c->xmm[1][0] | (uint64_t)c->xmm[1][1] << 32);
        double a1_ = sse_double((uint64_t)c->xmm[0][2] | (uint64_t)c->xmm[0][3] << 32);
        double b1_ = sse_double((uint64_t)c->xmm[1][2] | (uint64_t)c->xmm[1][3] << 32);
        uint32_t mask0_ = sse_compare(a0_, b0_, 6u);
        c->xmm[0][0] = mask0_;
        c->xmm[0][1] = mask0_;
        uint32_t mask1_ = sse_compare(a1_, b1_, 6u);
        c->xmm[0][2] = mask1_;
        c->xmm[0][3] = mask1_;
    }
    {   /* 00964b75 CMP EAX,0x3ff */
        uint32_t a_ = c->r[0], b_ = 0x3ffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x964b7au; recomp_jump(c, 0x964ba1u); return; }  /* 00964b7a JL 0x964ba1 */
    c->eip = 0x964b7au; recomp_jump(c, 0x964b7cu); return;
}
__attribute__((noinline)) void fn_00964b7c(X86 *RECOMP_CTX c) {
    {   /* 00964b7c CMP EAX,0x432 */
        uint32_t a_ = c->r[0], b_ = 0x432u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x964b81u; recomp_jump(c, 0x964b33u); return; }  /* 00964b81 JG 0x964b33 */
    c->eip = 0x964b81u; recomp_jump(c, 0x964b83u); return;
}
__attribute__((noinline)) void fn_00964b83(X86 *RECOMP_CTX c) {
    {   /* 00964b83 ANDPD XMM0,xmmword ptr [0xa60ca0] */
        uint32_t d0_ = c->xmm[0][0];
        uint32_t d1_ = c->xmm[0][1];
        uint32_t d2_ = c->xmm[0][2];
        uint32_t d3_ = c->xmm[0][3];
        uint32_t s0_ = rd32(0xa60ca0u + 0u);
        uint32_t s1_ = rd32(0xa60ca0u + 4u);
        uint32_t s2_ = rd32(0xa60ca0u + 8u);
        uint32_t s3_ = rd32(0xa60ca0u + 12u);
        c->xmm[0][0] = d0_ & s0_;
        c->xmm[0][1] = d1_ & s1_;
        c->xmm[0][2] = d2_ & s2_;
        c->xmm[0][3] = d3_ & s3_;
    }
    xmm_set_f64(c, 1, xmm_f64(c, 1) + xmm_f64(c, 0));  /* 00964b8b ADDSD XMM1,XMM0 */
    {   /* 00964b8f MOVQ qword ptr [ESP + 0x4],XMM1 */
        uint32_t s0_ = c->xmm[1][0];
        uint32_t s1_ = c->xmm[1][1];
        wr32((c->r[4] + 0x4u) + 0u, s0_);
        wr32((c->r[4] + 0x4u) + 4u, s1_);
    }
    fpush(c, rdf64((c->r[4] + 0x4u)));  /* 00964b95 FLD double ptr [ESP + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964b99 RET */
}
__attribute__((noinline)) void fn_00964b9a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa60ce0u));  /* 00964b9a FLD double ptr [0xa60ce0] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964ba0 RET */
}
__attribute__((noinline)) void fn_00964ba1(X86 *RECOMP_CTX c) {
    {   /* 00964ba1 CMPNLEPD XMM3,xmmword ptr [0xa60cc0] */
        double a0_ = sse_double((uint64_t)c->xmm[3][0] | (uint64_t)c->xmm[3][1] << 32);
        double b0_ = sse_double((uint64_t)rd32(0xa60cc0u + 0u) | (uint64_t)rd32(0xa60cc0u + 4u) << 32);
        double a1_ = sse_double((uint64_t)c->xmm[3][2] | (uint64_t)c->xmm[3][3] << 32);
        double b1_ = sse_double((uint64_t)rd32(0xa60cc0u + 8u) | (uint64_t)rd32(0xa60cc0u + 12u) << 32);
        uint32_t mask0_ = sse_compare(a0_, b0_, 6u);
        c->xmm[3][0] = mask0_;
        c->xmm[3][1] = mask0_;
        uint32_t mask1_ = sse_compare(a1_, b1_, 6u);
        c->xmm[3][2] = mask1_;
        c->xmm[3][3] = mask1_;
    }
    {   /* 00964baa ANDPD XMM3,xmmword ptr [0xa60ca0] */
        uint32_t d0_ = c->xmm[3][0];
        uint32_t d1_ = c->xmm[3][1];
        uint32_t d2_ = c->xmm[3][2];
        uint32_t d3_ = c->xmm[3][3];
        uint32_t s0_ = rd32(0xa60ca0u + 0u);
        uint32_t s1_ = rd32(0xa60ca0u + 4u);
        uint32_t s2_ = rd32(0xa60ca0u + 8u);
        uint32_t s3_ = rd32(0xa60ca0u + 12u);
        c->xmm[3][0] = d0_ & s0_;
        c->xmm[3][1] = d1_ & s1_;
        c->xmm[3][2] = d2_ & s2_;
        c->xmm[3][3] = d3_ & s3_;
    }
    {   /* 00964bb2 MOVQ qword ptr [ESP + 0x4],XMM3 */
        uint32_t s0_ = c->xmm[3][0];
        uint32_t s1_ = c->xmm[3][1];
        wr32((c->r[4] + 0x4u) + 0u, s0_);
        wr32((c->r[4] + 0x4u) + 4u, s1_);
    }
    fpush(c, rdf64((c->r[4] + 0x4u)));  /* 00964bb8 FLD double ptr [ESP + 0x4] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964bbc RET */
}
__attribute__((noinline)) void fn_00964bbd(X86 *RECOMP_CTX c) {
    {   /* 00964bbd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964bbe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00964bbf MOV ESI,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00964bc3 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[1] = c->r[0];  /* 00964bc6 MOV ECX,EAX */
    {   /* 00964bc8 AND CL,0x3 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x3u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964bcb XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964bcd CMP CL,0x2 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x964bd0u; recomp_jump(c, 0x964c0cu); return; }  /* 00964bd0 JNE 0x964c0c */
    c->eip = 0x964bd0u; recomp_jump(c, 0x964bd2u); return;
}
__attribute__((noinline)) void fn_00964bd2(X86 *RECOMP_CTX c) {
    {   /* 00964bd2 TEST AX,0x108 */
        uint32_t r_ = ((uint16_t)c->r[0] & 0x108u) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x964bd6u; recomp_jump(c, 0x964c0cu); return; }  /* 00964bd6 JE 0x964c0c */
    c->eip = 0x964bd6u; recomp_jump(c, 0x964bd8u); return;
}
__attribute__((noinline)) void fn_00964bd8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00964bd8 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00964bdb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[6]);  /* 00964bdc MOV EDI,dword ptr [ESI] */
    {   /* 00964bde SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 00964be0 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x964be2u; recomp_jump(c, 0x964c0bu); return; }  /* 00964be2 JLE 0x964c0b */
    c->eip = 0x964be2u; recomp_jump(c, 0x964be4u); return;
}
__attribute__((noinline)) void fn_00964be4(X86 *RECOMP_CTX c) {
    {   /* 00964be4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964be5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964be6 PUSH dword ptr [ESI + 0x10] */
        uint32_t v_ = rd32((c->r[6] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964be9 CALL 0x96f42c */
        c->r[4] -= 4; wr32(c->r[4], 0x964beeu);
        recomp_call(c, 0x96f42cu);
    }
    c->eip = 0x964be9u; recomp_jump(c, 0x964beeu); return;
}
__attribute__((noinline)) void fn_00964bee(X86 *RECOMP_CTX c) {
    {   /* 00964bee ADD ESP,0xc */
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
    {   /* 00964bf1 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x964bf3u; recomp_jump(c, 0x964c04u); return; }  /* 00964bf3 JNE 0x964c04 */
    c->eip = 0x964bf3u; recomp_jump(c, 0x964bf5u); return;
}
__attribute__((noinline)) void fn_00964bf5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00964bf5 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00964bf8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x964bfau; recomp_jump(c, 0x964c0bu); return; }  /* 00964bfa JNS 0x964c0b */
    c->eip = 0x964bfau; recomp_jump(c, 0x964bfcu); return;
}
__attribute__((noinline)) void fn_00964bfc(X86 *RECOMP_CTX c) {
    {   /* 00964bfc AND EAX,0xfffffffd */
        uint32_t r_ = (c->r[0] & 0xfffffffdu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00964bff MOV dword ptr [ESI + 0xc],EAX */
    c->eip = 0x964c02u; recomp_jump(c, 0x964c0bu); return;  /* 00964c02 JMP 0x964c0b */
}
__attribute__((noinline)) void fn_00964c04(X86 *RECOMP_CTX c) {
    {   /* 00964c04 OR dword ptr [ESI + 0xc],0x20 */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t r_ = (rd32(ad_) | 0x20u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964c08 OR EBX,0xffffffff */
        uint32_t r_ = (c->r[3] | 0xffffffffu) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x964c08u; recomp_jump(c, 0x964c0bu); return;
}
__attribute__((noinline)) void fn_00964c0b(X86 *RECOMP_CTX c) {
    {   /* 00964c0b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x964c0bu; recomp_jump(c, 0x964c0cu); return;
}
__attribute__((noinline)) void fn_00964c0c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00964c0c MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00964c0f AND dword ptr [ESI + 0x4],0x0 */
        uint32_t ad_ = (c->r[6] + 0x4u);
        uint32_t r_ = (rd32(ad_) & 0x0u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 00964c13 MOV dword ptr [ESI],EAX */
    {   /* 00964c15 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 00964c16 MOV EAX,EBX */
    {   /* 00964c18 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964c19 RET */
}
__attribute__((noinline)) void fn_00964c1a(X86 *RECOMP_CTX c) {
    {   /* 00964c1a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 00964c1b MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 00964c1f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964c20 CALL 0x964bbd */
        c->r[4] -= 4; wr32(c->r[4], 0x964c25u);
        recomp_call(c, 0x964bbdu);
    }
    c->eip = 0x964c20u; recomp_jump(c, 0x964c25u); return;
}
__attribute__((noinline)) void fn_00964c25(X86 *RECOMP_CTX c) {
    {   /* 00964c25 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964c27 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x964c28u; recomp_jump(c, 0x964c2fu); return; }  /* 00964c28 JE 0x964c2f */
    c->eip = 0x964c28u; recomp_jump(c, 0x964c2au); return;
}
__attribute__((noinline)) void fn_00964c2a(X86 *RECOMP_CTX c) {
    {   /* 00964c2a OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964c2d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964c2e RET */
}
__attribute__((noinline)) void fn_00964c2f(X86 *RECOMP_CTX c) {
    {   /* 00964c2f TEST byte ptr [ESI + 0xd],0x40 */
        uint32_t r_ = (rd8((c->r[6] + 0xdu)) & 0x40u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x964c33u; recomp_jump(c, 0x964c44u); return; }  /* 00964c33 JE 0x964c44 */
    c->eip = 0x964c33u; recomp_jump(c, 0x964c35u); return;
}
__attribute__((noinline)) void fn_00964c35(X86 *RECOMP_CTX c) {
    {   /* 00964c35 PUSH dword ptr [ESI + 0x10] */
        uint32_t v_ = rd32((c->r[6] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964c38 CALL 0x96f830 */
        c->r[4] -= 4; wr32(c->r[4], 0x964c3du);
        recomp_call(c, 0x96f830u);
    }
    c->eip = 0x964c38u; recomp_jump(c, 0x964c3du); return;
}
__attribute__((noinline)) void fn_00964c3d(X86 *RECOMP_CTX c) {
    {   /* 00964c3d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00964c3e NEG EAX */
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
    {   /* 00964c40 SBB EAX,EAX */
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
    {   /* 00964c42 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964c43 RET */
}
__attribute__((noinline)) void fn_00964c44(X86 *RECOMP_CTX c) {
    {   /* 00964c44 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964c46 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964c47 RET */
}
__attribute__((noinline)) void fn_00964c48(X86 *RECOMP_CTX c) {
    {   /* 00964c48 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964c4a PUSH 0xa60ce8 */
        uint32_t v_ = 0xa60ce8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964c4f CALL 0x966478 */
        c->r[4] -= 4; wr32(c->r[4], 0x964c54u);
        recomp_call(c, 0x966478u);
    }
    c->eip = 0x964c4fu; recomp_jump(c, 0x964c54u); return;
}
__attribute__((noinline)) void fn_00964c54(X86 *RECOMP_CTX c) {
    {   /* 00964c54 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[7]));  /* 00964c56 MOV dword ptr [EBP + -0x1c],EDI */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[7]));  /* 00964c59 MOV dword ptr [EBP + -0x24],EDI */
    {   /* 00964c5c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964c5e CALL 0x96593e */
        c->r[4] -= 4; wr32(c->r[4], 0x964c63u);
        recomp_call(c, 0x96593eu);
    }
    c->eip = 0x964c5eu; recomp_jump(c, 0x964c63u); return;
}
__attribute__((noinline)) void fn_00964c63(X86 *RECOMP_CTX c) {
    {   /* 00964c63 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[7]));  /* 00964c64 MOV dword ptr [EBP + -0x4],EDI */
    {   /* 00964c67 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x964c67u; recomp_jump(c, 0x964c69u); return;
}
__attribute__((noinline)) void fn_00964c69(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[6]));  /* 00964c69 MOV dword ptr [EBP + -0x20],ESI */
    {   /* 00964c6c CMP ESI,dword ptr [0xb55d00] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb55d00u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x964c72u; recomp_jump(c, 0x964cf9u); return; }  /* 00964c72 JGE 0x964cf9 */
    c->eip = 0x964c72u; recomp_jump(c, 0x964c78u); return;
}
__attribute__((noinline)) void fn_00964c78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb54ce4u);  /* 00964c78 MOV EAX,dword ptr [0xb54ce4] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 00964c7d MOV EAX,dword ptr [EAX + ESI*0x4] */
    {   /* 00964c80 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x964c82u; recomp_jump(c, 0x964ce0u); return; }  /* 00964c82 JE 0x964ce0 */
    c->eip = 0x964c82u; recomp_jump(c, 0x964c84u); return;
}
__attribute__((noinline)) void fn_00964c84(X86 *RECOMP_CTX c) {
    {   /* 00964c84 TEST byte ptr [EAX + 0xc],0x83 */
        uint32_t r_ = (rd8((c->r[0] + 0xcu)) & 0x83u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x964c88u; recomp_jump(c, 0x964ce0u); return; }  /* 00964c88 JE 0x964ce0 */
    c->eip = 0x964c88u; recomp_jump(c, 0x964c8au); return;
}
__attribute__((noinline)) void fn_00964c8a(X86 *RECOMP_CTX c) {
    {   /* 00964c8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964c8b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964c8c CALL 0x966f92 */
        c->r[4] -= 4; wr32(c->r[4], 0x964c91u);
        recomp_call(c, 0x966f92u);
    }
    c->eip = 0x964c8cu; recomp_jump(c, 0x964c91u); return;
}
__attribute__((noinline)) void fn_00964c91(X86 *RECOMP_CTX c) {
    {   /* 00964c91 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00964c92 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00964c93 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964c95 INC EDX */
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
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[2]));  /* 00964c96 MOV dword ptr [EBP + -0x4],EDX */
    c->r[0] = rd32(0xb54ce4u);  /* 00964c99 MOV EAX,dword ptr [0xb54ce4] */
    c->r[0] = rd32((c->r[0] + c->r[6] * 4u));  /* 00964c9e MOV EAX,dword ptr [EAX + ESI*0x4] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 00964ca1 MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 00964ca4 TEST CL,0x83 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x83u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x964ca7u; recomp_jump(c, 0x964cd8u); return; }  /* 00964ca7 JE 0x964cd8 */
    c->eip = 0x964ca7u; recomp_jump(c, 0x964ca9u); return;
}
__attribute__((noinline)) void fn_00964ca9(X86 *RECOMP_CTX c) {
    {   /* 00964ca9 CMP dword ptr [EBP + 0x8],EDX */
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
    if (!c->eflags_zf) { c->eip = 0x964cacu; recomp_jump(c, 0x964cbfu); return; }  /* 00964cac JNE 0x964cbf */
    c->eip = 0x964cacu; recomp_jump(c, 0x964caeu); return;
}
__attribute__((noinline)) void fn_00964cae(X86 *RECOMP_CTX c) {
    {   /* 00964cae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964caf CALL 0x964c1a */
        c->r[4] -= 4; wr32(c->r[4], 0x964cb4u);
        recomp_call(c, 0x964c1au);
    }
    c->eip = 0x964cafu; recomp_jump(c, 0x964cb4u); return;
}
__attribute__((noinline)) void fn_00964cb4(X86 *RECOMP_CTX c) {
    {   /* 00964cb4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00964cb5 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x964cb8u; recomp_jump(c, 0x964cd8u); return; }  /* 00964cb8 JE 0x964cd8 */
    c->eip = 0x964cb8u; recomp_jump(c, 0x964cbau); return;
}
__attribute__((noinline)) void fn_00964cba(X86 *RECOMP_CTX c) {
    {   /* 00964cba INC dword ptr [EBP + -0x1c] */
        uint32_t ad_ = (c->r[5] + 0xffffffe4u);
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
    c->eip = 0x964cbdu; recomp_jump(c, 0x964cd8u); return;  /* 00964cbd JMP 0x964cd8 */
}
__attribute__((noinline)) void fn_00964cbf(X86 *RECOMP_CTX c) {
    {   /* 00964cbf CMP dword ptr [EBP + 0x8],EDI */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x964cc2u; recomp_jump(c, 0x964cd8u); return; }  /* 00964cc2 JNE 0x964cd8 */
    c->eip = 0x964cc2u; recomp_jump(c, 0x964cc4u); return;
}
__attribute__((noinline)) void fn_00964cc4(X86 *RECOMP_CTX c) {
    {   /* 00964cc4 TEST CL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x964cc7u; recomp_jump(c, 0x964cd8u); return; }  /* 00964cc7 JE 0x964cd8 */
    c->eip = 0x964cc7u; recomp_jump(c, 0x964cc9u); return;
}
__attribute__((noinline)) void fn_00964cc9(X86 *RECOMP_CTX c) {
    {   /* 00964cc9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964cca CALL 0x964c1a */
        c->r[4] -= 4; wr32(c->r[4], 0x964ccfu);
        recomp_call(c, 0x964c1au);
    }
    c->eip = 0x964ccau; recomp_jump(c, 0x964ccfu); return;
}
__attribute__((noinline)) void fn_00964ccf(X86 *RECOMP_CTX c) {
    {   /* 00964ccf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00964cd0 CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x964cd3u; recomp_jump(c, 0x964cd8u); return; }  /* 00964cd3 JNE 0x964cd8 */
    c->eip = 0x964cd3u; recomp_jump(c, 0x964cd5u); return;
}
__attribute__((noinline)) void fn_00964cd5(X86 *RECOMP_CTX c) {
    {   /* 00964cd5 OR dword ptr [EBP + -0x24],EAX */
        uint32_t ad_ = (c->r[5] + 0xffffffdcu);
        uint32_t r_ = (rd32(ad_) | c->r[0]) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x964cd5u; recomp_jump(c, 0x964cd8u); return;
}
__attribute__((noinline)) void fn_00964cd8(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[7]));  /* 00964cd8 MOV dword ptr [EBP + -0x4],EDI */
    {   /* 00964cdb CALL 0x964ce8 */
        c->r[4] -= 4; wr32(c->r[4], 0x964ce0u);
        recomp_call(c, 0x964ce8u);
    }
    c->eip = 0x964cdbu; recomp_jump(c, 0x964ce0u); return;
}
__attribute__((noinline)) void fn_00964ce0(X86 *RECOMP_CTX c) {
    {   /* 00964ce0 INC ESI */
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
    c->eip = 0x964ce1u; recomp_jump(c, 0x964c69u); return;  /* 00964ce1 JMP 0x964c69 */
}
__attribute__((noinline)) void fn_00964ce8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb54ce4u);  /* 00964ce8 MOV EAX,dword ptr [0xb54ce4] */
    {   /* 00964ced PUSH dword ptr [EAX + ESI*0x4] */
        uint32_t v_ = rd32((c->r[0] + c->r[6] * 4u));
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964cf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00964cf1 CALL 0x966fe4 */
        c->r[4] -= 4; wr32(c->r[4], 0x964cf6u);
        recomp_call(c, 0x966fe4u);
    }
    c->eip = 0x964cf1u; recomp_jump(c, 0x964cf6u); return;
}
__attribute__((noinline)) void fn_00964cf6(X86 *RECOMP_CTX c) {
    {   /* 00964cf6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    {   /* 00964cf7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00964cf8 RET */
}
__attribute__((noinline)) void fn_00964cf9(X86 *RECOMP_CTX c) {
    {   /* 00964cf9 OR dword ptr [EBP + -0x4],0xffffffff */
        uint32_t ad_ = (c->r[5] + 0xfffffffcu);
        uint32_t r_ = (rd32(ad_) | 0xffffffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00964cfd CALL 0x964d14 */
        c->r[4] -= 4; wr32(c->r[4], 0x964d02u);
        recomp_call(c, 0x964d14u);
    }
    c->eip = 0x964cfdu; recomp_jump(c, 0x964d02u); return;
}
__attribute__((noinline)) void fn_00964d02(X86 *RECOMP_CTX c) {
    {   /* 00964d02 CMP dword ptr [EBP + 0x8],0x1 */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    c->r[0] = rd32((c->r[5] + 0xffffffe4u));  /* 00964d06 MOV EAX,dword ptr [EBP + -0x1c] */
    if (c->eflags_zf) { c->eip = 0x964d09u; recomp_jump(c, 0x964d0eu); return; }  /* 00964d09 JE 0x964d0e */
    c->eip = 0x964d09u; recomp_jump(c, 0x964d0bu); return;
}
__attribute__((noinline)) void fn_00964d0b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 00964d0b MOV EAX,dword ptr [EBP + -0x24] */
    c->eip = 0x964d0bu; recomp_jump(c, 0x964d0eu); return;
}
__attribute__((noinline)) void fn_00964d0e(X86 *RECOMP_CTX c) {
    {   /* 00964d0e CALL 0x9664b3 */
        c->r[4] -= 4; wr32(c->r[4], 0x964d13u);
        recomp_call(c, 0x9664b3u);
    }
    c->eip = 0x964d0eu; recomp_jump(c, 0x964d13u); return;
}
bool unit_00964910(X86* c, uint32_t va) {
    switch (va) {
    case 0x964910: fn_00964910(c); return true;
    case 0x964911: fn_00964911(c); return true;
    case 0x96492a: fn_0096492a(c); return true;
    case 0x96492e: fn_0096492e(c); return true;
    case 0x964945: fn_00964945(c); return true;
    case 0x964946: fn_00964946(c); return true;
    case 0x96494b: fn_0096494b(c); return true;
    case 0x96494d: fn_0096494d(c); return true;
    case 0x964951: fn_00964951(c); return true;
    case 0x96496c: fn_0096496c(c); return true;
    case 0x964a11: fn_00964a11(c); return true;
    case 0x964a2d: fn_00964a2d(c); return true;
    case 0x964a33: fn_00964a33(c); return true;
    case 0x964a3e: fn_00964a3e(c); return true;
    case 0x964a41: fn_00964a41(c); return true;
    case 0x964a51: fn_00964a51(c); return true;
    case 0x964a57: fn_00964a57(c); return true;
    case 0x964a59: fn_00964a59(c); return true;
    case 0x964a64: fn_00964a64(c); return true;
    case 0x964a69: fn_00964a69(c); return true;
    case 0x964a71: fn_00964a71(c); return true;
    case 0x964a73: fn_00964a73(c); return true;
    case 0x964a78: fn_00964a78(c); return true;
    case 0x964a7a: fn_00964a7a(c); return true;
    case 0x964a7f: fn_00964a7f(c); return true;
    case 0x964a83: fn_00964a83(c); return true;
    case 0x964a87: fn_00964a87(c); return true;
    case 0x964a90: fn_00964a90(c); return true;
    case 0x964aa0: fn_00964aa0(c); return true;
    case 0x964aad: fn_00964aad(c); return true;
    case 0x964ac5: fn_00964ac5(c); return true;
    case 0x964ad4: fn_00964ad4(c); return true;
    case 0x964ade: fn_00964ade(c); return true;
    case 0x964ae0: fn_00964ae0(c); return true;
    case 0x964b16: fn_00964b16(c); return true;
    case 0x964b1d: fn_00964b1d(c); return true;
    case 0x964b28: fn_00964b28(c); return true;
    case 0x964b33: fn_00964b33(c); return true;
    case 0x964b39: fn_00964b39(c); return true;
    case 0x964b5a: fn_00964b5a(c); return true;
    case 0x964b5d: fn_00964b5d(c); return true;
    case 0x964b62: fn_00964b62(c); return true;
    case 0x964b7c: fn_00964b7c(c); return true;
    case 0x964b83: fn_00964b83(c); return true;
    case 0x964b9a: fn_00964b9a(c); return true;
    case 0x964ba1: fn_00964ba1(c); return true;
    case 0x964bbd: fn_00964bbd(c); return true;
    case 0x964bd2: fn_00964bd2(c); return true;
    case 0x964bd8: fn_00964bd8(c); return true;
    case 0x964be4: fn_00964be4(c); return true;
    case 0x964bee: fn_00964bee(c); return true;
    case 0x964bf5: fn_00964bf5(c); return true;
    case 0x964bfc: fn_00964bfc(c); return true;
    case 0x964c04: fn_00964c04(c); return true;
    case 0x964c0b: fn_00964c0b(c); return true;
    case 0x964c0c: fn_00964c0c(c); return true;
    case 0x964c1a: fn_00964c1a(c); return true;
    case 0x964c25: fn_00964c25(c); return true;
    case 0x964c2a: fn_00964c2a(c); return true;
    case 0x964c2f: fn_00964c2f(c); return true;
    case 0x964c35: fn_00964c35(c); return true;
    case 0x964c3d: fn_00964c3d(c); return true;
    case 0x964c44: fn_00964c44(c); return true;
    case 0x964c48: fn_00964c48(c); return true;
    case 0x964c54: fn_00964c54(c); return true;
    case 0x964c63: fn_00964c63(c); return true;
    case 0x964c69: fn_00964c69(c); return true;
    case 0x964c78: fn_00964c78(c); return true;
    case 0x964c84: fn_00964c84(c); return true;
    case 0x964c8a: fn_00964c8a(c); return true;
    case 0x964c91: fn_00964c91(c); return true;
    case 0x964ca9: fn_00964ca9(c); return true;
    case 0x964cae: fn_00964cae(c); return true;
    case 0x964cb4: fn_00964cb4(c); return true;
    case 0x964cba: fn_00964cba(c); return true;
    case 0x964cbf: fn_00964cbf(c); return true;
    case 0x964cc4: fn_00964cc4(c); return true;
    case 0x964cc9: fn_00964cc9(c); return true;
    case 0x964ccf: fn_00964ccf(c); return true;
    case 0x964cd5: fn_00964cd5(c); return true;
    case 0x964cd8: fn_00964cd8(c); return true;
    case 0x964ce0: fn_00964ce0(c); return true;
    case 0x964ce8: fn_00964ce8(c); return true;
    case 0x964cf6: fn_00964cf6(c); return true;
    case 0x964cf9: fn_00964cf9(c); return true;
    case 0x964d02: fn_00964d02(c); return true;
    case 0x964d0b: fn_00964d0b(c); return true;
    case 0x964d0e: fn_00964d0e(c); return true;
    default: return false;
    }
}
