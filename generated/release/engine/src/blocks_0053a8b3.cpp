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
__attribute__((noinline)) void fn_0093a8b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x90u));  /* 0093a8b3 MOV EAX,dword ptr [ECX + 0x90] */
    {   /* 0093a8b9 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093a8bb SAR EAX,0x2 */
    {   /* 0093a8be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93a8c0u; recomp_jump(c, 0x93a8c6u); return; }  /* 0093a8c0 JNE 0x93a8c6 */
    c->eip = 0x93a8c0u; recomp_jump(c, 0x93a8c2u); return;
}
__attribute__((noinline)) void fn_0093a8c2(X86 *RECOMP_CTX c) {
    {   /* 0093a8c2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93a8c4u; recomp_jump(c, 0x93a8ccu); return;  /* 0093a8c4 JMP 0x93a8cc */
}
__attribute__((noinline)) void fn_0093a8c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8cu));  /* 0093a8c6 MOV ECX,dword ptr [ECX + 0x8c] */
    c->eip = 0x93a8c6u; recomp_jump(c, 0x93a8ccu); return;
}
__attribute__((noinline)) void fn_0093a8cc(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x54u), (uint32_t)(c->r[1]));  /* 0093a8cc MOV dword ptr [EDI + 0x54],ECX */
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0093a8cf MOV ECX,dword ptr [ESI + 0x60] */
    c->r[2] = rd32((c->r[1] + 0x9cu));  /* 0093a8d2 MOV EDX,dword ptr [ECX + 0x9c] */
    {   /* 0093a8d8 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93a8dau; recomp_jump(c, 0x93a8ebu); return; }  /* 0093a8da JE 0x93a8eb */
    c->eip = 0x93a8dau; recomp_jump(c, 0x93a8dcu); return;
}
__attribute__((noinline)) void fn_0093a8dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xa0u));  /* 0093a8dc MOV EAX,dword ptr [ECX + 0xa0] */
    {   /* 0093a8e2 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093a8e4 SAR EAX,0x2 */
    {   /* 0093a8e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93a8e9u; recomp_jump(c, 0x93a8efu); return; }  /* 0093a8e9 JNE 0x93a8ef */
    c->eip = 0x93a8e9u; recomp_jump(c, 0x93a8ebu); return;
}
__attribute__((noinline)) void fn_0093a8eb(X86 *RECOMP_CTX c) {
    {   /* 0093a8eb XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93a8edu; recomp_jump(c, 0x93a8f5u); return;  /* 0093a8ed JMP 0x93a8f5 */
}
__attribute__((noinline)) void fn_0093a8ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x9cu));  /* 0093a8ef MOV ECX,dword ptr [ECX + 0x9c] */
    c->eip = 0x93a8efu; recomp_jump(c, 0x93a8f5u); return;
}
__attribute__((noinline)) void fn_0093a8f5(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x58u), (uint32_t)(c->r[1]));  /* 0093a8f5 MOV dword ptr [EDI + 0x58],ECX */
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0093a8f8 MOV ECX,dword ptr [ESI + 0x60] */
    c->r[2] = rd32((c->r[1] + 0xacu));  /* 0093a8fb MOV EDX,dword ptr [ECX + 0xac] */
    {   /* 0093a901 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93a903u; recomp_jump(c, 0x93a914u); return; }  /* 0093a903 JE 0x93a914 */
    c->eip = 0x93a903u; recomp_jump(c, 0x93a905u); return;
}
__attribute__((noinline)) void fn_0093a905(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xb0u));  /* 0093a905 MOV EAX,dword ptr [ECX + 0xb0] */
    {   /* 0093a90b SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093a90d SAR EAX,0x2 */
    {   /* 0093a910 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93a912u; recomp_jump(c, 0x93a918u); return; }  /* 0093a912 JNE 0x93a918 */
    c->eip = 0x93a912u; recomp_jump(c, 0x93a914u); return;
}
__attribute__((noinline)) void fn_0093a914(X86 *RECOMP_CTX c) {
    {   /* 0093a914 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93a916u; recomp_jump(c, 0x93a91eu); return;  /* 0093a916 JMP 0x93a91e */
}
__attribute__((noinline)) void fn_0093a918(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xacu));  /* 0093a918 MOV ECX,dword ptr [ECX + 0xac] */
    c->eip = 0x93a918u; recomp_jump(c, 0x93a91eu); return;
}
__attribute__((noinline)) void fn_0093a91e(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x5cu), (uint32_t)(c->r[1]));  /* 0093a91e MOV dword ptr [EDI + 0x5c],ECX */
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0093a921 MOV ECX,dword ptr [ESI + 0x60] */
    c->r[2] = rd32((c->r[1] + 0xbcu));  /* 0093a924 MOV EDX,dword ptr [ECX + 0xbc] */
    {   /* 0093a92a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93a92cu; recomp_jump(c, 0x93a93du); return; }  /* 0093a92c JE 0x93a93d */
    c->eip = 0x93a92cu; recomp_jump(c, 0x93a92eu); return;
}
__attribute__((noinline)) void fn_0093a92e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xc0u));  /* 0093a92e MOV EAX,dword ptr [ECX + 0xc0] */
    {   /* 0093a934 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093a936 SAR EAX,0x2 */
    {   /* 0093a939 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93a93bu; recomp_jump(c, 0x93a941u); return; }  /* 0093a93b JNE 0x93a941 */
    c->eip = 0x93a93bu; recomp_jump(c, 0x93a93du); return;
}
__attribute__((noinline)) void fn_0093a93d(X86 *RECOMP_CTX c) {
    {   /* 0093a93d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93a93fu; recomp_jump(c, 0x93a947u); return;  /* 0093a93f JMP 0x93a947 */
}
__attribute__((noinline)) void fn_0093a941(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xbcu));  /* 0093a941 MOV ECX,dword ptr [ECX + 0xbc] */
    c->eip = 0x93a941u; recomp_jump(c, 0x93a947u); return;
}
__attribute__((noinline)) void fn_0093a947(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x64u), (uint32_t)(c->r[1]));  /* 0093a947 MOV dword ptr [EDI + 0x64],ECX */
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0093a94a MOV ECX,dword ptr [ESI + 0x60] */
    c->r[2] = rd32((c->r[1] + 0xecu));  /* 0093a94d MOV EDX,dword ptr [ECX + 0xec] */
    {   /* 0093a953 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93a955u; recomp_jump(c, 0x93a966u); return; }  /* 0093a955 JE 0x93a966 */
    c->eip = 0x93a955u; recomp_jump(c, 0x93a957u); return;
}
__attribute__((noinline)) void fn_0093a957(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xf0u));  /* 0093a957 MOV EAX,dword ptr [ECX + 0xf0] */
    {   /* 0093a95d SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093a95f SAR EAX,0x2 */
    {   /* 0093a962 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93a964u; recomp_jump(c, 0x93a96au); return; }  /* 0093a964 JNE 0x93a96a */
    c->eip = 0x93a964u; recomp_jump(c, 0x93a966u); return;
}
__attribute__((noinline)) void fn_0093a966(X86 *RECOMP_CTX c) {
    {   /* 0093a966 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93a968u; recomp_jump(c, 0x93a970u); return;  /* 0093a968 JMP 0x93a970 */
}
__attribute__((noinline)) void fn_0093a96a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xecu));  /* 0093a96a MOV ECX,dword ptr [ECX + 0xec] */
    c->eip = 0x93a96au; recomp_jump(c, 0x93a970u); return;
}
__attribute__((noinline)) void fn_0093a970(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x68u), (uint32_t)(c->r[1]));  /* 0093a970 MOV dword ptr [EDI + 0x68],ECX */
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0093a973 MOV ECX,dword ptr [ESI + 0x60] */
    c->r[2] = rd32((c->r[1] + 0xfcu));  /* 0093a976 MOV EDX,dword ptr [ECX + 0xfc] */
    {   /* 0093a97c TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93a97eu; recomp_jump(c, 0x93a98fu); return; }  /* 0093a97e JE 0x93a98f */
    c->eip = 0x93a97eu; recomp_jump(c, 0x93a980u); return;
}
__attribute__((noinline)) void fn_0093a980(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x100u));  /* 0093a980 MOV EAX,dword ptr [ECX + 0x100] */
    {   /* 0093a986 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093a988 SAR EAX,0x2 */
    {   /* 0093a98b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93a98du; recomp_jump(c, 0x93a993u); return; }  /* 0093a98d JNE 0x93a993 */
    c->eip = 0x93a98du; recomp_jump(c, 0x93a98fu); return;
}
__attribute__((noinline)) void fn_0093a98f(X86 *RECOMP_CTX c) {
    {   /* 0093a98f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93a991u; recomp_jump(c, 0x93a999u); return;  /* 0093a991 JMP 0x93a999 */
}
__attribute__((noinline)) void fn_0093a993(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0xfcu));  /* 0093a993 MOV ECX,dword ptr [ECX + 0xfc] */
    c->eip = 0x93a993u; recomp_jump(c, 0x93a999u); return;
}
__attribute__((noinline)) void fn_0093a999(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x6cu), (uint32_t)(c->r[1]));  /* 0093a999 MOV dword ptr [EDI + 0x6c],ECX */
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0093a99c MOV EAX,dword ptr [ESI + 0x60] */
    c->r[1] = rd32((c->r[0] + 0x10cu));  /* 0093a99f MOV ECX,dword ptr [EAX + 0x10c] */
    {   /* 0093a9a5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93a9a7u; recomp_jump(c, 0x93a9b7u); return; }  /* 0093a9a7 JE 0x93a9b7 */
    c->eip = 0x93a9a7u; recomp_jump(c, 0x93a9a9u); return;
}
__attribute__((noinline)) void fn_0093a9a9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x110u));  /* 0093a9a9 MOV EDX,dword ptr [EAX + 0x110] */
    {   /* 0093a9af SUB EDX,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0093a9b1 MOV dword ptr [ESP + 0x18],EDX */
    if (!c->eflags_zf) { c->eip = 0x93a9b5u; recomp_jump(c, 0x93a9bbu); return; }  /* 0093a9b5 JNE 0x93a9bb */
    c->eip = 0x93a9b5u; recomp_jump(c, 0x93a9b7u); return;
}
__attribute__((noinline)) void fn_0093a9b7(X86 *RECOMP_CTX c) {
    {   /* 0093a9b7 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93a9b9u; recomp_jump(c, 0x93a9c1u); return;  /* 0093a9b9 JMP 0x93a9c1 */
}
__attribute__((noinline)) void fn_0093a9bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10cu));  /* 0093a9bb MOV EAX,dword ptr [EAX + 0x10c] */
    c->eip = 0x93a9bbu; recomp_jump(c, 0x93a9c1u); return;
}
__attribute__((noinline)) void fn_0093a9c1(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x70u), (uint32_t)(c->r[0]));  /* 0093a9c1 MOV dword ptr [EDI + 0x70],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0093a9c4 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093a9c8 CMP AX,0xffff */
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
    if (!c->eflags_zf) { c->eip = 0x93a9ccu; recomp_jump(c, 0x93a9dau); return; }  /* 0093a9cc JNE 0x93a9da */
    c->eip = 0x93a9ccu; recomp_jump(c, 0x93a9ceu); return;
}
__attribute__((noinline)) void fn_0093a9ce(X86 *RECOMP_CTX c) {
    {   /* 0093a9ce PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093a9d3 MOV ECX,ESI */
    {   /* 0093a9d5 CALL 0x9384f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93a9dau);
        recomp_call(c, 0x9384f0u);
    }
    c->eip = 0x93a9d5u; recomp_jump(c, 0x93a9dau); return;
}
__attribute__((noinline)) void fn_0093a9da(X86 *RECOMP_CTX c) {
    {   /* 0093a9da CMP AX,0xffff */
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
    c->r[2] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 0093a9de MOVSX EDX,AX */
    {   /* 0093a9e1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x3cu), (uint32_t)(c->r[2]));  /* 0093a9e2 MOV dword ptr [EDI + 0x3c],EDX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93a9e5u; recomp_jump(c, 0x93aa03u); return; }  /* 0093a9e5 JLE 0x93aa03 */
    c->eip = 0x93a9e5u; recomp_jump(c, 0x93a9e7u); return;
}
__attribute__((noinline)) void fn_0093a9e7(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 0093a9e7 MOV EBX,dword ptr [ESI + 0x60] */
    c->r[1] = c->r[2];  /* 0093a9ea MOV ECX,EDX */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0093a9ec SHL ECX,0x4 */
    {   /* 0093a9ef ADD ECX,dword ptr [EBX + 0x4c] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[3] + 0x4cu));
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
    c->r[3] = rd32((c->r[1] + 0x4u));  /* 0093a9f2 MOV EBX,dword ptr [ECX + 0x4] */
    {   /* 0093a9f5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93a9f7u; recomp_jump(c, 0x93aa03u); return; }  /* 0093a9f7 JE 0x93aa03 */
    c->eip = 0x93a9f7u; recomp_jump(c, 0x93a9f9u); return;
}
__attribute__((noinline)) void fn_0093a9f9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0093a9f9 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0093a9fc SUB ECX,EBX */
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
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0093a9fe SAR ECX,0x2 */
    c->eip = 0x93aa01u; recomp_jump(c, 0x93aa05u); return;  /* 0093aa01 JMP 0x93aa05 */
}
__attribute__((noinline)) void fn_0093aa03(X86 *RECOMP_CTX c) {
    {   /* 0093aa03 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93aa03u; recomp_jump(c, 0x93aa05u); return;
}
__attribute__((noinline)) void fn_0093aa05(X86 *RECOMP_CTX c) {
    {   /* 0093aa05 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[7] + 0x40u), (uint16_t)((uint16_t)c->r[1]));  /* 0093aa08 MOV word ptr [EDI + 0x40],CX */
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0093aa0c MOV ECX,dword ptr [ESI + 0x60] */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93aa0fu; recomp_jump(c, 0x93aa38u); return; }  /* 0093aa0f JL 0x93aa38 */
    c->eip = 0x93aa0fu; recomp_jump(c, 0x93aa11u); return;
}
__attribute__((noinline)) void fn_0093aa11(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[1] + 0x20u)));  /* 0093aa11 MOVZX EBX,word ptr [ECX + 0x20] */
    {   /* 0093aa15 CMP EDX,EBX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93aa17u; recomp_jump(c, 0x93aa38u); return; }  /* 0093aa17 JGE 0x93aa38 */
    c->eip = 0x93aa17u; recomp_jump(c, 0x93aa19u); return;
}
__attribute__((noinline)) void fn_0093aa19(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x3cu));  /* 0093aa19 MOV ECX,dword ptr [ECX + 0x3c] */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 0093aa1c SHL EDX,0x4 */
    c->r[3] = rd32((c->r[2] + c->r[1] + 0x4u));  /* 0093aa1f MOV EBX,dword ptr [EDX + ECX*0x1 + 0x4] */
    {   /* 0093aa23 ADD EDX,ECX */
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
    {   /* 0093aa25 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93aa27u; recomp_jump(c, 0x93aa38u); return; }  /* 0093aa27 JE 0x93aa38 */
    c->eip = 0x93aa27u; recomp_jump(c, 0x93aa29u); return;
}
__attribute__((noinline)) void fn_0093aa29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0093aa29 MOV ECX,dword ptr [EDX + 0x8] */
    {   /* 0093aa2c SUB ECX,EBX */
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
    c->r[1] = sar32_f(c, c->r[1], 0x1u);  /* 0093aa2e SAR ECX,0x1 */
    {   /* 0093aa30 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93aa32u; recomp_jump(c, 0x93aa38u); return; }  /* 0093aa32 JE 0x93aa38 */
    c->eip = 0x93aa32u; recomp_jump(c, 0x93aa34u); return;
}
__attribute__((noinline)) void fn_0093aa34(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[3];  /* 0093aa34 MOV EDX,EBX */
    c->eip = 0x93aa36u; recomp_jump(c, 0x93aa3au); return;  /* 0093aa36 JMP 0x93aa3a */
}
__attribute__((noinline)) void fn_0093aa38(X86 *RECOMP_CTX c) {
    {   /* 0093aa38 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93aa38u; recomp_jump(c, 0x93aa3au); return;
}
__attribute__((noinline)) void fn_0093aa3a(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x44u), (uint32_t)(c->r[2]));  /* 0093aa3a MOV dword ptr [EDI + 0x44],EDX */
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0093aa3d MOV ECX,dword ptr [ESI + 0x60] */
    {   /* 0093aa40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093aa41 CALL 0x943ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93aa46u);
        recomp_call(c, 0x943ed0u);
    }
    c->eip = 0x93aa41u; recomp_jump(c, 0x93aa46u); return;
}
__attribute__((noinline)) void fn_0093aa46(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x48u), (uint32_t)(c->r[0]));  /* 0093aa46 MOV dword ptr [EDI + 0x48],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb53d54u)) & 0xffu);  /* 0093aa49 MOV AL,byte ptr [0xb53d54] */
    {   /* 0093aa4e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93aa50u; recomp_jump(c, 0x93ab16u); return; }  /* 0093aa50 JE 0x93ab16 */
    c->eip = 0x93aa50u; recomp_jump(c, 0x93aa56u); return;
}
__attribute__((noinline)) void fn_0093aa56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093aa56 MOV EAX,dword ptr [ESI] */
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16((c->r[0] + 0xc0u))) & 0xffffu);  /* 0093aa58 MOV BX,word ptr [EAX + 0xc0] */
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0093aa5f MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0093aa62 INC BX */
        uint32_t a_ = (uint16_t)c->r[3], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[3] = (c->r[3] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093aa64 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0xbf800000u));  /* 0093aa66 MOV dword ptr [ESP + 0xc],0xbf800000 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0093aa6e MOV dword ptr [ESP + 0x20],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x93aa76u; recomp_jump(c, 0x93aa81u); return; }  /* 0093aa76 JE 0x93aa81 */
    c->eip = 0x93aa76u; recomp_jump(c, 0x93aa78u); return;
}
__attribute__((noinline)) void fn_0093aa78(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x10u));  /* 0093aa78 MOV EDX,dword ptr [ECX + 0x10] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0093aa7b MOV dword ptr [ESP + 0x1c],EDX */
    c->eip = 0x93aa7fu; recomp_jump(c, 0x93aa88u); return;  /* 0093aa7f JMP 0x93aa88 */
}
__attribute__((noinline)) void fn_0093aa81(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0093aa81 MOV EAX,dword ptr [EAX + 0x14] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0093aa84 MOV dword ptr [ESP + 0x1c],EAX */
    c->eip = 0x93aa84u; recomp_jump(c, 0x93aa88u); return;
}
__attribute__((noinline)) void fn_0093aa88(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0x44u)));  /* 0093aa88 MOVZX ECX,byte ptr [ESI + 0x44] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0093aa8c MOV dword ptr [ESP + 0x10],ECX */
    c->r[2] = (c->r[4] + 0x1cu);  /* 0093aa90 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0093aa94 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0093aa95 FILD dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x24u);  /* 0093aa99 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0093aa9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0093aa9e LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0093aaa2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093aaa3 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0093aaa7 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 0093aaab MOV ECX,dword ptr [ESI + 0x20] */
    c->r[2] = (c->r[4] + 0x18u);  /* 0093aaae LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0093aab2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[6] + 0x28u));  /* 0093aab3 MOV EDX,dword ptr [ESI + 0x28] */
    {   /* 0093aab6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0093aab7 MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0093aaba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0093aabb MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0093aabf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093aac0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093aac1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093aac2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093aac3 CALL 0x937bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93aac8u);
        recomp_call(c, 0x937bc0u);
    }
    c->eip = 0x93aac3u; recomp_jump(c, 0x93aac8u); return;
}
__attribute__((noinline)) void fn_0093aac8(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int16_t)(rd16((c->r[4] + 0x48u)));  /* 0093aac8 MOVSX ECX,word ptr [ESP + 0x48] */
    c->r[0] = (uint32_t)((uint16_t)c->r[3]);  /* 0093aacd MOVZX EAX,BX */
    c->r[2] = (c->r[0] + 0xfffffffeu);  /* 0093aad0 LEA EDX,dword ptr [EAX + -0x2] */
    {   /* 0093aad3 ADD ESP,0x28 */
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
    {   /* 0093aad6 CMP ECX,EDX */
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
    if (!c->eflags_zf) { c->eip = 0x93aad8u; recomp_jump(c, 0x93aaeau); return; }  /* 0093aad8 JNE 0x93aaea */
    c->eip = 0x93aad8u; recomp_jump(c, 0x93aadau); return;
}
__attribute__((noinline)) void fn_0093aada(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0093aada MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0093aade POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[7] + 0x74u), (uint32_t)(c->r[0]));  /* 0093aadf MOV dword ptr [EDI + 0x74],EAX */
    {   /* 0093aae2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093aae3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093aae4 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093aae7 RET 0x8 */
}
__attribute__((noinline)) void fn_0093aaea(X86 *RECOMP_CTX c) {
    {   /* 0093aaea DEC EAX */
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
    {   /* 0093aaeb CMP ECX,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x93aaedu; recomp_jump(c, 0x93ab06u); return; }  /* 0093aaed JNE 0x93ab06 */
    c->eip = 0x93aaedu; recomp_jump(c, 0x93aaefu); return;
}
__attribute__((noinline)) void fn_0093aaef(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x74u), (uint32_t)(0x437f0000u));  /* 0093aaef MOV dword ptr [EDI + 0x74],0x437f0000 */
    {   /* 0093aaf6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[7] + 0x3cu), (uint32_t)(0xffffffffu));  /* 0093aaf7 MOV dword ptr [EDI + 0x3c],0xffffffff */
    {   /* 0093aafe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093aaff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093ab00 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093ab03 RET 0x8 */
}
__attribute__((noinline)) void fn_0093ab06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093ab06 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0093ab0a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[7] + 0x74u), (uint32_t)(c->r[1]));  /* 0093ab0b MOV dword ptr [EDI + 0x74],ECX */
    {   /* 0093ab0e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093ab0f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093ab10 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093ab13 RET 0x8 */
}
__attribute__((noinline)) void fn_0093ab16(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd8((c->r[6] + 0x44u)));  /* 0093ab16 MOVZX EDX,byte ptr [ESI + 0x44] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0093ab1a MOV dword ptr [ESP + 0x1c],EDX */
    {   /* 0093ab1e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0093ab1f FILD dword ptr [ESP + 0x18] */
    {   /* 0093ab23 FSTP float ptr [EDI + 0x74] */
        wrf32((c->r[7] + 0x74u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093ab26 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093ab27 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093ab28 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093ab2b RET 0x8 */
}
__attribute__((noinline)) void fn_0093ab2e(X86 *RECOMP_CTX c) {
    {   /* 0093ab2e PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ab30 PUSH 0xa5f870 */
        uint32_t v_ = 0xa5f870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093ab35 MOV ECX,0xad2ca8 */
    {   /* 0093ab3a CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ab3fu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93ab3au; recomp_jump(c, 0x93ab3fu); return;
}
__attribute__((noinline)) void fn_0093ab3f(X86 *RECOMP_CTX c) {
    {   /* 0093ab3f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093ab40 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093ab43 RET 0x8 */
}
__attribute__((noinline)) void fn_0093ab50(X86 *RECOMP_CTX c) {
    {   /* 0093ab50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093ab51 MOV EBP,ESP */
    {   /* 0093ab53 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ab55 PUSH 0x996610 */
        uint32_t v_ = 0x996610u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093ab5a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093ab60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093ab61 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093ab68 SUB ESP,0x44 */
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
    {   /* 0093ab6b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ab6c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093ab6d MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0093ab6f MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0093ab72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ab74 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093ab75 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0093ab78 MOV dword ptr [EBP + -0x14],ESI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093ab7b MOV dword ptr [EBP + -0x4],0x0 */
    if (!c->eflags_zf) { c->eip = 0x93ab82u; recomp_jump(c, 0x93ac62u); return; }  /* 0093ab82 JNE 0x93ac62 */
    c->eip = 0x93ab82u; recomp_jump(c, 0x93ab88u); return;
}
__attribute__((noinline)) void fn_0093ab88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093ab88 MOV EAX,dword ptr [ESI] */
    c->r[7] = (uint32_t)(rd16((c->r[0] + 0xc0u)));  /* 0093ab8a MOVZX EDI,word ptr [EAX + 0xc0] */
    c->r[1] = c->r[7] * 4u;  /* 0093ab91 LEA ECX,dword ptr [EDI*0x4] */
    {   /* 0093ab98 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ab99 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ab9eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93ab99u; recomp_jump(c, 0x93ab9eu); return;
}
__attribute__((noinline)) void fn_0093ab9e(X86 *RECOMP_CTX c) {
    {   /* 0093ab9e ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 0093aba1 MOV dword ptr [ESI + 0x2c],EAX */
    {   /* 0093aba4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93aba4u; recomp_jump(c, 0x93aba6u); return;
}
__attribute__((noinline)) void fn_0093aba6(X86 *RECOMP_CTX c) {
    {   /* 0093aba6 CMP EAX,EDI */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[0]));  /* 0093aba8 MOV dword ptr [EBP + -0x14],EAX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93ababu; recomp_jump(c, 0x93ac62u); return; }  /* 0093abab JGE 0x93ac62 */
    c->eip = 0x93ababu; recomp_jump(c, 0x93abb1u); return;
}
__attribute__((noinline)) void fn_0093abb1(X86 *RECOMP_CTX c) {
    {   /* 0093abb1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93abb3u; recomp_jump(c, 0x93abcbu); return; }  /* 0093abb3 JLE 0x93abcb */
    c->eip = 0x93abb3u; recomp_jump(c, 0x93abb5u); return;
}
__attribute__((noinline)) void fn_0093abb5(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[5] + 0xffffffecu)));  /* 0093abb5 FILD dword ptr [EBP + -0x14] */
    c->r[2] = rd32((c->r[6] + 0x2cu));  /* 0093abb8 MOV EDX,dword ptr [ESI + 0x2c] */
    {   /* 0093abbb INC EAX */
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
    {   /* 0093abbc FMUL float ptr [ESI + 0x24] */
        double v_ = (double)rdf32((c->r[6] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093abbf FADD float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093abc5 FSTP float ptr [EDX + EAX*0x4 + -0x4] */
        wrf32((c->r[2] + c->r[0] * 4u + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x93abc9u; recomp_jump(c, 0x93aba6u); return;  /* 0093abc9 JMP 0x93aba6 */
}
__attribute__((noinline)) void fn_0093abcb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0093abcb FLD float ptr [0x9eb4e0] */
    c->r[2] = rd32((c->r[6] + 0x2cu));  /* 0093abd1 MOV EDX,dword ptr [ESI + 0x2c] */
    {   /* 0093abd4 FSTP float ptr [EDX + EAX*0x4] */
        wrf32((c->r[2] + c->r[0] * 4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093abd7 INC EAX */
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
    c->eip = 0x93abd8u; recomp_jump(c, 0x93aba6u); return;  /* 0093abd8 JMP 0x93aba6 */
}
__attribute__((noinline)) void fn_0093ac62(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0093ac62 MOV EAX,dword ptr [ESI + 0x2c] */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093ac65 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093ac68 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093ac69 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093ac6a MOV dword ptr FS:[0x0],ECX */
    {   /* 0093ac71 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093ac72 MOV ESP,EBP */
    {   /* 0093ac74 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093ac75 RET */
}
__attribute__((noinline)) void fn_0093ac80(X86 *RECOMP_CTX c) {
    {   /* 0093ac80 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093ac81 MOV EBP,ESP */
    {   /* 0093ac83 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ac85 PUSH 0x996630 */
        uint32_t v_ = 0x996630u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093ac8a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093ac90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093ac91 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093ac98 SUB ESP,0x44 */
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
    {   /* 0093ac9b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0093ac9c MOV EBX,ECX */
    c->r[0] = rd32(c->r[3]);  /* 0093ac9e MOV EAX,dword ptr [EBX] */
    c->r[1] = rd32((c->r[0] + 0x3cu));  /* 0093aca0 MOV ECX,dword ptr [EAX + 0x3c] */
    {   /* 0093aca3 ADD EAX,0x24 */
        uint32_t a_ = c->r[0], b_ = 0x24u;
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
    {   /* 0093aca6 CMP ECX,0x10 */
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
    {   /* 0093aca9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093acaa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093acab MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[3]));  /* 0093acae MOV dword ptr [EBP + -0x14],EBX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093acb1 MOV dword ptr [EBP + -0x4],0x0 */
    if (c->eflags_cf) { c->eip = 0x93acb8u; recomp_jump(c, 0x93acbfu); return; }  /* 0093acb8 JB 0x93acbf */
    c->eip = 0x93acb8u; recomp_jump(c, 0x93acbau); return;
}
__attribute__((noinline)) void fn_0093acba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0093acba MOV EAX,dword ptr [EAX + 0x4] */
    c->eip = 0x93acbdu; recomp_jump(c, 0x93acc2u); return;  /* 0093acbd JMP 0x93acc2 */
}
__attribute__((noinline)) void fn_0093acbf(X86 *RECOMP_CTX c) {
    {   /* 0093acbf ADD EAX,0x4 */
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
    c->eip = 0x93acbfu; recomp_jump(c, 0x93acc2u); return;
}
__attribute__((noinline)) void fn_0093acc2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0093acc2 MOV ESI,dword ptr [EBP + 0x8] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0093acc5 MOV dword ptr [ESI],EAX */
    c->r[7] = rd32(c->r[3]);  /* 0093acc7 MOV EDI,dword ptr [EBX] */
    c->r[0] = rd32((c->r[7] + 0x98u));  /* 0093acc9 MOV EAX,dword ptr [EDI + 0x98] */
    {   /* 0093accf ADD EDI,0x94 */
        uint32_t a_ = c->r[7], b_ = 0x94u;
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
    {   /* 0093acd5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93acd7u; recomp_jump(c, 0x93acefu); return; }  /* 0093acd7 JE 0x93acef */
    c->eip = 0x93acd7u; recomp_jump(c, 0x93acd9u); return;
}
__attribute__((noinline)) void fn_0093acd9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0093acd9 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0093acdc SUB ECX,EAX */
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
    c->r[0] = 0x30c30c31u;  /* 0093acde MOV EAX,0x30c30c31 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093ace3 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093ace5 SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093ace8 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093acea SHR EAX,0x1f */
    {   /* 0093aced ADD EAX,EDX */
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
    c->eip = 0x93acedu; recomp_jump(c, 0x93acefu); return;
}
__attribute__((noinline)) void fn_0093acef(X86 *RECOMP_CTX c) {
    {   /* 0093acef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0093acf1 MOV dword ptr [ESI + 0x4],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x93acf4u; recomp_jump(c, 0x93ad56u); return; }  /* 0093acf4 JBE 0x93ad56 */
    c->eip = 0x93acf4u; recomp_jump(c, 0x93acf6u); return;
}
__attribute__((noinline)) void fn_0093acf6(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0093acf6 SHL EAX,0x2 */
    {   /* 0093acf9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093acfa CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93acffu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93acfau; recomp_jump(c, 0x93acffu); return;
}
__attribute__((noinline)) void fn_0093acff(X86 *RECOMP_CTX c) {
    {   /* 0093acff ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0093ad02 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0093ad05 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93ad05u; recomp_jump(c, 0x93ad07u); return;
}
__attribute__((noinline)) void fn_0093ad07(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0093ad07 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 0093ad0a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93ad0cu; recomp_jump(c, 0x93ad5fu); return; }  /* 0093ad0c JE 0x93ad5f */
    c->eip = 0x93ad0cu; recomp_jump(c, 0x93ad0eu); return;
}
__attribute__((noinline)) void fn_0093ad0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0093ad0e MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0093ad11 SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    c->r[0] = 0x30c30c31u;  /* 0093ad13 MOV EAX,0x30c30c31 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093ad18 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093ad1a SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093ad1d MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093ad1f SHR EAX,0x1f */
    {   /* 0093ad22 ADD EAX,EDX */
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
    {   /* 0093ad24 CMP EBX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x93ad26u; recomp_jump(c, 0x93ad5fu); return; }  /* 0093ad26 JAE 0x93ad5f */
    c->eip = 0x93ad26u; recomp_jump(c, 0x93ad28u); return;
}
__attribute__((noinline)) void fn_0093ad28(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[3];  /* 0093ad28 MOV EAX,EBX */
    c->r[0] = imul2_32_f(c, c->r[0], 0x54u);  /* 0093ad2a IMUL EAX,EAX,0x54 */
    c->r[1] = rd32((c->r[0] + c->r[6] + 0x2cu));  /* 0093ad2d MOV ECX,dword ptr [EAX + ESI*0x1 + 0x2c] */
    {   /* 0093ad31 ADD EAX,ESI */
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
    {   /* 0093ad33 CMP ECX,0x10 */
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
    if (c->eflags_cf) { c->eip = 0x93ad36u; recomp_jump(c, 0x93ad47u); return; }  /* 0093ad36 JB 0x93ad47 */
    c->eip = 0x93ad36u; recomp_jump(c, 0x93ad38u); return;
}
__attribute__((noinline)) void fn_0093ad38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0093ad38 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32((c->r[0] + 0x18u));  /* 0093ad3b MOV EAX,dword ptr [EAX + 0x18] */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0093ad3e MOV EDX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + c->r[3] * 4u), (uint32_t)(c->r[0]));  /* 0093ad41 MOV dword ptr [EDX + EBX*0x4],EAX */
    {   /* 0093ad44 INC EBX */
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
    c->eip = 0x93ad45u; recomp_jump(c, 0x93ad07u); return;  /* 0093ad45 JMP 0x93ad07 */
}
__attribute__((noinline)) void fn_0093ad47(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0093ad47 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0093ad4a MOV EDX,dword ptr [ECX + 0x8] */
    {   /* 0093ad4d ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    wr32((c->r[2] + c->r[3] * 4u), (uint32_t)(c->r[0]));  /* 0093ad50 MOV dword ptr [EDX + EBX*0x4],EAX */
    {   /* 0093ad53 INC EBX */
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
    c->eip = 0x93ad54u; recomp_jump(c, 0x93ad07u); return;  /* 0093ad54 JMP 0x93ad07 */
}
__attribute__((noinline)) void fn_0093ad56(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 0093ad56 MOV dword ptr [ESI + 0x8],0x0 */
    c->eip = 0x93ad5du; recomp_jump(c, 0x93ad65u); return;  /* 0093ad5d JMP 0x93ad65 */
}
__attribute__((noinline)) void fn_0093ad5f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0xffffffecu));  /* 0093ad5f MOV EBX,dword ptr [EBP + -0x14] */
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0093ad62 MOV ESI,dword ptr [EBP + 0x8] */
    c->eip = 0x93ad62u; recomp_jump(c, 0x93ad65u); return;
}
__attribute__((noinline)) void fn_0093ad65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x5cu));  /* 0093ad65 MOV EAX,dword ptr [EBX + 0x5c] */
    c->r[2] = rd32((c->r[0] + 0x44u));  /* 0093ad68 MOV EDX,dword ptr [EAX + 0x44] */
    {   /* 0093ad6b ADD EAX,0x40 */
        uint32_t a_ = c->r[0], b_ = 0x40u;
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
    {   /* 0093ad6e TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93ad70u; recomp_jump(c, 0x93ad76u); return; }  /* 0093ad70 JNE 0x93ad76 */
    c->eip = 0x93ad70u; recomp_jump(c, 0x93ad72u); return;
}
__attribute__((noinline)) void fn_0093ad72(X86 *RECOMP_CTX c) {
    {   /* 0093ad72 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93ad74u; recomp_jump(c, 0x93ad8cu); return;  /* 0093ad74 JMP 0x93ad8c */
}
__attribute__((noinline)) void fn_0093ad76(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0093ad76 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0093ad79 SUB ECX,EDX */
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
    c->r[0] = 0x2e8ba2e9u;  /* 0093ad7b MOV EAX,0x2e8ba2e9 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093ad80 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x3u);  /* 0093ad82 SAR EDX,0x3 */
    c->r[0] = c->r[2];  /* 0093ad85 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093ad87 SHR EAX,0x1f */
    {   /* 0093ad8a ADD EAX,EDX */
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
    c->eip = 0x93ad8au; recomp_jump(c, 0x93ad8cu); return;
}
__attribute__((noinline)) void fn_0093ad8c(X86 *RECOMP_CTX c) {
    {   /* 0093ad8c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0093ad8e MOV dword ptr [ESI + 0xc],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x93ad91u; recomp_jump(c, 0x93ae6cu); return; }  /* 0093ad91 JBE 0x93ae6c */
    c->eip = 0x93ad91u; recomp_jump(c, 0x93ad97u); return;
}
__attribute__((noinline)) void fn_0093ad97(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0093ad97 SHL EAX,0x2 */
    {   /* 0093ad9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ad9b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ada0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93ad9bu; recomp_jump(c, 0x93ada0u); return;
}
__attribute__((noinline)) void fn_0093ada0(X86 *RECOMP_CTX c) {
    {   /* 0093ada0 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0093ada3 MOV dword ptr [ESI + 0x10],EAX */
    {   /* 0093ada6 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93ada8u; recomp_jump(c, 0x93adb0u); return;  /* 0093ada8 JMP 0x93adb0 */
}
__attribute__((noinline)) void fn_0093adb0(X86 *RECOMP_CTX c) {
    {   /* 0093adb0 CMP ECX,dword ptr [ESI + 0xc] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0xcu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x93adb3u; recomp_jump(c, 0x93ae73u); return; }  /* 0093adb3 JAE 0x93ae73 */
    c->eip = 0x93adb3u; recomp_jump(c, 0x93adb9u); return;
}
__attribute__((noinline)) void fn_0093adb9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x5cu));  /* 0093adb9 MOV EDX,dword ptr [EBX + 0x5c] */
    c->r[7] = rd32((c->r[2] + 0x44u));  /* 0093adbc MOV EDI,dword ptr [EDX + 0x44] */
    c->r[0] = c->r[1];  /* 0093adbf MOV EAX,ECX */
    c->r[0] = imul2_32_f(c, c->r[0], 0x2cu);  /* 0093adc1 IMUL EAX,EAX,0x2c */
    c->r[2] = rd32((c->r[0] + c->r[7] + 0x18u));  /* 0093adc4 MOV EDX,dword ptr [EAX + EDI*0x1 + 0x18] */
    {   /* 0093adc8 ADD EAX,EDI */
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
    {   /* 0093adca CMP EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x93adcdu; recomp_jump(c, 0x93addbu); return; }  /* 0093adcd JB 0x93addb */
    c->eip = 0x93adcdu; recomp_jump(c, 0x93adcfu); return;
}
__attribute__((noinline)) void fn_0093adcf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0093adcf MOV EAX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0093add2 MOV EDX,dword ptr [ESI + 0x10] */
    wr32((c->r[2] + c->r[1] * 4u), (uint32_t)(c->r[0]));  /* 0093add5 MOV dword ptr [EDX + ECX*0x4],EAX */
    {   /* 0093add8 INC ECX */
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
    c->eip = 0x93add9u; recomp_jump(c, 0x93adb0u); return;  /* 0093add9 JMP 0x93adb0 */
}
__attribute__((noinline)) void fn_0093addb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0093addb MOV EDX,dword ptr [ESI + 0x10] */
    {   /* 0093adde ADD EAX,0x4 */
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
    wr32((c->r[2] + c->r[1] * 4u), (uint32_t)(c->r[0]));  /* 0093ade1 MOV dword ptr [EDX + ECX*0x4],EAX */
    {   /* 0093ade4 INC ECX */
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
    c->eip = 0x93ade5u; recomp_jump(c, 0x93adb0u); return;  /* 0093ade5 JMP 0x93adb0 */
}
__attribute__((noinline)) void fn_0093ae6c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x10u), (uint32_t)(0x0u));  /* 0093ae6c MOV dword ptr [ESI + 0x10],0x0 */
    c->eip = 0x93ae6cu; recomp_jump(c, 0x93ae73u); return;
}
__attribute__((noinline)) void fn_0093ae73(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x50u));  /* 0093ae73 MOV EAX,dword ptr [EBX + 0x50] */
    {   /* 0093ae76 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93ae78u; recomp_jump(c, 0x93ae8bu); return; }  /* 0093ae78 JE 0x93ae8b */
    c->eip = 0x93ae78u; recomp_jump(c, 0x93ae7au); return;
}
__attribute__((noinline)) void fn_0093ae7a(X86 *RECOMP_CTX c) {
    {   /* 0093ae7a CMP dword ptr [EAX + 0x3c],0x10 */
        uint32_t ad_ = (c->r[0] + 0x3cu);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x93ae7eu; recomp_jump(c, 0x93ae85u); return; }  /* 0093ae7e JB 0x93ae85 */
    c->eip = 0x93ae7eu; recomp_jump(c, 0x93ae80u); return;
}
__attribute__((noinline)) void fn_0093ae80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x28u));  /* 0093ae80 MOV EAX,dword ptr [EAX + 0x28] */
    c->eip = 0x93ae83u; recomp_jump(c, 0x93ae88u); return;  /* 0093ae83 JMP 0x93ae88 */
}
__attribute__((noinline)) void fn_0093ae85(X86 *RECOMP_CTX c) {
    {   /* 0093ae85 ADD EAX,0x28 */
        uint32_t a_ = c->r[0], b_ = 0x28u;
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
    c->eip = 0x93ae85u; recomp_jump(c, 0x93ae88u); return;
}
__attribute__((noinline)) void fn_0093ae88(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0093ae88 MOV dword ptr [ESI + 0x18],EAX */
    c->eip = 0x93ae88u; recomp_jump(c, 0x93ae8bu); return;
}
__attribute__((noinline)) void fn_0093ae8b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4cu));  /* 0093ae8b MOV EAX,dword ptr [EBX + 0x4c] */
    {   /* 0093ae8e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93ae90u; recomp_jump(c, 0x93aea3u); return; }  /* 0093ae90 JE 0x93aea3 */
    c->eip = 0x93ae90u; recomp_jump(c, 0x93ae92u); return;
}
__attribute__((noinline)) void fn_0093ae92(X86 *RECOMP_CTX c) {
    {   /* 0093ae92 CMP dword ptr [EAX + 0x30],0x10 */
        uint32_t ad_ = (c->r[0] + 0x30u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x93ae96u; recomp_jump(c, 0x93ae9du); return; }  /* 0093ae96 JB 0x93ae9d */
    c->eip = 0x93ae96u; recomp_jump(c, 0x93ae98u); return;
}
__attribute__((noinline)) void fn_0093ae98(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x1cu));  /* 0093ae98 MOV EAX,dword ptr [EAX + 0x1c] */
    c->eip = 0x93ae9bu; recomp_jump(c, 0x93aea0u); return;  /* 0093ae9b JMP 0x93aea0 */
}
__attribute__((noinline)) void fn_0093ae9d(X86 *RECOMP_CTX c) {
    {   /* 0093ae9d ADD EAX,0x1c */
        uint32_t a_ = c->r[0], b_ = 0x1cu;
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
    c->eip = 0x93ae9du; recomp_jump(c, 0x93aea0u); return;
}
__attribute__((noinline)) void fn_0093aea0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0093aea0 MOV dword ptr [ESI + 0x14],EAX */
    c->eip = 0x93aea0u; recomp_jump(c, 0x93aea3u); return;
}
__attribute__((noinline)) void fn_0093aea3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093aea3 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093aea6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093aea7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093aea8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093aeaf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093aeb0 MOV ESP,EBP */
    {   /* 0093aeb2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093aeb3 RET 0x4 */
}
__attribute__((noinline)) void fn_0093aec0(X86 *RECOMP_CTX c) {
    {   /* 0093aec0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093aec2 PUSH 0x996669 */
        uint32_t v_ = 0x996669u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093aec7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093aecd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093aece MOV dword ptr FS:[0x0],ESP */
    {   /* 0093aed5 SUB ESP,0xc8 */
        uint32_t a_ = c->r[4], b_ = 0xc8u;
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
    c->r[0] = rd32(0xad3404u);  /* 0093aedb MOV EAX,dword ptr [0xad3404] */
    {   /* 0093aee0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093aee1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0093aee2 MOV EBP,ECX */
    wr32((c->r[4] + 0xccu), (uint32_t)(c->r[0]));  /* 0093aee4 MOV dword ptr [ESP + 0xcc],EAX */
    c->r[0] = rd32((c->r[5] + 0x4cu));  /* 0093aeeb MOV EAX,dword ptr [EBP + 0x4c] */
    {   /* 0093aeee XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093aef0 CMP EAX,EBX */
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
    {   /* 0093aef2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093aef3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x93aef4u; recomp_jump(c, 0x93b047u); return; }  /* 0093aef4 JE 0x93b047 */
    c->eip = 0x93aef4u; recomp_jump(c, 0x93aefau); return;
}
__attribute__((noinline)) void fn_0093aefa(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xe8u));  /* 0093aefa MOV ESI,dword ptr [ESP + 0xe8] */
    c->r[1] = c->r[6];  /* 0093af01 MOV ECX,ESI */
    {   /* 0093af03 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93af08u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x93af03u; recomp_jump(c, 0x93af08u); return;
}
__attribute__((noinline)) void fn_0093af08(X86 *RECOMP_CTX c) {
    c->eip = 0x93af08u; recomp_jump(c, 0x93af10u); return;  /* 0093af08 JMP 0x93af10 */
}
__attribute__((noinline)) void fn_0093af10(X86 *RECOMP_CTX c) {
    {   /* 0093af10 ADD EAX,0xffffb1de */
        uint32_t a_ = c->r[0], b_ = 0xffffb1deu;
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
    {   /* 0093af15 CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x93af18u; recomp_jump(c, 0x93b0b7u); return; }  /* 0093af18 JA 0x93b0b7 */
    c->eip = 0x93af18u; recomp_jump(c, 0x93af1eu); return;
}
__attribute__((noinline)) void fn_0093af1e(X86 *RECOMP_CTX c) {
    {   /* 0093af1e JMP dword ptr [EAX*0x4 + 0x93b108] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x93b108u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0093af25(X86 *RECOMP_CTX c) {
    {   /* 0093af25 SUB ESP,0x1c */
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
    c->r[0] = c->r[4];  /* 0093af28 MOV EAX,ESP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[4]));  /* 0093af2a MOV dword ptr [ESP + 0x2c],ESP */
    {   /* 0093af2e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093af2f MOV ECX,ESI */
    {   /* 0093af31 CALL 0x93f130 */
        c->r[4] -= 4; wr32(c->r[4], 0x93af36u);
        recomp_call(c, 0x93f130u);
    }
    c->eip = 0x93af31u; recomp_jump(c, 0x93af36u); return;
}
__attribute__((noinline)) void fn_0093af36(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xd4u);  /* 0093af36 LEA ECX,dword ptr [ESP + 0xd4] */
    {   /* 0093af3d CALL 0x939650 */
        c->r[4] -= 4; wr32(c->r[4], 0x93af42u);
        recomp_call(c, 0x939650u);
    }
    c->eip = 0x93af3du; recomp_jump(c, 0x93af42u); return;
}
__attribute__((noinline)) void fn_0093af42(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0093af42 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0093af46 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xbcu);  /* 0093af47 LEA ECX,dword ptr [ESP + 0xbc] */
    wr32((c->r[4] + 0xe4u), (uint32_t)(c->r[3]));  /* 0093af4e MOV dword ptr [ESP + 0xe4],EBX */
    {   /* 0093af55 CALL 0x9399e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93af5au);
        recomp_call(c, 0x9399e0u);
    }
    c->eip = 0x93af55u; recomp_jump(c, 0x93af5au); return;
}
__attribute__((noinline)) void fn_0093af5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4cu));  /* 0093af5a MOV ECX,dword ptr [EBP + 0x4c] */
    {   /* 0093af5d PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093af5f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093af60 ADD ECX,0x18 */
        uint32_t a_ = c->r[1], b_ = 0x18u;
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
    {   /* 0093af63 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0xecu), (uint8_t)(0x1u));  /* 0093af64 MOV byte ptr [ESP + 0xec],0x1 */
    {   /* 0093af6c CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93af71u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x93af6cu; recomp_jump(c, 0x93af71u); return;
}
__attribute__((noinline)) void fn_0093af71(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0093af71 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[7] = 0x10u;  /* 0093af75 MOV EDI,0x10 */
    {   /* 0093af7a CMP EAX,EDI */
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
    if (c->eflags_cf) { c->eip = 0x93af7cu; recomp_jump(c, 0x93af8bu); return; }  /* 0093af7c JB 0x93af8b */
    c->eip = 0x93af7cu; recomp_jump(c, 0x93af7eu); return;
}
__attribute__((noinline)) void fn_0093af7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0093af7e MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0093af82 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093af83 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93af88u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93af83u; recomp_jump(c, 0x93af88u); return;
}
__attribute__((noinline)) void fn_0093af88(X86 *RECOMP_CTX c) {
    {   /* 0093af88 ADD ESP,0x4 */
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
    c->eip = 0x93af88u; recomp_jump(c, 0x93af8bu); return;
}
__attribute__((noinline)) void fn_0093af8b(X86 *RECOMP_CTX c) {
    {   /* 0093af8b CMP dword ptr [ESP + 0xd0],EDI */
        uint32_t ad_ = (c->r[4] + 0xd0u);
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xfu));  /* 0093af92 MOV dword ptr [ESP + 0x2c],0xf */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 0093af9a MOV dword ptr [ESP + 0x28],EBX */
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[3]));  /* 0093af9e MOV byte ptr [ESP + 0x18],BL */
    wr32((c->r[4] + 0xe0u), (uint32_t)(0xffffffffu));  /* 0093afa2 MOV dword ptr [ESP + 0xe0],0xffffffff */
    if (c->eflags_cf) { c->eip = 0x93afadu; recomp_jump(c, 0x93afbfu); return; }  /* 0093afad JB 0x93afbf */
    c->eip = 0x93afadu; recomp_jump(c, 0x93afafu); return;
}
__attribute__((noinline)) void fn_0093afaf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xbcu));  /* 0093afaf MOV EAX,dword ptr [ESP + 0xbc] */
    {   /* 0093afb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093afb7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93afbcu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93afb7u; recomp_jump(c, 0x93afbcu); return;
}
__attribute__((noinline)) void fn_0093afbc(X86 *RECOMP_CTX c) {
    {   /* 0093afbc ADD ESP,0x4 */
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
    c->eip = 0x93afbcu; recomp_jump(c, 0x93afbfu); return;
}
__attribute__((noinline)) void fn_0093afbf(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xd0u), (uint32_t)(0xfu));  /* 0093afbf MOV dword ptr [ESP + 0xd0],0xf */
    wr32((c->r[4] + 0xccu), (uint32_t)(c->r[3]));  /* 0093afca MOV dword ptr [ESP + 0xcc],EBX */
    wr8((c->r[4] + 0xbcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093afd1 MOV byte ptr [ESP + 0xbc],BL */
    c->eip = 0x93afd8u; recomp_jump(c, 0x93b025u); return;  /* 0093afd8 JMP 0x93b025 */
}
__attribute__((noinline)) void fn_0093afda(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093afda MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[0] + 0x1u);  /* 0093afdc LEA ECX,dword ptr [EAX + 0x1] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0093afdf MOV dword ptr [ESI],ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093afe1 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093afe4 CMP byte ptr [EAX + ECX*0x1],BL */
        uint32_t ad_ = (c->r[0] + c->r[1]);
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093afe7 SETNE DL */
    wr8((c->r[5] + 0x6du), (uint8_t)((uint8_t)c->r[2]));  /* 0093afea MOV byte ptr [EBP + 0x6d],DL */
    c->eip = 0x93afedu; recomp_jump(c, 0x93b025u); return;  /* 0093afed JMP 0x93b025 */
}
__attribute__((noinline)) void fn_0093afef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093afef MOV EAX,dword ptr [ESI] */
    c->r[1] = (c->r[0] + 0x1u);  /* 0093aff1 LEA ECX,dword ptr [EAX + 0x1] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0093aff4 MOV dword ptr [ESI],ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093aff6 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093aff9 CMP byte ptr [EAX + ECX*0x1],BL */
        uint32_t ad_ = (c->r[0] + c->r[1]);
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093affc SETNE DL */
    wr8((c->r[5] + 0x6cu), (uint8_t)((uint8_t)c->r[2]));  /* 0093afff MOV byte ptr [EBP + 0x6c],DL */
    c->eip = 0x93b002u; recomp_jump(c, 0x93b025u); return;  /* 0093b002 JMP 0x93b025 */
}
__attribute__((noinline)) void fn_0093b004(X86 *RECOMP_CTX c) {
    c->r[7] = 0x34u;  /* 0093b004 MOV EDI,0x34 */
    c->r[4] = c->r[4];  /* 0093b009 LEA ESP,dword ptr [ESP] */
    c->eip = 0x93b009u; recomp_jump(c, 0x93b010u); return;
}
__attribute__((noinline)) void fn_0093b010(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093b010 MOV ECX,ESI */
    {   /* 0093b012 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b017u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93b012u; recomp_jump(c, 0x93b017u); return;
}
__attribute__((noinline)) void fn_0093b017(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4cu));  /* 0093b017 MOV EAX,dword ptr [EBP + 0x4c] */
    {   /* 0093b01a FSTP float ptr [EDI + EAX*0x1] */
        wrf32((c->r[7] + c->r[0]), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093b01d ADD EDI,0x4 */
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
    {   /* 0093b020 CMP EDI,0x54 */
        uint32_t a_ = c->r[7], b_ = 0x54u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93b023u; recomp_jump(c, 0x93b010u); return; }  /* 0093b023 JL 0x93b010 */
    c->eip = 0x93b023u; recomp_jump(c, 0x93b025u); return;
}
__attribute__((noinline)) void fn_0093b025(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b025 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b028 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93b02au; recomp_jump(c, 0x93b06eu); return; }  /* 0093b02a JE 0x93b06e */
    c->eip = 0x93b02au; recomp_jump(c, 0x93b02cu); return;
}
__attribute__((noinline)) void fn_0093b02c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0093b02c MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0093b02f SUB EAX,ECX */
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
    {   /* 0093b031 CMP dword ptr [ESI],EAX */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_cf) { c->eip = 0x93b033u; recomp_jump(c, 0x93b06eu); return; }  /* 0093b033 JAE 0x93b06e */
    c->eip = 0x93b033u; recomp_jump(c, 0x93b035u); return;
}
__attribute__((noinline)) void fn_0093b035(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093b035 MOV ECX,ESI */
    {   /* 0093b037 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b03cu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x93b037u; recomp_jump(c, 0x93b03cu); return;
}
__attribute__((noinline)) void fn_0093b03c(X86 *RECOMP_CTX c) {
    {   /* 0093b03c CMP EAX,0x4e21 */
        uint32_t a_ = c->r[0], b_ = 0x4e21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b041u; recomp_jump(c, 0x93af10u); return; }  /* 0093b041 JNE 0x93af10 */
    c->eip = 0x93b041u; recomp_jump(c, 0x93b047u); return;
}
__attribute__((noinline)) void fn_0093b047(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xd8u));  /* 0093b047 MOV ECX,dword ptr [ESP + 0xd8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b04e MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0xd4u));  /* 0093b055 MOV ECX,dword ptr [ESP + 0xd4] */
    {   /* 0093b05c CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x93b061u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x93b05cu; recomp_jump(c, 0x93b061u); return;
}
__attribute__((noinline)) void fn_0093b061(X86 *RECOMP_CTX c) {
    {   /* 0093b061 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b062 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b063 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093b064 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093b065 ADD ESP,0xd4 */
        uint32_t a_ = c->r[4], b_ = 0xd4u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093b06b RET 0x4 */
}
__attribute__((noinline)) void fn_0093b06e(X86 *RECOMP_CTX c) {
    {   /* 0093b06e PUSH 0x3d */
        uint32_t v_ = 0x3du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b070 PUSH 0xa5f720 */
        uint32_t v_ = 0xa5f720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 0093b075 LEA ECX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x50u), (uint32_t)(0xfu));  /* 0093b079 MOV dword ptr [ESP + 0x50],0xf */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[3]));  /* 0093b081 MOV dword ptr [ESP + 0x4c],EBX */
    wr8((c->r[4] + 0x3cu), (uint8_t)((uint8_t)c->r[3]));  /* 0093b085 MOV byte ptr [ESP + 0x3c],BL */
    {   /* 0093b089 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b08eu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93b089u; recomp_jump(c, 0x93b08eu); return;
}
__attribute__((noinline)) void fn_0093b08e(X86 *RECOMP_CTX c) {
    {   /* 0093b08e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 0093b08f LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 0093b093 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x70u);  /* 0093b094 LEA ECX,dword ptr [ESP + 0x70] */
    wr32((c->r[4] + 0xe8u), (uint32_t)(0x3u));  /* 0093b098 MOV dword ptr [ESP + 0xe8],0x3 */
    {   /* 0093b0a3 CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b0a8u);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x93b0a3u; recomp_jump(c, 0x93b0a8u); return;
}
__attribute__((noinline)) void fn_0093b0a8(X86 *RECOMP_CTX c) {
    {   /* 0093b0a8 PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x6cu);  /* 0093b0ad LEA EDX,dword ptr [ESP + 0x6c] */
    {   /* 0093b0b1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b0b2 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x93b0b7u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x93b0b2u; recomp_jump(c, 0x93b0b7u); return;
}
__attribute__((noinline)) void fn_0093b0b7(X86 *RECOMP_CTX c) {
    {   /* 0093b0b7 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b0b9 PUSH 0xa5f700 */
        uint32_t v_ = 0xa5f700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0093b0be LEA ECX,dword ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x6cu), (uint32_t)(0xfu));  /* 0093b0c2 MOV dword ptr [ESP + 0x6c],0xf */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[3]));  /* 0093b0ca MOV dword ptr [ESP + 0x68],EBX */
    wr8((c->r[4] + 0x58u), (uint8_t)((uint8_t)c->r[3]));  /* 0093b0ce MOV byte ptr [ESP + 0x58],BL */
    {   /* 0093b0d2 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b0d7u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93b0d2u; recomp_jump(c, 0x93b0d7u); return;
}
__attribute__((noinline)) void fn_0093b0d7(X86 *RECOMP_CTX c) {
    {   /* 0093b0d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x50u);  /* 0093b0d8 LEA EAX,dword ptr [ESP + 0x50] */
    {   /* 0093b0dc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x98u);  /* 0093b0dd LEA ECX,dword ptr [ESP + 0x98] */
    wr32((c->r[4] + 0xe8u), (uint32_t)(0x2u));  /* 0093b0e4 MOV dword ptr [ESP + 0xe8],0x2 */
    {   /* 0093b0ef CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b0f4u);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x93b0efu; recomp_jump(c, 0x93b0f4u); return;
}
__attribute__((noinline)) void fn_0093b0f4(X86 *RECOMP_CTX c) {
    {   /* 0093b0f4 PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x94u);  /* 0093b0f9 LEA ECX,dword ptr [ESP + 0x94] */
    {   /* 0093b100 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b101 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x93b106u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x93b101u; recomp_jump(c, 0x93b106u); return;
}
__attribute__((noinline)) void fn_0093b120(X86 *RECOMP_CTX c) {
    {   /* 0093b120 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093b121 MOV EBP,ESP */
    {   /* 0093b123 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b125 PUSH 0x996680 */
        uint32_t v_ = 0x996680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093b12a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093b130 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093b131 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093b138 SUB ESP,0xc */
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
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0093b13b MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0093b13e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b13f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093b140 MOV ESI,ECX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0093b142 MOV CL,byte ptr [EAX] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093b144 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0093b147 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093b149 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093b14a MOV dword ptr [EBP + -0x10],ESP */
    wr8((c->r[5] + 0x13u), (uint8_t)((uint8_t)c->r[1]));  /* 0093b14d MOV byte ptr [EBP + 0x13],CL */
    if (!c->eflags_zf) { c->eip = 0x93b150u; recomp_jump(c, 0x93b156u); return; }  /* 0093b150 JNE 0x93b156 */
    c->eip = 0x93b150u; recomp_jump(c, 0x93b152u); return;
}
__attribute__((noinline)) void fn_0093b152(X86 *RECOMP_CTX c) {
    {   /* 0093b152 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b154u; recomp_jump(c, 0x93b160u); return;  /* 0093b154 JMP 0x93b160 */
}
__attribute__((noinline)) void fn_0093b156(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0093b156 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0093b159 SUB ECX,EAX */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093b15b MOV dword ptr [EBP + -0x14],ECX */
    c->r[2] = c->r[1];  /* 0093b15e MOV EDX,ECX */
    c->eip = 0x93b15eu; recomp_jump(c, 0x93b160u); return;
}
__attribute__((noinline)) void fn_0093b160(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0093b160 MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0093b163 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93b165u; recomp_jump(c, 0x93b33cu); return; }  /* 0093b165 JE 0x93b33c */
    c->eip = 0x93b165u; recomp_jump(c, 0x93b16bu); return;
}
__attribute__((noinline)) void fn_0093b16b(X86 *RECOMP_CTX c) {
    {   /* 0093b16b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b16du; recomp_jump(c, 0x93b173u); return; }  /* 0093b16d JNE 0x93b173 */
    c->eip = 0x93b16du; recomp_jump(c, 0x93b16fu); return;
}
__attribute__((noinline)) void fn_0093b16f(X86 *RECOMP_CTX c) {
    {   /* 0093b16f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b171u; recomp_jump(c, 0x93b178u); return;  /* 0093b171 JMP 0x93b178 */
}
__attribute__((noinline)) void fn_0093b173(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b173 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b176 SUB ECX,EAX */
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
    c->eip = 0x93b176u; recomp_jump(c, 0x93b178u); return;
}
__attribute__((noinline)) void fn_0093b178(X86 *RECOMP_CTX c) {
    {   /* 0093b178 OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093b17b SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    {   /* 0093b17d CMP EDI,EBX */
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
    if (!c->eflags_cf) { c->eip = 0x93b17fu; recomp_jump(c, 0x93b188u); return; }  /* 0093b17f JAE 0x93b188 */
    c->eip = 0x93b17fu; recomp_jump(c, 0x93b181u); return;
}
__attribute__((noinline)) void fn_0093b181(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093b181 MOV ECX,ESI */
    {   /* 0093b183 CALL 0x9396b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b188u);
        recomp_call(c, 0x9396b0u);
    }
    c->eip = 0x93b183u; recomp_jump(c, 0x93b188u); return;
}
__attribute__((noinline)) void fn_0093b188(X86 *RECOMP_CTX c) {
    {   /* 0093b188 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b18au; recomp_jump(c, 0x93b190u); return; }  /* 0093b18a JNE 0x93b190 */
    c->eip = 0x93b18au; recomp_jump(c, 0x93b18cu); return;
}
__attribute__((noinline)) void fn_0093b18c(X86 *RECOMP_CTX c) {
    {   /* 0093b18c XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b18eu; recomp_jump(c, 0x93b195u); return;  /* 0093b18e JMP 0x93b195 */
}
__attribute__((noinline)) void fn_0093b190(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b190 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b193 SUB ECX,EAX */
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
    c->eip = 0x93b193u; recomp_jump(c, 0x93b195u); return;
}
__attribute__((noinline)) void fn_0093b195(X86 *RECOMP_CTX c) {
    {   /* 0093b195 ADD ECX,EBX */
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
    {   /* 0093b197 CMP EDX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x93b199u; recomp_jump(c, 0x93b29fu); return; }  /* 0093b199 JAE 0x93b29f */
    c->eip = 0x93b199u; recomp_jump(c, 0x93b19fu); return;
}
__attribute__((noinline)) void fn_0093b19f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 0093b19f MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1u);  /* 0093b1a1 SHR ECX,0x1 */
    {   /* 0093b1a3 OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093b1a6 SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    {   /* 0093b1a8 CMP EDI,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x93b1aau; recomp_jump(c, 0x93b1b8u); return; }  /* 0093b1aa JAE 0x93b1b8 */
    c->eip = 0x93b1aau; recomp_jump(c, 0x93b1acu); return;
}
__attribute__((noinline)) void fn_0093b1ac(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(0x0u));  /* 0093b1ac MOV dword ptr [EBP + -0x14],0x0 */
    c->r[2] = rd32((c->r[5] + 0xffffffecu));  /* 0093b1b3 MOV EDX,dword ptr [EBP + -0x14] */
    c->eip = 0x93b1b6u; recomp_jump(c, 0x93b1bdu); return;  /* 0093b1b6 JMP 0x93b1bd */
}
__attribute__((noinline)) void fn_0093b1b8(X86 *RECOMP_CTX c) {
    {   /* 0093b1b8 ADD EDX,ECX */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[2]));  /* 0093b1ba MOV dword ptr [EBP + -0x14],EDX */
    c->eip = 0x93b1bau; recomp_jump(c, 0x93b1bdu); return;
}
__attribute__((noinline)) void fn_0093b1bd(X86 *RECOMP_CTX c) {
    {   /* 0093b1bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b1bfu; recomp_jump(c, 0x93b1c5u); return; }  /* 0093b1bf JNE 0x93b1c5 */
    c->eip = 0x93b1bfu; recomp_jump(c, 0x93b1c1u); return;
}
__attribute__((noinline)) void fn_0093b1c1(X86 *RECOMP_CTX c) {
    {   /* 0093b1c1 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b1c3u; recomp_jump(c, 0x93b1cau); return;  /* 0093b1c3 JMP 0x93b1ca */
}
__attribute__((noinline)) void fn_0093b1c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b1c5 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b1c8 SUB ECX,EAX */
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
    c->eip = 0x93b1c8u; recomp_jump(c, 0x93b1cau); return;
}
__attribute__((noinline)) void fn_0093b1ca(X86 *RECOMP_CTX c) {
    {   /* 0093b1ca ADD ECX,EBX */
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
    {   /* 0093b1cc CMP EDX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x93b1ceu; recomp_jump(c, 0x93b1e4u); return; }  /* 0093b1ce JAE 0x93b1e4 */
    c->eip = 0x93b1ceu; recomp_jump(c, 0x93b1d0u); return;
}
__attribute__((noinline)) void fn_0093b1d0(X86 *RECOMP_CTX c) {
    {   /* 0093b1d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b1d2u; recomp_jump(c, 0x93b1d8u); return; }  /* 0093b1d2 JNE 0x93b1d8 */
    c->eip = 0x93b1d2u; recomp_jump(c, 0x93b1d4u); return;
}
__attribute__((noinline)) void fn_0093b1d4(X86 *RECOMP_CTX c) {
    {   /* 0093b1d4 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b1d6u; recomp_jump(c, 0x93b1ddu); return;  /* 0093b1d6 JMP 0x93b1dd */
}
__attribute__((noinline)) void fn_0093b1d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b1d8 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b1db SUB ECX,EAX */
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
    c->eip = 0x93b1dbu; recomp_jump(c, 0x93b1ddu); return;
}
__attribute__((noinline)) void fn_0093b1dd(X86 *RECOMP_CTX c) {
    {   /* 0093b1dd ADD ECX,EBX */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093b1df MOV dword ptr [EBP + -0x14],ECX */
    c->r[2] = c->r[1];  /* 0093b1e2 MOV EDX,ECX */
    c->eip = 0x93b1e2u; recomp_jump(c, 0x93b1e4u); return;
}
__attribute__((noinline)) void fn_0093b1e4(X86 *RECOMP_CTX c) {
    {   /* 0093b1e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b1e5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b1eau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93b1e5u; recomp_jump(c, 0x93b1eau); return;
}
__attribute__((noinline)) void fn_0093b1ea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0093b1ea MOV ECX,dword ptr [ESI + 0x4] */
    wr8((c->r[5] + 0xffffffe8u), (uint8_t)(0x0u));  /* 0093b1ed MOV byte ptr [EBP + -0x18],0x0 */
    c->r[2] = rd32((c->r[5] + 0xffffffe8u));  /* 0093b1f1 MOV EDX,dword ptr [EBP + -0x18] */
    {   /* 0093b1f4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b1f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b1f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0093b1f7 MOV dword ptr [EBP + 0xc],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093b1fa MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0093b1fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b1fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093b1ff MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0093b206 CALL 0x54bb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b20bu);
        recomp_call(c, 0x54bb80u);
    }
    c->eip = 0x93b206u; recomp_jump(c, 0x93b20bu); return;
}
__attribute__((noinline)) void fn_0093b20b(X86 *RECOMP_CTX c) {
    {   /* 0093b20b ADD ESP,0x18 */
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
    wr8((c->r[5] + 0xffffffe8u), (uint8_t)(0x0u));  /* 0093b20e MOV byte ptr [EBP + -0x18],0x0 */
    c->r[1] = rd32((c->r[5] + 0xffffffe8u));  /* 0093b212 MOV ECX,dword ptr [EBP + -0x18] */
    {   /* 0093b215 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b216 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[5] + 0x13u);  /* 0093b217 LEA EDX,dword ptr [EBP + 0x13] */
    {   /* 0093b21a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0093b21b MOV EDI,EAX */
    {   /* 0093b21d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b21e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b21f CALL 0x958560 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b224u);
        recomp_call(c, 0x958560u);
    }
    c->eip = 0x93b21fu; recomp_jump(c, 0x93b224u); return;
}
__attribute__((noinline)) void fn_0093b224(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093b224 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0093b227 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0093b22a ADD ESP,0x14 */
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
    wr8((c->r[5] + 0x10u), (uint8_t)(0x0u));  /* 0093b22d MOV byte ptr [EBP + 0x10],0x0 */
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0093b231 MOV ECX,dword ptr [EBP + 0x10] */
    {   /* 0093b234 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b235 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b236 ADD EDI,EBX */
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
    {   /* 0093b238 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b239 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b23a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b23b CALL 0x54bb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b240u);
        recomp_call(c, 0x54bb80u);
    }
    c->eip = 0x93b23bu; recomp_jump(c, 0x93b240u); return;
}
__attribute__((noinline)) void fn_0093b240(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0093b240 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0093b243 ADD ESP,0x14 */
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
    {   /* 0093b246 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b248u; recomp_jump(c, 0x93b24eu); return; }  /* 0093b248 JNE 0x93b24e */
    c->eip = 0x93b248u; recomp_jump(c, 0x93b24au); return;
}
__attribute__((noinline)) void fn_0093b24a(X86 *RECOMP_CTX c) {
    {   /* 0093b24a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b24cu; recomp_jump(c, 0x93b253u); return;  /* 0093b24c JMP 0x93b253 */
}
__attribute__((noinline)) void fn_0093b24e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093b24e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0093b251 SUB EAX,ECX */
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
    c->eip = 0x93b251u; recomp_jump(c, 0x93b253u); return;
}
__attribute__((noinline)) void fn_0093b253(X86 *RECOMP_CTX c) {
    {   /* 0093b253 ADD EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    {   /* 0093b255 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93b257u; recomp_jump(c, 0x93b262u); return; }  /* 0093b257 JE 0x93b262 */
    c->eip = 0x93b257u; recomp_jump(c, 0x93b259u); return;
}
__attribute__((noinline)) void fn_0093b259(X86 *RECOMP_CTX c) {
    {   /* 0093b259 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b25a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b25fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93b25au; recomp_jump(c, 0x93b25fu); return;
}
__attribute__((noinline)) void fn_0093b25f(X86 *RECOMP_CTX c) {
    {   /* 0093b25f ADD ESP,0x4 */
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
    c->eip = 0x93b25fu; recomp_jump(c, 0x93b262u); return;
}
__attribute__((noinline)) void fn_0093b262(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0093b262 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[1] = rd32((c->r[5] + 0xffffffecu));  /* 0093b265 MOV ECX,dword ptr [EBP + -0x14] */
    c->r[2] = (c->r[0] + c->r[1]);  /* 0093b268 LEA EDX,dword ptr [EAX + ECX*0x1] */
    c->r[1] = (c->r[0] + c->r[3]);  /* 0093b26b LEA ECX,dword ptr [EAX + EBX*0x1] */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 0093b26e MOV dword ptr [ESI + 0xc],EDX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0093b271 MOV dword ptr [ESI + 0x8],ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0093b274 MOV dword ptr [ESI + 0x4],EAX */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b277 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b27a MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b281 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b282 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b283 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b284 MOV ESP,EBP */
    {   /* 0093b286 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093b287 RET 0xc */
}
__attribute__((noinline)) void fn_0093b29f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0093b29f MOV EDI,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093b2a2 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = c->r[7];  /* 0093b2a5 MOV ECX,EDI */
    {   /* 0093b2a7 SUB ECX,EAX */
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
    {   /* 0093b2a9 CMP ECX,EBX */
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
    if (!c->eflags_cf) { c->eip = 0x93b2abu; recomp_jump(c, 0x93b307u); return; }  /* 0093b2ab JAE 0x93b307 */
    c->eip = 0x93b2abu; recomp_jump(c, 0x93b2adu); return;
}
__attribute__((noinline)) void fn_0093b2ad(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + c->r[3]);  /* 0093b2ad LEA EDX,dword ptr [EAX + EBX*0x1] */
    {   /* 0093b2b0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b2b1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b2b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093b2b3 MOV ECX,ESI */
    {   /* 0093b2b5 CALL 0x54bfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b2bau);
        recomp_call(c, 0x54bfb0u);
    }
    c->eip = 0x93b2b5u; recomp_jump(c, 0x93b2bau); return;
}
__attribute__((noinline)) void fn_0093b2ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093b2ba MOV EAX,dword ptr [ESI + 0x8] */
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0093b2bd MOV EDI,dword ptr [EBP + 0x8] */
    c->r[2] = c->r[7];  /* 0093b2c0 MOV EDX,EDI */
    c->r[1] = (c->r[5] + 0x13u);  /* 0093b2c2 LEA ECX,dword ptr [EBP + 0x13] */
    {   /* 0093b2c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b2c6 SUB EDX,EAX */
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
    {   /* 0093b2c8 ADD EDX,EBX */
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
    {   /* 0093b2ca PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b2cb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093b2cc MOV ECX,ESI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x2u));  /* 0093b2ce MOV dword ptr [EBP + -0x4],0x2 */
    {   /* 0093b2d5 CALL 0x9393a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b2dau);
        recomp_call(c, 0x9393a0u);
    }
    c->eip = 0x93b2d5u; recomp_jump(c, 0x93b2dau); return;
}
__attribute__((noinline)) void fn_0093b2da(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0093b2da MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0093b2dd ADD EDX,EBX */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0093b2df MOV dword ptr [ESI + 0x8],EDX */
    c->r[6] = c->r[2];  /* 0093b2e2 MOV ESI,EDX */
    c->r[0] = (c->r[5] + 0x13u);  /* 0093b2e4 LEA EAX,dword ptr [EBP + 0x13] */
    {   /* 0093b2e7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b2e8 SUB ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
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
    {   /* 0093b2ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b2eb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b2ec CALL 0x938050 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b2f1u);
        recomp_call(c, 0x938050u);
    }
    c->eip = 0x93b2ecu; recomp_jump(c, 0x93b2f1u); return;
}
__attribute__((noinline)) void fn_0093b2f1(X86 *RECOMP_CTX c) {
    {   /* 0093b2f1 ADD ESP,0xc */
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
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b2f4 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b2f7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b2fe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b2ff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b300 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b301 MOV ESP,EBP */
    {   /* 0093b303 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093b304 RET 0xc */
}
__attribute__((noinline)) void fn_0093b307(X86 *RECOMP_CTX c) {
    {   /* 0093b307 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093b308 MOV ECX,EDI */
    {   /* 0093b30a SUB ECX,EBX */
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
    {   /* 0093b30c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b30d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093b30e MOV ECX,ESI */
    {   /* 0093b310 CALL 0x54bfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b315u);
        recomp_call(c, 0x54bfb0u);
    }
    c->eip = 0x93b310u; recomp_jump(c, 0x93b315u); return;
}
__attribute__((noinline)) void fn_0093b315(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0093b315 MOV dword ptr [ESI + 0x8],EAX */
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0093b318 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[0] = c->r[7];  /* 0093b31b MOV EAX,EDI */
    {   /* 0093b31d SUB EAX,ESI */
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
    {   /* 0093b31f SUB EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 0093b321 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b322 SUB EDI,EAX */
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
    {   /* 0093b324 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b325 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b326 CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b32bu);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x93b326u; recomp_jump(c, 0x93b32bu); return;
}
__attribute__((noinline)) void fn_0093b32b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x13u);  /* 0093b32b LEA EDX,dword ptr [EBP + 0x13] */
    {   /* 0093b32e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + c->r[3]);  /* 0093b32f LEA EAX,dword ptr [ESI + EBX*0x1] */
    {   /* 0093b332 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b333 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b334 CALL 0x938050 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b339u);
        recomp_call(c, 0x938050u);
    }
    c->eip = 0x93b334u; recomp_jump(c, 0x93b339u); return;
}
__attribute__((noinline)) void fn_0093b339(X86 *RECOMP_CTX c) {
    {   /* 0093b339 ADD ESP,0x18 */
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
    c->eip = 0x93b339u; recomp_jump(c, 0x93b33cu); return;
}
__attribute__((noinline)) void fn_0093b33c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b33c MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093b33f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b340 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b341 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b348 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b349 MOV ESP,EBP */
    {   /* 0093b34b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093b34c RET 0xc */
}
__attribute__((noinline)) void fn_0093b350(X86 *RECOMP_CTX c) {
    {   /* 0093b350 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0093b351 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0093b355 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093b356 MOV ESI,ECX */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0093b358 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0093b35b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[0]);  /* 0093b35d MOV ECX,dword ptr [EAX] */
    {   /* 0093b35f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0093b360 MOV dword ptr [ESP + 0x18],ECX */
    if (!c->eflags_zf) { c->eip = 0x93b364u; recomp_jump(c, 0x93b36au); return; }  /* 0093b364 JNE 0x93b36a */
    c->eip = 0x93b364u; recomp_jump(c, 0x93b366u); return;
}
__attribute__((noinline)) void fn_0093b366(X86 *RECOMP_CTX c) {
    {   /* 0093b366 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b368u; recomp_jump(c, 0x93b372u); return;  /* 0093b368 JMP 0x93b372 */
}
__attribute__((noinline)) void fn_0093b36a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0093b36a MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0093b36d SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093b36f SAR EAX,0x2 */
    c->eip = 0x93b36fu; recomp_jump(c, 0x93b372u); return;
}
__attribute__((noinline)) void fn_0093b372(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0093b372 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0093b376 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93b378u; recomp_jump(c, 0x93b52au); return; }  /* 0093b378 JE 0x93b52a */
    c->eip = 0x93b378u; recomp_jump(c, 0x93b37eu); return;
}
__attribute__((noinline)) void fn_0093b37e(X86 *RECOMP_CTX c) {
    {   /* 0093b37e TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b380u; recomp_jump(c, 0x93b386u); return; }  /* 0093b380 JNE 0x93b386 */
    c->eip = 0x93b380u; recomp_jump(c, 0x93b382u); return;
}
__attribute__((noinline)) void fn_0093b382(X86 *RECOMP_CTX c) {
    {   /* 0093b382 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b384u; recomp_jump(c, 0x93b38eu); return;  /* 0093b384 JMP 0x93b38e */
}
__attribute__((noinline)) void fn_0093b386(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b386 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b389 SUB ECX,EDX */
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
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0093b38b SAR ECX,0x2 */
    c->eip = 0x93b38bu; recomp_jump(c, 0x93b38eu); return;
}
__attribute__((noinline)) void fn_0093b38e(X86 *RECOMP_CTX c) {
    {   /* 0093b38e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = 0x3fffffffu;  /* 0093b38f MOV EBX,0x3fffffff */
    {   /* 0093b394 SUB EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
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
    {   /* 0093b396 CMP EBX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x93b398u; recomp_jump(c, 0x93b3a1u); return; }  /* 0093b398 JAE 0x93b3a1 */
    c->eip = 0x93b398u; recomp_jump(c, 0x93b39au); return;
}
__attribute__((noinline)) void fn_0093b39a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093b39a MOV ECX,ESI */
    {   /* 0093b39c CALL 0x9396b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b3a1u);
        recomp_call(c, 0x9396b0u);
    }
    c->eip = 0x93b39cu; recomp_jump(c, 0x93b3a1u); return;
}
__attribute__((noinline)) void fn_0093b3a1(X86 *RECOMP_CTX c) {
    {   /* 0093b3a1 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b3a3u; recomp_jump(c, 0x93b3a9u); return; }  /* 0093b3a3 JNE 0x93b3a9 */
    c->eip = 0x93b3a3u; recomp_jump(c, 0x93b3a5u); return;
}
__attribute__((noinline)) void fn_0093b3a5(X86 *RECOMP_CTX c) {
    {   /* 0093b3a5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b3a7u; recomp_jump(c, 0x93b3b1u); return;  /* 0093b3a7 JMP 0x93b3b1 */
}
__attribute__((noinline)) void fn_0093b3a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b3a9 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b3ac SUB ECX,EDX */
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
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0093b3ae SAR ECX,0x2 */
    c->eip = 0x93b3aeu; recomp_jump(c, 0x93b3b1u); return;
}
__attribute__((noinline)) void fn_0093b3b1(X86 *RECOMP_CTX c) {
    {   /* 0093b3b1 ADD ECX,EDI */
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
    {   /* 0093b3b3 CMP EAX,ECX */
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
    {   /* 0093b3b5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x93b3b6u; recomp_jump(c, 0x93b492u); return; }  /* 0093b3b6 JAE 0x93b492 */
    c->eip = 0x93b3b6u; recomp_jump(c, 0x93b3bcu); return;
}
__attribute__((noinline)) void fn_0093b3bc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093b3bc MOV ECX,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x1u);  /* 0093b3be SHR ECX,0x1 */
    c->r[3] = 0x3fffffffu;  /* 0093b3c0 MOV EBX,0x3fffffff */
    {   /* 0093b3c5 SUB EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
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
    {   /* 0093b3c7 CMP EBX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x93b3c9u; recomp_jump(c, 0x93b3cfu); return; }  /* 0093b3c9 JAE 0x93b3cf */
    c->eip = 0x93b3c9u; recomp_jump(c, 0x93b3cbu); return;
}
__attribute__((noinline)) void fn_0093b3cb(X86 *RECOMP_CTX c) {
    {   /* 0093b3cb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b3cdu; recomp_jump(c, 0x93b3d1u); return;  /* 0093b3cd JMP 0x93b3d1 */
}
__attribute__((noinline)) void fn_0093b3cf(X86 *RECOMP_CTX c) {
    {   /* 0093b3cf ADD EAX,ECX */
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
    c->eip = 0x93b3cfu; recomp_jump(c, 0x93b3d1u); return;
}
__attribute__((noinline)) void fn_0093b3d1(X86 *RECOMP_CTX c) {
    {   /* 0093b3d1 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b3d3u; recomp_jump(c, 0x93b3d9u); return; }  /* 0093b3d3 JNE 0x93b3d9 */
    c->eip = 0x93b3d3u; recomp_jump(c, 0x93b3d5u); return;
}
__attribute__((noinline)) void fn_0093b3d5(X86 *RECOMP_CTX c) {
    {   /* 0093b3d5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b3d7u; recomp_jump(c, 0x93b3e1u); return;  /* 0093b3d7 JMP 0x93b3e1 */
}
__attribute__((noinline)) void fn_0093b3d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b3d9 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b3dc SUB ECX,EDX */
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
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0093b3de SAR ECX,0x2 */
    c->eip = 0x93b3deu; recomp_jump(c, 0x93b3e1u); return;
}
__attribute__((noinline)) void fn_0093b3e1(X86 *RECOMP_CTX c) {
    {   /* 0093b3e1 ADD ECX,EDI */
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
    {   /* 0093b3e3 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x93b3e5u; recomp_jump(c, 0x93b3f9u); return; }  /* 0093b3e5 JAE 0x93b3f9 */
    c->eip = 0x93b3e5u; recomp_jump(c, 0x93b3e7u); return;
}
__attribute__((noinline)) void fn_0093b3e7(X86 *RECOMP_CTX c) {
    {   /* 0093b3e7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b3e9u; recomp_jump(c, 0x93b3efu); return; }  /* 0093b3e9 JNE 0x93b3ef */
    c->eip = 0x93b3e9u; recomp_jump(c, 0x93b3ebu); return;
}
__attribute__((noinline)) void fn_0093b3eb(X86 *RECOMP_CTX c) {
    {   /* 0093b3eb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b3edu; recomp_jump(c, 0x93b3f7u); return;  /* 0093b3ed JMP 0x93b3f7 */
}
__attribute__((noinline)) void fn_0093b3ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093b3ef MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0093b3f2 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093b3f4 SAR EAX,0x2 */
    c->eip = 0x93b3f4u; recomp_jump(c, 0x93b3f7u); return;
}
__attribute__((noinline)) void fn_0093b3f7(X86 *RECOMP_CTX c) {
    {   /* 0093b3f7 ADD EAX,EDI */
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
    c->eip = 0x93b3f7u; recomp_jump(c, 0x93b3f9u); return;
}
__attribute__((noinline)) void fn_0093b3f9(X86 *RECOMP_CTX c) {
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0093b3f9 SHL EAX,0x2 */
    {   /* 0093b3fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093b3fd MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0093b401 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b406u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93b401u; recomp_jump(c, 0x93b406u); return;
}
__attribute__((noinline)) void fn_0093b406(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0093b406 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0093b409 MOV EBX,dword ptr [ESP + 0x1c] */
    c->r[2] = c->r[0];  /* 0093b40d MOV EDX,EAX */
    c->r[0] = c->r[3];  /* 0093b40f MOV EAX,EBX */
    {   /* 0093b411 SUB EAX,ECX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093b413 SAR EAX,0x2 */
    c->r[5] = c->r[0] * 4u;  /* 0093b416 LEA EBP,dword ptr [EAX*0x4] */
    {   /* 0093b41d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b41e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b41f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0093b420 MOV dword ptr [ESP + 0x20],EDX */
    {   /* 0093b424 CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b429u);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x93b424u; recomp_jump(c, 0x93b429u); return;
}
__attribute__((noinline)) void fn_0093b429(X86 *RECOMP_CTX c) {
    {   /* 0093b429 ADD ESP,0x10 */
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
    c->r[2] = (c->r[4] + 0x20u);  /* 0093b42c LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0093b430 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b431 ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    {   /* 0093b433 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b434 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093b435 MOV ECX,ESI */
    {   /* 0093b437 CALL 0x94fbd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b43cu);
        recomp_call(c, 0x94fbd0u);
    }
    c->eip = 0x93b437u; recomp_jump(c, 0x93b43cu); return;
}
__attribute__((noinline)) void fn_0093b43c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b43c MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b43f SUB ECX,EBX */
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
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0093b441 SAR ECX,0x2 */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 0093b444 SHL ECX,0x2 */
    {   /* 0093b447 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b448 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b449 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b44a CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b44fu);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x93b44au; recomp_jump(c, 0x93b44fu); return;
}
__attribute__((noinline)) void fn_0093b44f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093b44f MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0093b452 ADD ESP,0xc */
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
    {   /* 0093b455 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b457u; recomp_jump(c, 0x93b45du); return; }  /* 0093b457 JNE 0x93b45d */
    c->eip = 0x93b457u; recomp_jump(c, 0x93b459u); return;
}
__attribute__((noinline)) void fn_0093b459(X86 *RECOMP_CTX c) {
    {   /* 0093b459 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b45bu; recomp_jump(c, 0x93b465u); return;  /* 0093b45b JMP 0x93b465 */
}
__attribute__((noinline)) void fn_0093b45d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b45d MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093b460 SUB ECX,EAX */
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
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0093b462 SAR ECX,0x2 */
    c->eip = 0x93b462u; recomp_jump(c, 0x93b465u); return;
}
__attribute__((noinline)) void fn_0093b465(X86 *RECOMP_CTX c) {
    {   /* 0093b465 ADD EDI,ECX */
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
    {   /* 0093b467 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93b469u; recomp_jump(c, 0x93b474u); return; }  /* 0093b469 JE 0x93b474 */
    c->eip = 0x93b469u; recomp_jump(c, 0x93b46bu); return;
}
__attribute__((noinline)) void fn_0093b46b(X86 *RECOMP_CTX c) {
    {   /* 0093b46b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b46c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b471u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93b46cu; recomp_jump(c, 0x93b471u); return;
}
__attribute__((noinline)) void fn_0093b471(X86 *RECOMP_CTX c) {
    {   /* 0093b471 ADD ESP,0x4 */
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
    c->eip = 0x93b471u; recomp_jump(c, 0x93b474u); return;
}
__attribute__((noinline)) void fn_0093b474(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0093b474 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0093b478 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 0093b47c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093b47d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = (c->r[0] + c->r[7] * 4u);  /* 0093b47e LEA ECX,dword ptr [EAX + EDI*0x4] */
    {   /* 0093b481 ADD EDX,EAX */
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
    {   /* 0093b483 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 0093b484 MOV dword ptr [ESI + 0xc],EDX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0093b487 MOV dword ptr [ESI + 0x8],ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0093b48a MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0093b48d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b48e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093b48f RET 0xc */
}
__attribute__((noinline)) void fn_0093b492(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x8u));  /* 0093b492 MOV EBP,dword ptr [ESI + 0x8] */
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 0093b495 MOV EBX,dword ptr [ESP + 0x18] */
    c->r[2] = c->r[5];  /* 0093b499 MOV EDX,EBP */
    {   /* 0093b49b SUB EDX,EBX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x2u);  /* 0093b49d SAR EDX,0x2 */
    {   /* 0093b4a0 CMP EDX,EDI */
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
    c->r[0] = c->r[7] * 4u;  /* 0093b4a2 LEA EAX,dword ptr [EDI*0x4] */
    c->r[1] = c->r[6];  /* 0093b4a9 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0093b4ab MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_cf) { c->eip = 0x93b4afu; recomp_jump(c, 0x93b4fcu); return; }  /* 0093b4af JAE 0x93b4fc */
    c->eip = 0x93b4afu; recomp_jump(c, 0x93b4b1u); return;
}
__attribute__((noinline)) void fn_0093b4b1(X86 *RECOMP_CTX c) {
    {   /* 0093b4b1 ADD EAX,EBX */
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
    {   /* 0093b4b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b4b4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b4b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b4b6 CALL 0x93ffa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b4bbu);
        recomp_call(c, 0x93ffa0u);
    }
    c->eip = 0x93b4b6u; recomp_jump(c, 0x93b4bbu); return;
}
__attribute__((noinline)) void fn_0093b4bb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093b4bb MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = c->r[0];  /* 0093b4be MOV EDX,EAX */
    {   /* 0093b4c0 SUB EDX,EBX */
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
    c->r[1] = (c->r[4] + 0x20u);  /* 0093b4c2 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0093b4c6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0x2u);  /* 0093b4c7 SAR EDX,0x2 */
    {   /* 0093b4ca SUB EDI,EDX */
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
    {   /* 0093b4cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b4cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093b4ce MOV ECX,ESI */
    {   /* 0093b4d0 CALL 0x94fbd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b4d5u);
        recomp_call(c, 0x94fbd0u);
    }
    c->eip = 0x93b4d0u; recomp_jump(c, 0x93b4d5u); return;
}
__attribute__((noinline)) void fn_0093b4d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093b4d5 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0093b4d8 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0093b4dc ADD ECX,EAX */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0093b4de MOV dword ptr [ESI + 0x8],ECX */
    c->r[6] = c->r[1];  /* 0093b4e1 MOV ESI,ECX */
    c->r[1] = (c->r[4] + 0x20u);  /* 0093b4e3 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0093b4e7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b4e8 SUB ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    {   /* 0093b4ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b4eb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b4ec CALL 0x84f6c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b4f1u);
        recomp_call(c, 0x84f6c0u);
    }
    c->eip = 0x93b4ecu; recomp_jump(c, 0x93b4f1u); return;
}
__attribute__((noinline)) void fn_0093b4f1(X86 *RECOMP_CTX c) {
    {   /* 0093b4f1 ADD ESP,0xc */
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
    {   /* 0093b4f4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093b4f5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093b4f6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b4f7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b4f8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093b4f9 RET 0xc */
}
__attribute__((noinline)) void fn_0093b4fc(X86 *RECOMP_CTX c) {
    {   /* 0093b4fc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[5];  /* 0093b4fd MOV EDI,EBP */
    {   /* 0093b4ff SUB EDI,EAX */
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
    {   /* 0093b501 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b502 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b503 CALL 0x93ffa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b508u);
        recomp_call(c, 0x93ffa0u);
    }
    c->eip = 0x93b503u; recomp_jump(c, 0x93b508u); return;
}
__attribute__((noinline)) void fn_0093b508(X86 *RECOMP_CTX c) {
    {   /* 0093b508 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b509 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b50a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0093b50b MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0093b50e CALL 0x94fb40 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b513u);
        recomp_call(c, 0x94fb40u);
    }
    c->eip = 0x93b50eu; recomp_jump(c, 0x93b513u); return;
}
__attribute__((noinline)) void fn_0093b513(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0093b513 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[2] = (c->r[4] + 0x2cu);  /* 0093b517 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 0093b51b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b51c ADD EAX,EBX */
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
    {   /* 0093b51e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b51f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b520 CALL 0x84f6c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b525u);
        recomp_call(c, 0x84f6c0u);
    }
    c->eip = 0x93b520u; recomp_jump(c, 0x93b525u); return;
}
__attribute__((noinline)) void fn_0093b525(X86 *RECOMP_CTX c) {
    {   /* 0093b525 ADD ESP,0x18 */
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
    {   /* 0093b528 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093b529 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x93b529u; recomp_jump(c, 0x93b52au); return;
}
__attribute__((noinline)) void fn_0093b52a(X86 *RECOMP_CTX c) {
    {   /* 0093b52a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b52b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b52c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093b52d RET 0xc */
}
__attribute__((noinline)) void fn_0093b530(X86 *RECOMP_CTX c) {
    {   /* 0093b530 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093b531 MOV EBP,ESP */
    {   /* 0093b533 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b535 PUSH 0x996690 */
        uint32_t v_ = 0x996690u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093b53a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093b540 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093b541 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093b548 SUB ESP,0x20 */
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
    {   /* 0093b54b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b54c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x10u));  /* 0093b54d MOV ESI,dword ptr [EBP + 0x10] */
    {   /* 0093b550 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0093b551 MOV EBX,ECX */
    c->r[1] = 0x7u;  /* 0093b553 MOV ECX,0x7 */
    c->r[7] = (c->r[5] + 0xffffffd4u);  /* 0093b558 LEA EDI,dword ptr [EBP + -0x2c] */
    rep_movsd(c);  /* 0093b55b MOVSD.REP */
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 0093b55d MOV EDI,dword ptr [EBX + 0x4] */
    {   /* 0093b560 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093b562 MOV dword ptr [EBP + -0x10],ESP */
    if (!c->eflags_zf) { c->eip = 0x93b565u; recomp_jump(c, 0x93b56bu); return; }  /* 0093b565 JNE 0x93b56b */
    c->eip = 0x93b565u; recomp_jump(c, 0x93b567u); return;
}
__attribute__((noinline)) void fn_0093b567(X86 *RECOMP_CTX c) {
    {   /* 0093b567 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b569u; recomp_jump(c, 0x93b583u); return;  /* 0093b569 JMP 0x93b583 */
}
__attribute__((noinline)) void fn_0093b56b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xcu));  /* 0093b56b MOV ECX,dword ptr [EBX + 0xc] */
    {   /* 0093b56e SUB ECX,EDI */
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
    c->r[0] = 0x92492493u;  /* 0093b570 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093b575 IMUL ECX */
    {   /* 0093b577 ADD EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093b579 SAR EDX,0x4 */
    c->r[1] = c->r[2];  /* 0093b57c MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0093b57e SHR ECX,0x1f */
    {   /* 0093b581 ADD ECX,EDX */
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
    c->eip = 0x93b581u; recomp_jump(c, 0x93b583u); return;
}
__attribute__((noinline)) void fn_0093b583(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 0093b583 MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 0093b586 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93b588u; recomp_jump(c, 0x93b7e7u); return; }  /* 0093b588 JE 0x93b7e7 */
    c->eip = 0x93b588u; recomp_jump(c, 0x93b58eu); return;
}
__attribute__((noinline)) void fn_0093b58e(X86 *RECOMP_CTX c) {
    {   /* 0093b58e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b590u; recomp_jump(c, 0x93b596u); return; }  /* 0093b590 JNE 0x93b596 */
    c->eip = 0x93b590u; recomp_jump(c, 0x93b592u); return;
}
__attribute__((noinline)) void fn_0093b592(X86 *RECOMP_CTX c) {
    {   /* 0093b592 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b594u; recomp_jump(c, 0x93b5b1u); return;  /* 0093b594 JMP 0x93b5b1 */
}
__attribute__((noinline)) void fn_0093b596(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0093b596 MOV EDX,dword ptr [EBX + 0x4] */
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0093b599 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0093b59c SUB EDI,EDX */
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
    c->r[0] = 0x92492493u;  /* 0093b59e MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[7]));  /* 0093b5a3 IMUL EDI */
    {   /* 0093b5a5 ADD EDX,EDI */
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093b5a7 SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093b5aa MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093b5ac SHR EAX,0x1f */
    {   /* 0093b5af ADD EAX,EDX */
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
    c->eip = 0x93b5afu; recomp_jump(c, 0x93b5b1u); return;
}
__attribute__((noinline)) void fn_0093b5b1(X86 *RECOMP_CTX c) {
    c->r[2] = 0x9249249u;  /* 0093b5b1 MOV EDX,0x9249249 */
    {   /* 0093b5b6 SUB EDX,EAX */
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
    {   /* 0093b5b8 CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x93b5bau; recomp_jump(c, 0x93b5c3u); return; }  /* 0093b5ba JAE 0x93b5c3 */
    c->eip = 0x93b5bau; recomp_jump(c, 0x93b5bcu); return;
}
__attribute__((noinline)) void fn_0093b5bc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0093b5bc MOV ECX,EBX */
    {   /* 0093b5be CALL 0x9396b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b5c3u);
        recomp_call(c, 0x9396b0u);
    }
    c->eip = 0x93b5beu; recomp_jump(c, 0x93b5c3u); return;
}
__attribute__((noinline)) void fn_0093b5c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0093b5c3 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0093b5c6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b5c8u; recomp_jump(c, 0x93b5ceu); return; }  /* 0093b5c8 JNE 0x93b5ce */
    c->eip = 0x93b5c8u; recomp_jump(c, 0x93b5cau); return;
}
__attribute__((noinline)) void fn_0093b5ca(X86 *RECOMP_CTX c) {
    {   /* 0093b5ca XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b5ccu; recomp_jump(c, 0x93b5e9u); return;  /* 0093b5cc JMP 0x93b5e9 */
}
__attribute__((noinline)) void fn_0093b5ce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0093b5ce MOV EDX,dword ptr [EBX + 0x4] */
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0093b5d1 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0093b5d4 SUB EDI,EDX */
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
    c->r[0] = 0x92492493u;  /* 0093b5d6 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[7]));  /* 0093b5db IMUL EDI */
    {   /* 0093b5dd ADD EDX,EDI */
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093b5df SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093b5e2 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093b5e4 SHR EAX,0x1f */
    {   /* 0093b5e7 ADD EAX,EDX */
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
    c->eip = 0x93b5e7u; recomp_jump(c, 0x93b5e9u); return;
}
__attribute__((noinline)) void fn_0093b5e9(X86 *RECOMP_CTX c) {
    {   /* 0093b5e9 ADD EAX,ESI */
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
    {   /* 0093b5eb CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x93b5edu; recomp_jump(c, 0x93b70cu); return; }  /* 0093b5ed JAE 0x93b70c */
    c->eip = 0x93b5edu; recomp_jump(c, 0x93b5f3u); return;
}
__attribute__((noinline)) void fn_0093b5f3(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0093b5f3 MOV EAX,ECX */
    c->r[0] = shr32_f(c, c->r[0], 0x1u);  /* 0093b5f5 SHR EAX,0x1 */
    c->r[2] = 0x9249249u;  /* 0093b5f7 MOV EDX,0x9249249 */
    {   /* 0093b5fc SUB EDX,EAX */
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
    {   /* 0093b5fe CMP EDX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x93b600u; recomp_jump(c, 0x93b606u); return; }  /* 0093b600 JAE 0x93b606 */
    c->eip = 0x93b600u; recomp_jump(c, 0x93b602u); return;
}
__attribute__((noinline)) void fn_0093b602(X86 *RECOMP_CTX c) {
    {   /* 0093b602 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b604u; recomp_jump(c, 0x93b608u); return;  /* 0093b604 JMP 0x93b608 */
}
__attribute__((noinline)) void fn_0093b606(X86 *RECOMP_CTX c) {
    {   /* 0093b606 ADD ECX,EAX */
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
    c->eip = 0x93b606u; recomp_jump(c, 0x93b608u); return;
}
__attribute__((noinline)) void fn_0093b608(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0093b608 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0093b60b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b60du; recomp_jump(c, 0x93b613u); return; }  /* 0093b60d JNE 0x93b613 */
    c->eip = 0x93b60du; recomp_jump(c, 0x93b60fu); return;
}
__attribute__((noinline)) void fn_0093b60f(X86 *RECOMP_CTX c) {
    {   /* 0093b60f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93b611u; recomp_jump(c, 0x93b62eu); return;  /* 0093b611 JMP 0x93b62e */
}
__attribute__((noinline)) void fn_0093b613(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 0093b613 MOV EDX,dword ptr [EBX + 0x4] */
    c->r[7] = rd32((c->r[3] + 0x8u));  /* 0093b616 MOV EDI,dword ptr [EBX + 0x8] */
    {   /* 0093b619 SUB EDI,EDX */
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
    c->r[0] = 0x92492493u;  /* 0093b61b MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[7]));  /* 0093b620 IMUL EDI */
    {   /* 0093b622 ADD EDX,EDI */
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093b624 SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093b627 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093b629 SHR EAX,0x1f */
    {   /* 0093b62c ADD EAX,EDX */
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
    c->eip = 0x93b62cu; recomp_jump(c, 0x93b62eu); return;
}
__attribute__((noinline)) void fn_0093b62e(X86 *RECOMP_CTX c) {
    {   /* 0093b62e ADD EAX,ESI */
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
    {   /* 0093b630 CMP ECX,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x93b632u; recomp_jump(c, 0x93b63fu); return; }  /* 0093b632 JAE 0x93b63f */
    c->eip = 0x93b632u; recomp_jump(c, 0x93b634u); return;
}
__attribute__((noinline)) void fn_0093b634(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0093b634 MOV ECX,EBX */
    {   /* 0093b636 CALL 0x938020 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b63bu);
        recomp_call(c, 0x938020u);
    }
    c->eip = 0x93b636u; recomp_jump(c, 0x93b63bu); return;
}
__attribute__((noinline)) void fn_0093b63b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093b63b MOV ECX,EAX */
    {   /* 0093b63d ADD ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    c->eip = 0x93b63du; recomp_jump(c, 0x93b63fu); return;
}
__attribute__((noinline)) void fn_0093b63f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[1];  /* 0093b63f MOV EDI,ECX */
    c->r[7] = imul2_32_f(c, c->r[7], 0x1cu);  /* 0093b641 IMUL EDI,EDI,0x1c */
    {   /* 0093b644 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b645 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b64au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93b645u; recomp_jump(c, 0x93b64au); return;
}
__attribute__((noinline)) void fn_0093b64a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0093b64a MOV EDX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0093b64d MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 0093b650 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b651 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b652 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 0093b653 MOV dword ptr [EBP + 0x10],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093b656 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0093b659 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b65a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093b65b MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0093b662 CALL 0x938da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b667u);
        recomp_call(c, 0x938da0u);
    }
    c->eip = 0x93b662u; recomp_jump(c, 0x93b667u); return;
}
__attribute__((noinline)) void fn_0093b667(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0093b667 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0093b66a ADD ESP,0x18 */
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
    {   /* 0093b66d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b66e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[5] + 0xffffffd4u);  /* 0093b66f LEA EDX,dword ptr [EBP + -0x2c] */
    {   /* 0093b672 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b673 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b674 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0093b675 MOV dword ptr [EBP + 0xc],EAX */
    {   /* 0093b678 CALL 0x939080 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b67du);
        recomp_call(c, 0x939080u);
    }
    c->eip = 0x93b678u; recomp_jump(c, 0x93b67du); return;
}
__attribute__((noinline)) void fn_0093b67d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0093b67d MOV EDX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0093b680 MOV ECX,dword ptr [EBP + 0xc] */
    c->r[0] = c->r[6];  /* 0093b683 MOV EAX,ESI */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 0093b685 IMUL EAX,EAX,0x1c */
    {   /* 0093b688 ADD ESP,0x14 */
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
    {   /* 0093b68b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b68c ADD ECX,EAX */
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
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0093b68e MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0093b691 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b692 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b693 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093b694 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0093b697 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b698 CALL 0x938da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b69du);
        recomp_call(c, 0x938da0u);
    }
    c->eip = 0x93b698u; recomp_jump(c, 0x93b69du); return;
}
__attribute__((noinline)) void fn_0093b69d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0093b69d MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0093b6a0 ADD ESP,0x14 */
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
    {   /* 0093b6a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93b6a5u; recomp_jump(c, 0x93b6bfu); return; }  /* 0093b6a5 JE 0x93b6bf */
    c->eip = 0x93b6a5u; recomp_jump(c, 0x93b6a7u); return;
}
__attribute__((noinline)) void fn_0093b6a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0093b6a7 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0093b6aa SUB ECX,EAX */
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
    c->r[0] = 0x92492493u;  /* 0093b6ac MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093b6b1 IMUL ECX */
    {   /* 0093b6b3 ADD EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093b6b5 SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093b6b8 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093b6ba SHR EAX,0x1f */
    {   /* 0093b6bd ADD EAX,EDX */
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
    c->eip = 0x93b6bdu; recomp_jump(c, 0x93b6bfu); return;
}
__attribute__((noinline)) void fn_0093b6bf(X86 *RECOMP_CTX c) {
    {   /* 0093b6bf ADD ESI,EAX */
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
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0093b6c1 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0093b6c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93b6c6u; recomp_jump(c, 0x93b6d1u); return; }  /* 0093b6c6 JE 0x93b6d1 */
    c->eip = 0x93b6c6u; recomp_jump(c, 0x93b6c8u); return;
}
__attribute__((noinline)) void fn_0093b6c8(X86 *RECOMP_CTX c) {
    {   /* 0093b6c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b6c9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b6ceu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93b6c9u; recomp_jump(c, 0x93b6ceu); return;
}
__attribute__((noinline)) void fn_0093b6ce(X86 *RECOMP_CTX c) {
    {   /* 0093b6ce ADD ESP,0x4 */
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
    c->eip = 0x93b6ceu; recomp_jump(c, 0x93b6d1u); return;
}
__attribute__((noinline)) void fn_0093b6d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0093b6d1 MOV EAX,dword ptr [EBP + 0x10] */
    c->r[6] = imul2_32_f(c, c->r[6], 0x1cu);  /* 0093b6d4 IMUL ESI,ESI,0x1c */
    {   /* 0093b6d7 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0093b6d9 ADD ESI,EAX */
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
    wr32((c->r[3] + 0xcu), (uint32_t)(c->r[7]));  /* 0093b6db MOV dword ptr [EBX + 0xc],EDI */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[6]));  /* 0093b6de MOV dword ptr [EBX + 0x8],ESI */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 0093b6e1 MOV dword ptr [EBX + 0x4],EAX */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b6e4 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b6e7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b6ee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b6ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b6f0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b6f1 MOV ESP,EBP */
    {   /* 0093b6f3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093b6f4 RET 0xc */
}
__attribute__((noinline)) void fn_0093b70c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0093b70c MOV ECX,dword ptr [EBX + 0x8] */
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0093b70f MOV EDI,dword ptr [EBP + 0x8] */
    c->r[2] = c->r[1];  /* 0093b712 MOV EDX,ECX */
    {   /* 0093b714 SUB EDX,EDI */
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
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[2]));  /* 0093b716 MOV dword ptr [EBP + 0x8],EDX */
    c->r[0] = 0x92492493u;  /* 0093b719 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[2]));  /* 0093b71e IMUL EDX */
    {   /* 0093b720 ADD EDX,dword ptr [EBP + 0x8] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[5] + 0x8u));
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093b723 SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093b726 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093b728 SHR EAX,0x1f */
    {   /* 0093b72b ADD EAX,EDX */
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
    {   /* 0093b72d CMP EAX,ESI */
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
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[1]));  /* 0093b72f MOV dword ptr [EBP + 0x10],ECX */
    if (!c->eflags_cf) { c->eip = 0x93b732u; recomp_jump(c, 0x93b7afu); return; }  /* 0093b732 JAE 0x93b7af */
    c->eip = 0x93b732u; recomp_jump(c, 0x93b734u); return;
}
__attribute__((noinline)) void fn_0093b734(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0093b734 MOV EAX,ESI */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 0093b736 IMUL EAX,EAX,0x1c */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0093b739 MOV dword ptr [EBP + 0x8],EAX */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0093b73c MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0093b73f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b740 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b741 ADD EAX,EDI */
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
    {   /* 0093b743 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b744 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b745 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b746 CALL 0x938da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b74bu);
        recomp_call(c, 0x938da0u);
    }
    c->eip = 0x93b746u; recomp_jump(c, 0x93b74bu); return;
}
__attribute__((noinline)) void fn_0093b74b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0093b74b MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0093b74e ADD ESP,0x14 */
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
    {   /* 0093b751 SUB ECX,EDI */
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
    c->r[0] = (c->r[5] + 0xffffffd4u);  /* 0093b753 LEA EAX,dword ptr [EBP + -0x2c] */
    {   /* 0093b756 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = 0x92492493u;  /* 0093b757 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093b75c IMUL ECX */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0093b75e MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0093b761 ADD EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093b763 SAR EDX,0x4 */
    c->r[1] = c->r[2];  /* 0093b766 MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0093b768 SHR ECX,0x1f */
    {   /* 0093b76b ADD ECX,EDX */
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
    {   /* 0093b76d SUB ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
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
    {   /* 0093b76f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b770 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0093b771 MOV ECX,EBX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x2u));  /* 0093b773 MOV dword ptr [EBP + -0x4],0x2 */
    {   /* 0093b77a CALL 0x9393d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b77fu);
        recomp_call(c, 0x9393d0u);
    }
    c->eip = 0x93b77au; recomp_jump(c, 0x93b77fu); return;
}
__attribute__((noinline)) void fn_0093b77f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x8u));  /* 0093b77f MOV EDX,dword ptr [EBX + 0x8] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093b782 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0093b785 ADD EDX,EAX */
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
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[2]));  /* 0093b787 MOV dword ptr [EBX + 0x8],EDX */
    c->r[3] = c->r[2];  /* 0093b78a MOV EBX,EDX */
    c->r[2] = (c->r[5] + 0xffffffd4u);  /* 0093b78c LEA EDX,dword ptr [EBP + -0x2c] */
    {   /* 0093b78f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b790 SUB EBX,EAX */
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
    {   /* 0093b792 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b793 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b794 CALL 0x938070 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b799u);
        recomp_call(c, 0x938070u);
    }
    c->eip = 0x93b794u; recomp_jump(c, 0x93b799u); return;
}
__attribute__((noinline)) void fn_0093b799(X86 *RECOMP_CTX c) {
    {   /* 0093b799 ADD ESP,0xc */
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
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b79c MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b79f MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b7a6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b7a7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b7a8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b7a9 MOV ESP,EBP */
    {   /* 0093b7ab POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093b7ac RET 0xc */
}
__attribute__((noinline)) void fn_0093b7af(X86 *RECOMP_CTX c) {
    c->r[6] = imul2_32_f(c, c->r[6], 0x1cu);  /* 0093b7af IMUL ESI,ESI,0x1c */
    c->r[0] = c->r[1];  /* 0093b7b2 MOV EAX,ECX */
    {   /* 0093b7b4 SUB EAX,ESI */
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
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0093b7b6 MOV dword ptr [EBP + 0x8],EAX */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0093b7b9 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0093b7bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7bd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7be PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7bf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7c1 CALL 0x938da0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b7c6u);
        recomp_call(c, 0x938da0u);
    }
    c->eip = 0x93b7c1u; recomp_jump(c, 0x93b7c6u); return;
}
__attribute__((noinline)) void fn_0093b7c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0093b7c6 MOV ECX,dword ptr [EBP + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[0]));  /* 0093b7c9 MOV dword ptr [EBX + 0x8],EAX */
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0093b7cc MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0093b7cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7d0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7d2 CALL 0x938d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b7d7u);
        recomp_call(c, 0x938d70u);
    }
    c->eip = 0x93b7d2u; recomp_jump(c, 0x93b7d7u); return;
}
__attribute__((noinline)) void fn_0093b7d7(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0xffffffd4u);  /* 0093b7d7 LEA EDX,dword ptr [EBP + -0x2c] */
    {   /* 0093b7da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7db ADD ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    {   /* 0093b7dd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7de PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b7df CALL 0x938070 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b7e4u);
        recomp_call(c, 0x938070u);
    }
    c->eip = 0x93b7dfu; recomp_jump(c, 0x93b7e4u); return;
}
bool unit_0093a8b3(X86* c, uint32_t va) {
    switch (va) {
    case 0x93a8b3: fn_0093a8b3(c); return true;
    case 0x93a8c2: fn_0093a8c2(c); return true;
    case 0x93a8c6: fn_0093a8c6(c); return true;
    case 0x93a8cc: fn_0093a8cc(c); return true;
    case 0x93a8dc: fn_0093a8dc(c); return true;
    case 0x93a8eb: fn_0093a8eb(c); return true;
    case 0x93a8ef: fn_0093a8ef(c); return true;
    case 0x93a8f5: fn_0093a8f5(c); return true;
    case 0x93a905: fn_0093a905(c); return true;
    case 0x93a914: fn_0093a914(c); return true;
    case 0x93a918: fn_0093a918(c); return true;
    case 0x93a91e: fn_0093a91e(c); return true;
    case 0x93a92e: fn_0093a92e(c); return true;
    case 0x93a93d: fn_0093a93d(c); return true;
    case 0x93a941: fn_0093a941(c); return true;
    case 0x93a947: fn_0093a947(c); return true;
    case 0x93a957: fn_0093a957(c); return true;
    case 0x93a966: fn_0093a966(c); return true;
    case 0x93a96a: fn_0093a96a(c); return true;
    case 0x93a970: fn_0093a970(c); return true;
    case 0x93a980: fn_0093a980(c); return true;
    case 0x93a98f: fn_0093a98f(c); return true;
    case 0x93a993: fn_0093a993(c); return true;
    case 0x93a999: fn_0093a999(c); return true;
    case 0x93a9a9: fn_0093a9a9(c); return true;
    case 0x93a9b7: fn_0093a9b7(c); return true;
    case 0x93a9bb: fn_0093a9bb(c); return true;
    case 0x93a9c1: fn_0093a9c1(c); return true;
    case 0x93a9ce: fn_0093a9ce(c); return true;
    case 0x93a9da: fn_0093a9da(c); return true;
    case 0x93a9e7: fn_0093a9e7(c); return true;
    case 0x93a9f9: fn_0093a9f9(c); return true;
    case 0x93aa03: fn_0093aa03(c); return true;
    case 0x93aa05: fn_0093aa05(c); return true;
    case 0x93aa11: fn_0093aa11(c); return true;
    case 0x93aa19: fn_0093aa19(c); return true;
    case 0x93aa29: fn_0093aa29(c); return true;
    case 0x93aa34: fn_0093aa34(c); return true;
    case 0x93aa38: fn_0093aa38(c); return true;
    case 0x93aa3a: fn_0093aa3a(c); return true;
    case 0x93aa46: fn_0093aa46(c); return true;
    case 0x93aa56: fn_0093aa56(c); return true;
    case 0x93aa78: fn_0093aa78(c); return true;
    case 0x93aa81: fn_0093aa81(c); return true;
    case 0x93aa88: fn_0093aa88(c); return true;
    case 0x93aac8: fn_0093aac8(c); return true;
    case 0x93aada: fn_0093aada(c); return true;
    case 0x93aaea: fn_0093aaea(c); return true;
    case 0x93aaef: fn_0093aaef(c); return true;
    case 0x93ab06: fn_0093ab06(c); return true;
    case 0x93ab16: fn_0093ab16(c); return true;
    case 0x93ab2e: fn_0093ab2e(c); return true;
    case 0x93ab3f: fn_0093ab3f(c); return true;
    case 0x93ab50: fn_0093ab50(c); return true;
    case 0x93ab88: fn_0093ab88(c); return true;
    case 0x93ab9e: fn_0093ab9e(c); return true;
    case 0x93aba6: fn_0093aba6(c); return true;
    case 0x93abb1: fn_0093abb1(c); return true;
    case 0x93abb5: fn_0093abb5(c); return true;
    case 0x93abcb: fn_0093abcb(c); return true;
    case 0x93ac62: fn_0093ac62(c); return true;
    case 0x93ac80: fn_0093ac80(c); return true;
    case 0x93acba: fn_0093acba(c); return true;
    case 0x93acbf: fn_0093acbf(c); return true;
    case 0x93acc2: fn_0093acc2(c); return true;
    case 0x93acd9: fn_0093acd9(c); return true;
    case 0x93acef: fn_0093acef(c); return true;
    case 0x93acf6: fn_0093acf6(c); return true;
    case 0x93acff: fn_0093acff(c); return true;
    case 0x93ad07: fn_0093ad07(c); return true;
    case 0x93ad0e: fn_0093ad0e(c); return true;
    case 0x93ad28: fn_0093ad28(c); return true;
    case 0x93ad38: fn_0093ad38(c); return true;
    case 0x93ad47: fn_0093ad47(c); return true;
    case 0x93ad56: fn_0093ad56(c); return true;
    case 0x93ad5f: fn_0093ad5f(c); return true;
    case 0x93ad65: fn_0093ad65(c); return true;
    case 0x93ad72: fn_0093ad72(c); return true;
    case 0x93ad76: fn_0093ad76(c); return true;
    case 0x93ad8c: fn_0093ad8c(c); return true;
    case 0x93ad97: fn_0093ad97(c); return true;
    case 0x93ada0: fn_0093ada0(c); return true;
    case 0x93adb0: fn_0093adb0(c); return true;
    case 0x93adb9: fn_0093adb9(c); return true;
    case 0x93adcf: fn_0093adcf(c); return true;
    case 0x93addb: fn_0093addb(c); return true;
    case 0x93ae6c: fn_0093ae6c(c); return true;
    case 0x93ae73: fn_0093ae73(c); return true;
    case 0x93ae7a: fn_0093ae7a(c); return true;
    case 0x93ae80: fn_0093ae80(c); return true;
    case 0x93ae85: fn_0093ae85(c); return true;
    case 0x93ae88: fn_0093ae88(c); return true;
    case 0x93ae8b: fn_0093ae8b(c); return true;
    case 0x93ae92: fn_0093ae92(c); return true;
    case 0x93ae98: fn_0093ae98(c); return true;
    case 0x93ae9d: fn_0093ae9d(c); return true;
    case 0x93aea0: fn_0093aea0(c); return true;
    case 0x93aea3: fn_0093aea3(c); return true;
    case 0x93aec0: fn_0093aec0(c); return true;
    case 0x93aefa: fn_0093aefa(c); return true;
    case 0x93af08: fn_0093af08(c); return true;
    case 0x93af10: fn_0093af10(c); return true;
    case 0x93af1e: fn_0093af1e(c); return true;
    case 0x93af25: fn_0093af25(c); return true;
    case 0x93af36: fn_0093af36(c); return true;
    case 0x93af42: fn_0093af42(c); return true;
    case 0x93af5a: fn_0093af5a(c); return true;
    case 0x93af71: fn_0093af71(c); return true;
    case 0x93af7e: fn_0093af7e(c); return true;
    case 0x93af88: fn_0093af88(c); return true;
    case 0x93af8b: fn_0093af8b(c); return true;
    case 0x93afaf: fn_0093afaf(c); return true;
    case 0x93afbc: fn_0093afbc(c); return true;
    case 0x93afbf: fn_0093afbf(c); return true;
    case 0x93afda: fn_0093afda(c); return true;
    case 0x93afef: fn_0093afef(c); return true;
    case 0x93b004: fn_0093b004(c); return true;
    case 0x93b010: fn_0093b010(c); return true;
    case 0x93b017: fn_0093b017(c); return true;
    case 0x93b025: fn_0093b025(c); return true;
    case 0x93b02c: fn_0093b02c(c); return true;
    case 0x93b035: fn_0093b035(c); return true;
    case 0x93b03c: fn_0093b03c(c); return true;
    case 0x93b047: fn_0093b047(c); return true;
    case 0x93b061: fn_0093b061(c); return true;
    case 0x93b06e: fn_0093b06e(c); return true;
    case 0x93b08e: fn_0093b08e(c); return true;
    case 0x93b0a8: fn_0093b0a8(c); return true;
    case 0x93b0b7: fn_0093b0b7(c); return true;
    case 0x93b0d7: fn_0093b0d7(c); return true;
    case 0x93b0f4: fn_0093b0f4(c); return true;
    case 0x93b120: fn_0093b120(c); return true;
    case 0x93b152: fn_0093b152(c); return true;
    case 0x93b156: fn_0093b156(c); return true;
    case 0x93b160: fn_0093b160(c); return true;
    case 0x93b16b: fn_0093b16b(c); return true;
    case 0x93b16f: fn_0093b16f(c); return true;
    case 0x93b173: fn_0093b173(c); return true;
    case 0x93b178: fn_0093b178(c); return true;
    case 0x93b181: fn_0093b181(c); return true;
    case 0x93b188: fn_0093b188(c); return true;
    case 0x93b18c: fn_0093b18c(c); return true;
    case 0x93b190: fn_0093b190(c); return true;
    case 0x93b195: fn_0093b195(c); return true;
    case 0x93b19f: fn_0093b19f(c); return true;
    case 0x93b1ac: fn_0093b1ac(c); return true;
    case 0x93b1b8: fn_0093b1b8(c); return true;
    case 0x93b1bd: fn_0093b1bd(c); return true;
    case 0x93b1c1: fn_0093b1c1(c); return true;
    case 0x93b1c5: fn_0093b1c5(c); return true;
    case 0x93b1ca: fn_0093b1ca(c); return true;
    case 0x93b1d0: fn_0093b1d0(c); return true;
    case 0x93b1d4: fn_0093b1d4(c); return true;
    case 0x93b1d8: fn_0093b1d8(c); return true;
    case 0x93b1dd: fn_0093b1dd(c); return true;
    case 0x93b1e4: fn_0093b1e4(c); return true;
    case 0x93b1ea: fn_0093b1ea(c); return true;
    case 0x93b20b: fn_0093b20b(c); return true;
    case 0x93b224: fn_0093b224(c); return true;
    case 0x93b240: fn_0093b240(c); return true;
    case 0x93b24a: fn_0093b24a(c); return true;
    case 0x93b24e: fn_0093b24e(c); return true;
    case 0x93b253: fn_0093b253(c); return true;
    case 0x93b259: fn_0093b259(c); return true;
    case 0x93b25f: fn_0093b25f(c); return true;
    case 0x93b262: fn_0093b262(c); return true;
    case 0x93b29f: fn_0093b29f(c); return true;
    case 0x93b2ad: fn_0093b2ad(c); return true;
    case 0x93b2ba: fn_0093b2ba(c); return true;
    case 0x93b2da: fn_0093b2da(c); return true;
    case 0x93b2f1: fn_0093b2f1(c); return true;
    case 0x93b307: fn_0093b307(c); return true;
    case 0x93b315: fn_0093b315(c); return true;
    case 0x93b32b: fn_0093b32b(c); return true;
    case 0x93b339: fn_0093b339(c); return true;
    case 0x93b33c: fn_0093b33c(c); return true;
    case 0x93b350: fn_0093b350(c); return true;
    case 0x93b366: fn_0093b366(c); return true;
    case 0x93b36a: fn_0093b36a(c); return true;
    case 0x93b372: fn_0093b372(c); return true;
    case 0x93b37e: fn_0093b37e(c); return true;
    case 0x93b382: fn_0093b382(c); return true;
    case 0x93b386: fn_0093b386(c); return true;
    case 0x93b38e: fn_0093b38e(c); return true;
    case 0x93b39a: fn_0093b39a(c); return true;
    case 0x93b3a1: fn_0093b3a1(c); return true;
    case 0x93b3a5: fn_0093b3a5(c); return true;
    case 0x93b3a9: fn_0093b3a9(c); return true;
    case 0x93b3b1: fn_0093b3b1(c); return true;
    case 0x93b3bc: fn_0093b3bc(c); return true;
    case 0x93b3cb: fn_0093b3cb(c); return true;
    case 0x93b3cf: fn_0093b3cf(c); return true;
    case 0x93b3d1: fn_0093b3d1(c); return true;
    case 0x93b3d5: fn_0093b3d5(c); return true;
    case 0x93b3d9: fn_0093b3d9(c); return true;
    case 0x93b3e1: fn_0093b3e1(c); return true;
    case 0x93b3e7: fn_0093b3e7(c); return true;
    case 0x93b3eb: fn_0093b3eb(c); return true;
    case 0x93b3ef: fn_0093b3ef(c); return true;
    case 0x93b3f7: fn_0093b3f7(c); return true;
    case 0x93b3f9: fn_0093b3f9(c); return true;
    case 0x93b406: fn_0093b406(c); return true;
    case 0x93b429: fn_0093b429(c); return true;
    case 0x93b43c: fn_0093b43c(c); return true;
    case 0x93b44f: fn_0093b44f(c); return true;
    case 0x93b459: fn_0093b459(c); return true;
    case 0x93b45d: fn_0093b45d(c); return true;
    case 0x93b465: fn_0093b465(c); return true;
    case 0x93b46b: fn_0093b46b(c); return true;
    case 0x93b471: fn_0093b471(c); return true;
    case 0x93b474: fn_0093b474(c); return true;
    case 0x93b492: fn_0093b492(c); return true;
    case 0x93b4b1: fn_0093b4b1(c); return true;
    case 0x93b4bb: fn_0093b4bb(c); return true;
    case 0x93b4d5: fn_0093b4d5(c); return true;
    case 0x93b4f1: fn_0093b4f1(c); return true;
    case 0x93b4fc: fn_0093b4fc(c); return true;
    case 0x93b508: fn_0093b508(c); return true;
    case 0x93b513: fn_0093b513(c); return true;
    case 0x93b525: fn_0093b525(c); return true;
    case 0x93b52a: fn_0093b52a(c); return true;
    case 0x93b530: fn_0093b530(c); return true;
    case 0x93b567: fn_0093b567(c); return true;
    case 0x93b56b: fn_0093b56b(c); return true;
    case 0x93b583: fn_0093b583(c); return true;
    case 0x93b58e: fn_0093b58e(c); return true;
    case 0x93b592: fn_0093b592(c); return true;
    case 0x93b596: fn_0093b596(c); return true;
    case 0x93b5b1: fn_0093b5b1(c); return true;
    case 0x93b5bc: fn_0093b5bc(c); return true;
    case 0x93b5c3: fn_0093b5c3(c); return true;
    case 0x93b5ca: fn_0093b5ca(c); return true;
    case 0x93b5ce: fn_0093b5ce(c); return true;
    case 0x93b5e9: fn_0093b5e9(c); return true;
    case 0x93b5f3: fn_0093b5f3(c); return true;
    case 0x93b602: fn_0093b602(c); return true;
    case 0x93b606: fn_0093b606(c); return true;
    case 0x93b608: fn_0093b608(c); return true;
    case 0x93b60f: fn_0093b60f(c); return true;
    case 0x93b613: fn_0093b613(c); return true;
    case 0x93b62e: fn_0093b62e(c); return true;
    case 0x93b634: fn_0093b634(c); return true;
    case 0x93b63b: fn_0093b63b(c); return true;
    case 0x93b63f: fn_0093b63f(c); return true;
    case 0x93b64a: fn_0093b64a(c); return true;
    case 0x93b667: fn_0093b667(c); return true;
    case 0x93b67d: fn_0093b67d(c); return true;
    case 0x93b69d: fn_0093b69d(c); return true;
    case 0x93b6a7: fn_0093b6a7(c); return true;
    case 0x93b6bf: fn_0093b6bf(c); return true;
    case 0x93b6c8: fn_0093b6c8(c); return true;
    case 0x93b6ce: fn_0093b6ce(c); return true;
    case 0x93b6d1: fn_0093b6d1(c); return true;
    case 0x93b70c: fn_0093b70c(c); return true;
    case 0x93b734: fn_0093b734(c); return true;
    case 0x93b74b: fn_0093b74b(c); return true;
    case 0x93b77f: fn_0093b77f(c); return true;
    case 0x93b799: fn_0093b799(c); return true;
    case 0x93b7af: fn_0093b7af(c); return true;
    case 0x93b7c6: fn_0093b7c6(c); return true;
    case 0x93b7d7: fn_0093b7d7(c); return true;
    default: return false;
    }
}
