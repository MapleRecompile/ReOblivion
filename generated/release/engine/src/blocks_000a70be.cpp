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
__attribute__((noinline)) void fn_004a70be(X86 *RECOMP_CTX c) {
    {   /* 004a70be XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a70c0 RET 0x4 */
}
__attribute__((noinline)) void fn_004a70d0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 004a70d0 FLD float ptr [ESP + 0x4] */
    {   /* 004a70d4 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004a70da FNSTSW AX */
    {   /* 004a70dc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a70dfu; recomp_jump(c, 0x4a70feu); return; }  /* 004a70df JNE 0x4a70fe */
    c->eip = 0x4a70dfu; recomp_jump(c, 0x4a70e1u); return;
}
__attribute__((noinline)) void fn_004a70e1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 004a70e1 FLD float ptr [ESP + 0x4] */
    {   /* 004a70e5 FCOMP float ptr [0x9ec940] */
        fcom(c, ST(c, 0), (double)rdf32(0x9ec940u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004a70eb FNSTSW AX */
    {   /* 004a70ed TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4a70f0u; recomp_jump(c, 0x4a70feu); return; }  /* 004a70f0 JP 0x4a70fe */
    c->eip = 0x4a70f0u; recomp_jump(c, 0x4a70f2u); return;
}
__attribute__((noinline)) void fn_004a70f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004a70f2 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x54u), (uint32_t)(c->r[0]));  /* 004a70f6 MOV dword ptr [ECX + 0x54],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004a70f9 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a70fb RET 0x4 */
}
__attribute__((noinline)) void fn_004a70fe(X86 *RECOMP_CTX c) {
    {   /* 004a70fe XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7100 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7110(X86 *RECOMP_CTX c) {
    {   /* 004a7110 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[1] + 0x3cu), (uint8_t)(0x1eu));  /* 004a7112 MOV byte ptr [ECX + 0x3c],0x1e */
    wr8((c->r[1] + 0x3du), (uint8_t)((uint8_t)c->r[0]));  /* 004a7116 MOV byte ptr [ECX + 0x3d],AL */
    wr8((c->r[1] + 0x3eu), (uint8_t)(0x5au));  /* 004a7119 MOV byte ptr [ECX + 0x3e],0x5a */
    wr16((c->r[1] + 0x40u), (uint16_t)((uint16_t)c->r[0]));  /* 004a711d MOV word ptr [ECX + 0x40],AX */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[0]));  /* 004a7121 MOV dword ptr [ECX + 0x44],EAX */
    wr32((c->r[1] + 0x48u), (uint32_t)(0x42000000u));  /* 004a7124 MOV dword ptr [ECX + 0x48],0x42000000 */
    wr32((c->r[1] + 0x4cu), (uint32_t)(0x3e4ccccdu));  /* 004a712b MOV dword ptr [ECX + 0x4c],0x3e4ccccd */
    wr32((c->r[1] + 0x50u), (uint32_t)(0x3f000000u));  /* 004a7132 MOV dword ptr [ECX + 0x50],0x3f000000 */
    wr32((c->r[1] + 0x54u), (uint32_t)(0x41200000u));  /* 004a7139 MOV dword ptr [ECX + 0x54],0x41200000 */
    wr8((c->r[1] + 0x58u), (uint8_t)((uint8_t)c->r[0]));  /* 004a7140 MOV byte ptr [ECX + 0x58],AL */
    c->eip = 0x4a7143u; recomp_jump(c, 0x465810u); return;  /* 004a7143 JMP 0x465810 */
}
__attribute__((noinline)) void fn_004a7150(X86 *RECOMP_CTX c) {
    c->eip = 0x4a7150u; recomp_jump(c, 0x465820u); return;  /* 004a7150 JMP 0x465820 */
}
__attribute__((noinline)) void fn_004a7160(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 004a7160 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 004a7163 SHR EAX,0x3 */
    {   /* 004a7166 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7168u; recomp_jump(c, 0x4a7171u); return; }  /* 004a7168 JNE 0x4a7171 */
    c->eip = 0x4a7168u; recomp_jump(c, 0x4a716au); return;
}
__attribute__((noinline)) void fn_004a716a(X86 *RECOMP_CTX c) {
    {   /* 004a716a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a716c CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7171u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4a716cu; recomp_jump(c, 0x4a7171u); return;
}
__attribute__((noinline)) void fn_004a7171(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7171 RET */
}
__attribute__((noinline)) void fn_004a7180(X86 *RECOMP_CTX c) {
    {   /* 004a7180 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004a7181 MOV EBP,ESP */
    {   /* 004a7183 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7184 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7185 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 004a7186 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[3] = c->r[1];  /* 004a7189 MOV EBX,ECX */
    c->r[1] = c->r[7];  /* 004a718b MOV ECX,EDI */
    {   /* 004a718d CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7192u);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x4a718du; recomp_jump(c, 0x4a7192u); return;
}
__attribute__((noinline)) void fn_004a7192(X86 *RECOMP_CTX c) {
    {   /* 004a7192 CMP AL,0x1d */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7194u; recomp_jump(c, 0x4a71a2u); return; }  /* 004a7194 JE 0x4a71a2 */
    c->eip = 0x4a7194u; recomp_jump(c, 0x4a7196u); return;
}
__attribute__((noinline)) void fn_004a7196(X86 *RECOMP_CTX c) {
    {   /* 004a7196 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 004a7198 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 004a719b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a719c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a719d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004a719e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a719f RET 0x4 */
}
__attribute__((noinline)) void fn_004a71a2(X86 *RECOMP_CTX c) {
    {   /* 004a71a2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[3] + 0x3cu);  /* 004a71a4 LEA EAX,dword ptr [EBX + 0x3c] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 004a71a7 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 004a71a9 MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 004a71ac MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 004a71af MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 004a71b2 MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 004a71b5 MOV dword ptr [EAX + 0x14],ECX */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[1]));  /* 004a71b8 MOV dword ptr [EAX + 0x18],ECX */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[1]));  /* 004a71bb MOV dword ptr [EAX + 0x1c],ECX */
    {   /* 004a71be PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a71bf MOV ECX,EDI */
    {   /* 004a71c1 CALL 0x44be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a71c6u);
        recomp_call(c, 0x44be60u);
    }
    c->eip = 0x4a71c1u; recomp_jump(c, 0x4a71c6u); return;
}
__attribute__((noinline)) void fn_004a71c6(X86 *RECOMP_CTX c) {
    {   /* 004a71c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004a71c8 MOV ECX,EBX */
    {   /* 004a71ca CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a71cfu);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4a71cau; recomp_jump(c, 0x4a71cfu); return;
}
__attribute__((noinline)) void fn_004a71cf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004a71cf MOV ECX,EDI */
    {   /* 004a71d1 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a71d6u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4a71d1u; recomp_jump(c, 0x4a71d6u); return;
}
__attribute__((noinline)) void fn_004a71d6(X86 *RECOMP_CTX c) {
    {   /* 004a71d6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a71d8u; recomp_jump(c, 0x4a7273u); return; }  /* 004a71d8 JE 0x4a7273 */
    c->eip = 0x4a71d8u; recomp_jump(c, 0x4a71deu); return;
}
__attribute__((noinline)) void fn_004a71de(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 004a71de MOV EDI,EDI */
    c->eip = 0x4a71deu; recomp_jump(c, 0x4a71e0u); return;
}
__attribute__((noinline)) void fn_004a71e0(X86 *RECOMP_CTX c) {
    {   /* 004a71e0 CMP EAX,0x44494445 */
        uint32_t a_ = c->r[0], b_ = 0x44494445u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4a71e5u; recomp_jump(c, 0x4a7236u); return; }  /* 004a71e5 JG 0x4a7236 */
    c->eip = 0x4a71e5u; recomp_jump(c, 0x4a71e7u); return;
}
__attribute__((noinline)) void fn_004a71e7(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4a71e7u; recomp_jump(c, 0x4a7209u); return; }  /* 004a71e7 JE 0x4a7209 */
    c->eip = 0x4a71e7u; recomp_jump(c, 0x4a71e9u); return;
}
__attribute__((noinline)) void fn_004a71e9(X86 *RECOMP_CTX c) {
    {   /* 004a71e9 CMP EAX,0x41544144 */
        uint32_t a_ = c->r[0], b_ = 0x41544144u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a71eeu; recomp_jump(c, 0x4a71f9u); return; }  /* 004a71ee JE 0x4a71f9 */
    c->eip = 0x4a71eeu; recomp_jump(c, 0x4a71f0u); return;
}
__attribute__((noinline)) void fn_004a71f0(X86 *RECOMP_CTX c) {
    {   /* 004a71f0 CMP EAX,0x42444f4d */
        uint32_t a_ = c->r[0], b_ = 0x42444f4du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a71f5u; recomp_jump(c, 0x4a7244u); return; }  /* 004a71f5 JE 0x4a7244 */
    c->eip = 0x4a71f5u; recomp_jump(c, 0x4a71f7u); return;
}
__attribute__((noinline)) void fn_004a71f7(X86 *RECOMP_CTX c) {
    c->eip = 0x4a71f7u; recomp_jump(c, 0x4a7259u); return;  /* 004a71f7 JMP 0x4a7259 */
}
__attribute__((noinline)) void fn_004a71f9(X86 *RECOMP_CTX c) {
    {   /* 004a71f9 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[3] + 0x3cu);  /* 004a71fb LEA EAX,dword ptr [EBX + 0x3c] */
    {   /* 004a71fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a71ff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004a7200 MOV ECX,EBX */
    {   /* 004a7202 CALL 0x4654c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7207u);
        recomp_call(c, 0x4654c0u);
    }
    c->eip = 0x4a7202u; recomp_jump(c, 0x4a7207u); return;
}
__attribute__((noinline)) void fn_004a7207(X86 *RECOMP_CTX c) {
    c->eip = 0x4a7207u; recomp_jump(c, 0x4a7259u); return;  /* 004a7207 JMP 0x4a7259 */
}
__attribute__((noinline)) void fn_004a7209(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x254u));  /* 004a7209 MOV EAX,dword ptr [EDI + 0x254] */
    {   /* 004a720f ADD EAX,0x3 */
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
    {   /* 004a7212 AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004a7215 CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a721au);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4a7215u; recomp_jump(c, 0x4a721au); return;
}
__attribute__((noinline)) void fn_004a721a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[4];  /* 004a721a MOV ESI,ESP */
    {   /* 004a721c PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7221 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a7222 MOV ECX,EDI */
    {   /* 004a7224 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7229u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4a7224u; recomp_jump(c, 0x4a7229u); return;
}
__attribute__((noinline)) void fn_004a7229(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 004a7229 MOV EDX,dword ptr [EBX] */
    {   /* 004a722b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004a722c MOV ECX,EBX */
    {   /* 004a722e CALL dword ptr [EDX + 0xd8] */
        uint32_t t_ = rd32((c->r[2] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7234u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a722eu; recomp_jump(c, 0x4a7234u); return;
}
__attribute__((noinline)) void fn_004a7234(X86 *RECOMP_CTX c) {
    c->eip = 0x4a7234u; recomp_jump(c, 0x4a7259u); return;  /* 004a7234 JMP 0x4a7259 */
}
__attribute__((noinline)) void fn_004a7236(X86 *RECOMP_CTX c) {
    {   /* 004a7236 CMP EAX,0x4c444f4d */
        uint32_t a_ = c->r[0], b_ = 0x4c444f4du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a723bu; recomp_jump(c, 0x4a7244u); return; }  /* 004a723b JE 0x4a7244 */
    c->eip = 0x4a723bu; recomp_jump(c, 0x4a723du); return;
}
__attribute__((noinline)) void fn_004a723d(X86 *RECOMP_CTX c) {
    {   /* 004a723d CMP EAX,0x54444f4d */
        uint32_t a_ = c->r[0], b_ = 0x54444f4du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7242u; recomp_jump(c, 0x4a7259u); return; }  /* 004a7242 JNE 0x4a7259 */
    c->eip = 0x4a7242u; recomp_jump(c, 0x4a7244u); return;
}
__attribute__((noinline)) void fn_004a7244(X86 *RECOMP_CTX c) {
    {   /* 004a7244 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7246u; recomp_jump(c, 0x4a724du); return; }  /* 004a7246 JE 0x4a724d */
    c->eip = 0x4a7246u; recomp_jump(c, 0x4a7248u); return;
}
__attribute__((noinline)) void fn_004a7248(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x24u);  /* 004a7248 LEA EAX,dword ptr [EBX + 0x24] */
    c->eip = 0x4a724bu; recomp_jump(c, 0x4a724fu); return;  /* 004a724b JMP 0x4a724f */
}
__attribute__((noinline)) void fn_004a724d(X86 *RECOMP_CTX c) {
    {   /* 004a724d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4a724du; recomp_jump(c, 0x4a724fu); return;
}
__attribute__((noinline)) void fn_004a724f(X86 *RECOMP_CTX c) {
    {   /* 004a724f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7250 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7251 CALL 0x4671f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7256u);
        recomp_call(c, 0x4671f0u);
    }
    c->eip = 0x4a7251u; recomp_jump(c, 0x4a7256u); return;
}
__attribute__((noinline)) void fn_004a7256(X86 *RECOMP_CTX c) {
    {   /* 004a7256 ADD ESP,0x8 */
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
    c->eip = 0x4a7256u; recomp_jump(c, 0x4a7259u); return;
}
__attribute__((noinline)) void fn_004a7259(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004a7259 MOV ECX,EDI */
    {   /* 004a725b CALL 0x44abf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7260u);
        recomp_call(c, 0x44abf0u);
    }
    c->eip = 0x4a725bu; recomp_jump(c, 0x4a7260u); return;
}
__attribute__((noinline)) void fn_004a7260(X86 *RECOMP_CTX c) {
    {   /* 004a7260 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7262u; recomp_jump(c, 0x4a7273u); return; }  /* 004a7262 JE 0x4a7273 */
    c->eip = 0x4a7262u; recomp_jump(c, 0x4a7264u); return;
}
__attribute__((noinline)) void fn_004a7264(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004a7264 MOV ECX,EDI */
    {   /* 004a7266 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a726bu);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4a7266u; recomp_jump(c, 0x4a726bu); return;
}
__attribute__((noinline)) void fn_004a726b(X86 *RECOMP_CTX c) {
    {   /* 004a726b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a726du; recomp_jump(c, 0x4a71e0u); return; }  /* 004a726d JNE 0x4a71e0 */
    c->eip = 0x4a726du; recomp_jump(c, 0x4a7273u); return;
}
__attribute__((noinline)) void fn_004a7273(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004a7273 MOV AL,0x1 */
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 004a7275 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 004a7278 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a7279 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a727a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004a727b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a727c RET 0x4 */
}
__attribute__((noinline)) void fn_004a7280(X86 *RECOMP_CTX c) {
    {   /* 004a7280 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a7281 MOV ESI,ECX */
    {   /* 004a7283 CALL 0x465060 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7288u);
        recomp_call(c, 0x465060u);
    }
    c->eip = 0x4a7283u; recomp_jump(c, 0x4a7288u); return;
}
__attribute__((noinline)) void fn_004a7288(X86 *RECOMP_CTX c) {
    {   /* 004a7288 PUSH 0x54444f4d */
        uint32_t v_ = 0x54444f4du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a728d PUSH 0x42444f4d */
        uint32_t v_ = 0x42444f4du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7292 PUSH 0x4c444f4d */
        uint32_t v_ = 0x4c444f4du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 004a7297 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 004a729a CALL 0x467180 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a729fu);
        recomp_call(c, 0x467180u);
    }
    c->eip = 0x4a729au; recomp_jump(c, 0x4a729fu); return;
}
__attribute__((noinline)) void fn_004a729f(X86 *RECOMP_CTX c) {
    {   /* 004a729f PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x3cu);  /* 004a72a1 LEA EAX,dword ptr [ESI + 0x3c] */
    {   /* 004a72a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a72a5 MOV ECX,ESI */
    {   /* 004a72a7 CALL 0x4652c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a72acu);
        recomp_call(c, 0x4652c0u);
    }
    c->eip = 0x4a72a7u; recomp_jump(c, 0x4a72acu); return;
}
__attribute__((noinline)) void fn_004a72ac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a72ac MOV ECX,ESI */
    {   /* 004a72ae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4a72afu; recomp_jump(c, 0x4650c0u); return;  /* 004a72af JMP 0x4650c0 */
}
__attribute__((noinline)) void fn_004a72c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004a72c0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004a72c4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a72c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a72c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a72c8 PUSH 0xab3db4 */
        uint32_t v_ = 0xab3db4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a72cd PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a72d2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a72d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004a72d5 MOV EDI,ECX */
    {   /* 004a72d7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a72dcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a72d7u; recomp_jump(c, 0x4a72dcu); return;
}
__attribute__((noinline)) void fn_004a72dc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004a72dc MOV ESI,EAX */
    {   /* 004a72de ADD ESP,0x14 */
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
    {   /* 004a72e1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a72e3u; recomp_jump(c, 0x4a72fau); return; }  /* 004a72e3 JE 0x4a72fa */
    c->eip = 0x4a72e3u; recomp_jump(c, 0x4a72e5u); return;
}
__attribute__((noinline)) void fn_004a72e5(X86 *RECOMP_CTX c) {
    {   /* 004a72e5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a72e6 MOV ECX,EDI */
    {   /* 004a72e8 CALL 0x464d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a72edu);
        recomp_call(c, 0x464d10u);
    }
    c->eip = 0x4a72e8u; recomp_jump(c, 0x4a72edu); return;
}
__attribute__((noinline)) void fn_004a72ed(X86 *RECOMP_CTX c) {
    {   /* 004a72ed ADD ESI,0x3c */
        uint32_t a_ = c->r[6], b_ = 0x3cu;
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
    {   /* 004a72f0 ADD EDI,0x3c */
        uint32_t a_ = c->r[7], b_ = 0x3cu;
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
    c->r[1] = 0x8u;  /* 004a72f3 MOV ECX,0x8 */
    rep_movsd(c);  /* 004a72f8 MOVSD.REP */
    c->eip = 0x4a72f8u; recomp_jump(c, 0x4a72fau); return;
}
__attribute__((noinline)) void fn_004a72fa(X86 *RECOMP_CTX c) {
    {   /* 004a72fa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a72fb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a72fc RET 0x4 */
}
__attribute__((noinline)) void fn_004a7300(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004a7300 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004a7304 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7305 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7306 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7308 PUSH 0xab3db4 */
        uint32_t v_ = 0xab3db4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a730d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7312 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7314 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004a7315 MOV EDI,ECX */
    {   /* 004a7317 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a731cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a7317u; recomp_jump(c, 0x4a731cu); return;
}
__attribute__((noinline)) void fn_004a731c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004a731c MOV ESI,EAX */
    {   /* 004a731e ADD ESP,0x14 */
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
    {   /* 004a7321 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7323u; recomp_jump(c, 0x4a732cu); return; }  /* 004a7323 JNE 0x4a732c */
    c->eip = 0x4a7323u; recomp_jump(c, 0x4a7325u); return;
}
__attribute__((noinline)) void fn_004a7325(X86 *RECOMP_CTX c) {
    {   /* 004a7325 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004a7326 MOV AL,0x1 */
    {   /* 004a7328 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7329 RET 0x4 */
}
__attribute__((noinline)) void fn_004a732c(X86 *RECOMP_CTX c) {
    {   /* 004a732c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a732d MOV ECX,EDI */
    {   /* 004a732f CALL 0x464dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7334u);
        recomp_call(c, 0x464dc0u);
    }
    c->eip = 0x4a732fu; recomp_jump(c, 0x4a7334u); return;
}
__attribute__((noinline)) void fn_004a7334(X86 *RECOMP_CTX c) {
    {   /* 004a7334 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7336u; recomp_jump(c, 0x4a7325u); return; }  /* 004a7336 JNE 0x4a7325 */
    c->eip = 0x4a7336u; recomp_jump(c, 0x4a7338u); return;
}
__attribute__((noinline)) void fn_004a7338(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004a7338 MOV EDX,dword ptr [ESI] */
    {   /* 004a733a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a733b MOV ECX,ESI */
    {   /* 004a733d CALL dword ptr [EDX + 0x120] */
        uint32_t t_ = rd32((c->r[2] + 0x120u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7343u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a733du; recomp_jump(c, 0x4a7343u); return;
}
__attribute__((noinline)) void fn_004a7343(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004a7343 MOV BL,AL */
    c->r[0] = rd32(c->r[7]);  /* 004a7345 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a7347 MOV ECX,EDI */
    {   /* 004a7349 CALL dword ptr [EAX + 0x120] */
        uint32_t t_ = rd32((c->r[0] + 0x120u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a734fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7349u; recomp_jump(c, 0x4a734fu); return;
}
__attribute__((noinline)) void fn_004a734f(X86 *RECOMP_CTX c) {
    {   /* 004a734f CMP AL,BL */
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
    if (c->eflags_zf) { c->eip = 0x4a7351u; recomp_jump(c, 0x4a735bu); return; }  /* 004a7351 JE 0x4a735b */
    c->eip = 0x4a7351u; recomp_jump(c, 0x4a7353u); return;
}
__attribute__((noinline)) void fn_004a7353(X86 *RECOMP_CTX c) {
    {   /* 004a7353 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004a7354 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004a7355 MOV AL,0x1 */
    {   /* 004a7357 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7358 RET 0x4 */
}
__attribute__((noinline)) void fn_004a735b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004a735b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a735d MOV ECX,ESI */
    {   /* 004a735f CALL dword ptr [EDX + 0x128] */
        uint32_t t_ = rd32((c->r[2] + 0x128u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7365u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a735fu; recomp_jump(c, 0x4a7365u); return;
}
__attribute__((noinline)) void fn_004a7365(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004a7365 MOV BL,AL */
    c->r[0] = rd32(c->r[7]);  /* 004a7367 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a7369 MOV ECX,EDI */
    {   /* 004a736b CALL dword ptr [EAX + 0x128] */
        uint32_t t_ = rd32((c->r[0] + 0x128u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7371u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a736bu; recomp_jump(c, 0x4a7371u); return;
}
__attribute__((noinline)) void fn_004a7371(X86 *RECOMP_CTX c) {
    {   /* 004a7371 CMP AL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x4a7373u; recomp_jump(c, 0x4a7353u); return; }  /* 004a7373 JNE 0x4a7353 */
    c->eip = 0x4a7373u; recomp_jump(c, 0x4a7375u); return;
}
__attribute__((noinline)) void fn_004a7375(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004a7375 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a7377 MOV ECX,ESI */
    {   /* 004a7379 CALL dword ptr [EDX + 0x130] */
        uint32_t t_ = rd32((c->r[2] + 0x130u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a737fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7379u; recomp_jump(c, 0x4a737fu); return;
}
__attribute__((noinline)) void fn_004a737f(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004a737f MOV BL,AL */
    c->r[0] = rd32(c->r[7]);  /* 004a7381 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a7383 MOV ECX,EDI */
    {   /* 004a7385 CALL dword ptr [EAX + 0x130] */
        uint32_t t_ = rd32((c->r[0] + 0x130u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a738bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7385u; recomp_jump(c, 0x4a738bu); return;
}
__attribute__((noinline)) void fn_004a738b(X86 *RECOMP_CTX c) {
    {   /* 004a738b CMP AL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x4a738du; recomp_jump(c, 0x4a7353u); return; }  /* 004a738d JNE 0x4a7353 */
    c->eip = 0x4a738du; recomp_jump(c, 0x4a738fu); return;
}
__attribute__((noinline)) void fn_004a738f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004a738f MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a7391 MOV ECX,ESI */
    {   /* 004a7393 CALL dword ptr [EDX + 0x140] */
        uint32_t t_ = rd32((c->r[2] + 0x140u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7399u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7393u; recomp_jump(c, 0x4a7399u); return;
}
__attribute__((noinline)) void fn_004a7399(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffff0000u) | (((uint16_t)c->r[0]) & 0xffffu);  /* 004a7399 MOV BX,AX */
    c->r[0] = rd32(c->r[7]);  /* 004a739c MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a739e MOV ECX,EDI */
    {   /* 004a73a0 CALL dword ptr [EAX + 0x140] */
        uint32_t t_ = rd32((c->r[0] + 0x140u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a73a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a73a0u; recomp_jump(c, 0x4a73a6u); return;
}
__attribute__((noinline)) void fn_004a73a6(X86 *RECOMP_CTX c) {
    {   /* 004a73a6 CMP AX,BX */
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
    if (!c->eflags_zf) { c->eip = 0x4a73a9u; recomp_jump(c, 0x4a7353u); return; }  /* 004a73a9 JNE 0x4a7353 */
    c->eip = 0x4a73a9u; recomp_jump(c, 0x4a73abu); return;
}
__attribute__((noinline)) void fn_004a73ab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004a73ab MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a73ad MOV ECX,ESI */
    {   /* 004a73af CALL dword ptr [EDX + 0x148] */
        uint32_t t_ = rd32((c->r[2] + 0x148u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a73b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a73afu; recomp_jump(c, 0x4a73b5u); return;
}
__attribute__((noinline)) void fn_004a73b5(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004a73b5 MOV EBX,EAX */
    c->r[0] = rd32(c->r[7]);  /* 004a73b7 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a73b9 MOV ECX,EDI */
    {   /* 004a73bb CALL dword ptr [EAX + 0x148] */
        uint32_t t_ = rd32((c->r[0] + 0x148u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a73c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a73bbu; recomp_jump(c, 0x4a73c1u); return;
}
__attribute__((noinline)) void fn_004a73c1(X86 *RECOMP_CTX c) {
    {   /* 004a73c1 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4a73c3u; recomp_jump(c, 0x4a7353u); return; }  /* 004a73c3 JNE 0x4a7353 */
    c->eip = 0x4a73c3u; recomp_jump(c, 0x4a73c5u); return;
}
__attribute__((noinline)) void fn_004a73c5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004a73c5 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a73c7 MOV ECX,EDI */
    {   /* 004a73c9 CALL dword ptr [EDX + 0x150] */
        uint32_t t_ = rd32((c->r[2] + 0x150u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a73cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a73c9u; recomp_jump(c, 0x4a73cfu); return;
}
__attribute__((noinline)) void fn_004a73cf(X86 *RECOMP_CTX c) {
    {   /* 004a73cf FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 004a73d3 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a73d5 MOV ECX,ESI */
    {   /* 004a73d7 CALL dword ptr [EAX + 0x150] */
        uint32_t t_ = rd32((c->r[0] + 0x150u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a73ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a73d7u; recomp_jump(c, 0x4a73ddu); return;
}
__attribute__((noinline)) void fn_004a73dd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 004a73dd FLD float ptr [ESP + 0x10] */
    {   /* 004a73e1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004a73e3 FNSTSW AX */
    {   /* 004a73e5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4a73e8u; recomp_jump(c, 0x4a7353u); return; }  /* 004a73e8 JP 0x4a7353 */
    c->eip = 0x4a73e8u; recomp_jump(c, 0x4a73eeu); return;
}
__attribute__((noinline)) void fn_004a73ee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004a73ee MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a73f0 MOV ECX,EDI */
    {   /* 004a73f2 CALL dword ptr [EDX + 0x158] */
        uint32_t t_ = rd32((c->r[2] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a73f8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a73f2u; recomp_jump(c, 0x4a73f8u); return;
}
__attribute__((noinline)) void fn_004a73f8(X86 *RECOMP_CTX c) {
    {   /* 004a73f8 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 004a73fc MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a73fe MOV ECX,ESI */
    {   /* 004a7400 CALL dword ptr [EAX + 0x158] */
        uint32_t t_ = rd32((c->r[0] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7406u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7400u; recomp_jump(c, 0x4a7406u); return;
}
__attribute__((noinline)) void fn_004a7406(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 004a7406 FLD float ptr [ESP + 0x10] */
    {   /* 004a740a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004a740c FNSTSW AX */
    {   /* 004a740e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4a7411u; recomp_jump(c, 0x4a7353u); return; }  /* 004a7411 JP 0x4a7353 */
    c->eip = 0x4a7411u; recomp_jump(c, 0x4a7417u); return;
}
__attribute__((noinline)) void fn_004a7417(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004a7417 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a7419 MOV ECX,EDI */
    {   /* 004a741b CALL dword ptr [EDX + 0x160] */
        uint32_t t_ = rd32((c->r[2] + 0x160u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7421u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a741bu; recomp_jump(c, 0x4a7421u); return;
}
__attribute__((noinline)) void fn_004a7421(X86 *RECOMP_CTX c) {
    {   /* 004a7421 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 004a7425 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a7427 MOV ECX,ESI */
    {   /* 004a7429 CALL dword ptr [EAX + 0x160] */
        uint32_t t_ = rd32((c->r[0] + 0x160u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a742fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7429u; recomp_jump(c, 0x4a742fu); return;
}
__attribute__((noinline)) void fn_004a742f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 004a742f FLD float ptr [ESP + 0x10] */
    {   /* 004a7433 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004a7435 FNSTSW AX */
    {   /* 004a7437 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4a743au; recomp_jump(c, 0x4a7353u); return; }  /* 004a743a JP 0x4a7353 */
    c->eip = 0x4a743au; recomp_jump(c, 0x4a7440u); return;
}
__attribute__((noinline)) void fn_004a7440(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004a7440 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a7442 MOV ECX,EDI */
    {   /* 004a7444 CALL dword ptr [EDX + 0x168] */
        uint32_t t_ = rd32((c->r[2] + 0x168u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a744au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7444u; recomp_jump(c, 0x4a744au); return;
}
__attribute__((noinline)) void fn_004a744a(X86 *RECOMP_CTX c) {
    {   /* 004a744a FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 004a744e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a7450 MOV ECX,ESI */
    {   /* 004a7452 CALL dword ptr [EAX + 0x168] */
        uint32_t t_ = rd32((c->r[0] + 0x168u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7458u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7452u; recomp_jump(c, 0x4a7458u); return;
}
__attribute__((noinline)) void fn_004a7458(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 004a7458 FLD float ptr [ESP + 0x10] */
    {   /* 004a745c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004a745e FNSTSW AX */
    {   /* 004a7460 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4a7463u; recomp_jump(c, 0x4a7353u); return; }  /* 004a7463 JP 0x4a7353 */
    c->eip = 0x4a7463u; recomp_jump(c, 0x4a7469u); return;
}
__attribute__((noinline)) void fn_004a7469(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004a7469 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a746b MOV ECX,ESI */
    {   /* 004a746d CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7473u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a746du; recomp_jump(c, 0x4a7473u); return;
}
__attribute__((noinline)) void fn_004a7473(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004a7473 MOV BL,AL */
    c->r[0] = rd32(c->r[7]);  /* 004a7475 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a7477 MOV ECX,EDI */
    {   /* 004a7479 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a747fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7479u; recomp_jump(c, 0x4a747fu); return;
}
__attribute__((noinline)) void fn_004a747f(X86 *RECOMP_CTX c) {
    {   /* 004a747f CMP AL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x4a7481u; recomp_jump(c, 0x4a7353u); return; }  /* 004a7481 JNE 0x4a7353 */
    c->eip = 0x4a7481u; recomp_jump(c, 0x4a7487u); return;
}
__attribute__((noinline)) void fn_004a7487(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004a7487 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a7489 MOV ECX,ESI */
    {   /* 004a748b CALL dword ptr [EDX + 0x178] */
        uint32_t t_ = rd32((c->r[2] + 0x178u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7491u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a748bu; recomp_jump(c, 0x4a7491u); return;
}
__attribute__((noinline)) void fn_004a7491(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004a7491 MOV BL,AL */
    c->r[0] = rd32(c->r[7]);  /* 004a7493 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a7495 MOV ECX,EDI */
    {   /* 004a7497 CALL dword ptr [EAX + 0x178] */
        uint32_t t_ = rd32((c->r[0] + 0x178u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a749du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7497u; recomp_jump(c, 0x4a749du); return;
}
__attribute__((noinline)) void fn_004a749d(X86 *RECOMP_CTX c) {
    {   /* 004a749d CMP AL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x4a749fu; recomp_jump(c, 0x4a7353u); return; }  /* 004a749f JNE 0x4a7353 */
    c->eip = 0x4a749fu; recomp_jump(c, 0x4a74a5u); return;
}
__attribute__((noinline)) void fn_004a74a5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004a74a5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a74a7 MOV ECX,ESI */
    {   /* 004a74a9 CALL dword ptr [EDX + 0x180] */
        uint32_t t_ = rd32((c->r[2] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a74afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a74a9u; recomp_jump(c, 0x4a74afu); return;
}
__attribute__((noinline)) void fn_004a74af(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004a74af MOV BL,AL */
    c->r[0] = rd32(c->r[7]);  /* 004a74b1 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a74b3 MOV ECX,EDI */
    {   /* 004a74b5 CALL dword ptr [EAX + 0x180] */
        uint32_t t_ = rd32((c->r[0] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a74bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a74b5u; recomp_jump(c, 0x4a74bbu); return;
}
__attribute__((noinline)) void fn_004a74bb(X86 *RECOMP_CTX c) {
    {   /* 004a74bb CMP AL,BL */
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
    {   /* 004a74bd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004a74be POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004a74bf SETNE AL */
    {   /* 004a74c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a74c3 RET 0x4 */
}
__attribute__((noinline)) void fn_004a74d0(X86 *RECOMP_CTX c) {
    {   /* 004a74d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a74d2 PUSH 0x979263 */
        uint32_t v_ = 0x979263u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004a74d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004a74dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004a74de MOV dword ptr FS:[0x0],ESP */
    {   /* 004a74e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a74e6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a74e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a74e8 MOV ESI,ECX */
    {   /* 004a74ea PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 004a74eb MOV dword ptr [ESP + 0xc],ESI */
    {   /* 004a74ef CALL 0x4aad80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a74f4u);
        recomp_call(c, 0x4aad80u);
    }
    c->eip = 0x4a74efu; recomp_jump(c, 0x4a74f4u); return;
}
__attribute__((noinline)) void fn_004a74f4(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x24u);  /* 004a74f4 LEA EDI,dword ptr [ESI + 0x24] */
    {   /* 004a74f7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 004a74f9 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 004a74fb MOV dword ptr [ESP + 0x18],EBX */
    {   /* 004a74ff CALL 0x467440 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7504u);
        recomp_call(c, 0x467440u);
    }
    c->eip = 0x4a74ffu; recomp_jump(c, 0x4a7504u); return;
}
__attribute__((noinline)) void fn_004a7504(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a7504 MOV ECX,ESI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 004a7506 MOV byte ptr [ESP + 0x18],0x1 */
    wr32(c->r[6], (uint32_t)(0x9fe6ecu));  /* 004a750b MOV dword ptr [ESI],0x9fe6ec */
    wr32(c->r[7], (uint32_t)(0x9fe6c8u));  /* 004a7511 MOV dword ptr [EDI],0x9fe6c8 */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x1du));  /* 004a7517 MOV byte ptr [ESI + 0x4],0x1d */
    wr8((c->r[6] + 0x3cu), (uint8_t)(0x1eu));  /* 004a751b MOV byte ptr [ESI + 0x3c],0x1e */
    wr8((c->r[6] + 0x3du), (uint8_t)((uint8_t)c->r[3]));  /* 004a751f MOV byte ptr [ESI + 0x3d],BL */
    wr8((c->r[6] + 0x3eu), (uint8_t)(0x5au));  /* 004a7522 MOV byte ptr [ESI + 0x3e],0x5a */
    wr16((c->r[6] + 0x40u), (uint16_t)((uint16_t)c->r[3]));  /* 004a7526 MOV word ptr [ESI + 0x40],BX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 004a752a MOV dword ptr [ESI + 0x44],EBX */
    wr32((c->r[6] + 0x48u), (uint32_t)(0x42000000u));  /* 004a752d MOV dword ptr [ESI + 0x48],0x42000000 */
    wr32((c->r[6] + 0x4cu), (uint32_t)(0x3e4ccccdu));  /* 004a7534 MOV dword ptr [ESI + 0x4c],0x3e4ccccd */
    wr32((c->r[6] + 0x50u), (uint32_t)(0x3f000000u));  /* 004a753b MOV dword ptr [ESI + 0x50],0x3f000000 */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x41200000u));  /* 004a7542 MOV dword ptr [ESI + 0x54],0x41200000 */
    wr8((c->r[6] + 0x58u), (uint8_t)((uint8_t)c->r[3]));  /* 004a7549 MOV byte ptr [ESI + 0x58],BL */
    {   /* 004a754c CALL 0x465810 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7551u);
        recomp_call(c, 0x465810u);
    }
    c->eip = 0x4a754cu; recomp_jump(c, 0x4a7551u); return;
}
__attribute__((noinline)) void fn_004a7551(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004a7551 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004a7555 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 004a7556 MOV EAX,ESI */
    {   /* 004a7558 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a7559 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a755a MOV dword ptr FS:[0x0],ECX */
    {   /* 004a7561 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7564 RET */
}
__attribute__((noinline)) void fn_004a7570(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x3eu))) & 0xffu);  /* 004a7570 MOV AL,byte ptr [ECX + 0x3e] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7573 RET */
}
__attribute__((noinline)) void fn_004a7580(X86 *RECOMP_CTX c) {
    {   /* 004a7580 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(rd8((c->r[1] + 0x3du)));  /* 004a7581 MOVZX EAX,byte ptr [ECX + 0x3d] */
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 004a7585 MOV dword ptr [ESP],EAX */
    fpush_int(c, (int32_t)rd32(c->r[4]));  /* 004a7588 FILD dword ptr [ESP] */
    {   /* 004a758b FMUL float ptr [0x9fe874] */
        double v_ = (double)rdf32(0x9fe874u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004a7591 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7592 RET */
}
__attribute__((noinline)) void fn_004a75a0(X86 *RECOMP_CTX c) {
    {   /* 004a75a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(rd8((c->r[1] + 0x3eu)));  /* 004a75a1 MOVZX EAX,byte ptr [ECX + 0x3e] */
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 004a75a5 MOV dword ptr [ESP],EAX */
    fpush_int(c, (int32_t)rd32(c->r[4]));  /* 004a75a8 FILD dword ptr [ESP] */
    {   /* 004a75ab FMUL float ptr [0x9fe874] */
        double v_ = (double)rdf32(0x9fe874u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004a75b1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a75b2 RET */
}
__attribute__((noinline)) void fn_004a75c0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x4u))) & 0xffffu);  /* 004a75c0 MOV AX,word ptr [ESP + 0x4] */
    wr16((c->r[1] + 0x40u), (uint16_t)((uint16_t)c->r[0]));  /* 004a75c5 MOV word ptr [ECX + 0x40],AX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a75c9 RET 0x4 */
}
__attribute__((noinline)) void fn_004a75d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x44u));  /* 004a75d0 MOV EAX,dword ptr [ECX + 0x44] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a75d3 RET */
}
__attribute__((noinline)) void fn_004a75e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004a75e0 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[0]));  /* 004a75e4 MOV dword ptr [ECX + 0x44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a75e7 RET 0x4 */
}
__attribute__((noinline)) void fn_004a75f0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x4cu)));  /* 004a75f0 FLD float ptr [ECX + 0x4c] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a75f3 RET */
}
__attribute__((noinline)) void fn_004a7600(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x58u))) & 0xffu);  /* 004a7600 MOV AL,byte ptr [ECX + 0x58] */
    {   /* 004a7603 AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7605 RET */
}
__attribute__((noinline)) void fn_004a7610(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 004a7610 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 004a7614 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x58u))) & 0xffu);  /* 004a7616 MOV AL,byte ptr [ECX + 0x58] */
    if (c->eflags_zf) { c->eip = 0x4a7619u; recomp_jump(c, 0x4a7623u); return; }  /* 004a7619 JE 0x4a7623 */
    c->eip = 0x4a7619u; recomp_jump(c, 0x4a761bu); return;
}
__attribute__((noinline)) void fn_004a761b(X86 *RECOMP_CTX c) {
    {   /* 004a761b OR AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] | 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[1] + 0x58u), (uint8_t)((uint8_t)c->r[0]));  /* 004a761d MOV byte ptr [ECX + 0x58],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7620 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7623(X86 *RECOMP_CTX c) {
    {   /* 004a7623 AND AL,0xfe */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfeu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[1] + 0x58u), (uint8_t)((uint8_t)c->r[0]));  /* 004a7625 MOV byte ptr [ECX + 0x58],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7628 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7630(X86 *RECOMP_CTX c) {
    {   /* 004a7630 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x58u))) & 0xffu);  /* 004a7632 MOV AL,byte ptr [ECX + 0x58] */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 004a7635 SHR EAX,0x1 */
    {   /* 004a7637 AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7639 RET */
}
__attribute__((noinline)) void fn_004a7640(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 004a7640 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 004a7644 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x58u))) & 0xffu);  /* 004a7646 MOV AL,byte ptr [ECX + 0x58] */
    if (c->eflags_zf) { c->eip = 0x4a7649u; recomp_jump(c, 0x4a7653u); return; }  /* 004a7649 JE 0x4a7653 */
    c->eip = 0x4a7649u; recomp_jump(c, 0x4a764bu); return;
}
__attribute__((noinline)) void fn_004a764b(X86 *RECOMP_CTX c) {
    {   /* 004a764b OR AL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[0] | 0x2u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[1] + 0x58u), (uint8_t)((uint8_t)c->r[0]));  /* 004a764d MOV byte ptr [ECX + 0x58],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7650 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7653(X86 *RECOMP_CTX c) {
    {   /* 004a7653 AND AL,0xfd */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfdu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[1] + 0x58u), (uint8_t)((uint8_t)c->r[0]));  /* 004a7655 MOV byte ptr [ECX + 0x58],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7658 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7660(X86 *RECOMP_CTX c) {
    {   /* 004a7660 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x58u))) & 0xffu);  /* 004a7662 MOV AL,byte ptr [ECX + 0x58] */
    c->r[0] = shr32_f(c, c->r[0], 0x2u);  /* 004a7665 SHR EAX,0x2 */
    {   /* 004a7668 AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a766a RET */
}
__attribute__((noinline)) void fn_004a7670(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 004a7670 MOV AL,byte ptr [ESP + 0x4] */
    {   /* 004a7674 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x58u))) & 0xffu);  /* 004a7676 MOV AL,byte ptr [ECX + 0x58] */
    if (c->eflags_zf) { c->eip = 0x4a7679u; recomp_jump(c, 0x4a7683u); return; }  /* 004a7679 JE 0x4a7683 */
    c->eip = 0x4a7679u; recomp_jump(c, 0x4a767bu); return;
}
__attribute__((noinline)) void fn_004a767b(X86 *RECOMP_CTX c) {
    {   /* 004a767b OR AL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[0] | 0x4u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[1] + 0x58u), (uint8_t)((uint8_t)c->r[0]));  /* 004a767d MOV byte ptr [ECX + 0x58],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7680 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7683(X86 *RECOMP_CTX c) {
    {   /* 004a7683 AND AL,0xfb */
        uint32_t r_ = ((uint8_t)c->r[0] & 0xfbu) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[1] + 0x58u), (uint8_t)((uint8_t)c->r[0]));  /* 004a7685 MOV byte ptr [ECX + 0x58],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7688 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7690(X86 *RECOMP_CTX c) {
    {   /* 004a7690 SUB ECX,0x24 */
        uint32_t a_ = c->r[1], b_ = 0x24u;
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
    c->eip = 0x4a7693u; recomp_jump(c, 0x4a7720u); return;  /* 004a7693 JMP 0x4a7720 */
}
__attribute__((noinline)) void fn_004a76a0(X86 *RECOMP_CTX c) {
    {   /* 004a76a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a76a2 PUSH 0x97929f */
        uint32_t v_ = 0x97929fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004a76a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004a76ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004a76ae MOV dword ptr FS:[0x0],ESP */
    {   /* 004a76b5 SUB ESP,0x8 */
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
    {   /* 004a76b8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a76b9 MOV ESI,ECX */
    {   /* 004a76bb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x24u);  /* 004a76bc LEA EDI,dword ptr [ESI + 0x24] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 004a76bf MOV dword ptr [ESP + 0xc],ESI */
    wr32(c->r[6], (uint32_t)(0x9fe6ecu));  /* 004a76c3 MOV dword ptr [ESI],0x9fe6ec */
    wr32(c->r[7], (uint32_t)(0x9fe6c8u));  /* 004a76c9 MOV dword ptr [EDI],0x9fe6c8 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 004a76cf MOV dword ptr [ESP + 0x18],0x1 */
    {   /* 004a76d7 CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a76dcu);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x4a76d7u; recomp_jump(c, 0x4a76dcu); return;
}
__attribute__((noinline)) void fn_004a76dc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004a76dc MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 004a76de MOV byte ptr [ESP + 0x18],0x0 */
    {   /* 004a76e3 CALL 0x4674a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a76e8u);
        recomp_call(c, 0x4674a0u);
    }
    c->eip = 0x4a76e3u; recomp_jump(c, 0x4a76e8u); return;
}
__attribute__((noinline)) void fn_004a76e8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a76e8 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 004a76ea MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 004a76f2 CALL 0x4aaa50 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a76f7u);
        recomp_call(c, 0x4aaa50u);
    }
    c->eip = 0x4a76f2u; recomp_jump(c, 0x4a76f7u); return;
}
__attribute__((noinline)) void fn_004a76f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004a76f7 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004a76fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a76fc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a76fd MOV dword ptr FS:[0x0],ECX */
    {   /* 004a7704 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7707 RET */
}
__attribute__((noinline)) void fn_004a7710(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 004a7710 MOV EAX,dword ptr [ECX + 0x28] */
    {   /* 004a7713 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7715u; recomp_jump(c, 0x4a771cu); return; }  /* 004a7715 JNE 0x4a771c */
    c->eip = 0x4a7715u; recomp_jump(c, 0x4a7717u); return;
}
__attribute__((noinline)) void fn_004a7717(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004a7717 MOV EAX,0x9eb416 */
    c->eip = 0x4a7717u; recomp_jump(c, 0x4a771cu); return;
}
__attribute__((noinline)) void fn_004a771c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a771c RET */
}
__attribute__((noinline)) void fn_004a7720(X86 *RECOMP_CTX c) {
    {   /* 004a7720 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a7721 MOV ESI,ECX */
    {   /* 004a7723 CALL 0x4a76a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7728u);
        recomp_call(c, 0x4a76a0u);
    }
    c->eip = 0x4a7723u; recomp_jump(c, 0x4a7728u); return;
}
__attribute__((noinline)) void fn_004a7728(X86 *RECOMP_CTX c) {
    {   /* 004a7728 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a772du; recomp_jump(c, 0x4a7738u); return; }  /* 004a772d JE 0x4a7738 */
    c->eip = 0x4a772du; recomp_jump(c, 0x4a772fu); return;
}
__attribute__((noinline)) void fn_004a772f(X86 *RECOMP_CTX c) {
    {   /* 004a772f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7730 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7735u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4a7730u; recomp_jump(c, 0x4a7735u); return;
}
__attribute__((noinline)) void fn_004a7735(X86 *RECOMP_CTX c) {
    {   /* 004a7735 ADD ESP,0x4 */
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
    c->eip = 0x4a7735u; recomp_jump(c, 0x4a7738u); return;
}
__attribute__((noinline)) void fn_004a7738(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004a7738 MOV EAX,ESI */
    {   /* 004a773a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a773b RET 0x4 */
}
__attribute__((noinline)) void fn_004a7740(X86 *RECOMP_CTX c) {
    {   /* 004a7740 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7742 PUSH 0x9792b8 */
        uint32_t v_ = 0x9792b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004a7747 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004a774d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004a774e MOV dword ptr FS:[0x0],ESP */
    {   /* 004a7755 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7756 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a7757 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 004a7759 MOV dword ptr [ESP + 0x4],ESI */
    {   /* 004a775d CALL 0x4b0d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7762u);
        recomp_call(c, 0x4b0d60u);
    }
    c->eip = 0x4a775du; recomp_jump(c, 0x4a7762u); return;
}
__attribute__((noinline)) void fn_004a7762(X86 *RECOMP_CTX c) {
    {   /* 004a7762 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a7764 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 004a7766 MOV dword ptr [ESP + 0x14],0x0 */
    wr32(c->r[6], (uint32_t)(0x9fe92cu));  /* 004a776e MOV dword ptr [ESI],0x9fe92c */
    wr32((c->r[6] + 0x24u), (uint32_t)(0x9fe918u));  /* 004a7774 MOV dword ptr [ESI + 0x24],0x9fe918 */
    wr32((c->r[6] + 0x30u), (uint32_t)(0x9fe8f8u));  /* 004a777b MOV dword ptr [ESI + 0x30],0x9fe8f8 */
    wr32((c->r[6] + 0x48u), (uint32_t)(0x9fe8dcu));  /* 004a7782 MOV dword ptr [ESI + 0x48],0x9fe8dc */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x9fe8c8u));  /* 004a7789 MOV dword ptr [ESI + 0x54],0x9fe8c8 */
    wr32((c->r[6] + 0x60u), (uint32_t)(0x9fe8a8u));  /* 004a7790 MOV dword ptr [ESI + 0x60],0x9fe8a8 */
    wr32((c->r[6] + 0x68u), (uint32_t)(0x9fe894u));  /* 004a7797 MOV dword ptr [ESI + 0x68],0x9fe894 */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x27u));  /* 004a779e MOV byte ptr [ESI + 0x4],0x27 */
    {   /* 004a77a2 CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a77a7u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4a77a2u; recomp_jump(c, 0x4a77a7u); return;
}
__attribute__((noinline)) void fn_004a77a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 004a77a7 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[6];  /* 004a77ab MOV EAX,ESI */
    {   /* 004a77ad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a77ae MOV dword ptr FS:[0x0],ECX */
    {   /* 004a77b5 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a77b8 RET */
}
__attribute__((noinline)) void fn_004a77c0(X86 *RECOMP_CTX c) {
    {   /* 004a77c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a77c2 PUSH 0x9792b8 */
        uint32_t v_ = 0x9792b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004a77c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004a77cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004a77ce MOV dword ptr FS:[0x0],ESP */
    {   /* 004a77d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a77d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a77d7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 004a77d9 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0x9fe92cu));  /* 004a77dd MOV dword ptr [ESI],0x9fe92c */
    wr32((c->r[6] + 0x24u), (uint32_t)(0x9fe918u));  /* 004a77e3 MOV dword ptr [ESI + 0x24],0x9fe918 */
    wr32((c->r[6] + 0x30u), (uint32_t)(0x9fe8f8u));  /* 004a77ea MOV dword ptr [ESI + 0x30],0x9fe8f8 */
    wr32((c->r[6] + 0x48u), (uint32_t)(0x9fe8dcu));  /* 004a77f1 MOV dword ptr [ESI + 0x48],0x9fe8dc */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x9fe8c8u));  /* 004a77f8 MOV dword ptr [ESI + 0x54],0x9fe8c8 */
    wr32((c->r[6] + 0x60u), (uint32_t)(0x9fe8a8u));  /* 004a77ff MOV dword ptr [ESI + 0x60],0x9fe8a8 */
    wr32((c->r[6] + 0x68u), (uint32_t)(0x9fe894u));  /* 004a7806 MOV dword ptr [ESI + 0x68],0x9fe894 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 004a780d MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 004a7815 CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a781au);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x4a7815u; recomp_jump(c, 0x4a781au); return;
}
__attribute__((noinline)) void fn_004a781a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a781a MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 004a781c MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 004a7824 CALL 0x4b0c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7829u);
        recomp_call(c, 0x4b0c70u);
    }
    c->eip = 0x4a7824u; recomp_jump(c, 0x4a7829u); return;
}
__attribute__((noinline)) void fn_004a7829(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 004a7829 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 004a782d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a782e MOV dword ptr FS:[0x0],ECX */
    {   /* 004a7835 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7838 RET */
}
__attribute__((noinline)) void fn_004a7840(X86 *RECOMP_CTX c) {
    {   /* 004a7840 SUB ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    c->eip = 0x4a7843u; recomp_jump(c, 0x4a7880u); return;  /* 004a7843 JMP 0x4a7880 */
}
__attribute__((noinline)) void fn_004a7850(X86 *RECOMP_CTX c) {
    {   /* 004a7850 SUB ECX,0x60 */
        uint32_t a_ = c->r[1], b_ = 0x60u;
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
    c->eip = 0x4a7853u; recomp_jump(c, 0x4abfe0u); return;  /* 004a7853 JMP 0x4abfe0 */
}
__attribute__((noinline)) void fn_004a7860(X86 *RECOMP_CTX c) {
    {   /* 004a7860 SUB ECX,0x60 */
        uint32_t a_ = c->r[1], b_ = 0x60u;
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
    c->eip = 0x4a7863u; recomp_jump(c, 0x4b0c20u); return;  /* 004a7863 JMP 0x4b0c20 */
}
__attribute__((noinline)) void fn_004a7870(X86 *RECOMP_CTX c) {
    {   /* 004a7870 SUB ECX,0x60 */
        uint32_t a_ = c->r[1], b_ = 0x60u;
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
    c->eip = 0x4a7873u; recomp_jump(c, 0x4b0c40u); return;  /* 004a7873 JMP 0x4b0c40 */
}
__attribute__((noinline)) void fn_004a7880(X86 *RECOMP_CTX c) {
    {   /* 004a7880 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a7881 MOV ESI,ECX */
    {   /* 004a7883 CALL 0x4a77c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7888u);
        recomp_call(c, 0x4a77c0u);
    }
    c->eip = 0x4a7883u; recomp_jump(c, 0x4a7888u); return;
}
__attribute__((noinline)) void fn_004a7888(X86 *RECOMP_CTX c) {
    {   /* 004a7888 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a788du; recomp_jump(c, 0x4a7898u); return; }  /* 004a788d JE 0x4a7898 */
    c->eip = 0x4a788du; recomp_jump(c, 0x4a788fu); return;
}
__attribute__((noinline)) void fn_004a788f(X86 *RECOMP_CTX c) {
    {   /* 004a788f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7890 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7895u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4a7890u; recomp_jump(c, 0x4a7895u); return;
}
__attribute__((noinline)) void fn_004a7895(X86 *RECOMP_CTX c) {
    {   /* 004a7895 ADD ESP,0x4 */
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
    c->eip = 0x4a7895u; recomp_jump(c, 0x4a7898u); return;
}
__attribute__((noinline)) void fn_004a7898(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004a7898 MOV EAX,ESI */
    {   /* 004a789a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a789b RET 0x4 */
}
__attribute__((noinline)) void fn_004a78a0(X86 *RECOMP_CTX c) {
    {   /* 004a78a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a78a2 PUSH 0x9792ff */
        uint32_t v_ = 0x9792ffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004a78a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004a78ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004a78ae MOV dword ptr FS:[0x0],ESP */
    {   /* 004a78b5 SUB ESP,0x8 */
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
    {   /* 004a78b8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a78b9 MOV ESI,ECX */
    {   /* 004a78bb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x24u);  /* 004a78bc LEA EDI,dword ptr [ESI + 0x24] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 004a78bf MOV dword ptr [ESP + 0xc],ESI */
    wr32(c->r[6], (uint32_t)(0x9fea8cu));  /* 004a78c3 MOV dword ptr [ESI],0x9fea8c */
    wr32(c->r[7], (uint32_t)(0x9fea70u));  /* 004a78c9 MOV dword ptr [EDI],0x9fea70 */
    wr32((c->r[6] + 0x34u), (uint32_t)(0x9fea5cu));  /* 004a78cf MOV dword ptr [ESI + 0x34],0x9fea5c */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 004a78d6 MOV dword ptr [ESP + 0x18],0x1 */
    {   /* 004a78de CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a78e3u);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x4a78deu; recomp_jump(c, 0x4a78e3u); return;
}
__attribute__((noinline)) void fn_004a78e3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004a78e3 MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 004a78e5 MOV byte ptr [ESP + 0x18],0x0 */
    {   /* 004a78ea CALL 0x4665d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a78efu);
        recomp_call(c, 0x4665d0u);
    }
    c->eip = 0x4a78eau; recomp_jump(c, 0x4a78efu); return;
}
__attribute__((noinline)) void fn_004a78ef(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a78ef MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 004a78f1 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 004a78f9 CALL 0x4aaa50 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a78feu);
        recomp_call(c, 0x4aaa50u);
    }
    c->eip = 0x4a78f9u; recomp_jump(c, 0x4a78feu); return;
}
__attribute__((noinline)) void fn_004a78fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004a78fe MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004a7902 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a7903 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a7904 MOV dword ptr FS:[0x0],ECX */
    {   /* 004a790b ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a790e RET */
}
__attribute__((noinline)) void fn_004a7910(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x40u), (uint32_t)(0x0u));  /* 004a7910 MOV dword ptr [ECX + 0x40],0x0 */
    c->eip = 0x4a7917u; recomp_jump(c, 0x465810u); return;  /* 004a7917 JMP 0x465810 */
}
__attribute__((noinline)) void fn_004a7920(X86 *RECOMP_CTX c) {
    {   /* 004a7920 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7921 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a7922 MOV ESI,ECX */
    {   /* 004a7924 CALL 0x465060 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7929u);
        recomp_call(c, 0x465060u);
    }
    c->eip = 0x4a7924u; recomp_jump(c, 0x4a7929u); return;
}
__attribute__((noinline)) void fn_004a7929(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x24u);  /* 004a7929 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 004a792c CALL 0x466aa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7931u);
        recomp_call(c, 0x466aa0u);
    }
    c->eip = 0x4a792cu; recomp_jump(c, 0x4a7931u); return;
}
__attribute__((noinline)) void fn_004a7931(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x34u);  /* 004a7931 LEA ECX,dword ptr [ESI + 0x34] */
    {   /* 004a7934 CALL 0x4685d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7939u);
        recomp_call(c, 0x4685d0u);
    }
    c->eip = 0x4a7934u; recomp_jump(c, 0x4a7939u); return;
}
__attribute__((noinline)) void fn_004a7939(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 004a7939 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 004a793c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a793eu; recomp_jump(c, 0x4a795bu); return; }  /* 004a793e JE 0x4a795b */
    c->eip = 0x4a793eu; recomp_jump(c, 0x4a7940u); return;
}
__attribute__((noinline)) void fn_004a7940(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004a7940 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 004a7943 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 004a7945 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 004a7949 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a794a PUSH 0x4d414e54 */
        uint32_t v_ = 0x4d414e54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004a794f MOV dword ptr [ESP + 0x10],EAX */
    {   /* 004a7953 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7958u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4a7953u; recomp_jump(c, 0x4a7958u); return;
}
__attribute__((noinline)) void fn_004a7958(X86 *RECOMP_CTX c) {
    {   /* 004a7958 ADD ESP,0xc */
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
    c->eip = 0x4a7958u; recomp_jump(c, 0x4a795bu); return;
}
__attribute__((noinline)) void fn_004a795b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a795b MOV ECX,ESI */
    {   /* 004a795d CALL 0x4650c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7962u);
        recomp_call(c, 0x4650c0u);
    }
    c->eip = 0x4a795du; recomp_jump(c, 0x4a7962u); return;
}
__attribute__((noinline)) void fn_004a7962(X86 *RECOMP_CTX c) {
    {   /* 004a7962 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a7963 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7964 RET */
}
__attribute__((noinline)) void fn_004a7970(X86 *RECOMP_CTX c) {
    {   /* 004a7970 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004a7971 MOV EBP,ESP */
    {   /* 004a7973 SUB ESP,0x10 */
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
    {   /* 004a7976 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7977 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7978 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 004a7979 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[6] = c->r[1];  /* 004a797c MOV ESI,ECX */
    c->r[1] = c->r[7];  /* 004a797e MOV ECX,EDI */
    {   /* 004a7980 CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7985u);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x4a7980u; recomp_jump(c, 0x4a7985u); return;
}
__attribute__((noinline)) void fn_004a7985(X86 *RECOMP_CTX c) {
    {   /* 004a7985 CMP AL,0x25 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x25u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7987u; recomp_jump(c, 0x4a7997u); return; }  /* 004a7987 JE 0x4a7997 */
    c->eip = 0x4a7987u; recomp_jump(c, 0x4a7989u); return;
}
__attribute__((noinline)) void fn_004a7989(X86 *RECOMP_CTX c) {
    {   /* 004a7989 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xffffffe4u);  /* 004a798b LEA ESP,dword ptr [EBP + -0x1c] */
    {   /* 004a798e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a798f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a7990 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 004a7991 MOV ESP,EBP */
    {   /* 004a7993 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7994 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7997(X86 *RECOMP_CTX c) {
    {   /* 004a7997 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a7998 MOV ECX,EDI */
    {   /* 004a799a CALL 0x44be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a799fu);
        recomp_call(c, 0x44be60u);
    }
    c->eip = 0x4a799au; recomp_jump(c, 0x4a799fu); return;
}
__attribute__((noinline)) void fn_004a799f(X86 *RECOMP_CTX c) {
    ;  /* 004a799f NOP */
    c->eip = 0x4a799fu; recomp_jump(c, 0x4a79a0u); return;
}
__attribute__((noinline)) void fn_004a79a0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004a79a0 MOV ECX,EDI */
    {   /* 004a79a2 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a79a7u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4a79a2u; recomp_jump(c, 0x4a79a7u); return;
}
__attribute__((noinline)) void fn_004a79a7(X86 *RECOMP_CTX c) {
    {   /* 004a79a7 CMP EAX,0x49524353 */
        uint32_t a_ = c->r[0], b_ = 0x49524353u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4a79acu; recomp_jump(c, 0x4a7a6fu); return; }  /* 004a79ac JG 0x4a7a6f */
    c->eip = 0x4a79acu; recomp_jump(c, 0x4a79b2u); return;
}
__attribute__((noinline)) void fn_004a79b2(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4a79b2u; recomp_jump(c, 0x4a7a4cu); return; }  /* 004a79b2 JE 0x4a7a4c */
    c->eip = 0x4a79b2u; recomp_jump(c, 0x4a79b8u); return;
}
__attribute__((noinline)) void fn_004a79b8(X86 *RECOMP_CTX c) {
    {   /* 004a79b8 CMP EAX,0x44494445 */
        uint32_t a_ = c->r[0], b_ = 0x44494445u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a79bdu; recomp_jump(c, 0x4a7a1fu); return; }  /* 004a79bd JE 0x4a7a1f */
    c->eip = 0x4a79bdu; recomp_jump(c, 0x4a79bfu); return;
}
__attribute__((noinline)) void fn_004a79bf(X86 *RECOMP_CTX c) {
    {   /* 004a79bf CMP EAX,0x444c564c */
        uint32_t a_ = c->r[0], b_ = 0x444c564cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a79c4u; recomp_jump(c, 0x4a79e3u); return; }  /* 004a79c4 JE 0x4a79e3 */
    c->eip = 0x4a79c4u; recomp_jump(c, 0x4a79c6u); return;
}
__attribute__((noinline)) void fn_004a79c6(X86 *RECOMP_CTX c) {
    {   /* 004a79c6 CMP EAX,0x464c564c */
        uint32_t a_ = c->r[0], b_ = 0x464c564cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a79cbu; recomp_jump(c, 0x4a7ac9u); return; }  /* 004a79cb JNE 0x4a7ac9 */
    c->eip = 0x4a79cbu; recomp_jump(c, 0x4a79d1u); return;
}
__attribute__((noinline)) void fn_004a79d1(X86 *RECOMP_CTX c) {
    {   /* 004a79d1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x31u);  /* 004a79d3 LEA EAX,dword ptr [ESI + 0x31] */
    {   /* 004a79d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a79d7 MOV ECX,EDI */
    {   /* 004a79d9 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a79deu);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4a79d9u; recomp_jump(c, 0x4a79deu); return;
}
__attribute__((noinline)) void fn_004a79de(X86 *RECOMP_CTX c) {
    c->eip = 0x4a79deu; recomp_jump(c, 0x4a7ac9u); return;  /* 004a79de JMP 0x4a7ac9 */
}
__attribute__((noinline)) void fn_004a79e3(X86 *RECOMP_CTX c) {
    {   /* 004a79e3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x8u);  /* 004a79e5 LEA ECX,dword ptr [EBP + 0x8] */
    {   /* 004a79e8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a79e9 MOV ECX,EDI */
    wr8((c->r[5] + 0x8u), (uint8_t)(0x0u));  /* 004a79eb MOV byte ptr [EBP + 0x8],0x0 */
    {   /* 004a79ef CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a79f4u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4a79efu; recomp_jump(c, 0x4a79f4u); return;
}
__attribute__((noinline)) void fn_004a79f4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x8u))) & 0xffu);  /* 004a79f4 MOV AL,byte ptr [EBP + 0x8] */
    {   /* 004a79f7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[6] + 0x24u);  /* 004a79f9 LEA EBX,dword ptr [ESI + 0x24] */
    c->r[1] = c->r[3];  /* 004a79fc MOV ECX,EBX */
    if (!c->eflags_sf) { c->eip = 0x4a79feu; recomp_jump(c, 0x4a7a04u); return; }  /* 004a79fe JNS 0x4a7a04 */
    c->eip = 0x4a79feu; recomp_jump(c, 0x4a7a00u); return;
}
__attribute__((noinline)) void fn_004a7a00(X86 *RECOMP_CTX c) {
    {   /* 004a7a00 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4a7a02u; recomp_jump(c, 0x4a7a06u); return;  /* 004a7a02 JMP 0x4a7a06 */
}
__attribute__((noinline)) void fn_004a7a04(X86 *RECOMP_CTX c) {
    {   /* 004a7a04 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4a7a04u; recomp_jump(c, 0x4a7a06u); return;
}
__attribute__((noinline)) void fn_004a7a06(X86 *RECOMP_CTX c) {
    {   /* 004a7a06 CALL 0x466610 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7a0bu);
        recomp_call(c, 0x466610u);
    }
    c->eip = 0x4a7a06u; recomp_jump(c, 0x4a7a0bu); return;
}
__attribute__((noinline)) void fn_004a7a0b(X86 *RECOMP_CTX c) {
    {   /* 004a7a0b AND byte ptr [EBP + 0x8],0x7f */
        uint32_t ad_ = (c->r[5] + 0x8u);
        uint32_t r_ = (rd8(ad_) & 0x7fu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 004a7a0f MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 004a7a12 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004a7a13 MOV ECX,EBX */
    {   /* 004a7a15 CALL 0x66ac80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7a1au);
        recomp_call(c, 0x66ac80u);
    }
    c->eip = 0x4a7a15u; recomp_jump(c, 0x4a7a1au); return;
}
__attribute__((noinline)) void fn_004a7a1a(X86 *RECOMP_CTX c) {
    c->eip = 0x4a7a1au; recomp_jump(c, 0x4a7ac9u); return;  /* 004a7a1a JMP 0x4a7ac9 */
}
__attribute__((noinline)) void fn_004a7a1f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x254u));  /* 004a7a1f MOV EAX,dword ptr [EDI + 0x254] */
    {   /* 004a7a25 ADD EAX,0x3 */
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
    {   /* 004a7a28 AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004a7a2b CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7a30u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4a7a2bu; recomp_jump(c, 0x4a7a30u); return;
}
__attribute__((noinline)) void fn_004a7a30(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[4];  /* 004a7a30 MOV EBX,ESP */
    {   /* 004a7a32 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7a37 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a7a38 MOV ECX,EDI */
    {   /* 004a7a3a CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7a3fu);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4a7a3au; recomp_jump(c, 0x4a7a3fu); return;
}
__attribute__((noinline)) void fn_004a7a3f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004a7a3f MOV EAX,dword ptr [ESI] */
    {   /* 004a7a41 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a7a42 MOV ECX,ESI */
    {   /* 004a7a44 CALL dword ptr [EAX + 0xd8] */
        uint32_t t_ = rd32((c->r[0] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7a4au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7a44u; recomp_jump(c, 0x4a7a4au); return;
}
__attribute__((noinline)) void fn_004a7a4a(X86 *RECOMP_CTX c) {
    c->eip = 0x4a7a4au; recomp_jump(c, 0x4a7ac9u); return;  /* 004a7a4a JMP 0x4a7ac9 */
}
__attribute__((noinline)) void fn_004a7a4c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xfffffffcu);  /* 004a7a4c LEA ECX,dword ptr [EBP + -0x4] */
    {   /* 004a7a4f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a7a50 MOV ECX,EDI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 004a7a52 MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 004a7a59 CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7a5eu);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x4a7a59u; recomp_jump(c, 0x4a7a5eu); return;
}
__attribute__((noinline)) void fn_004a7a5e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xfffffffcu));  /* 004a7a5e MOV EDX,dword ptr [EBP + -0x4] */
    {   /* 004a7a61 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x34u);  /* 004a7a62 LEA ECX,dword ptr [ESI + 0x34] */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[2]));  /* 004a7a65 MOV dword ptr [ESI + 0x38],EDX */
    {   /* 004a7a68 CALL 0x468670 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7a6du);
        recomp_call(c, 0x468670u);
    }
    c->eip = 0x4a7a68u; recomp_jump(c, 0x4a7a6du); return;
}
__attribute__((noinline)) void fn_004a7a6d(X86 *RECOMP_CTX c) {
    c->eip = 0x4a7a6du; recomp_jump(c, 0x4a7ac9u); return;  /* 004a7a6d JMP 0x4a7ac9 */
}
__attribute__((noinline)) void fn_004a7a6f(X86 *RECOMP_CTX c) {
    {   /* 004a7a6f CMP EAX,0x4d414e54 */
        uint32_t a_ = c->r[0], b_ = 0x4d414e54u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7a74u; recomp_jump(c, 0x4a7ab1u); return; }  /* 004a7a74 JE 0x4a7ab1 */
    c->eip = 0x4a7a74u; recomp_jump(c, 0x4a7a76u); return;
}
__attribute__((noinline)) void fn_004a7a76(X86 *RECOMP_CTX c) {
    {   /* 004a7a76 CMP EAX,0x4f4c564c */
        uint32_t a_ = c->r[0], b_ = 0x4f4c564cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7a7bu; recomp_jump(c, 0x4a7ac9u); return; }  /* 004a7a7b JNE 0x4a7ac9 */
    c->eip = 0x4a7a7bu; recomp_jump(c, 0x4a7a7du); return;
}
__attribute__((noinline)) void fn_004a7a7d(X86 *RECOMP_CTX c) {
    {   /* 004a7a7d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[0]));  /* 004a7a7f MOV dword ptr [EBP + -0x10],EAX */
    {   /* 004a7a82 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xfffffff0u);  /* 004a7a84 LEA ECX,dword ptr [EBP + -0x10] */
    wr32((c->r[5] + 0xfffffff4u), (uint32_t)(c->r[0]));  /* 004a7a87 MOV dword ptr [EBP + -0xc],EAX */
    {   /* 004a7a8a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff8u), (uint32_t)(c->r[0]));  /* 004a7a8b MOV dword ptr [EBP + -0x8],EAX */
    c->r[1] = c->r[7];  /* 004a7a8e MOV ECX,EDI */
    wr16((c->r[5] + 0xfffffff8u), (uint16_t)(0x1u));  /* 004a7a90 MOV word ptr [EBP + -0x8],0x1 */
    {   /* 004a7a96 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7a9bu);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4a7a96u; recomp_jump(c, 0x4a7a9bu); return;
}
__attribute__((noinline)) void fn_004a7a9b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xfffffff4u));  /* 004a7a9b MOV EDX,dword ptr [EBP + -0xc] */
    c->r[0] = rd32((c->r[5] + 0xfffffff8u));  /* 004a7a9e MOV EAX,dword ptr [EBP + -0x8] */
    c->r[1] = rd32((c->r[5] + 0xfffffff0u));  /* 004a7aa1 MOV ECX,dword ptr [EBP + -0x10] */
    {   /* 004a7aa4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7aa5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7aa6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 004a7aa7 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 004a7aaa CALL 0x4666d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7aafu);
        recomp_call(c, 0x4666d0u);
    }
    c->eip = 0x4a7aaau; recomp_jump(c, 0x4a7aafu); return;
}
__attribute__((noinline)) void fn_004a7aaf(X86 *RECOMP_CTX c) {
    c->eip = 0x4a7aafu; recomp_jump(c, 0x4a7ac9u); return;  /* 004a7aaf JMP 0x4a7ac9 */
}
__attribute__((noinline)) void fn_004a7ab1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0xfffffffcu);  /* 004a7ab1 LEA EDX,dword ptr [EBP + -0x4] */
    {   /* 004a7ab4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a7ab5 MOV ECX,EDI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 004a7ab7 MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 004a7abe CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7ac3u);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x4a7abeu; recomp_jump(c, 0x4a7ac3u); return;
}
__attribute__((noinline)) void fn_004a7ac3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfffffffcu));  /* 004a7ac3 MOV EAX,dword ptr [EBP + -0x4] */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 004a7ac6 MOV dword ptr [ESI + 0x40],EAX */
    c->eip = 0x4a7ac6u; recomp_jump(c, 0x4a7ac9u); return;
}
__attribute__((noinline)) void fn_004a7ac9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004a7ac9 MOV ECX,EDI */
    {   /* 004a7acb CALL 0x44abf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7ad0u);
        recomp_call(c, 0x44abf0u);
    }
    c->eip = 0x4a7acbu; recomp_jump(c, 0x4a7ad0u); return;
}
__attribute__((noinline)) void fn_004a7ad0(X86 *RECOMP_CTX c) {
    {   /* 004a7ad0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7ad2u; recomp_jump(c, 0x4a79a0u); return; }  /* 004a7ad2 JNE 0x4a79a0 */
    c->eip = 0x4a7ad2u; recomp_jump(c, 0x4a7ad8u); return;
}
__attribute__((noinline)) void fn_004a7ad8(X86 *RECOMP_CTX c) {
    {   /* 004a7ad8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a7ada MOV ECX,ESI */
    {   /* 004a7adc CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7ae1u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4a7adcu; recomp_jump(c, 0x4a7ae1u); return;
}
__attribute__((noinline)) void fn_004a7ae1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004a7ae1 MOV AL,0x1 */
    c->r[4] = (c->r[5] + 0xffffffe4u);  /* 004a7ae3 LEA ESP,dword ptr [EBP + -0x1c] */
    {   /* 004a7ae6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a7ae7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a7ae8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 004a7ae9 MOV ESP,EBP */
    {   /* 004a7aeb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7aec RET 0x4 */
}
__attribute__((noinline)) void fn_004a7af0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x40u));  /* 004a7af0 MOV EAX,dword ptr [ECX + 0x40] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7af3 RET */
}
__attribute__((noinline)) void fn_004a7b00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xada6b8u);  /* 004a7b00 MOV EAX,dword ptr [0xada6b8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7b05 RET */
}
__attribute__((noinline)) void fn_004a7b10(X86 *RECOMP_CTX c) {
    {   /* 004a7b10 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7b12 PUSH 0x979323 */
        uint32_t v_ = 0x979323u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004a7b17 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004a7b1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004a7b1e MOV dword ptr FS:[0x0],ESP */
    {   /* 004a7b25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7b26 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7b27 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a7b28 MOV ESI,ECX */
    {   /* 004a7b2a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 004a7b2b MOV dword ptr [ESP + 0xc],ESI */
    {   /* 004a7b2f CALL 0x4aaf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7b34u);
        recomp_call(c, 0x4aaf10u);
    }
    c->eip = 0x4a7b2fu; recomp_jump(c, 0x4a7b34u); return;
}
__attribute__((noinline)) void fn_004a7b34(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x24u);  /* 004a7b34 LEA EDI,dword ptr [ESI + 0x24] */
    c->r[1] = c->r[7];  /* 004a7b37 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 004a7b39 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 004a7b41 CALL 0x466660 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7b46u);
        recomp_call(c, 0x466660u);
    }
    c->eip = 0x4a7b41u; recomp_jump(c, 0x4a7b46u); return;
}
__attribute__((noinline)) void fn_004a7b46(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[6] + 0x34u);  /* 004a7b46 LEA EBX,dword ptr [ESI + 0x34] */
    c->r[1] = c->r[3];  /* 004a7b49 MOV ECX,EBX */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x1u));  /* 004a7b4b MOV byte ptr [ESP + 0x18],0x1 */
    {   /* 004a7b50 CALL 0x468750 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7b55u);
        recomp_call(c, 0x468750u);
    }
    c->eip = 0x4a7b50u; recomp_jump(c, 0x4a7b55u); return;
}
__attribute__((noinline)) void fn_004a7b55(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a7b55 MOV ECX,ESI */
    wr32(c->r[6], (uint32_t)(0x9fea8cu));  /* 004a7b57 MOV dword ptr [ESI],0x9fea8c */
    wr32(c->r[7], (uint32_t)(0x9fea70u));  /* 004a7b5d MOV dword ptr [EDI],0x9fea70 */
    wr32(c->r[3], (uint32_t)(0x9fea5cu));  /* 004a7b63 MOV dword ptr [EBX],0x9fea5c */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x25u));  /* 004a7b69 MOV byte ptr [ESI + 0x4],0x25 */
    wr32((c->r[6] + 0x40u), (uint32_t)(0x0u));  /* 004a7b6d MOV dword ptr [ESI + 0x40],0x0 */
    {   /* 004a7b74 CALL 0x465810 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7b79u);
        recomp_call(c, 0x465810u);
    }
    c->eip = 0x4a7b74u; recomp_jump(c, 0x4a7b79u); return;
}
__attribute__((noinline)) void fn_004a7b79(X86 *RECOMP_CTX c) {
    {   /* 004a7b79 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a7b7b MOV ECX,ESI */
    {   /* 004a7b7d CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7b82u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4a7b7du; recomp_jump(c, 0x4a7b82u); return;
}
__attribute__((noinline)) void fn_004a7b82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004a7b82 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004a7b86 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 004a7b87 MOV EAX,ESI */
    {   /* 004a7b89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a7b8a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a7b8b MOV dword ptr FS:[0x0],ECX */
    {   /* 004a7b92 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7b95 RET */
}
__attribute__((noinline)) void fn_004a7ba0(X86 *RECOMP_CTX c) {
    {   /* 004a7ba0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a7ba1 MOV ESI,ECX */
    {   /* 004a7ba3 CALL 0x4a78a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7ba8u);
        recomp_call(c, 0x4a78a0u);
    }
    c->eip = 0x4a7ba3u; recomp_jump(c, 0x4a7ba8u); return;
}
__attribute__((noinline)) void fn_004a7ba8(X86 *RECOMP_CTX c) {
    {   /* 004a7ba8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7badu; recomp_jump(c, 0x4a7bb8u); return; }  /* 004a7bad JE 0x4a7bb8 */
    c->eip = 0x4a7badu; recomp_jump(c, 0x4a7bafu); return;
}
__attribute__((noinline)) void fn_004a7baf(X86 *RECOMP_CTX c) {
    {   /* 004a7baf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7bb0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7bb5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4a7bb0u; recomp_jump(c, 0x4a7bb5u); return;
}
__attribute__((noinline)) void fn_004a7bb5(X86 *RECOMP_CTX c) {
    {   /* 004a7bb5 ADD ESP,0x4 */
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
    c->eip = 0x4a7bb5u; recomp_jump(c, 0x4a7bb8u); return;
}
__attribute__((noinline)) void fn_004a7bb8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004a7bb8 MOV EAX,ESI */
    {   /* 004a7bba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7bbb RET 0x4 */
}
__attribute__((noinline)) void fn_004a7bc0(X86 *RECOMP_CTX c) {
    {   /* 004a7bc0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 004a7bc1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 004a7bc5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7bc6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7bc7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7bc9 PUSH 0xab38e0 */
        uint32_t v_ = 0xab38e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7bce PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7bd3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7bd5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004a7bd6 MOV EDI,ECX */
    {   /* 004a7bd8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7bddu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a7bd8u; recomp_jump(c, 0x4a7bddu); return;
}
__attribute__((noinline)) void fn_004a7bdd(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004a7bdd MOV ESI,EAX */
    {   /* 004a7bdf ADD ESP,0x14 */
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
    {   /* 004a7be2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7be4u; recomp_jump(c, 0x4a7bf4u); return; }  /* 004a7be4 JE 0x4a7bf4 */
    c->eip = 0x4a7be4u; recomp_jump(c, 0x4a7be6u); return;
}
__attribute__((noinline)) void fn_004a7be6(X86 *RECOMP_CTX c) {
    {   /* 004a7be6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a7be7 MOV ECX,EDI */
    {   /* 004a7be9 CALL 0x464d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7beeu);
        recomp_call(c, 0x464d10u);
    }
    c->eip = 0x4a7be9u; recomp_jump(c, 0x4a7beeu); return;
}
__attribute__((noinline)) void fn_004a7bee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 004a7bee MOV EAX,dword ptr [ESI + 0x40] */
    wr32((c->r[7] + 0x40u), (uint32_t)(c->r[0]));  /* 004a7bf1 MOV dword ptr [EDI + 0x40],EAX */
    c->eip = 0x4a7bf1u; recomp_jump(c, 0x4a7bf4u); return;
}
__attribute__((noinline)) void fn_004a7bf4(X86 *RECOMP_CTX c) {
    {   /* 004a7bf4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a7bf5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a7bf6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7bf7 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7c00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004a7c00 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004a7c04 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c05 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c06 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c08 PUSH 0xab38e0 */
        uint32_t v_ = 0xab38e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c0d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c14 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004a7c15 MOV EDI,ECX */
    {   /* 004a7c17 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7c1cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a7c17u; recomp_jump(c, 0x4a7c1cu); return;
}
__attribute__((noinline)) void fn_004a7c1c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004a7c1c MOV ESI,EAX */
    {   /* 004a7c1e ADD ESP,0x14 */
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
    {   /* 004a7c21 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7c23u; recomp_jump(c, 0x4a7c2cu); return; }  /* 004a7c23 JNE 0x4a7c2c */
    c->eip = 0x4a7c23u; recomp_jump(c, 0x4a7c25u); return;
}
__attribute__((noinline)) void fn_004a7c25(X86 *RECOMP_CTX c) {
    {   /* 004a7c25 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004a7c26 MOV AL,0x1 */
    {   /* 004a7c28 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7c29 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7c2c(X86 *RECOMP_CTX c) {
    {   /* 004a7c2c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a7c2d MOV ECX,EDI */
    {   /* 004a7c2f CALL 0x464dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7c34u);
        recomp_call(c, 0x464dc0u);
    }
    c->eip = 0x4a7c2fu; recomp_jump(c, 0x4a7c34u); return;
}
__attribute__((noinline)) void fn_004a7c34(X86 *RECOMP_CTX c) {
    {   /* 004a7c34 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7c36u; recomp_jump(c, 0x4a7c25u); return; }  /* 004a7c36 JNE 0x4a7c25 */
    c->eip = 0x4a7c36u; recomp_jump(c, 0x4a7c38u); return;
}
__attribute__((noinline)) void fn_004a7c38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 004a7c38 MOV EAX,dword ptr [ESI + 0x40] */
    c->r[1] = rd32((c->r[7] + 0x40u));  /* 004a7c3b MOV ECX,dword ptr [EDI + 0x40] */
    {   /* 004a7c3e CMP ECX,EAX */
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
    {   /* 004a7c40 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004a7c41 SETNE AL */
    {   /* 004a7c44 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a7c45 RET 0x4 */
}
__attribute__((noinline)) void fn_004a7c50(X86 *RECOMP_CTX c) {
    {   /* 004a7c50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c51 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a7c52 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004a7c54 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 004a7c57 SHR EAX,0x3 */
    {   /* 004a7c5a TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7c5cu; recomp_jump(c, 0x4a7d66u); return; }  /* 004a7c5c JNE 0x4a7d66 */
    c->eip = 0x4a7c5cu; recomp_jump(c, 0x4a7c62u); return;
}
__attribute__((noinline)) void fn_004a7c62(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 004a7c62 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 004a7c65 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7c67u; recomp_jump(c, 0x4a7cceu); return; }  /* 004a7c67 JE 0x4a7cce */
    c->eip = 0x4a7c67u; recomp_jump(c, 0x4a7c69u); return;
}
__attribute__((noinline)) void fn_004a7c69(X86 *RECOMP_CTX c) {
    {   /* 004a7c69 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 004a7c6b MOV dword ptr [ESP + 0x8],EAX */
    {   /* 004a7c6f CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7c74u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x4a7c6fu; recomp_jump(c, 0x4a7c74u); return;
}
__attribute__((noinline)) void fn_004a7c74(X86 *RECOMP_CTX c) {
    {   /* 004a7c74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 004a7c75 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 004a7c79 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c7a CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7c7fu);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4a7c7au; recomp_jump(c, 0x4a7c7fu); return;
}
__attribute__((noinline)) void fn_004a7c7f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 004a7c7f MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 004a7c83 ADD ESP,0x8 */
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
    {   /* 004a7c86 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c88 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c8d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c94 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c95 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7c9au);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4a7c95u; recomp_jump(c, 0x4a7c9au); return;
}
__attribute__((noinline)) void fn_004a7c9a(X86 *RECOMP_CTX c) {
    {   /* 004a7c9a ADD ESP,0x4 */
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
    {   /* 004a7c9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7c9e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7ca3u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a7c9eu; recomp_jump(c, 0x4a7ca3u); return;
}
__attribute__((noinline)) void fn_004a7ca3(X86 *RECOMP_CTX c) {
    {   /* 004a7ca3 ADD ESP,0x14 */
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
    {   /* 004a7ca6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 004a7ca8 MOV dword ptr [ESI + 0x40],EAX */
    if (!c->eflags_zf) { c->eip = 0x4a7cabu; recomp_jump(c, 0x4a7cceu); return; }  /* 004a7cab JNE 0x4a7cce */
    c->eip = 0x4a7cabu; recomp_jump(c, 0x4a7cadu); return;
}
__attribute__((noinline)) void fn_004a7cad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004a7cad MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 004a7cb0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 004a7cb1 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004a7cb3 MOV ECX,ESI */
    {   /* 004a7cb5 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7cbbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7cb5u; recomp_jump(c, 0x4a7cbbu); return;
}
__attribute__((noinline)) void fn_004a7cbb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 004a7cbb MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 004a7cbf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7cc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7cc1 PUSH 0x9fec30 */
        uint32_t v_ = 0x9fec30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7cc6 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7ccbu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4a7cc6u; recomp_jump(c, 0x4a7ccbu); return;
}
__attribute__((noinline)) void fn_004a7ccb(X86 *RECOMP_CTX c) {
    {   /* 004a7ccb ADD ESP,0x10 */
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
    c->eip = 0x4a7ccbu; recomp_jump(c, 0x4a7cceu); return;
}
__attribute__((noinline)) void fn_004a7cce(X86 *RECOMP_CTX c) {
    {   /* 004a7cce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7ccf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 004a7cd0 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 004a7cd3 CALL 0x466b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7cd8u);
        recomp_call(c, 0x466b20u);
    }
    c->eip = 0x4a7cd3u; recomp_jump(c, 0x4a7cd8u); return;
}
__attribute__((noinline)) void fn_004a7cd8(X86 *RECOMP_CTX c) {
    {   /* 004a7cd8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x34u);  /* 004a7cd9 LEA ECX,dword ptr [ESI + 0x34] */
    {   /* 004a7cdc CALL 0x468670 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7ce1u);
        recomp_call(c, 0x468670u);
    }
    c->eip = 0x4a7cdcu; recomp_jump(c, 0x4a7ce1u); return;
}
__attribute__((noinline)) void fn_004a7ce1(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x28u);  /* 004a7ce1 LEA EDI,dword ptr [ESI + 0x28] */
    {   /* 004a7ce4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7ce6u; recomp_jump(c, 0x4a7d5cu); return; }  /* 004a7ce6 JE 0x4a7d5c */
    c->eip = 0x4a7ce6u; recomp_jump(c, 0x4a7ce8u); return;
}
__attribute__((noinline)) void fn_004a7ce8(X86 *RECOMP_CTX c) {
    {   /* 004a7ce8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 004a7ce9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x4a7ce9u; recomp_jump(c, 0x4a7cf0u); return;
}
__attribute__((noinline)) void fn_004a7cf0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 004a7cf0 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 004a7cf3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7cf5u; recomp_jump(c, 0x4a7cfcu); return; }  /* 004a7cf5 JNE 0x4a7cfc */
    c->eip = 0x4a7cf5u; recomp_jump(c, 0x4a7cf7u); return;
}
__attribute__((noinline)) void fn_004a7cf7(X86 *RECOMP_CTX c) {
    {   /* 004a7cf7 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4a7cfau; recomp_jump(c, 0x4a7d5bu); return; }  /* 004a7cfa JE 0x4a7d5b */
    c->eip = 0x4a7cfau; recomp_jump(c, 0x4a7cfcu); return;
}
__attribute__((noinline)) void fn_004a7cfc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004a7cfc MOV EAX,dword ptr [EDI] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004a7cfe MOV EDX,dword ptr [EAX + 0x4] */
    {   /* 004a7d01 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7d03 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7d08 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7d0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7d0f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7d10 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7d15u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a7d10u; recomp_jump(c, 0x4a7d15u); return;
}
__attribute__((noinline)) void fn_004a7d15(X86 *RECOMP_CTX c) {
    {   /* 004a7d15 ADD ESP,0x14 */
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
    {   /* 004a7d18 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7d1au; recomp_jump(c, 0x4a7d54u); return; }  /* 004a7d1a JE 0x4a7d54 */
    c->eip = 0x4a7d1au; recomp_jump(c, 0x4a7d1cu); return;
}
__attribute__((noinline)) void fn_004a7d1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 004a7d1c MOV ECX,dword ptr [EAX + 0x28] */
    c->r[1] = shr32_f(c, c->r[1], 0x9u);  /* 004a7d1f SHR ECX,0x9 */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((~(uint8_t)c->r[1]) & 0xffu);  /* 004a7d22 NOT CL */
    {   /* 004a7d24 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7d27u; recomp_jump(c, 0x4a7d54u); return; }  /* 004a7d27 JE 0x4a7d54 */
    c->eip = 0x4a7d27u; recomp_jump(c, 0x4a7d29u); return;
}
__attribute__((noinline)) void fn_004a7d29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004a7d29 MOV ECX,dword ptr [EAX + 0xc] */
    c->r[2] = rd32(c->r[0]);  /* 004a7d2c MOV EDX,dword ptr [EAX] */
    c->r[3] = rd32((c->r[6] + 0xcu));  /* 004a7d2e MOV EBX,dword ptr [ESI + 0xc] */
    {   /* 004a7d31 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004a7d32 MOV ECX,EAX */
    {   /* 004a7d34 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7d3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7d34u; recomp_jump(c, 0x4a7d3au); return;
}
__attribute__((noinline)) void fn_004a7d3a(X86 *RECOMP_CTX c) {
    {   /* 004a7d3a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 004a7d3b MOV EAX,dword ptr [ESI] */
    {   /* 004a7d3d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a7d3e MOV ECX,ESI */
    {   /* 004a7d40 CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7d46u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7d40u; recomp_jump(c, 0x4a7d46u); return;
}
__attribute__((noinline)) void fn_004a7d46(X86 *RECOMP_CTX c) {
    {   /* 004a7d46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7d47 PUSH 0x9febb0 */
        uint32_t v_ = 0x9febb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7d4c CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7d51u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4a7d4cu; recomp_jump(c, 0x4a7d51u); return;
}
__attribute__((noinline)) void fn_004a7d51(X86 *RECOMP_CTX c) {
    {   /* 004a7d51 ADD ESP,0x14 */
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
    c->eip = 0x4a7d51u; recomp_jump(c, 0x4a7d54u); return;
}
__attribute__((noinline)) void fn_004a7d54(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 004a7d54 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 004a7d57 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7d59u; recomp_jump(c, 0x4a7cf0u); return; }  /* 004a7d59 JNE 0x4a7cf0 */
    c->eip = 0x4a7d59u; recomp_jump(c, 0x4a7d5bu); return;
}
__attribute__((noinline)) void fn_004a7d5b(X86 *RECOMP_CTX c) {
    {   /* 004a7d5b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4a7d5bu; recomp_jump(c, 0x4a7d5cu); return;
}
__attribute__((noinline)) void fn_004a7d5c(X86 *RECOMP_CTX c) {
    {   /* 004a7d5c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a7d5e MOV ECX,ESI */
    {   /* 004a7d60 CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7d65u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4a7d60u; recomp_jump(c, 0x4a7d65u); return;
}
__attribute__((noinline)) void fn_004a7d65(X86 *RECOMP_CTX c) {
    {   /* 004a7d65 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4a7d65u; recomp_jump(c, 0x4a7d66u); return;
}
__attribute__((noinline)) void fn_004a7d66(X86 *RECOMP_CTX c) {
    {   /* 004a7d66 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a7d67 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a7d68 RET */
}
__attribute__((noinline)) void fn_004a7d70(X86 *RECOMP_CTX c) {
    {   /* 004a7d70 SUB ESP,0x1c */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 004a7d73 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 004a7d77 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 004a7d7b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7d7c ADD ECX,0x8 */
        uint32_t a_ = c->r[1], b_ = 0x8u;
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
    {   /* 004a7d7f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7d80 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 004a7d82 MOV EBX,ECX */
    {   /* 004a7d84 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 004a7d86 MOV dword ptr [ESP + 0x1c],EBP */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 004a7d8a MOV dword ptr [ESP + 0x20],EBP */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 004a7d8e MOV dword ptr [ESP + 0x28],ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 004a7d92 MOV dword ptr [ESP + 0x10],EBP */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 004a7d96 MOV dword ptr [ESP + 0x14],EBP */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[5]));  /* 004a7d9a MOV dword ptr [ESP + 0x8],EBP */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[5]));  /* 004a7d9e MOV dword ptr [ESP + 0xc],EBP */
    if (c->eflags_zf) { c->eip = 0x4a7da2u; recomp_jump(c, 0x4a807du); return; }  /* 004a7da2 JE 0x4a807d */
    c->eip = 0x4a7da2u; recomp_jump(c, 0x4a7da8u); return;
}
__attribute__((noinline)) void fn_004a7da8(X86 *RECOMP_CTX c) {
    {   /* 004a7da8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7da9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[3];  /* 004a7daa LEA EBX,dword ptr [EBX] */
    c->eip = 0x4a7daau; recomp_jump(c, 0x4a7db0u); return;
}
__attribute__((noinline)) void fn_004a7db0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 004a7db0 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 004a7db3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7db5u; recomp_jump(c, 0x4a7dc0u); return; }  /* 004a7db5 JNE 0x4a7dc0 */
    c->eip = 0x4a7db5u; recomp_jump(c, 0x4a7db7u); return;
}
__attribute__((noinline)) void fn_004a7db7(X86 *RECOMP_CTX c) {
    {   /* 004a7db7 CMP dword ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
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
    if (c->eflags_zf) { c->eip = 0x4a7dbau; recomp_jump(c, 0x4a7eb4u); return; }  /* 004a7dba JE 0x4a7eb4 */
    c->eip = 0x4a7dbau; recomp_jump(c, 0x4a7dc0u); return;
}
__attribute__((noinline)) void fn_004a7dc0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 004a7dc0 MOV ESI,dword ptr [EBX] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004a7dc2 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004a7dc5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7dc7 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7dcc PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7dd1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7dd3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7dd4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7dd9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a7dd4u; recomp_jump(c, 0x4a7dd9u); return;
}
__attribute__((noinline)) void fn_004a7dd9(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004a7dd9 MOV EDI,EAX */
    {   /* 004a7ddb ADD ESP,0x14 */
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
    {   /* 004a7dde TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7de0u; recomp_jump(c, 0x4a7ea5u); return; }  /* 004a7de0 JE 0x4a7ea5 */
    c->eip = 0x4a7de0u; recomp_jump(c, 0x4a7de6u); return;
}
__attribute__((noinline)) void fn_004a7de6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004a7de6 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32(c->r[6]);  /* 004a7dea MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 004a7dec MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 004a7df0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7df2 PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7df7 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7dfc INC EAX */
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
    {   /* 004a7dfd ADD EDX,ECX */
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
    {   /* 004a7dff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7e01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 004a7e02 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 004a7e06 MOV dword ptr [ESP + 0x30],EDX */
    {   /* 004a7e0a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7e0fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a7e0au; recomp_jump(c, 0x4a7e0fu); return;
}
__attribute__((noinline)) void fn_004a7e0f(X86 *RECOMP_CTX c) {
    {   /* 004a7e0f ADD ESP,0x14 */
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
    {   /* 004a7e12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7e14u; recomp_jump(c, 0x4a7ea5u); return; }  /* 004a7e14 JNE 0x4a7ea5 */
    c->eip = 0x4a7e14u; recomp_jump(c, 0x4a7e1au); return;
}
__attribute__((noinline)) void fn_004a7e1a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xacu));  /* 004a7e1a MOV EDX,dword ptr [EDI + 0xac] */
    c->r[1] = (c->r[7] + 0xacu);  /* 004a7e20 LEA ECX,dword ptr [EDI + 0xac] */
    {   /* 004a7e26 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7e29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7e26u; recomp_jump(c, 0x4a7e29u); return;
}
__attribute__((noinline)) void fn_004a7e29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad6f84u);  /* 004a7e29 MOV ECX,dword ptr [0xad6f84] */
    {   /* 004a7e2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7e30 CALL 0x433d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7e35u);
        recomp_call(c, 0x433d70u);
    }
    c->eip = 0x4a7e30u; recomp_jump(c, 0x4a7e35u); return;
}
__attribute__((noinline)) void fn_004a7e35(X86 *RECOMP_CTX c) {
    {   /* 004a7e35 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7e37u; recomp_jump(c, 0x4a7ea5u); return; }  /* 004a7e37 JE 0x4a7ea5 */
    c->eip = 0x4a7e37u; recomp_jump(c, 0x4a7e39u); return;
}
__attribute__((noinline)) void fn_004a7e39(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 004a7e39 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[6]);  /* 004a7e3d MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004a7e3f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004a7e43 INC EDX */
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
    {   /* 004a7e44 ADD ECX,EAX */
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
    {   /* 004a7e46 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004a7e48 MOV dword ptr [ESP + 0x14],EDX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 004a7e4c MOV dword ptr [ESP + 0x18],ECX */
    {   /* 004a7e50 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7e55u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4a7e50u; recomp_jump(c, 0x4a7e55u); return;
}
__attribute__((noinline)) void fn_004a7e55(X86 *RECOMP_CTX c) {
    {   /* 004a7e55 ADD ESP,0x4 */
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
    {   /* 004a7e58 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7e5au; recomp_jump(c, 0x4a7e6du); return; }  /* 004a7e5a JE 0x4a7e6d */
    c->eip = 0x4a7e5au; recomp_jump(c, 0x4a7e5cu); return;
}
__attribute__((noinline)) void fn_004a7e5c(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x1u));  /* 004a7e5c MOV dword ptr [EAX],0x1 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 004a7e62 MOV dword ptr [EAX + 0x4],0x0 */
    c->r[7] = c->r[0];  /* 004a7e69 MOV EDI,EAX */
    c->eip = 0x4a7e6bu; recomp_jump(c, 0x4a7e6fu); return;  /* 004a7e6b JMP 0x4a7e6f */
}
__attribute__((noinline)) void fn_004a7e6d(X86 *RECOMP_CTX c) {
    {   /* 004a7e6d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4a7e6du; recomp_jump(c, 0x4a7e6fu); return;
}
__attribute__((noinline)) void fn_004a7e6f(X86 *RECOMP_CTX c) {
    {   /* 004a7e6f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[6]);  /* 004a7e71 MOV ECX,dword ptr [ESI] */
    wr32(c->r[7], (uint32_t)(c->r[1]));  /* 004a7e73 MOV dword ptr [EDI],ECX */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 004a7e75 MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 004a7e78 MOV dword ptr [EDI + 0x4],EDX */
    if (c->eflags_zf) { c->eip = 0x4a7e7bu; recomp_jump(c, 0x4a7ea3u); return; }  /* 004a7e7b JE 0x4a7ea3 */
    c->eip = 0x4a7e7bu; recomp_jump(c, 0x4a7e7du); return;
}
__attribute__((noinline)) void fn_004a7e7d(X86 *RECOMP_CTX c) {
    {   /* 004a7e7d PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7e7f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7e84u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4a7e7fu; recomp_jump(c, 0x4a7e84u); return;
}
__attribute__((noinline)) void fn_004a7e84(X86 *RECOMP_CTX c) {
    {   /* 004a7e84 ADD ESP,0x4 */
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
    {   /* 004a7e87 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7e89u; recomp_jump(c, 0x4a7e96u); return; }  /* 004a7e89 JE 0x4a7e96 */
    c->eip = 0x4a7e89u; recomp_jump(c, 0x4a7e8bu); return;
}
__attribute__((noinline)) void fn_004a7e8b(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[5]));  /* 004a7e8b MOV dword ptr [EAX],EBP */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 004a7e8d MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x4a7e94u; recomp_jump(c, 0x4a7e98u); return;  /* 004a7e94 JMP 0x4a7e98 */
}
__attribute__((noinline)) void fn_004a7e96(X86 *RECOMP_CTX c) {
    {   /* 004a7e96 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4a7e96u; recomp_jump(c, 0x4a7e98u); return;
}
__attribute__((noinline)) void fn_004a7e98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 004a7e98 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 004a7e9c MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 004a7e9f MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x4a7e9fu; recomp_jump(c, 0x4a7ea3u); return;
}
__attribute__((noinline)) void fn_004a7ea3(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[7];  /* 004a7ea3 MOV EBP,EDI */
    c->eip = 0x4a7ea3u; recomp_jump(c, 0x4a7ea5u); return;
}
__attribute__((noinline)) void fn_004a7ea5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 004a7ea5 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 004a7ea8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 004a7eaa MOV ECX,dword ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x4a7eaeu; recomp_jump(c, 0x4a7db0u); return; }  /* 004a7eae JNE 0x4a7db0 */
    c->eip = 0x4a7eaeu; recomp_jump(c, 0x4a7eb4u); return;
}
__attribute__((noinline)) void fn_004a7eb4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004a7eb4 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 004a7eb8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 004a7eba MOV dword ptr [ESP + 0x24],EBP */
    if (c->eflags_zf) { c->eip = 0x4a7ebeu; recomp_jump(c, 0x4a807bu); return; }  /* 004a7ebe JE 0x4a807b */
    c->eip = 0x4a7ebeu; recomp_jump(c, 0x4a7ec4u); return;
}
__attribute__((noinline)) void fn_004a7ec4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004a7ec4 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004a7ec8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7ecau; recomp_jump(c, 0x4a7fb4u); return; }  /* 004a7eca JNE 0x4a7fb4 */
    c->eip = 0x4a7ecau; recomp_jump(c, 0x4a7ed0u); return;
}
__attribute__((noinline)) void fn_004a7ed0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 004a7ed0 MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 004a7ed4 ADD EBX,0x28 */
        uint32_t a_ = c->r[3], b_ = 0x28u;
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
    if (c->eflags_zf) { c->eip = 0x4a7ed7u; recomp_jump(c, 0x4a807bu); return; }  /* 004a7ed7 JE 0x4a807b */
    c->eip = 0x4a7ed7u; recomp_jump(c, 0x4a7eddu); return;
}
__attribute__((noinline)) void fn_004a7edd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 004a7edd LEA ECX,dword ptr [ECX] */
    c->eip = 0x4a7eddu; recomp_jump(c, 0x4a7ee0u); return;
}
__attribute__((noinline)) void fn_004a7ee0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 004a7ee0 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 004a7ee3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7ee5u; recomp_jump(c, 0x4a7ef0u); return; }  /* 004a7ee5 JNE 0x4a7ef0 */
    c->eip = 0x4a7ee5u; recomp_jump(c, 0x4a7ee7u); return;
}
__attribute__((noinline)) void fn_004a7ee7(X86 *RECOMP_CTX c) {
    {   /* 004a7ee7 CMP dword ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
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
    if (c->eflags_zf) { c->eip = 0x4a7eeau; recomp_jump(c, 0x4a7fa8u); return; }  /* 004a7eea JE 0x4a7fa8 */
    c->eip = 0x4a7eeau; recomp_jump(c, 0x4a7ef0u); return;
}
__attribute__((noinline)) void fn_004a7ef0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 004a7ef0 MOV ESI,dword ptr [EBX] */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 004a7ef2 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 004a7ef5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7ef7 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7efc PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7f01 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7f03 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7f04 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7f09u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a7f04u; recomp_jump(c, 0x4a7f09u); return;
}
__attribute__((noinline)) void fn_004a7f09(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004a7f09 MOV EDI,EAX */
    {   /* 004a7f0b ADD ESP,0x14 */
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
    {   /* 004a7f0e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7f10u; recomp_jump(c, 0x4a7f99u); return; }  /* 004a7f10 JE 0x4a7f99 */
    c->eip = 0x4a7f10u; recomp_jump(c, 0x4a7f16u); return;
}
__attribute__((noinline)) void fn_004a7f16(X86 *RECOMP_CTX c) {
    {   /* 004a7f16 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7f18 PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7f1d PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7f22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7f24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7f25 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7f2au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a7f25u; recomp_jump(c, 0x4a7f2au); return;
}
__attribute__((noinline)) void fn_004a7f2a(X86 *RECOMP_CTX c) {
    {   /* 004a7f2a ADD ESP,0x14 */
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
    {   /* 004a7f2d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7f2fu; recomp_jump(c, 0x4a7f99u); return; }  /* 004a7f2f JNE 0x4a7f99 */
    c->eip = 0x4a7f2fu; recomp_jump(c, 0x4a7f31u); return;
}
__attribute__((noinline)) void fn_004a7f31(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xacu));  /* 004a7f31 MOV EAX,dword ptr [EDI + 0xac] */
    c->r[1] = (c->r[7] + 0xacu);  /* 004a7f37 LEA ECX,dword ptr [EDI + 0xac] */
    {   /* 004a7f3d CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a7f40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a7f3du; recomp_jump(c, 0x4a7f40u); return;
}
__attribute__((noinline)) void fn_004a7f40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad6f84u);  /* 004a7f40 MOV ECX,dword ptr [0xad6f84] */
    {   /* 004a7f46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7f47 CALL 0x433d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7f4cu);
        recomp_call(c, 0x433d70u);
    }
    c->eip = 0x4a7f47u; recomp_jump(c, 0x4a7f4cu); return;
}
__attribute__((noinline)) void fn_004a7f4c(X86 *RECOMP_CTX c) {
    {   /* 004a7f4c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7f4eu; recomp_jump(c, 0x4a7f99u); return; }  /* 004a7f4e JE 0x4a7f99 */
    c->eip = 0x4a7f4eu; recomp_jump(c, 0x4a7f50u); return;
}
__attribute__((noinline)) void fn_004a7f50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004a7f50 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004a7f54 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004a7f58 INC ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 004a7f59 MOV dword ptr [ESP + 0x10],ECX */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 004a7f5d MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 004a7f61 ADD EAX,ECX */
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
    {   /* 004a7f63 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004a7f65 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 004a7f69 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7f6eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4a7f69u; recomp_jump(c, 0x4a7f6eu); return;
}
__attribute__((noinline)) void fn_004a7f6e(X86 *RECOMP_CTX c) {
    {   /* 004a7f6e ADD ESP,0x4 */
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
    {   /* 004a7f71 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7f73u; recomp_jump(c, 0x4a7f84u); return; }  /* 004a7f73 JE 0x4a7f84 */
    c->eip = 0x4a7f73u; recomp_jump(c, 0x4a7f75u); return;
}
__attribute__((noinline)) void fn_004a7f75(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x1u));  /* 004a7f75 MOV dword ptr [EAX],0x1 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 004a7f7b MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x4a7f82u; recomp_jump(c, 0x4a7f86u); return;  /* 004a7f82 JMP 0x4a7f86 */
}
__attribute__((noinline)) void fn_004a7f84(X86 *RECOMP_CTX c) {
    {   /* 004a7f84 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4a7f84u; recomp_jump(c, 0x4a7f86u); return;
}
__attribute__((noinline)) void fn_004a7f86(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 004a7f86 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 004a7f8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 004a7f8b LEA ECX,dword ptr [ESP + 0x28] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 004a7f8f MOV dword ptr [EAX],EDX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 004a7f91 MOV dword ptr [EAX + 0x4],EDI */
    {   /* 004a7f94 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7f99u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x4a7f94u; recomp_jump(c, 0x4a7f99u); return;
}
__attribute__((noinline)) void fn_004a7f99(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 004a7f99 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 004a7f9c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 004a7f9e MOV ECX,dword ptr [ESP + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x4a7fa2u; recomp_jump(c, 0x4a7ee0u); return; }  /* 004a7fa2 JNE 0x4a7ee0 */
    c->eip = 0x4a7fa2u; recomp_jump(c, 0x4a7fa8u); return;
}
__attribute__((noinline)) void fn_004a7fa8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004a7fa8 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004a7fac TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7faeu; recomp_jump(c, 0x4a807bu); return; }  /* 004a7fae JE 0x4a807b */
    c->eip = 0x4a7faeu; recomp_jump(c, 0x4a7fb4u); return;
}
__attribute__((noinline)) void fn_004a7fb4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 004a7fb4 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004a7fb8 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004a7fbc SUB EAX,EDX */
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
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 004a7fbe CDQ */
    {   /* 004a7fbf IDIV ESI */
        idiv32(c, (uint32_t)(c->r[6]), 0x4a7fbfu);
        if (reob_fault) return;
    }
    {   /* 004a7fc1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 004a7fc3 MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x4a7fc5u; recomp_jump(c, 0x4a8015u); return; }  /* 004a7fc5 JE 0x4a8015 */
    c->eip = 0x4a7fc5u; recomp_jump(c, 0x4a7fc7u); return;
}
__attribute__((noinline)) void fn_004a7fc7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 004a7fc7 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 004a7fca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a7fccu; recomp_jump(c, 0x4a7fd3u); return; }  /* 004a7fcc JNE 0x4a7fd3 */
    c->eip = 0x4a7fccu; recomp_jump(c, 0x4a7fceu); return;
}
__attribute__((noinline)) void fn_004a7fce(X86 *RECOMP_CTX c) {
    {   /* 004a7fce CMP dword ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x4a7fd1u; recomp_jump(c, 0x4a8015u); return; }  /* 004a7fd1 JE 0x4a8015 */
    c->eip = 0x4a7fd1u; recomp_jump(c, 0x4a7fd3u); return;
}
__attribute__((noinline)) void fn_004a7fd3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 004a7fd3 MOV ESI,dword ptr [ECX] */
    {   /* 004a7fd5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7fd7u; recomp_jump(c, 0x4a7fedu); return; }  /* 004a7fd7 JE 0x4a7fed */
    c->eip = 0x4a7fd7u; recomp_jump(c, 0x4a7fd9u); return;
}
__attribute__((noinline)) void fn_004a7fd9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a7fd9 MOV ECX,ESI */
    {   /* 004a7fdb CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7fe0u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x4a7fdbu; recomp_jump(c, 0x4a7fe0u); return;
}
__attribute__((noinline)) void fn_004a7fe0(X86 *RECOMP_CTX c) {
    {   /* 004a7fe0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a7fe1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a7fe6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4a7fe1u; recomp_jump(c, 0x4a7fe6u); return;
}
__attribute__((noinline)) void fn_004a7fe6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 004a7fe6 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 004a7fea ADD ESP,0x4 */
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
    c->eip = 0x4a7feau; recomp_jump(c, 0x4a7fedu); return;
}
__attribute__((noinline)) void fn_004a7fed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 004a7fed MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 004a7ff0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a7ff2u; recomp_jump(c, 0x4a800du); return; }  /* 004a7ff2 JE 0x4a800d */
    c->eip = 0x4a7ff2u; recomp_jump(c, 0x4a7ff4u); return;
}
__attribute__((noinline)) void fn_004a7ff4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004a7ff4 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 004a7ff7 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(c->r[0]);  /* 004a7ffa MOV EDX,dword ptr [EAX] */
    {   /* 004a7ffc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 004a7ffd MOV dword ptr [ECX],EDX */
    {   /* 004a7fff CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8004u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4a7fffu; recomp_jump(c, 0x4a8004u); return;
}
__attribute__((noinline)) void fn_004a8004(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 004a8004 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 004a8008 ADD ESP,0x4 */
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
    c->eip = 0x4a800bu; recomp_jump(c, 0x4a7fc7u); return;  /* 004a800b JMP 0x4a7fc7 */
}
__attribute__((noinline)) void fn_004a800d(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0x0u));  /* 004a800d MOV dword ptr [ECX],0x0 */
    c->eip = 0x4a8013u; recomp_jump(c, 0x4a7fc7u); return;  /* 004a8013 JMP 0x4a7fc7 */
}
__attribute__((noinline)) void fn_004a8015(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[4] + 0x24u);  /* 004a8015 LEA EDI,dword ptr [ESP + 0x24] */
    c->r[4] = c->r[4];  /* 004a8019 LEA ESP,dword ptr [ESP] */
    c->eip = 0x4a8019u; recomp_jump(c, 0x4a8020u); return;
}
__attribute__((noinline)) void fn_004a8020(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 004a8020 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 004a8023 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a8025u; recomp_jump(c, 0x4a802cu); return; }  /* 004a8025 JNE 0x4a802c */
    c->eip = 0x4a8025u; recomp_jump(c, 0x4a8027u); return;
}
__attribute__((noinline)) void fn_004a8027(X86 *RECOMP_CTX c) {
    {   /* 004a8027 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4a802au; recomp_jump(c, 0x4a807bu); return; }  /* 004a802a JE 0x4a807b */
    c->eip = 0x4a802au; recomp_jump(c, 0x4a802cu); return;
}
__attribute__((noinline)) void fn_004a802c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 004a802c MOV ESI,dword ptr [EDI] */
    {   /* 004a802e ADD dword ptr [ESI],EBX */
        uint32_t ad_ = c->r[6];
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
    {   /* 004a8030 CMP dword ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x4a8033u; recomp_jump(c, 0x4a8072u); return; }  /* 004a8033 JE 0x4a8072 */
    c->eip = 0x4a8033u; recomp_jump(c, 0x4a8035u); return;
}
__attribute__((noinline)) void fn_004a8035(X86 *RECOMP_CTX c) {
    {   /* 004a8035 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a8037 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a803cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4a8037u; recomp_jump(c, 0x4a803cu); return;
}
__attribute__((noinline)) void fn_004a803c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 004a803c MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 004a8040 ADD ESP,0x4 */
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
    {   /* 004a8043 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a8045u; recomp_jump(c, 0x4a805fu); return; }  /* 004a8045 JE 0x4a805f */
    c->eip = 0x4a8045u; recomp_jump(c, 0x4a8047u); return;
}
__attribute__((noinline)) void fn_004a8047(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004a8047 MOV EDX,dword ptr [ECX] */
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 004a8049 MOV dword ptr [EAX],EDX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 004a804b MOV dword ptr [EAX + 0x4],0x0 */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 004a8052 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 004a8055 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 004a8058 MOV dword ptr [ECX + 0x4],EAX */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 004a805b MOV dword ptr [ECX],ESI */
    c->eip = 0x4a805du; recomp_jump(c, 0x4a8074u); return;  /* 004a805d JMP 0x4a8074 */
}
__attribute__((noinline)) void fn_004a805f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 004a805f MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 004a8062 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 004a8064 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 004a8067 MOV dword ptr [ECX + 0x4],EAX */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 004a806a MOV dword ptr [ECX],ESI */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 004a806c MOV ECX,dword ptr [ESP + 0x30] */
    c->eip = 0x4a8070u; recomp_jump(c, 0x4a8074u); return;  /* 004a8070 JMP 0x4a8074 */
}
__attribute__((noinline)) void fn_004a8072(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 004a8072 MOV dword ptr [ECX],ESI */
    c->eip = 0x4a8072u; recomp_jump(c, 0x4a8074u); return;
}
__attribute__((noinline)) void fn_004a8074(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 004a8074 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 004a8077 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a8079u; recomp_jump(c, 0x4a8020u); return; }  /* 004a8079 JNE 0x4a8020 */
    c->eip = 0x4a8079u; recomp_jump(c, 0x4a807bu); return;
}
__attribute__((noinline)) void fn_004a807b(X86 *RECOMP_CTX c) {
    {   /* 004a807b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a807c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4a807cu; recomp_jump(c, 0x4a807du); return;
}
__attribute__((noinline)) void fn_004a807d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 004a807d LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 004a8081 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8086u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4a8081u; recomp_jump(c, 0x4a8086u); return;
}
__attribute__((noinline)) void fn_004a8086(X86 *RECOMP_CTX c) {
    {   /* 004a8086 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004a8087 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004a8088 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a808b RET 0x4 */
}
__attribute__((noinline)) void fn_004a8090(X86 *RECOMP_CTX c) {
    {   /* 004a8090 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a8092 PUSH 0x979343 */
        uint32_t v_ = 0x979343u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004a8097 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004a809d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004a809e MOV dword ptr FS:[0x0],ESP */
    {   /* 004a80a5 SUB ESP,0x1c */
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
    {   /* 004a80a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a80a9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a80aa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004a80ab MOV EBX,ECX */
    {   /* 004a80ad PUSH 0x280 */
        uint32_t v_ = 0x280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 004a80b2 MOV dword ptr [ESP + 0x18],EBX */
    {   /* 004a80b6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a80bbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4a80b6u; recomp_jump(c, 0x4a80bbu); return;
}
__attribute__((noinline)) void fn_004a80bb(X86 *RECOMP_CTX c) {
    {   /* 004a80bb ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004a80be MOV dword ptr [ESP + 0x10],EAX */
    {   /* 004a80c2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004a80c4 CMP EAX,ECX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 004a80c6 MOV dword ptr [ESP + 0x30],ECX */
    if (c->eflags_zf) { c->eip = 0x4a80cau; recomp_jump(c, 0x4a80dcu); return; }  /* 004a80ca JE 0x4a80dc */
    c->eip = 0x4a80cau; recomp_jump(c, 0x4a80ccu); return;
}
__attribute__((noinline)) void fn_004a80cc(X86 *RECOMP_CTX c) {
    {   /* 004a80cc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004a80cd MOV ECX,EAX */
    {   /* 004a80cf CALL 0x702600 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a80d4u);
        recomp_call(c, 0x702600u);
    }
    c->eip = 0x4a80cfu; recomp_jump(c, 0x4a80d4u); return;
}
__attribute__((noinline)) void fn_004a80d4(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004a80d4 MOV EBP,EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[5]));  /* 004a80d6 MOV dword ptr [ESP + 0xc],EBP */
    c->eip = 0x4a80dau; recomp_jump(c, 0x4a80e2u); return;  /* 004a80da JMP 0x4a80e2 */
}
__attribute__((noinline)) void fn_004a80dc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 004a80dc MOV dword ptr [ESP + 0xc],ECX */
    c->r[5] = c->r[1];  /* 004a80e0 MOV EBP,ECX */
    c->eip = 0x4a80e0u; recomp_jump(c, 0x4a80e2u); return;
}
__attribute__((noinline)) void fn_004a80e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 004a80e2 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 004a80e4 MOV ECX,EBX */
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 004a80e6 MOV dword ptr [ESP + 0x30],0xffffffff */
    {   /* 004a80ee CALL dword ptr [EAX + 0xd4] */
        uint32_t t_ = rd32((c->r[0] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a80f4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a80eeu; recomp_jump(c, 0x4a80f4u); return;
}
__attribute__((noinline)) void fn_004a80f4(X86 *RECOMP_CTX c) {
    {   /* 004a80f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004a80f5 MOV ECX,EBP */
    {   /* 004a80f7 CALL 0x6f14d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a80fcu);
        recomp_call(c, 0x6f14d0u);
    }
    c->eip = 0x4a80f7u; recomp_jump(c, 0x4a80fcu); return;
}
__attribute__((noinline)) void fn_004a80fc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 004a80fc MOV EDI,dword ptr [ESP + 0x38] */
    c->r[1] = c->r[7];  /* 004a8100 MOV ECX,EDI */
    {   /* 004a8102 CALL 0x4ce1d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8107u);
        recomp_call(c, 0x4ce1d0u);
    }
    c->eip = 0x4a8102u; recomp_jump(c, 0x4a8107u); return;
}
__attribute__((noinline)) void fn_004a8107(X86 *RECOMP_CTX c) {
    {   /* 004a8107 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a8109u; recomp_jump(c, 0x4a82c2u); return; }  /* 004a8109 JNE 0x4a82c2 */
    c->eip = 0x4a8109u; recomp_jump(c, 0x4a810fu); return;
}
__attribute__((noinline)) void fn_004a810f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 004a810f MOV ECX,dword ptr [EDI + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0xdu);  /* 004a8112 SHR ECX,0xd */
    {   /* 004a8115 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a8118u; recomp_jump(c, 0x4a82c2u); return; }  /* 004a8118 JNE 0x4a82c2 */
    c->eip = 0x4a8118u; recomp_jump(c, 0x4a811eu); return;
}
__attribute__((noinline)) void fn_004a811e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004a811e MOV ECX,dword ptr [0xad7800] */
    {   /* 004a8124 CALL 0x4529a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8129u);
        recomp_call(c, 0x4529a0u);
    }
    c->eip = 0x4a8124u; recomp_jump(c, 0x4a8129u); return;
}
__attribute__((noinline)) void fn_004a8129(X86 *RECOMP_CTX c) {
    {   /* 004a8129 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a812bu; recomp_jump(c, 0x4a82c2u); return; }  /* 004a812b JNE 0x4a82c2 */
    c->eip = 0x4a812bu; recomp_jump(c, 0x4a8131u); return;
}
__attribute__((noinline)) void fn_004a8131(X86 *RECOMP_CTX c) {
    {   /* 004a8131 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 004a8132 LEA ECX,dword ptr [ESP + 0x1c] */
    wr8((c->r[4] + 0x14u), (uint8_t)((uint8_t)c->r[0]));  /* 004a8136 MOV byte ptr [ESP + 0x14],AL */
    {   /* 004a813a CALL 0x4632c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a813fu);
        recomp_call(c, 0x4632c0u);
    }
    c->eip = 0x4a813au; recomp_jump(c, 0x4a813fu); return;
}
__attribute__((noinline)) void fn_004a813f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x44u);  /* 004a813f LEA ECX,dword ptr [EDI + 0x44] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x1u));  /* 004a8142 MOV dword ptr [ESP + 0x34],0x1 */
    {   /* 004a814a CALL 0x41eed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a814fu);
        recomp_call(c, 0x41eed0u);
    }
    c->eip = 0x4a814au; recomp_jump(c, 0x4a814fu); return;
}
__attribute__((noinline)) void fn_004a814f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004a814f MOV ECX,dword ptr [0xad51d4] */
    c->r[6] = c->r[0];  /* 004a8155 MOV ESI,EAX */
    {   /* 004a8157 CALL 0x5d6bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a815cu);
        recomp_call(c, 0x5d6bc0u);
    }
    c->eip = 0x4a8157u; recomp_jump(c, 0x4a815cu); return;
}
__attribute__((noinline)) void fn_004a815c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 004a815c MOVZX EAX,AX */
    {   /* 004a815f ADD EAX,ESI */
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
    {   /* 004a8161 CMP EAX,0x1 */
        uint32_t a_ = c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4a8164u; recomp_jump(c, 0x4a816bu); return; }  /* 004a8164 JGE 0x4a816b */
    c->eip = 0x4a8164u; recomp_jump(c, 0x4a8166u); return;
}
__attribute__((noinline)) void fn_004a8166(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 004a8166 MOV EAX,0x1 */
    c->eip = 0x4a8166u; recomp_jump(c, 0x4a816bu); return;
}
__attribute__((noinline)) void fn_004a816b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 004a816b LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 004a816f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a8170 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a8172 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x24u);  /* 004a8173 LEA ECX,dword ptr [EBX + 0x24] */
    {   /* 004a8176 CALL 0x4668a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a817bu);
        recomp_call(c, 0x4668a0u);
    }
    c->eip = 0x4a8176u; recomp_jump(c, 0x4a817bu); return;
}
__attribute__((noinline)) void fn_004a817b(X86 *RECOMP_CTX c) {
    {   /* 004a817b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 004a817d MOV ECX,0xaae940 */
    {   /* 004a8182 CALL 0x401500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8187u);
        recomp_call(c, 0x401500u);
    }
    c->eip = 0x4a8182u; recomp_jump(c, 0x4a8187u); return;
}
__attribute__((noinline)) void fn_004a8187(X86 *RECOMP_CTX c) {
    {   /* 004a8187 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a8189u; recomp_jump(c, 0x4a8197u); return; }  /* 004a8189 JE 0x4a8197 */
    c->eip = 0x4a8189u; recomp_jump(c, 0x4a818bu); return;
}
__attribute__((noinline)) void fn_004a818b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 004a818b LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 004a818f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004a8190 MOV ECX,EBX */
    {   /* 004a8192 CALL 0x4a7d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8197u);
        recomp_call(c, 0x4a7d70u);
    }
    c->eip = 0x4a8192u; recomp_jump(c, 0x4a8197u); return;
}
__attribute__((noinline)) void fn_004a8197(X86 *RECOMP_CTX c) {
    {   /* 004a8197 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 004a8199 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 004a819d CALL 0x463ad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a81a2u);
        recomp_call(c, 0x463ad0u);
    }
    c->eip = 0x4a819du; recomp_jump(c, 0x4a81a2u); return;
}
__attribute__((noinline)) void fn_004a81a2(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004a81a2 MOV ESI,EAX */
    {   /* 004a81a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 004a81a5 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 004a81a9 CALL 0x463b00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a81aeu);
        recomp_call(c, 0x463b00u);
    }
    c->eip = 0x4a81a9u; recomp_jump(c, 0x4a81aeu); return;
}
__attribute__((noinline)) void fn_004a81ae(X86 *RECOMP_CTX c) {
    {   /* 004a81ae TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 004a81b0 MOV EBX,EAX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 004a81b2 MOV dword ptr [ESP + 0x3c],0x0 */
    if (c->eflags_zf) { c->eip = 0x4a81bau; recomp_jump(c, 0x4a82a4u); return; }  /* 004a81ba JE 0x4a82a4 */
    c->eip = 0x4a81bau; recomp_jump(c, 0x4a81c0u); return;
}
__attribute__((noinline)) void fn_004a81c0(X86 *RECOMP_CTX c) {
    {   /* 004a81c0 TEST BX,BX */
        uint32_t r_ = ((uint16_t)c->r[3] & (uint16_t)c->r[3]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a81c3u; recomp_jump(c, 0x4a82a4u); return; }  /* 004a81c3 JE 0x4a82a4 */
    c->eip = 0x4a81c3u; recomp_jump(c, 0x4a81c9u); return;
}
__attribute__((noinline)) void fn_004a81c9(X86 *RECOMP_CTX c) {
    {   /* 004a81c9 CMP dword ptr [ESP + 0x3c],-0x1 */
        uint32_t ad_ = (c->r[4] + 0x3cu);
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4a81ceu; recomp_jump(c, 0x4a82a4u); return; }  /* 004a81ce JA 0x4a82a4 */
    c->eip = 0x4a81ceu; recomp_jump(c, 0x4a81d4u); return;
}
__attribute__((noinline)) void fn_004a81d4(X86 *RECOMP_CTX c) {
    {   /* 004a81d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a81d6 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a81db PUSH 0xaaf944 */
        uint32_t v_ = 0xaaf944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a81e0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a81e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a81e3 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4a81e8u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4a81e3u; recomp_jump(c, 0x4a81e8u); return;
}
__attribute__((noinline)) void fn_004a81e8(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004a81e8 MOV EBP,EAX */
    {   /* 004a81ea ADD ESP,0x14 */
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
    {   /* 004a81ed TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a81efu; recomp_jump(c, 0x4a8274u); return; }  /* 004a81ef JE 0x4a8274 */
    c->eip = 0x4a81efu; recomp_jump(c, 0x4a81f5u); return;
}
__attribute__((noinline)) void fn_004a81f5(X86 *RECOMP_CTX c) {
    {   /* 004a81f5 TEST BX,BX */
        uint32_t r_ = ((uint16_t)c->r[3] & (uint16_t)c->r[3]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4a81f8u; recomp_jump(c, 0x4a8274u); return; }  /* 004a81f8 JBE 0x4a8274 */
    c->eip = 0x4a81f8u; recomp_jump(c, 0x4a81fau); return;
}
__attribute__((noinline)) void fn_004a81fa(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[3]);  /* 004a81fa MOVZX EBX,BX */
    c->r[1] = c->r[1];  /* 004a81fd LEA ECX,dword ptr [ECX] */
    c->eip = 0x4a81fdu; recomp_jump(c, 0x4a8200u); return;
}
__attribute__((noinline)) void fn_004a8200(X86 *RECOMP_CTX c) {
    {   /* 004a8200 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a8202 MOV ECX,EDI */
    {   /* 004a8204 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8209u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x4a8204u; recomp_jump(c, 0x4a8209u); return;
}
__attribute__((noinline)) void fn_004a8209(X86 *RECOMP_CTX c) {
    {   /* 004a8209 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a820a MOV ECX,EDI */
    {   /* 004a820c CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8211u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4a820cu; recomp_jump(c, 0x4a8211u); return;
}
__attribute__((noinline)) void fn_004a8211(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004a8211 MOV EDX,dword ptr [EDI] */
    {   /* 004a8213 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[7] + 0x20u);  /* 004a8214 LEA EAX,dword ptr [EDI + 0x20] */
    {   /* 004a8217 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a8218 MOV ECX,EDI */
    {   /* 004a821a CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a8220u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a821au; recomp_jump(c, 0x4a8220u); return;
}
__attribute__((noinline)) void fn_004a8220(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 004a8220 MOV ECX,dword ptr [0xad76b4] */
    {   /* 004a8226 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a8227 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a8228 CALL 0x4440b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a822du);
        recomp_call(c, 0x4440b0u);
    }
    c->eip = 0x4a8228u; recomp_jump(c, 0x4a822du); return;
}
__attribute__((noinline)) void fn_004a822d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004a822d MOV ESI,EAX */
    {   /* 004a822f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a8231u; recomp_jump(c, 0x4a8271u); return; }  /* 004a8231 JE 0x4a8271 */
    c->eip = 0x4a8231u; recomp_jump(c, 0x4a8233u); return;
}
__attribute__((noinline)) void fn_004a8233(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004a8233 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004a8235 MOV ECX,EDI */
    {   /* 004a8237 CALL dword ptr [EAX + 0xec] */
        uint32_t t_ = rd32((c->r[0] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x4a823du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a8237u; recomp_jump(c, 0x4a823du); return;
}
__attribute__((noinline)) void fn_004a823d(X86 *RECOMP_CTX c) {
    {   /* 004a823d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a823e MOV ECX,ESI */
    {   /* 004a8240 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004a8243 CALL 0x4d1030 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8248u);
        recomp_call(c, 0x4d1030u);
    }
    c->eip = 0x4a8243u; recomp_jump(c, 0x4a8248u); return;
}
__attribute__((noinline)) void fn_004a8248(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 004a8248 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[1] + 0x40u));  /* 004a824c MOV EAX,dword ptr [ECX + 0x40] */
    c->r[2] = rd32(c->r[6]);  /* 004a824f MOV EDX,dword ptr [ESI] */
    {   /* 004a8251 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a8252 MOV ECX,ESI */
    {   /* 004a8254 CALL dword ptr [EDX + 0x12c] */
        uint32_t t_ = rd32((c->r[2] + 0x12cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4a825au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a8254u; recomp_jump(c, 0x4a825au); return;
}
__attribute__((noinline)) void fn_004a825a(X86 *RECOMP_CTX c) {
    {   /* 004a825a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a825c MOV ECX,ESI */
    {   /* 004a825e CALL 0x4ce210 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8263u);
        recomp_call(c, 0x4ce210u);
    }
    c->eip = 0x4a825eu; recomp_jump(c, 0x4a8263u); return;
}
__attribute__((noinline)) void fn_004a8263(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 004a8263 MOV EAX,dword ptr [ESP + 0x3c] */
    {   /* 004a8267 INC EAX */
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
    wr8((c->r[4] + 0x14u), (uint8_t)(0x1u));  /* 004a8268 MOV byte ptr [ESP + 0x14],0x1 */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 004a826d MOV dword ptr [ESP + 0x3c],EAX */
    c->eip = 0x4a826du; recomp_jump(c, 0x4a8271u); return;
}
__attribute__((noinline)) void fn_004a8271(X86 *RECOMP_CTX c) {
    {   /* 004a8271 DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4a8272u; recomp_jump(c, 0x4a8200u); return; }  /* 004a8272 JNE 0x4a8200 */
    c->eip = 0x4a8272u; recomp_jump(c, 0x4a8274u); return;
}
__attribute__((noinline)) void fn_004a8274(X86 *RECOMP_CTX c) {
    {   /* 004a8274 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 004a8276 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 004a827a CALL 0x463320 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a827fu);
        recomp_call(c, 0x463320u);
    }
    c->eip = 0x4a827au; recomp_jump(c, 0x4a827fu); return;
}
__attribute__((noinline)) void fn_004a827f(X86 *RECOMP_CTX c) {
    {   /* 004a827f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 004a8281 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 004a8285 CALL 0x463ad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a828au);
        recomp_call(c, 0x463ad0u);
    }
    c->eip = 0x4a8285u; recomp_jump(c, 0x4a828au); return;
}
__attribute__((noinline)) void fn_004a828a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004a828a MOV ESI,EAX */
    {   /* 004a828c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 004a828d LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 004a8291 CALL 0x463b00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8296u);
        recomp_call(c, 0x463b00u);
    }
    c->eip = 0x4a8291u; recomp_jump(c, 0x4a8296u); return;
}
__attribute__((noinline)) void fn_004a8296(X86 *RECOMP_CTX c) {
    {   /* 004a8296 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 004a8298 MOV EBP,dword ptr [ESP + 0x10] */
    c->r[3] = c->r[0];  /* 004a829c MOV EBX,EAX */
    if (!c->eflags_zf) { c->eip = 0x4a829eu; recomp_jump(c, 0x4a81c0u); return; }  /* 004a829e JNE 0x4a81c0 */
    c->eip = 0x4a829eu; recomp_jump(c, 0x4a82a4u); return;
}
__attribute__((noinline)) void fn_004a82a4(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 004a82a4 LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 004a82a8 MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 004a82b0 CALL 0x463be0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a82b5u);
        recomp_call(c, 0x463be0u);
    }
    c->eip = 0x4a82b0u; recomp_jump(c, 0x4a82b5u); return;
}
__attribute__((noinline)) void fn_004a82b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004a82b5 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004a82b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a82ba MOV ECX,EDI */
    {   /* 004a82bc CALL 0x4ce210 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a82c1u);
        recomp_call(c, 0x4ce210u);
    }
    c->eip = 0x4a82bcu; recomp_jump(c, 0x4a82c1u); return;
}
__attribute__((noinline)) void fn_004a82c1(X86 *RECOMP_CTX c) {
    {   /* 004a82c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4a82c1u; recomp_jump(c, 0x4a82c2u); return;
}
__attribute__((noinline)) void fn_004a82c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 004a82c2 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 004a82c6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[5];  /* 004a82c7 MOV EAX,EBP */
    {   /* 004a82c9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004a82ca POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a82cb MOV dword ptr FS:[0x0],ECX */
    {   /* 004a82d2 ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a82d5 RET 0x4 */
}
__attribute__((noinline)) void fn_004a82e0(X86 *RECOMP_CTX c) {
    {   /* 004a82e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a82e2 PUSH 0x97937f */
        uint32_t v_ = 0x97937fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004a82e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004a82ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004a82ee MOV dword ptr FS:[0x0],ESP */
    {   /* 004a82f5 SUB ESP,0x8 */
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
    {   /* 004a82f8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004a82f9 MOV ESI,ECX */
    {   /* 004a82fb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x24u);  /* 004a82fc LEA EDI,dword ptr [ESI + 0x24] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 004a82ff MOV dword ptr [ESP + 0xc],ESI */
    wr32(c->r[6], (uint32_t)(0x9fecbcu));  /* 004a8303 MOV dword ptr [ESI],0x9fecbc */
    wr32(c->r[7], (uint32_t)(0x9feca4u));  /* 004a8309 MOV dword ptr [EDI],0x9feca4 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 004a830f MOV dword ptr [ESP + 0x18],0x1 */
    {   /* 004a8317 CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a831cu);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x4a8317u; recomp_jump(c, 0x4a831cu); return;
}
__attribute__((noinline)) void fn_004a831c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004a831c MOV ECX,EDI */
    wr8((c->r[4] + 0x18u), (uint8_t)(0x0u));  /* 004a831e MOV byte ptr [ESP + 0x18],0x0 */
    {   /* 004a8323 CALL 0x4665d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8328u);
        recomp_call(c, 0x4665d0u);
    }
    c->eip = 0x4a8323u; recomp_jump(c, 0x4a8328u); return;
}
__attribute__((noinline)) void fn_004a8328(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a8328 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 004a832a MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 004a8332 CALL 0x4aaa50 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8337u);
        recomp_call(c, 0x4aaa50u);
    }
    c->eip = 0x4a8332u; recomp_jump(c, 0x4a8337u); return;
}
__attribute__((noinline)) void fn_004a8337(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004a8337 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004a833b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a833c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a833d MOV dword ptr FS:[0x0],ECX */
    {   /* 004a8344 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004a8347 RET */
}
__attribute__((noinline)) void fn_004a8350(X86 *RECOMP_CTX c) {
    c->eip = 0x4a8350u; recomp_jump(c, 0x465810u); return;  /* 004a8350 JMP 0x465810 */
}
__attribute__((noinline)) void fn_004a8360(X86 *RECOMP_CTX c) {
    {   /* 004a8360 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004a8361 MOV EBP,ESP */
    {   /* 004a8363 SUB ESP,0x10 */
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
    {   /* 004a8366 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a8367 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a8368 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 004a8369 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[6] = c->r[1];  /* 004a836c MOV ESI,ECX */
    c->r[1] = c->r[7];  /* 004a836e MOV ECX,EDI */
    {   /* 004a8370 CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8375u);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x4a8370u; recomp_jump(c, 0x4a8375u); return;
}
__attribute__((noinline)) void fn_004a8375(X86 *RECOMP_CTX c) {
    {   /* 004a8375 CMP AL,0x2b */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x2bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a8377u; recomp_jump(c, 0x4a8387u); return; }  /* 004a8377 JE 0x4a8387 */
    c->eip = 0x4a8377u; recomp_jump(c, 0x4a8379u); return;
}
__attribute__((noinline)) void fn_004a8379(X86 *RECOMP_CTX c) {
    {   /* 004a8379 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xffffffe4u);  /* 004a837b LEA ESP,dword ptr [EBP + -0x1c] */
    {   /* 004a837e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004a837f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a8380 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 004a8381 MOV ESP,EBP */
    {   /* 004a8383 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004a8384 RET 0x4 */
}
__attribute__((noinline)) void fn_004a8387(X86 *RECOMP_CTX c) {
    {   /* 004a8387 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a8388 MOV ECX,EDI */
    {   /* 004a838a CALL 0x44be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a838fu);
        recomp_call(c, 0x44be60u);
    }
    c->eip = 0x4a838au; recomp_jump(c, 0x4a838fu); return;
}
__attribute__((noinline)) void fn_004a838f(X86 *RECOMP_CTX c) {
    ;  /* 004a838f NOP */
    c->eip = 0x4a838fu; recomp_jump(c, 0x4a8390u); return;
}
__attribute__((noinline)) void fn_004a8390(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004a8390 MOV ECX,EDI */
    {   /* 004a8392 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8397u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4a8392u; recomp_jump(c, 0x4a8397u); return;
}
__attribute__((noinline)) void fn_004a8397(X86 *RECOMP_CTX c) {
    {   /* 004a8397 CMP EAX,0x444c564c */
        uint32_t a_ = c->r[0], b_ = 0x444c564cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4a839cu; recomp_jump(c, 0x4a8447u); return; }  /* 004a839c JG 0x4a8447 */
    c->eip = 0x4a839cu; recomp_jump(c, 0x4a83a2u); return;
}
__attribute__((noinline)) void fn_004a83a2(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4a83a2u; recomp_jump(c, 0x4a840eu); return; }  /* 004a83a2 JE 0x4a840e */
    c->eip = 0x4a83a2u; recomp_jump(c, 0x4a83a4u); return;
}
__attribute__((noinline)) void fn_004a83a4(X86 *RECOMP_CTX c) {
    {   /* 004a83a4 CMP EAX,0x41544144 */
        uint32_t a_ = c->r[0], b_ = 0x41544144u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a83a9u; recomp_jump(c, 0x4a83e6u); return; }  /* 004a83a9 JE 0x4a83e6 */
    c->eip = 0x4a83a9u; recomp_jump(c, 0x4a83abu); return;
}
__attribute__((noinline)) void fn_004a83ab(X86 *RECOMP_CTX c) {
    {   /* 004a83ab CMP EAX,0x44494445 */
        uint32_t a_ = c->r[0], b_ = 0x44494445u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a83b0u; recomp_jump(c, 0x4a8496u); return; }  /* 004a83b0 JNE 0x4a8496 */
    c->eip = 0x4a83b0u; recomp_jump(c, 0x4a83b6u); return;
}
__attribute__((noinline)) void fn_004a83b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x254u));  /* 004a83b6 MOV EAX,dword ptr [EDI + 0x254] */
    {   /* 004a83bc ADD EAX,0x3 */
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
    {   /* 004a83bf AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004a83c2 CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a83c7u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4a83c2u; recomp_jump(c, 0x4a83c7u); return;
}
__attribute__((noinline)) void fn_004a83c7(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[4];  /* 004a83c7 MOV EBX,ESP */
    {   /* 004a83c9 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a83ce PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004a83cf MOV ECX,EDI */
    {   /* 004a83d1 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a83d6u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4a83d1u; recomp_jump(c, 0x4a83d6u); return;
}
__attribute__((noinline)) void fn_004a83d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004a83d6 MOV EAX,dword ptr [ESI] */
    {   /* 004a83d8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a83d9 MOV ECX,ESI */
    {   /* 004a83db CALL dword ptr [EAX + 0xd8] */
        uint32_t t_ = rd32((c->r[0] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4a83e1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4a83dbu; recomp_jump(c, 0x4a83e1u); return;
}
__attribute__((noinline)) void fn_004a83e1(X86 *RECOMP_CTX c) {
    c->eip = 0x4a83e1u; recomp_jump(c, 0x4a8496u); return;  /* 004a83e1 JMP 0x4a8496 */
}
__attribute__((noinline)) void fn_004a83e6(X86 *RECOMP_CTX c) {
    {   /* 004a83e6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xbu);  /* 004a83e8 LEA ECX,dword ptr [EBP + 0xb] */
    {   /* 004a83eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a83ec PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004a83ed MOV ECX,ESI */
    wr8((c->r[5] + 0xbu), (uint8_t)(0x0u));  /* 004a83ef MOV byte ptr [EBP + 0xb],0x0 */
    {   /* 004a83f3 CALL 0x4654c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a83f8u);
        recomp_call(c, 0x4654c0u);
    }
    c->eip = 0x4a83f3u; recomp_jump(c, 0x4a83f8u); return;
}
__attribute__((noinline)) void fn_004a83f8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[5] + 0xbu))) & 0xffu);  /* 004a83f8 MOV CL,byte ptr [EBP + 0xb] */
    {   /* 004a83fb TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004a83fd SETNE DL */
    c->r[1] = (c->r[6] + 0x24u);  /* 004a8400 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 004a8403 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a8404 CALL 0x466630 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a8409u);
        recomp_call(c, 0x466630u);
    }
    c->eip = 0x4a8404u; recomp_jump(c, 0x4a8409u); return;
}
bool unit_004a70be(X86* c, uint32_t va) {
    switch (va) {
    case 0x4a70be: fn_004a70be(c); return true;
    case 0x4a70d0: fn_004a70d0(c); return true;
    case 0x4a70e1: fn_004a70e1(c); return true;
    case 0x4a70f2: fn_004a70f2(c); return true;
    case 0x4a70fe: fn_004a70fe(c); return true;
    case 0x4a7110: fn_004a7110(c); return true;
    case 0x4a7150: fn_004a7150(c); return true;
    case 0x4a7160: fn_004a7160(c); return true;
    case 0x4a716a: fn_004a716a(c); return true;
    case 0x4a7171: fn_004a7171(c); return true;
    case 0x4a7180: fn_004a7180(c); return true;
    case 0x4a7192: fn_004a7192(c); return true;
    case 0x4a7196: fn_004a7196(c); return true;
    case 0x4a71a2: fn_004a71a2(c); return true;
    case 0x4a71c6: fn_004a71c6(c); return true;
    case 0x4a71cf: fn_004a71cf(c); return true;
    case 0x4a71d6: fn_004a71d6(c); return true;
    case 0x4a71de: fn_004a71de(c); return true;
    case 0x4a71e0: fn_004a71e0(c); return true;
    case 0x4a71e7: fn_004a71e7(c); return true;
    case 0x4a71e9: fn_004a71e9(c); return true;
    case 0x4a71f0: fn_004a71f0(c); return true;
    case 0x4a71f7: fn_004a71f7(c); return true;
    case 0x4a71f9: fn_004a71f9(c); return true;
    case 0x4a7207: fn_004a7207(c); return true;
    case 0x4a7209: fn_004a7209(c); return true;
    case 0x4a721a: fn_004a721a(c); return true;
    case 0x4a7229: fn_004a7229(c); return true;
    case 0x4a7234: fn_004a7234(c); return true;
    case 0x4a7236: fn_004a7236(c); return true;
    case 0x4a723d: fn_004a723d(c); return true;
    case 0x4a7244: fn_004a7244(c); return true;
    case 0x4a7248: fn_004a7248(c); return true;
    case 0x4a724d: fn_004a724d(c); return true;
    case 0x4a724f: fn_004a724f(c); return true;
    case 0x4a7256: fn_004a7256(c); return true;
    case 0x4a7259: fn_004a7259(c); return true;
    case 0x4a7260: fn_004a7260(c); return true;
    case 0x4a7264: fn_004a7264(c); return true;
    case 0x4a726b: fn_004a726b(c); return true;
    case 0x4a7273: fn_004a7273(c); return true;
    case 0x4a7280: fn_004a7280(c); return true;
    case 0x4a7288: fn_004a7288(c); return true;
    case 0x4a729f: fn_004a729f(c); return true;
    case 0x4a72ac: fn_004a72ac(c); return true;
    case 0x4a72c0: fn_004a72c0(c); return true;
    case 0x4a72dc: fn_004a72dc(c); return true;
    case 0x4a72e5: fn_004a72e5(c); return true;
    case 0x4a72ed: fn_004a72ed(c); return true;
    case 0x4a72fa: fn_004a72fa(c); return true;
    case 0x4a7300: fn_004a7300(c); return true;
    case 0x4a731c: fn_004a731c(c); return true;
    case 0x4a7325: fn_004a7325(c); return true;
    case 0x4a732c: fn_004a732c(c); return true;
    case 0x4a7334: fn_004a7334(c); return true;
    case 0x4a7338: fn_004a7338(c); return true;
    case 0x4a7343: fn_004a7343(c); return true;
    case 0x4a734f: fn_004a734f(c); return true;
    case 0x4a7353: fn_004a7353(c); return true;
    case 0x4a735b: fn_004a735b(c); return true;
    case 0x4a7365: fn_004a7365(c); return true;
    case 0x4a7371: fn_004a7371(c); return true;
    case 0x4a7375: fn_004a7375(c); return true;
    case 0x4a737f: fn_004a737f(c); return true;
    case 0x4a738b: fn_004a738b(c); return true;
    case 0x4a738f: fn_004a738f(c); return true;
    case 0x4a7399: fn_004a7399(c); return true;
    case 0x4a73a6: fn_004a73a6(c); return true;
    case 0x4a73ab: fn_004a73ab(c); return true;
    case 0x4a73b5: fn_004a73b5(c); return true;
    case 0x4a73c1: fn_004a73c1(c); return true;
    case 0x4a73c5: fn_004a73c5(c); return true;
    case 0x4a73cf: fn_004a73cf(c); return true;
    case 0x4a73dd: fn_004a73dd(c); return true;
    case 0x4a73ee: fn_004a73ee(c); return true;
    case 0x4a73f8: fn_004a73f8(c); return true;
    case 0x4a7406: fn_004a7406(c); return true;
    case 0x4a7417: fn_004a7417(c); return true;
    case 0x4a7421: fn_004a7421(c); return true;
    case 0x4a742f: fn_004a742f(c); return true;
    case 0x4a7440: fn_004a7440(c); return true;
    case 0x4a744a: fn_004a744a(c); return true;
    case 0x4a7458: fn_004a7458(c); return true;
    case 0x4a7469: fn_004a7469(c); return true;
    case 0x4a7473: fn_004a7473(c); return true;
    case 0x4a747f: fn_004a747f(c); return true;
    case 0x4a7487: fn_004a7487(c); return true;
    case 0x4a7491: fn_004a7491(c); return true;
    case 0x4a749d: fn_004a749d(c); return true;
    case 0x4a74a5: fn_004a74a5(c); return true;
    case 0x4a74af: fn_004a74af(c); return true;
    case 0x4a74bb: fn_004a74bb(c); return true;
    case 0x4a74d0: fn_004a74d0(c); return true;
    case 0x4a74f4: fn_004a74f4(c); return true;
    case 0x4a7504: fn_004a7504(c); return true;
    case 0x4a7551: fn_004a7551(c); return true;
    case 0x4a7570: fn_004a7570(c); return true;
    case 0x4a7580: fn_004a7580(c); return true;
    case 0x4a75a0: fn_004a75a0(c); return true;
    case 0x4a75c0: fn_004a75c0(c); return true;
    case 0x4a75d0: fn_004a75d0(c); return true;
    case 0x4a75e0: fn_004a75e0(c); return true;
    case 0x4a75f0: fn_004a75f0(c); return true;
    case 0x4a7600: fn_004a7600(c); return true;
    case 0x4a7610: fn_004a7610(c); return true;
    case 0x4a761b: fn_004a761b(c); return true;
    case 0x4a7623: fn_004a7623(c); return true;
    case 0x4a7630: fn_004a7630(c); return true;
    case 0x4a7640: fn_004a7640(c); return true;
    case 0x4a764b: fn_004a764b(c); return true;
    case 0x4a7653: fn_004a7653(c); return true;
    case 0x4a7660: fn_004a7660(c); return true;
    case 0x4a7670: fn_004a7670(c); return true;
    case 0x4a767b: fn_004a767b(c); return true;
    case 0x4a7683: fn_004a7683(c); return true;
    case 0x4a7690: fn_004a7690(c); return true;
    case 0x4a76a0: fn_004a76a0(c); return true;
    case 0x4a76dc: fn_004a76dc(c); return true;
    case 0x4a76e8: fn_004a76e8(c); return true;
    case 0x4a76f7: fn_004a76f7(c); return true;
    case 0x4a7710: fn_004a7710(c); return true;
    case 0x4a7717: fn_004a7717(c); return true;
    case 0x4a771c: fn_004a771c(c); return true;
    case 0x4a7720: fn_004a7720(c); return true;
    case 0x4a7728: fn_004a7728(c); return true;
    case 0x4a772f: fn_004a772f(c); return true;
    case 0x4a7735: fn_004a7735(c); return true;
    case 0x4a7738: fn_004a7738(c); return true;
    case 0x4a7740: fn_004a7740(c); return true;
    case 0x4a7762: fn_004a7762(c); return true;
    case 0x4a77a7: fn_004a77a7(c); return true;
    case 0x4a77c0: fn_004a77c0(c); return true;
    case 0x4a781a: fn_004a781a(c); return true;
    case 0x4a7829: fn_004a7829(c); return true;
    case 0x4a7840: fn_004a7840(c); return true;
    case 0x4a7850: fn_004a7850(c); return true;
    case 0x4a7860: fn_004a7860(c); return true;
    case 0x4a7870: fn_004a7870(c); return true;
    case 0x4a7880: fn_004a7880(c); return true;
    case 0x4a7888: fn_004a7888(c); return true;
    case 0x4a788f: fn_004a788f(c); return true;
    case 0x4a7895: fn_004a7895(c); return true;
    case 0x4a7898: fn_004a7898(c); return true;
    case 0x4a78a0: fn_004a78a0(c); return true;
    case 0x4a78e3: fn_004a78e3(c); return true;
    case 0x4a78ef: fn_004a78ef(c); return true;
    case 0x4a78fe: fn_004a78fe(c); return true;
    case 0x4a7910: fn_004a7910(c); return true;
    case 0x4a7920: fn_004a7920(c); return true;
    case 0x4a7929: fn_004a7929(c); return true;
    case 0x4a7931: fn_004a7931(c); return true;
    case 0x4a7939: fn_004a7939(c); return true;
    case 0x4a7940: fn_004a7940(c); return true;
    case 0x4a7958: fn_004a7958(c); return true;
    case 0x4a795b: fn_004a795b(c); return true;
    case 0x4a7962: fn_004a7962(c); return true;
    case 0x4a7970: fn_004a7970(c); return true;
    case 0x4a7985: fn_004a7985(c); return true;
    case 0x4a7989: fn_004a7989(c); return true;
    case 0x4a7997: fn_004a7997(c); return true;
    case 0x4a799f: fn_004a799f(c); return true;
    case 0x4a79a0: fn_004a79a0(c); return true;
    case 0x4a79a7: fn_004a79a7(c); return true;
    case 0x4a79b2: fn_004a79b2(c); return true;
    case 0x4a79b8: fn_004a79b8(c); return true;
    case 0x4a79bf: fn_004a79bf(c); return true;
    case 0x4a79c6: fn_004a79c6(c); return true;
    case 0x4a79d1: fn_004a79d1(c); return true;
    case 0x4a79de: fn_004a79de(c); return true;
    case 0x4a79e3: fn_004a79e3(c); return true;
    case 0x4a79f4: fn_004a79f4(c); return true;
    case 0x4a7a00: fn_004a7a00(c); return true;
    case 0x4a7a04: fn_004a7a04(c); return true;
    case 0x4a7a06: fn_004a7a06(c); return true;
    case 0x4a7a0b: fn_004a7a0b(c); return true;
    case 0x4a7a1a: fn_004a7a1a(c); return true;
    case 0x4a7a1f: fn_004a7a1f(c); return true;
    case 0x4a7a30: fn_004a7a30(c); return true;
    case 0x4a7a3f: fn_004a7a3f(c); return true;
    case 0x4a7a4a: fn_004a7a4a(c); return true;
    case 0x4a7a4c: fn_004a7a4c(c); return true;
    case 0x4a7a5e: fn_004a7a5e(c); return true;
    case 0x4a7a6d: fn_004a7a6d(c); return true;
    case 0x4a7a6f: fn_004a7a6f(c); return true;
    case 0x4a7a76: fn_004a7a76(c); return true;
    case 0x4a7a7d: fn_004a7a7d(c); return true;
    case 0x4a7a9b: fn_004a7a9b(c); return true;
    case 0x4a7aaf: fn_004a7aaf(c); return true;
    case 0x4a7ab1: fn_004a7ab1(c); return true;
    case 0x4a7ac3: fn_004a7ac3(c); return true;
    case 0x4a7ac9: fn_004a7ac9(c); return true;
    case 0x4a7ad0: fn_004a7ad0(c); return true;
    case 0x4a7ad8: fn_004a7ad8(c); return true;
    case 0x4a7ae1: fn_004a7ae1(c); return true;
    case 0x4a7af0: fn_004a7af0(c); return true;
    case 0x4a7b00: fn_004a7b00(c); return true;
    case 0x4a7b10: fn_004a7b10(c); return true;
    case 0x4a7b34: fn_004a7b34(c); return true;
    case 0x4a7b46: fn_004a7b46(c); return true;
    case 0x4a7b55: fn_004a7b55(c); return true;
    case 0x4a7b79: fn_004a7b79(c); return true;
    case 0x4a7b82: fn_004a7b82(c); return true;
    case 0x4a7ba0: fn_004a7ba0(c); return true;
    case 0x4a7ba8: fn_004a7ba8(c); return true;
    case 0x4a7baf: fn_004a7baf(c); return true;
    case 0x4a7bb5: fn_004a7bb5(c); return true;
    case 0x4a7bb8: fn_004a7bb8(c); return true;
    case 0x4a7bc0: fn_004a7bc0(c); return true;
    case 0x4a7bdd: fn_004a7bdd(c); return true;
    case 0x4a7be6: fn_004a7be6(c); return true;
    case 0x4a7bee: fn_004a7bee(c); return true;
    case 0x4a7bf4: fn_004a7bf4(c); return true;
    case 0x4a7c00: fn_004a7c00(c); return true;
    case 0x4a7c1c: fn_004a7c1c(c); return true;
    case 0x4a7c25: fn_004a7c25(c); return true;
    case 0x4a7c2c: fn_004a7c2c(c); return true;
    case 0x4a7c34: fn_004a7c34(c); return true;
    case 0x4a7c38: fn_004a7c38(c); return true;
    case 0x4a7c50: fn_004a7c50(c); return true;
    case 0x4a7c62: fn_004a7c62(c); return true;
    case 0x4a7c69: fn_004a7c69(c); return true;
    case 0x4a7c74: fn_004a7c74(c); return true;
    case 0x4a7c7f: fn_004a7c7f(c); return true;
    case 0x4a7c9a: fn_004a7c9a(c); return true;
    case 0x4a7ca3: fn_004a7ca3(c); return true;
    case 0x4a7cad: fn_004a7cad(c); return true;
    case 0x4a7cbb: fn_004a7cbb(c); return true;
    case 0x4a7ccb: fn_004a7ccb(c); return true;
    case 0x4a7cce: fn_004a7cce(c); return true;
    case 0x4a7cd8: fn_004a7cd8(c); return true;
    case 0x4a7ce1: fn_004a7ce1(c); return true;
    case 0x4a7ce8: fn_004a7ce8(c); return true;
    case 0x4a7cf0: fn_004a7cf0(c); return true;
    case 0x4a7cf7: fn_004a7cf7(c); return true;
    case 0x4a7cfc: fn_004a7cfc(c); return true;
    case 0x4a7d15: fn_004a7d15(c); return true;
    case 0x4a7d1c: fn_004a7d1c(c); return true;
    case 0x4a7d29: fn_004a7d29(c); return true;
    case 0x4a7d3a: fn_004a7d3a(c); return true;
    case 0x4a7d46: fn_004a7d46(c); return true;
    case 0x4a7d51: fn_004a7d51(c); return true;
    case 0x4a7d54: fn_004a7d54(c); return true;
    case 0x4a7d5b: fn_004a7d5b(c); return true;
    case 0x4a7d5c: fn_004a7d5c(c); return true;
    case 0x4a7d65: fn_004a7d65(c); return true;
    case 0x4a7d66: fn_004a7d66(c); return true;
    case 0x4a7d70: fn_004a7d70(c); return true;
    case 0x4a7da8: fn_004a7da8(c); return true;
    case 0x4a7db0: fn_004a7db0(c); return true;
    case 0x4a7db7: fn_004a7db7(c); return true;
    case 0x4a7dc0: fn_004a7dc0(c); return true;
    case 0x4a7dd9: fn_004a7dd9(c); return true;
    case 0x4a7de6: fn_004a7de6(c); return true;
    case 0x4a7e0f: fn_004a7e0f(c); return true;
    case 0x4a7e1a: fn_004a7e1a(c); return true;
    case 0x4a7e29: fn_004a7e29(c); return true;
    case 0x4a7e35: fn_004a7e35(c); return true;
    case 0x4a7e39: fn_004a7e39(c); return true;
    case 0x4a7e55: fn_004a7e55(c); return true;
    case 0x4a7e5c: fn_004a7e5c(c); return true;
    case 0x4a7e6d: fn_004a7e6d(c); return true;
    case 0x4a7e6f: fn_004a7e6f(c); return true;
    case 0x4a7e7d: fn_004a7e7d(c); return true;
    case 0x4a7e84: fn_004a7e84(c); return true;
    case 0x4a7e8b: fn_004a7e8b(c); return true;
    case 0x4a7e96: fn_004a7e96(c); return true;
    case 0x4a7e98: fn_004a7e98(c); return true;
    case 0x4a7ea3: fn_004a7ea3(c); return true;
    case 0x4a7ea5: fn_004a7ea5(c); return true;
    case 0x4a7eb4: fn_004a7eb4(c); return true;
    case 0x4a7ec4: fn_004a7ec4(c); return true;
    case 0x4a7ed0: fn_004a7ed0(c); return true;
    case 0x4a7edd: fn_004a7edd(c); return true;
    case 0x4a7ee0: fn_004a7ee0(c); return true;
    case 0x4a7ee7: fn_004a7ee7(c); return true;
    case 0x4a7ef0: fn_004a7ef0(c); return true;
    case 0x4a7f09: fn_004a7f09(c); return true;
    case 0x4a7f16: fn_004a7f16(c); return true;
    case 0x4a7f2a: fn_004a7f2a(c); return true;
    case 0x4a7f31: fn_004a7f31(c); return true;
    case 0x4a7f40: fn_004a7f40(c); return true;
    case 0x4a7f4c: fn_004a7f4c(c); return true;
    case 0x4a7f50: fn_004a7f50(c); return true;
    case 0x4a7f6e: fn_004a7f6e(c); return true;
    case 0x4a7f75: fn_004a7f75(c); return true;
    case 0x4a7f84: fn_004a7f84(c); return true;
    case 0x4a7f86: fn_004a7f86(c); return true;
    case 0x4a7f99: fn_004a7f99(c); return true;
    case 0x4a7fa8: fn_004a7fa8(c); return true;
    case 0x4a7fb4: fn_004a7fb4(c); return true;
    case 0x4a7fc7: fn_004a7fc7(c); return true;
    case 0x4a7fce: fn_004a7fce(c); return true;
    case 0x4a7fd3: fn_004a7fd3(c); return true;
    case 0x4a7fd9: fn_004a7fd9(c); return true;
    case 0x4a7fe0: fn_004a7fe0(c); return true;
    case 0x4a7fe6: fn_004a7fe6(c); return true;
    case 0x4a7fed: fn_004a7fed(c); return true;
    case 0x4a7ff4: fn_004a7ff4(c); return true;
    case 0x4a8004: fn_004a8004(c); return true;
    case 0x4a800d: fn_004a800d(c); return true;
    case 0x4a8015: fn_004a8015(c); return true;
    case 0x4a8020: fn_004a8020(c); return true;
    case 0x4a8027: fn_004a8027(c); return true;
    case 0x4a802c: fn_004a802c(c); return true;
    case 0x4a8035: fn_004a8035(c); return true;
    case 0x4a803c: fn_004a803c(c); return true;
    case 0x4a8047: fn_004a8047(c); return true;
    case 0x4a805f: fn_004a805f(c); return true;
    case 0x4a8072: fn_004a8072(c); return true;
    case 0x4a8074: fn_004a8074(c); return true;
    case 0x4a807b: fn_004a807b(c); return true;
    case 0x4a807d: fn_004a807d(c); return true;
    case 0x4a8086: fn_004a8086(c); return true;
    case 0x4a8090: fn_004a8090(c); return true;
    case 0x4a80bb: fn_004a80bb(c); return true;
    case 0x4a80cc: fn_004a80cc(c); return true;
    case 0x4a80d4: fn_004a80d4(c); return true;
    case 0x4a80dc: fn_004a80dc(c); return true;
    case 0x4a80e2: fn_004a80e2(c); return true;
    case 0x4a80f4: fn_004a80f4(c); return true;
    case 0x4a80fc: fn_004a80fc(c); return true;
    case 0x4a8107: fn_004a8107(c); return true;
    case 0x4a810f: fn_004a810f(c); return true;
    case 0x4a811e: fn_004a811e(c); return true;
    case 0x4a8129: fn_004a8129(c); return true;
    case 0x4a8131: fn_004a8131(c); return true;
    case 0x4a813f: fn_004a813f(c); return true;
    case 0x4a814f: fn_004a814f(c); return true;
    case 0x4a815c: fn_004a815c(c); return true;
    case 0x4a8166: fn_004a8166(c); return true;
    case 0x4a816b: fn_004a816b(c); return true;
    case 0x4a817b: fn_004a817b(c); return true;
    case 0x4a8187: fn_004a8187(c); return true;
    case 0x4a818b: fn_004a818b(c); return true;
    case 0x4a8197: fn_004a8197(c); return true;
    case 0x4a81a2: fn_004a81a2(c); return true;
    case 0x4a81ae: fn_004a81ae(c); return true;
    case 0x4a81c0: fn_004a81c0(c); return true;
    case 0x4a81c9: fn_004a81c9(c); return true;
    case 0x4a81d4: fn_004a81d4(c); return true;
    case 0x4a81e8: fn_004a81e8(c); return true;
    case 0x4a81f5: fn_004a81f5(c); return true;
    case 0x4a81fa: fn_004a81fa(c); return true;
    case 0x4a8200: fn_004a8200(c); return true;
    case 0x4a8209: fn_004a8209(c); return true;
    case 0x4a8211: fn_004a8211(c); return true;
    case 0x4a8220: fn_004a8220(c); return true;
    case 0x4a822d: fn_004a822d(c); return true;
    case 0x4a8233: fn_004a8233(c); return true;
    case 0x4a823d: fn_004a823d(c); return true;
    case 0x4a8248: fn_004a8248(c); return true;
    case 0x4a825a: fn_004a825a(c); return true;
    case 0x4a8263: fn_004a8263(c); return true;
    case 0x4a8271: fn_004a8271(c); return true;
    case 0x4a8274: fn_004a8274(c); return true;
    case 0x4a827f: fn_004a827f(c); return true;
    case 0x4a828a: fn_004a828a(c); return true;
    case 0x4a8296: fn_004a8296(c); return true;
    case 0x4a82a4: fn_004a82a4(c); return true;
    case 0x4a82b5: fn_004a82b5(c); return true;
    case 0x4a82c1: fn_004a82c1(c); return true;
    case 0x4a82c2: fn_004a82c2(c); return true;
    case 0x4a82e0: fn_004a82e0(c); return true;
    case 0x4a831c: fn_004a831c(c); return true;
    case 0x4a8328: fn_004a8328(c); return true;
    case 0x4a8337: fn_004a8337(c); return true;
    case 0x4a8350: fn_004a8350(c); return true;
    case 0x4a8360: fn_004a8360(c); return true;
    case 0x4a8375: fn_004a8375(c); return true;
    case 0x4a8379: fn_004a8379(c); return true;
    case 0x4a8387: fn_004a8387(c); return true;
    case 0x4a838f: fn_004a838f(c); return true;
    case 0x4a8390: fn_004a8390(c); return true;
    case 0x4a8397: fn_004a8397(c); return true;
    case 0x4a83a2: fn_004a83a2(c); return true;
    case 0x4a83a4: fn_004a83a4(c); return true;
    case 0x4a83ab: fn_004a83ab(c); return true;
    case 0x4a83b6: fn_004a83b6(c); return true;
    case 0x4a83c7: fn_004a83c7(c); return true;
    case 0x4a83d6: fn_004a83d6(c); return true;
    case 0x4a83e1: fn_004a83e1(c); return true;
    case 0x4a83e6: fn_004a83e6(c); return true;
    case 0x4a83f8: fn_004a83f8(c); return true;
    default: return false;
    }
}
