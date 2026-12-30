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
__attribute__((noinline)) void fn_00930006(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 00930006 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0093000a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093000b CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930010u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x93000bu; recomp_jump(c, 0x930010u); return;
}
__attribute__((noinline)) void fn_00930010(X86 *RECOMP_CTX c) {
    {   /* 00930010 ADD ESP,0x4 */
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
    {   /* 00930013 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00930014 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6cu));  /* 00930018 MOV byte ptr [ESP + 0x2c],0x6c */
    {   /* 0093001d CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x930022u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x93001du; recomp_jump(c, 0x930022u); return;
}
__attribute__((noinline)) void fn_00930022(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930022 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00930026 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 00930028 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x93002du; recomp_jump(c, 0x930045u); return; }  /* 0093002d JE 0x930045 */
    c->eip = 0x93002du; recomp_jump(c, 0x93002fu); return;
}
__attribute__((noinline)) void fn_0093002f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0093002f MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00930032 MOV ECX,EAX */
    {   /* 00930034 ADD EAX,0x5c */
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
    {   /* 00930037 DEC EDI */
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
    c->r[2] = c->r[7];  /* 00930038 MOV EDX,EDI */
    {   /* 0093003a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0093003c MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x93003eu; recomp_jump(c, 0x930045u); return; }  /* 0093003e JNE 0x930045 */
    c->eip = 0x93003eu; recomp_jump(c, 0x930040u); return;
}
__attribute__((noinline)) void fn_00930040(X86 *RECOMP_CTX c) {
    {   /* 00930040 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x930045u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x930040u; recomp_jump(c, 0x930045u); return;
}
__attribute__((noinline)) void fn_00930045(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00930045 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00930049 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093004b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093004d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093004f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930050 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x930055u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x930050u; recomp_jump(c, 0x930055u); return;
}
__attribute__((noinline)) void fn_00930055(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 00930055 MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 00930058 ADD ESP,0x10 */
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
    {   /* 0093005b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093005c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093005d MOV ECX,ESI */
    {   /* 0093005f CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930064u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x93005fu; recomp_jump(c, 0x930064u); return;
}
__attribute__((noinline)) void fn_00930064(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 00930064 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00930068 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930069 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x93006eu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x930069u; recomp_jump(c, 0x93006eu); return;
}
__attribute__((noinline)) void fn_0093006e(X86 *RECOMP_CTX c) {
    {   /* 0093006e ADD ESP,0x4 */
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
    {   /* 00930071 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00930072 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6du));  /* 00930076 MOV byte ptr [ESP + 0x2c],0x6d */
    {   /* 0093007b CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x930080u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x93007bu; recomp_jump(c, 0x930080u); return;
}
__attribute__((noinline)) void fn_00930080(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930080 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00930084 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 00930086 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x93008bu; recomp_jump(c, 0x9300a3u); return; }  /* 0093008b JE 0x9300a3 */
    c->eip = 0x93008bu; recomp_jump(c, 0x93008du); return;
}
__attribute__((noinline)) void fn_0093008d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0093008d MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00930090 MOV ECX,EAX */
    {   /* 00930092 ADD EAX,0x5c */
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
    {   /* 00930095 DEC EDI */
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
    c->r[2] = c->r[7];  /* 00930096 MOV EDX,EDI */
    {   /* 00930098 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0093009a MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x93009cu; recomp_jump(c, 0x9300a3u); return; }  /* 0093009c JNE 0x9300a3 */
    c->eip = 0x93009cu; recomp_jump(c, 0x93009eu); return;
}
__attribute__((noinline)) void fn_0093009e(X86 *RECOMP_CTX c) {
    {   /* 0093009e CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x9300a3u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x93009eu; recomp_jump(c, 0x9300a3u); return;
}
__attribute__((noinline)) void fn_009300a3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 009300a3 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 009300a7 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009300a9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009300ab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009300ad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009300ae CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x9300b3u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x9300aeu; recomp_jump(c, 0x9300b3u); return;
}
__attribute__((noinline)) void fn_009300b3(X86 *RECOMP_CTX c) {
    {   /* 009300b3 ADD ESP,0x10 */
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
    {   /* 009300b6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009300b7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009300b9 MOV ECX,ESI */
    {   /* 009300bb CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9300c0u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x9300bbu; recomp_jump(c, 0x9300c0u); return;
}
__attribute__((noinline)) void fn_009300c0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 009300c0 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 009300c4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009300c5 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x9300cau);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x9300c5u; recomp_jump(c, 0x9300cau); return;
}
__attribute__((noinline)) void fn_009300ca(X86 *RECOMP_CTX c) {
    {   /* 009300ca ADD ESP,0x4 */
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
    {   /* 009300cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 009300ce LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6eu));  /* 009300d2 MOV byte ptr [ESP + 0x2c],0x6e */
    {   /* 009300d7 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x9300dcu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x9300d7u; recomp_jump(c, 0x9300dcu); return;
}
__attribute__((noinline)) void fn_009300dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 009300dc MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 009300e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 009300e2 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x9300e7u; recomp_jump(c, 0x9300ffu); return; }  /* 009300e7 JE 0x9300ff */
    c->eip = 0x9300e7u; recomp_jump(c, 0x9300e9u); return;
}
__attribute__((noinline)) void fn_009300e9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 009300e9 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 009300ec MOV ECX,EAX */
    {   /* 009300ee ADD EAX,0x5c */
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
    {   /* 009300f1 DEC EDI */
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
    c->r[2] = c->r[7];  /* 009300f2 MOV EDX,EDI */
    {   /* 009300f4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 009300f6 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x9300f8u; recomp_jump(c, 0x9300ffu); return; }  /* 009300f8 JNE 0x9300ff */
    c->eip = 0x9300f8u; recomp_jump(c, 0x9300fau); return;
}
__attribute__((noinline)) void fn_009300fa(X86 *RECOMP_CTX c) {
    {   /* 009300fa CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x9300ffu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x9300fau; recomp_jump(c, 0x9300ffu); return;
}
__attribute__((noinline)) void fn_009300ff(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 009300ff MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00930103 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930105 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930107 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930109 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093010a CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x93010fu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x93010au; recomp_jump(c, 0x93010fu); return;
}
__attribute__((noinline)) void fn_0093010f(X86 *RECOMP_CTX c) {
    {   /* 0093010f ADD ESP,0x10 */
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
    {   /* 00930112 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930113 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930115 MOV ECX,ESI */
    {   /* 00930117 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93011cu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x930117u; recomp_jump(c, 0x93011cu); return;
}
__attribute__((noinline)) void fn_0093011c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0093011c LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 00930120 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930121 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930126u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x930121u; recomp_jump(c, 0x930126u); return;
}
__attribute__((noinline)) void fn_00930126(X86 *RECOMP_CTX c) {
    {   /* 00930126 ADD ESP,0x4 */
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
    {   /* 00930129 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0093012a LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6fu));  /* 0093012e MOV byte ptr [ESP + 0x2c],0x6f */
    {   /* 00930133 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x930138u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x930133u; recomp_jump(c, 0x930138u); return;
}
__attribute__((noinline)) void fn_00930138(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930138 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093013c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0093013e MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x930143u; recomp_jump(c, 0x93015bu); return; }  /* 00930143 JE 0x93015b */
    c->eip = 0x930143u; recomp_jump(c, 0x930145u); return;
}
__attribute__((noinline)) void fn_00930145(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 00930145 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00930148 MOV ECX,EAX */
    {   /* 0093014a ADD EAX,0x5c */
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
    {   /* 0093014d DEC EDI */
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
    c->r[2] = c->r[7];  /* 0093014e MOV EDX,EDI */
    {   /* 00930150 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00930152 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x930154u; recomp_jump(c, 0x93015bu); return; }  /* 00930154 JNE 0x93015b */
    c->eip = 0x930154u; recomp_jump(c, 0x930156u); return;
}
__attribute__((noinline)) void fn_00930156(X86 *RECOMP_CTX c) {
    {   /* 00930156 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x93015bu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x930156u; recomp_jump(c, 0x93015bu); return;
}
__attribute__((noinline)) void fn_0093015b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f420u);  /* 0093015b MOV ECX,dword ptr [0xb4f420] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00930161 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00930165 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00930166 MOV ECX,EDI */
    {   /* 00930168 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93016du);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x930168u; recomp_jump(c, 0x93016du); return;
}
__attribute__((noinline)) void fn_0093016d(X86 *RECOMP_CTX c) {
    {   /* 0093016d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093016f PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930171 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930173 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930174 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x930179u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x930174u; recomp_jump(c, 0x930179u); return;
}
__attribute__((noinline)) void fn_00930179(X86 *RECOMP_CTX c) {
    {   /* 00930179 ADD ESP,0x10 */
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
    {   /* 0093017c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093017d PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093017f MOV ECX,ESI */
    {   /* 00930181 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930186u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x930181u; recomp_jump(c, 0x930186u); return;
}
__attribute__((noinline)) void fn_00930186(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 00930186 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0093018a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093018b CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930190u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x93018bu; recomp_jump(c, 0x930190u); return;
}
__attribute__((noinline)) void fn_00930190(X86 *RECOMP_CTX c) {
    {   /* 00930190 ADD ESP,0x4 */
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
    {   /* 00930193 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00930194 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x70u));  /* 00930198 MOV byte ptr [ESP + 0x2c],0x70 */
    {   /* 0093019d CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x9301a2u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x93019du; recomp_jump(c, 0x9301a2u); return;
}
__attribute__((noinline)) void fn_009301a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 009301a2 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 009301a6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 009301a8 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x9301adu; recomp_jump(c, 0x9301c5u); return; }  /* 009301ad JE 0x9301c5 */
    c->eip = 0x9301adu; recomp_jump(c, 0x9301afu); return;
}
__attribute__((noinline)) void fn_009301af(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 009301af MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 009301b2 MOV ECX,EAX */
    {   /* 009301b4 ADD EAX,0x5c */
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
    {   /* 009301b7 DEC EDI */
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
    c->r[2] = c->r[7];  /* 009301b8 MOV EDX,EDI */
    {   /* 009301ba TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 009301bc MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x9301beu; recomp_jump(c, 0x9301c5u); return; }  /* 009301be JNE 0x9301c5 */
    c->eip = 0x9301beu; recomp_jump(c, 0x9301c0u); return;
}
__attribute__((noinline)) void fn_009301c0(X86 *RECOMP_CTX c) {
    {   /* 009301c0 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x9301c5u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x9301c0u; recomp_jump(c, 0x9301c5u); return;
}
__attribute__((noinline)) void fn_009301c5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 009301c5 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 009301c9 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009301cb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009301cd PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009301cf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009301d0 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x9301d5u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x9301d0u; recomp_jump(c, 0x9301d5u); return;
}
__attribute__((noinline)) void fn_009301d5(X86 *RECOMP_CTX c) {
    {   /* 009301d5 ADD ESP,0x10 */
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
    {   /* 009301d8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009301d9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009301db MOV ECX,ESI */
    {   /* 009301dd CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9301e2u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x9301ddu; recomp_jump(c, 0x9301e2u); return;
}
__attribute__((noinline)) void fn_009301e2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 009301e2 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 009301e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009301e7 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x9301ecu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x9301e7u; recomp_jump(c, 0x9301ecu); return;
}
__attribute__((noinline)) void fn_009301ec(X86 *RECOMP_CTX c) {
    {   /* 009301ec ADD ESP,0x4 */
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
    {   /* 009301ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 009301f0 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x71u));  /* 009301f4 MOV byte ptr [ESP + 0x2c],0x71 */
    {   /* 009301f9 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x9301feu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x9301f9u; recomp_jump(c, 0x9301feu); return;
}
__attribute__((noinline)) void fn_009301fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 009301fe MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00930202 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 00930204 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x930209u; recomp_jump(c, 0x930221u); return; }  /* 00930209 JE 0x930221 */
    c->eip = 0x930209u; recomp_jump(c, 0x93020bu); return;
}
__attribute__((noinline)) void fn_0093020b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0093020b MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0093020e MOV ECX,EAX */
    {   /* 00930210 ADD EAX,0x5c */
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
    {   /* 00930213 DEC EDI */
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
    c->r[2] = c->r[7];  /* 00930214 MOV EDX,EDI */
    {   /* 00930216 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00930218 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x93021au; recomp_jump(c, 0x930221u); return; }  /* 0093021a JNE 0x930221 */
    c->eip = 0x93021au; recomp_jump(c, 0x93021cu); return;
}
__attribute__((noinline)) void fn_0093021c(X86 *RECOMP_CTX c) {
    {   /* 0093021c CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x930221u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x93021cu; recomp_jump(c, 0x930221u); return;
}
__attribute__((noinline)) void fn_00930221(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00930221 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00930225 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930227 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930229 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093022b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093022c CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x930231u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x93022cu; recomp_jump(c, 0x930231u); return;
}
__attribute__((noinline)) void fn_00930231(X86 *RECOMP_CTX c) {
    {   /* 00930231 ADD ESP,0x10 */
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
    {   /* 00930234 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930235 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930237 MOV ECX,ESI */
    {   /* 00930239 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93023eu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x930239u; recomp_jump(c, 0x93023eu); return;
}
__attribute__((noinline)) void fn_0093023e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x100u));  /* 0093023e MOV EAX,dword ptr [EBP + 0x100] */
    {   /* 00930244 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930245 MOV ECX,ESI */
    {   /* 00930247 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x93024cu);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x930247u; recomp_jump(c, 0x93024cu); return;
}
__attribute__((noinline)) void fn_0093024c(X86 *RECOMP_CTX c) {
    {   /* 0093024c PUSH 0x56 */
        uint32_t v_ = 0x56u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093024e CALL 0x92a4b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930253u);
        recomp_call(c, 0x92a4b0u);
    }
    c->eip = 0x93024eu; recomp_jump(c, 0x930253u); return;
}
__attribute__((noinline)) void fn_00930253(X86 *RECOMP_CTX c) {
    {   /* 00930253 ADD ESP,0x4 */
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
    {   /* 00930256 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930257 MOV ECX,ESI */
    {   /* 00930259 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93025eu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x930259u; recomp_jump(c, 0x93025eu); return;
}
__attribute__((noinline)) void fn_0093025e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0093025e MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930261 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930263u; recomp_jump(c, 0x93026du); return; }  /* 00930263 JNE 0x93026d */
    c->eip = 0x930263u; recomp_jump(c, 0x930265u); return;
}
__attribute__((noinline)) void fn_00930265(X86 *RECOMP_CTX c) {
    {   /* 00930265 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x93026au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930265u; recomp_jump(c, 0x93026au); return;
}
__attribute__((noinline)) void fn_0093026a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0093026a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x93026au; recomp_jump(c, 0x93026du); return;
}
__attribute__((noinline)) void fn_0093026d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0093026d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930270 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930272 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930274 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930276 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93027bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930276u; recomp_jump(c, 0x93027bu); return;
}
__attribute__((noinline)) void fn_0093027b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0093027b MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0093027e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930280u; recomp_jump(c, 0x93028au); return; }  /* 00930280 JNE 0x93028a */
    c->eip = 0x930280u; recomp_jump(c, 0x930282u); return;
}
__attribute__((noinline)) void fn_00930282(X86 *RECOMP_CTX c) {
    {   /* 00930282 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930287u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930282u; recomp_jump(c, 0x930287u); return;
}
__attribute__((noinline)) void fn_00930287(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930287 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930287u; recomp_jump(c, 0x93028au); return;
}
__attribute__((noinline)) void fn_0093028a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0093028a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0093028d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093028f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930291 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930293 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930298u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930293u; recomp_jump(c, 0x930298u); return;
}
__attribute__((noinline)) void fn_00930298(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930298 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0093029b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93029du; recomp_jump(c, 0x9302a7u); return; }  /* 0093029d JNE 0x9302a7 */
    c->eip = 0x93029du; recomp_jump(c, 0x93029fu); return;
}
__attribute__((noinline)) void fn_0093029f(X86 *RECOMP_CTX c) {
    {   /* 0093029f CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9302a4u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x93029fu; recomp_jump(c, 0x9302a4u); return;
}
__attribute__((noinline)) void fn_009302a4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 009302a4 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x9302a4u; recomp_jump(c, 0x9302a7u); return;
}
__attribute__((noinline)) void fn_009302a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 009302a7 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 009302aa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009302ac PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009302ae PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009302b0 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9302b5u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x9302b0u; recomp_jump(c, 0x9302b5u); return;
}
__attribute__((noinline)) void fn_009302b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 009302b5 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 009302b8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9302bau; recomp_jump(c, 0x9302c4u); return; }  /* 009302ba JNE 0x9302c4 */
    c->eip = 0x9302bau; recomp_jump(c, 0x9302bcu); return;
}
__attribute__((noinline)) void fn_009302bc(X86 *RECOMP_CTX c) {
    {   /* 009302bc CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9302c1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x9302bcu; recomp_jump(c, 0x9302c1u); return;
}
__attribute__((noinline)) void fn_009302c1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 009302c1 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x9302c1u; recomp_jump(c, 0x9302c4u); return;
}
__attribute__((noinline)) void fn_009302c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 009302c4 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 009302c7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009302c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009302cb PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009302cd CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9302d2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x9302cdu; recomp_jump(c, 0x9302d2u); return;
}
__attribute__((noinline)) void fn_009302d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 009302d2 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 009302d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9302d7u; recomp_jump(c, 0x9302e1u); return; }  /* 009302d7 JNE 0x9302e1 */
    c->eip = 0x9302d7u; recomp_jump(c, 0x9302d9u); return;
}
__attribute__((noinline)) void fn_009302d9(X86 *RECOMP_CTX c) {
    {   /* 009302d9 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9302deu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x9302d9u; recomp_jump(c, 0x9302deu); return;
}
__attribute__((noinline)) void fn_009302de(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 009302de MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x9302deu; recomp_jump(c, 0x9302e1u); return;
}
__attribute__((noinline)) void fn_009302e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 009302e1 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 009302e4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009302e6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009302e8 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009302ea CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9302efu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x9302eau; recomp_jump(c, 0x9302efu); return;
}
__attribute__((noinline)) void fn_009302ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 009302ef MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 009302f2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9302f4u; recomp_jump(c, 0x9302feu); return; }  /* 009302f4 JNE 0x9302fe */
    c->eip = 0x9302f4u; recomp_jump(c, 0x9302f6u); return;
}
__attribute__((noinline)) void fn_009302f6(X86 *RECOMP_CTX c) {
    {   /* 009302f6 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9302fbu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x9302f6u; recomp_jump(c, 0x9302fbu); return;
}
__attribute__((noinline)) void fn_009302fb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 009302fb MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x9302fbu; recomp_jump(c, 0x9302feu); return;
}
__attribute__((noinline)) void fn_009302fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 009302fe MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930301 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930303 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930305 PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930307 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93030cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930307u; recomp_jump(c, 0x93030cu); return;
}
__attribute__((noinline)) void fn_0093030c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0093030c MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0093030f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930311u; recomp_jump(c, 0x93031bu); return; }  /* 00930311 JNE 0x93031b */
    c->eip = 0x930311u; recomp_jump(c, 0x930313u); return;
}
__attribute__((noinline)) void fn_00930313(X86 *RECOMP_CTX c) {
    {   /* 00930313 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930318u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930313u; recomp_jump(c, 0x930318u); return;
}
__attribute__((noinline)) void fn_00930318(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930318 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930318u; recomp_jump(c, 0x93031bu); return;
}
__attribute__((noinline)) void fn_0093031b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0093031b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0093031e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930320 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930322 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930324 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930329u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930324u; recomp_jump(c, 0x930329u); return;
}
__attribute__((noinline)) void fn_00930329(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930329 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0093032c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93032eu; recomp_jump(c, 0x930338u); return; }  /* 0093032e JNE 0x930338 */
    c->eip = 0x93032eu; recomp_jump(c, 0x930330u); return;
}
__attribute__((noinline)) void fn_00930330(X86 *RECOMP_CTX c) {
    {   /* 00930330 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930335u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930330u; recomp_jump(c, 0x930335u); return;
}
__attribute__((noinline)) void fn_00930335(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930335 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930335u; recomp_jump(c, 0x930338u); return;
}
__attribute__((noinline)) void fn_00930338(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930338 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0093033b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093033d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093033f PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930341 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930346u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930341u; recomp_jump(c, 0x930346u); return;
}
__attribute__((noinline)) void fn_00930346(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb50488u);  /* 00930346 MOV ECX,dword ptr [0xb50488] */
    c->r[2] = rd32(0xb50b10u);  /* 0093034c MOV EDX,dword ptr [0xb50b10] */
    c->r[0] = rd32(0xb4fe00u);  /* 00930352 MOV EAX,dword ptr [0xb4fe00] */
    wr32(0xb504a0u, (uint32_t)(c->r[1]));  /* 00930357 MOV dword ptr [0xb504a0],ECX */
    c->r[1] = rd32(0xb51198u);  /* 0093035d MOV ECX,dword ptr [0xb51198] */
    wr32(0xb511b0u, (uint32_t)(c->r[1]));  /* 00930363 MOV dword ptr [0xb511b0],ECX */
    {   /* 00930369 PUSH 0xb53ad8 */
        uint32_t v_ = 0xb53ad8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0093036e LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50b28u, (uint32_t)(c->r[2]));  /* 00930372 MOV dword ptr [0xb50b28],EDX */
    wr32(0xb4fe18u, (uint32_t)(c->r[0]));  /* 00930378 MOV dword ptr [0xb4fe18],EAX */
    {   /* 0093037d CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x930382u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x93037du; recomp_jump(c, 0x930382u); return;
}
__attribute__((noinline)) void fn_00930382(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 00930382 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 00930386 CMP dword ptr [ESI + 0x18],EBX */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_cf) { c->eip = 0x930389u; recomp_jump(c, 0x9305c7u); return; }  /* 00930389 JAE 0x9305c7 */
    c->eip = 0x930389u; recomp_jump(c, 0x93038fu); return;
}
__attribute__((noinline)) void fn_0093038f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0093038f LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00930393 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930394 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930399u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x930394u; recomp_jump(c, 0x930399u); return;
}
__attribute__((noinline)) void fn_00930399(X86 *RECOMP_CTX c) {
    {   /* 00930399 ADD ESP,0x4 */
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
    {   /* 0093039c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0093039d LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x72u));  /* 009303a1 MOV byte ptr [ESP + 0x2c],0x72 */
    {   /* 009303a6 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x9303abu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x9303a6u; recomp_jump(c, 0x9303abu); return;
}
__attribute__((noinline)) void fn_009303ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 009303ab MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 009303af TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 009303b1 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x9303b6u; recomp_jump(c, 0x9303ceu); return; }  /* 009303b6 JE 0x9303ce */
    c->eip = 0x9303b6u; recomp_jump(c, 0x9303b8u); return;
}
__attribute__((noinline)) void fn_009303b8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 009303b8 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 009303bb MOV ECX,EAX */
    {   /* 009303bd ADD EAX,0x5c */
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
    {   /* 009303c0 DEC EDI */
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
    c->r[2] = c->r[7];  /* 009303c1 MOV EDX,EDI */
    {   /* 009303c3 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 009303c5 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x9303c7u; recomp_jump(c, 0x9303ceu); return; }  /* 009303c7 JNE 0x9303ce */
    c->eip = 0x9303c7u; recomp_jump(c, 0x9303c9u); return;
}
__attribute__((noinline)) void fn_009303c9(X86 *RECOMP_CTX c) {
    {   /* 009303c9 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x9303ceu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x9303c9u; recomp_jump(c, 0x9303ceu); return;
}
__attribute__((noinline)) void fn_009303ce(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 009303ce MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 009303d2 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009303d4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009303d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009303d8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009303d9 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x9303deu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x9303d9u; recomp_jump(c, 0x9303deu); return;
}
__attribute__((noinline)) void fn_009303de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 009303de MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 009303e1 ADD ESP,0x10 */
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
    {   /* 009303e4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009303e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009303e6 MOV ECX,ESI */
    {   /* 009303e8 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9303edu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x9303e8u; recomp_jump(c, 0x9303edu); return;
}
__attribute__((noinline)) void fn_009303ed(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 009303ed LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 009303f1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009303f2 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x9303f7u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x9303f2u; recomp_jump(c, 0x9303f7u); return;
}
__attribute__((noinline)) void fn_009303f7(X86 *RECOMP_CTX c) {
    {   /* 009303f7 ADD ESP,0x4 */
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
    {   /* 009303fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 009303fb LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x73u));  /* 009303ff MOV byte ptr [ESP + 0x2c],0x73 */
    {   /* 00930404 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x930409u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x930404u; recomp_jump(c, 0x930409u); return;
}
__attribute__((noinline)) void fn_00930409(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930409 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093040d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0093040f MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x930414u; recomp_jump(c, 0x93042cu); return; }  /* 00930414 JE 0x93042c */
    c->eip = 0x930414u; recomp_jump(c, 0x930416u); return;
}
__attribute__((noinline)) void fn_00930416(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 00930416 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00930419 MOV ECX,EAX */
    {   /* 0093041b ADD EAX,0x5c */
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
    {   /* 0093041e DEC EDI */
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
    c->r[2] = c->r[7];  /* 0093041f MOV EDX,EDI */
    {   /* 00930421 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00930423 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x930425u; recomp_jump(c, 0x93042cu); return; }  /* 00930425 JNE 0x93042c */
    c->eip = 0x930425u; recomp_jump(c, 0x930427u); return;
}
__attribute__((noinline)) void fn_00930427(X86 *RECOMP_CTX c) {
    {   /* 00930427 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x93042cu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x930427u; recomp_jump(c, 0x93042cu); return;
}
__attribute__((noinline)) void fn_0093042c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0093042c MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00930430 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930432 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930434 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930436 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930437 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x93043cu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x930437u; recomp_jump(c, 0x93043cu); return;
}
__attribute__((noinline)) void fn_0093043c(X86 *RECOMP_CTX c) {
    {   /* 0093043c ADD ESP,0x10 */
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
    {   /* 0093043f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930440 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930442 MOV ECX,ESI */
    {   /* 00930444 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930449u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x930444u; recomp_jump(c, 0x930449u); return;
}
__attribute__((noinline)) void fn_00930449(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 00930449 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0093044d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093044e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930453u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x93044eu; recomp_jump(c, 0x930453u); return;
}
__attribute__((noinline)) void fn_00930453(X86 *RECOMP_CTX c) {
    {   /* 00930453 ADD ESP,0x4 */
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
    {   /* 00930456 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00930457 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x74u));  /* 0093045b MOV byte ptr [ESP + 0x2c],0x74 */
    {   /* 00930460 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x930465u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x930460u; recomp_jump(c, 0x930465u); return;
}
__attribute__((noinline)) void fn_00930465(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930465 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00930469 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0093046b MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x930470u; recomp_jump(c, 0x930488u); return; }  /* 00930470 JE 0x930488 */
    c->eip = 0x930470u; recomp_jump(c, 0x930472u); return;
}
__attribute__((noinline)) void fn_00930472(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 00930472 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00930475 MOV ECX,EAX */
    {   /* 00930477 ADD EAX,0x5c */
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
    {   /* 0093047a DEC EDI */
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
    c->r[2] = c->r[7];  /* 0093047b MOV EDX,EDI */
    {   /* 0093047d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0093047f MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x930481u; recomp_jump(c, 0x930488u); return; }  /* 00930481 JNE 0x930488 */
    c->eip = 0x930481u; recomp_jump(c, 0x930483u); return;
}
__attribute__((noinline)) void fn_00930483(X86 *RECOMP_CTX c) {
    {   /* 00930483 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x930488u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x930483u; recomp_jump(c, 0x930488u); return;
}
__attribute__((noinline)) void fn_00930488(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00930488 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0093048c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093048e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930490 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930492 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930493 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x930498u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x930493u; recomp_jump(c, 0x930498u); return;
}
__attribute__((noinline)) void fn_00930498(X86 *RECOMP_CTX c) {
    {   /* 00930498 ADD ESP,0x10 */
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
    {   /* 0093049b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093049c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093049e MOV ECX,ESI */
    {   /* 009304a0 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9304a5u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x9304a0u; recomp_jump(c, 0x9304a5u); return;
}
__attribute__((noinline)) void fn_009304a5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 009304a5 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 009304a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009304aa CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x9304afu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x9304aau; recomp_jump(c, 0x9304afu); return;
}
__attribute__((noinline)) void fn_009304af(X86 *RECOMP_CTX c) {
    {   /* 009304af ADD ESP,0x4 */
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
    {   /* 009304b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 009304b3 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x75u));  /* 009304b7 MOV byte ptr [ESP + 0x2c],0x75 */
    {   /* 009304bc CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x9304c1u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x9304bcu; recomp_jump(c, 0x9304c1u); return;
}
__attribute__((noinline)) void fn_009304c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 009304c1 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 009304c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 009304c7 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x9304ccu; recomp_jump(c, 0x9304e4u); return; }  /* 009304cc JE 0x9304e4 */
    c->eip = 0x9304ccu; recomp_jump(c, 0x9304ceu); return;
}
__attribute__((noinline)) void fn_009304ce(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 009304ce MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 009304d1 MOV ECX,EAX */
    {   /* 009304d3 ADD EAX,0x5c */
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
    {   /* 009304d6 DEC EDI */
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
    c->r[2] = c->r[7];  /* 009304d7 MOV EDX,EDI */
    {   /* 009304d9 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 009304db MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x9304ddu; recomp_jump(c, 0x9304e4u); return; }  /* 009304dd JNE 0x9304e4 */
    c->eip = 0x9304ddu; recomp_jump(c, 0x9304dfu); return;
}
__attribute__((noinline)) void fn_009304df(X86 *RECOMP_CTX c) {
    {   /* 009304df CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x9304e4u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x9304dfu; recomp_jump(c, 0x9304e4u); return;
}
__attribute__((noinline)) void fn_009304e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f420u);  /* 009304e4 MOV ECX,dword ptr [0xb4f420] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 009304ea MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 009304ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009304ef MOV ECX,EDI */
    {   /* 009304f1 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9304f6u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x9304f1u; recomp_jump(c, 0x9304f6u); return;
}
__attribute__((noinline)) void fn_009304f6(X86 *RECOMP_CTX c) {
    {   /* 009304f6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009304f8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009304fa PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009304fc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009304fd CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x930502u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x9304fdu; recomp_jump(c, 0x930502u); return;
}
__attribute__((noinline)) void fn_00930502(X86 *RECOMP_CTX c) {
    {   /* 00930502 ADD ESP,0x10 */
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
    {   /* 00930505 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930506 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930508 MOV ECX,ESI */
    {   /* 0093050a CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93050fu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x93050au; recomp_jump(c, 0x93050fu); return;
}
__attribute__((noinline)) void fn_0093050f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0093050f LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00930513 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930514 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930519u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x930514u; recomp_jump(c, 0x930519u); return;
}
__attribute__((noinline)) void fn_00930519(X86 *RECOMP_CTX c) {
    {   /* 00930519 ADD ESP,0x4 */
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
    {   /* 0093051c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0093051d LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x76u));  /* 00930521 MOV byte ptr [ESP + 0x2c],0x76 */
    {   /* 00930526 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x93052bu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x930526u; recomp_jump(c, 0x93052bu); return;
}
__attribute__((noinline)) void fn_0093052b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0093052b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093052f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 00930531 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x930536u; recomp_jump(c, 0x93054eu); return; }  /* 00930536 JE 0x93054e */
    c->eip = 0x930536u; recomp_jump(c, 0x930538u); return;
}
__attribute__((noinline)) void fn_00930538(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 00930538 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0093053b MOV ECX,EAX */
    {   /* 0093053d ADD EAX,0x5c */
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
    {   /* 00930540 DEC EDI */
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
    c->r[2] = c->r[7];  /* 00930541 MOV EDX,EDI */
    {   /* 00930543 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00930545 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x930547u; recomp_jump(c, 0x93054eu); return; }  /* 00930547 JNE 0x93054e */
    c->eip = 0x930547u; recomp_jump(c, 0x930549u); return;
}
__attribute__((noinline)) void fn_00930549(X86 *RECOMP_CTX c) {
    {   /* 00930549 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x93054eu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x930549u; recomp_jump(c, 0x93054eu); return;
}
__attribute__((noinline)) void fn_0093054e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0093054e MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00930552 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930554 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930556 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930558 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930559 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x93055eu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x930559u; recomp_jump(c, 0x93055eu); return;
}
__attribute__((noinline)) void fn_0093055e(X86 *RECOMP_CTX c) {
    {   /* 0093055e ADD ESP,0x10 */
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
    {   /* 00930561 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930562 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930564 MOV ECX,ESI */
    {   /* 00930566 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93056bu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x930566u; recomp_jump(c, 0x93056bu); return;
}
__attribute__((noinline)) void fn_0093056b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0093056b LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093056f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930570 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930575u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x930570u; recomp_jump(c, 0x930575u); return;
}
__attribute__((noinline)) void fn_00930575(X86 *RECOMP_CTX c) {
    {   /* 00930575 ADD ESP,0x4 */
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
    {   /* 00930578 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00930579 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x77u));  /* 0093057d MOV byte ptr [ESP + 0x2c],0x77 */
    {   /* 00930582 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x930587u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x930582u; recomp_jump(c, 0x930587u); return;
}
__attribute__((noinline)) void fn_00930587(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930587 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093058b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0093058d MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x930592u; recomp_jump(c, 0x9305aau); return; }  /* 00930592 JE 0x9305aa */
    c->eip = 0x930592u; recomp_jump(c, 0x930594u); return;
}
__attribute__((noinline)) void fn_00930594(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 00930594 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00930597 MOV ECX,EAX */
    {   /* 00930599 ADD EAX,0x5c */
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
    {   /* 0093059c DEC EDI */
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
    c->r[2] = c->r[7];  /* 0093059d MOV EDX,EDI */
    {   /* 0093059f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 009305a1 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x9305a3u; recomp_jump(c, 0x9305aau); return; }  /* 009305a3 JNE 0x9305aa */
    c->eip = 0x9305a3u; recomp_jump(c, 0x9305a5u); return;
}
__attribute__((noinline)) void fn_009305a5(X86 *RECOMP_CTX c) {
    {   /* 009305a5 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x9305aau);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x9305a5u; recomp_jump(c, 0x9305aau); return;
}
__attribute__((noinline)) void fn_009305aa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 009305aa MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 009305ae PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009305b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009305b2 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009305b4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009305b5 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x9305bau);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x9305b5u; recomp_jump(c, 0x9305bau); return;
}
__attribute__((noinline)) void fn_009305ba(X86 *RECOMP_CTX c) {
    {   /* 009305ba ADD ESP,0x10 */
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
    {   /* 009305bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009305be PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009305c0 MOV ECX,ESI */
    {   /* 009305c2 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9305c7u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x9305c2u; recomp_jump(c, 0x9305c7u); return;
}
__attribute__((noinline)) void fn_009305c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x104u));  /* 009305c7 MOV EAX,dword ptr [EBP + 0x104] */
    {   /* 009305cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009305ce MOV ECX,ESI */
    {   /* 009305d0 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x9305d5u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x9305d0u; recomp_jump(c, 0x9305d5u); return;
}
__attribute__((noinline)) void fn_009305d5(X86 *RECOMP_CTX c) {
    {   /* 009305d5 PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009305d7 CALL 0x92a4b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9305dcu);
        recomp_call(c, 0x92a4b0u);
    }
    c->eip = 0x9305d7u; recomp_jump(c, 0x9305dcu); return;
}
__attribute__((noinline)) void fn_009305dc(X86 *RECOMP_CTX c) {
    {   /* 009305dc ADD ESP,0x4 */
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
    {   /* 009305df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009305e0 MOV ECX,ESI */
    {   /* 009305e2 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9305e7u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x9305e2u; recomp_jump(c, 0x9305e7u); return;
}
__attribute__((noinline)) void fn_009305e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 009305e7 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 009305ea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9305ecu; recomp_jump(c, 0x9305f6u); return; }  /* 009305ec JNE 0x9305f6 */
    c->eip = 0x9305ecu; recomp_jump(c, 0x9305eeu); return;
}
__attribute__((noinline)) void fn_009305ee(X86 *RECOMP_CTX c) {
    {   /* 009305ee CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9305f3u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x9305eeu; recomp_jump(c, 0x9305f3u); return;
}
__attribute__((noinline)) void fn_009305f3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 009305f3 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x9305f3u; recomp_jump(c, 0x9305f6u); return;
}
__attribute__((noinline)) void fn_009305f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 009305f6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 009305f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009305fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009305fd PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009305ff CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930604u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x9305ffu; recomp_jump(c, 0x930604u); return;
}
__attribute__((noinline)) void fn_00930604(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930604 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930607 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930609u; recomp_jump(c, 0x930613u); return; }  /* 00930609 JNE 0x930613 */
    c->eip = 0x930609u; recomp_jump(c, 0x93060bu); return;
}
__attribute__((noinline)) void fn_0093060b(X86 *RECOMP_CTX c) {
    {   /* 0093060b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930610u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x93060bu; recomp_jump(c, 0x930610u); return;
}
__attribute__((noinline)) void fn_00930610(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930610 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930610u; recomp_jump(c, 0x930613u); return;
}
__attribute__((noinline)) void fn_00930613(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930613 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930616 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930618 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093061a PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093061c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930621u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x93061cu; recomp_jump(c, 0x930621u); return;
}
__attribute__((noinline)) void fn_00930621(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930621 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930624 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930626u; recomp_jump(c, 0x930630u); return; }  /* 00930626 JNE 0x930630 */
    c->eip = 0x930626u; recomp_jump(c, 0x930628u); return;
}
__attribute__((noinline)) void fn_00930628(X86 *RECOMP_CTX c) {
    {   /* 00930628 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x93062du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930628u; recomp_jump(c, 0x93062du); return;
}
__attribute__((noinline)) void fn_0093062d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0093062d MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x93062du; recomp_jump(c, 0x930630u); return;
}
__attribute__((noinline)) void fn_00930630(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930630 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930633 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930635 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930637 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930639 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93063eu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930639u; recomp_jump(c, 0x93063eu); return;
}
__attribute__((noinline)) void fn_0093063e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0093063e MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930641 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930643u; recomp_jump(c, 0x93064du); return; }  /* 00930643 JNE 0x93064d */
    c->eip = 0x930643u; recomp_jump(c, 0x930645u); return;
}
__attribute__((noinline)) void fn_00930645(X86 *RECOMP_CTX c) {
    {   /* 00930645 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x93064au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930645u; recomp_jump(c, 0x93064au); return;
}
__attribute__((noinline)) void fn_0093064a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0093064a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x93064au; recomp_jump(c, 0x93064du); return;
}
__attribute__((noinline)) void fn_0093064d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0093064d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930650 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930652 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930654 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930656 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93065bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930656u; recomp_jump(c, 0x93065bu); return;
}
__attribute__((noinline)) void fn_0093065b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0093065b MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0093065e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930660u; recomp_jump(c, 0x93066au); return; }  /* 00930660 JNE 0x93066a */
    c->eip = 0x930660u; recomp_jump(c, 0x930662u); return;
}
__attribute__((noinline)) void fn_00930662(X86 *RECOMP_CTX c) {
    {   /* 00930662 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930667u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930662u; recomp_jump(c, 0x930667u); return;
}
__attribute__((noinline)) void fn_00930667(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930667 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930667u; recomp_jump(c, 0x93066au); return;
}
__attribute__((noinline)) void fn_0093066a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0093066a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0093066d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093066f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930671 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930673 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930678u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930673u; recomp_jump(c, 0x930678u); return;
}
__attribute__((noinline)) void fn_00930678(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930678 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0093067b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93067du; recomp_jump(c, 0x930687u); return; }  /* 0093067d JNE 0x930687 */
    c->eip = 0x93067du; recomp_jump(c, 0x93067fu); return;
}
__attribute__((noinline)) void fn_0093067f(X86 *RECOMP_CTX c) {
    {   /* 0093067f CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930684u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x93067fu; recomp_jump(c, 0x930684u); return;
}
__attribute__((noinline)) void fn_00930684(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930684 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930684u; recomp_jump(c, 0x930687u); return;
}
__attribute__((noinline)) void fn_00930687(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930687 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0093068a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093068c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093068e PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930690 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930695u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930690u; recomp_jump(c, 0x930695u); return;
}
__attribute__((noinline)) void fn_00930695(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930695 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930698 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93069au; recomp_jump(c, 0x9306a4u); return; }  /* 0093069a JNE 0x9306a4 */
    c->eip = 0x93069au; recomp_jump(c, 0x93069cu); return;
}
__attribute__((noinline)) void fn_0093069c(X86 *RECOMP_CTX c) {
    {   /* 0093069c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9306a1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x93069cu; recomp_jump(c, 0x9306a1u); return;
}
__attribute__((noinline)) void fn_009306a1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 009306a1 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x9306a1u; recomp_jump(c, 0x9306a4u); return;
}
__attribute__((noinline)) void fn_009306a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 009306a4 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 009306a7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009306a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009306ab PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009306ad CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9306b2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x9306adu; recomp_jump(c, 0x9306b2u); return;
}
__attribute__((noinline)) void fn_009306b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 009306b2 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 009306b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9306b7u; recomp_jump(c, 0x9306c1u); return; }  /* 009306b7 JNE 0x9306c1 */
    c->eip = 0x9306b7u; recomp_jump(c, 0x9306b9u); return;
}
__attribute__((noinline)) void fn_009306b9(X86 *RECOMP_CTX c) {
    {   /* 009306b9 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x9306beu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x9306b9u; recomp_jump(c, 0x9306beu); return;
}
__attribute__((noinline)) void fn_009306be(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 009306be MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x9306beu; recomp_jump(c, 0x9306c1u); return;
}
__attribute__((noinline)) void fn_009306c1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 009306c1 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 009306c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009306c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009306c8 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009306ca CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9306cfu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x9306cau; recomp_jump(c, 0x9306cfu); return;
}
__attribute__((noinline)) void fn_009306cf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb504a4u);  /* 009306cf MOV ECX,dword ptr [0xb504a4] */
    c->r[2] = rd32(0xb50b2cu);  /* 009306d5 MOV EDX,dword ptr [0xb50b2c] */
    c->r[0] = rd32(0xb4fe1cu);  /* 009306db MOV EAX,dword ptr [0xb4fe1c] */
    wr32(0xb504bcu, (uint32_t)(c->r[1]));  /* 009306e0 MOV dword ptr [0xb504bc],ECX */
    c->r[1] = rd32(0xb511b4u);  /* 009306e6 MOV ECX,dword ptr [0xb511b4] */
    wr32(0xb511ccu, (uint32_t)(c->r[1]));  /* 009306ec MOV dword ptr [0xb511cc],ECX */
    {   /* 009306f2 PUSH 0xb53adc */
        uint32_t v_ = 0xb53adcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 009306f7 LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50b44u, (uint32_t)(c->r[2]));  /* 009306fb MOV dword ptr [0xb50b44],EDX */
    wr32(0xb4fe34u, (uint32_t)(c->r[0]));  /* 00930701 MOV dword ptr [0xb4fe34],EAX */
    {   /* 00930706 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x93070bu);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x930706u; recomp_jump(c, 0x93070bu); return;
}
__attribute__((noinline)) void fn_0093070b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0093070b MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0093070f MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 00930712 CMP EAX,0x8 */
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
    if (!c->eflags_cf) { c->eip = 0x930715u; recomp_jump(c, 0x930a07u); return; }  /* 00930715 JAE 0x930a07 */
    c->eip = 0x930715u; recomp_jump(c, 0x93071bu); return;
}
__attribute__((noinline)) void fn_0093071b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0093071b LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0093071f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930720 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930725u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x930720u; recomp_jump(c, 0x930725u); return;
}
__attribute__((noinline)) void fn_00930725(X86 *RECOMP_CTX c) {
    {   /* 00930725 ADD ESP,0x4 */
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
    {   /* 00930728 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00930729 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x78u));  /* 0093072d MOV byte ptr [ESP + 0x2c],0x78 */
    {   /* 00930732 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x930737u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x930732u; recomp_jump(c, 0x930737u); return;
}
__attribute__((noinline)) void fn_00930737(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930737 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093073b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0093073d MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x930742u; recomp_jump(c, 0x93075au); return; }  /* 00930742 JE 0x93075a */
    c->eip = 0x930742u; recomp_jump(c, 0x930744u); return;
}
__attribute__((noinline)) void fn_00930744(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 00930744 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00930747 MOV ECX,EAX */
    {   /* 00930749 ADD EAX,0x5c */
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
    {   /* 0093074c DEC EDI */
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
    c->r[2] = c->r[7];  /* 0093074d MOV EDX,EDI */
    {   /* 0093074f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00930751 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x930753u; recomp_jump(c, 0x93075au); return; }  /* 00930753 JNE 0x93075a */
    c->eip = 0x930753u; recomp_jump(c, 0x930755u); return;
}
__attribute__((noinline)) void fn_00930755(X86 *RECOMP_CTX c) {
    {   /* 00930755 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x93075au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x930755u; recomp_jump(c, 0x93075au); return;
}
__attribute__((noinline)) void fn_0093075a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0093075a MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0093075e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930760 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930762 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930764 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930765 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x93076au);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x930765u; recomp_jump(c, 0x93076au); return;
}
__attribute__((noinline)) void fn_0093076a(X86 *RECOMP_CTX c) {
    {   /* 0093076a ADD ESP,0x10 */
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
    {   /* 0093076d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093076e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930770 MOV ECX,ESI */
    {   /* 00930772 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930777u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x930772u; recomp_jump(c, 0x930777u); return;
}
__attribute__((noinline)) void fn_00930777(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 00930777 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093077b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093077c CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930781u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x93077cu; recomp_jump(c, 0x930781u); return;
}
__attribute__((noinline)) void fn_00930781(X86 *RECOMP_CTX c) {
    {   /* 00930781 ADD ESP,0x4 */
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
    {   /* 00930784 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00930785 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x79u));  /* 00930789 MOV byte ptr [ESP + 0x2c],0x79 */
    {   /* 0093078e CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x930793u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x93078eu; recomp_jump(c, 0x930793u); return;
}
__attribute__((noinline)) void fn_00930793(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930793 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00930797 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 00930799 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x93079eu; recomp_jump(c, 0x9307b6u); return; }  /* 0093079e JE 0x9307b6 */
    c->eip = 0x93079eu; recomp_jump(c, 0x9307a0u); return;
}
__attribute__((noinline)) void fn_009307a0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 009307a0 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 009307a3 MOV ECX,EAX */
    {   /* 009307a5 ADD EAX,0x5c */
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
    {   /* 009307a8 DEC EDI */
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
    c->r[2] = c->r[7];  /* 009307a9 MOV EDX,EDI */
    {   /* 009307ab TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 009307ad MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x9307afu; recomp_jump(c, 0x9307b6u); return; }  /* 009307af JNE 0x9307b6 */
    c->eip = 0x9307afu; recomp_jump(c, 0x9307b1u); return;
}
__attribute__((noinline)) void fn_009307b1(X86 *RECOMP_CTX c) {
    {   /* 009307b1 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x9307b6u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x9307b1u; recomp_jump(c, 0x9307b6u); return;
}
__attribute__((noinline)) void fn_009307b6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 009307b6 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 009307ba PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009307bc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009307be PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009307c0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009307c1 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x9307c6u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x9307c1u; recomp_jump(c, 0x9307c6u); return;
}
__attribute__((noinline)) void fn_009307c6(X86 *RECOMP_CTX c) {
    {   /* 009307c6 ADD ESP,0x10 */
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
    {   /* 009307c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009307ca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009307cc MOV ECX,ESI */
    {   /* 009307ce CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9307d3u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x9307ceu; recomp_jump(c, 0x9307d3u); return;
}
__attribute__((noinline)) void fn_009307d3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 009307d3 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 009307d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009307d8 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x9307ddu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x9307d8u; recomp_jump(c, 0x9307ddu); return;
}
__attribute__((noinline)) void fn_009307dd(X86 *RECOMP_CTX c) {
    {   /* 009307dd ADD ESP,0x4 */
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
    {   /* 009307e0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 009307e1 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x7au));  /* 009307e5 MOV byte ptr [ESP + 0x2c],0x7a */
    {   /* 009307ea CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x9307efu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x9307eau; recomp_jump(c, 0x9307efu); return;
}
__attribute__((noinline)) void fn_009307ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 009307ef MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 009307f3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 009307f5 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x9307fau; recomp_jump(c, 0x930812u); return; }  /* 009307fa JE 0x930812 */
    c->eip = 0x9307fau; recomp_jump(c, 0x9307fcu); return;
}
__attribute__((noinline)) void fn_009307fc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 009307fc MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 009307ff MOV ECX,EAX */
    {   /* 00930801 ADD EAX,0x5c */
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
    {   /* 00930804 DEC EDI */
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
    c->r[2] = c->r[7];  /* 00930805 MOV EDX,EDI */
    {   /* 00930807 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00930809 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x93080bu; recomp_jump(c, 0x930812u); return; }  /* 0093080b JNE 0x930812 */
    c->eip = 0x93080bu; recomp_jump(c, 0x93080du); return;
}
__attribute__((noinline)) void fn_0093080d(X86 *RECOMP_CTX c) {
    {   /* 0093080d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x930812u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x93080du; recomp_jump(c, 0x930812u); return;
}
__attribute__((noinline)) void fn_00930812(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00930812 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00930816 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930818 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093081a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093081c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093081d CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x930822u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x93081du; recomp_jump(c, 0x930822u); return;
}
__attribute__((noinline)) void fn_00930822(X86 *RECOMP_CTX c) {
    {   /* 00930822 ADD ESP,0x10 */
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
    {   /* 00930825 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930826 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930828 MOV ECX,ESI */
    {   /* 0093082a CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93082fu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x93082au; recomp_jump(c, 0x93082fu); return;
}
__attribute__((noinline)) void fn_0093082f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0093082f LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00930833 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930834 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930839u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x930834u; recomp_jump(c, 0x930839u); return;
}
__attribute__((noinline)) void fn_00930839(X86 *RECOMP_CTX c) {
    {   /* 00930839 ADD ESP,0x4 */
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
    {   /* 0093083c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0093083d LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x7bu));  /* 00930841 MOV byte ptr [ESP + 0x2c],0x7b */
    {   /* 00930846 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x93084bu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x930846u; recomp_jump(c, 0x93084bu); return;
}
__attribute__((noinline)) void fn_0093084b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0093084b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093084f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 00930851 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x930856u; recomp_jump(c, 0x93086eu); return; }  /* 00930856 JE 0x93086e */
    c->eip = 0x930856u; recomp_jump(c, 0x930858u); return;
}
__attribute__((noinline)) void fn_00930858(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 00930858 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0093085b MOV ECX,EAX */
    {   /* 0093085d ADD EAX,0x5c */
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
    {   /* 00930860 DEC EDI */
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
    c->r[2] = c->r[7];  /* 00930861 MOV EDX,EDI */
    {   /* 00930863 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00930865 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x930867u; recomp_jump(c, 0x93086eu); return; }  /* 00930867 JNE 0x93086e */
    c->eip = 0x930867u; recomp_jump(c, 0x930869u); return;
}
__attribute__((noinline)) void fn_00930869(X86 *RECOMP_CTX c) {
    {   /* 00930869 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x93086eu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x930869u; recomp_jump(c, 0x93086eu); return;
}
__attribute__((noinline)) void fn_0093086e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0093086e MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00930872 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930874 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930876 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930878 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930879 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x93087eu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x930879u; recomp_jump(c, 0x93087eu); return;
}
__attribute__((noinline)) void fn_0093087e(X86 *RECOMP_CTX c) {
    {   /* 0093087e ADD ESP,0x10 */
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
    {   /* 00930881 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930882 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930884 MOV ECX,ESI */
    {   /* 00930886 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93088bu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x930886u; recomp_jump(c, 0x93088bu); return;
}
__attribute__((noinline)) void fn_0093088b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0093088b LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093088f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930890 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x930895u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x930890u; recomp_jump(c, 0x930895u); return;
}
__attribute__((noinline)) void fn_00930895(X86 *RECOMP_CTX c) {
    {   /* 00930895 ADD ESP,0x4 */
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
    {   /* 00930898 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00930899 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x7cu));  /* 0093089d MOV byte ptr [ESP + 0x2c],0x7c */
    {   /* 009308a2 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x9308a7u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x9308a2u; recomp_jump(c, 0x9308a7u); return;
}
__attribute__((noinline)) void fn_009308a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 009308a7 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 009308ab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 009308ad MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x9308b2u; recomp_jump(c, 0x9308cau); return; }  /* 009308b2 JE 0x9308ca */
    c->eip = 0x9308b2u; recomp_jump(c, 0x9308b4u); return;
}
__attribute__((noinline)) void fn_009308b4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 009308b4 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 009308b7 MOV ECX,EAX */
    {   /* 009308b9 ADD EAX,0x5c */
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
    {   /* 009308bc DEC EDI */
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
    c->r[2] = c->r[7];  /* 009308bd MOV EDX,EDI */
    {   /* 009308bf TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 009308c1 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x9308c3u; recomp_jump(c, 0x9308cau); return; }  /* 009308c3 JNE 0x9308ca */
    c->eip = 0x9308c3u; recomp_jump(c, 0x9308c5u); return;
}
__attribute__((noinline)) void fn_009308c5(X86 *RECOMP_CTX c) {
    {   /* 009308c5 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x9308cau);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x9308c5u; recomp_jump(c, 0x9308cau); return;
}
__attribute__((noinline)) void fn_009308ca(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 009308ca MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 009308ce PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009308d0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009308d2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009308d4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009308d5 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x9308dau);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x9308d5u; recomp_jump(c, 0x9308dau); return;
}
__attribute__((noinline)) void fn_009308da(X86 *RECOMP_CTX c) {
    {   /* 009308da ADD ESP,0x10 */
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
    {   /* 009308dd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009308de PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009308e0 MOV ECX,ESI */
    {   /* 009308e2 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9308e7u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x9308e2u; recomp_jump(c, 0x9308e7u); return;
}
__attribute__((noinline)) void fn_009308e7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 009308e7 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 009308eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009308ec CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x9308f1u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x9308ecu; recomp_jump(c, 0x9308f1u); return;
}
__attribute__((noinline)) void fn_009308f1(X86 *RECOMP_CTX c) {
    {   /* 009308f1 ADD ESP,0x4 */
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
    {   /* 009308f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 009308f5 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x7du));  /* 009308f9 MOV byte ptr [ESP + 0x2c],0x7d */
    {   /* 009308fe CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x930903u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x9308feu; recomp_jump(c, 0x930903u); return;
}
__attribute__((noinline)) void fn_00930903(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930903 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00930907 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 00930909 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x93090eu; recomp_jump(c, 0x930926u); return; }  /* 0093090e JE 0x930926 */
    c->eip = 0x93090eu; recomp_jump(c, 0x930910u); return;
}
__attribute__((noinline)) void fn_00930910(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 00930910 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 00930913 MOV ECX,EAX */
    {   /* 00930915 ADD EAX,0x5c */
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
    {   /* 00930918 DEC EDI */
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
    c->r[2] = c->r[7];  /* 00930919 MOV EDX,EDI */
    {   /* 0093091b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0093091d MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x93091fu; recomp_jump(c, 0x930926u); return; }  /* 0093091f JNE 0x930926 */
    c->eip = 0x93091fu; recomp_jump(c, 0x930921u); return;
}
__attribute__((noinline)) void fn_00930921(X86 *RECOMP_CTX c) {
    {   /* 00930921 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x930926u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x930921u; recomp_jump(c, 0x930926u); return;
}
__attribute__((noinline)) void fn_00930926(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00930926 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0093092a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093092c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093092e PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930930 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930931 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x930936u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x930931u; recomp_jump(c, 0x930936u); return;
}
__attribute__((noinline)) void fn_00930936(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f420u);  /* 00930936 MOV EDX,dword ptr [0xb4f420] */
    {   /* 0093093c ADD ESP,0x10 */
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
    {   /* 0093093f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00930940 MOV ECX,EDI */
    {   /* 00930942 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930947u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x930942u; recomp_jump(c, 0x930947u); return;
}
__attribute__((noinline)) void fn_00930947(X86 *RECOMP_CTX c) {
    {   /* 00930947 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930948 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093094a MOV ECX,ESI */
    {   /* 0093094c CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930951u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x93094cu; recomp_jump(c, 0x930951u); return;
}
__attribute__((noinline)) void fn_00930951(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 00930951 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 00930955 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930956 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x93095bu);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x930956u; recomp_jump(c, 0x93095bu); return;
}
__attribute__((noinline)) void fn_0093095b(X86 *RECOMP_CTX c) {
    {   /* 0093095b ADD ESP,0x4 */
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
    {   /* 0093095e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0093095f LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x7eu));  /* 00930963 MOV byte ptr [ESP + 0x2c],0x7e */
    {   /* 00930968 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x93096du);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x930968u; recomp_jump(c, 0x93096du); return;
}
__attribute__((noinline)) void fn_0093096d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0093096d MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00930971 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 00930973 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x930978u; recomp_jump(c, 0x930990u); return; }  /* 00930978 JE 0x930990 */
    c->eip = 0x930978u; recomp_jump(c, 0x93097au); return;
}
__attribute__((noinline)) void fn_0093097a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0093097a MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0093097d MOV ECX,EAX */
    {   /* 0093097f ADD EAX,0x5c */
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
    {   /* 00930982 DEC EDI */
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
    c->r[2] = c->r[7];  /* 00930983 MOV EDX,EDI */
    {   /* 00930985 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00930987 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x930989u; recomp_jump(c, 0x930990u); return; }  /* 00930989 JNE 0x930990 */
    c->eip = 0x930989u; recomp_jump(c, 0x93098bu); return;
}
__attribute__((noinline)) void fn_0093098b(X86 *RECOMP_CTX c) {
    {   /* 0093098b CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x930990u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x93098bu; recomp_jump(c, 0x930990u); return;
}
__attribute__((noinline)) void fn_00930990(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00930990 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00930994 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930996 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930998 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930999 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093099a CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x93099fu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x93099au; recomp_jump(c, 0x93099fu); return;
}
__attribute__((noinline)) void fn_0093099f(X86 *RECOMP_CTX c) {
    {   /* 0093099f ADD ESP,0x10 */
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
    {   /* 009309a2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009309a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009309a4 MOV ECX,ESI */
    {   /* 009309a6 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9309abu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x9309a6u; recomp_jump(c, 0x9309abu); return;
}
__attribute__((noinline)) void fn_009309ab(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 009309ab LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 009309af PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009309b0 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x9309b5u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x9309b0u; recomp_jump(c, 0x9309b5u); return;
}
__attribute__((noinline)) void fn_009309b5(X86 *RECOMP_CTX c) {
    {   /* 009309b5 ADD ESP,0x4 */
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
    {   /* 009309b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 009309b9 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x7fu));  /* 009309bd MOV byte ptr [ESP + 0x2c],0x7f */
    {   /* 009309c2 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x9309c7u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x9309c2u; recomp_jump(c, 0x9309c7u); return;
}
__attribute__((noinline)) void fn_009309c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 009309c7 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 009309cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 009309cd MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x9309d2u; recomp_jump(c, 0x9309eau); return; }  /* 009309d2 JE 0x9309ea */
    c->eip = 0x9309d2u; recomp_jump(c, 0x9309d4u); return;
}
__attribute__((noinline)) void fn_009309d4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 009309d4 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 009309d7 MOV ECX,EAX */
    {   /* 009309d9 ADD EAX,0x5c */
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
    {   /* 009309dc DEC EDI */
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
    c->r[2] = c->r[7];  /* 009309dd MOV EDX,EDI */
    {   /* 009309df TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 009309e1 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x9309e3u; recomp_jump(c, 0x9309eau); return; }  /* 009309e3 JNE 0x9309ea */
    c->eip = 0x9309e3u; recomp_jump(c, 0x9309e5u); return;
}
__attribute__((noinline)) void fn_009309e5(X86 *RECOMP_CTX c) {
    {   /* 009309e5 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x9309eau);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x9309e5u; recomp_jump(c, 0x9309eau); return;
}
__attribute__((noinline)) void fn_009309ea(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 009309ea MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 009309ee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009309f0 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009309f2 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009309f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009309f5 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x9309fau);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x9309f5u; recomp_jump(c, 0x9309fau); return;
}
__attribute__((noinline)) void fn_009309fa(X86 *RECOMP_CTX c) {
    {   /* 009309fa ADD ESP,0x10 */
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
    {   /* 009309fd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009309fe PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930a00 MOV ECX,ESI */
    {   /* 00930a02 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a07u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x930a02u; recomp_jump(c, 0x930a07u); return;
}
__attribute__((noinline)) void fn_00930a07(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x108u));  /* 00930a07 MOV EAX,dword ptr [EBP + 0x108] */
    {   /* 00930a0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930a0e MOV ECX,ESI */
    {   /* 00930a10 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a15u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x930a10u; recomp_jump(c, 0x930a15u); return;
}
__attribute__((noinline)) void fn_00930a15(X86 *RECOMP_CTX c) {
    {   /* 00930a15 PUSH 0x7a */
        uint32_t v_ = 0x7au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a17 CALL 0x92a4b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a1cu);
        recomp_call(c, 0x92a4b0u);
    }
    c->eip = 0x930a17u; recomp_jump(c, 0x930a1cu); return;
}
__attribute__((noinline)) void fn_00930a1c(X86 *RECOMP_CTX c) {
    {   /* 00930a1c ADD ESP,0x4 */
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
    {   /* 00930a1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930a20 MOV ECX,ESI */
    {   /* 00930a22 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a27u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x930a22u; recomp_jump(c, 0x930a27u); return;
}
__attribute__((noinline)) void fn_00930a27(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930a27 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930a2a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930a2cu; recomp_jump(c, 0x930a36u); return; }  /* 00930a2c JNE 0x930a36 */
    c->eip = 0x930a2cu; recomp_jump(c, 0x930a2eu); return;
}
__attribute__((noinline)) void fn_00930a2e(X86 *RECOMP_CTX c) {
    {   /* 00930a2e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a33u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930a2eu; recomp_jump(c, 0x930a33u); return;
}
__attribute__((noinline)) void fn_00930a33(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930a33 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930a33u; recomp_jump(c, 0x930a36u); return;
}
__attribute__((noinline)) void fn_00930a36(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930a36 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930a39 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a3b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a3d PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a3f CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a44u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930a3fu; recomp_jump(c, 0x930a44u); return;
}
__attribute__((noinline)) void fn_00930a44(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930a44 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930a47 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930a49u; recomp_jump(c, 0x930a53u); return; }  /* 00930a49 JNE 0x930a53 */
    c->eip = 0x930a49u; recomp_jump(c, 0x930a4bu); return;
}
__attribute__((noinline)) void fn_00930a4b(X86 *RECOMP_CTX c) {
    {   /* 00930a4b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a50u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930a4bu; recomp_jump(c, 0x930a50u); return;
}
__attribute__((noinline)) void fn_00930a50(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930a50 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930a50u; recomp_jump(c, 0x930a53u); return;
}
__attribute__((noinline)) void fn_00930a53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930a53 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930a56 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a58 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a5a PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a5c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a61u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930a5cu; recomp_jump(c, 0x930a61u); return;
}
__attribute__((noinline)) void fn_00930a61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930a61 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930a64 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930a66u; recomp_jump(c, 0x930a70u); return; }  /* 00930a66 JNE 0x930a70 */
    c->eip = 0x930a66u; recomp_jump(c, 0x930a68u); return;
}
__attribute__((noinline)) void fn_00930a68(X86 *RECOMP_CTX c) {
    {   /* 00930a68 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a6du);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930a68u; recomp_jump(c, 0x930a6du); return;
}
__attribute__((noinline)) void fn_00930a6d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930a6d MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930a6du; recomp_jump(c, 0x930a70u); return;
}
__attribute__((noinline)) void fn_00930a70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930a70 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930a73 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a75 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a77 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a79 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a7eu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930a79u; recomp_jump(c, 0x930a7eu); return;
}
__attribute__((noinline)) void fn_00930a7e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930a7e MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930a81 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930a83u; recomp_jump(c, 0x930a8du); return; }  /* 00930a83 JNE 0x930a8d */
    c->eip = 0x930a83u; recomp_jump(c, 0x930a85u); return;
}
__attribute__((noinline)) void fn_00930a85(X86 *RECOMP_CTX c) {
    {   /* 00930a85 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a8au);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930a85u; recomp_jump(c, 0x930a8au); return;
}
__attribute__((noinline)) void fn_00930a8a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930a8a MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930a8au; recomp_jump(c, 0x930a8du); return;
}
__attribute__((noinline)) void fn_00930a8d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930a8d MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930a90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a92 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a94 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930a96 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930a9bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930a96u; recomp_jump(c, 0x930a9bu); return;
}
__attribute__((noinline)) void fn_00930a9b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930a9b MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930a9e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930aa0u; recomp_jump(c, 0x930aaau); return; }  /* 00930aa0 JNE 0x930aaa */
    c->eip = 0x930aa0u; recomp_jump(c, 0x930aa2u); return;
}
__attribute__((noinline)) void fn_00930aa2(X86 *RECOMP_CTX c) {
    {   /* 00930aa2 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930aa7u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930aa2u; recomp_jump(c, 0x930aa7u); return;
}
__attribute__((noinline)) void fn_00930aa7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930aa7 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930aa7u; recomp_jump(c, 0x930aaau); return;
}
__attribute__((noinline)) void fn_00930aaa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930aaa MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930aad PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930aaf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930ab1 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930ab3 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930ab8u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930ab3u; recomp_jump(c, 0x930ab8u); return;
}
__attribute__((noinline)) void fn_00930ab8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930ab8 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930abb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930abdu; recomp_jump(c, 0x930ac7u); return; }  /* 00930abd JNE 0x930ac7 */
    c->eip = 0x930abdu; recomp_jump(c, 0x930abfu); return;
}
__attribute__((noinline)) void fn_00930abf(X86 *RECOMP_CTX c) {
    {   /* 00930abf CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930ac4u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930abfu; recomp_jump(c, 0x930ac4u); return;
}
__attribute__((noinline)) void fn_00930ac4(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930ac4 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930ac4u; recomp_jump(c, 0x930ac7u); return;
}
__attribute__((noinline)) void fn_00930ac7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930ac7 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930aca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930acc PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930ace PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930ad0 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930ad5u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930ad0u; recomp_jump(c, 0x930ad5u); return;
}
__attribute__((noinline)) void fn_00930ad5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930ad5 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930ad8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930adau; recomp_jump(c, 0x930ae4u); return; }  /* 00930ada JNE 0x930ae4 */
    c->eip = 0x930adau; recomp_jump(c, 0x930adcu); return;
}
__attribute__((noinline)) void fn_00930adc(X86 *RECOMP_CTX c) {
    {   /* 00930adc CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930ae1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930adcu; recomp_jump(c, 0x930ae1u); return;
}
__attribute__((noinline)) void fn_00930ae1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930ae1 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930ae1u; recomp_jump(c, 0x930ae4u); return;
}
__attribute__((noinline)) void fn_00930ae4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930ae4 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930ae7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930ae9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930aeb PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930aed CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930af2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930aedu; recomp_jump(c, 0x930af2u); return;
}
__attribute__((noinline)) void fn_00930af2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 00930af2 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 00930af5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930af7u; recomp_jump(c, 0x930b01u); return; }  /* 00930af7 JNE 0x930b01 */
    c->eip = 0x930af7u; recomp_jump(c, 0x930af9u); return;
}
__attribute__((noinline)) void fn_00930af9(X86 *RECOMP_CTX c) {
    {   /* 00930af9 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x930afeu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x930af9u; recomp_jump(c, 0x930afeu); return;
}
__attribute__((noinline)) void fn_00930afe(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 00930afe MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x930afeu; recomp_jump(c, 0x930b01u); return;
}
__attribute__((noinline)) void fn_00930b01(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 00930b01 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 00930b04 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930b06 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930b08 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930b0a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930b0fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x930b0au; recomp_jump(c, 0x930b0fu); return;
}
__attribute__((noinline)) void fn_00930b0f(X86 *RECOMP_CTX c) {
    {   /* 00930b0f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xb505f0u);  /* 00930b11 MOV EDX,dword ptr [0xb505f0] */
    c->r[0] = rd32(0xb50c78u);  /* 00930b17 MOV EAX,dword ptr [0xb50c78] */
    c->r[1] = rd32(0xb4ff68u);  /* 00930b1c MOV ECX,dword ptr [0xb4ff68] */
    wr32(0xb505fcu, (uint32_t)(c->r[2]));  /* 00930b22 MOV dword ptr [0xb505fc],EDX */
    c->r[2] = rd32(0xb51300u);  /* 00930b28 MOV EDX,dword ptr [0xb51300] */
    wr32(0xb50c84u, (uint32_t)(c->r[0]));  /* 00930b2e MOV dword ptr [0xb50c84],EAX */
    wr32(0xb4ff74u, (uint32_t)(c->r[1]));  /* 00930b33 MOV dword ptr [0xb4ff74],ECX */
    wr32(0xb5130cu, (uint32_t)(c->r[2]));  /* 00930b39 MOV dword ptr [0xb5130c],EDX */
    wr8((c->r[4] + 0x28u), (uint8_t)(0x0u));  /* 00930b3f MOV byte ptr [ESP + 0x28],0x0 */
    if (c->eflags_zf) { c->eip = 0x930b44u; recomp_jump(c, 0x930b52u); return; }  /* 00930b44 JE 0x930b52 */
    c->eip = 0x930b44u; recomp_jump(c, 0x930b46u); return;
}
__attribute__((noinline)) void fn_00930b46(X86 *RECOMP_CTX c) {
    {   /* 00930b46 DEC dword ptr [EDI + 0x5c] */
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
    if (!c->eflags_zf) { c->eip = 0x930b49u; recomp_jump(c, 0x930b52u); return; }  /* 00930b49 JNE 0x930b52 */
    c->eip = 0x930b49u; recomp_jump(c, 0x930b4bu); return;
}
__attribute__((noinline)) void fn_00930b4b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00930b4b MOV ECX,EDI */
    {   /* 00930b4d CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x930b52u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x930b4du; recomp_jump(c, 0x930b52u); return;
}
__attribute__((noinline)) void fn_00930b52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 00930b52 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 00930b55 DEC EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 00930b56 MOV dword ptr [ESP + 0x28],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 00930b5e MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x930b61u; recomp_jump(c, 0x930b6au); return; }  /* 00930b61 JNE 0x930b6a */
    c->eip = 0x930b61u; recomp_jump(c, 0x930b63u); return;
}
__attribute__((noinline)) void fn_00930b63(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00930b63 MOV ECX,ESI */
    {   /* 00930b65 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x930b6au);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x930b65u; recomp_jump(c, 0x930b6au); return;
}
__attribute__((noinline)) void fn_00930b6a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00930b6a MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00930b6e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00930b6f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00930b70 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00930b71 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00930b72 MOV dword ptr FS:[0x0],ECX */
    {   /* 00930b79 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00930b7c RET */
}
__attribute__((noinline)) void fn_00930b80(X86 *RECOMP_CTX c) {
    {   /* 00930b80 SUB ESP,0x10 */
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
    c->r[1] = rd32(0xacf828u);  /* 00930b83 MOV ECX,dword ptr [0xacf828] */
    c->r[0] = rd32(0xacf820u);  /* 00930b89 MOV EAX,dword ptr [0xacf820] */
    c->r[2] = rd32(0xacf82cu);  /* 00930b8e MOV EDX,dword ptr [0xacf82c] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 00930b94 MOV dword ptr [ESP + 0x8],ECX */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00930b98 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00930b9c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 00930b9e MOV dword ptr [ESP],EAX */
    c->r[0] = rd32(0xacf824u);  /* 00930ba1 MOV EAX,dword ptr [0xacf824] */
    {   /* 00930ba6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f800000u));  /* 00930ba7 MOV dword ptr [ESP + 0x4],0x3f800000 */
    if (c->eflags_zf) { c->eip = 0x930bafu; recomp_jump(c, 0x930bbdu); return; }  /* 00930baf JE 0x930bbd */
    c->eip = 0x930bafu; recomp_jump(c, 0x930bb1u); return;
}
__attribute__((noinline)) void fn_00930bb1(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(0x3f800000u));  /* 00930bb1 MOV dword ptr [ESP + 0x8],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00930bb9 MOV EAX,dword ptr [ESP + 0x8] */
    c->eip = 0x930bb9u; recomp_jump(c, 0x930bbdu); return;
}
__attribute__((noinline)) void fn_00930bbd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00930bbd MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00930bc1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930bc3u; recomp_jump(c, 0x930bd1u); return; }  /* 00930bc3 JE 0x930bd1 */
    c->eip = 0x930bc3u; recomp_jump(c, 0x930bc5u); return;
}
__attribute__((noinline)) void fn_00930bc5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x134u));  /* 00930bc5 MOV ECX,dword ptr [ECX + 0x134] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 00930bcb MOV dword ptr [ESP + 0xc],ECX */
    c->eip = 0x930bcfu; recomp_jump(c, 0x930bd9u); return;  /* 00930bcf JMP 0x930bd9 */
}
__attribute__((noinline)) void fn_00930bd1(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x41f00000u));  /* 00930bd1 MOV dword ptr [ESP + 0xc],0x41f00000 */
    c->eip = 0x930bd1u; recomp_jump(c, 0x930bd9u); return;
}
__attribute__((noinline)) void fn_00930bd9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x4u));  /* 00930bd9 MOV ESI,dword ptr [ESP + 0x4] */
    {   /* 00930bdd SUB ESP,0x10 */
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
    c->r[1] = c->r[4];  /* 00930be0 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 00930be2 MOV dword ptr [ECX],ESI */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00930be4 MOV dword ptr [ECX + 0x4],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00930be7 MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 00930beb MOV dword ptr [ECX + 0x8],EAX */
    {   /* 00930bee PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 00930bf0 MOV dword ptr [ECX + 0xc],EDX */
    {   /* 00930bf3 CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x930bf8u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x930bf3u; recomp_jump(c, 0x930bf8u); return;
}
__attribute__((noinline)) void fn_00930bf8(X86 *RECOMP_CTX c) {
    {   /* 00930bf8 ADD ESP,0x14 */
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
    {   /* 00930bfb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00930bfc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00930bff RET 0xc */
}
__attribute__((noinline)) void fn_00930c10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00930c10 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00930c14 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930c16 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930c17 CALL 0x879c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x930c1cu);
        recomp_call(c, 0x879c30u);
    }
    c->eip = 0x930c17u; recomp_jump(c, 0x930c1cu); return;
}
__attribute__((noinline)) void fn_00930c1c(X86 *RECOMP_CTX c) {
    {   /* 00930c1c ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00930c1f RET 0x4 */
}
__attribute__((noinline)) void fn_00930c30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00930c30 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00930c36 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930c38 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930c3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 00930c3e MOV AL,byte ptr [ESP + 0x20] */
    {   /* 00930c42 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00930c44 MOV dword ptr FS:[0x0],ESP */
    {   /* 00930c4b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930c4c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00930c4d MOV EDI,ECX */
    if (!c->eflags_zf) { c->eip = 0x930c4fu; recomp_jump(c, 0x930c96u); return; }  /* 00930c4f JNE 0x930c96 */
    c->eip = 0x930c4fu; recomp_jump(c, 0x930c51u); return;
}
__attribute__((noinline)) void fn_00930c51(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb53a70u);  /* 00930c51 MOV ESI,dword ptr [0xb53a70] */
    {   /* 00930c57 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 00930c59 MOV dword ptr [ESP + 0x28],ESI */
    if (c->eflags_zf) { c->eip = 0x930c5du; recomp_jump(c, 0x930c62u); return; }  /* 00930c5d JE 0x930c62 */
    c->eip = 0x930c5du; recomp_jump(c, 0x930c5fu); return;
}
__attribute__((noinline)) void fn_00930c5f(X86 *RECOMP_CTX c) {
    {   /* 00930c5f INC dword ptr [ESI + 0x60] */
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
    c->eip = 0x930c5fu; recomp_jump(c, 0x930c62u); return;
}
__attribute__((noinline)) void fn_00930c62(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x38u));  /* 00930c62 MOV ECX,dword ptr [EDI + 0x38] */
    c->r[0] = (c->r[4] + 0x28u);  /* 00930c65 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 00930c69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930c6a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 00930c6b LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 00930c6e MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 00930c76 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x930c7bu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x930c76u; recomp_jump(c, 0x930c7bu); return;
}
__attribute__((noinline)) void fn_00930c7b(X86 *RECOMP_CTX c) {
    {   /* 00930c7b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00930c7d MOV dword ptr [ESP + 0x10],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x930c85u; recomp_jump(c, 0x930c93u); return; }  /* 00930c85 JE 0x930c93 */
    c->eip = 0x930c85u; recomp_jump(c, 0x930c87u); return;
}
__attribute__((noinline)) void fn_00930c87(X86 *RECOMP_CTX c) {
    {   /* 00930c87 DEC dword ptr [ESI + 0x60] */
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
    if (!c->eflags_zf) { c->eip = 0x930c8au; recomp_jump(c, 0x930c93u); return; }  /* 00930c8a JNE 0x930c93 */
    c->eip = 0x930c8au; recomp_jump(c, 0x930c8cu); return;
}
__attribute__((noinline)) void fn_00930c8c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00930c8c MOV ECX,ESI */
    {   /* 00930c8e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x930c93u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x930c8eu; recomp_jump(c, 0x930c93u); return;
}
__attribute__((noinline)) void fn_00930c93(X86 *RECOMP_CTX c) {
    {   /* 00930c93 INC dword ptr [EDI + 0x38] */
        uint32_t ad_ = (c->r[7] + 0x38u);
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
    c->eip = 0x930c93u; recomp_jump(c, 0x930c96u); return;
}
__attribute__((noinline)) void fn_00930c96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00930c96 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 00930c9a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00930c9b MOV dword ptr FS:[0x0],ECX */
    {   /* 00930ca2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00930ca3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00930ca6 RET 0x14 */
}
__attribute__((noinline)) void fn_00930cb0(X86 *RECOMP_CTX c) {
    {   /* 00930cb0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930cb2 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00930cb7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00930cbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00930cbe MOV dword ptr FS:[0x0],ESP */
    {   /* 00930cc5 SUB ESP,0x8 */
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
    {   /* 00930cc8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930cc9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 00930cca MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32(c->r[5]);  /* 00930cce MOV EDX,dword ptr [EBP] */
    {   /* 00930cd1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930cd2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb53a74u);  /* 00930cd3 MOV EDI,dword ptr [0xb53a74] */
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 00930cd9 MOV EAX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32(c->r[0]);  /* 00930cdc MOV ESI,dword ptr [EAX] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00930cde MOV dword ptr [ESP + 0x10],ECX */
    {   /* 00930ce2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00930ce4 MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00930ce6 MOV dword ptr [ESP + 0x18],ESI */
    {   /* 00930cea CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x930cf0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930ceau; recomp_jump(c, 0x930cf0u); return;
}
__attribute__((noinline)) void fn_00930cf0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00930cf0 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[3] = c->r[0];  /* 00930cf3 MOV EBX,EAX */
    {   /* 00930cf5 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x930cf7u; recomp_jump(c, 0x930d2cu); return; }  /* 00930cf7 JE 0x930d2c */
    c->eip = 0x930cf7u; recomp_jump(c, 0x930cf9u); return;
}
__attribute__((noinline)) void fn_00930cf9(X86 *RECOMP_CTX c) {
    {   /* 00930cf9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930cfbu; recomp_jump(c, 0x930d17u); return; }  /* 00930cfb JE 0x930d17 */
    c->eip = 0x930cfbu; recomp_jump(c, 0x930cfdu); return;
}
__attribute__((noinline)) void fn_00930cfd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00930cfd LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00930d00 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930d01 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x930d07u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930d01u; recomp_jump(c, 0x930d07u); return;
}
__attribute__((noinline)) void fn_00930d07(X86 *RECOMP_CTX c) {
    {   /* 00930d07 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930d09u; recomp_jump(c, 0x930d17u); return; }  /* 00930d09 JNE 0x930d17 */
    c->eip = 0x930d09u; recomp_jump(c, 0x930d0bu); return;
}
__attribute__((noinline)) void fn_00930d0b(X86 *RECOMP_CTX c) {
    {   /* 00930d0b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930d0du; recomp_jump(c, 0x930d17u); return; }  /* 00930d0d JE 0x930d17 */
    c->eip = 0x930d0du; recomp_jump(c, 0x930d0fu); return;
}
__attribute__((noinline)) void fn_00930d0f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00930d0f MOV EDX,dword ptr [ESI] */
    {   /* 00930d11 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930d13 MOV ECX,ESI */
    {   /* 00930d15 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x930d17u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930d15u; recomp_jump(c, 0x930d17u); return;
}
__attribute__((noinline)) void fn_00930d17(X86 *RECOMP_CTX c) {
    {   /* 00930d17 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00930d19 MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 00930d1d MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x930d20u; recomp_jump(c, 0x930d2cu); return; }  /* 00930d20 JE 0x930d2c */
    c->eip = 0x930d20u; recomp_jump(c, 0x930d22u); return;
}
__attribute__((noinline)) void fn_00930d22(X86 *RECOMP_CTX c) {
    {   /* 00930d22 ADD EBX,0x4 */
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
    {   /* 00930d25 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930d26 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x930d2cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930d26u; recomp_jump(c, 0x930d2cu); return;
}
__attribute__((noinline)) void fn_00930d2c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 00930d2c MOV ECX,dword ptr [EDI + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x4u));  /* 00930d2f MOV EBX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00930d32 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00930d36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930d38 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930d39 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x930d3eu);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x930d39u; recomp_jump(c, 0x930d3eu); return;
}
__attribute__((noinline)) void fn_00930d3e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 00930d3e MOV ESI,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 00930d41 MOV EBP,EAX */
    {   /* 00930d43 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x930d45u; recomp_jump(c, 0x930d76u); return; }  /* 00930d45 JE 0x930d76 */
    c->eip = 0x930d45u; recomp_jump(c, 0x930d47u); return;
}
__attribute__((noinline)) void fn_00930d47(X86 *RECOMP_CTX c) {
    {   /* 00930d47 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930d49u; recomp_jump(c, 0x930d65u); return; }  /* 00930d49 JE 0x930d65 */
    c->eip = 0x930d49u; recomp_jump(c, 0x930d4bu); return;
}
__attribute__((noinline)) void fn_00930d4b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 00930d4b LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 00930d4e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930d4f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x930d55u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930d4fu; recomp_jump(c, 0x930d55u); return;
}
__attribute__((noinline)) void fn_00930d55(X86 *RECOMP_CTX c) {
    {   /* 00930d55 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930d57u; recomp_jump(c, 0x930d65u); return; }  /* 00930d57 JNE 0x930d65 */
    c->eip = 0x930d57u; recomp_jump(c, 0x930d59u); return;
}
__attribute__((noinline)) void fn_00930d59(X86 *RECOMP_CTX c) {
    {   /* 00930d59 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930d5bu; recomp_jump(c, 0x930d65u); return; }  /* 00930d5b JE 0x930d65 */
    c->eip = 0x930d5bu; recomp_jump(c, 0x930d5du); return;
}
__attribute__((noinline)) void fn_00930d5d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00930d5d MOV EAX,dword ptr [ESI] */
    {   /* 00930d5f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930d61 MOV ECX,ESI */
    {   /* 00930d63 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x930d65u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930d63u; recomp_jump(c, 0x930d65u); return;
}
__attribute__((noinline)) void fn_00930d65(X86 *RECOMP_CTX c) {
    {   /* 00930d65 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 00930d67 MOV dword ptr [EBX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x930d6au; recomp_jump(c, 0x930d76u); return; }  /* 00930d6a JE 0x930d76 */
    c->eip = 0x930d6au; recomp_jump(c, 0x930d6cu); return;
}
__attribute__((noinline)) void fn_00930d6c(X86 *RECOMP_CTX c) {
    {   /* 00930d6c ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 00930d6f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930d70 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x930d76u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930d70u; recomp_jump(c, 0x930d76u); return;
}
__attribute__((noinline)) void fn_00930d76(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 00930d76 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 00930d7a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930d7cu; recomp_jump(c, 0x930dc1u); return; }  /* 00930d7c JNE 0x930dc1 */
    c->eip = 0x930d7cu; recomp_jump(c, 0x930d7eu); return;
}
__attribute__((noinline)) void fn_00930d7e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x60u));  /* 00930d7e MOV ESI,dword ptr [EDI + 0x60] */
    {   /* 00930d81 INC ESI */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 00930d82 MOV dword ptr [ESP + 0x38],EDI */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[6]));  /* 00930d86 MOV dword ptr [EDI + 0x60],ESI */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00930d89 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 00930d8d MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x38u);  /* 00930d90 LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 00930d94 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930d95 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00930d96 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 00930d99 MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 00930da1 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x930da6u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x930da1u; recomp_jump(c, 0x930da6u); return;
}
__attribute__((noinline)) void fn_00930da6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x60u));  /* 00930da6 MOV EAX,dword ptr [EDI + 0x60] */
    {   /* 00930da9 DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 00930daa MOV dword ptr [ESP + 0x20],0xffffffff */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[0]));  /* 00930db2 MOV dword ptr [EDI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x930db5u; recomp_jump(c, 0x930dbeu); return; }  /* 00930db5 JNE 0x930dbe */
    c->eip = 0x930db5u; recomp_jump(c, 0x930db7u); return;
}
__attribute__((noinline)) void fn_00930db7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00930db7 MOV ECX,EDI */
    {   /* 00930db9 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x930dbeu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x930db9u; recomp_jump(c, 0x930dbeu); return;
}
__attribute__((noinline)) void fn_00930dbe(X86 *RECOMP_CTX c) {
    {   /* 00930dbe INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x930dbeu; recomp_jump(c, 0x930dc1u); return;
}
__attribute__((noinline)) void fn_00930dc1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00930dc1 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00930dc5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00930dc6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00930dc7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00930dc8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00930dc9 MOV dword ptr FS:[0x0],ECX */
    {   /* 00930dd0 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00930dd3 RET 0x14 */
}
__attribute__((noinline)) void fn_00930de0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00930de0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00930de6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930de8 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930ded PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00930dee MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00930df2 MOV dword ptr FS:[0x0],ESP */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00930df9 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 00930dfc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930dfd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930dfe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930dff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb53a78u);  /* 00930e00 MOV EDI,dword ptr [0xb53a78] */
    {   /* 00930e06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 00930e07 MOV EBP,ECX */
    {   /* 00930e09 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930e0eu);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x930e09u; recomp_jump(c, 0x930e0eu); return;
}
__attribute__((noinline)) void fn_00930e0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 00930e0e MOV ECX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32(c->r[1]);  /* 00930e11 MOV ESI,dword ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00930e13 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 00930e17 MOV EDX,dword ptr [ECX] */
    {   /* 00930e19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 00930e1b MOV dword ptr [ESP + 0x2c],ESI */
    {   /* 00930e1f CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x930e25u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930e1fu; recomp_jump(c, 0x930e25u); return;
}
__attribute__((noinline)) void fn_00930e25(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00930e25 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[3] = c->r[0];  /* 00930e28 MOV EBX,EAX */
    {   /* 00930e2a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x930e2cu; recomp_jump(c, 0x930e61u); return; }  /* 00930e2c JE 0x930e61 */
    c->eip = 0x930e2cu; recomp_jump(c, 0x930e2eu); return;
}
__attribute__((noinline)) void fn_00930e2e(X86 *RECOMP_CTX c) {
    {   /* 00930e2e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930e30u; recomp_jump(c, 0x930e4cu); return; }  /* 00930e30 JE 0x930e4c */
    c->eip = 0x930e30u; recomp_jump(c, 0x930e32u); return;
}
__attribute__((noinline)) void fn_00930e32(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00930e32 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00930e35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930e36 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x930e3cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930e36u; recomp_jump(c, 0x930e3cu); return;
}
__attribute__((noinline)) void fn_00930e3c(X86 *RECOMP_CTX c) {
    {   /* 00930e3c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930e3eu; recomp_jump(c, 0x930e4cu); return; }  /* 00930e3e JNE 0x930e4c */
    c->eip = 0x930e3eu; recomp_jump(c, 0x930e40u); return;
}
__attribute__((noinline)) void fn_00930e40(X86 *RECOMP_CTX c) {
    {   /* 00930e40 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930e42u; recomp_jump(c, 0x930e4cu); return; }  /* 00930e42 JE 0x930e4c */
    c->eip = 0x930e42u; recomp_jump(c, 0x930e44u); return;
}
__attribute__((noinline)) void fn_00930e44(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00930e44 MOV EDX,dword ptr [ESI] */
    {   /* 00930e46 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930e48 MOV ECX,ESI */
    {   /* 00930e4a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x930e4cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930e4au; recomp_jump(c, 0x930e4cu); return;
}
__attribute__((noinline)) void fn_00930e4c(X86 *RECOMP_CTX c) {
    {   /* 00930e4c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00930e4e MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 00930e52 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x930e55u; recomp_jump(c, 0x930e61u); return; }  /* 00930e55 JE 0x930e61 */
    c->eip = 0x930e55u; recomp_jump(c, 0x930e57u); return;
}
__attribute__((noinline)) void fn_00930e57(X86 *RECOMP_CTX c) {
    {   /* 00930e57 ADD EBX,0x4 */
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
    {   /* 00930e5a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930e5b CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x930e61u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930e5bu; recomp_jump(c, 0x930e61u); return;
}
__attribute__((noinline)) void fn_00930e61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 00930e61 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 00930e64 MOV ESI,dword ptr [ECX + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00930e67 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 00930e6b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930e6d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00930e6e MOV ECX,EBP */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 00930e70 MOV dword ptr [ESP + 0x30],ESI */
    {   /* 00930e74 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x930e79u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x930e74u; recomp_jump(c, 0x930e79u); return;
}
__attribute__((noinline)) void fn_00930e79(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00930e79 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[3] = c->r[0];  /* 00930e7c MOV EBX,EAX */
    {   /* 00930e7e CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x930e80u; recomp_jump(c, 0x930eb5u); return; }  /* 00930e80 JE 0x930eb5 */
    c->eip = 0x930e80u; recomp_jump(c, 0x930e82u); return;
}
__attribute__((noinline)) void fn_00930e82(X86 *RECOMP_CTX c) {
    {   /* 00930e82 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930e84u; recomp_jump(c, 0x930ea0u); return; }  /* 00930e84 JE 0x930ea0 */
    c->eip = 0x930e84u; recomp_jump(c, 0x930e86u); return;
}
__attribute__((noinline)) void fn_00930e86(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00930e86 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00930e89 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930e8a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x930e90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930e8au; recomp_jump(c, 0x930e90u); return;
}
__attribute__((noinline)) void fn_00930e90(X86 *RECOMP_CTX c) {
    {   /* 00930e90 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930e92u; recomp_jump(c, 0x930ea0u); return; }  /* 00930e92 JNE 0x930ea0 */
    c->eip = 0x930e92u; recomp_jump(c, 0x930e94u); return;
}
__attribute__((noinline)) void fn_00930e94(X86 *RECOMP_CTX c) {
    {   /* 00930e94 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930e96u; recomp_jump(c, 0x930ea0u); return; }  /* 00930e96 JE 0x930ea0 */
    c->eip = 0x930e96u; recomp_jump(c, 0x930e98u); return;
}
__attribute__((noinline)) void fn_00930e98(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00930e98 MOV EDX,dword ptr [ESI] */
    {   /* 00930e9a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00930e9c MOV ECX,ESI */
    {   /* 00930e9e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x930ea0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930e9eu; recomp_jump(c, 0x930ea0u); return;
}
__attribute__((noinline)) void fn_00930ea0(X86 *RECOMP_CTX c) {
    {   /* 00930ea0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00930ea2 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 00930ea6 MOV dword ptr [EAX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x930ea9u; recomp_jump(c, 0x930eb5u); return; }  /* 00930ea9 JE 0x930eb5 */
    c->eip = 0x930ea9u; recomp_jump(c, 0x930eabu); return;
}
__attribute__((noinline)) void fn_00930eab(X86 *RECOMP_CTX c) {
    {   /* 00930eab ADD EBX,0x4 */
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
    {   /* 00930eae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930eaf CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x930eb5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930eafu; recomp_jump(c, 0x930eb5u); return;
}
__attribute__((noinline)) void fn_00930eb5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00930eb5 MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00930eb9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930ebbu; recomp_jump(c, 0x930efcu); return; }  /* 00930ebb JNE 0x930efc */
    c->eip = 0x930ebbu; recomp_jump(c, 0x930ebdu); return;
}
__attribute__((noinline)) void fn_00930ebd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x60u));  /* 00930ebd MOV ESI,dword ptr [EDI + 0x60] */
    {   /* 00930ec0 INC ESI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 00930ec1 MOV dword ptr [ESP + 0x30],EDI */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[6]));  /* 00930ec5 MOV dword ptr [EDI + 0x60],ESI */
    c->r[2] = rd32((c->r[5] + 0x38u));  /* 00930ec8 MOV EDX,dword ptr [EBP + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 00930ecb LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 00930ecf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930ed0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x40u);  /* 00930ed1 LEA ECX,dword ptr [EBP + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00930ed4 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00930edc CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x930ee1u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x930edcu; recomp_jump(c, 0x930ee1u); return;
}
__attribute__((noinline)) void fn_00930ee1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x60u));  /* 00930ee1 MOV EAX,dword ptr [EDI + 0x60] */
    {   /* 00930ee4 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00930ee5 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[0]));  /* 00930eed MOV dword ptr [EDI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x930ef0u; recomp_jump(c, 0x930ef9u); return; }  /* 00930ef0 JNE 0x930ef9 */
    c->eip = 0x930ef0u; recomp_jump(c, 0x930ef2u); return;
}
__attribute__((noinline)) void fn_00930ef2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00930ef2 MOV ECX,EDI */
    {   /* 00930ef4 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x930ef9u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x930ef4u; recomp_jump(c, 0x930ef9u); return;
}
__attribute__((noinline)) void fn_00930ef9(X86 *RECOMP_CTX c) {
    {   /* 00930ef9 INC dword ptr [EBP + 0x38] */
        uint32_t ad_ = (c->r[5] + 0x38u);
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
    c->eip = 0x930ef9u; recomp_jump(c, 0x930efcu); return;
}
__attribute__((noinline)) void fn_00930efc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00930efc MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00930f00 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00930f01 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00930f02 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00930f03 MOV dword ptr FS:[0x0],ECX */
    {   /* 00930f0a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00930f0b ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00930f0e RET 0x14 */
}
__attribute__((noinline)) void fn_00930f20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00930f20 MOV EAX,dword ptr FS:[0x0] */
    c->r[2] = rd32(0xb52338u);  /* 00930f26 MOV EDX,dword ptr [0xb52338] */
    {   /* 00930f2c PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930f2e PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930f33 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(0xb52330u);  /* 00930f34 MOV EAX,dword ptr [0xb52330] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00930f39 MOV dword ptr FS:[0x0],ESP */
    {   /* 00930f40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930f41 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930f42 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53a7cu);  /* 00930f43 MOV ESI,dword ptr [0xb53a7c] */
    {   /* 00930f49 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00930f4a MOV EDI,ECX */
    c->r[1] = rd32(0xb52334u);  /* 00930f4c MOV ECX,dword ptr [0xb52334] */
    wr32(0xb52320u, (uint32_t)(c->r[0]));  /* 00930f52 MOV dword ptr [0xb52320],EAX */
    c->r[0] = rd32(0xb5233cu);  /* 00930f57 MOV EAX,dword ptr [0xb5233c] */
    wr32(0xb52324u, (uint32_t)(c->r[1]));  /* 00930f5c MOV dword ptr [0xb52324],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00930f62 MOV ECX,dword ptr [ESP + 0x28] */
    wr32(0xb52328u, (uint32_t)(c->r[2]));  /* 00930f66 MOV dword ptr [0xb52328],EDX */
    wr32(0xb5232cu, (uint32_t)(c->r[0]));  /* 00930f6c MOV dword ptr [0xb5232c],EAX */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 00930f71 MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 00930f74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00930f75 MOV ECX,EDI */
    {   /* 00930f77 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x930f7cu);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x930f77u; recomp_jump(c, 0x930f7cu); return;
}
__attribute__((noinline)) void fn_00930f7c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 00930f7c MOV EDX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00930f7f MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[3] = rd32(c->r[2]);  /* 00930f83 MOV EBX,dword ptr [EDX] */
    {   /* 00930f85 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930f87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00930f88 MOV ECX,EDI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00930f8a MOV dword ptr [ESP + 0x30],EBX */
    {   /* 00930f8e CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x930f93u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x930f8eu; recomp_jump(c, 0x930f93u); return;
}
__attribute__((noinline)) void fn_00930f93(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 00930f93 MOV EBX,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 00930f96 MOV EBP,EAX */
    {   /* 00930f98 CMP EBX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x930f9au; recomp_jump(c, 0x930fcfu); return; }  /* 00930f9a JE 0x930fcf */
    c->eip = 0x930f9au; recomp_jump(c, 0x930f9cu); return;
}
__attribute__((noinline)) void fn_00930f9c(X86 *RECOMP_CTX c) {
    {   /* 00930f9c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930f9eu; recomp_jump(c, 0x930fbau); return; }  /* 00930f9e JE 0x930fba */
    c->eip = 0x930f9eu; recomp_jump(c, 0x930fa0u); return;
}
__attribute__((noinline)) void fn_00930fa0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 00930fa0 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 00930fa3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930fa4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x930faau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930fa4u; recomp_jump(c, 0x930faau); return;
}
__attribute__((noinline)) void fn_00930faa(X86 *RECOMP_CTX c) {
    {   /* 00930faa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930facu; recomp_jump(c, 0x930fbau); return; }  /* 00930fac JNE 0x930fba */
    c->eip = 0x930facu; recomp_jump(c, 0x930faeu); return;
}
__attribute__((noinline)) void fn_00930fae(X86 *RECOMP_CTX c) {
    {   /* 00930fae TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x930fb0u; recomp_jump(c, 0x930fbau); return; }  /* 00930fb0 JE 0x930fba */
    c->eip = 0x930fb0u; recomp_jump(c, 0x930fb2u); return;
}
__attribute__((noinline)) void fn_00930fb2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00930fb2 MOV EDX,dword ptr [EBX] */
    {   /* 00930fb4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00930fb6 MOV ECX,EBX */
    {   /* 00930fb8 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x930fbau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930fb8u; recomp_jump(c, 0x930fbau); return;
}
__attribute__((noinline)) void fn_00930fba(X86 *RECOMP_CTX c) {
    {   /* 00930fba TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00930fbc MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 00930fc0 MOV dword ptr [EAX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x930fc3u; recomp_jump(c, 0x930fcfu); return; }  /* 00930fc3 JE 0x930fcf */
    c->eip = 0x930fc3u; recomp_jump(c, 0x930fc5u); return;
}
__attribute__((noinline)) void fn_00930fc5(X86 *RECOMP_CTX c) {
    {   /* 00930fc5 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 00930fc8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930fc9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x930fcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x930fc9u; recomp_jump(c, 0x930fcfu); return;
}
__attribute__((noinline)) void fn_00930fcf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00930fcf MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00930fd3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x930fd5u; recomp_jump(c, 0x931016u); return; }  /* 00930fd5 JNE 0x931016 */
    c->eip = 0x930fd5u; recomp_jump(c, 0x930fd7u); return;
}
__attribute__((noinline)) void fn_00930fd7(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 00930fd7 MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 00930fda INC EBX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 00930fdb MOV dword ptr [ESP + 0x30],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 00930fdf MOV dword ptr [ESI + 0x60],EBX */
    c->r[2] = rd32((c->r[7] + 0x38u));  /* 00930fe2 MOV EDX,dword ptr [EDI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 00930fe5 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 00930fe9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00930fea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 00930feb LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00930fee MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00930ff6 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x930ffbu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x930ff6u; recomp_jump(c, 0x930ffbu); return;
}
__attribute__((noinline)) void fn_00930ffb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 00930ffb MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 00930ffe DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00930fff MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 00931007 MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x93100au; recomp_jump(c, 0x931013u); return; }  /* 0093100a JNE 0x931013 */
    c->eip = 0x93100au; recomp_jump(c, 0x93100cu); return;
}
__attribute__((noinline)) void fn_0093100c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093100c MOV ECX,ESI */
    {   /* 0093100e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x931013u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x93100eu; recomp_jump(c, 0x931013u); return;
}
__attribute__((noinline)) void fn_00931013(X86 *RECOMP_CTX c) {
    {   /* 00931013 INC dword ptr [EDI + 0x38] */
        uint32_t ad_ = (c->r[7] + 0x38u);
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
    c->eip = 0x931013u; recomp_jump(c, 0x931016u); return;
}
__attribute__((noinline)) void fn_00931016(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00931016 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0093101a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093101b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093101c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093101d MOV dword ptr FS:[0x0],ECX */
    {   /* 00931024 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00931025 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00931028 RET 0x14 */
}
__attribute__((noinline)) void fn_00931030(X86 *RECOMP_CTX c) {
    {   /* 00931030 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931032 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00931037 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093103d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093103e MOV dword ptr FS:[0x0],ESP */
    {   /* 00931045 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931046 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931047 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931048 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53a80u);  /* 00931049 MOV ESI,dword ptr [0xb53a80] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0093104f MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00931052 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 00931053 MOV EDI,dword ptr [EAX] */
    c->r[5] = c->r[1];  /* 00931055 MOV EBP,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00931057 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0093105b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093105d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0093105e MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 00931060 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 00931064 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x931069u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x931064u; recomp_jump(c, 0x931069u); return;
}
__attribute__((noinline)) void fn_00931069(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00931069 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0093106c MOV EBX,EAX */
    {   /* 0093106e CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x931070u; recomp_jump(c, 0x9310a5u); return; }  /* 00931070 JE 0x9310a5 */
    c->eip = 0x931070u; recomp_jump(c, 0x931072u); return;
}
__attribute__((noinline)) void fn_00931072(X86 *RECOMP_CTX c) {
    {   /* 00931072 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931074u; recomp_jump(c, 0x931090u); return; }  /* 00931074 JE 0x931090 */
    c->eip = 0x931074u; recomp_jump(c, 0x931076u); return;
}
__attribute__((noinline)) void fn_00931076(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00931076 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00931079 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093107a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931080u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93107au; recomp_jump(c, 0x931080u); return;
}
__attribute__((noinline)) void fn_00931080(X86 *RECOMP_CTX c) {
    {   /* 00931080 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931082u; recomp_jump(c, 0x931090u); return; }  /* 00931082 JNE 0x931090 */
    c->eip = 0x931082u; recomp_jump(c, 0x931084u); return;
}
__attribute__((noinline)) void fn_00931084(X86 *RECOMP_CTX c) {
    {   /* 00931084 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931086u; recomp_jump(c, 0x931090u); return; }  /* 00931086 JE 0x931090 */
    c->eip = 0x931086u; recomp_jump(c, 0x931088u); return;
}
__attribute__((noinline)) void fn_00931088(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00931088 MOV EAX,dword ptr [EDI] */
    {   /* 0093108a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093108c MOV ECX,EDI */
    {   /* 0093108e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x931090u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93108eu; recomp_jump(c, 0x931090u); return;
}
__attribute__((noinline)) void fn_00931090(X86 *RECOMP_CTX c) {
    {   /* 00931090 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00931092 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 00931096 MOV dword ptr [ECX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x931099u; recomp_jump(c, 0x9310a5u); return; }  /* 00931099 JE 0x9310a5 */
    c->eip = 0x931099u; recomp_jump(c, 0x93109bu); return;
}
__attribute__((noinline)) void fn_0093109b(X86 *RECOMP_CTX c) {
    {   /* 0093109b ADD EBX,0x4 */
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
    {   /* 0093109e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093109f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9310a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93109fu; recomp_jump(c, 0x9310a5u); return;
}
__attribute__((noinline)) void fn_009310a5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 009310a5 MOV AL,byte ptr [ESP + 0x34] */
    {   /* 009310a9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9310abu; recomp_jump(c, 0x9310ecu); return; }  /* 009310ab JNE 0x9310ec */
    c->eip = 0x9310abu; recomp_jump(c, 0x9310adu); return;
}
__attribute__((noinline)) void fn_009310ad(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 009310ad MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 009310b0 INC EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 009310b1 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 009310b5 MOV dword ptr [ESI + 0x60],EBX */
    c->r[0] = rd32((c->r[5] + 0x38u));  /* 009310b8 MOV EAX,dword ptr [EBP + 0x38] */
    c->r[2] = (c->r[4] + 0x34u);  /* 009310bb LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 009310bf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009310c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x40u);  /* 009310c1 LEA ECX,dword ptr [EBP + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 009310c4 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 009310cc CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9310d1u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x9310ccu; recomp_jump(c, 0x9310d1u); return;
}
__attribute__((noinline)) void fn_009310d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 009310d1 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 009310d4 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 009310d5 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 009310dd MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x9310e0u; recomp_jump(c, 0x9310e9u); return; }  /* 009310e0 JNE 0x9310e9 */
    c->eip = 0x9310e0u; recomp_jump(c, 0x9310e2u); return;
}
__attribute__((noinline)) void fn_009310e2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 009310e2 MOV ECX,ESI */
    {   /* 009310e4 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x9310e9u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x9310e4u; recomp_jump(c, 0x9310e9u); return;
}
__attribute__((noinline)) void fn_009310e9(X86 *RECOMP_CTX c) {
    {   /* 009310e9 INC dword ptr [EBP + 0x38] */
        uint32_t ad_ = (c->r[5] + 0x38u);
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
    c->eip = 0x9310e9u; recomp_jump(c, 0x9310ecu); return;
}
__attribute__((noinline)) void fn_009310ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 009310ec MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 009310f0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 009310f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 009310f2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 009310f3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 009310f4 MOV dword ptr FS:[0x0],ECX */
    {   /* 009310fb ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 009310fe RET 0x14 */
}
__attribute__((noinline)) void fn_00931110(X86 *RECOMP_CTX c) {
    {   /* 00931110 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931112 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00931117 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093111d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093111e MOV dword ptr FS:[0x0],ESP */
    {   /* 00931125 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931126 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931127 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931128 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53a84u);  /* 00931129 MOV ESI,dword ptr [0xb53a84] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0093112f MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00931132 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 00931133 MOV EDI,dword ptr [EAX] */
    c->r[5] = c->r[1];  /* 00931135 MOV EBP,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00931137 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0093113b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093113d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0093113e MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 00931140 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 00931144 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x931149u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x931144u; recomp_jump(c, 0x931149u); return;
}
__attribute__((noinline)) void fn_00931149(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00931149 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 0093114c MOV EBX,EAX */
    {   /* 0093114e CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x931150u; recomp_jump(c, 0x931185u); return; }  /* 00931150 JE 0x931185 */
    c->eip = 0x931150u; recomp_jump(c, 0x931152u); return;
}
__attribute__((noinline)) void fn_00931152(X86 *RECOMP_CTX c) {
    {   /* 00931152 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931154u; recomp_jump(c, 0x931170u); return; }  /* 00931154 JE 0x931170 */
    c->eip = 0x931154u; recomp_jump(c, 0x931156u); return;
}
__attribute__((noinline)) void fn_00931156(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00931156 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00931159 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093115a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931160u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93115au; recomp_jump(c, 0x931160u); return;
}
__attribute__((noinline)) void fn_00931160(X86 *RECOMP_CTX c) {
    {   /* 00931160 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931162u; recomp_jump(c, 0x931170u); return; }  /* 00931162 JNE 0x931170 */
    c->eip = 0x931162u; recomp_jump(c, 0x931164u); return;
}
__attribute__((noinline)) void fn_00931164(X86 *RECOMP_CTX c) {
    {   /* 00931164 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931166u; recomp_jump(c, 0x931170u); return; }  /* 00931166 JE 0x931170 */
    c->eip = 0x931166u; recomp_jump(c, 0x931168u); return;
}
__attribute__((noinline)) void fn_00931168(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00931168 MOV EAX,dword ptr [EDI] */
    {   /* 0093116a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093116c MOV ECX,EDI */
    {   /* 0093116e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x931170u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93116eu; recomp_jump(c, 0x931170u); return;
}
__attribute__((noinline)) void fn_00931170(X86 *RECOMP_CTX c) {
    {   /* 00931170 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00931172 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 00931176 MOV dword ptr [ECX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x931179u; recomp_jump(c, 0x931185u); return; }  /* 00931179 JE 0x931185 */
    c->eip = 0x931179u; recomp_jump(c, 0x93117bu); return;
}
__attribute__((noinline)) void fn_0093117b(X86 *RECOMP_CTX c) {
    {   /* 0093117b ADD EBX,0x4 */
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
    {   /* 0093117e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093117f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931185u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93117fu; recomp_jump(c, 0x931185u); return;
}
__attribute__((noinline)) void fn_00931185(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 00931185 MOV AL,byte ptr [ESP + 0x34] */
    {   /* 00931189 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93118bu; recomp_jump(c, 0x9311ccu); return; }  /* 0093118b JNE 0x9311cc */
    c->eip = 0x93118bu; recomp_jump(c, 0x93118du); return;
}
__attribute__((noinline)) void fn_0093118d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 0093118d MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 00931190 INC EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 00931191 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 00931195 MOV dword ptr [ESI + 0x60],EBX */
    c->r[0] = rd32((c->r[5] + 0x38u));  /* 00931198 MOV EAX,dword ptr [EBP + 0x38] */
    c->r[2] = (c->r[4] + 0x34u);  /* 0093119b LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 0093119f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009311a0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x40u);  /* 009311a1 LEA ECX,dword ptr [EBP + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 009311a4 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 009311ac CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9311b1u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x9311acu; recomp_jump(c, 0x9311b1u); return;
}
__attribute__((noinline)) void fn_009311b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 009311b1 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 009311b4 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 009311b5 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 009311bd MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x9311c0u; recomp_jump(c, 0x9311c9u); return; }  /* 009311c0 JNE 0x9311c9 */
    c->eip = 0x9311c0u; recomp_jump(c, 0x9311c2u); return;
}
__attribute__((noinline)) void fn_009311c2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 009311c2 MOV ECX,ESI */
    {   /* 009311c4 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x9311c9u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x9311c4u; recomp_jump(c, 0x9311c9u); return;
}
__attribute__((noinline)) void fn_009311c9(X86 *RECOMP_CTX c) {
    {   /* 009311c9 INC dword ptr [EBP + 0x38] */
        uint32_t ad_ = (c->r[5] + 0x38u);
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
    c->eip = 0x9311c9u; recomp_jump(c, 0x9311ccu); return;
}
__attribute__((noinline)) void fn_009311cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 009311cc MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 009311d0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 009311d1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 009311d2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 009311d3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 009311d4 MOV dword ptr FS:[0x0],ECX */
    {   /* 009311db ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 009311de RET 0x14 */
}
__attribute__((noinline)) void fn_009311f0(X86 *RECOMP_CTX c) {
    {   /* 009311f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009311f2 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 009311f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 009311fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 009311fe MOV dword ptr FS:[0x0],ESP */
    {   /* 00931205 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931206 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931207 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931208 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53a88u);  /* 00931209 MOV ESI,dword ptr [0xb53a88] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0093120f MOV EAX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32(c->r[0]);  /* 00931212 MOV EBP,dword ptr [EAX] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 00931214 MOV dword ptr [ESP + 0xc],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00931218 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 0093121c MOV EDX,dword ptr [ECX] */
    {   /* 0093121e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093121f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931221 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x931227u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931221u; recomp_jump(c, 0x931227u); return;
}
__attribute__((noinline)) void fn_00931227(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 00931227 MOV EDI,dword ptr [EBP + 0x4] */
    c->r[3] = c->r[0];  /* 0093122a MOV EBX,EAX */
    {   /* 0093122c CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93122eu; recomp_jump(c, 0x93125fu); return; }  /* 0093122e JE 0x93125f */
    c->eip = 0x93122eu; recomp_jump(c, 0x931230u); return;
}
__attribute__((noinline)) void fn_00931230(X86 *RECOMP_CTX c) {
    {   /* 00931230 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931232u; recomp_jump(c, 0x93124eu); return; }  /* 00931232 JE 0x93124e */
    c->eip = 0x931232u; recomp_jump(c, 0x931234u); return;
}
__attribute__((noinline)) void fn_00931234(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00931234 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00931237 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931238 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93123eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931238u; recomp_jump(c, 0x93123eu); return;
}
__attribute__((noinline)) void fn_0093123e(X86 *RECOMP_CTX c) {
    {   /* 0093123e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931240u; recomp_jump(c, 0x93124eu); return; }  /* 00931240 JNE 0x93124e */
    c->eip = 0x931240u; recomp_jump(c, 0x931242u); return;
}
__attribute__((noinline)) void fn_00931242(X86 *RECOMP_CTX c) {
    {   /* 00931242 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931244u; recomp_jump(c, 0x93124eu); return; }  /* 00931244 JE 0x93124e */
    c->eip = 0x931244u; recomp_jump(c, 0x931246u); return;
}
__attribute__((noinline)) void fn_00931246(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00931246 MOV EDX,dword ptr [EDI] */
    {   /* 00931248 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093124a MOV ECX,EDI */
    {   /* 0093124c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x93124eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93124cu; recomp_jump(c, 0x93124eu); return;
}
__attribute__((noinline)) void fn_0093124e(X86 *RECOMP_CTX c) {
    {   /* 0093124e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[3]));  /* 00931250 MOV dword ptr [EBP + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x931253u; recomp_jump(c, 0x93125fu); return; }  /* 00931253 JE 0x93125f */
    c->eip = 0x931253u; recomp_jump(c, 0x931255u); return;
}
__attribute__((noinline)) void fn_00931255(X86 *RECOMP_CTX c) {
    {   /* 00931255 ADD EBX,0x4 */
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
    {   /* 00931258 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931259 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93125fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931259u; recomp_jump(c, 0x93125fu); return;
}
__attribute__((noinline)) void fn_0093125f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 0093125f MOV AL,byte ptr [ESP + 0x34] */
    {   /* 00931263 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931265u; recomp_jump(c, 0x9312aau); return; }  /* 00931265 JNE 0x9312aa */
    c->eip = 0x931265u; recomp_jump(c, 0x931267u); return;
}
__attribute__((noinline)) void fn_00931267(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 00931267 MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 0093126a INC EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 0093126b MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 0093126f MOV dword ptr [ESI + 0x60],EBX */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00931272 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[7] + 0x38u));  /* 00931276 MOV ECX,dword ptr [EDI + 0x38] */
    c->r[0] = (c->r[4] + 0x34u);  /* 00931279 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 0093127d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093127e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 0093127f LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00931282 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 0093128a CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x93128fu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x93128au; recomp_jump(c, 0x93128fu); return;
}
__attribute__((noinline)) void fn_0093128f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0093128f MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 00931292 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00931293 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 0093129b MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x93129eu; recomp_jump(c, 0x9312a7u); return; }  /* 0093129e JNE 0x9312a7 */
    c->eip = 0x93129eu; recomp_jump(c, 0x9312a0u); return;
}
__attribute__((noinline)) void fn_009312a0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 009312a0 MOV ECX,ESI */
    {   /* 009312a2 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x9312a7u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x9312a2u; recomp_jump(c, 0x9312a7u); return;
}
__attribute__((noinline)) void fn_009312a7(X86 *RECOMP_CTX c) {
    {   /* 009312a7 INC dword ptr [EDI + 0x38] */
        uint32_t ad_ = (c->r[7] + 0x38u);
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
    c->eip = 0x9312a7u; recomp_jump(c, 0x9312aau); return;
}
__attribute__((noinline)) void fn_009312aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 009312aa MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 009312ae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 009312af POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 009312b0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 009312b1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 009312b2 MOV dword ptr FS:[0x0],ECX */
    {   /* 009312b9 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 009312bc RET 0x14 */
}
__attribute__((noinline)) void fn_009312c0(X86 *RECOMP_CTX c) {
    {   /* 009312c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009312c2 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 009312c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 009312cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 009312ce MOV dword ptr FS:[0x0],ESP */
    {   /* 009312d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009312d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009312d7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009312d8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53a8cu);  /* 009312d9 MOV ESI,dword ptr [0xb53a8c] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 009312df MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 009312e2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 009312e3 MOV EDI,dword ptr [EAX] */
    c->r[5] = c->r[1];  /* 009312e5 MOV EBP,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009312e7 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009312eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009312ed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 009312ee MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 009312f0 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 009312f4 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x9312f9u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x9312f4u; recomp_jump(c, 0x9312f9u); return;
}
__attribute__((noinline)) void fn_009312f9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 009312f9 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 009312fc MOV EBX,EAX */
    {   /* 009312fe CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x931300u; recomp_jump(c, 0x931335u); return; }  /* 00931300 JE 0x931335 */
    c->eip = 0x931300u; recomp_jump(c, 0x931302u); return;
}
__attribute__((noinline)) void fn_00931302(X86 *RECOMP_CTX c) {
    {   /* 00931302 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931304u; recomp_jump(c, 0x931320u); return; }  /* 00931304 JE 0x931320 */
    c->eip = 0x931304u; recomp_jump(c, 0x931306u); return;
}
__attribute__((noinline)) void fn_00931306(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00931306 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00931309 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093130a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931310u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93130au; recomp_jump(c, 0x931310u); return;
}
__attribute__((noinline)) void fn_00931310(X86 *RECOMP_CTX c) {
    {   /* 00931310 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931312u; recomp_jump(c, 0x931320u); return; }  /* 00931312 JNE 0x931320 */
    c->eip = 0x931312u; recomp_jump(c, 0x931314u); return;
}
__attribute__((noinline)) void fn_00931314(X86 *RECOMP_CTX c) {
    {   /* 00931314 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931316u; recomp_jump(c, 0x931320u); return; }  /* 00931316 JE 0x931320 */
    c->eip = 0x931316u; recomp_jump(c, 0x931318u); return;
}
__attribute__((noinline)) void fn_00931318(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00931318 MOV EAX,dword ptr [EDI] */
    {   /* 0093131a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093131c MOV ECX,EDI */
    {   /* 0093131e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x931320u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93131eu; recomp_jump(c, 0x931320u); return;
}
__attribute__((noinline)) void fn_00931320(X86 *RECOMP_CTX c) {
    {   /* 00931320 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00931322 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 00931326 MOV dword ptr [ECX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x931329u; recomp_jump(c, 0x931335u); return; }  /* 00931329 JE 0x931335 */
    c->eip = 0x931329u; recomp_jump(c, 0x93132bu); return;
}
__attribute__((noinline)) void fn_0093132b(X86 *RECOMP_CTX c) {
    {   /* 0093132b ADD EBX,0x4 */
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
    {   /* 0093132e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093132f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931335u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93132fu; recomp_jump(c, 0x931335u); return;
}
__attribute__((noinline)) void fn_00931335(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 00931335 MOV AL,byte ptr [ESP + 0x34] */
    {   /* 00931339 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93133bu; recomp_jump(c, 0x93137cu); return; }  /* 0093133b JNE 0x93137c */
    c->eip = 0x93133bu; recomp_jump(c, 0x93133du); return;
}
__attribute__((noinline)) void fn_0093133d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 0093133d MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 00931340 INC EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 00931341 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 00931345 MOV dword ptr [ESI + 0x60],EBX */
    c->r[0] = rd32((c->r[5] + 0x38u));  /* 00931348 MOV EAX,dword ptr [EBP + 0x38] */
    c->r[2] = (c->r[4] + 0x34u);  /* 0093134b LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 0093134f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931350 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x40u);  /* 00931351 LEA ECX,dword ptr [EBP + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00931354 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 0093135c CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x931361u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x93135cu; recomp_jump(c, 0x931361u); return;
}
__attribute__((noinline)) void fn_00931361(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 00931361 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 00931364 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00931365 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 0093136d MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x931370u; recomp_jump(c, 0x931379u); return; }  /* 00931370 JNE 0x931379 */
    c->eip = 0x931370u; recomp_jump(c, 0x931372u); return;
}
__attribute__((noinline)) void fn_00931372(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00931372 MOV ECX,ESI */
    {   /* 00931374 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x931379u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x931374u; recomp_jump(c, 0x931379u); return;
}
__attribute__((noinline)) void fn_00931379(X86 *RECOMP_CTX c) {
    {   /* 00931379 INC dword ptr [EBP + 0x38] */
        uint32_t ad_ = (c->r[5] + 0x38u);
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
    c->eip = 0x931379u; recomp_jump(c, 0x93137cu); return;
}
__attribute__((noinline)) void fn_0093137c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0093137c MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00931380 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00931381 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00931382 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00931383 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00931384 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093138b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0093138e RET 0x14 */
}
__attribute__((noinline)) void fn_009313a0(X86 *RECOMP_CTX c) {
    {   /* 009313a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009313a2 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 009313a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 009313ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 009313ae MOV dword ptr FS:[0x0],ESP */
    {   /* 009313b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009313b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009313b7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009313b8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53ad8u);  /* 009313b9 MOV ESI,dword ptr [0xb53ad8] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 009313bf MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 009313c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 009313c3 MOV EDI,dword ptr [EAX] */
    c->r[5] = c->r[1];  /* 009313c5 MOV EBP,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009313c7 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009313cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009313cd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 009313ce MOV ECX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 009313d0 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 009313d4 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x9313d9u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x9313d4u; recomp_jump(c, 0x9313d9u); return;
}
__attribute__((noinline)) void fn_009313d9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 009313d9 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[3] = c->r[0];  /* 009313dc MOV EBX,EAX */
    {   /* 009313de CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x9313e0u; recomp_jump(c, 0x931415u); return; }  /* 009313e0 JE 0x931415 */
    c->eip = 0x9313e0u; recomp_jump(c, 0x9313e2u); return;
}
__attribute__((noinline)) void fn_009313e2(X86 *RECOMP_CTX c) {
    {   /* 009313e2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9313e4u; recomp_jump(c, 0x931400u); return; }  /* 009313e4 JE 0x931400 */
    c->eip = 0x9313e4u; recomp_jump(c, 0x9313e6u); return;
}
__attribute__((noinline)) void fn_009313e6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 009313e6 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 009313e9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009313ea CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9313f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9313eau; recomp_jump(c, 0x9313f0u); return;
}
__attribute__((noinline)) void fn_009313f0(X86 *RECOMP_CTX c) {
    {   /* 009313f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9313f2u; recomp_jump(c, 0x931400u); return; }  /* 009313f2 JNE 0x931400 */
    c->eip = 0x9313f2u; recomp_jump(c, 0x9313f4u); return;
}
__attribute__((noinline)) void fn_009313f4(X86 *RECOMP_CTX c) {
    {   /* 009313f4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9313f6u; recomp_jump(c, 0x931400u); return; }  /* 009313f6 JE 0x931400 */
    c->eip = 0x9313f6u; recomp_jump(c, 0x9313f8u); return;
}
__attribute__((noinline)) void fn_009313f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 009313f8 MOV EAX,dword ptr [EDI] */
    {   /* 009313fa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009313fc MOV ECX,EDI */
    {   /* 009313fe CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x931400u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9313feu; recomp_jump(c, 0x931400u); return;
}
__attribute__((noinline)) void fn_00931400(X86 *RECOMP_CTX c) {
    {   /* 00931400 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00931402 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 00931406 MOV dword ptr [ECX + 0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x931409u; recomp_jump(c, 0x931415u); return; }  /* 00931409 JE 0x931415 */
    c->eip = 0x931409u; recomp_jump(c, 0x93140bu); return;
}
__attribute__((noinline)) void fn_0093140b(X86 *RECOMP_CTX c) {
    {   /* 0093140b ADD EBX,0x4 */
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
    {   /* 0093140e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093140f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931415u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93140fu; recomp_jump(c, 0x931415u); return;
}
__attribute__((noinline)) void fn_00931415(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 00931415 MOV AL,byte ptr [ESP + 0x34] */
    {   /* 00931419 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93141bu; recomp_jump(c, 0x93145cu); return; }  /* 0093141b JNE 0x93145c */
    c->eip = 0x93141bu; recomp_jump(c, 0x93141du); return;
}
__attribute__((noinline)) void fn_0093141d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x60u));  /* 0093141d MOV EBX,dword ptr [ESI + 0x60] */
    {   /* 00931420 INC EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 00931421 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 00931425 MOV dword ptr [ESI + 0x60],EBX */
    c->r[0] = rd32((c->r[5] + 0x38u));  /* 00931428 MOV EAX,dword ptr [EBP + 0x38] */
    c->r[2] = (c->r[4] + 0x34u);  /* 0093142b LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 0093142f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931430 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x40u);  /* 00931431 LEA ECX,dword ptr [EBP + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00931434 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 0093143c CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x931441u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x93143cu; recomp_jump(c, 0x931441u); return;
}
__attribute__((noinline)) void fn_00931441(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 00931441 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 00931444 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00931445 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 0093144d MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x931450u; recomp_jump(c, 0x931459u); return; }  /* 00931450 JNE 0x931459 */
    c->eip = 0x931450u; recomp_jump(c, 0x931452u); return;
}
__attribute__((noinline)) void fn_00931452(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00931452 MOV ECX,ESI */
    {   /* 00931454 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x931459u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x931454u; recomp_jump(c, 0x931459u); return;
}
__attribute__((noinline)) void fn_00931459(X86 *RECOMP_CTX c) {
    {   /* 00931459 INC dword ptr [EBP + 0x38] */
        uint32_t ad_ = (c->r[5] + 0x38u);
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
    c->eip = 0x931459u; recomp_jump(c, 0x93145cu); return;
}
__attribute__((noinline)) void fn_0093145c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0093145c MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00931460 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00931461 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00931462 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00931463 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00931464 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093146b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0093146e RET 0x14 */
}
__attribute__((noinline)) void fn_00931480(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00931480 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00931486 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931488 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093148d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0093148e MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00931492 MOV dword ptr FS:[0x0],ESP */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00931499 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0093149c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53a94u);  /* 0093149d MOV ESI,dword ptr [0xb53a94] */
    {   /* 009314a3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009314a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 009314a5 MOV EDI,ECX */
    {   /* 009314a7 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9314acu);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x9314a7u; recomp_jump(c, 0x9314acu); return;
}
__attribute__((noinline)) void fn_009314ac(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x28u))) & 0xffu);  /* 009314ac MOV AL,byte ptr [ESP + 0x28] */
    {   /* 009314b0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9314b2u; recomp_jump(c, 0x9314f3u); return; }  /* 009314b2 JNE 0x9314f3 */
    c->eip = 0x9314b2u; recomp_jump(c, 0x9314b4u); return;
}
__attribute__((noinline)) void fn_009314b4(X86 *RECOMP_CTX c) {
    {   /* 009314b4 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 009314b6 MOV dword ptr [ESP + 0x28],ESI */
    if (c->eflags_zf) { c->eip = 0x9314bau; recomp_jump(c, 0x9314bfu); return; }  /* 009314ba JE 0x9314bf */
    c->eip = 0x9314bau; recomp_jump(c, 0x9314bcu); return;
}
__attribute__((noinline)) void fn_009314bc(X86 *RECOMP_CTX c) {
    {   /* 009314bc INC dword ptr [ESI + 0x60] */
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
    c->eip = 0x9314bcu; recomp_jump(c, 0x9314bfu); return;
}
__attribute__((noinline)) void fn_009314bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x38u));  /* 009314bf MOV EDX,dword ptr [EDI + 0x38] */
    c->r[1] = (c->r[4] + 0x28u);  /* 009314c2 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 009314c6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009314c7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 009314c8 LEA ECX,dword ptr [EDI + 0x40] */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 009314cb MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 009314d3 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9314d8u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x9314d3u; recomp_jump(c, 0x9314d8u); return;
}
__attribute__((noinline)) void fn_009314d8(X86 *RECOMP_CTX c) {
    {   /* 009314d8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 009314da MOV dword ptr [ESP + 0x10],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x9314e2u; recomp_jump(c, 0x9314f0u); return; }  /* 009314e2 JE 0x9314f0 */
    c->eip = 0x9314e2u; recomp_jump(c, 0x9314e4u); return;
}
__attribute__((noinline)) void fn_009314e4(X86 *RECOMP_CTX c) {
    {   /* 009314e4 DEC dword ptr [ESI + 0x60] */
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
    if (!c->eflags_zf) { c->eip = 0x9314e7u; recomp_jump(c, 0x9314f0u); return; }  /* 009314e7 JNE 0x9314f0 */
    c->eip = 0x9314e7u; recomp_jump(c, 0x9314e9u); return;
}
__attribute__((noinline)) void fn_009314e9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 009314e9 MOV ECX,ESI */
    {   /* 009314eb CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x9314f0u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x9314ebu; recomp_jump(c, 0x9314f0u); return;
}
__attribute__((noinline)) void fn_009314f0(X86 *RECOMP_CTX c) {
    {   /* 009314f0 INC dword ptr [EDI + 0x38] */
        uint32_t ad_ = (c->r[7] + 0x38u);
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
    c->eip = 0x9314f0u; recomp_jump(c, 0x9314f3u); return;
}
__attribute__((noinline)) void fn_009314f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 009314f3 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 009314f7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 009314f8 MOV dword ptr FS:[0x0],ECX */
    {   /* 009314ff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00931500 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00931503 RET 0x14 */
}
__attribute__((noinline)) void fn_00931510(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00931510 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00931516 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931518 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093151d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093151e MOV dword ptr FS:[0x0],ESP */
    {   /* 00931525 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb53aa8u);  /* 00931526 MOV EBX,dword ptr [0xb53aa8] */
    {   /* 0093152c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093152d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093152e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0093152f MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 00931533 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 00931536 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00931537 MOV ESI,ECX */
    {   /* 00931539 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93153eu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x931539u; recomp_jump(c, 0x93153eu); return;
}
__attribute__((noinline)) void fn_0093153e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 0093153e MOV EDI,dword ptr [EDI + 0xc] */
    {   /* 00931541 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931542 MOV ECX,ESI */
    {   /* 00931544 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x931549u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x931544u; recomp_jump(c, 0x931549u); return;
}
__attribute__((noinline)) void fn_00931549(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00931549 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 0093154d MOV EAX,dword ptr [ESI] */
    {   /* 0093154f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931551 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931552 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931553 MOV ECX,ESI */
    {   /* 00931555 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x93155bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931555u; recomp_jump(c, 0x93155bu); return;
}
__attribute__((noinline)) void fn_0093155b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 0093155b MOV EDX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 0093155e MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 00931562 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[5]);  /* 00931564 MOV EAX,dword ptr [EBP] */
    {   /* 00931567 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00931569 MOV ECX,EBP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0093156b MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 0093156f CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x931575u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93156fu; recomp_jump(c, 0x931575u); return;
}
__attribute__((noinline)) void fn_00931575(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00931575 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 00931578 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093157a MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x93157eu; recomp_jump(c, 0x9315b7u); return; }  /* 0093157e JE 0x9315b7 */
    c->eip = 0x93157eu; recomp_jump(c, 0x931580u); return;
}
__attribute__((noinline)) void fn_00931580(X86 *RECOMP_CTX c) {
    {   /* 00931580 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931582u; recomp_jump(c, 0x9315a2u); return; }  /* 00931582 JE 0x9315a2 */
    c->eip = 0x931582u; recomp_jump(c, 0x931584u); return;
}
__attribute__((noinline)) void fn_00931584(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00931584 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 00931587 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931588 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93158eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931588u; recomp_jump(c, 0x93158eu); return;
}
__attribute__((noinline)) void fn_0093158e(X86 *RECOMP_CTX c) {
    {   /* 0093158e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931590u; recomp_jump(c, 0x93159eu); return; }  /* 00931590 JNE 0x93159e */
    c->eip = 0x931590u; recomp_jump(c, 0x931592u); return;
}
__attribute__((noinline)) void fn_00931592(X86 *RECOMP_CTX c) {
    {   /* 00931592 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931594u; recomp_jump(c, 0x93159eu); return; }  /* 00931594 JE 0x93159e */
    c->eip = 0x931594u; recomp_jump(c, 0x931596u); return;
}
__attribute__((noinline)) void fn_00931596(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00931596 MOV EDX,dword ptr [EDI] */
    {   /* 00931598 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093159a MOV ECX,EDI */
    {   /* 0093159c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x93159eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93159cu; recomp_jump(c, 0x93159eu); return;
}
__attribute__((noinline)) void fn_0093159e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093159e MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x93159eu; recomp_jump(c, 0x9315a2u); return;
}
__attribute__((noinline)) void fn_009315a2(X86 *RECOMP_CTX c) {
    {   /* 009315a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 009315a4 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 009315a8 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x9315abu; recomp_jump(c, 0x9315b7u); return; }  /* 009315ab JE 0x9315b7 */
    c->eip = 0x9315abu; recomp_jump(c, 0x9315adu); return;
}
__attribute__((noinline)) void fn_009315ad(X86 *RECOMP_CTX c) {
    {   /* 009315ad ADD EAX,0x4 */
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
    {   /* 009315b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009315b1 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9315b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9315b1u; recomp_jump(c, 0x9315b7u); return;
}
__attribute__((noinline)) void fn_009315b7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 009315b7 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 009315bb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009315bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009315bd MOV ECX,ESI */
    {   /* 009315bf CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9315c4u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x9315bfu; recomp_jump(c, 0x9315c4u); return;
}
__attribute__((noinline)) void fn_009315c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 009315c4 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 009315c7 MOV EDI,dword ptr [EAX + 0x4] */
    {   /* 009315ca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009315cc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009315cd MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 009315cf MOV dword ptr [ESP + 0x30],EDI */
    {   /* 009315d3 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x9315d8u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x9315d3u; recomp_jump(c, 0x9315d8u); return;
}
__attribute__((noinline)) void fn_009315d8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 009315d8 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 009315db CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 009315dd MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x9315e1u; recomp_jump(c, 0x93161au); return; }  /* 009315e1 JE 0x93161a */
    c->eip = 0x9315e1u; recomp_jump(c, 0x9315e3u); return;
}
__attribute__((noinline)) void fn_009315e3(X86 *RECOMP_CTX c) {
    {   /* 009315e3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9315e5u; recomp_jump(c, 0x931605u); return; }  /* 009315e5 JE 0x931605 */
    c->eip = 0x9315e5u; recomp_jump(c, 0x9315e7u); return;
}
__attribute__((noinline)) void fn_009315e7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 009315e7 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 009315ea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009315eb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9315f1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9315ebu; recomp_jump(c, 0x9315f1u); return;
}
__attribute__((noinline)) void fn_009315f1(X86 *RECOMP_CTX c) {
    {   /* 009315f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9315f3u; recomp_jump(c, 0x931601u); return; }  /* 009315f3 JNE 0x931601 */
    c->eip = 0x9315f3u; recomp_jump(c, 0x9315f5u); return;
}
__attribute__((noinline)) void fn_009315f5(X86 *RECOMP_CTX c) {
    {   /* 009315f5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9315f7u; recomp_jump(c, 0x931601u); return; }  /* 009315f7 JE 0x931601 */
    c->eip = 0x9315f7u; recomp_jump(c, 0x9315f9u); return;
}
__attribute__((noinline)) void fn_009315f9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 009315f9 MOV EDX,dword ptr [EDI] */
    {   /* 009315fb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009315fd MOV ECX,EDI */
    {   /* 009315ff CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x931601u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9315ffu; recomp_jump(c, 0x931601u); return;
}
__attribute__((noinline)) void fn_00931601(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931601 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x931601u; recomp_jump(c, 0x931605u); return;
}
__attribute__((noinline)) void fn_00931605(X86 *RECOMP_CTX c) {
    {   /* 00931605 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931607 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0093160b MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x93160eu; recomp_jump(c, 0x93161au); return; }  /* 0093160e JE 0x93161a */
    c->eip = 0x93160eu; recomp_jump(c, 0x931610u); return;
}
__attribute__((noinline)) void fn_00931610(X86 *RECOMP_CTX c) {
    {   /* 00931610 ADD EAX,0x4 */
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
    {   /* 00931613 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931614 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93161au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931614u; recomp_jump(c, 0x93161au); return;
}
__attribute__((noinline)) void fn_0093161a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0093161a MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0093161e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093161f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931620 MOV ECX,ESI */
    {   /* 00931622 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x931627u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x931622u; recomp_jump(c, 0x931627u); return;
}
__attribute__((noinline)) void fn_00931627(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00931627 MOV AL,byte ptr [ESP + 0x30] */
    {   /* 0093162b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93162du; recomp_jump(c, 0x93166eu); return; }  /* 0093162d JNE 0x93166e */
    c->eip = 0x93162du; recomp_jump(c, 0x93162fu); return;
}
__attribute__((noinline)) void fn_0093162f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[3] + 0x60u));  /* 0093162f MOV EBP,dword ptr [EBX + 0x60] */
    {   /* 00931632 INC EBP */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00931633 MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[5]));  /* 00931637 MOV dword ptr [EBX + 0x60],EBP */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0093163a MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0093163d LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 00931641 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931642 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00931643 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00931646 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0093164e CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x931653u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x93164eu; recomp_jump(c, 0x931653u); return;
}
__attribute__((noinline)) void fn_00931653(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 00931653 MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 00931656 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00931657 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 0093165f MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x931662u; recomp_jump(c, 0x93166bu); return; }  /* 00931662 JNE 0x93166b */
    c->eip = 0x931662u; recomp_jump(c, 0x931664u); return;
}
__attribute__((noinline)) void fn_00931664(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00931664 MOV ECX,EBX */
    {   /* 00931666 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x93166bu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x931666u; recomp_jump(c, 0x93166bu); return;
}
__attribute__((noinline)) void fn_0093166b(X86 *RECOMP_CTX c) {
    {   /* 0093166b INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x93166bu; recomp_jump(c, 0x93166eu); return;
}
__attribute__((noinline)) void fn_0093166e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093166e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00931672 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00931673 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00931674 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00931675 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093167c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093167d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00931680 RET 0x14 */
}
__attribute__((noinline)) void fn_00931690(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00931690 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00931696 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931698 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093169d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093169e MOV dword ptr FS:[0x0],ESP */
    {   /* 009316a5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb53aacu);  /* 009316a6 MOV EBX,dword ptr [0xb53aac] */
    {   /* 009316ac PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009316ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009316ae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 009316af MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 009316b3 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 009316b6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 009316b7 MOV ESI,ECX */
    {   /* 009316b9 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9316beu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x9316b9u; recomp_jump(c, 0x9316beu); return;
}
__attribute__((noinline)) void fn_009316be(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 009316be MOV EDI,dword ptr [EDI + 0xc] */
    {   /* 009316c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009316c2 MOV ECX,ESI */
    {   /* 009316c4 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9316c9u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x9316c4u; recomp_jump(c, 0x9316c9u); return;
}
__attribute__((noinline)) void fn_009316c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 009316c9 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 009316cd MOV EAX,dword ptr [ESI] */
    {   /* 009316cf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009316d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009316d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009316d3 MOV ECX,ESI */
    {   /* 009316d5 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x9316dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9316d5u; recomp_jump(c, 0x9316dbu); return;
}
__attribute__((noinline)) void fn_009316db(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 009316db MOV EDX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 009316de MOV EDI,dword ptr [ESP + 0x2c] */
    c->r[5] = rd32(c->r[2]);  /* 009316e2 MOV EBP,dword ptr [EDX] */
    c->r[0] = rd32(c->r[7]);  /* 009316e4 MOV EAX,dword ptr [EDI] */
    {   /* 009316e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009316e8 MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 009316ea MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 009316ee CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x9316f4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9316eeu; recomp_jump(c, 0x9316f4u); return;
}
__attribute__((noinline)) void fn_009316f4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 009316f4 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 009316f7 CMP EBP,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 009316f9 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x9316fdu; recomp_jump(c, 0x931737u); return; }  /* 009316fd JE 0x931737 */
    c->eip = 0x9316fdu; recomp_jump(c, 0x9316ffu); return;
}
__attribute__((noinline)) void fn_009316ff(X86 *RECOMP_CTX c) {
    {   /* 009316ff TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931701u; recomp_jump(c, 0x931722u); return; }  /* 00931701 JE 0x931722 */
    c->eip = 0x931701u; recomp_jump(c, 0x931703u); return;
}
__attribute__((noinline)) void fn_00931703(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 00931703 LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 00931706 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931707 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93170du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931707u; recomp_jump(c, 0x93170du); return;
}
__attribute__((noinline)) void fn_0093170d(X86 *RECOMP_CTX c) {
    {   /* 0093170d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93170fu; recomp_jump(c, 0x93171eu); return; }  /* 0093170f JNE 0x93171e */
    c->eip = 0x93170fu; recomp_jump(c, 0x931711u); return;
}
__attribute__((noinline)) void fn_00931711(X86 *RECOMP_CTX c) {
    {   /* 00931711 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931713u; recomp_jump(c, 0x93171eu); return; }  /* 00931713 JE 0x93171e */
    c->eip = 0x931713u; recomp_jump(c, 0x931715u); return;
}
__attribute__((noinline)) void fn_00931715(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00931715 MOV EDX,dword ptr [EBP] */
    {   /* 00931718 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0093171a MOV ECX,EBP */
    {   /* 0093171c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x93171eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93171cu; recomp_jump(c, 0x93171eu); return;
}
__attribute__((noinline)) void fn_0093171e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093171e MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x93171eu; recomp_jump(c, 0x931722u); return;
}
__attribute__((noinline)) void fn_00931722(X86 *RECOMP_CTX c) {
    {   /* 00931722 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931724 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00931728 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x93172bu; recomp_jump(c, 0x931737u); return; }  /* 0093172b JE 0x931737 */
    c->eip = 0x93172bu; recomp_jump(c, 0x93172du); return;
}
__attribute__((noinline)) void fn_0093172d(X86 *RECOMP_CTX c) {
    {   /* 0093172d ADD EAX,0x4 */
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
    {   /* 00931730 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931731 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931737u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931731u; recomp_jump(c, 0x931737u); return;
}
__attribute__((noinline)) void fn_00931737(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00931737 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0093173b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093173c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093173d MOV ECX,ESI */
    {   /* 0093173f CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x931744u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x93173fu; recomp_jump(c, 0x931744u); return;
}
__attribute__((noinline)) void fn_00931744(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 00931744 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 00931747 MOV EBP,dword ptr [EAX + 0x4] */
    {   /* 0093174a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093174c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093174d MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 0093174f MOV dword ptr [ESP + 0x30],EBP */
    {   /* 00931753 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x931758u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x931753u; recomp_jump(c, 0x931758u); return;
}
__attribute__((noinline)) void fn_00931758(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 00931758 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0093175b CMP EBP,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093175d MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x931761u; recomp_jump(c, 0x93179bu); return; }  /* 00931761 JE 0x93179b */
    c->eip = 0x931761u; recomp_jump(c, 0x931763u); return;
}
__attribute__((noinline)) void fn_00931763(X86 *RECOMP_CTX c) {
    {   /* 00931763 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931765u; recomp_jump(c, 0x931786u); return; }  /* 00931765 JE 0x931786 */
    c->eip = 0x931765u; recomp_jump(c, 0x931767u); return;
}
__attribute__((noinline)) void fn_00931767(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 00931767 LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 0093176a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093176b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931771u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93176bu; recomp_jump(c, 0x931771u); return;
}
__attribute__((noinline)) void fn_00931771(X86 *RECOMP_CTX c) {
    {   /* 00931771 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931773u; recomp_jump(c, 0x931782u); return; }  /* 00931773 JNE 0x931782 */
    c->eip = 0x931773u; recomp_jump(c, 0x931775u); return;
}
__attribute__((noinline)) void fn_00931775(X86 *RECOMP_CTX c) {
    {   /* 00931775 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931777u; recomp_jump(c, 0x931782u); return; }  /* 00931777 JE 0x931782 */
    c->eip = 0x931777u; recomp_jump(c, 0x931779u); return;
}
__attribute__((noinline)) void fn_00931779(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00931779 MOV EDX,dword ptr [EBP] */
    {   /* 0093177c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0093177e MOV ECX,EBP */
    {   /* 00931780 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x931782u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931780u; recomp_jump(c, 0x931782u); return;
}
__attribute__((noinline)) void fn_00931782(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931782 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x931782u; recomp_jump(c, 0x931786u); return;
}
__attribute__((noinline)) void fn_00931786(X86 *RECOMP_CTX c) {
    {   /* 00931786 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931788 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0093178c MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x93178fu; recomp_jump(c, 0x93179bu); return; }  /* 0093178f JE 0x93179b */
    c->eip = 0x93178fu; recomp_jump(c, 0x931791u); return;
}
__attribute__((noinline)) void fn_00931791(X86 *RECOMP_CTX c) {
    {   /* 00931791 ADD EAX,0x4 */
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
    {   /* 00931794 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931795 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93179bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931795u; recomp_jump(c, 0x93179bu); return;
}
__attribute__((noinline)) void fn_0093179b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0093179b MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0093179f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009317a0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009317a1 MOV ECX,ESI */
    {   /* 009317a3 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9317a8u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x9317a3u; recomp_jump(c, 0x9317a8u); return;
}
__attribute__((noinline)) void fn_009317a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 009317a8 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x18u));  /* 009317ab MOV EDI,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f414u);  /* 009317ae MOV EAX,dword ptr [0xb4f414] */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 009317b3 MOV EBP,dword ptr [EDI + 0x4] */
    {   /* 009317b6 ADD EDI,0x4 */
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
    {   /* 009317b9 CMP EBP,EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 009317bb MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x9317bfu; recomp_jump(c, 0x9317f4u); return; }  /* 009317bf JE 0x9317f4 */
    c->eip = 0x9317bfu; recomp_jump(c, 0x9317c1u); return;
}
__attribute__((noinline)) void fn_009317c1(X86 *RECOMP_CTX c) {
    {   /* 009317c1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9317c3u; recomp_jump(c, 0x9317e4u); return; }  /* 009317c3 JE 0x9317e4 */
    c->eip = 0x9317c3u; recomp_jump(c, 0x9317c5u); return;
}
__attribute__((noinline)) void fn_009317c5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 009317c5 LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 009317c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009317c9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9317cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9317c9u; recomp_jump(c, 0x9317cfu); return;
}
__attribute__((noinline)) void fn_009317cf(X86 *RECOMP_CTX c) {
    {   /* 009317cf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9317d1u; recomp_jump(c, 0x9317e0u); return; }  /* 009317d1 JNE 0x9317e0 */
    c->eip = 0x9317d1u; recomp_jump(c, 0x9317d3u); return;
}
__attribute__((noinline)) void fn_009317d3(X86 *RECOMP_CTX c) {
    {   /* 009317d3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9317d5u; recomp_jump(c, 0x9317e0u); return; }  /* 009317d5 JE 0x9317e0 */
    c->eip = 0x9317d5u; recomp_jump(c, 0x9317d7u); return;
}
__attribute__((noinline)) void fn_009317d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 009317d7 MOV EAX,dword ptr [EBP] */
    {   /* 009317da PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 009317dc MOV ECX,EBP */
    {   /* 009317de CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x9317e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9317deu; recomp_jump(c, 0x9317e0u); return;
}
__attribute__((noinline)) void fn_009317e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 009317e0 MOV EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x9317e0u; recomp_jump(c, 0x9317e4u); return;
}
__attribute__((noinline)) void fn_009317e4(X86 *RECOMP_CTX c) {
    {   /* 009317e4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 009317e6 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x9317e8u; recomp_jump(c, 0x9317f4u); return; }  /* 009317e8 JE 0x9317f4 */
    c->eip = 0x9317e8u; recomp_jump(c, 0x9317eau); return;
}
__attribute__((noinline)) void fn_009317ea(X86 *RECOMP_CTX c) {
    {   /* 009317ea ADD EAX,0x4 */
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
    {   /* 009317ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009317ee CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9317f4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9317eeu; recomp_jump(c, 0x9317f4u); return;
}
__attribute__((noinline)) void fn_009317f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 009317f4 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x1cu));  /* 009317f7 MOV EBP,dword ptr [ECX + 0x1c] */
    c->r[0] = rd32(0xb4f3c8u);  /* 009317fa MOV EAX,dword ptr [0xb4f3c8] */
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 009317ff MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 00931802 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 00931804 MOV ECX,EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 00931806 MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x93180au; recomp_jump(c, 0x93183fu); return; }  /* 0093180a JE 0x93183f */
    c->eip = 0x93180au; recomp_jump(c, 0x93180cu); return;
}
__attribute__((noinline)) void fn_0093180c(X86 *RECOMP_CTX c) {
    {   /* 0093180c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93180eu; recomp_jump(c, 0x93182eu); return; }  /* 0093180e JE 0x93182e */
    c->eip = 0x93180eu; recomp_jump(c, 0x931810u); return;
}
__attribute__((noinline)) void fn_00931810(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00931810 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00931813 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931814 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93181au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931814u; recomp_jump(c, 0x93181au); return;
}
__attribute__((noinline)) void fn_0093181a(X86 *RECOMP_CTX c) {
    {   /* 0093181a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93181cu; recomp_jump(c, 0x93182au); return; }  /* 0093181c JNE 0x93182a */
    c->eip = 0x93181cu; recomp_jump(c, 0x93181eu); return;
}
__attribute__((noinline)) void fn_0093181e(X86 *RECOMP_CTX c) {
    {   /* 0093181e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931820u; recomp_jump(c, 0x93182au); return; }  /* 00931820 JE 0x93182a */
    c->eip = 0x931820u; recomp_jump(c, 0x931822u); return;
}
__attribute__((noinline)) void fn_00931822(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00931822 MOV EAX,dword ptr [EDI] */
    {   /* 00931824 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00931826 MOV ECX,EDI */
    {   /* 00931828 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x93182au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931828u; recomp_jump(c, 0x93182au); return;
}
__attribute__((noinline)) void fn_0093182a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0093182a MOV ECX,dword ptr [ESP + 0x28] */
    c->eip = 0x93182au; recomp_jump(c, 0x93182eu); return;
}
__attribute__((noinline)) void fn_0093182e(X86 *RECOMP_CTX c) {
    {   /* 0093182e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[1]));  /* 00931830 MOV dword ptr [EBP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x931833u; recomp_jump(c, 0x93183fu); return; }  /* 00931833 JE 0x93183f */
    c->eip = 0x931833u; recomp_jump(c, 0x931835u); return;
}
__attribute__((noinline)) void fn_00931835(X86 *RECOMP_CTX c) {
    {   /* 00931835 ADD ECX,0x4 */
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
    {   /* 00931838 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931839 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93183fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931839u; recomp_jump(c, 0x93183fu); return;
}
__attribute__((noinline)) void fn_0093183f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 0093183f MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00931843 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931845u; recomp_jump(c, 0x931886u); return; }  /* 00931845 JNE 0x931886 */
    c->eip = 0x931845u; recomp_jump(c, 0x931847u); return;
}
__attribute__((noinline)) void fn_00931847(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x60u));  /* 00931847 MOV EDI,dword ptr [EBX + 0x60] */
    {   /* 0093184a INC EDI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 0093184b MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[7]));  /* 0093184f MOV dword ptr [EBX + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 00931852 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 00931855 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 00931859 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093185a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0093185b LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0093185e MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00931866 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x93186bu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x931866u; recomp_jump(c, 0x93186bu); return;
}
__attribute__((noinline)) void fn_0093186b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 0093186b MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 0093186e DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0093186f MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 00931877 MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x93187au; recomp_jump(c, 0x931883u); return; }  /* 0093187a JNE 0x931883 */
    c->eip = 0x93187au; recomp_jump(c, 0x93187cu); return;
}
__attribute__((noinline)) void fn_0093187c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0093187c MOV ECX,EBX */
    {   /* 0093187e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x931883u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x93187eu; recomp_jump(c, 0x931883u); return;
}
__attribute__((noinline)) void fn_00931883(X86 *RECOMP_CTX c) {
    {   /* 00931883 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x931883u; recomp_jump(c, 0x931886u); return;
}
__attribute__((noinline)) void fn_00931886(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00931886 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0093188a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093188b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093188c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093188d MOV dword ptr FS:[0x0],ECX */
    {   /* 00931894 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00931895 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00931898 RET 0x14 */
}
__attribute__((noinline)) void fn_009318a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 009318a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 009318a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009318a8 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009318ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 009318ae MOV dword ptr FS:[0x0],ESP */
    {   /* 009318b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb53ab0u);  /* 009318b6 MOV EBX,dword ptr [0xb53ab0] */
    {   /* 009318bc PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009318bd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009318be PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 009318bf MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 009318c3 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 009318c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 009318c7 MOV ESI,ECX */
    {   /* 009318c9 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9318ceu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x9318c9u; recomp_jump(c, 0x9318ceu); return;
}
__attribute__((noinline)) void fn_009318ce(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 009318ce MOV EDI,dword ptr [EDI + 0xc] */
    {   /* 009318d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009318d2 MOV ECX,ESI */
    {   /* 009318d4 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9318d9u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x9318d4u; recomp_jump(c, 0x9318d9u); return;
}
__attribute__((noinline)) void fn_009318d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 009318d9 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 009318dd MOV EAX,dword ptr [ESI] */
    {   /* 009318df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009318e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009318e2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009318e3 MOV ECX,ESI */
    {   /* 009318e5 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x9318ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9318e5u; recomp_jump(c, 0x9318ebu); return;
}
__attribute__((noinline)) void fn_009318eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 009318eb MOV EDX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 009318ee MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 009318f2 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[5]);  /* 009318f4 MOV EAX,dword ptr [EBP] */
    {   /* 009318f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 009318f9 MOV ECX,EBP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 009318fb MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 009318ff CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x931905u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9318ffu; recomp_jump(c, 0x931905u); return;
}
__attribute__((noinline)) void fn_00931905(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00931905 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 00931908 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093190a MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x93190eu; recomp_jump(c, 0x931947u); return; }  /* 0093190e JE 0x931947 */
    c->eip = 0x93190eu; recomp_jump(c, 0x931910u); return;
}
__attribute__((noinline)) void fn_00931910(X86 *RECOMP_CTX c) {
    {   /* 00931910 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931912u; recomp_jump(c, 0x931932u); return; }  /* 00931912 JE 0x931932 */
    c->eip = 0x931912u; recomp_jump(c, 0x931914u); return;
}
__attribute__((noinline)) void fn_00931914(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00931914 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 00931917 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931918 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93191eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931918u; recomp_jump(c, 0x93191eu); return;
}
__attribute__((noinline)) void fn_0093191e(X86 *RECOMP_CTX c) {
    {   /* 0093191e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931920u; recomp_jump(c, 0x93192eu); return; }  /* 00931920 JNE 0x93192e */
    c->eip = 0x931920u; recomp_jump(c, 0x931922u); return;
}
__attribute__((noinline)) void fn_00931922(X86 *RECOMP_CTX c) {
    {   /* 00931922 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931924u; recomp_jump(c, 0x93192eu); return; }  /* 00931924 JE 0x93192e */
    c->eip = 0x931924u; recomp_jump(c, 0x931926u); return;
}
__attribute__((noinline)) void fn_00931926(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00931926 MOV EDX,dword ptr [EDI] */
    {   /* 00931928 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093192a MOV ECX,EDI */
    {   /* 0093192c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x93192eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93192cu; recomp_jump(c, 0x93192eu); return;
}
__attribute__((noinline)) void fn_0093192e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093192e MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x93192eu; recomp_jump(c, 0x931932u); return;
}
__attribute__((noinline)) void fn_00931932(X86 *RECOMP_CTX c) {
    {   /* 00931932 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931934 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00931938 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x93193bu; recomp_jump(c, 0x931947u); return; }  /* 0093193b JE 0x931947 */
    c->eip = 0x93193bu; recomp_jump(c, 0x93193du); return;
}
__attribute__((noinline)) void fn_0093193d(X86 *RECOMP_CTX c) {
    {   /* 0093193d ADD EAX,0x4 */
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
    {   /* 00931940 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931941 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931947u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931941u; recomp_jump(c, 0x931947u); return;
}
__attribute__((noinline)) void fn_00931947(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00931947 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0093194b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093194c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093194d MOV ECX,ESI */
    {   /* 0093194f CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x931954u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x93194fu; recomp_jump(c, 0x931954u); return;
}
__attribute__((noinline)) void fn_00931954(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 00931954 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 00931957 MOV EDI,dword ptr [EAX + 0x4] */
    {   /* 0093195a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093195c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093195d MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 0093195f MOV dword ptr [ESP + 0x30],EDI */
    {   /* 00931963 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x931968u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x931963u; recomp_jump(c, 0x931968u); return;
}
__attribute__((noinline)) void fn_00931968(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00931968 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0093196b CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093196d MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x931971u; recomp_jump(c, 0x9319aau); return; }  /* 00931971 JE 0x9319aa */
    c->eip = 0x931971u; recomp_jump(c, 0x931973u); return;
}
__attribute__((noinline)) void fn_00931973(X86 *RECOMP_CTX c) {
    {   /* 00931973 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931975u; recomp_jump(c, 0x931995u); return; }  /* 00931975 JE 0x931995 */
    c->eip = 0x931975u; recomp_jump(c, 0x931977u); return;
}
__attribute__((noinline)) void fn_00931977(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00931977 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0093197a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093197b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931981u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93197bu; recomp_jump(c, 0x931981u); return;
}
__attribute__((noinline)) void fn_00931981(X86 *RECOMP_CTX c) {
    {   /* 00931981 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931983u; recomp_jump(c, 0x931991u); return; }  /* 00931983 JNE 0x931991 */
    c->eip = 0x931983u; recomp_jump(c, 0x931985u); return;
}
__attribute__((noinline)) void fn_00931985(X86 *RECOMP_CTX c) {
    {   /* 00931985 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931987u; recomp_jump(c, 0x931991u); return; }  /* 00931987 JE 0x931991 */
    c->eip = 0x931987u; recomp_jump(c, 0x931989u); return;
}
__attribute__((noinline)) void fn_00931989(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00931989 MOV EDX,dword ptr [EDI] */
    {   /* 0093198b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093198d MOV ECX,EDI */
    {   /* 0093198f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x931991u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93198fu; recomp_jump(c, 0x931991u); return;
}
__attribute__((noinline)) void fn_00931991(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931991 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x931991u; recomp_jump(c, 0x931995u); return;
}
__attribute__((noinline)) void fn_00931995(X86 *RECOMP_CTX c) {
    {   /* 00931995 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931997 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0093199b MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x93199eu; recomp_jump(c, 0x9319aau); return; }  /* 0093199e JE 0x9319aa */
    c->eip = 0x93199eu; recomp_jump(c, 0x9319a0u); return;
}
__attribute__((noinline)) void fn_009319a0(X86 *RECOMP_CTX c) {
    {   /* 009319a0 ADD EAX,0x4 */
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
    {   /* 009319a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009319a4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9319aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9319a4u; recomp_jump(c, 0x9319aau); return;
}
__attribute__((noinline)) void fn_009319aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 009319aa MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 009319ae PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009319af PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009319b0 MOV ECX,ESI */
    {   /* 009319b2 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9319b7u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x9319b2u; recomp_jump(c, 0x9319b7u); return;
}
__attribute__((noinline)) void fn_009319b7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 009319b7 MOV AL,byte ptr [ESP + 0x30] */
    {   /* 009319bb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9319bdu; recomp_jump(c, 0x9319feu); return; }  /* 009319bd JNE 0x9319fe */
    c->eip = 0x9319bdu; recomp_jump(c, 0x9319bfu); return;
}
__attribute__((noinline)) void fn_009319bf(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[3] + 0x60u));  /* 009319bf MOV EBP,dword ptr [EBX + 0x60] */
    {   /* 009319c2 INC EBP */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 009319c3 MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[5]));  /* 009319c7 MOV dword ptr [EBX + 0x60],EBP */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 009319ca MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x30u);  /* 009319cd LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 009319d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009319d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 009319d3 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 009319d6 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 009319de CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9319e3u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x9319deu; recomp_jump(c, 0x9319e3u); return;
}
__attribute__((noinline)) void fn_009319e3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 009319e3 MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 009319e6 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 009319e7 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 009319ef MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x9319f2u; recomp_jump(c, 0x9319fbu); return; }  /* 009319f2 JNE 0x9319fb */
    c->eip = 0x9319f2u; recomp_jump(c, 0x9319f4u); return;
}
__attribute__((noinline)) void fn_009319f4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 009319f4 MOV ECX,EBX */
    {   /* 009319f6 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x9319fbu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x9319f6u; recomp_jump(c, 0x9319fbu); return;
}
__attribute__((noinline)) void fn_009319fb(X86 *RECOMP_CTX c) {
    {   /* 009319fb INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x9319fbu; recomp_jump(c, 0x9319feu); return;
}
__attribute__((noinline)) void fn_009319fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009319fe MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00931a02 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00931a03 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00931a04 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00931a05 MOV dword ptr FS:[0x0],ECX */
    {   /* 00931a0c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00931a0d ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00931a10 RET 0x14 */
}
__attribute__((noinline)) void fn_00931a20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00931a20 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00931a26 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931a28 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931a2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00931a2e MOV dword ptr FS:[0x0],ESP */
    {   /* 00931a35 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb53ab4u);  /* 00931a36 MOV EBX,dword ptr [0xb53ab4] */
    {   /* 00931a3c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931a3d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931a3e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 00931a3f MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 00931a43 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 00931a46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00931a47 MOV ESI,ECX */
    {   /* 00931a49 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x931a4eu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x931a49u; recomp_jump(c, 0x931a4eu); return;
}
__attribute__((noinline)) void fn_00931a4e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 00931a4e MOV EDI,dword ptr [EDI + 0xc] */
    {   /* 00931a51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931a52 MOV ECX,ESI */
    {   /* 00931a54 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x931a59u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x931a54u; recomp_jump(c, 0x931a59u); return;
}
__attribute__((noinline)) void fn_00931a59(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00931a59 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 00931a5d MOV EAX,dword ptr [ESI] */
    {   /* 00931a5f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931a61 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931a62 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931a63 MOV ECX,ESI */
    {   /* 00931a65 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x931a6bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931a65u; recomp_jump(c, 0x931a6bu); return;
}
__attribute__((noinline)) void fn_00931a6b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 00931a6b MOV EDX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 00931a6e MOV EDI,dword ptr [ESP + 0x2c] */
    c->r[5] = rd32(c->r[2]);  /* 00931a72 MOV EBP,dword ptr [EDX] */
    c->r[0] = rd32(c->r[7]);  /* 00931a74 MOV EAX,dword ptr [EDI] */
    {   /* 00931a76 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00931a78 MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 00931a7a MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 00931a7e CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x931a84u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931a7eu; recomp_jump(c, 0x931a84u); return;
}
__attribute__((noinline)) void fn_00931a84(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 00931a84 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 00931a87 CMP EBP,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00931a89 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x931a8du; recomp_jump(c, 0x931ac7u); return; }  /* 00931a8d JE 0x931ac7 */
    c->eip = 0x931a8du; recomp_jump(c, 0x931a8fu); return;
}
__attribute__((noinline)) void fn_00931a8f(X86 *RECOMP_CTX c) {
    {   /* 00931a8f TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931a91u; recomp_jump(c, 0x931ab2u); return; }  /* 00931a91 JE 0x931ab2 */
    c->eip = 0x931a91u; recomp_jump(c, 0x931a93u); return;
}
__attribute__((noinline)) void fn_00931a93(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 00931a93 LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 00931a96 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931a97 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931a9du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931a97u; recomp_jump(c, 0x931a9du); return;
}
__attribute__((noinline)) void fn_00931a9d(X86 *RECOMP_CTX c) {
    {   /* 00931a9d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931a9fu; recomp_jump(c, 0x931aaeu); return; }  /* 00931a9f JNE 0x931aae */
    c->eip = 0x931a9fu; recomp_jump(c, 0x931aa1u); return;
}
__attribute__((noinline)) void fn_00931aa1(X86 *RECOMP_CTX c) {
    {   /* 00931aa1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931aa3u; recomp_jump(c, 0x931aaeu); return; }  /* 00931aa3 JE 0x931aae */
    c->eip = 0x931aa3u; recomp_jump(c, 0x931aa5u); return;
}
__attribute__((noinline)) void fn_00931aa5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00931aa5 MOV EDX,dword ptr [EBP] */
    {   /* 00931aa8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00931aaa MOV ECX,EBP */
    {   /* 00931aac CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x931aaeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931aacu; recomp_jump(c, 0x931aaeu); return;
}
__attribute__((noinline)) void fn_00931aae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931aae MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x931aaeu; recomp_jump(c, 0x931ab2u); return;
}
__attribute__((noinline)) void fn_00931ab2(X86 *RECOMP_CTX c) {
    {   /* 00931ab2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931ab4 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00931ab8 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x931abbu; recomp_jump(c, 0x931ac7u); return; }  /* 00931abb JE 0x931ac7 */
    c->eip = 0x931abbu; recomp_jump(c, 0x931abdu); return;
}
__attribute__((noinline)) void fn_00931abd(X86 *RECOMP_CTX c) {
    {   /* 00931abd ADD EAX,0x4 */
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
    {   /* 00931ac0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931ac1 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931ac7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931ac1u; recomp_jump(c, 0x931ac7u); return;
}
__attribute__((noinline)) void fn_00931ac7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00931ac7 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00931acb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931acc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931acd MOV ECX,ESI */
    {   /* 00931acf CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x931ad4u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x931acfu; recomp_jump(c, 0x931ad4u); return;
}
__attribute__((noinline)) void fn_00931ad4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 00931ad4 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 00931ad7 MOV EBP,dword ptr [EAX + 0x4] */
    {   /* 00931ada PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931adc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931add MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 00931adf MOV dword ptr [ESP + 0x30],EBP */
    {   /* 00931ae3 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x931ae8u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x931ae3u; recomp_jump(c, 0x931ae8u); return;
}
__attribute__((noinline)) void fn_00931ae8(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 00931ae8 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 00931aeb CMP EBP,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00931aed MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x931af1u; recomp_jump(c, 0x931b2bu); return; }  /* 00931af1 JE 0x931b2b */
    c->eip = 0x931af1u; recomp_jump(c, 0x931af3u); return;
}
__attribute__((noinline)) void fn_00931af3(X86 *RECOMP_CTX c) {
    {   /* 00931af3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931af5u; recomp_jump(c, 0x931b16u); return; }  /* 00931af5 JE 0x931b16 */
    c->eip = 0x931af5u; recomp_jump(c, 0x931af7u); return;
}
__attribute__((noinline)) void fn_00931af7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 00931af7 LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 00931afa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931afb CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931b01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931afbu; recomp_jump(c, 0x931b01u); return;
}
__attribute__((noinline)) void fn_00931b01(X86 *RECOMP_CTX c) {
    {   /* 00931b01 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931b03u; recomp_jump(c, 0x931b12u); return; }  /* 00931b03 JNE 0x931b12 */
    c->eip = 0x931b03u; recomp_jump(c, 0x931b05u); return;
}
__attribute__((noinline)) void fn_00931b05(X86 *RECOMP_CTX c) {
    {   /* 00931b05 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931b07u; recomp_jump(c, 0x931b12u); return; }  /* 00931b07 JE 0x931b12 */
    c->eip = 0x931b07u; recomp_jump(c, 0x931b09u); return;
}
__attribute__((noinline)) void fn_00931b09(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 00931b09 MOV EDX,dword ptr [EBP] */
    {   /* 00931b0c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00931b0e MOV ECX,EBP */
    {   /* 00931b10 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x931b12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931b10u; recomp_jump(c, 0x931b12u); return;
}
__attribute__((noinline)) void fn_00931b12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931b12 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x931b12u; recomp_jump(c, 0x931b16u); return;
}
__attribute__((noinline)) void fn_00931b16(X86 *RECOMP_CTX c) {
    {   /* 00931b16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931b18 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00931b1c MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x931b1fu; recomp_jump(c, 0x931b2bu); return; }  /* 00931b1f JE 0x931b2b */
    c->eip = 0x931b1fu; recomp_jump(c, 0x931b21u); return;
}
__attribute__((noinline)) void fn_00931b21(X86 *RECOMP_CTX c) {
    {   /* 00931b21 ADD EAX,0x4 */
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
    {   /* 00931b24 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931b25 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931b2bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931b25u; recomp_jump(c, 0x931b2bu); return;
}
__attribute__((noinline)) void fn_00931b2b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00931b2b MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00931b2f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931b30 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931b31 MOV ECX,ESI */
    {   /* 00931b33 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x931b38u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x931b33u; recomp_jump(c, 0x931b38u); return;
}
__attribute__((noinline)) void fn_00931b38(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00931b38 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x18u));  /* 00931b3b MOV EDI,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f414u);  /* 00931b3e MOV EAX,dword ptr [0xb4f414] */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 00931b43 MOV EBP,dword ptr [EDI + 0x4] */
    {   /* 00931b46 ADD EDI,0x4 */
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
    {   /* 00931b49 CMP EBP,EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00931b4b MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x931b4fu; recomp_jump(c, 0x931b84u); return; }  /* 00931b4f JE 0x931b84 */
    c->eip = 0x931b4fu; recomp_jump(c, 0x931b51u); return;
}
__attribute__((noinline)) void fn_00931b51(X86 *RECOMP_CTX c) {
    {   /* 00931b51 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931b53u; recomp_jump(c, 0x931b74u); return; }  /* 00931b53 JE 0x931b74 */
    c->eip = 0x931b53u; recomp_jump(c, 0x931b55u); return;
}
__attribute__((noinline)) void fn_00931b55(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 00931b55 LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 00931b58 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931b59 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931b5fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931b59u; recomp_jump(c, 0x931b5fu); return;
}
__attribute__((noinline)) void fn_00931b5f(X86 *RECOMP_CTX c) {
    {   /* 00931b5f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931b61u; recomp_jump(c, 0x931b70u); return; }  /* 00931b61 JNE 0x931b70 */
    c->eip = 0x931b61u; recomp_jump(c, 0x931b63u); return;
}
__attribute__((noinline)) void fn_00931b63(X86 *RECOMP_CTX c) {
    {   /* 00931b63 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931b65u; recomp_jump(c, 0x931b70u); return; }  /* 00931b65 JE 0x931b70 */
    c->eip = 0x931b65u; recomp_jump(c, 0x931b67u); return;
}
__attribute__((noinline)) void fn_00931b67(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00931b67 MOV EAX,dword ptr [EBP] */
    {   /* 00931b6a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00931b6c MOV ECX,EBP */
    {   /* 00931b6e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x931b70u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931b6eu; recomp_jump(c, 0x931b70u); return;
}
__attribute__((noinline)) void fn_00931b70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00931b70 MOV EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x931b70u; recomp_jump(c, 0x931b74u); return;
}
__attribute__((noinline)) void fn_00931b74(X86 *RECOMP_CTX c) {
    {   /* 00931b74 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00931b76 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x931b78u; recomp_jump(c, 0x931b84u); return; }  /* 00931b78 JE 0x931b84 */
    c->eip = 0x931b78u; recomp_jump(c, 0x931b7au); return;
}
__attribute__((noinline)) void fn_00931b7a(X86 *RECOMP_CTX c) {
    {   /* 00931b7a ADD EAX,0x4 */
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
    {   /* 00931b7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931b7e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931b84u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931b7eu; recomp_jump(c, 0x931b84u); return;
}
__attribute__((noinline)) void fn_00931b84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00931b84 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x1cu));  /* 00931b87 MOV EBP,dword ptr [ECX + 0x1c] */
    c->r[0] = rd32(0xb4f3c8u);  /* 00931b8a MOV EAX,dword ptr [0xb4f3c8] */
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 00931b8f MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 00931b92 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 00931b94 MOV ECX,EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 00931b96 MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x931b9au; recomp_jump(c, 0x931bcfu); return; }  /* 00931b9a JE 0x931bcf */
    c->eip = 0x931b9au; recomp_jump(c, 0x931b9cu); return;
}
__attribute__((noinline)) void fn_00931b9c(X86 *RECOMP_CTX c) {
    {   /* 00931b9c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931b9eu; recomp_jump(c, 0x931bbeu); return; }  /* 00931b9e JE 0x931bbe */
    c->eip = 0x931b9eu; recomp_jump(c, 0x931ba0u); return;
}
__attribute__((noinline)) void fn_00931ba0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00931ba0 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00931ba3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931ba4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931baau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931ba4u; recomp_jump(c, 0x931baau); return;
}
__attribute__((noinline)) void fn_00931baa(X86 *RECOMP_CTX c) {
    {   /* 00931baa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931bacu; recomp_jump(c, 0x931bbau); return; }  /* 00931bac JNE 0x931bba */
    c->eip = 0x931bacu; recomp_jump(c, 0x931baeu); return;
}
__attribute__((noinline)) void fn_00931bae(X86 *RECOMP_CTX c) {
    {   /* 00931bae TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931bb0u; recomp_jump(c, 0x931bbau); return; }  /* 00931bb0 JE 0x931bba */
    c->eip = 0x931bb0u; recomp_jump(c, 0x931bb2u); return;
}
__attribute__((noinline)) void fn_00931bb2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00931bb2 MOV EAX,dword ptr [EDI] */
    {   /* 00931bb4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00931bb6 MOV ECX,EDI */
    {   /* 00931bb8 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x931bbau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931bb8u; recomp_jump(c, 0x931bbau); return;
}
__attribute__((noinline)) void fn_00931bba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931bba MOV ECX,dword ptr [ESP + 0x28] */
    c->eip = 0x931bbau; recomp_jump(c, 0x931bbeu); return;
}
__attribute__((noinline)) void fn_00931bbe(X86 *RECOMP_CTX c) {
    {   /* 00931bbe TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[1]));  /* 00931bc0 MOV dword ptr [EBP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x931bc3u; recomp_jump(c, 0x931bcfu); return; }  /* 00931bc3 JE 0x931bcf */
    c->eip = 0x931bc3u; recomp_jump(c, 0x931bc5u); return;
}
__attribute__((noinline)) void fn_00931bc5(X86 *RECOMP_CTX c) {
    {   /* 00931bc5 ADD ECX,0x4 */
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
    {   /* 00931bc8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931bc9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931bcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931bc9u; recomp_jump(c, 0x931bcfu); return;
}
__attribute__((noinline)) void fn_00931bcf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00931bcf MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00931bd3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931bd5u; recomp_jump(c, 0x931c16u); return; }  /* 00931bd5 JNE 0x931c16 */
    c->eip = 0x931bd5u; recomp_jump(c, 0x931bd7u); return;
}
__attribute__((noinline)) void fn_00931bd7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x60u));  /* 00931bd7 MOV EDI,dword ptr [EBX + 0x60] */
    {   /* 00931bda INC EDI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00931bdb MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[7]));  /* 00931bdf MOV dword ptr [EBX + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 00931be2 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 00931be5 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 00931be9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931bea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00931beb LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00931bee MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00931bf6 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x931bfbu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x931bf6u; recomp_jump(c, 0x931bfbu); return;
}
__attribute__((noinline)) void fn_00931bfb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 00931bfb MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 00931bfe DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00931bff MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 00931c07 MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x931c0au; recomp_jump(c, 0x931c13u); return; }  /* 00931c0a JNE 0x931c13 */
    c->eip = 0x931c0au; recomp_jump(c, 0x931c0cu); return;
}
__attribute__((noinline)) void fn_00931c0c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00931c0c MOV ECX,EBX */
    {   /* 00931c0e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x931c13u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x931c0eu; recomp_jump(c, 0x931c13u); return;
}
__attribute__((noinline)) void fn_00931c13(X86 *RECOMP_CTX c) {
    {   /* 00931c13 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x931c13u; recomp_jump(c, 0x931c16u); return;
}
__attribute__((noinline)) void fn_00931c16(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00931c16 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00931c1a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00931c1b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00931c1c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00931c1d MOV dword ptr FS:[0x0],ECX */
    {   /* 00931c24 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00931c25 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00931c28 RET 0x14 */
}
__attribute__((noinline)) void fn_00931c30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00931c30 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00931c36 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931c38 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931c3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00931c3e MOV dword ptr FS:[0x0],ESP */
    {   /* 00931c45 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931c46 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb53ab8u);  /* 00931c47 MOV EBP,dword ptr [0xb53ab8] */
    {   /* 00931c4d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931c4e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 00931c4f MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 00931c53 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 00931c56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00931c57 MOV ESI,ECX */
    {   /* 00931c59 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x931c5eu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x931c59u; recomp_jump(c, 0x931c5eu); return;
}
__attribute__((noinline)) void fn_00931c5e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 00931c5e MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 00931c61 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931c62 MOV ECX,ESI */
    {   /* 00931c64 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x931c69u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x931c64u; recomp_jump(c, 0x931c69u); return;
}
__attribute__((noinline)) void fn_00931c69(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 00931c69 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00931c6c MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 00931c70 MOV EAX,dword ptr [ESI] */
    {   /* 00931c72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931c73 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931c74 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931c75 MOV ECX,ESI */
    {   /* 00931c77 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x931c7du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931c77u; recomp_jump(c, 0x931c7du); return;
}
__attribute__((noinline)) void fn_00931c7d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 00931c7d MOV EDX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 00931c80 MOV EBX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 00931c84 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[3]);  /* 00931c86 MOV EAX,dword ptr [EBX] */
    {   /* 00931c88 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00931c8a MOV ECX,EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 00931c8c MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 00931c90 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x931c96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931c90u; recomp_jump(c, 0x931c96u); return;
}
__attribute__((noinline)) void fn_00931c96(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00931c96 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 00931c99 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00931c9b MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x931c9fu; recomp_jump(c, 0x931cd8u); return; }  /* 00931c9f JE 0x931cd8 */
    c->eip = 0x931c9fu; recomp_jump(c, 0x931ca1u); return;
}
__attribute__((noinline)) void fn_00931ca1(X86 *RECOMP_CTX c) {
    {   /* 00931ca1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931ca3u; recomp_jump(c, 0x931cc3u); return; }  /* 00931ca3 JE 0x931cc3 */
    c->eip = 0x931ca3u; recomp_jump(c, 0x931ca5u); return;
}
__attribute__((noinline)) void fn_00931ca5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00931ca5 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 00931ca8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931ca9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931cafu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931ca9u; recomp_jump(c, 0x931cafu); return;
}
__attribute__((noinline)) void fn_00931caf(X86 *RECOMP_CTX c) {
    {   /* 00931caf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931cb1u; recomp_jump(c, 0x931cbfu); return; }  /* 00931cb1 JNE 0x931cbf */
    c->eip = 0x931cb1u; recomp_jump(c, 0x931cb3u); return;
}
__attribute__((noinline)) void fn_00931cb3(X86 *RECOMP_CTX c) {
    {   /* 00931cb3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931cb5u; recomp_jump(c, 0x931cbfu); return; }  /* 00931cb5 JE 0x931cbf */
    c->eip = 0x931cb5u; recomp_jump(c, 0x931cb7u); return;
}
__attribute__((noinline)) void fn_00931cb7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00931cb7 MOV EDX,dword ptr [EDI] */
    {   /* 00931cb9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00931cbb MOV ECX,EDI */
    {   /* 00931cbd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x931cbfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931cbdu; recomp_jump(c, 0x931cbfu); return;
}
__attribute__((noinline)) void fn_00931cbf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931cbf MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x931cbfu; recomp_jump(c, 0x931cc3u); return;
}
__attribute__((noinline)) void fn_00931cc3(X86 *RECOMP_CTX c) {
    {   /* 00931cc3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931cc5 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00931cc9 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x931cccu; recomp_jump(c, 0x931cd8u); return; }  /* 00931ccc JE 0x931cd8 */
    c->eip = 0x931cccu; recomp_jump(c, 0x931cceu); return;
}
__attribute__((noinline)) void fn_00931cce(X86 *RECOMP_CTX c) {
    {   /* 00931cce ADD EAX,0x4 */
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
    {   /* 00931cd1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931cd2 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931cd8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931cd2u; recomp_jump(c, 0x931cd8u); return;
}
__attribute__((noinline)) void fn_00931cd8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00931cd8 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00931cdc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931cdd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931cde MOV ECX,ESI */
    {   /* 00931ce0 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x931ce5u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x931ce0u; recomp_jump(c, 0x931ce5u); return;
}
__attribute__((noinline)) void fn_00931ce5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 00931ce5 MOV EAX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 00931ce8 MOV EDI,dword ptr [EAX + 0x4] */
    {   /* 00931ceb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931ced PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931cee MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 00931cf0 MOV dword ptr [ESP + 0x30],EDI */
    {   /* 00931cf4 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x931cf9u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x931cf4u; recomp_jump(c, 0x931cf9u); return;
}
__attribute__((noinline)) void fn_00931cf9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00931cf9 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 00931cfc CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00931cfe MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x931d02u; recomp_jump(c, 0x931d3bu); return; }  /* 00931d02 JE 0x931d3b */
    c->eip = 0x931d02u; recomp_jump(c, 0x931d04u); return;
}
__attribute__((noinline)) void fn_00931d04(X86 *RECOMP_CTX c) {
    {   /* 00931d04 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931d06u; recomp_jump(c, 0x931d26u); return; }  /* 00931d06 JE 0x931d26 */
    c->eip = 0x931d06u; recomp_jump(c, 0x931d08u); return;
}
__attribute__((noinline)) void fn_00931d08(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00931d08 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 00931d0b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931d0c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931d12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931d0cu; recomp_jump(c, 0x931d12u); return;
}
__attribute__((noinline)) void fn_00931d12(X86 *RECOMP_CTX c) {
    {   /* 00931d12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931d14u; recomp_jump(c, 0x931d22u); return; }  /* 00931d14 JNE 0x931d22 */
    c->eip = 0x931d14u; recomp_jump(c, 0x931d16u); return;
}
__attribute__((noinline)) void fn_00931d16(X86 *RECOMP_CTX c) {
    {   /* 00931d16 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931d18u; recomp_jump(c, 0x931d22u); return; }  /* 00931d18 JE 0x931d22 */
    c->eip = 0x931d18u; recomp_jump(c, 0x931d1au); return;
}
__attribute__((noinline)) void fn_00931d1a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00931d1a MOV EDX,dword ptr [EDI] */
    {   /* 00931d1c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00931d1e MOV ECX,EDI */
    {   /* 00931d20 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x931d22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931d20u; recomp_jump(c, 0x931d22u); return;
}
__attribute__((noinline)) void fn_00931d22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931d22 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x931d22u; recomp_jump(c, 0x931d26u); return;
}
__attribute__((noinline)) void fn_00931d26(X86 *RECOMP_CTX c) {
    {   /* 00931d26 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931d28 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00931d2c MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x931d2fu; recomp_jump(c, 0x931d3bu); return; }  /* 00931d2f JE 0x931d3b */
    c->eip = 0x931d2fu; recomp_jump(c, 0x931d31u); return;
}
__attribute__((noinline)) void fn_00931d31(X86 *RECOMP_CTX c) {
    {   /* 00931d31 ADD EAX,0x4 */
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
    {   /* 00931d34 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931d35 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931d3bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931d35u; recomp_jump(c, 0x931d3bu); return;
}
__attribute__((noinline)) void fn_00931d3b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00931d3b MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00931d3f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931d40 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931d41 MOV ECX,ESI */
    {   /* 00931d43 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x931d48u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x931d43u; recomp_jump(c, 0x931d48u); return;
}
__attribute__((noinline)) void fn_00931d48(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00931d48 MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00931d4c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931d4eu; recomp_jump(c, 0x931d8fu); return; }  /* 00931d4e JNE 0x931d8f */
    c->eip = 0x931d4eu; recomp_jump(c, 0x931d50u); return;
}
__attribute__((noinline)) void fn_00931d50(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x60u));  /* 00931d50 MOV EBX,dword ptr [EBP + 0x60] */
    {   /* 00931d53 INC EBX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 00931d54 MOV dword ptr [ESP + 0x30],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[3]));  /* 00931d58 MOV dword ptr [EBP + 0x60],EBX */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00931d5b MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x30u);  /* 00931d5e LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 00931d62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931d63 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00931d64 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00931d67 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00931d6f CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x931d74u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x931d6fu; recomp_jump(c, 0x931d74u); return;
}
__attribute__((noinline)) void fn_00931d74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 00931d74 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 00931d77 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00931d78 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 00931d80 MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x931d83u; recomp_jump(c, 0x931d8cu); return; }  /* 00931d83 JNE 0x931d8c */
    c->eip = 0x931d83u; recomp_jump(c, 0x931d85u); return;
}
__attribute__((noinline)) void fn_00931d85(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00931d85 MOV ECX,EBP */
    {   /* 00931d87 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x931d8cu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x931d87u; recomp_jump(c, 0x931d8cu); return;
}
__attribute__((noinline)) void fn_00931d8c(X86 *RECOMP_CTX c) {
    {   /* 00931d8c INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x931d8cu; recomp_jump(c, 0x931d8fu); return;
}
__attribute__((noinline)) void fn_00931d8f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00931d8f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00931d93 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00931d94 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00931d95 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00931d96 MOV dword ptr FS:[0x0],ECX */
    {   /* 00931d9d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00931d9e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00931da1 RET 0x14 */
}
__attribute__((noinline)) void fn_00931db0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00931db0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00931db6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931db8 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931dbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00931dbe MOV dword ptr FS:[0x0],ESP */
    {   /* 00931dc5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931dc6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb53abcu);  /* 00931dc7 MOV EBP,dword ptr [0xb53abc] */
    {   /* 00931dcd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931dce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 00931dcf MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 00931dd3 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 00931dd6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00931dd7 MOV ESI,ECX */
    {   /* 00931dd9 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x931ddeu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x931dd9u; recomp_jump(c, 0x931ddeu); return;
}
__attribute__((noinline)) void fn_00931dde(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 00931dde MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 00931de1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931de2 MOV ECX,ESI */
    {   /* 00931de4 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x931de9u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x931de4u; recomp_jump(c, 0x931de9u); return;
}
__attribute__((noinline)) void fn_00931de9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 00931de9 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00931dec MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 00931df0 MOV EAX,dword ptr [ESI] */
    {   /* 00931df2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931df3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931df4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931df5 MOV ECX,ESI */
    {   /* 00931df7 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x931dfdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931df7u; recomp_jump(c, 0x931dfdu); return;
}
__attribute__((noinline)) void fn_00931dfd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 00931dfd MOV EDX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 00931e00 MOV EDI,dword ptr [ESP + 0x2c] */
    c->r[3] = rd32(c->r[2]);  /* 00931e04 MOV EBX,dword ptr [EDX] */
    c->r[0] = rd32(c->r[7]);  /* 00931e06 MOV EAX,dword ptr [EDI] */
    {   /* 00931e08 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00931e0a MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 00931e0c MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 00931e10 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x931e16u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931e10u; recomp_jump(c, 0x931e16u); return;
}
__attribute__((noinline)) void fn_00931e16(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 00931e16 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 00931e19 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00931e1b MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x931e1fu; recomp_jump(c, 0x931e58u); return; }  /* 00931e1f JE 0x931e58 */
    c->eip = 0x931e1fu; recomp_jump(c, 0x931e21u); return;
}
__attribute__((noinline)) void fn_00931e21(X86 *RECOMP_CTX c) {
    {   /* 00931e21 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931e23u; recomp_jump(c, 0x931e43u); return; }  /* 00931e23 JE 0x931e43 */
    c->eip = 0x931e23u; recomp_jump(c, 0x931e25u); return;
}
__attribute__((noinline)) void fn_00931e25(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 00931e25 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 00931e28 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931e29 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931e2fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931e29u; recomp_jump(c, 0x931e2fu); return;
}
__attribute__((noinline)) void fn_00931e2f(X86 *RECOMP_CTX c) {
    {   /* 00931e2f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931e31u; recomp_jump(c, 0x931e3fu); return; }  /* 00931e31 JNE 0x931e3f */
    c->eip = 0x931e31u; recomp_jump(c, 0x931e33u); return;
}
__attribute__((noinline)) void fn_00931e33(X86 *RECOMP_CTX c) {
    {   /* 00931e33 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931e35u; recomp_jump(c, 0x931e3fu); return; }  /* 00931e35 JE 0x931e3f */
    c->eip = 0x931e35u; recomp_jump(c, 0x931e37u); return;
}
__attribute__((noinline)) void fn_00931e37(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00931e37 MOV EDX,dword ptr [EBX] */
    {   /* 00931e39 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00931e3b MOV ECX,EBX */
    {   /* 00931e3d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x931e3fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931e3du; recomp_jump(c, 0x931e3fu); return;
}
__attribute__((noinline)) void fn_00931e3f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931e3f MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x931e3fu; recomp_jump(c, 0x931e43u); return;
}
__attribute__((noinline)) void fn_00931e43(X86 *RECOMP_CTX c) {
    {   /* 00931e43 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931e45 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00931e49 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x931e4cu; recomp_jump(c, 0x931e58u); return; }  /* 00931e4c JE 0x931e58 */
    c->eip = 0x931e4cu; recomp_jump(c, 0x931e4eu); return;
}
__attribute__((noinline)) void fn_00931e4e(X86 *RECOMP_CTX c) {
    {   /* 00931e4e ADD EAX,0x4 */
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
    {   /* 00931e51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931e52 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931e58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931e52u; recomp_jump(c, 0x931e58u); return;
}
__attribute__((noinline)) void fn_00931e58(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00931e58 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00931e5c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931e5d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931e5e MOV ECX,ESI */
    {   /* 00931e60 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x931e65u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x931e60u; recomp_jump(c, 0x931e65u); return;
}
__attribute__((noinline)) void fn_00931e65(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 00931e65 MOV EAX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[0] + 0x4u));  /* 00931e68 MOV EBX,dword ptr [EAX + 0x4] */
    {   /* 00931e6b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931e6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931e6e MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00931e70 MOV dword ptr [ESP + 0x30],EBX */
    {   /* 00931e74 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x931e79u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x931e74u; recomp_jump(c, 0x931e79u); return;
}
__attribute__((noinline)) void fn_00931e79(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 00931e79 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 00931e7c CMP EBX,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00931e7e MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x931e82u; recomp_jump(c, 0x931ebbu); return; }  /* 00931e82 JE 0x931ebb */
    c->eip = 0x931e82u; recomp_jump(c, 0x931e84u); return;
}
__attribute__((noinline)) void fn_00931e84(X86 *RECOMP_CTX c) {
    {   /* 00931e84 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931e86u; recomp_jump(c, 0x931ea6u); return; }  /* 00931e86 JE 0x931ea6 */
    c->eip = 0x931e86u; recomp_jump(c, 0x931e88u); return;
}
__attribute__((noinline)) void fn_00931e88(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 00931e88 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 00931e8b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931e8c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931e92u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931e8cu; recomp_jump(c, 0x931e92u); return;
}
__attribute__((noinline)) void fn_00931e92(X86 *RECOMP_CTX c) {
    {   /* 00931e92 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931e94u; recomp_jump(c, 0x931ea2u); return; }  /* 00931e94 JNE 0x931ea2 */
    c->eip = 0x931e94u; recomp_jump(c, 0x931e96u); return;
}
__attribute__((noinline)) void fn_00931e96(X86 *RECOMP_CTX c) {
    {   /* 00931e96 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931e98u; recomp_jump(c, 0x931ea2u); return; }  /* 00931e98 JE 0x931ea2 */
    c->eip = 0x931e98u; recomp_jump(c, 0x931e9au); return;
}
__attribute__((noinline)) void fn_00931e9a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00931e9a MOV EDX,dword ptr [EBX] */
    {   /* 00931e9c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00931e9e MOV ECX,EBX */
    {   /* 00931ea0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x931ea2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931ea0u; recomp_jump(c, 0x931ea2u); return;
}
__attribute__((noinline)) void fn_00931ea2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931ea2 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x931ea2u; recomp_jump(c, 0x931ea6u); return;
}
__attribute__((noinline)) void fn_00931ea6(X86 *RECOMP_CTX c) {
    {   /* 00931ea6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931ea8 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00931eac MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x931eafu; recomp_jump(c, 0x931ebbu); return; }  /* 00931eaf JE 0x931ebb */
    c->eip = 0x931eafu; recomp_jump(c, 0x931eb1u); return;
}
__attribute__((noinline)) void fn_00931eb1(X86 *RECOMP_CTX c) {
    {   /* 00931eb1 ADD EAX,0x4 */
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
    {   /* 00931eb4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931eb5 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931ebbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931eb5u; recomp_jump(c, 0x931ebbu); return;
}
__attribute__((noinline)) void fn_00931ebb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00931ebb MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00931ebf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931ec0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931ec1 MOV ECX,ESI */
    {   /* 00931ec3 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x931ec8u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x931ec3u; recomp_jump(c, 0x931ec8u); return;
}
__attribute__((noinline)) void fn_00931ec8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 00931ec8 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x18u));  /* 00931ecb MOV EDI,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f414u);  /* 00931ece MOV EAX,dword ptr [0xb4f414] */
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 00931ed3 MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 00931ed6 ADD EDI,0x4 */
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
    {   /* 00931ed9 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00931edb MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x931edfu; recomp_jump(c, 0x931f13u); return; }  /* 00931edf JE 0x931f13 */
    c->eip = 0x931edfu; recomp_jump(c, 0x931ee1u); return;
}
__attribute__((noinline)) void fn_00931ee1(X86 *RECOMP_CTX c) {
    {   /* 00931ee1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931ee3u; recomp_jump(c, 0x931f03u); return; }  /* 00931ee3 JE 0x931f03 */
    c->eip = 0x931ee3u; recomp_jump(c, 0x931ee5u); return;
}
__attribute__((noinline)) void fn_00931ee5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 00931ee5 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 00931ee8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931ee9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931eefu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931ee9u; recomp_jump(c, 0x931eefu); return;
}
__attribute__((noinline)) void fn_00931eef(X86 *RECOMP_CTX c) {
    {   /* 00931eef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931ef1u; recomp_jump(c, 0x931effu); return; }  /* 00931ef1 JNE 0x931eff */
    c->eip = 0x931ef1u; recomp_jump(c, 0x931ef3u); return;
}
__attribute__((noinline)) void fn_00931ef3(X86 *RECOMP_CTX c) {
    {   /* 00931ef3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931ef5u; recomp_jump(c, 0x931effu); return; }  /* 00931ef5 JE 0x931eff */
    c->eip = 0x931ef5u; recomp_jump(c, 0x931ef7u); return;
}
__attribute__((noinline)) void fn_00931ef7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 00931ef7 MOV EAX,dword ptr [EBX] */
    {   /* 00931ef9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00931efb MOV ECX,EBX */
    {   /* 00931efd CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x931effu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931efdu; recomp_jump(c, 0x931effu); return;
}
__attribute__((noinline)) void fn_00931eff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00931eff MOV EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x931effu; recomp_jump(c, 0x931f03u); return;
}
__attribute__((noinline)) void fn_00931f03(X86 *RECOMP_CTX c) {
    {   /* 00931f03 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00931f05 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x931f07u; recomp_jump(c, 0x931f13u); return; }  /* 00931f07 JE 0x931f13 */
    c->eip = 0x931f07u; recomp_jump(c, 0x931f09u); return;
}
__attribute__((noinline)) void fn_00931f09(X86 *RECOMP_CTX c) {
    {   /* 00931f09 ADD EAX,0x4 */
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
    {   /* 00931f0c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931f0d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931f13u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931f0du; recomp_jump(c, 0x931f13u); return;
}
__attribute__((noinline)) void fn_00931f13(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 00931f13 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x1cu));  /* 00931f16 MOV EBX,dword ptr [ECX + 0x1c] */
    c->r[0] = rd32(0xb4f3c8u);  /* 00931f19 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 00931f1e MOV EDI,dword ptr [EBX + 0x4] */
    {   /* 00931f21 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 00931f23 MOV ECX,EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 00931f25 MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x931f29u; recomp_jump(c, 0x931f5eu); return; }  /* 00931f29 JE 0x931f5e */
    c->eip = 0x931f29u; recomp_jump(c, 0x931f2bu); return;
}
__attribute__((noinline)) void fn_00931f2b(X86 *RECOMP_CTX c) {
    {   /* 00931f2b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931f2du; recomp_jump(c, 0x931f4du); return; }  /* 00931f2d JE 0x931f4d */
    c->eip = 0x931f2du; recomp_jump(c, 0x931f2fu); return;
}
__attribute__((noinline)) void fn_00931f2f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00931f2f LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00931f32 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931f33 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x931f39u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931f33u; recomp_jump(c, 0x931f39u); return;
}
__attribute__((noinline)) void fn_00931f39(X86 *RECOMP_CTX c) {
    {   /* 00931f39 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931f3bu; recomp_jump(c, 0x931f49u); return; }  /* 00931f3b JNE 0x931f49 */
    c->eip = 0x931f3bu; recomp_jump(c, 0x931f3du); return;
}
__attribute__((noinline)) void fn_00931f3d(X86 *RECOMP_CTX c) {
    {   /* 00931f3d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x931f3fu; recomp_jump(c, 0x931f49u); return; }  /* 00931f3f JE 0x931f49 */
    c->eip = 0x931f3fu; recomp_jump(c, 0x931f41u); return;
}
__attribute__((noinline)) void fn_00931f41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00931f41 MOV EAX,dword ptr [EDI] */
    {   /* 00931f43 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00931f45 MOV ECX,EDI */
    {   /* 00931f47 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x931f49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931f47u; recomp_jump(c, 0x931f49u); return;
}
__attribute__((noinline)) void fn_00931f49(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00931f49 MOV ECX,dword ptr [ESP + 0x28] */
    c->eip = 0x931f49u; recomp_jump(c, 0x931f4du); return;
}
__attribute__((noinline)) void fn_00931f4d(X86 *RECOMP_CTX c) {
    {   /* 00931f4d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 00931f4f MOV dword ptr [EBX + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x931f52u; recomp_jump(c, 0x931f5eu); return; }  /* 00931f52 JE 0x931f5e */
    c->eip = 0x931f52u; recomp_jump(c, 0x931f54u); return;
}
__attribute__((noinline)) void fn_00931f54(X86 *RECOMP_CTX c) {
    {   /* 00931f54 ADD ECX,0x4 */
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
    {   /* 00931f57 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931f58 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x931f5eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931f58u; recomp_jump(c, 0x931f5eu); return;
}
__attribute__((noinline)) void fn_00931f5e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00931f5e MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00931f62 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x931f64u; recomp_jump(c, 0x931fa5u); return; }  /* 00931f64 JNE 0x931fa5 */
    c->eip = 0x931f64u; recomp_jump(c, 0x931f66u); return;
}
__attribute__((noinline)) void fn_00931f66(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x60u));  /* 00931f66 MOV EDI,dword ptr [EBP + 0x60] */
    {   /* 00931f69 INC EDI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 00931f6a MOV dword ptr [ESP + 0x30],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[7]));  /* 00931f6e MOV dword ptr [EBP + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 00931f71 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 00931f74 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 00931f78 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931f79 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00931f7a LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00931f7d MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00931f85 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x931f8au);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x931f85u; recomp_jump(c, 0x931f8au); return;
}
__attribute__((noinline)) void fn_00931f8a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 00931f8a MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 00931f8d DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00931f8e MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 00931f96 MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x931f99u; recomp_jump(c, 0x931fa2u); return; }  /* 00931f99 JNE 0x931fa2 */
    c->eip = 0x931f99u; recomp_jump(c, 0x931f9bu); return;
}
__attribute__((noinline)) void fn_00931f9b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00931f9b MOV ECX,EBP */
    {   /* 00931f9d CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x931fa2u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x931f9du; recomp_jump(c, 0x931fa2u); return;
}
__attribute__((noinline)) void fn_00931fa2(X86 *RECOMP_CTX c) {
    {   /* 00931fa2 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x931fa2u; recomp_jump(c, 0x931fa5u); return;
}
__attribute__((noinline)) void fn_00931fa5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00931fa5 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00931fa9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00931faa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00931fab POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00931fac MOV dword ptr FS:[0x0],ECX */
    {   /* 00931fb3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00931fb4 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00931fb7 RET 0x14 */
}
__attribute__((noinline)) void fn_00931fc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00931fc0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00931fc6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931fc8 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931fcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00931fce MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00931fd2 MOV dword ptr FS:[0x0],ESP */
    {   /* 00931fd9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb53a98u);  /* 00931fda MOV EBX,dword ptr [0xb53a98] */
    {   /* 00931fe0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931fe1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931fe2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 00931fe3 MOV EDI,dword ptr [EAX + 0xc] */
    {   /* 00931fe6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00931fe7 MOV ESI,ECX */
    {   /* 00931fe9 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x931feeu);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x931fe9u; recomp_jump(c, 0x931feeu); return;
}
__attribute__((noinline)) void fn_00931fee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00931fee MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32(c->r[6]);  /* 00931ff2 MOV EDX,dword ptr [ESI] */
    {   /* 00931ff4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931ff6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00931ff7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00931ff8 MOV ECX,ESI */
    {   /* 00931ffa CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x932000u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x931ffau; recomp_jump(c, 0x932000u); return;
}
__attribute__((noinline)) void fn_00932000(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00932000 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32(c->r[1]);  /* 00932003 MOV EDI,dword ptr [ECX] */
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 00932005 MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32(c->r[5]);  /* 00932009 MOV EDX,dword ptr [EBP] */
    {   /* 0093200c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0093200e MOV ECX,EBP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 00932010 MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 00932014 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x93201au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932014u; recomp_jump(c, 0x93201au); return;
}
__attribute__((noinline)) void fn_0093201a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0093201a MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0093201d CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093201f MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x932023u; recomp_jump(c, 0x93205cu); return; }  /* 00932023 JE 0x93205c */
    c->eip = 0x932023u; recomp_jump(c, 0x932025u); return;
}
__attribute__((noinline)) void fn_00932025(X86 *RECOMP_CTX c) {
    {   /* 00932025 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932027u; recomp_jump(c, 0x932047u); return; }  /* 00932027 JE 0x932047 */
    c->eip = 0x932027u; recomp_jump(c, 0x932029u); return;
}
__attribute__((noinline)) void fn_00932029(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00932029 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0093202c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093202d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932033u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93202du; recomp_jump(c, 0x932033u); return;
}
__attribute__((noinline)) void fn_00932033(X86 *RECOMP_CTX c) {
    {   /* 00932033 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932035u; recomp_jump(c, 0x932043u); return; }  /* 00932035 JNE 0x932043 */
    c->eip = 0x932035u; recomp_jump(c, 0x932037u); return;
}
__attribute__((noinline)) void fn_00932037(X86 *RECOMP_CTX c) {
    {   /* 00932037 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932039u; recomp_jump(c, 0x932043u); return; }  /* 00932039 JE 0x932043 */
    c->eip = 0x932039u; recomp_jump(c, 0x93203bu); return;
}
__attribute__((noinline)) void fn_0093203b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0093203b MOV EDX,dword ptr [EDI] */
    {   /* 0093203d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093203f MOV ECX,EDI */
    {   /* 00932041 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932043u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932041u; recomp_jump(c, 0x932043u); return;
}
__attribute__((noinline)) void fn_00932043(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00932043 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x932043u; recomp_jump(c, 0x932047u); return;
}
__attribute__((noinline)) void fn_00932047(X86 *RECOMP_CTX c) {
    {   /* 00932047 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00932049 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0093204d MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x932050u; recomp_jump(c, 0x93205cu); return; }  /* 00932050 JE 0x93205c */
    c->eip = 0x932050u; recomp_jump(c, 0x932052u); return;
}
__attribute__((noinline)) void fn_00932052(X86 *RECOMP_CTX c) {
    {   /* 00932052 ADD EAX,0x4 */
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
    {   /* 00932055 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932056 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93205cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932056u; recomp_jump(c, 0x93205cu); return;
}
__attribute__((noinline)) void fn_0093205c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0093205c MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00932060 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932061 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932062 MOV ECX,ESI */
    {   /* 00932064 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x932069u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932064u; recomp_jump(c, 0x932069u); return;
}
__attribute__((noinline)) void fn_00932069(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 00932069 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 0093206c MOV EDI,dword ptr [EAX + 0x4] */
    {   /* 0093206f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932071 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932072 MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 00932074 MOV dword ptr [ESP + 0x30],EDI */
    {   /* 00932078 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x93207du);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x932078u; recomp_jump(c, 0x93207du); return;
}
__attribute__((noinline)) void fn_0093207d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0093207d MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 00932080 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00932082 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x932086u; recomp_jump(c, 0x9320bfu); return; }  /* 00932086 JE 0x9320bf */
    c->eip = 0x932086u; recomp_jump(c, 0x932088u); return;
}
__attribute__((noinline)) void fn_00932088(X86 *RECOMP_CTX c) {
    {   /* 00932088 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93208au; recomp_jump(c, 0x9320aau); return; }  /* 0093208a JE 0x9320aa */
    c->eip = 0x93208au; recomp_jump(c, 0x93208cu); return;
}
__attribute__((noinline)) void fn_0093208c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0093208c LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0093208f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932090 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932096u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932090u; recomp_jump(c, 0x932096u); return;
}
__attribute__((noinline)) void fn_00932096(X86 *RECOMP_CTX c) {
    {   /* 00932096 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932098u; recomp_jump(c, 0x9320a6u); return; }  /* 00932098 JNE 0x9320a6 */
    c->eip = 0x932098u; recomp_jump(c, 0x93209au); return;
}
__attribute__((noinline)) void fn_0093209a(X86 *RECOMP_CTX c) {
    {   /* 0093209a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93209cu; recomp_jump(c, 0x9320a6u); return; }  /* 0093209c JE 0x9320a6 */
    c->eip = 0x93209cu; recomp_jump(c, 0x93209eu); return;
}
__attribute__((noinline)) void fn_0093209e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0093209e MOV EDX,dword ptr [EDI] */
    {   /* 009320a0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009320a2 MOV ECX,EDI */
    {   /* 009320a4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x9320a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9320a4u; recomp_jump(c, 0x9320a6u); return;
}
__attribute__((noinline)) void fn_009320a6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 009320a6 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x9320a6u; recomp_jump(c, 0x9320aau); return;
}
__attribute__((noinline)) void fn_009320aa(X86 *RECOMP_CTX c) {
    {   /* 009320aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 009320ac MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 009320b0 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x9320b3u; recomp_jump(c, 0x9320bfu); return; }  /* 009320b3 JE 0x9320bf */
    c->eip = 0x9320b3u; recomp_jump(c, 0x9320b5u); return;
}
__attribute__((noinline)) void fn_009320b5(X86 *RECOMP_CTX c) {
    {   /* 009320b5 ADD EAX,0x4 */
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
    {   /* 009320b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009320b9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9320bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9320b9u; recomp_jump(c, 0x9320bfu); return;
}
__attribute__((noinline)) void fn_009320bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 009320bf MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 009320c3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009320c4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009320c5 MOV ECX,ESI */
    {   /* 009320c7 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9320ccu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x9320c7u; recomp_jump(c, 0x9320ccu); return;
}
__attribute__((noinline)) void fn_009320cc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 009320cc MOV AL,byte ptr [ESP + 0x30] */
    {   /* 009320d0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9320d2u; recomp_jump(c, 0x932113u); return; }  /* 009320d2 JNE 0x932113 */
    c->eip = 0x9320d2u; recomp_jump(c, 0x9320d4u); return;
}
__attribute__((noinline)) void fn_009320d4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[3] + 0x60u));  /* 009320d4 MOV EBP,dword ptr [EBX + 0x60] */
    {   /* 009320d7 INC EBP */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 009320d8 MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[5]));  /* 009320dc MOV dword ptr [EBX + 0x60],EBP */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 009320df MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x30u);  /* 009320e2 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 009320e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009320e7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 009320e8 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 009320eb MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 009320f3 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9320f8u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x9320f3u; recomp_jump(c, 0x9320f8u); return;
}
__attribute__((noinline)) void fn_009320f8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 009320f8 MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 009320fb DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 009320fc MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 00932104 MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x932107u; recomp_jump(c, 0x932110u); return; }  /* 00932107 JNE 0x932110 */
    c->eip = 0x932107u; recomp_jump(c, 0x932109u); return;
}
__attribute__((noinline)) void fn_00932109(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00932109 MOV ECX,EBX */
    {   /* 0093210b CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932110u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x93210bu; recomp_jump(c, 0x932110u); return;
}
__attribute__((noinline)) void fn_00932110(X86 *RECOMP_CTX c) {
    {   /* 00932110 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x932110u; recomp_jump(c, 0x932113u); return;
}
__attribute__((noinline)) void fn_00932113(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00932113 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00932117 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932118 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932119 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093211a MOV dword ptr FS:[0x0],ECX */
    {   /* 00932121 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00932122 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00932125 RET 0x14 */
}
__attribute__((noinline)) void fn_00932130(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00932130 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00932136 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932138 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093213d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0093213e MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00932142 MOV dword ptr FS:[0x0],ESP */
    {   /* 00932149 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb53a9cu);  /* 0093214a MOV EBX,dword ptr [0xb53a9c] */
    {   /* 00932150 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932151 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932152 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 00932153 MOV EDI,dword ptr [EAX + 0xc] */
    {   /* 00932156 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00932157 MOV ESI,ECX */
    {   /* 00932159 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93215eu);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x932159u; recomp_jump(c, 0x93215eu); return;
}
__attribute__((noinline)) void fn_0093215e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093215e MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32(c->r[6]);  /* 00932162 MOV EDX,dword ptr [ESI] */
    {   /* 00932164 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932166 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932167 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932168 MOV ECX,ESI */
    {   /* 0093216a CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x932170u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93216au; recomp_jump(c, 0x932170u); return;
}
__attribute__((noinline)) void fn_00932170(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00932170 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32(c->r[1]);  /* 00932173 MOV EBP,dword ptr [ECX] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 00932175 MOV EDI,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32(c->r[7]);  /* 00932179 MOV EDX,dword ptr [EDI] */
    {   /* 0093217b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093217d MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 0093217f MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 00932183 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x932189u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932183u; recomp_jump(c, 0x932189u); return;
}
__attribute__((noinline)) void fn_00932189(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 00932189 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0093218c CMP EBP,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093218e MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x932192u; recomp_jump(c, 0x9321ccu); return; }  /* 00932192 JE 0x9321cc */
    c->eip = 0x932192u; recomp_jump(c, 0x932194u); return;
}
__attribute__((noinline)) void fn_00932194(X86 *RECOMP_CTX c) {
    {   /* 00932194 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932196u; recomp_jump(c, 0x9321b7u); return; }  /* 00932196 JE 0x9321b7 */
    c->eip = 0x932196u; recomp_jump(c, 0x932198u); return;
}
__attribute__((noinline)) void fn_00932198(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 00932198 LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 0093219b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093219c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9321a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93219cu; recomp_jump(c, 0x9321a2u); return;
}
__attribute__((noinline)) void fn_009321a2(X86 *RECOMP_CTX c) {
    {   /* 009321a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9321a4u; recomp_jump(c, 0x9321b3u); return; }  /* 009321a4 JNE 0x9321b3 */
    c->eip = 0x9321a4u; recomp_jump(c, 0x9321a6u); return;
}
__attribute__((noinline)) void fn_009321a6(X86 *RECOMP_CTX c) {
    {   /* 009321a6 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9321a8u; recomp_jump(c, 0x9321b3u); return; }  /* 009321a8 JE 0x9321b3 */
    c->eip = 0x9321a8u; recomp_jump(c, 0x9321aau); return;
}
__attribute__((noinline)) void fn_009321aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 009321aa MOV EDX,dword ptr [EBP] */
    {   /* 009321ad PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 009321af MOV ECX,EBP */
    {   /* 009321b1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x9321b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9321b1u; recomp_jump(c, 0x9321b3u); return;
}
__attribute__((noinline)) void fn_009321b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 009321b3 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x9321b3u; recomp_jump(c, 0x9321b7u); return;
}
__attribute__((noinline)) void fn_009321b7(X86 *RECOMP_CTX c) {
    {   /* 009321b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 009321b9 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 009321bd MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x9321c0u; recomp_jump(c, 0x9321ccu); return; }  /* 009321c0 JE 0x9321cc */
    c->eip = 0x9321c0u; recomp_jump(c, 0x9321c2u); return;
}
__attribute__((noinline)) void fn_009321c2(X86 *RECOMP_CTX c) {
    {   /* 009321c2 ADD EAX,0x4 */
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
    {   /* 009321c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009321c6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9321ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9321c6u; recomp_jump(c, 0x9321ccu); return;
}
__attribute__((noinline)) void fn_009321cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 009321cc MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 009321d0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009321d1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009321d2 MOV ECX,ESI */
    {   /* 009321d4 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9321d9u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x9321d4u; recomp_jump(c, 0x9321d9u); return;
}
__attribute__((noinline)) void fn_009321d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 009321d9 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 009321dc MOV EBP,dword ptr [EAX + 0x4] */
    {   /* 009321df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009321e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009321e2 MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 009321e4 MOV dword ptr [ESP + 0x30],EBP */
    {   /* 009321e8 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x9321edu);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x9321e8u; recomp_jump(c, 0x9321edu); return;
}
__attribute__((noinline)) void fn_009321ed(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 009321ed MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 009321f0 CMP EBP,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 009321f2 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x9321f6u; recomp_jump(c, 0x932230u); return; }  /* 009321f6 JE 0x932230 */
    c->eip = 0x9321f6u; recomp_jump(c, 0x9321f8u); return;
}
__attribute__((noinline)) void fn_009321f8(X86 *RECOMP_CTX c) {
    {   /* 009321f8 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9321fau; recomp_jump(c, 0x93221bu); return; }  /* 009321fa JE 0x93221b */
    c->eip = 0x9321fau; recomp_jump(c, 0x9321fcu); return;
}
__attribute__((noinline)) void fn_009321fc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 009321fc LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 009321ff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932200 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932206u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932200u; recomp_jump(c, 0x932206u); return;
}
__attribute__((noinline)) void fn_00932206(X86 *RECOMP_CTX c) {
    {   /* 00932206 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932208u; recomp_jump(c, 0x932217u); return; }  /* 00932208 JNE 0x932217 */
    c->eip = 0x932208u; recomp_jump(c, 0x93220au); return;
}
__attribute__((noinline)) void fn_0093220a(X86 *RECOMP_CTX c) {
    {   /* 0093220a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93220cu; recomp_jump(c, 0x932217u); return; }  /* 0093220c JE 0x932217 */
    c->eip = 0x93220cu; recomp_jump(c, 0x93220eu); return;
}
__attribute__((noinline)) void fn_0093220e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0093220e MOV EDX,dword ptr [EBP] */
    {   /* 00932211 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00932213 MOV ECX,EBP */
    {   /* 00932215 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932217u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932215u; recomp_jump(c, 0x932217u); return;
}
__attribute__((noinline)) void fn_00932217(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00932217 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x932217u; recomp_jump(c, 0x93221bu); return;
}
__attribute__((noinline)) void fn_0093221b(X86 *RECOMP_CTX c) {
    {   /* 0093221b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0093221d MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00932221 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x932224u; recomp_jump(c, 0x932230u); return; }  /* 00932224 JE 0x932230 */
    c->eip = 0x932224u; recomp_jump(c, 0x932226u); return;
}
__attribute__((noinline)) void fn_00932226(X86 *RECOMP_CTX c) {
    {   /* 00932226 ADD EAX,0x4 */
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
    {   /* 00932229 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093222a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932230u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93222au; recomp_jump(c, 0x932230u); return;
}
__attribute__((noinline)) void fn_00932230(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00932230 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00932234 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932235 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932236 MOV ECX,ESI */
    {   /* 00932238 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x93223du);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932238u; recomp_jump(c, 0x93223du); return;
}
__attribute__((noinline)) void fn_0093223d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 0093223d MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 00932240 MOV EDI,dword ptr [ECX + 0x14] */
    c->r[0] = rd32(0xb4f414u);  /* 00932243 MOV EAX,dword ptr [0xb4f414] */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 00932248 MOV EBP,dword ptr [EDI + 0x4] */
    {   /* 0093224b ADD EDI,0x4 */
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
    {   /* 0093224e CMP EBP,EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00932250 MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x932254u; recomp_jump(c, 0x932289u); return; }  /* 00932254 JE 0x932289 */
    c->eip = 0x932254u; recomp_jump(c, 0x932256u); return;
}
__attribute__((noinline)) void fn_00932256(X86 *RECOMP_CTX c) {
    {   /* 00932256 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932258u; recomp_jump(c, 0x932279u); return; }  /* 00932258 JE 0x932279 */
    c->eip = 0x932258u; recomp_jump(c, 0x93225au); return;
}
__attribute__((noinline)) void fn_0093225a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 0093225a LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 0093225d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093225e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932264u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93225eu; recomp_jump(c, 0x932264u); return;
}
__attribute__((noinline)) void fn_00932264(X86 *RECOMP_CTX c) {
    {   /* 00932264 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932266u; recomp_jump(c, 0x932275u); return; }  /* 00932266 JNE 0x932275 */
    c->eip = 0x932266u; recomp_jump(c, 0x932268u); return;
}
__attribute__((noinline)) void fn_00932268(X86 *RECOMP_CTX c) {
    {   /* 00932268 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93226au; recomp_jump(c, 0x932275u); return; }  /* 0093226a JE 0x932275 */
    c->eip = 0x93226au; recomp_jump(c, 0x93226cu); return;
}
__attribute__((noinline)) void fn_0093226c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0093226c MOV EAX,dword ptr [EBP] */
    {   /* 0093226f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00932271 MOV ECX,EBP */
    {   /* 00932273 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x932275u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932273u; recomp_jump(c, 0x932275u); return;
}
__attribute__((noinline)) void fn_00932275(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00932275 MOV EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x932275u; recomp_jump(c, 0x932279u); return;
}
__attribute__((noinline)) void fn_00932279(X86 *RECOMP_CTX c) {
    {   /* 00932279 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0093227b MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x93227du; recomp_jump(c, 0x932289u); return; }  /* 0093227d JE 0x932289 */
    c->eip = 0x93227du; recomp_jump(c, 0x93227fu); return;
}
__attribute__((noinline)) void fn_0093227f(X86 *RECOMP_CTX c) {
    {   /* 0093227f ADD EAX,0x4 */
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
    {   /* 00932282 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932283 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932289u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932283u; recomp_jump(c, 0x932289u); return;
}
__attribute__((noinline)) void fn_00932289(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00932289 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x18u));  /* 0093228c MOV EBP,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f3c8u);  /* 0093228f MOV EAX,dword ptr [0xb4f3c8] */
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 00932294 MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 00932297 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 00932299 MOV ECX,EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 0093229b MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x93229fu; recomp_jump(c, 0x9322d4u); return; }  /* 0093229f JE 0x9322d4 */
    c->eip = 0x93229fu; recomp_jump(c, 0x9322a1u); return;
}
__attribute__((noinline)) void fn_009322a1(X86 *RECOMP_CTX c) {
    {   /* 009322a1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9322a3u; recomp_jump(c, 0x9322c3u); return; }  /* 009322a3 JE 0x9322c3 */
    c->eip = 0x9322a3u; recomp_jump(c, 0x9322a5u); return;
}
__attribute__((noinline)) void fn_009322a5(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 009322a5 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 009322a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009322a9 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9322afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9322a9u; recomp_jump(c, 0x9322afu); return;
}
__attribute__((noinline)) void fn_009322af(X86 *RECOMP_CTX c) {
    {   /* 009322af TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9322b1u; recomp_jump(c, 0x9322bfu); return; }  /* 009322b1 JNE 0x9322bf */
    c->eip = 0x9322b1u; recomp_jump(c, 0x9322b3u); return;
}
__attribute__((noinline)) void fn_009322b3(X86 *RECOMP_CTX c) {
    {   /* 009322b3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9322b5u; recomp_jump(c, 0x9322bfu); return; }  /* 009322b5 JE 0x9322bf */
    c->eip = 0x9322b5u; recomp_jump(c, 0x9322b7u); return;
}
__attribute__((noinline)) void fn_009322b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 009322b7 MOV EAX,dword ptr [EDI] */
    {   /* 009322b9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009322bb MOV ECX,EDI */
    {   /* 009322bd CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x9322bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9322bdu; recomp_jump(c, 0x9322bfu); return;
}
__attribute__((noinline)) void fn_009322bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 009322bf MOV ECX,dword ptr [ESP + 0x28] */
    c->eip = 0x9322bfu; recomp_jump(c, 0x9322c3u); return;
}
__attribute__((noinline)) void fn_009322c3(X86 *RECOMP_CTX c) {
    {   /* 009322c3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[1]));  /* 009322c5 MOV dword ptr [EBP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x9322c8u; recomp_jump(c, 0x9322d4u); return; }  /* 009322c8 JE 0x9322d4 */
    c->eip = 0x9322c8u; recomp_jump(c, 0x9322cau); return;
}
__attribute__((noinline)) void fn_009322ca(X86 *RECOMP_CTX c) {
    {   /* 009322ca ADD ECX,0x4 */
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
    {   /* 009322cd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009322ce CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9322d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9322ceu; recomp_jump(c, 0x9322d4u); return;
}
__attribute__((noinline)) void fn_009322d4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 009322d4 MOV AL,byte ptr [ESP + 0x30] */
    {   /* 009322d8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9322dau; recomp_jump(c, 0x93231bu); return; }  /* 009322da JNE 0x93231b */
    c->eip = 0x9322dau; recomp_jump(c, 0x9322dcu); return;
}
__attribute__((noinline)) void fn_009322dc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x60u));  /* 009322dc MOV EDI,dword ptr [EBX + 0x60] */
    {   /* 009322df INC EDI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 009322e0 MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[7]));  /* 009322e4 MOV dword ptr [EBX + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 009322e7 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 009322ea LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 009322ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009322ef PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 009322f0 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 009322f3 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 009322fb CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x932300u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x9322fbu; recomp_jump(c, 0x932300u); return;
}
__attribute__((noinline)) void fn_00932300(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 00932300 MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 00932303 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00932304 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 0093230c MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x93230fu; recomp_jump(c, 0x932318u); return; }  /* 0093230f JNE 0x932318 */
    c->eip = 0x93230fu; recomp_jump(c, 0x932311u); return;
}
__attribute__((noinline)) void fn_00932311(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00932311 MOV ECX,EBX */
    {   /* 00932313 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932318u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x932313u; recomp_jump(c, 0x932318u); return;
}
__attribute__((noinline)) void fn_00932318(X86 *RECOMP_CTX c) {
    {   /* 00932318 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x932318u; recomp_jump(c, 0x93231bu); return;
}
__attribute__((noinline)) void fn_0093231b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093231b MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0093231f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932320 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932321 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00932322 MOV dword ptr FS:[0x0],ECX */
    {   /* 00932329 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093232a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0093232d RET 0x14 */
}
__attribute__((noinline)) void fn_00932330(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00932330 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00932336 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932338 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093233d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0093233e MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00932342 MOV dword ptr FS:[0x0],ESP */
    {   /* 00932349 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb53aa0u);  /* 0093234a MOV EBX,dword ptr [0xb53aa0] */
    {   /* 00932350 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932351 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932352 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 00932353 MOV EDI,dword ptr [EAX + 0xc] */
    {   /* 00932356 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00932357 MOV ESI,ECX */
    {   /* 00932359 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93235eu);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x932359u; recomp_jump(c, 0x93235eu); return;
}
__attribute__((noinline)) void fn_0093235e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093235e MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32(c->r[6]);  /* 00932362 MOV EDX,dword ptr [ESI] */
    {   /* 00932364 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932366 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932367 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932368 MOV ECX,ESI */
    {   /* 0093236a CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x932370u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93236au; recomp_jump(c, 0x932370u); return;
}
__attribute__((noinline)) void fn_00932370(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00932370 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32(c->r[1]);  /* 00932373 MOV EDI,dword ptr [ECX] */
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 00932375 MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32(c->r[5]);  /* 00932379 MOV EDX,dword ptr [EBP] */
    {   /* 0093237c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0093237e MOV ECX,EBP */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 00932380 MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 00932384 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x93238au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932384u; recomp_jump(c, 0x93238au); return;
}
__attribute__((noinline)) void fn_0093238a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0093238a MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0093238d CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093238f MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x932393u; recomp_jump(c, 0x9323ccu); return; }  /* 00932393 JE 0x9323cc */
    c->eip = 0x932393u; recomp_jump(c, 0x932395u); return;
}
__attribute__((noinline)) void fn_00932395(X86 *RECOMP_CTX c) {
    {   /* 00932395 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932397u; recomp_jump(c, 0x9323b7u); return; }  /* 00932397 JE 0x9323b7 */
    c->eip = 0x932397u; recomp_jump(c, 0x932399u); return;
}
__attribute__((noinline)) void fn_00932399(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00932399 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0093239c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093239d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9323a3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93239du; recomp_jump(c, 0x9323a3u); return;
}
__attribute__((noinline)) void fn_009323a3(X86 *RECOMP_CTX c) {
    {   /* 009323a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9323a5u; recomp_jump(c, 0x9323b3u); return; }  /* 009323a5 JNE 0x9323b3 */
    c->eip = 0x9323a5u; recomp_jump(c, 0x9323a7u); return;
}
__attribute__((noinline)) void fn_009323a7(X86 *RECOMP_CTX c) {
    {   /* 009323a7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9323a9u; recomp_jump(c, 0x9323b3u); return; }  /* 009323a9 JE 0x9323b3 */
    c->eip = 0x9323a9u; recomp_jump(c, 0x9323abu); return;
}
__attribute__((noinline)) void fn_009323ab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 009323ab MOV EDX,dword ptr [EDI] */
    {   /* 009323ad PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009323af MOV ECX,EDI */
    {   /* 009323b1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x9323b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9323b1u; recomp_jump(c, 0x9323b3u); return;
}
__attribute__((noinline)) void fn_009323b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 009323b3 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x9323b3u; recomp_jump(c, 0x9323b7u); return;
}
__attribute__((noinline)) void fn_009323b7(X86 *RECOMP_CTX c) {
    {   /* 009323b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 009323b9 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 009323bd MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x9323c0u; recomp_jump(c, 0x9323ccu); return; }  /* 009323c0 JE 0x9323cc */
    c->eip = 0x9323c0u; recomp_jump(c, 0x9323c2u); return;
}
__attribute__((noinline)) void fn_009323c2(X86 *RECOMP_CTX c) {
    {   /* 009323c2 ADD EAX,0x4 */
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
    {   /* 009323c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009323c6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9323ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9323c6u; recomp_jump(c, 0x9323ccu); return;
}
__attribute__((noinline)) void fn_009323cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 009323cc MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 009323d0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009323d1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009323d2 MOV ECX,ESI */
    {   /* 009323d4 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9323d9u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x9323d4u; recomp_jump(c, 0x9323d9u); return;
}
__attribute__((noinline)) void fn_009323d9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 009323d9 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 009323dc MOV EDI,dword ptr [EAX + 0x4] */
    {   /* 009323df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009323e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009323e2 MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 009323e4 MOV dword ptr [ESP + 0x30],EDI */
    {   /* 009323e8 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x9323edu);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x9323e8u; recomp_jump(c, 0x9323edu); return;
}
__attribute__((noinline)) void fn_009323ed(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 009323ed MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 009323f0 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 009323f2 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x9323f6u; recomp_jump(c, 0x93242fu); return; }  /* 009323f6 JE 0x93242f */
    c->eip = 0x9323f6u; recomp_jump(c, 0x9323f8u); return;
}
__attribute__((noinline)) void fn_009323f8(X86 *RECOMP_CTX c) {
    {   /* 009323f8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9323fau; recomp_jump(c, 0x93241au); return; }  /* 009323fa JE 0x93241a */
    c->eip = 0x9323fau; recomp_jump(c, 0x9323fcu); return;
}
__attribute__((noinline)) void fn_009323fc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 009323fc LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 009323ff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932400 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932406u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932400u; recomp_jump(c, 0x932406u); return;
}
__attribute__((noinline)) void fn_00932406(X86 *RECOMP_CTX c) {
    {   /* 00932406 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932408u; recomp_jump(c, 0x932416u); return; }  /* 00932408 JNE 0x932416 */
    c->eip = 0x932408u; recomp_jump(c, 0x93240au); return;
}
__attribute__((noinline)) void fn_0093240a(X86 *RECOMP_CTX c) {
    {   /* 0093240a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93240cu; recomp_jump(c, 0x932416u); return; }  /* 0093240c JE 0x932416 */
    c->eip = 0x93240cu; recomp_jump(c, 0x93240eu); return;
}
__attribute__((noinline)) void fn_0093240e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0093240e MOV EDX,dword ptr [EDI] */
    {   /* 00932410 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00932412 MOV ECX,EDI */
    {   /* 00932414 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932416u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932414u; recomp_jump(c, 0x932416u); return;
}
__attribute__((noinline)) void fn_00932416(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00932416 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x932416u; recomp_jump(c, 0x93241au); return;
}
__attribute__((noinline)) void fn_0093241a(X86 *RECOMP_CTX c) {
    {   /* 0093241a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0093241c MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00932420 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x932423u; recomp_jump(c, 0x93242fu); return; }  /* 00932423 JE 0x93242f */
    c->eip = 0x932423u; recomp_jump(c, 0x932425u); return;
}
__attribute__((noinline)) void fn_00932425(X86 *RECOMP_CTX c) {
    {   /* 00932425 ADD EAX,0x4 */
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
    {   /* 00932428 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932429 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93242fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932429u; recomp_jump(c, 0x93242fu); return;
}
__attribute__((noinline)) void fn_0093242f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0093242f MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00932433 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932434 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932435 MOV ECX,ESI */
    {   /* 00932437 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x93243cu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932437u; recomp_jump(c, 0x93243cu); return;
}
__attribute__((noinline)) void fn_0093243c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 0093243c MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00932440 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932442u; recomp_jump(c, 0x932483u); return; }  /* 00932442 JNE 0x932483 */
    c->eip = 0x932442u; recomp_jump(c, 0x932444u); return;
}
__attribute__((noinline)) void fn_00932444(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[3] + 0x60u));  /* 00932444 MOV EBP,dword ptr [EBX + 0x60] */
    {   /* 00932447 INC EBP */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00932448 MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[5]));  /* 0093244c MOV dword ptr [EBX + 0x60],EBP */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0093244f MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x30u);  /* 00932452 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 00932456 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932457 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00932458 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0093245b MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00932463 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x932468u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x932463u; recomp_jump(c, 0x932468u); return;
}
__attribute__((noinline)) void fn_00932468(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 00932468 MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 0093246b DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0093246c MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 00932474 MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x932477u; recomp_jump(c, 0x932480u); return; }  /* 00932477 JNE 0x932480 */
    c->eip = 0x932477u; recomp_jump(c, 0x932479u); return;
}
__attribute__((noinline)) void fn_00932479(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00932479 MOV ECX,EBX */
    {   /* 0093247b CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932480u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x93247bu; recomp_jump(c, 0x932480u); return;
}
__attribute__((noinline)) void fn_00932480(X86 *RECOMP_CTX c) {
    {   /* 00932480 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x932480u; recomp_jump(c, 0x932483u); return;
}
__attribute__((noinline)) void fn_00932483(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00932483 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00932487 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932488 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932489 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093248a MOV dword ptr FS:[0x0],ECX */
    {   /* 00932491 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00932492 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00932495 RET 0x14 */
}
__attribute__((noinline)) void fn_009324a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 009324a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 009324a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009324a8 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009324ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 009324ae MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 009324b2 MOV dword ptr FS:[0x0],ESP */
    {   /* 009324b9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb53aa4u);  /* 009324ba MOV EBX,dword ptr [0xb53aa4] */
    {   /* 009324c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009324c1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009324c2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 009324c3 MOV EDI,dword ptr [EAX + 0xc] */
    {   /* 009324c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 009324c7 MOV ESI,ECX */
    {   /* 009324c9 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9324ceu);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x9324c9u; recomp_jump(c, 0x9324ceu); return;
}
__attribute__((noinline)) void fn_009324ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 009324ce MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32(c->r[6]);  /* 009324d2 MOV EDX,dword ptr [ESI] */
    {   /* 009324d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009324d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009324d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009324d8 MOV ECX,ESI */
    {   /* 009324da CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x9324e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9324dau; recomp_jump(c, 0x9324e0u); return;
}
__attribute__((noinline)) void fn_009324e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 009324e0 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32(c->r[1]);  /* 009324e3 MOV EBP,dword ptr [ECX] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 009324e5 MOV EDI,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32(c->r[7]);  /* 009324e9 MOV EDX,dword ptr [EDI] */
    {   /* 009324eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009324ed MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[5]));  /* 009324ef MOV dword ptr [ESP + 0x2c],EBP */
    {   /* 009324f3 CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x9324f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9324f3u; recomp_jump(c, 0x9324f9u); return;
}
__attribute__((noinline)) void fn_009324f9(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 009324f9 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 009324fc CMP EBP,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 009324fe MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x932502u; recomp_jump(c, 0x93253cu); return; }  /* 00932502 JE 0x93253c */
    c->eip = 0x932502u; recomp_jump(c, 0x932504u); return;
}
__attribute__((noinline)) void fn_00932504(X86 *RECOMP_CTX c) {
    {   /* 00932504 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932506u; recomp_jump(c, 0x932527u); return; }  /* 00932506 JE 0x932527 */
    c->eip = 0x932506u; recomp_jump(c, 0x932508u); return;
}
__attribute__((noinline)) void fn_00932508(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 00932508 LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 0093250b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093250c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932512u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93250cu; recomp_jump(c, 0x932512u); return;
}
__attribute__((noinline)) void fn_00932512(X86 *RECOMP_CTX c) {
    {   /* 00932512 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932514u; recomp_jump(c, 0x932523u); return; }  /* 00932514 JNE 0x932523 */
    c->eip = 0x932514u; recomp_jump(c, 0x932516u); return;
}
__attribute__((noinline)) void fn_00932516(X86 *RECOMP_CTX c) {
    {   /* 00932516 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932518u; recomp_jump(c, 0x932523u); return; }  /* 00932518 JE 0x932523 */
    c->eip = 0x932518u; recomp_jump(c, 0x93251au); return;
}
__attribute__((noinline)) void fn_0093251a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0093251a MOV EDX,dword ptr [EBP] */
    {   /* 0093251d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0093251f MOV ECX,EBP */
    {   /* 00932521 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932523u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932521u; recomp_jump(c, 0x932523u); return;
}
__attribute__((noinline)) void fn_00932523(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00932523 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x932523u; recomp_jump(c, 0x932527u); return;
}
__attribute__((noinline)) void fn_00932527(X86 *RECOMP_CTX c) {
    {   /* 00932527 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00932529 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0093252d MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x932530u; recomp_jump(c, 0x93253cu); return; }  /* 00932530 JE 0x93253c */
    c->eip = 0x932530u; recomp_jump(c, 0x932532u); return;
}
__attribute__((noinline)) void fn_00932532(X86 *RECOMP_CTX c) {
    {   /* 00932532 ADD EAX,0x4 */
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
    {   /* 00932535 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932536 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93253cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932536u; recomp_jump(c, 0x93253cu); return;
}
__attribute__((noinline)) void fn_0093253c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0093253c MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00932540 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932541 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932542 MOV ECX,ESI */
    {   /* 00932544 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x932549u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932544u; recomp_jump(c, 0x932549u); return;
}
__attribute__((noinline)) void fn_00932549(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 00932549 MOV EAX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 0093254c MOV EBP,dword ptr [EAX + 0x4] */
    {   /* 0093254f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932551 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932552 MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 00932554 MOV dword ptr [ESP + 0x30],EBP */
    {   /* 00932558 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x93255du);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x932558u; recomp_jump(c, 0x93255du); return;
}
__attribute__((noinline)) void fn_0093255d(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0093255d MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 00932560 CMP EBP,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00932562 MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x932566u; recomp_jump(c, 0x9325a0u); return; }  /* 00932566 JE 0x9325a0 */
    c->eip = 0x932566u; recomp_jump(c, 0x932568u); return;
}
__attribute__((noinline)) void fn_00932568(X86 *RECOMP_CTX c) {
    {   /* 00932568 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93256au; recomp_jump(c, 0x93258bu); return; }  /* 0093256a JE 0x93258b */
    c->eip = 0x93256au; recomp_jump(c, 0x93256cu); return;
}
__attribute__((noinline)) void fn_0093256c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 0093256c LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 0093256f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932570 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932576u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932570u; recomp_jump(c, 0x932576u); return;
}
__attribute__((noinline)) void fn_00932576(X86 *RECOMP_CTX c) {
    {   /* 00932576 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932578u; recomp_jump(c, 0x932587u); return; }  /* 00932578 JNE 0x932587 */
    c->eip = 0x932578u; recomp_jump(c, 0x93257au); return;
}
__attribute__((noinline)) void fn_0093257a(X86 *RECOMP_CTX c) {
    {   /* 0093257a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93257cu; recomp_jump(c, 0x932587u); return; }  /* 0093257c JE 0x932587 */
    c->eip = 0x93257cu; recomp_jump(c, 0x93257eu); return;
}
__attribute__((noinline)) void fn_0093257e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0093257e MOV EDX,dword ptr [EBP] */
    {   /* 00932581 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00932583 MOV ECX,EBP */
    {   /* 00932585 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932587u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932585u; recomp_jump(c, 0x932587u); return;
}
__attribute__((noinline)) void fn_00932587(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00932587 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x932587u; recomp_jump(c, 0x93258bu); return;
}
__attribute__((noinline)) void fn_0093258b(X86 *RECOMP_CTX c) {
    {   /* 0093258b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0093258d MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00932591 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x932594u; recomp_jump(c, 0x9325a0u); return; }  /* 00932594 JE 0x9325a0 */
    c->eip = 0x932594u; recomp_jump(c, 0x932596u); return;
}
__attribute__((noinline)) void fn_00932596(X86 *RECOMP_CTX c) {
    {   /* 00932596 ADD EAX,0x4 */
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
    {   /* 00932599 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093259a CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9325a0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93259au; recomp_jump(c, 0x9325a0u); return;
}
__attribute__((noinline)) void fn_009325a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 009325a0 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 009325a4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009325a5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009325a6 MOV ECX,ESI */
    {   /* 009325a8 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9325adu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x9325a8u; recomp_jump(c, 0x9325adu); return;
}
__attribute__((noinline)) void fn_009325ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 009325ad MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 009325b0 MOV EDI,dword ptr [ECX + 0x14] */
    c->r[0] = rd32(0xb4f414u);  /* 009325b3 MOV EAX,dword ptr [0xb4f414] */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 009325b8 MOV EBP,dword ptr [EDI + 0x4] */
    {   /* 009325bb ADD EDI,0x4 */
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
    {   /* 009325be CMP EBP,EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 009325c0 MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x9325c4u; recomp_jump(c, 0x9325f9u); return; }  /* 009325c4 JE 0x9325f9 */
    c->eip = 0x9325c4u; recomp_jump(c, 0x9325c6u); return;
}
__attribute__((noinline)) void fn_009325c6(X86 *RECOMP_CTX c) {
    {   /* 009325c6 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9325c8u; recomp_jump(c, 0x9325e9u); return; }  /* 009325c8 JE 0x9325e9 */
    c->eip = 0x9325c8u; recomp_jump(c, 0x9325cau); return;
}
__attribute__((noinline)) void fn_009325ca(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 009325ca LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 009325cd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009325ce CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9325d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9325ceu; recomp_jump(c, 0x9325d4u); return;
}
__attribute__((noinline)) void fn_009325d4(X86 *RECOMP_CTX c) {
    {   /* 009325d4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9325d6u; recomp_jump(c, 0x9325e5u); return; }  /* 009325d6 JNE 0x9325e5 */
    c->eip = 0x9325d6u; recomp_jump(c, 0x9325d8u); return;
}
__attribute__((noinline)) void fn_009325d8(X86 *RECOMP_CTX c) {
    {   /* 009325d8 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9325dau; recomp_jump(c, 0x9325e5u); return; }  /* 009325da JE 0x9325e5 */
    c->eip = 0x9325dau; recomp_jump(c, 0x9325dcu); return;
}
__attribute__((noinline)) void fn_009325dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 009325dc MOV EAX,dword ptr [EBP] */
    {   /* 009325df PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 009325e1 MOV ECX,EBP */
    {   /* 009325e3 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x9325e5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9325e3u; recomp_jump(c, 0x9325e5u); return;
}
__attribute__((noinline)) void fn_009325e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 009325e5 MOV EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x9325e5u; recomp_jump(c, 0x9325e9u); return;
}
__attribute__((noinline)) void fn_009325e9(X86 *RECOMP_CTX c) {
    {   /* 009325e9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 009325eb MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x9325edu; recomp_jump(c, 0x9325f9u); return; }  /* 009325ed JE 0x9325f9 */
    c->eip = 0x9325edu; recomp_jump(c, 0x9325efu); return;
}
__attribute__((noinline)) void fn_009325ef(X86 *RECOMP_CTX c) {
    {   /* 009325ef ADD EAX,0x4 */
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
    {   /* 009325f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009325f3 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9325f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9325f3u; recomp_jump(c, 0x9325f9u); return;
}
__attribute__((noinline)) void fn_009325f9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 009325f9 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x18u));  /* 009325fc MOV EBP,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f3c8u);  /* 009325ff MOV EAX,dword ptr [0xb4f3c8] */
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 00932604 MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 00932607 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 00932609 MOV ECX,EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 0093260b MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x93260fu; recomp_jump(c, 0x932644u); return; }  /* 0093260f JE 0x932644 */
    c->eip = 0x93260fu; recomp_jump(c, 0x932611u); return;
}
__attribute__((noinline)) void fn_00932611(X86 *RECOMP_CTX c) {
    {   /* 00932611 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932613u; recomp_jump(c, 0x932633u); return; }  /* 00932613 JE 0x932633 */
    c->eip = 0x932613u; recomp_jump(c, 0x932615u); return;
}
__attribute__((noinline)) void fn_00932615(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00932615 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00932618 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932619 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93261fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932619u; recomp_jump(c, 0x93261fu); return;
}
__attribute__((noinline)) void fn_0093261f(X86 *RECOMP_CTX c) {
    {   /* 0093261f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932621u; recomp_jump(c, 0x93262fu); return; }  /* 00932621 JNE 0x93262f */
    c->eip = 0x932621u; recomp_jump(c, 0x932623u); return;
}
__attribute__((noinline)) void fn_00932623(X86 *RECOMP_CTX c) {
    {   /* 00932623 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932625u; recomp_jump(c, 0x93262fu); return; }  /* 00932625 JE 0x93262f */
    c->eip = 0x932625u; recomp_jump(c, 0x932627u); return;
}
__attribute__((noinline)) void fn_00932627(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00932627 MOV EAX,dword ptr [EDI] */
    {   /* 00932629 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093262b MOV ECX,EDI */
    {   /* 0093262d CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x93262fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93262du; recomp_jump(c, 0x93262fu); return;
}
__attribute__((noinline)) void fn_0093262f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0093262f MOV ECX,dword ptr [ESP + 0x28] */
    c->eip = 0x93262fu; recomp_jump(c, 0x932633u); return;
}
__attribute__((noinline)) void fn_00932633(X86 *RECOMP_CTX c) {
    {   /* 00932633 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[1]));  /* 00932635 MOV dword ptr [EBP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x932638u; recomp_jump(c, 0x932644u); return; }  /* 00932638 JE 0x932644 */
    c->eip = 0x932638u; recomp_jump(c, 0x93263au); return;
}
__attribute__((noinline)) void fn_0093263a(X86 *RECOMP_CTX c) {
    {   /* 0093263a ADD ECX,0x4 */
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
    {   /* 0093263d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093263e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932644u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93263eu; recomp_jump(c, 0x932644u); return;
}
__attribute__((noinline)) void fn_00932644(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00932644 MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00932648 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93264au; recomp_jump(c, 0x93268bu); return; }  /* 0093264a JNE 0x93268b */
    c->eip = 0x93264au; recomp_jump(c, 0x93264cu); return;
}
__attribute__((noinline)) void fn_0093264c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x60u));  /* 0093264c MOV EDI,dword ptr [EBX + 0x60] */
    {   /* 0093264f INC EDI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00932650 MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[7]));  /* 00932654 MOV dword ptr [EBX + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 00932657 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 0093265a LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 0093265e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093265f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00932660 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00932663 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 0093266b CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x932670u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x93266bu; recomp_jump(c, 0x932670u); return;
}
__attribute__((noinline)) void fn_00932670(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 00932670 MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 00932673 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00932674 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 0093267c MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x93267fu; recomp_jump(c, 0x932688u); return; }  /* 0093267f JNE 0x932688 */
    c->eip = 0x93267fu; recomp_jump(c, 0x932681u); return;
}
__attribute__((noinline)) void fn_00932681(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00932681 MOV ECX,EBX */
    {   /* 00932683 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932688u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x932683u; recomp_jump(c, 0x932688u); return;
}
__attribute__((noinline)) void fn_00932688(X86 *RECOMP_CTX c) {
    {   /* 00932688 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x932688u; recomp_jump(c, 0x93268bu); return;
}
__attribute__((noinline)) void fn_0093268b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093268b MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0093268f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932690 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932691 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00932692 MOV dword ptr FS:[0x0],ECX */
    {   /* 00932699 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093269a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0093269d RET 0x14 */
}
__attribute__((noinline)) void fn_009326a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 009326a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 009326a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009326a8 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009326ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 009326ae MOV dword ptr FS:[0x0],ESP */
    {   /* 009326b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009326b6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb53ac0u);  /* 009326b7 MOV EBP,dword ptr [0xb53ac0] */
    {   /* 009326bd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009326be PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 009326bf MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 009326c3 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 009326c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 009326c7 MOV ESI,ECX */
    {   /* 009326c9 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9326ceu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x9326c9u; recomp_jump(c, 0x9326ceu); return;
}
__attribute__((noinline)) void fn_009326ce(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 009326ce MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 009326d1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009326d2 MOV ECX,ESI */
    {   /* 009326d4 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9326d9u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x9326d4u; recomp_jump(c, 0x9326d9u); return;
}
__attribute__((noinline)) void fn_009326d9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 009326d9 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 009326dc MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 009326e0 MOV EAX,dword ptr [ESI] */
    {   /* 009326e2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009326e3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009326e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009326e5 MOV ECX,ESI */
    {   /* 009326e7 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x9326edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9326e7u; recomp_jump(c, 0x9326edu); return;
}
__attribute__((noinline)) void fn_009326ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 009326ed MOV EDX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 009326f0 MOV EBX,dword ptr [ESP + 0x2c] */
    c->r[7] = rd32(c->r[2]);  /* 009326f4 MOV EDI,dword ptr [EDX] */
    c->r[0] = rd32(c->r[3]);  /* 009326f6 MOV EAX,dword ptr [EBX] */
    {   /* 009326f8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 009326fa MOV ECX,EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 009326fc MOV dword ptr [ESP + 0x2c],EDI */
    {   /* 00932700 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x932706u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932700u; recomp_jump(c, 0x932706u); return;
}
__attribute__((noinline)) void fn_00932706(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00932706 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 00932709 CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093270b MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x93270fu; recomp_jump(c, 0x932748u); return; }  /* 0093270f JE 0x932748 */
    c->eip = 0x93270fu; recomp_jump(c, 0x932711u); return;
}
__attribute__((noinline)) void fn_00932711(X86 *RECOMP_CTX c) {
    {   /* 00932711 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932713u; recomp_jump(c, 0x932733u); return; }  /* 00932713 JE 0x932733 */
    c->eip = 0x932713u; recomp_jump(c, 0x932715u); return;
}
__attribute__((noinline)) void fn_00932715(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00932715 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 00932718 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932719 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93271fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932719u; recomp_jump(c, 0x93271fu); return;
}
__attribute__((noinline)) void fn_0093271f(X86 *RECOMP_CTX c) {
    {   /* 0093271f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932721u; recomp_jump(c, 0x93272fu); return; }  /* 00932721 JNE 0x93272f */
    c->eip = 0x932721u; recomp_jump(c, 0x932723u); return;
}
__attribute__((noinline)) void fn_00932723(X86 *RECOMP_CTX c) {
    {   /* 00932723 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932725u; recomp_jump(c, 0x93272fu); return; }  /* 00932725 JE 0x93272f */
    c->eip = 0x932725u; recomp_jump(c, 0x932727u); return;
}
__attribute__((noinline)) void fn_00932727(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00932727 MOV EDX,dword ptr [EDI] */
    {   /* 00932729 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093272b MOV ECX,EDI */
    {   /* 0093272d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x93272fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93272du; recomp_jump(c, 0x93272fu); return;
}
__attribute__((noinline)) void fn_0093272f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093272f MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x93272fu; recomp_jump(c, 0x932733u); return;
}
__attribute__((noinline)) void fn_00932733(X86 *RECOMP_CTX c) {
    {   /* 00932733 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00932735 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00932739 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x93273cu; recomp_jump(c, 0x932748u); return; }  /* 0093273c JE 0x932748 */
    c->eip = 0x93273cu; recomp_jump(c, 0x93273eu); return;
}
__attribute__((noinline)) void fn_0093273e(X86 *RECOMP_CTX c) {
    {   /* 0093273e ADD EAX,0x4 */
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
    {   /* 00932741 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932742 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932748u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932742u; recomp_jump(c, 0x932748u); return;
}
__attribute__((noinline)) void fn_00932748(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00932748 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0093274c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093274d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093274e MOV ECX,ESI */
    {   /* 00932750 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x932755u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932750u; recomp_jump(c, 0x932755u); return;
}
__attribute__((noinline)) void fn_00932755(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 00932755 MOV EAX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 00932758 MOV EDI,dword ptr [EAX + 0x4] */
    {   /* 0093275b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093275d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093275e MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 00932760 MOV dword ptr [ESP + 0x30],EDI */
    {   /* 00932764 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x932769u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x932764u; recomp_jump(c, 0x932769u); return;
}
__attribute__((noinline)) void fn_00932769(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00932769 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0093276c CMP EDI,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093276e MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x932772u; recomp_jump(c, 0x9327abu); return; }  /* 00932772 JE 0x9327ab */
    c->eip = 0x932772u; recomp_jump(c, 0x932774u); return;
}
__attribute__((noinline)) void fn_00932774(X86 *RECOMP_CTX c) {
    {   /* 00932774 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932776u; recomp_jump(c, 0x932796u); return; }  /* 00932776 JE 0x932796 */
    c->eip = 0x932776u; recomp_jump(c, 0x932778u); return;
}
__attribute__((noinline)) void fn_00932778(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00932778 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0093277b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093277c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932782u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93277cu; recomp_jump(c, 0x932782u); return;
}
__attribute__((noinline)) void fn_00932782(X86 *RECOMP_CTX c) {
    {   /* 00932782 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932784u; recomp_jump(c, 0x932792u); return; }  /* 00932784 JNE 0x932792 */
    c->eip = 0x932784u; recomp_jump(c, 0x932786u); return;
}
__attribute__((noinline)) void fn_00932786(X86 *RECOMP_CTX c) {
    {   /* 00932786 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932788u; recomp_jump(c, 0x932792u); return; }  /* 00932788 JE 0x932792 */
    c->eip = 0x932788u; recomp_jump(c, 0x93278au); return;
}
__attribute__((noinline)) void fn_0093278a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0093278a MOV EDX,dword ptr [EDI] */
    {   /* 0093278c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093278e MOV ECX,EDI */
    {   /* 00932790 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932792u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932790u; recomp_jump(c, 0x932792u); return;
}
__attribute__((noinline)) void fn_00932792(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00932792 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x932792u; recomp_jump(c, 0x932796u); return;
}
__attribute__((noinline)) void fn_00932796(X86 *RECOMP_CTX c) {
    {   /* 00932796 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00932798 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0093279c MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x93279fu; recomp_jump(c, 0x9327abu); return; }  /* 0093279f JE 0x9327ab */
    c->eip = 0x93279fu; recomp_jump(c, 0x9327a1u); return;
}
__attribute__((noinline)) void fn_009327a1(X86 *RECOMP_CTX c) {
    {   /* 009327a1 ADD EAX,0x4 */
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
    {   /* 009327a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009327a5 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9327abu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9327a5u; recomp_jump(c, 0x9327abu); return;
}
__attribute__((noinline)) void fn_009327ab(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 009327ab MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 009327af PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009327b0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009327b1 MOV ECX,ESI */
    {   /* 009327b3 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9327b8u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x9327b3u; recomp_jump(c, 0x9327b8u); return;
}
__attribute__((noinline)) void fn_009327b8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 009327b8 MOV AL,byte ptr [ESP + 0x30] */
    {   /* 009327bc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9327beu; recomp_jump(c, 0x9327ffu); return; }  /* 009327be JNE 0x9327ff */
    c->eip = 0x9327beu; recomp_jump(c, 0x9327c0u); return;
}
__attribute__((noinline)) void fn_009327c0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x60u));  /* 009327c0 MOV EBX,dword ptr [EBP + 0x60] */
    {   /* 009327c3 INC EBX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 009327c4 MOV dword ptr [ESP + 0x30],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[3]));  /* 009327c8 MOV dword ptr [EBP + 0x60],EBX */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 009327cb MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x30u);  /* 009327ce LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 009327d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009327d3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 009327d4 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 009327d7 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 009327df CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9327e4u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x9327dfu; recomp_jump(c, 0x9327e4u); return;
}
__attribute__((noinline)) void fn_009327e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 009327e4 MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 009327e7 DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 009327e8 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 009327f0 MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x9327f3u; recomp_jump(c, 0x9327fcu); return; }  /* 009327f3 JNE 0x9327fc */
    c->eip = 0x9327f3u; recomp_jump(c, 0x9327f5u); return;
}
__attribute__((noinline)) void fn_009327f5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 009327f5 MOV ECX,EBP */
    {   /* 009327f7 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x9327fcu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x9327f7u; recomp_jump(c, 0x9327fcu); return;
}
__attribute__((noinline)) void fn_009327fc(X86 *RECOMP_CTX c) {
    {   /* 009327fc INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x9327fcu; recomp_jump(c, 0x9327ffu); return;
}
__attribute__((noinline)) void fn_009327ff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009327ff MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00932803 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932804 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932805 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00932806 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093280d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093280e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00932811 RET 0x14 */
}
__attribute__((noinline)) void fn_00932820(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00932820 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00932826 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932828 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093282d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093282e MOV dword ptr FS:[0x0],ESP */
    {   /* 00932835 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932836 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xb53ac4u);  /* 00932837 MOV EBP,dword ptr [0xb53ac4] */
    {   /* 0093283d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093283e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0093283f MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 00932843 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 00932846 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00932847 MOV ESI,ECX */
    {   /* 00932849 CALL 0x8f2de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93284eu);
        recomp_call(c, 0x8f2de0u);
    }
    c->eip = 0x932849u; recomp_jump(c, 0x93284eu); return;
}
__attribute__((noinline)) void fn_0093284e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0xcu));  /* 0093284e MOV EBX,dword ptr [EDI + 0xc] */
    {   /* 00932851 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932852 MOV ECX,ESI */
    {   /* 00932854 CALL 0x8f2fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x932859u);
        recomp_call(c, 0x8f2fe0u);
    }
    c->eip = 0x932854u; recomp_jump(c, 0x932859u); return;
}
__attribute__((noinline)) void fn_00932859(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x10u));  /* 00932859 MOV EDI,dword ptr [EDI + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0093285c MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32(c->r[6]);  /* 00932860 MOV EAX,dword ptr [ESI] */
    {   /* 00932862 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932863 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932864 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932865 MOV ECX,ESI */
    {   /* 00932867 CALL dword ptr [EAX + 0xbc] */
        uint32_t t_ = rd32((c->r[0] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x93286du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932867u; recomp_jump(c, 0x93286du); return;
}
__attribute__((noinline)) void fn_0093286d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x24u));  /* 0093286d MOV EDX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 00932870 MOV EDI,dword ptr [ESP + 0x2c] */
    c->r[3] = rd32(c->r[2]);  /* 00932874 MOV EBX,dword ptr [EDX] */
    c->r[0] = rd32(c->r[7]);  /* 00932876 MOV EAX,dword ptr [EDI] */
    {   /* 00932878 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093287a MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 0093287c MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 00932880 CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x932886u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932880u; recomp_jump(c, 0x932886u); return;
}
__attribute__((noinline)) void fn_00932886(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 00932886 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 00932889 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093288b MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x93288fu; recomp_jump(c, 0x9328c8u); return; }  /* 0093288f JE 0x9328c8 */
    c->eip = 0x93288fu; recomp_jump(c, 0x932891u); return;
}
__attribute__((noinline)) void fn_00932891(X86 *RECOMP_CTX c) {
    {   /* 00932891 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932893u; recomp_jump(c, 0x9328b3u); return; }  /* 00932893 JE 0x9328b3 */
    c->eip = 0x932893u; recomp_jump(c, 0x932895u); return;
}
__attribute__((noinline)) void fn_00932895(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 00932895 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 00932898 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932899 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93289fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932899u; recomp_jump(c, 0x93289fu); return;
}
__attribute__((noinline)) void fn_0093289f(X86 *RECOMP_CTX c) {
    {   /* 0093289f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9328a1u; recomp_jump(c, 0x9328afu); return; }  /* 009328a1 JNE 0x9328af */
    c->eip = 0x9328a1u; recomp_jump(c, 0x9328a3u); return;
}
__attribute__((noinline)) void fn_009328a3(X86 *RECOMP_CTX c) {
    {   /* 009328a3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9328a5u; recomp_jump(c, 0x9328afu); return; }  /* 009328a5 JE 0x9328af */
    c->eip = 0x9328a5u; recomp_jump(c, 0x9328a7u); return;
}
__attribute__((noinline)) void fn_009328a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 009328a7 MOV EDX,dword ptr [EBX] */
    {   /* 009328a9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 009328ab MOV ECX,EBX */
    {   /* 009328ad CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x9328afu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9328adu; recomp_jump(c, 0x9328afu); return;
}
__attribute__((noinline)) void fn_009328af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 009328af MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x9328afu; recomp_jump(c, 0x9328b3u); return;
}
__attribute__((noinline)) void fn_009328b3(X86 *RECOMP_CTX c) {
    {   /* 009328b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 009328b5 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 009328b9 MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x9328bcu; recomp_jump(c, 0x9328c8u); return; }  /* 009328bc JE 0x9328c8 */
    c->eip = 0x9328bcu; recomp_jump(c, 0x9328beu); return;
}
__attribute__((noinline)) void fn_009328be(X86 *RECOMP_CTX c) {
    {   /* 009328be ADD EAX,0x4 */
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
    {   /* 009328c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009328c2 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9328c8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9328c2u; recomp_jump(c, 0x9328c8u); return;
}
__attribute__((noinline)) void fn_009328c8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 009328c8 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 009328cc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009328cd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009328ce MOV ECX,ESI */
    {   /* 009328d0 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x9328d5u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x9328d0u; recomp_jump(c, 0x9328d5u); return;
}
__attribute__((noinline)) void fn_009328d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 009328d5 MOV EAX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[0] + 0x4u));  /* 009328d8 MOV EBX,dword ptr [EAX + 0x4] */
    {   /* 009328db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009328dd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009328de MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 009328e0 MOV dword ptr [ESP + 0x30],EBX */
    {   /* 009328e4 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x9328e9u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x9328e4u; recomp_jump(c, 0x9328e9u); return;
}
__attribute__((noinline)) void fn_009328e9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 009328e9 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 009328ec CMP EBX,EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 009328ee MOV dword ptr [ESP + 0x20],EAX */
    if (c->eflags_zf) { c->eip = 0x9328f2u; recomp_jump(c, 0x93292bu); return; }  /* 009328f2 JE 0x93292b */
    c->eip = 0x9328f2u; recomp_jump(c, 0x9328f4u); return;
}
__attribute__((noinline)) void fn_009328f4(X86 *RECOMP_CTX c) {
    {   /* 009328f4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9328f6u; recomp_jump(c, 0x932916u); return; }  /* 009328f6 JE 0x932916 */
    c->eip = 0x9328f6u; recomp_jump(c, 0x9328f8u); return;
}
__attribute__((noinline)) void fn_009328f8(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 009328f8 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 009328fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009328fc CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932902u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9328fcu; recomp_jump(c, 0x932902u); return;
}
__attribute__((noinline)) void fn_00932902(X86 *RECOMP_CTX c) {
    {   /* 00932902 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932904u; recomp_jump(c, 0x932912u); return; }  /* 00932904 JNE 0x932912 */
    c->eip = 0x932904u; recomp_jump(c, 0x932906u); return;
}
__attribute__((noinline)) void fn_00932906(X86 *RECOMP_CTX c) {
    {   /* 00932906 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932908u; recomp_jump(c, 0x932912u); return; }  /* 00932908 JE 0x932912 */
    c->eip = 0x932908u; recomp_jump(c, 0x93290au); return;
}
__attribute__((noinline)) void fn_0093290a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0093290a MOV EDX,dword ptr [EBX] */
    {   /* 0093290c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0093290e MOV ECX,EBX */
    {   /* 00932910 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932912u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932910u; recomp_jump(c, 0x932912u); return;
}
__attribute__((noinline)) void fn_00932912(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00932912 MOV EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x932912u; recomp_jump(c, 0x932916u); return;
}
__attribute__((noinline)) void fn_00932916(X86 *RECOMP_CTX c) {
    {   /* 00932916 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 00932918 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0093291c MOV dword ptr [ECX + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x93291fu; recomp_jump(c, 0x93292bu); return; }  /* 0093291f JE 0x93292b */
    c->eip = 0x93291fu; recomp_jump(c, 0x932921u); return;
}
__attribute__((noinline)) void fn_00932921(X86 *RECOMP_CTX c) {
    {   /* 00932921 ADD EAX,0x4 */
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
    {   /* 00932924 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932925 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93292bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932925u; recomp_jump(c, 0x93292bu); return;
}
__attribute__((noinline)) void fn_0093292b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0093292b MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0093292f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932930 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932931 MOV ECX,ESI */
    {   /* 00932933 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x932938u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932933u; recomp_jump(c, 0x932938u); return;
}
__attribute__((noinline)) void fn_00932938(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 00932938 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x18u));  /* 0093293b MOV EDI,dword ptr [ECX + 0x18] */
    c->r[0] = rd32(0xb4f414u);  /* 0093293e MOV EAX,dword ptr [0xb4f414] */
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 00932943 MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 00932946 ADD EDI,0x4 */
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
    {   /* 00932949 CMP EBX,EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0093294b MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x93294fu; recomp_jump(c, 0x932983u); return; }  /* 0093294f JE 0x932983 */
    c->eip = 0x93294fu; recomp_jump(c, 0x932951u); return;
}
__attribute__((noinline)) void fn_00932951(X86 *RECOMP_CTX c) {
    {   /* 00932951 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932953u; recomp_jump(c, 0x932973u); return; }  /* 00932953 JE 0x932973 */
    c->eip = 0x932953u; recomp_jump(c, 0x932955u); return;
}
__attribute__((noinline)) void fn_00932955(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0x4u);  /* 00932955 LEA EDX,dword ptr [EBX + 0x4] */
    {   /* 00932958 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932959 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93295fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932959u; recomp_jump(c, 0x93295fu); return;
}
__attribute__((noinline)) void fn_0093295f(X86 *RECOMP_CTX c) {
    {   /* 0093295f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932961u; recomp_jump(c, 0x93296fu); return; }  /* 00932961 JNE 0x93296f */
    c->eip = 0x932961u; recomp_jump(c, 0x932963u); return;
}
__attribute__((noinline)) void fn_00932963(X86 *RECOMP_CTX c) {
    {   /* 00932963 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932965u; recomp_jump(c, 0x93296fu); return; }  /* 00932965 JE 0x93296f */
    c->eip = 0x932965u; recomp_jump(c, 0x932967u); return;
}
__attribute__((noinline)) void fn_00932967(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 00932967 MOV EAX,dword ptr [EBX] */
    {   /* 00932969 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0093296b MOV ECX,EBX */
    {   /* 0093296d CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x93296fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93296du; recomp_jump(c, 0x93296fu); return;
}
__attribute__((noinline)) void fn_0093296f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0093296f MOV EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x93296fu; recomp_jump(c, 0x932973u); return;
}
__attribute__((noinline)) void fn_00932973(X86 *RECOMP_CTX c) {
    {   /* 00932973 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00932975 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x932977u; recomp_jump(c, 0x932983u); return; }  /* 00932977 JE 0x932983 */
    c->eip = 0x932977u; recomp_jump(c, 0x932979u); return;
}
__attribute__((noinline)) void fn_00932979(X86 *RECOMP_CTX c) {
    {   /* 00932979 ADD EAX,0x4 */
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
    {   /* 0093297c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093297d CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932983u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93297du; recomp_jump(c, 0x932983u); return;
}
__attribute__((noinline)) void fn_00932983(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 00932983 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x1cu));  /* 00932986 MOV EBX,dword ptr [ECX + 0x1c] */
    c->r[0] = rd32(0xb4f3c8u);  /* 00932989 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 0093298e MOV EDI,dword ptr [EBX + 0x4] */
    {   /* 00932991 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 00932993 MOV ECX,EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 00932995 MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x932999u; recomp_jump(c, 0x9329ceu); return; }  /* 00932999 JE 0x9329ce */
    c->eip = 0x932999u; recomp_jump(c, 0x93299bu); return;
}
__attribute__((noinline)) void fn_0093299b(X86 *RECOMP_CTX c) {
    {   /* 0093299b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93299du; recomp_jump(c, 0x9329bdu); return; }  /* 0093299d JE 0x9329bd */
    c->eip = 0x93299du; recomp_jump(c, 0x93299fu); return;
}
__attribute__((noinline)) void fn_0093299f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0093299f LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 009329a2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009329a3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9329a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9329a3u; recomp_jump(c, 0x9329a9u); return;
}
__attribute__((noinline)) void fn_009329a9(X86 *RECOMP_CTX c) {
    {   /* 009329a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9329abu; recomp_jump(c, 0x9329b9u); return; }  /* 009329ab JNE 0x9329b9 */
    c->eip = 0x9329abu; recomp_jump(c, 0x9329adu); return;
}
__attribute__((noinline)) void fn_009329ad(X86 *RECOMP_CTX c) {
    {   /* 009329ad TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9329afu; recomp_jump(c, 0x9329b9u); return; }  /* 009329af JE 0x9329b9 */
    c->eip = 0x9329afu; recomp_jump(c, 0x9329b1u); return;
}
__attribute__((noinline)) void fn_009329b1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 009329b1 MOV EAX,dword ptr [EDI] */
    {   /* 009329b3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009329b5 MOV ECX,EDI */
    {   /* 009329b7 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x9329b9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9329b7u; recomp_jump(c, 0x9329b9u); return;
}
__attribute__((noinline)) void fn_009329b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 009329b9 MOV ECX,dword ptr [ESP + 0x28] */
    c->eip = 0x9329b9u; recomp_jump(c, 0x9329bdu); return;
}
__attribute__((noinline)) void fn_009329bd(X86 *RECOMP_CTX c) {
    {   /* 009329bd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 009329bf MOV dword ptr [EBX + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x9329c2u; recomp_jump(c, 0x9329ceu); return; }  /* 009329c2 JE 0x9329ce */
    c->eip = 0x9329c2u; recomp_jump(c, 0x9329c4u); return;
}
__attribute__((noinline)) void fn_009329c4(X86 *RECOMP_CTX c) {
    {   /* 009329c4 ADD ECX,0x4 */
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
    {   /* 009329c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009329c8 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9329ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9329c8u; recomp_jump(c, 0x9329ceu); return;
}
__attribute__((noinline)) void fn_009329ce(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 009329ce MOV AL,byte ptr [ESP + 0x30] */
    {   /* 009329d2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9329d4u; recomp_jump(c, 0x932a15u); return; }  /* 009329d4 JNE 0x932a15 */
    c->eip = 0x9329d4u; recomp_jump(c, 0x9329d6u); return;
}
__attribute__((noinline)) void fn_009329d6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x60u));  /* 009329d6 MOV EDI,dword ptr [EBP + 0x60] */
    {   /* 009329d9 INC EDI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[5]));  /* 009329da MOV dword ptr [ESP + 0x30],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[7]));  /* 009329de MOV dword ptr [EBP + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 009329e1 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 009329e4 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 009329e8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009329e9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 009329ea LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 009329ed MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 009329f5 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9329fau);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x9329f5u; recomp_jump(c, 0x9329fau); return;
}
__attribute__((noinline)) void fn_009329fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 009329fa MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 009329fd DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 009329fe MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 00932a06 MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x932a09u; recomp_jump(c, 0x932a12u); return; }  /* 00932a09 JNE 0x932a12 */
    c->eip = 0x932a09u; recomp_jump(c, 0x932a0bu); return;
}
__attribute__((noinline)) void fn_00932a0b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00932a0b MOV ECX,EBP */
    {   /* 00932a0d CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932a12u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x932a0du; recomp_jump(c, 0x932a12u); return;
}
__attribute__((noinline)) void fn_00932a12(X86 *RECOMP_CTX c) {
    {   /* 00932a12 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x932a12u; recomp_jump(c, 0x932a15u); return;
}
__attribute__((noinline)) void fn_00932a15(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00932a15 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00932a19 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932a1a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932a1b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00932a1c MOV dword ptr FS:[0x0],ECX */
    {   /* 00932a23 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00932a24 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00932a27 RET 0x14 */
}
__attribute__((noinline)) void fn_00932a30(X86 *RECOMP_CTX c) {
    {   /* 00932a30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932a32 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00932a37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00932a3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00932a3e MOV dword ptr FS:[0x0],ESP */
    {   /* 00932a45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932a46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932a47 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932a48 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53ac8u);  /* 00932a49 MOV ESI,dword ptr [0xb53ac8] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 00932a4f MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00932a52 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 00932a53 MOV EDI,dword ptr [EAX] */
    c->r[3] = c->r[1];  /* 00932a55 MOV EBX,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00932a57 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00932a5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932a5d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00932a5e MOV ECX,EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 00932a60 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 00932a64 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x932a69u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x932a64u; recomp_jump(c, 0x932a69u); return;
}
__attribute__((noinline)) void fn_00932a69(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00932a69 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[5] = c->r[0];  /* 00932a6c MOV EBP,EAX */
    {   /* 00932a6e CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x932a70u; recomp_jump(c, 0x932aa5u); return; }  /* 00932a70 JE 0x932aa5 */
    c->eip = 0x932a70u; recomp_jump(c, 0x932a72u); return;
}
__attribute__((noinline)) void fn_00932a72(X86 *RECOMP_CTX c) {
    {   /* 00932a72 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932a74u; recomp_jump(c, 0x932a90u); return; }  /* 00932a74 JE 0x932a90 */
    c->eip = 0x932a74u; recomp_jump(c, 0x932a76u); return;
}
__attribute__((noinline)) void fn_00932a76(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00932a76 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00932a79 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932a7a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932a80u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932a7au; recomp_jump(c, 0x932a80u); return;
}
__attribute__((noinline)) void fn_00932a80(X86 *RECOMP_CTX c) {
    {   /* 00932a80 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932a82u; recomp_jump(c, 0x932a90u); return; }  /* 00932a82 JNE 0x932a90 */
    c->eip = 0x932a82u; recomp_jump(c, 0x932a84u); return;
}
__attribute__((noinline)) void fn_00932a84(X86 *RECOMP_CTX c) {
    {   /* 00932a84 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932a86u; recomp_jump(c, 0x932a90u); return; }  /* 00932a86 JE 0x932a90 */
    c->eip = 0x932a86u; recomp_jump(c, 0x932a88u); return;
}
__attribute__((noinline)) void fn_00932a88(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00932a88 MOV EAX,dword ptr [EDI] */
    {   /* 00932a8a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00932a8c MOV ECX,EDI */
    {   /* 00932a8e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x932a90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932a8eu; recomp_jump(c, 0x932a90u); return;
}
__attribute__((noinline)) void fn_00932a90(X86 *RECOMP_CTX c) {
    {   /* 00932a90 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00932a92 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[5]));  /* 00932a96 MOV dword ptr [ECX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x932a99u; recomp_jump(c, 0x932aa5u); return; }  /* 00932a99 JE 0x932aa5 */
    c->eip = 0x932a99u; recomp_jump(c, 0x932a9bu); return;
}
__attribute__((noinline)) void fn_00932a9b(X86 *RECOMP_CTX c) {
    {   /* 00932a9b ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 00932a9e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932a9f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932aa5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932a9fu; recomp_jump(c, 0x932aa5u); return;
}
__attribute__((noinline)) void fn_00932aa5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00932aa5 MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00932aa9 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00932aad PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932aae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00932aaf MOV ECX,EBX */
    {   /* 00932ab1 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x932ab6u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932ab1u; recomp_jump(c, 0x932ab6u); return;
}
__attribute__((noinline)) void fn_00932ab6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 00932ab6 MOV AL,byte ptr [ESP + 0x34] */
    {   /* 00932aba TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932abcu; recomp_jump(c, 0x932afdu); return; }  /* 00932abc JNE 0x932afd */
    c->eip = 0x932abcu; recomp_jump(c, 0x932abeu); return;
}
__attribute__((noinline)) void fn_00932abe(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x60u));  /* 00932abe MOV EDI,dword ptr [ESI + 0x60] */
    {   /* 00932ac1 INC EDI */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 00932ac2 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[7]));  /* 00932ac6 MOV dword ptr [ESI + 0x60],EDI */
    c->r[2] = rd32((c->r[3] + 0x38u));  /* 00932ac9 MOV EDX,dword ptr [EBX + 0x38] */
    c->r[1] = (c->r[4] + 0x34u);  /* 00932acc LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 00932ad0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ad1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x40u);  /* 00932ad2 LEA ECX,dword ptr [EBX + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00932ad5 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00932add CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x932ae2u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x932addu; recomp_jump(c, 0x932ae2u); return;
}
__attribute__((noinline)) void fn_00932ae2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 00932ae2 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 00932ae5 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00932ae6 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 00932aee MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x932af1u; recomp_jump(c, 0x932afau); return; }  /* 00932af1 JNE 0x932afa */
    c->eip = 0x932af1u; recomp_jump(c, 0x932af3u); return;
}
__attribute__((noinline)) void fn_00932af3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00932af3 MOV ECX,ESI */
    {   /* 00932af5 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932afau);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x932af5u; recomp_jump(c, 0x932afau); return;
}
__attribute__((noinline)) void fn_00932afa(X86 *RECOMP_CTX c) {
    {   /* 00932afa INC dword ptr [EBX + 0x38] */
        uint32_t ad_ = (c->r[3] + 0x38u);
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
    c->eip = 0x932afau; recomp_jump(c, 0x932afdu); return;
}
__attribute__((noinline)) void fn_00932afd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00932afd MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00932b01 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932b02 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932b03 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00932b04 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00932b05 MOV dword ptr FS:[0x0],ECX */
    {   /* 00932b0c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00932b0f RET 0x14 */
}
__attribute__((noinline)) void fn_00932b20(X86 *RECOMP_CTX c) {
    {   /* 00932b20 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932b22 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00932b27 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00932b2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00932b2e MOV dword ptr FS:[0x0],ESP */
    {   /* 00932b35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932b36 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932b37 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932b38 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53accu);  /* 00932b39 MOV ESI,dword ptr [0xb53acc] */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 00932b3f MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00932b42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 00932b43 MOV EDI,dword ptr [EAX] */
    c->r[3] = c->r[1];  /* 00932b45 MOV EBX,ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00932b47 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00932b4b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932b4d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00932b4e MOV ECX,EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 00932b50 MOV dword ptr [ESP + 0x18],EDI */
    {   /* 00932b54 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x932b59u);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x932b54u; recomp_jump(c, 0x932b59u); return;
}
__attribute__((noinline)) void fn_00932b59(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00932b59 MOV EDI,dword ptr [EDI + 0x4] */
    c->r[5] = c->r[0];  /* 00932b5c MOV EBP,EAX */
    {   /* 00932b5e CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x932b60u; recomp_jump(c, 0x932b95u); return; }  /* 00932b60 JE 0x932b95 */
    c->eip = 0x932b60u; recomp_jump(c, 0x932b62u); return;
}
__attribute__((noinline)) void fn_00932b62(X86 *RECOMP_CTX c) {
    {   /* 00932b62 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932b64u; recomp_jump(c, 0x932b80u); return; }  /* 00932b64 JE 0x932b80 */
    c->eip = 0x932b64u; recomp_jump(c, 0x932b66u); return;
}
__attribute__((noinline)) void fn_00932b66(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00932b66 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00932b69 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932b6a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932b70u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932b6au; recomp_jump(c, 0x932b70u); return;
}
__attribute__((noinline)) void fn_00932b70(X86 *RECOMP_CTX c) {
    {   /* 00932b70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932b72u; recomp_jump(c, 0x932b80u); return; }  /* 00932b72 JNE 0x932b80 */
    c->eip = 0x932b72u; recomp_jump(c, 0x932b74u); return;
}
__attribute__((noinline)) void fn_00932b74(X86 *RECOMP_CTX c) {
    {   /* 00932b74 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932b76u; recomp_jump(c, 0x932b80u); return; }  /* 00932b76 JE 0x932b80 */
    c->eip = 0x932b76u; recomp_jump(c, 0x932b78u); return;
}
__attribute__((noinline)) void fn_00932b78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00932b78 MOV EAX,dword ptr [EDI] */
    {   /* 00932b7a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00932b7c MOV ECX,EDI */
    {   /* 00932b7e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x932b80u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932b7eu; recomp_jump(c, 0x932b80u); return;
}
__attribute__((noinline)) void fn_00932b80(X86 *RECOMP_CTX c) {
    {   /* 00932b80 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00932b82 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[5]));  /* 00932b86 MOV dword ptr [ECX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x932b89u; recomp_jump(c, 0x932b95u); return; }  /* 00932b89 JE 0x932b95 */
    c->eip = 0x932b89u; recomp_jump(c, 0x932b8bu); return;
}
__attribute__((noinline)) void fn_00932b8b(X86 *RECOMP_CTX c) {
    {   /* 00932b8b ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 00932b8e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932b8f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932b95u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932b8fu; recomp_jump(c, 0x932b95u); return;
}
__attribute__((noinline)) void fn_00932b95(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00932b95 MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00932b99 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00932b9d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932b9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00932b9f MOV ECX,EBX */
    {   /* 00932ba1 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x932ba6u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932ba1u; recomp_jump(c, 0x932ba6u); return;
}
__attribute__((noinline)) void fn_00932ba6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 00932ba6 MOV AL,byte ptr [ESP + 0x34] */
    {   /* 00932baa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932bacu; recomp_jump(c, 0x932bedu); return; }  /* 00932bac JNE 0x932bed */
    c->eip = 0x932bacu; recomp_jump(c, 0x932baeu); return;
}
__attribute__((noinline)) void fn_00932bae(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x60u));  /* 00932bae MOV EDI,dword ptr [ESI + 0x60] */
    {   /* 00932bb1 INC EDI */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 00932bb2 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[7]));  /* 00932bb6 MOV dword ptr [ESI + 0x60],EDI */
    c->r[2] = rd32((c->r[3] + 0x38u));  /* 00932bb9 MOV EDX,dword ptr [EBX + 0x38] */
    c->r[1] = (c->r[4] + 0x34u);  /* 00932bbc LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 00932bc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932bc1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x40u);  /* 00932bc2 LEA ECX,dword ptr [EBX + 0x40] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00932bc5 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00932bcd CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x932bd2u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x932bcdu; recomp_jump(c, 0x932bd2u); return;
}
__attribute__((noinline)) void fn_00932bd2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 00932bd2 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 00932bd5 DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00932bd6 MOV dword ptr [ESP + 0x1c],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 00932bde MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x932be1u; recomp_jump(c, 0x932beau); return; }  /* 00932be1 JNE 0x932bea */
    c->eip = 0x932be1u; recomp_jump(c, 0x932be3u); return;
}
__attribute__((noinline)) void fn_00932be3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00932be3 MOV ECX,ESI */
    {   /* 00932be5 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932beau);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x932be5u; recomp_jump(c, 0x932beau); return;
}
__attribute__((noinline)) void fn_00932bea(X86 *RECOMP_CTX c) {
    {   /* 00932bea INC dword ptr [EBX + 0x38] */
        uint32_t ad_ = (c->r[3] + 0x38u);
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
    c->eip = 0x932beau; recomp_jump(c, 0x932bedu); return;
}
__attribute__((noinline)) void fn_00932bed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00932bed MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00932bf1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932bf2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932bf3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00932bf4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00932bf5 MOV dword ptr FS:[0x0],ECX */
    {   /* 00932bfc ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00932bff RET 0x14 */
}
__attribute__((noinline)) void fn_00932c10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00932c10 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00932c16 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c18 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00932c1e MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00932c22 MOV dword ptr FS:[0x0],ESP */
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 00932c29 MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 00932c2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c2d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c2e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c2f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb53ad0u);  /* 00932c30 MOV EDI,dword ptr [0xb53ad0] */
    {   /* 00932c36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00932c37 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[6] = c->r[1];  /* 00932c3b MOV ESI,ECX */
    c->r[2] = rd32(c->r[6]);  /* 00932c3d MOV EDX,dword ptr [ESI] */
    {   /* 00932c3f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c42 CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x932c48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932c42u; recomp_jump(c, 0x932c48u); return;
}
__attribute__((noinline)) void fn_00932c48(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 00932c48 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[3] = rd32(c->r[1]);  /* 00932c4b MOV EBX,dword ptr [ECX] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00932c4d MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 00932c51 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c53 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932c54 MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00932c56 MOV dword ptr [ESP + 0x30],EBX */
    {   /* 00932c5a CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x932c5fu);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x932c5au; recomp_jump(c, 0x932c5fu); return;
}
__attribute__((noinline)) void fn_00932c5f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 00932c5f MOV EBX,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 00932c62 MOV EBP,EAX */
    {   /* 00932c64 CMP EBX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x932c66u; recomp_jump(c, 0x932c9bu); return; }  /* 00932c66 JE 0x932c9b */
    c->eip = 0x932c66u; recomp_jump(c, 0x932c68u); return;
}
__attribute__((noinline)) void fn_00932c68(X86 *RECOMP_CTX c) {
    {   /* 00932c68 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932c6au; recomp_jump(c, 0x932c86u); return; }  /* 00932c6a JE 0x932c86 */
    c->eip = 0x932c6au; recomp_jump(c, 0x932c6cu); return;
}
__attribute__((noinline)) void fn_00932c6c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 00932c6c LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 00932c6f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c70 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932c76u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932c70u; recomp_jump(c, 0x932c76u); return;
}
__attribute__((noinline)) void fn_00932c76(X86 *RECOMP_CTX c) {
    {   /* 00932c76 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932c78u; recomp_jump(c, 0x932c86u); return; }  /* 00932c78 JNE 0x932c86 */
    c->eip = 0x932c78u; recomp_jump(c, 0x932c7au); return;
}
__attribute__((noinline)) void fn_00932c7a(X86 *RECOMP_CTX c) {
    {   /* 00932c7a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932c7cu; recomp_jump(c, 0x932c86u); return; }  /* 00932c7c JE 0x932c86 */
    c->eip = 0x932c7cu; recomp_jump(c, 0x932c7eu); return;
}
__attribute__((noinline)) void fn_00932c7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00932c7e MOV EDX,dword ptr [EBX] */
    {   /* 00932c80 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00932c82 MOV ECX,EBX */
    {   /* 00932c84 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932c86u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932c84u; recomp_jump(c, 0x932c86u); return;
}
__attribute__((noinline)) void fn_00932c86(X86 *RECOMP_CTX c) {
    {   /* 00932c86 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00932c88 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 00932c8c MOV dword ptr [EAX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x932c8fu; recomp_jump(c, 0x932c9bu); return; }  /* 00932c8f JE 0x932c9b */
    c->eip = 0x932c8fu; recomp_jump(c, 0x932c91u); return;
}
__attribute__((noinline)) void fn_00932c91(X86 *RECOMP_CTX c) {
    {   /* 00932c91 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 00932c94 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932c95 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932c9bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932c95u; recomp_jump(c, 0x932c9bu); return;
}
__attribute__((noinline)) void fn_00932c9b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00932c9b MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00932c9f MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00932ca3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ca4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932ca5 MOV ECX,ESI */
    {   /* 00932ca7 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x932cacu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932ca7u; recomp_jump(c, 0x932cacu); return;
}
__attribute__((noinline)) void fn_00932cac(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00932cac MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00932cb0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932cb2u; recomp_jump(c, 0x932cf3u); return; }  /* 00932cb2 JNE 0x932cf3 */
    c->eip = 0x932cb2u; recomp_jump(c, 0x932cb4u); return;
}
__attribute__((noinline)) void fn_00932cb4(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x60u));  /* 00932cb4 MOV EBP,dword ptr [EDI + 0x60] */
    {   /* 00932cb7 INC EBP */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 00932cb8 MOV dword ptr [ESP + 0x30],EDI */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[5]));  /* 00932cbc MOV dword ptr [EDI + 0x60],EBP */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00932cbf MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x30u);  /* 00932cc2 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 00932cc6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932cc7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00932cc8 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00932ccb MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00932cd3 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x932cd8u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x932cd3u; recomp_jump(c, 0x932cd8u); return;
}
__attribute__((noinline)) void fn_00932cd8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x60u));  /* 00932cd8 MOV EAX,dword ptr [EDI + 0x60] */
    {   /* 00932cdb DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00932cdc MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[0]));  /* 00932ce4 MOV dword ptr [EDI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x932ce7u; recomp_jump(c, 0x932cf0u); return; }  /* 00932ce7 JNE 0x932cf0 */
    c->eip = 0x932ce7u; recomp_jump(c, 0x932ce9u); return;
}
__attribute__((noinline)) void fn_00932ce9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00932ce9 MOV ECX,EDI */
    {   /* 00932ceb CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932cf0u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x932cebu; recomp_jump(c, 0x932cf0u); return;
}
__attribute__((noinline)) void fn_00932cf0(X86 *RECOMP_CTX c) {
    {   /* 00932cf0 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x932cf0u; recomp_jump(c, 0x932cf3u); return;
}
__attribute__((noinline)) void fn_00932cf3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00932cf3 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00932cf7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932cf8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932cf9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00932cfa MOV dword ptr FS:[0x0],ECX */
    {   /* 00932d01 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00932d02 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00932d05 RET 0x14 */
}
__attribute__((noinline)) void fn_00932d10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00932d10 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00932d16 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d18 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00932d1e MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00932d22 MOV dword ptr FS:[0x0],ESP */
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 00932d29 MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 00932d2c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xb53ad4u);  /* 00932d2d MOV EBX,dword ptr [0xb53ad4] */
    {   /* 00932d33 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d35 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00932d37 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[6] = c->r[1];  /* 00932d3b MOV ESI,ECX */
    c->r[2] = rd32(c->r[6]);  /* 00932d3d MOV EDX,dword ptr [ESI] */
    {   /* 00932d3f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d42 CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x932d48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932d42u; recomp_jump(c, 0x932d48u); return;
}
__attribute__((noinline)) void fn_00932d48(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00932d48 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00932d4b MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[5] = rd32(c->r[1]);  /* 00932d4f MOV EBP,dword ptr [ECX] */
    {   /* 00932d51 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d53 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932d54 MOV ECX,ESI */
    {   /* 00932d56 CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x932d5bu);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x932d56u; recomp_jump(c, 0x932d5bu); return;
}
__attribute__((noinline)) void fn_00932d5b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 00932d5b MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 00932d5e CMP EDI,EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00932d60 MOV dword ptr [ESP + 0x28],EAX */
    if (c->eflags_zf) { c->eip = 0x932d64u; recomp_jump(c, 0x932d99u); return; }  /* 00932d64 JE 0x932d99 */
    c->eip = 0x932d64u; recomp_jump(c, 0x932d66u); return;
}
__attribute__((noinline)) void fn_00932d66(X86 *RECOMP_CTX c) {
    {   /* 00932d66 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932d68u; recomp_jump(c, 0x932d88u); return; }  /* 00932d68 JE 0x932d88 */
    c->eip = 0x932d68u; recomp_jump(c, 0x932d6au); return;
}
__attribute__((noinline)) void fn_00932d6a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00932d6a LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00932d6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d6e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932d74u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932d6eu; recomp_jump(c, 0x932d74u); return;
}
__attribute__((noinline)) void fn_00932d74(X86 *RECOMP_CTX c) {
    {   /* 00932d74 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932d76u; recomp_jump(c, 0x932d84u); return; }  /* 00932d76 JNE 0x932d84 */
    c->eip = 0x932d76u; recomp_jump(c, 0x932d78u); return;
}
__attribute__((noinline)) void fn_00932d78(X86 *RECOMP_CTX c) {
    {   /* 00932d78 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932d7au; recomp_jump(c, 0x932d84u); return; }  /* 00932d7a JE 0x932d84 */
    c->eip = 0x932d7au; recomp_jump(c, 0x932d7cu); return;
}
__attribute__((noinline)) void fn_00932d7c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00932d7c MOV EDX,dword ptr [EDI] */
    {   /* 00932d7e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00932d80 MOV ECX,EDI */
    {   /* 00932d82 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932d84u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932d82u; recomp_jump(c, 0x932d84u); return;
}
__attribute__((noinline)) void fn_00932d84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00932d84 MOV EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x932d84u; recomp_jump(c, 0x932d88u); return;
}
__attribute__((noinline)) void fn_00932d88(X86 *RECOMP_CTX c) {
    {   /* 00932d88 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[0]));  /* 00932d8a MOV dword ptr [EBP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x932d8du; recomp_jump(c, 0x932d99u); return; }  /* 00932d8d JE 0x932d99 */
    c->eip = 0x932d8du; recomp_jump(c, 0x932d8fu); return;
}
__attribute__((noinline)) void fn_00932d8f(X86 *RECOMP_CTX c) {
    {   /* 00932d8f ADD EAX,0x4 */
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
    {   /* 00932d92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d93 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932d99u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932d93u; recomp_jump(c, 0x932d99u); return;
}
__attribute__((noinline)) void fn_00932d99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00932d99 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 00932d9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932d9e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932d9f MOV ECX,ESI */
    {   /* 00932da1 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x932da6u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932da1u; recomp_jump(c, 0x932da6u); return;
}
__attribute__((noinline)) void fn_00932da6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00932da6 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 00932da9 MOV EDI,dword ptr [ECX + 0x4] */
    c->r[0] = rd32(0xb4f414u);  /* 00932dac MOV EAX,dword ptr [0xb4f414] */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 00932db1 MOV EBP,dword ptr [EDI + 0x4] */
    {   /* 00932db4 ADD EDI,0x4 */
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
    {   /* 00932db7 CMP EBP,EAX */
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
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 00932db9 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x932dbdu; recomp_jump(c, 0x932df2u); return; }  /* 00932dbd JE 0x932df2 */
    c->eip = 0x932dbdu; recomp_jump(c, 0x932dbfu); return;
}
__attribute__((noinline)) void fn_00932dbf(X86 *RECOMP_CTX c) {
    {   /* 00932dbf TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932dc1u; recomp_jump(c, 0x932ddeu); return; }  /* 00932dc1 JE 0x932dde */
    c->eip = 0x932dc1u; recomp_jump(c, 0x932dc3u); return;
}
__attribute__((noinline)) void fn_00932dc3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 00932dc3 LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 00932dc6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932dc7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932dcdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932dc7u; recomp_jump(c, 0x932dcdu); return;
}
__attribute__((noinline)) void fn_00932dcd(X86 *RECOMP_CTX c) {
    {   /* 00932dcd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932dcfu; recomp_jump(c, 0x932ddeu); return; }  /* 00932dcf JNE 0x932dde */
    c->eip = 0x932dcfu; recomp_jump(c, 0x932dd1u); return;
}
__attribute__((noinline)) void fn_00932dd1(X86 *RECOMP_CTX c) {
    {   /* 00932dd1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932dd3u; recomp_jump(c, 0x932ddeu); return; }  /* 00932dd3 JE 0x932dde */
    c->eip = 0x932dd3u; recomp_jump(c, 0x932dd5u); return;
}
__attribute__((noinline)) void fn_00932dd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00932dd5 MOV EAX,dword ptr [EBP] */
    {   /* 00932dd8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00932dda MOV ECX,EBP */
    {   /* 00932ddc CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x932ddeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932ddcu; recomp_jump(c, 0x932ddeu); return;
}
__attribute__((noinline)) void fn_00932dde(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00932dde MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 00932de2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 00932de4 MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x932de6u; recomp_jump(c, 0x932df2u); return; }  /* 00932de6 JE 0x932df2 */
    c->eip = 0x932de6u; recomp_jump(c, 0x932de8u); return;
}
__attribute__((noinline)) void fn_00932de8(X86 *RECOMP_CTX c) {
    {   /* 00932de8 ADD EAX,0x4 */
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
    {   /* 00932deb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932dec CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932df2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932decu; recomp_jump(c, 0x932df2u); return;
}
__attribute__((noinline)) void fn_00932df2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 00932df2 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[5] = rd32((c->r[1] + 0x8u));  /* 00932df5 MOV EBP,dword ptr [ECX + 0x8] */
    c->r[0] = rd32(0xb4f3c8u);  /* 00932df8 MOV EAX,dword ptr [0xb4f3c8] */
    c->r[7] = rd32((c->r[5] + 0x4u));  /* 00932dfd MOV EDI,dword ptr [EBP + 0x4] */
    {   /* 00932e00 CMP EDI,EAX */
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
    c->r[1] = c->r[0];  /* 00932e02 MOV ECX,EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 00932e04 MOV dword ptr [ESP + 0x2c],ECX */
    if (c->eflags_zf) { c->eip = 0x932e08u; recomp_jump(c, 0x932e3du); return; }  /* 00932e08 JE 0x932e3d */
    c->eip = 0x932e08u; recomp_jump(c, 0x932e0au); return;
}
__attribute__((noinline)) void fn_00932e0a(X86 *RECOMP_CTX c) {
    {   /* 00932e0a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932e0cu; recomp_jump(c, 0x932e2cu); return; }  /* 00932e0c JE 0x932e2c */
    c->eip = 0x932e0cu; recomp_jump(c, 0x932e0eu); return;
}
__attribute__((noinline)) void fn_00932e0e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00932e0e LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00932e11 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932e12 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932e18u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932e12u; recomp_jump(c, 0x932e18u); return;
}
__attribute__((noinline)) void fn_00932e18(X86 *RECOMP_CTX c) {
    {   /* 00932e18 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932e1au; recomp_jump(c, 0x932e28u); return; }  /* 00932e1a JNE 0x932e28 */
    c->eip = 0x932e1au; recomp_jump(c, 0x932e1cu); return;
}
__attribute__((noinline)) void fn_00932e1c(X86 *RECOMP_CTX c) {
    {   /* 00932e1c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932e1eu; recomp_jump(c, 0x932e28u); return; }  /* 00932e1e JE 0x932e28 */
    c->eip = 0x932e1eu; recomp_jump(c, 0x932e20u); return;
}
__attribute__((noinline)) void fn_00932e20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00932e20 MOV EAX,dword ptr [EDI] */
    {   /* 00932e22 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00932e24 MOV ECX,EDI */
    {   /* 00932e26 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x932e28u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932e26u; recomp_jump(c, 0x932e28u); return;
}
__attribute__((noinline)) void fn_00932e28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00932e28 MOV ECX,dword ptr [ESP + 0x2c] */
    c->eip = 0x932e28u; recomp_jump(c, 0x932e2cu); return;
}
__attribute__((noinline)) void fn_00932e2c(X86 *RECOMP_CTX c) {
    {   /* 00932e2c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[1]));  /* 00932e2e MOV dword ptr [EBP + 0x4],ECX */
    if (c->eflags_zf) { c->eip = 0x932e31u; recomp_jump(c, 0x932e3du); return; }  /* 00932e31 JE 0x932e3d */
    c->eip = 0x932e31u; recomp_jump(c, 0x932e33u); return;
}
__attribute__((noinline)) void fn_00932e33(X86 *RECOMP_CTX c) {
    {   /* 00932e33 ADD ECX,0x4 */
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
    {   /* 00932e36 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932e37 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932e3du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932e37u; recomp_jump(c, 0x932e3du); return;
}
__attribute__((noinline)) void fn_00932e3d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00932e3d MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00932e41 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932e43u; recomp_jump(c, 0x932e84u); return; }  /* 00932e43 JNE 0x932e84 */
    c->eip = 0x932e43u; recomp_jump(c, 0x932e45u); return;
}
__attribute__((noinline)) void fn_00932e45(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x60u));  /* 00932e45 MOV EDI,dword ptr [EBX + 0x60] */
    {   /* 00932e48 INC EDI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00932e49 MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[7]));  /* 00932e4d MOV dword ptr [EBX + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 00932e50 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x30u);  /* 00932e53 LEA ECX,dword ptr [ESP + 0x30] */
    {   /* 00932e57 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932e58 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00932e59 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00932e5c MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00932e64 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x932e69u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x932e64u; recomp_jump(c, 0x932e69u); return;
}
__attribute__((noinline)) void fn_00932e69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 00932e69 MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 00932e6c DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00932e6d MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 00932e75 MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x932e78u; recomp_jump(c, 0x932e81u); return; }  /* 00932e78 JNE 0x932e81 */
    c->eip = 0x932e78u; recomp_jump(c, 0x932e7au); return;
}
__attribute__((noinline)) void fn_00932e7a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00932e7a MOV ECX,EBX */
    {   /* 00932e7c CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932e81u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x932e7cu; recomp_jump(c, 0x932e81u); return;
}
__attribute__((noinline)) void fn_00932e81(X86 *RECOMP_CTX c) {
    {   /* 00932e81 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x932e81u; recomp_jump(c, 0x932e84u); return;
}
__attribute__((noinline)) void fn_00932e84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00932e84 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00932e88 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932e89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932e8a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00932e8b MOV dword ptr FS:[0x0],ECX */
    {   /* 00932e92 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00932e93 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00932e96 RET 0x14 */
}
__attribute__((noinline)) void fn_00932ea0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00932ea0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00932ea6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ea8 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ead PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00932eae MOV EAX,dword ptr [ESP + 0x18] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00932eb2 MOV dword ptr FS:[0x0],ESP */
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 00932eb9 MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 00932ebc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ebd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ebe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ebf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb53ad8u);  /* 00932ec0 MOV EDI,dword ptr [0xb53ad8] */
    {   /* 00932ec6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00932ec7 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[6] = c->r[1];  /* 00932ecb MOV ESI,ECX */
    c->r[2] = rd32(c->r[6]);  /* 00932ecd MOV EDX,dword ptr [ESI] */
    {   /* 00932ecf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ed1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ed2 CALL dword ptr [EDX + 0xbc] */
        uint32_t t_ = rd32((c->r[2] + 0xbcu));
        c->r[4] -= 4; wr32(c->r[4], 0x932ed8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932ed2u; recomp_jump(c, 0x932ed8u); return;
}
__attribute__((noinline)) void fn_00932ed8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x24u));  /* 00932ed8 MOV ECX,dword ptr [EDI + 0x24] */
    c->r[3] = rd32(c->r[1]);  /* 00932edb MOV EBX,dword ptr [ECX] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00932edd MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 00932ee1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932ee3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932ee4 MOV ECX,ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00932ee6 MOV dword ptr [ESP + 0x30],EBX */
    {   /* 00932eea CALL 0x8f3170 */
        c->r[4] -= 4; wr32(c->r[4], 0x932eefu);
        recomp_call(c, 0x8f3170u);
    }
    c->eip = 0x932eeau; recomp_jump(c, 0x932eefu); return;
}
__attribute__((noinline)) void fn_00932eef(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 00932eef MOV EBX,dword ptr [EBX + 0x4] */
    c->r[5] = c->r[0];  /* 00932ef2 MOV EBP,EAX */
    {   /* 00932ef4 CMP EBX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x932ef6u; recomp_jump(c, 0x932f2bu); return; }  /* 00932ef6 JE 0x932f2b */
    c->eip = 0x932ef6u; recomp_jump(c, 0x932ef8u); return;
}
__attribute__((noinline)) void fn_00932ef8(X86 *RECOMP_CTX c) {
    {   /* 00932ef8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932efau; recomp_jump(c, 0x932f16u); return; }  /* 00932efa JE 0x932f16 */
    c->eip = 0x932efau; recomp_jump(c, 0x932efcu); return;
}
__attribute__((noinline)) void fn_00932efc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 00932efc LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 00932eff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932f00 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x932f06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932f00u; recomp_jump(c, 0x932f06u); return;
}
__attribute__((noinline)) void fn_00932f06(X86 *RECOMP_CTX c) {
    {   /* 00932f06 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932f08u; recomp_jump(c, 0x932f16u); return; }  /* 00932f08 JNE 0x932f16 */
    c->eip = 0x932f08u; recomp_jump(c, 0x932f0au); return;
}
__attribute__((noinline)) void fn_00932f0a(X86 *RECOMP_CTX c) {
    {   /* 00932f0a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x932f0cu; recomp_jump(c, 0x932f16u); return; }  /* 00932f0c JE 0x932f16 */
    c->eip = 0x932f0cu; recomp_jump(c, 0x932f0eu); return;
}
__attribute__((noinline)) void fn_00932f0e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00932f0e MOV EDX,dword ptr [EBX] */
    {   /* 00932f10 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00932f12 MOV ECX,EBX */
    {   /* 00932f14 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x932f16u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932f14u; recomp_jump(c, 0x932f16u); return;
}
__attribute__((noinline)) void fn_00932f16(X86 *RECOMP_CTX c) {
    {   /* 00932f16 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00932f18 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 00932f1c MOV dword ptr [EAX + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x932f1fu; recomp_jump(c, 0x932f2bu); return; }  /* 00932f1f JE 0x932f2b */
    c->eip = 0x932f1fu; recomp_jump(c, 0x932f21u); return;
}
__attribute__((noinline)) void fn_00932f21(X86 *RECOMP_CTX c) {
    {   /* 00932f21 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 00932f24 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932f25 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x932f2bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932f25u; recomp_jump(c, 0x932f2bu); return;
}
__attribute__((noinline)) void fn_00932f2b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 00932f2b MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 00932f2f MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 00932f33 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932f34 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00932f35 MOV ECX,ESI */
    {   /* 00932f37 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x932f3cu);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x932f37u; recomp_jump(c, 0x932f3cu); return;
}
__attribute__((noinline)) void fn_00932f3c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x30u))) & 0xffu);  /* 00932f3c MOV AL,byte ptr [ESP + 0x30] */
    {   /* 00932f40 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x932f42u; recomp_jump(c, 0x932f83u); return; }  /* 00932f42 JNE 0x932f83 */
    c->eip = 0x932f42u; recomp_jump(c, 0x932f44u); return;
}
__attribute__((noinline)) void fn_00932f44(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x60u));  /* 00932f44 MOV EBP,dword ptr [EDI + 0x60] */
    {   /* 00932f47 INC EBP */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 00932f48 MOV dword ptr [ESP + 0x30],EDI */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[5]));  /* 00932f4c MOV dword ptr [EDI + 0x60],EBP */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00932f4f MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x30u);  /* 00932f52 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 00932f56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932f57 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 00932f58 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00932f5b MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00932f63 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x932f68u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x932f63u; recomp_jump(c, 0x932f68u); return;
}
__attribute__((noinline)) void fn_00932f68(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x60u));  /* 00932f68 MOV EAX,dword ptr [EDI + 0x60] */
    {   /* 00932f6b DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 00932f6c MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[0]));  /* 00932f74 MOV dword ptr [EDI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x932f77u; recomp_jump(c, 0x932f80u); return; }  /* 00932f77 JNE 0x932f80 */
    c->eip = 0x932f77u; recomp_jump(c, 0x932f79u); return;
}
__attribute__((noinline)) void fn_00932f79(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00932f79 MOV ECX,EDI */
    {   /* 00932f7b CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x932f80u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x932f7bu; recomp_jump(c, 0x932f80u); return;
}
__attribute__((noinline)) void fn_00932f80(X86 *RECOMP_CTX c) {
    {   /* 00932f80 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x932f80u; recomp_jump(c, 0x932f83u); return;
}
__attribute__((noinline)) void fn_00932f83(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00932f83 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00932f87 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00932f88 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00932f89 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00932f8a MOV dword ptr FS:[0x0],ECX */
    {   /* 00932f91 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00932f92 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00932f95 RET 0x14 */
}
__attribute__((noinline)) void fn_00932fa0(X86 *RECOMP_CTX c) {
    {   /* 00932fa0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932fa2 PUSH 0x996188 */
        uint32_t v_ = 0x996188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00932fa7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00932fad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00932fae MOV dword ptr FS:[0x0],ESP */
    {   /* 00932fb5 SUB ESP,0x10 */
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
    c->r[0] = rd32(0xb53adcu);  /* 00932fb8 MOV EAX,dword ptr [0xb53adc] */
    {   /* 00932fbd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 00932fbe MOV EBX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 00932fc2 MOV dword ptr [ESP + 0x4],ECX */
    c->r[1] = rd32(0xb4f1a8u);  /* 00932fc6 MOV ECX,dword ptr [0xb4f1a8] */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 00932fcc MOV EDX,dword ptr [ECX + 0xc] */
    c->r[1] = rd32(c->r[2]);  /* 00932fcf MOV ECX,dword ptr [EDX] */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 00932fd1 MOV EDX,dword ptr [EAX + 0x24] */
    {   /* 00932fd4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932fd5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00932fd6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[2]);  /* 00932fd7 MOV EDI,dword ptr [EDX] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00932fd9 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32(c->r[3]);  /* 00932fdd MOV EAX,dword ptr [EBX] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 00932fdf MOV dword ptr [ESP + 0x18],ECX */
    {   /* 00932fe3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00932fe5 MOV ECX,EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00932fe7 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00932fef CALL dword ptr [EAX + 0x88] */
        uint32_t t_ = rd32((c->r[0] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x932ff5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x932fefu; recomp_jump(c, 0x932ff5u); return;
}
__attribute__((noinline)) void fn_00932ff5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 00932ff5 MOV ESI,dword ptr [EDI + 0x4] */
    c->r[5] = c->r[0];  /* 00932ff8 MOV EBP,EAX */
    {   /* 00932ffa CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x932ffcu; recomp_jump(c, 0x93302du); return; }  /* 00932ffc JE 0x93302d */
    c->eip = 0x932ffcu; recomp_jump(c, 0x932ffeu); return;
}
__attribute__((noinline)) void fn_00932ffe(X86 *RECOMP_CTX c) {
    {   /* 00932ffe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x933000u; recomp_jump(c, 0x93301cu); return; }  /* 00933000 JE 0x93301c */
    c->eip = 0x933000u; recomp_jump(c, 0x933002u); return;
}
__attribute__((noinline)) void fn_00933002(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 00933002 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 00933005 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933006 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x93300cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933006u; recomp_jump(c, 0x93300cu); return;
}
__attribute__((noinline)) void fn_0093300c(X86 *RECOMP_CTX c) {
    {   /* 0093300c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93300eu; recomp_jump(c, 0x93301cu); return; }  /* 0093300e JNE 0x93301c */
    c->eip = 0x93300eu; recomp_jump(c, 0x933010u); return;
}
__attribute__((noinline)) void fn_00933010(X86 *RECOMP_CTX c) {
    {   /* 00933010 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x933012u; recomp_jump(c, 0x93301cu); return; }  /* 00933012 JE 0x93301c */
    c->eip = 0x933012u; recomp_jump(c, 0x933014u); return;
}
__attribute__((noinline)) void fn_00933014(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00933014 MOV EDX,dword ptr [ESI] */
    {   /* 00933016 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933018 MOV ECX,ESI */
    {   /* 0093301a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x93301cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93301au; recomp_jump(c, 0x93301cu); return;
}
__attribute__((noinline)) void fn_0093301c(X86 *RECOMP_CTX c) {
    {   /* 0093301c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 0093301e MOV dword ptr [EDI + 0x4],EBP */
    if (c->eflags_zf) { c->eip = 0x933021u; recomp_jump(c, 0x93302du); return; }  /* 00933021 JE 0x93302d */
    c->eip = 0x933021u; recomp_jump(c, 0x933023u); return;
}
__attribute__((noinline)) void fn_00933023(X86 *RECOMP_CTX c) {
    {   /* 00933023 ADD EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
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
    {   /* 00933026 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933027 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93302du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933027u; recomp_jump(c, 0x93302du); return;
}
__attribute__((noinline)) void fn_0093302d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093302d MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 00933031 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933032 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933033 CALL 0x8f3140 */
        c->r[4] -= 4; wr32(c->r[4], 0x933038u);
        recomp_call(c, 0x8f3140u);
    }
    c->eip = 0x933033u; recomp_jump(c, 0x933038u); return;
}
__attribute__((noinline)) void fn_00933038(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00933038 MOV EBX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 0093303c MOV EAX,dword ptr [EBX + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0093303f MOV ECX,dword ptr [ESP + 0x18] */
    c->r[5] = rd32((c->r[0] + 0x18u));  /* 00933043 MOV EBP,dword ptr [EAX + 0x18] */
    c->r[0] = rd32((c->r[1] + 0x114u));  /* 00933046 MOV EAX,dword ptr [ECX + 0x114] */
    {   /* 0093304c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93304eu; recomp_jump(c, 0x93305du); return; }  /* 0093304e JE 0x93305d */
    c->eip = 0x93304eu; recomp_jump(c, 0x933050u); return;
}
__attribute__((noinline)) void fn_00933050(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x3cu));  /* 00933050 MOV ESI,dword ptr [ESP + 0x3c] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 00933054 MOV CL,byte ptr [ESP + 0x1c] */
    {   /* 00933058 ADD EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->eip = 0x93305bu; recomp_jump(c, 0x93306cu); return;  /* 0093305b JMP 0x93306c */
}
__attribute__((noinline)) void fn_0093305d(X86 *RECOMP_CTX c) {
    {   /* 0093305d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[6]));  /* 0093305f MOV dword ptr [ESP + 0x3c],ESI */
    c->r[0] = (c->r[4] + 0x3cu);  /* 00933063 LEA EAX,dword ptr [ESP + 0x3c] */
    c->r[1] = 0x1u;  /* 00933067 MOV ECX,0x1 */
    c->eip = 0x933067u; recomp_jump(c, 0x93306cu); return;
}
__attribute__((noinline)) void fn_0093306c(X86 *RECOMP_CTX c) {
    {   /* 0093306c TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(c->r[0]);  /* 0093306f MOV EDI,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x933071u; recomp_jump(c, 0x93308du); return; }  /* 00933071 JE 0x93308d */
    c->eip = 0x933071u; recomp_jump(c, 0x933073u); return;
}
__attribute__((noinline)) void fn_00933073(X86 *RECOMP_CTX c) {
    {   /* 00933073 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x933075u; recomp_jump(c, 0x93308du); return; }  /* 00933075 JE 0x93308d */
    c->eip = 0x933075u; recomp_jump(c, 0x933077u); return;
}
__attribute__((noinline)) void fn_00933077(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 00933077 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0093307a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093307b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x933081u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93307bu; recomp_jump(c, 0x933081u); return;
}
__attribute__((noinline)) void fn_00933081(X86 *RECOMP_CTX c) {
    {   /* 00933081 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x933083u; recomp_jump(c, 0x93308du); return; }  /* 00933083 JNE 0x93308d */
    c->eip = 0x933083u; recomp_jump(c, 0x933085u); return;
}
__attribute__((noinline)) void fn_00933085(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00933085 MOV EAX,dword ptr [ESI] */
    {   /* 00933087 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933089 MOV ECX,ESI */
    {   /* 0093308b CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x93308du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93308bu; recomp_jump(c, 0x93308du); return;
}
__attribute__((noinline)) void fn_0093308d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x4u));  /* 0093308d MOV ESI,dword ptr [EBP + 0x4] */
    {   /* 00933090 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x933092u; recomp_jump(c, 0x9330c3u); return; }  /* 00933092 JE 0x9330c3 */
    c->eip = 0x933092u; recomp_jump(c, 0x933094u); return;
}
__attribute__((noinline)) void fn_00933094(X86 *RECOMP_CTX c) {
    {   /* 00933094 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x933096u; recomp_jump(c, 0x9330b2u); return; }  /* 00933096 JE 0x9330b2 */
    c->eip = 0x933096u; recomp_jump(c, 0x933098u); return;
}
__attribute__((noinline)) void fn_00933098(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 00933098 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0093309b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093309c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9330a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93309cu; recomp_jump(c, 0x9330a2u); return;
}
__attribute__((noinline)) void fn_009330a2(X86 *RECOMP_CTX c) {
    {   /* 009330a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9330a4u; recomp_jump(c, 0x9330b2u); return; }  /* 009330a4 JNE 0x9330b2 */
    c->eip = 0x9330a4u; recomp_jump(c, 0x9330a6u); return;
}
__attribute__((noinline)) void fn_009330a6(X86 *RECOMP_CTX c) {
    {   /* 009330a6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9330a8u; recomp_jump(c, 0x9330b2u); return; }  /* 009330a8 JE 0x9330b2 */
    c->eip = 0x9330a8u; recomp_jump(c, 0x9330aau); return;
}
__attribute__((noinline)) void fn_009330aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 009330aa MOV EDX,dword ptr [ESI] */
    {   /* 009330ac PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009330ae MOV ECX,ESI */
    {   /* 009330b0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x9330b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9330b0u; recomp_jump(c, 0x9330b2u); return;
}
__attribute__((noinline)) void fn_009330b2(X86 *RECOMP_CTX c) {
    {   /* 009330b2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x4u), (uint32_t)(c->r[7]));  /* 009330b4 MOV dword ptr [EBP + 0x4],EDI */
    if (c->eflags_zf) { c->eip = 0x9330b7u; recomp_jump(c, 0x9330c3u); return; }  /* 009330b7 JE 0x9330c3 */
    c->eip = 0x9330b7u; recomp_jump(c, 0x9330b9u); return;
}
__attribute__((noinline)) void fn_009330b9(X86 *RECOMP_CTX c) {
    {   /* 009330b9 ADD EDI,0x4 */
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
    {   /* 009330bc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009330bd CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x9330c3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9330bdu; recomp_jump(c, 0x9330c3u); return;
}
__attribute__((noinline)) void fn_009330c3(X86 *RECOMP_CTX c) {
    {   /* 009330c3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 009330c5 MOV ECX,EBP */
    {   /* 009330c7 CALL 0x6d6370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9330ccu);
        recomp_call(c, 0x6d6370u);
    }
    c->eip = 0x9330c7u; recomp_jump(c, 0x9330ccu); return;
}
__attribute__((noinline)) void fn_009330cc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x40u))) & 0xffu);  /* 009330cc MOV AL,byte ptr [ESP + 0x40] */
    {   /* 009330d0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9330d2u; recomp_jump(c, 0x933117u); return; }  /* 009330d2 JNE 0x933117 */
    c->eip = 0x9330d2u; recomp_jump(c, 0x9330d4u); return;
}
__attribute__((noinline)) void fn_009330d4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x60u));  /* 009330d4 MOV EDI,dword ptr [EBX + 0x60] */
    {   /* 009330d7 INC EDI */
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
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 009330d8 MOV dword ptr [ESP + 0x40],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[7]));  /* 009330dc MOV dword ptr [EBX + 0x60],EDI */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 009330df MOV ESI,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 009330e3 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x40u);  /* 009330e6 LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 009330ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009330eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 009330ec LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 009330ef MOV dword ptr [ESP + 0x30],0x0 */
    {   /* 009330f7 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x9330fcu);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x9330f7u; recomp_jump(c, 0x9330fcu); return;
}
__attribute__((noinline)) void fn_009330fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 009330fc MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 009330ff DEC EAX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 00933100 MOV dword ptr [ESP + 0x28],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 00933108 MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x93310bu; recomp_jump(c, 0x933114u); return; }  /* 0093310b JNE 0x933114 */
    c->eip = 0x93310bu; recomp_jump(c, 0x93310du); return;
}
__attribute__((noinline)) void fn_0093310d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0093310d MOV ECX,EBX */
    {   /* 0093310f CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x933114u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x93310fu; recomp_jump(c, 0x933114u); return;
}
__attribute__((noinline)) void fn_00933114(X86 *RECOMP_CTX c) {
    {   /* 00933114 INC dword ptr [ESI + 0x38] */
        uint32_t ad_ = (c->r[6] + 0x38u);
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
    c->eip = 0x933114u; recomp_jump(c, 0x933117u); return;
}
__attribute__((noinline)) void fn_00933117(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00933117 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0093311b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093311c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093311d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093311e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093311f MOV dword ptr FS:[0x0],ECX */
    {   /* 00933126 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00933129 RET 0x14 */
}
__attribute__((noinline)) void fn_00933130(X86 *RECOMP_CTX c) {
    {   /* 00933130 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933131 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00933132 MOV ESI,ECX */
    {   /* 00933134 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00933136 PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 0093313b MOV dword ptr [ESI],0x9fba10 */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 00933141 MOV dword ptr [ESI + 0x4],EBX */
    {   /* 00933144 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x93314au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933144u; recomp_jump(c, 0x93314au); return;
}
__attribute__((noinline)) void fn_0093314a(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa5f44cu));  /* 0093314a MOV dword ptr [ESI],0xa5f44c */
    wr8((c->r[6] + 0x8u), (uint8_t)(0x1u));  /* 00933150 MOV byte ptr [ESI + 0x8],0x1 */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 00933154 MOV dword ptr [ESI + 0xc],EBX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 00933157 MOV dword ptr [ESI + 0x14],EBX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[3]));  /* 0093315a MOV dword ptr [ESI + 0x18],EBX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 0093315d MOV dword ptr [ESI + 0x1c],EBX */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[3]));  /* 00933160 MOV dword ptr [ESI + 0x20],EBX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 00933163 MOV dword ptr [ESI + 0x24],EBX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 00933166 MOV dword ptr [ESI + 0x28],EBX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[3]));  /* 00933169 MOV dword ptr [ESI + 0x2c],EBX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[3]));  /* 0093316c MOV dword ptr [ESI + 0x30],EBX */
    wr8((c->r[6] + 0x34u), (uint8_t)((uint8_t)c->r[3]));  /* 0093316f MOV byte ptr [ESI + 0x34],BL */
    {   /* 00933172 CMP byte ptr [0xae72fb],BL */
        uint32_t ad_ = 0xae72fbu;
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
    if (!c->eflags_zf) { c->eip = 0x933178u; recomp_jump(c, 0x93317fu); return; }  /* 00933178 JNE 0x93317f */
    c->eip = 0x933178u; recomp_jump(c, 0x93317au); return;
}
__attribute__((noinline)) void fn_0093317a(X86 *RECOMP_CTX c) {
    {   /* 0093317a CALL 0x6e8b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x93317fu);
        recomp_call(c, 0x6e8b80u);
    }
    c->eip = 0x93317au; recomp_jump(c, 0x93317fu); return;
}
__attribute__((noinline)) void fn_0093317f(X86 *RECOMP_CTX c) {
    {   /* 0093317f CMP byte ptr [0xae72fc],BL */
        uint32_t ad_ = 0xae72fcu;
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
    if (!c->eflags_zf) { c->eip = 0x933185u; recomp_jump(c, 0x93318cu); return; }  /* 00933185 JNE 0x93318c */
    c->eip = 0x933185u; recomp_jump(c, 0x933187u); return;
}
__attribute__((noinline)) void fn_00933187(X86 *RECOMP_CTX c) {
    {   /* 00933187 CALL 0x6e8c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x93318cu);
        recomp_call(c, 0x6e8c80u);
    }
    c->eip = 0x933187u; recomp_jump(c, 0x93318cu); return;
}
__attribute__((noinline)) void fn_0093318c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0093318c MOV EAX,ESI */
    {   /* 0093318e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093318f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00933190 RET */
}
__attribute__((noinline)) void fn_009331a0(X86 *RECOMP_CTX c) {
    {   /* 009331a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 009331a1 MOV EBP,dword ptr [ESP + 0x8] */
    {   /* 009331a5 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009331a7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 009331a8 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x9331aau; recomp_jump(c, 0x933218u); return; }  /* 009331aa JE 0x933218 */
    c->eip = 0x9331aau; recomp_jump(c, 0x9331acu); return;
}
__attribute__((noinline)) void fn_009331ac(X86 *RECOMP_CTX c) {
    {   /* 009331ac CMP byte ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    if (c->eflags_zf) { c->eip = 0x9331b0u; recomp_jump(c, 0x933218u); return; }  /* 009331b0 JE 0x933218 */
    c->eip = 0x9331b0u; recomp_jump(c, 0x9331b2u); return;
}
__attribute__((noinline)) void fn_009331b2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 009331b2 MOV EAX,EBP */
    c->r[2] = (c->r[0] + 0x1u);  /* 009331b4 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x9331b4u; recomp_jump(c, 0x9331b7u); return;
}
__attribute__((noinline)) void fn_009331b7(X86 *RECOMP_CTX c) {
L_009331b7: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 009331b7 MOV CL,byte ptr [EAX] */
    {   /* 009331b9 INC EAX */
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
    {   /* 009331ba TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x009331b7u); }  /* 009331bc JNE 0x9331b7 */
    c->eip = 0x9331bcu; recomp_jump(c, 0x9331beu); return;
}
__attribute__((noinline)) void fn_009331be(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 009331be MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 009331c1 SUB EAX,EDX */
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
    {   /* 009331c3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009331c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x1u);  /* 009331c6 LEA EDI,dword ptr [EAX + 0x1] */
    if (c->eflags_zf) { c->eip = 0x9331c9u; recomp_jump(c, 0x9331f1u); return; }  /* 009331c9 JE 0x9331f1 */
    c->eip = 0x9331c9u; recomp_jump(c, 0x9331cbu); return;
}
__attribute__((noinline)) void fn_009331cb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 009331cb MOV EAX,ECX */
    c->r[5] = (c->r[0] + 0x1u);  /* 009331cd LEA EBP,dword ptr [EAX + 0x1] */
    c->eip = 0x9331cdu; recomp_jump(c, 0x9331d0u); return;
}
__attribute__((noinline)) void fn_009331d0(X86 *RECOMP_CTX c) {
L_009331d0: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 009331d0 MOV DL,byte ptr [EAX] */
    {   /* 009331d2 INC EAX */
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
    {   /* 009331d3 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x009331d0u); }  /* 009331d5 JNE 0x9331d0 */
    c->eip = 0x9331d5u; recomp_jump(c, 0x9331d7u); return;
}
__attribute__((noinline)) void fn_009331d7(X86 *RECOMP_CTX c) {
    {   /* 009331d7 SUB EAX,EBP */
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
    {   /* 009331d9 CMP EAX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x9331dbu; recomp_jump(c, 0x9331edu); return; }  /* 009331db JAE 0x9331ed */
    c->eip = 0x9331dbu; recomp_jump(c, 0x9331ddu); return;
}
__attribute__((noinline)) void fn_009331dd(X86 *RECOMP_CTX c) {
    {   /* 009331dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009331de CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9331e3u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x9331deu; recomp_jump(c, 0x9331e3u); return;
}
__attribute__((noinline)) void fn_009331e3(X86 *RECOMP_CTX c) {
    {   /* 009331e3 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 009331e6 MOV dword ptr [ESI + 0xc],0x0 */
    c->eip = 0x9331e6u; recomp_jump(c, 0x9331edu); return;
}
__attribute__((noinline)) void fn_009331ed(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 009331ed MOV EBP,dword ptr [ESP + 0x10] */
    c->eip = 0x9331edu; recomp_jump(c, 0x9331f1u); return;
}
__attribute__((noinline)) void fn_009331f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 009331f1 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 009331f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9331f6u; recomp_jump(c, 0x933204u); return; }  /* 009331f6 JNE 0x933204 */
    c->eip = 0x9331f6u; recomp_jump(c, 0x9331f8u); return;
}
__attribute__((noinline)) void fn_009331f8(X86 *RECOMP_CTX c) {
    {   /* 009331f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009331f9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9331feu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9331f9u; recomp_jump(c, 0x9331feu); return;
}
__attribute__((noinline)) void fn_009331fe(X86 *RECOMP_CTX c) {
    {   /* 009331fe ADD ESP,0x4 */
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
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 00933201 MOV dword ptr [ESI + 0xc],EAX */
    c->eip = 0x933201u; recomp_jump(c, 0x933204u); return;
}
__attribute__((noinline)) void fn_00933204(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00933204 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00933207 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933208 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933209 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093320a CALL 0x4325f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93320fu);
        recomp_call(c, 0x4325f0u);
    }
    c->eip = 0x93320au; recomp_jump(c, 0x93320fu); return;
}
__attribute__((noinline)) void fn_0093320f(X86 *RECOMP_CTX c) {
    {   /* 0093320f ADD ESP,0xc */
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
    {   /* 00933212 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00933213 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00933214 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00933215 RET 0x4 */
}
__attribute__((noinline)) void fn_00933218(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 00933218 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0093321b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093321c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x933221u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93321cu; recomp_jump(c, 0x933221u); return;
}
__attribute__((noinline)) void fn_00933221(X86 *RECOMP_CTX c) {
    {   /* 00933221 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 00933224 MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 0093322b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093322c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093322d RET 0x4 */
}
__attribute__((noinline)) void fn_00933230(X86 *RECOMP_CTX c) {
    {   /* 00933230 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 00933231 MOV EBP,dword ptr [ESP + 0x8] */
    {   /* 00933235 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00933237 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00933238 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x93323au; recomp_jump(c, 0x9332a8u); return; }  /* 0093323a JE 0x9332a8 */
    c->eip = 0x93323au; recomp_jump(c, 0x93323cu); return;
}
__attribute__((noinline)) void fn_0093323c(X86 *RECOMP_CTX c) {
    {   /* 0093323c CMP byte ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    if (c->eflags_zf) { c->eip = 0x933240u; recomp_jump(c, 0x9332a8u); return; }  /* 00933240 JE 0x9332a8 */
    c->eip = 0x933240u; recomp_jump(c, 0x933242u); return;
}
__attribute__((noinline)) void fn_00933242(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 00933242 MOV EAX,EBP */
    c->r[2] = (c->r[0] + 0x1u);  /* 00933244 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x933244u; recomp_jump(c, 0x933247u); return;
}
__attribute__((noinline)) void fn_00933247(X86 *RECOMP_CTX c) {
L_00933247: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00933247 MOV CL,byte ptr [EAX] */
    {   /* 00933249 INC EAX */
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
    {   /* 0093324a TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00933247u); }  /* 0093324c JNE 0x933247 */
    c->eip = 0x93324cu; recomp_jump(c, 0x93324eu); return;
}
__attribute__((noinline)) void fn_0093324e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0093324e MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 00933251 SUB EAX,EDX */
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
    {   /* 00933253 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00933255 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x1u);  /* 00933256 LEA EDI,dword ptr [EAX + 0x1] */
    if (c->eflags_zf) { c->eip = 0x933259u; recomp_jump(c, 0x933281u); return; }  /* 00933259 JE 0x933281 */
    c->eip = 0x933259u; recomp_jump(c, 0x93325bu); return;
}
__attribute__((noinline)) void fn_0093325b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0093325b MOV EAX,ECX */
    c->r[5] = (c->r[0] + 0x1u);  /* 0093325d LEA EBP,dword ptr [EAX + 0x1] */
    c->eip = 0x93325du; recomp_jump(c, 0x933260u); return;
}
__attribute__((noinline)) void fn_00933260(X86 *RECOMP_CTX c) {
L_00933260: ;
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00933260 MOV DL,byte ptr [EAX] */
    {   /* 00933262 INC EAX */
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
    {   /* 00933263 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00933260u); }  /* 00933265 JNE 0x933260 */
    c->eip = 0x933265u; recomp_jump(c, 0x933267u); return;
}
__attribute__((noinline)) void fn_00933267(X86 *RECOMP_CTX c) {
    {   /* 00933267 SUB EAX,EBP */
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
    {   /* 00933269 CMP EAX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x93326bu; recomp_jump(c, 0x93327du); return; }  /* 0093326b JAE 0x93327d */
    c->eip = 0x93326bu; recomp_jump(c, 0x93326du); return;
}
__attribute__((noinline)) void fn_0093326d(X86 *RECOMP_CTX c) {
    {   /* 0093326d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093326e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x933273u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93326eu; recomp_jump(c, 0x933273u); return;
}
__attribute__((noinline)) void fn_00933273(X86 *RECOMP_CTX c) {
    {   /* 00933273 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x24u), (uint32_t)(0x0u));  /* 00933276 MOV dword ptr [ESI + 0x24],0x0 */
    c->eip = 0x933276u; recomp_jump(c, 0x93327du); return;
}
__attribute__((noinline)) void fn_0093327d(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0093327d MOV EBP,dword ptr [ESP + 0x10] */
    c->eip = 0x93327du; recomp_jump(c, 0x933281u); return;
}
__attribute__((noinline)) void fn_00933281(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 00933281 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00933284 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x933286u; recomp_jump(c, 0x933294u); return; }  /* 00933286 JNE 0x933294 */
    c->eip = 0x933286u; recomp_jump(c, 0x933288u); return;
}
__attribute__((noinline)) void fn_00933288(X86 *RECOMP_CTX c) {
    {   /* 00933288 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933289 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93328eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x933289u; recomp_jump(c, 0x93328eu); return;
}
__attribute__((noinline)) void fn_0093328e(X86 *RECOMP_CTX c) {
    {   /* 0093328e ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 00933291 MOV dword ptr [ESI + 0x24],EAX */
    c->eip = 0x933291u; recomp_jump(c, 0x933294u); return;
}
__attribute__((noinline)) void fn_00933294(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 00933294 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00933297 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933298 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933299 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093329a CALL 0x4325f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93329fu);
        recomp_call(c, 0x4325f0u);
    }
    c->eip = 0x93329au; recomp_jump(c, 0x93329fu); return;
}
__attribute__((noinline)) void fn_0093329f(X86 *RECOMP_CTX c) {
    {   /* 0093329f ADD ESP,0xc */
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
    {   /* 009332a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 009332a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 009332a4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 009332a5 RET 0x4 */
}
__attribute__((noinline)) void fn_009332a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 009332a8 MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 009332ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009332ac CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9332b1u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x9332acu; recomp_jump(c, 0x9332b1u); return;
}
__attribute__((noinline)) void fn_009332b1(X86 *RECOMP_CTX c) {
    {   /* 009332b1 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x24u), (uint32_t)(0x0u));  /* 009332b4 MOV dword ptr [ESI + 0x24],0x0 */
    {   /* 009332bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 009332bc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 009332bd RET 0x4 */
}
__attribute__((noinline)) void fn_009332c0(X86 *RECOMP_CTX c) {
    {   /* 009332c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009332c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 009332c2 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[6] = c->r[1];  /* 009332c6 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 009332c8 MOV EAX,dword ptr [ESI] */
    {   /* 009332ca PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(0x0u));  /* 009332cb MOV dword ptr [ESI + 0x24],0x0 */
    {   /* 009332d2 CALL dword ptr [EAX + 0x38] */
        uint32_t t_ = rd32((c->r[0] + 0x38u));
        c->r[4] -= 4; wr32(c->r[4], 0x9332d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9332d2u; recomp_jump(c, 0x9332d5u); return;
}
__attribute__((noinline)) void fn_009332d5(X86 *RECOMP_CTX c) {
    {   /* 009332d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9332d7u; recomp_jump(c, 0x9332e6u); return; }  /* 009332d7 JE 0x9332e6 */
    c->eip = 0x9332d7u; recomp_jump(c, 0x9332d9u); return;
}
__attribute__((noinline)) void fn_009332d9(X86 *RECOMP_CTX c) {
    c->r[0] = 0x80000020u;  /* 009332d9 MOV EAX,0x80000020 */
    {   /* 009332de POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 009332df MOV dword ptr [ESI + 0x24],EAX */
    {   /* 009332e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 009332e3 RET 0x28 */
}
__attribute__((noinline)) void fn_009332e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 009332e6 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = c->r[0];  /* 009332ea MOV ECX,EAX */
    {   /* 009332ec AND ECX,0xf0000000 */
        uint32_t r_ = (c->r[1] & 0xf0000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009332f2 CMP ECX,0x30000000 */
        uint32_t a_ = c->r[1], b_ = 0x30000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9332f8u; recomp_jump(c, 0x933333u); return; }  /* 009332f8 JNE 0x933333 */
    c->eip = 0x9332f8u; recomp_jump(c, 0x9332fau); return;
}
__attribute__((noinline)) void fn_009332fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009332fa MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009332fe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009332ff MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00933303 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00933304 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32(c->r[6]);  /* 00933308 MOV EDX,dword ptr [ESI] */
    {   /* 0093330a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0093330b MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0093330f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00933310 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00933314 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00933315 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00933319 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0093331a MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0093331e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0093331f MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00933323 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933324 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933325 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933326 MOV ECX,ESI */
    {   /* 00933328 CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x93332bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933328u; recomp_jump(c, 0x93332bu); return;
}
__attribute__((noinline)) void fn_0093332b(X86 *RECOMP_CTX c) {
    {   /* 0093332b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 0093332c MOV dword ptr [ESI + 0x24],EAX */
    {   /* 0093332f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 00933330 RET 0x28 */
}
__attribute__((noinline)) void fn_00933333(X86 *RECOMP_CTX c) {
    {   /* 00933333 CMP ECX,0x10000000 */
        uint32_t a_ = c->r[1], b_ = 0x10000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x933339u; recomp_jump(c, 0x933374u); return; }  /* 00933339 JNE 0x933374 */
    c->eip = 0x933339u; recomp_jump(c, 0x93333bu); return;
}
__attribute__((noinline)) void fn_0093333b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0093333b MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0093333f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00933340 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00933344 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00933345 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32(c->r[6]);  /* 00933349 MOV EDX,dword ptr [ESI] */
    {   /* 0093334b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0093334c MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00933350 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00933351 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00933355 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00933356 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0093335a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0093335b MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0093335f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00933360 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00933364 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933365 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933366 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933367 MOV ECX,ESI */
    {   /* 00933369 CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x93336cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933369u; recomp_jump(c, 0x93336cu); return;
}
__attribute__((noinline)) void fn_0093336c(X86 *RECOMP_CTX c) {
    {   /* 0093336c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 0093336d MOV dword ptr [ESI + 0x24],EAX */
    {   /* 00933370 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 00933371 RET 0x28 */
}
__attribute__((noinline)) void fn_00933374(X86 *RECOMP_CTX c) {
    {   /* 00933374 CMP ECX,0x20000000 */
        uint32_t a_ = c->r[1], b_ = 0x20000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93337au; recomp_jump(c, 0x93339bu); return; }  /* 0093337a JNE 0x93339b */
    c->eip = 0x93337au; recomp_jump(c, 0x93337cu); return;
}
__attribute__((noinline)) void fn_0093337c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093337c MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00933380 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32(c->r[6]);  /* 00933384 MOV EDX,dword ptr [ESI] */
    {   /* 00933386 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00933387 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0093338b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093338c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093338d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093338e MOV ECX,ESI */
    {   /* 00933390 CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x933393u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933390u; recomp_jump(c, 0x933393u); return;
}
__attribute__((noinline)) void fn_00933393(X86 *RECOMP_CTX c) {
    {   /* 00933393 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 00933394 MOV dword ptr [ESI + 0x24],EAX */
    {   /* 00933397 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 00933398 RET 0x28 */
}
__attribute__((noinline)) void fn_0093339b(X86 *RECOMP_CTX c) {
    {   /* 0093339b CMP ECX,0x40000000 */
        uint32_t a_ = c->r[1], b_ = 0x40000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9333a1u; recomp_jump(c, 0x9333dcu); return; }  /* 009333a1 JNE 0x9333dc */
    c->eip = 0x9333a1u; recomp_jump(c, 0x9333a3u); return;
}
__attribute__((noinline)) void fn_009333a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009333a3 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009333a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009333a8 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009333ac PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009333ad MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32(c->r[6]);  /* 009333b1 MOV EDX,dword ptr [ESI] */
    {   /* 009333b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009333b4 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009333b8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009333b9 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009333bd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009333be MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009333c2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009333c3 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009333c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009333c8 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009333cc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009333cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009333ce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009333cf MOV ECX,ESI */
    {   /* 009333d1 CALL dword ptr [EDX + 0x28] */
        uint32_t t_ = rd32((c->r[2] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x9333d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9333d1u; recomp_jump(c, 0x9333d4u); return;
}
__attribute__((noinline)) void fn_009333d4(X86 *RECOMP_CTX c) {
    {   /* 009333d4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 009333d5 MOV dword ptr [ESI + 0x24],EAX */
    {   /* 009333d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 009333d9 RET 0x28 */
}
__attribute__((noinline)) void fn_009333dc(X86 *RECOMP_CTX c) {
    {   /* 009333dc CMP ECX,0x50000000 */
        uint32_t a_ = c->r[1], b_ = 0x50000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x9333e2u; recomp_jump(c, 0x933409u); return; }  /* 009333e2 JNE 0x933409 */
    c->eip = 0x9333e2u; recomp_jump(c, 0x9333e4u); return;
}
__attribute__((noinline)) void fn_009333e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 009333e4 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32(c->r[6]);  /* 009333e8 MOV EDX,dword ptr [ESI] */
    {   /* 009333ea PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 009333eb MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 009333ef PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 009333f0 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 009333f4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 009333f5 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 009333f9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009333fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009333fb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009333fc MOV ECX,ESI */
    {   /* 009333fe CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x933401u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9333feu; recomp_jump(c, 0x933401u); return;
}
__attribute__((noinline)) void fn_00933401(X86 *RECOMP_CTX c) {
    {   /* 00933401 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 00933402 MOV dword ptr [ESI + 0x24],EAX */
    {   /* 00933405 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 00933406 RET 0x28 */
}
__attribute__((noinline)) void fn_00933409(X86 *RECOMP_CTX c) {
    {   /* 00933409 CMP ECX,0x60000000 */
        uint32_t a_ = c->r[1], b_ = 0x60000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93340fu; recomp_jump(c, 0x93343cu); return; }  /* 0093340f JNE 0x93343c */
    c->eip = 0x93340fu; recomp_jump(c, 0x933411u); return;
}
__attribute__((noinline)) void fn_00933411(X86 *RECOMP_CTX c) {
    {   /* 00933411 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(c->r[6]);  /* 00933412 MOV EBX,dword ptr [ESI] */
    {   /* 00933414 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933415 CALL 0x8b1b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x93341au);
        recomp_call(c, 0x8b1b50u);
    }
    c->eip = 0x933415u; recomp_jump(c, 0x93341au); return;
}
__attribute__((noinline)) void fn_0093341a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0093341a MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0093341e MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00933422 ADD ESP,0x4 */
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
    {   /* 00933425 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00933426 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0093342a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093342b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093342c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093342d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093342e MOV ECX,ESI */
    {   /* 00933430 CALL dword ptr [EBX + 0x30] */
        uint32_t t_ = rd32((c->r[3] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x933433u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933430u; recomp_jump(c, 0x933433u); return;
}
__attribute__((noinline)) void fn_00933433(X86 *RECOMP_CTX c) {
    {   /* 00933433 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00933434 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 00933435 MOV dword ptr [ESI + 0x24],EAX */
    {   /* 00933438 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 00933439 RET 0x28 */
}
__attribute__((noinline)) void fn_0093343c(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x24u), (uint32_t)(0x80000040u));  /* 0093343c MOV dword ptr [ESI + 0x24],0x80000040 */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 00933443 MOV EAX,dword ptr [ESI + 0x24] */
    {   /* 00933446 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00933447 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 00933448 RET 0x28 */
}
__attribute__((noinline)) void fn_00933450(X86 *RECOMP_CTX c) {
    {   /* 00933450 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933451 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933452 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00933454 MOV EDI,ECX */
    {   /* 00933456 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93345bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x933456u; recomp_jump(c, 0x93345bu); return;
}
__attribute__((noinline)) void fn_0093345b(X86 *RECOMP_CTX c) {
    {   /* 0093345b ADD ESP,0x4 */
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
    {   /* 0093345e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x933460u; recomp_jump(c, 0x93346du); return; }  /* 00933460 JE 0x93346d */
    c->eip = 0x933460u; recomp_jump(c, 0x933462u); return;
}
__attribute__((noinline)) void fn_00933462(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00933462 MOV ECX,EAX */
    {   /* 00933464 CALL 0x933130 */
        c->r[4] -= 4; wr32(c->r[4], 0x933469u);
        recomp_call(c, 0x933130u);
    }
    c->eip = 0x933464u; recomp_jump(c, 0x933469u); return;
}
__attribute__((noinline)) void fn_00933469(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00933469 MOV ESI,EAX */
    c->eip = 0x93346bu; recomp_jump(c, 0x93346fu); return;  /* 0093346b JMP 0x93346f */
}
__attribute__((noinline)) void fn_0093346d(X86 *RECOMP_CTX c) {
    {   /* 0093346d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93346du; recomp_jump(c, 0x93346fu); return;
}
__attribute__((noinline)) void fn_0093346f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0093346f MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00933473 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933474 MOV ECX,ESI */
    {   /* 00933476 CALL 0x9331a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93347bu);
        recomp_call(c, 0x9331a0u);
    }
    c->eip = 0x933476u; recomp_jump(c, 0x93347bu); return;
}
__attribute__((noinline)) void fn_0093347b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093347b MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0093347f MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 00933483 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[1]));  /* 00933487 MOV dword ptr [ESI + 0x18],ECX */
    {   /* 0093348a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093348b MOV ECX,ESI */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[2]));  /* 0093348d MOV dword ptr [ESI + 0x1c],EDX */
    {   /* 00933490 CALL 0x933230 */
        c->r[4] -= 4; wr32(c->r[4], 0x933495u);
        recomp_call(c, 0x933230u);
    }
    c->eip = 0x933490u; recomp_jump(c, 0x933495u); return;
}
__attribute__((noinline)) void fn_00933495(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x14u), (uint32_t)(0x20000000u));  /* 00933495 MOV dword ptr [ESI + 0x14],0x20000000 */
    c->r[2] = rd32(c->r[7]);  /* 0093349c MOV EDX,dword ptr [EDI] */
    {   /* 0093349e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093349f MOV ECX,EDI */
    {   /* 009334a1 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x9334a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9334a1u; recomp_jump(c, 0x9334a4u); return;
}
__attribute__((noinline)) void fn_009334a4(X86 *RECOMP_CTX c) {
    {   /* 009334a4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x24u), (uint32_t)(c->r[0]));  /* 009334a6 MOV dword ptr [EDI + 0x24],EAX */
    if (!c->eflags_zf) { c->eip = 0x9334a9u; recomp_jump(c, 0x9334bbu); return; }  /* 009334a9 JNE 0x9334bb */
    c->eip = 0x9334a9u; recomp_jump(c, 0x9334abu); return;
}
__attribute__((noinline)) void fn_009334ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 009334ab MOV EAX,dword ptr [EDI] */
    {   /* 009334ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009334ae MOV ECX,EDI */
    {   /* 009334b0 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x9334b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9334b0u; recomp_jump(c, 0x9334b3u); return;
}
__attribute__((noinline)) void fn_009334b3(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x24u), (uint32_t)(c->r[0]));  /* 009334b3 MOV dword ptr [EDI + 0x24],EAX */
    {   /* 009334b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 009334b7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 009334b8 RET 0x10 */
}
__attribute__((noinline)) void fn_009334bb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 009334bb MOV EDX,dword ptr [ESI] */
    {   /* 009334bd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009334bf MOV ECX,ESI */
    {   /* 009334c1 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x9334c3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9334c1u; recomp_jump(c, 0x9334c3u); return;
}
__attribute__((noinline)) void fn_009334c3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 009334c3 MOV EAX,dword ptr [EDI + 0x24] */
    {   /* 009334c6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 009334c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 009334c8 RET 0x10 */
}
__attribute__((noinline)) void fn_009334d0(X86 *RECOMP_CTX c) {
    {   /* 009334d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009334d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009334d2 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 009334d4 MOV EDI,ECX */
    {   /* 009334d6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9334dbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9334d6u; recomp_jump(c, 0x9334dbu); return;
}
__attribute__((noinline)) void fn_009334db(X86 *RECOMP_CTX c) {
    {   /* 009334db ADD ESP,0x4 */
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
    {   /* 009334de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9334e0u; recomp_jump(c, 0x9334edu); return; }  /* 009334e0 JE 0x9334ed */
    c->eip = 0x9334e0u; recomp_jump(c, 0x9334e2u); return;
}
__attribute__((noinline)) void fn_009334e2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 009334e2 MOV ECX,EAX */
    {   /* 009334e4 CALL 0x933130 */
        c->r[4] -= 4; wr32(c->r[4], 0x9334e9u);
        recomp_call(c, 0x933130u);
    }
    c->eip = 0x9334e4u; recomp_jump(c, 0x9334e9u); return;
}
__attribute__((noinline)) void fn_009334e9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 009334e9 MOV ESI,EAX */
    c->eip = 0x9334ebu; recomp_jump(c, 0x9334efu); return;  /* 009334eb JMP 0x9334ef */
}
__attribute__((noinline)) void fn_009334ed(X86 *RECOMP_CTX c) {
    {   /* 009334ed XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9334edu; recomp_jump(c, 0x9334efu); return;
}
__attribute__((noinline)) void fn_009334ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 009334ef MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 009334f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009334f4 MOV ECX,ESI */
    {   /* 009334f6 CALL 0x9331a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9334fbu);
        recomp_call(c, 0x9331a0u);
    }
    c->eip = 0x9334f6u; recomp_jump(c, 0x9334fbu); return;
}
__attribute__((noinline)) void fn_009334fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009334fb MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 009334ff MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00933503 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00933507 AND ECX,0xfffffff */
        uint32_t r_ = (c->r[1] & 0xfffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093350d OR ECX,0x30000000 */
        uint32_t r_ = (c->r[1] | 0x30000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[1]));  /* 00933513 MOV dword ptr [ESI + 0x14],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00933516 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[2]));  /* 0093351a MOV dword ptr [ESI + 0x18],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0093351d MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 00933521 MOV dword ptr [ESI + 0x20],ECX */
    {   /* 00933524 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933525 MOV ECX,ESI */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 00933527 MOV dword ptr [ESI + 0x1c],EAX */
    {   /* 0093352a CALL 0x933230 */
        c->r[4] -= 4; wr32(c->r[4], 0x93352fu);
        recomp_call(c, 0x933230u);
    }
    c->eip = 0x93352au; recomp_jump(c, 0x93352fu); return;
}
__attribute__((noinline)) void fn_0093352f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0093352f MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 00933533 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x933535u; recomp_jump(c, 0x93354eu); return; }  /* 00933535 JE 0x93354e */
    c->eip = 0x933535u; recomp_jump(c, 0x933537u); return;
}
__attribute__((noinline)) void fn_00933537(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00933537 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0093353b MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0093353f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933540 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00933541 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 00933545 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933546 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933547 MOV ECX,ESI */
    {   /* 00933549 CALL 0x8b1af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93354eu);
        recomp_call(c, 0x8b1af0u);
    }
    c->eip = 0x933549u; recomp_jump(c, 0x93354eu); return;
}
__attribute__((noinline)) void fn_0093354e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0093354e MOV EDX,dword ptr [EDI] */
    {   /* 00933550 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00933551 MOV ECX,EDI */
    {   /* 00933553 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x933556u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933553u; recomp_jump(c, 0x933556u); return;
}
__attribute__((noinline)) void fn_00933556(X86 *RECOMP_CTX c) {
    {   /* 00933556 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x24u), (uint32_t)(c->r[0]));  /* 00933558 MOV dword ptr [EDI + 0x24],EAX */
    if (c->eflags_zf) { c->eip = 0x93355bu; recomp_jump(c, 0x933565u); return; }  /* 0093355b JE 0x933565 */
    c->eip = 0x93355bu; recomp_jump(c, 0x93355du); return;
}
__attribute__((noinline)) void fn_0093355d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093355d MOV EAX,dword ptr [ESI] */
    {   /* 0093355f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933561 MOV ECX,ESI */
    {   /* 00933563 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x933565u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933563u; recomp_jump(c, 0x933565u); return;
}
__attribute__((noinline)) void fn_00933565(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 00933565 MOV EAX,dword ptr [EDI + 0x24] */
    {   /* 00933568 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00933569 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 0093356a RET 0x28 */
}
__attribute__((noinline)) void fn_00933570(X86 *RECOMP_CTX c) {
    {   /* 00933570 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933571 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933572 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933573 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933574 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00933576 MOV EBX,ECX */
    {   /* 00933578 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93357du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x933578u; recomp_jump(c, 0x93357du); return;
}
__attribute__((noinline)) void fn_0093357d(X86 *RECOMP_CTX c) {
    {   /* 0093357d ADD ESP,0x4 */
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
    {   /* 00933580 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x933582u; recomp_jump(c, 0x93358fu); return; }  /* 00933582 JE 0x93358f */
    c->eip = 0x933582u; recomp_jump(c, 0x933584u); return;
}
__attribute__((noinline)) void fn_00933584(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00933584 MOV ECX,EAX */
    {   /* 00933586 CALL 0x933130 */
        c->r[4] -= 4; wr32(c->r[4], 0x93358bu);
        recomp_call(c, 0x933130u);
    }
    c->eip = 0x933586u; recomp_jump(c, 0x93358bu); return;
}
__attribute__((noinline)) void fn_0093358b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0093358b MOV ESI,EAX */
    c->eip = 0x93358du; recomp_jump(c, 0x933591u); return;  /* 0093358d JMP 0x933591 */
}
__attribute__((noinline)) void fn_0093358f(X86 *RECOMP_CTX c) {
    {   /* 0093358f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93358fu; recomp_jump(c, 0x933591u); return;
}
__attribute__((noinline)) void fn_00933591(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 00933591 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 00933595 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933596 MOV ECX,ESI */
    {   /* 00933598 CALL 0x9331a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93359du);
        recomp_call(c, 0x9331a0u);
    }
    c->eip = 0x933598u; recomp_jump(c, 0x93359du); return;
}
__attribute__((noinline)) void fn_0093359d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0093359d MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 009335a1 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 009335a5 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 009335a9 MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 009335ad MOV dword ptr [ESI + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 009335b0 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 009335b4 AND EDI,0xfffffff */
        uint32_t r_ = (c->r[7] & 0xfffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 009335ba MOV dword ptr [ESI + 0x1c],ECX */
    {   /* 009335bd OR EDI,0x40000000 */
        uint32_t r_ = (c->r[7] | 0x40000000u) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 009335c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009335c4 MOV ECX,ESI */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[7]));  /* 009335c6 MOV dword ptr [ESI + 0x14],EDI */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[2]));  /* 009335c9 MOV dword ptr [ESI + 0x20],EDX */
    {   /* 009335cc CALL 0x933230 */
        c->r[4] -= 4; wr32(c->r[4], 0x9335d1u);
        recomp_call(c, 0x933230u);
    }
    c->eip = 0x9335ccu; recomp_jump(c, 0x9335d1u); return;
}
__attribute__((noinline)) void fn_009335d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 009335d1 MOV ECX,dword ptr [ESP + 0x38] */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 009335d5 MOV EDX,dword ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 009335d9 MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 009335dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 009335de MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 009335e2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009335e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009335e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009335e5 MOV ECX,ESI */
    {   /* 009335e7 CALL 0x8b1af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9335ecu);
        recomp_call(c, 0x8b1af0u);
    }
    c->eip = 0x9335e7u; recomp_jump(c, 0x9335ecu); return;
}
__attribute__((noinline)) void fn_009335ec(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 009335ec MOV EDX,dword ptr [EBX] */
    {   /* 009335ee PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 009335ef MOV ECX,EBX */
    {   /* 009335f1 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x9335f4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9335f1u; recomp_jump(c, 0x9335f4u); return;
}
__attribute__((noinline)) void fn_009335f4(X86 *RECOMP_CTX c) {
    {   /* 009335f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x24u), (uint32_t)(c->r[0]));  /* 009335f6 MOV dword ptr [EBX + 0x24],EAX */
    if (c->eflags_zf) { c->eip = 0x9335f9u; recomp_jump(c, 0x93360du); return; }  /* 009335f9 JE 0x93360d */
    c->eip = 0x9335f9u; recomp_jump(c, 0x9335fbu); return;
}
__attribute__((noinline)) void fn_009335fb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 009335fb MOV EAX,dword ptr [ESI] */
    {   /* 009335fd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009335ff MOV ECX,ESI */
    {   /* 00933601 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x933603u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x933601u; recomp_jump(c, 0x933603u); return;
}
__attribute__((noinline)) void fn_00933603(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 00933603 MOV EAX,dword ptr [EBX + 0x24] */
    {   /* 00933606 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00933607 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00933608 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00933609 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 0093360a RET 0x28 */
}
__attribute__((noinline)) void fn_0093360d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae72fbu)) & 0xffu);  /* 0093360d MOV AL,byte ptr [0xae72fb] */
    {   /* 00933612 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x933614u; recomp_jump(c, 0x93361bu); return; }  /* 00933614 JNE 0x93361b */
    c->eip = 0x933614u; recomp_jump(c, 0x933616u); return;
}
__attribute__((noinline)) void fn_00933616(X86 *RECOMP_CTX c) {
    {   /* 00933616 CALL 0x6e8b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x93361bu);
        recomp_call(c, 0x6e8b80u);
    }
    c->eip = 0x933616u; recomp_jump(c, 0x93361bu); return;
}
__attribute__((noinline)) void fn_0093361b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0093361b MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0093361f MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 00933623 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933624 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933625 AND EDI,0xff */
        uint32_t r_ = (c->r[7] & 0xffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[7] * 4u + 0xae7278u));  /* 0093362b MOV EAX,dword ptr [EDI*0x4 + 0xae7278] */
    {   /* 00933632 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933633 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933634 CALL 0x6e1b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x933639u);
        recomp_call(c, 0x6e1b50u);
    }
    c->eip = 0x933634u; recomp_jump(c, 0x933639u); return;
}
__attribute__((noinline)) void fn_00933639(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 00933639 MOV EAX,dword ptr [EBX + 0x24] */
    {   /* 0093363c ADD ESP,0x10 */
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
    {   /* 0093363f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00933640 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00933641 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00933642 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 44u; recomp_return(c); return;  /* 00933643 RET 0x28 */
}
__attribute__((noinline)) void fn_00933650(X86 *RECOMP_CTX c) {
    {   /* 00933650 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933651 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933652 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00933654 MOV EDI,ECX */
    {   /* 00933656 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93365bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x933656u; recomp_jump(c, 0x93365bu); return;
}
__attribute__((noinline)) void fn_0093365b(X86 *RECOMP_CTX c) {
    {   /* 0093365b ADD ESP,0x4 */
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
    {   /* 0093365e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x933660u; recomp_jump(c, 0x93366du); return; }  /* 00933660 JE 0x93366d */
    c->eip = 0x933660u; recomp_jump(c, 0x933662u); return;
}
__attribute__((noinline)) void fn_00933662(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00933662 MOV ECX,EAX */
    {   /* 00933664 CALL 0x933130 */
        c->r[4] -= 4; wr32(c->r[4], 0x933669u);
        recomp_call(c, 0x933130u);
    }
    c->eip = 0x933664u; recomp_jump(c, 0x933669u); return;
}
__attribute__((noinline)) void fn_00933669(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00933669 MOV ESI,EAX */
    c->eip = 0x93366bu; recomp_jump(c, 0x93366fu); return;  /* 0093366b JMP 0x93366f */
}
__attribute__((noinline)) void fn_0093366d(X86 *RECOMP_CTX c) {
    {   /* 0093366d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93366du; recomp_jump(c, 0x93366fu); return;
}
__attribute__((noinline)) void fn_0093366f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0093366f MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00933673 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933674 MOV ECX,ESI */
    {   /* 00933676 CALL 0x9331a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93367bu);
        recomp_call(c, 0x9331a0u);
    }
    c->eip = 0x933676u; recomp_jump(c, 0x93367bu); return;
}
__attribute__((noinline)) void fn_0093367b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093367b MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0093367f MOV EDX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00933683 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00933687 AND ECX,0xfffffff */
        uint32_t r_ = (c->r[1] & 0xfffffffu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093368d OR ECX,0x50000000 */
        uint32_t r_ = (c->r[1] | 0x50000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[1]));  /* 00933693 MOV dword ptr [ESI + 0x14],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00933696 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[2]));  /* 0093369a MOV dword ptr [ESI + 0x18],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0093369d MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[1]));  /* 009336a1 MOV dword ptr [ESI + 0x20],ECX */
    {   /* 009336a4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009336a5 MOV ECX,ESI */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 009336a7 MOV dword ptr [ESI + 0x1c],EAX */
    {   /* 009336aa CALL 0x933230 */
        c->r[4] -= 4; wr32(c->r[4], 0x9336afu);
        recomp_call(c, 0x933230u);
    }
    c->eip = 0x9336aau; recomp_jump(c, 0x9336afu); return;
}
__attribute__((noinline)) void fn_009336af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 009336af MOV EAX,dword ptr [EDI] */
    {   /* 009336b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 009336b2 MOV ECX,EDI */
    {   /* 009336b4 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x9336b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9336b4u; recomp_jump(c, 0x9336b7u); return;
}
__attribute__((noinline)) void fn_009336b7(X86 *RECOMP_CTX c) {
    {   /* 009336b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x24u), (uint32_t)(c->r[0]));  /* 009336b9 MOV dword ptr [EDI + 0x24],EAX */
    if (c->eflags_zf) { c->eip = 0x9336bcu; recomp_jump(c, 0x9336c6u); return; }  /* 009336bc JE 0x9336c6 */
    c->eip = 0x9336bcu; recomp_jump(c, 0x9336beu); return;
}
__attribute__((noinline)) void fn_009336be(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 009336be MOV EDX,dword ptr [ESI] */
    {   /* 009336c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009336c2 MOV ECX,ESI */
    {   /* 009336c4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x9336c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9336c4u; recomp_jump(c, 0x9336c6u); return;
}
__attribute__((noinline)) void fn_009336c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 009336c6 MOV EAX,dword ptr [EDI + 0x24] */
    {   /* 009336c9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 009336ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 009336cb RET 0x18 */
}
__attribute__((noinline)) void fn_009336d0(X86 *RECOMP_CTX c) {
    {   /* 009336d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009336d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009336d2 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 009336d4 MOV EDI,ECX */
    {   /* 009336d6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9336dbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x9336d6u; recomp_jump(c, 0x9336dbu); return;
}
__attribute__((noinline)) void fn_009336db(X86 *RECOMP_CTX c) {
    {   /* 009336db ADD ESP,0x4 */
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
    {   /* 009336de TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9336e0u; recomp_jump(c, 0x9336edu); return; }  /* 009336e0 JE 0x9336ed */
    c->eip = 0x9336e0u; recomp_jump(c, 0x9336e2u); return;
}
__attribute__((noinline)) void fn_009336e2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 009336e2 MOV ECX,EAX */
    {   /* 009336e4 CALL 0x933130 */
        c->r[4] -= 4; wr32(c->r[4], 0x9336e9u);
        recomp_call(c, 0x933130u);
    }
    c->eip = 0x9336e4u; recomp_jump(c, 0x9336e9u); return;
}
__attribute__((noinline)) void fn_009336e9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 009336e9 MOV ESI,EAX */
    c->eip = 0x9336ebu; recomp_jump(c, 0x9336efu); return;  /* 009336eb JMP 0x9336ef */
}
__attribute__((noinline)) void fn_009336ed(X86 *RECOMP_CTX c) {
    {   /* 009336ed XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x9336edu; recomp_jump(c, 0x9336efu); return;
}
__attribute__((noinline)) void fn_009336ef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 009336ef MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 009336f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 009336f4 MOV ECX,ESI */
    {   /* 009336f6 CALL 0x9331a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9336fbu);
        recomp_call(c, 0x9331a0u);
    }
    c->eip = 0x9336f6u; recomp_jump(c, 0x9336fbu); return;
}
__attribute__((noinline)) void fn_009336fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 009336fb MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 009336ff MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 00933703 MOV dword ptr [ESI + 0x1c],ECX */
    {   /* 00933706 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00933707 MOV ECX,ESI */
    {   /* 00933709 CALL 0x933230 */
        c->r[4] -= 4; wr32(c->r[4], 0x93370eu);
        recomp_call(c, 0x933230u);
    }
    c->eip = 0x933709u; recomp_jump(c, 0x93370eu); return;
}
__attribute__((noinline)) void fn_0093370e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0093370e MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00933712 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 00933716 MOV dword ptr [ESI + 0x18],EAX */
    c->r[2] = (uint32_t)(rd16((c->r[1] * 2u + 0xae72d8u)));  /* 00933719 MOVZX EDX,word ptr [ECX*0x2 + 0xae72d8] */
    {   /* 00933721 OR EDX,0x60000000 */
        uint32_t r_ = (c->r[2] | 0x60000000u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[2]));  /* 00933727 MOV dword ptr [ESI + 0x14],EDX */
    c->r[0] = rd32(c->r[7]);  /* 0093372a MOV EAX,dword ptr [EDI] */
    {   /* 0093372c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093372d MOV ECX,EDI */
    {   /* 0093372f CALL dword ptr [EAX + 0x68] */
        uint32_t t_ = rd32((c->r[0] + 0x68u));
        c->r[4] -= 4; wr32(c->r[4], 0x933732u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93372fu; recomp_jump(c, 0x933732u); return;
}
__attribute__((noinline)) void fn_00933732(X86 *RECOMP_CTX c) {
    {   /* 00933732 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x24u), (uint32_t)(c->r[0]));  /* 00933734 MOV dword ptr [EDI + 0x24],EAX */
    if (!c->eflags_zf) { c->eip = 0x933737u; recomp_jump(c, 0x933749u); return; }  /* 00933737 JNE 0x933749 */
    c->eip = 0x933737u; recomp_jump(c, 0x933739u); return;
}
__attribute__((noinline)) void fn_00933739(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00933739 MOV EDX,dword ptr [EDI] */
    {   /* 0093373b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093373c MOV ECX,EDI */
    {   /* 0093373e CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x933741u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93373eu; recomp_jump(c, 0x933741u); return;
}
__attribute__((noinline)) void fn_00933741(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x24u), (uint32_t)(c->r[0]));  /* 00933741 MOV dword ptr [EDI + 0x24],EAX */
    {   /* 00933744 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00933745 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00933746 RET 0x14 */
}
__attribute__((noinline)) void fn_00933749(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00933749 MOV EAX,dword ptr [ESI] */
    {   /* 0093374b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093374d MOV ECX,ESI */
    {   /* 0093374f CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x933751u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93374fu; recomp_jump(c, 0x933751u); return;
}
__attribute__((noinline)) void fn_00933751(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 00933751 MOV EAX,dword ptr [EDI + 0x24] */
    {   /* 00933754 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00933755 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 00933756 RET 0x14 */
}
__attribute__((noinline)) void fn_00933760(X86 *RECOMP_CTX c) {
    {   /* 00933760 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00933761 MOV ESI,ECX */
    {   /* 00933763 CALL 0x933780 */
        c->r[4] -= 4; wr32(c->r[4], 0x933768u);
        recomp_call(c, 0x933780u);
    }
    c->eip = 0x933763u; recomp_jump(c, 0x933768u); return;
}
__attribute__((noinline)) void fn_00933768(X86 *RECOMP_CTX c) {
    {   /* 00933768 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93376du; recomp_jump(c, 0x933778u); return; }  /* 0093376d JE 0x933778 */
    c->eip = 0x93376du; recomp_jump(c, 0x93376fu); return;
}
__attribute__((noinline)) void fn_0093376f(X86 *RECOMP_CTX c) {
    {   /* 0093376f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933770 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x933775u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x933770u; recomp_jump(c, 0x933775u); return;
}
__attribute__((noinline)) void fn_00933775(X86 *RECOMP_CTX c) {
    {   /* 00933775 ADD ESP,0x4 */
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
    c->eip = 0x933775u; recomp_jump(c, 0x933778u); return;
}
__attribute__((noinline)) void fn_00933778(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00933778 MOV EAX,ESI */
    {   /* 0093377a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093377b RET 0x4 */
}
__attribute__((noinline)) void fn_00933780(X86 *RECOMP_CTX c) {
    {   /* 00933780 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00933781 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00933783 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 00933786 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa5f44cu));  /* 00933787 MOV dword ptr [ESI],0xa5f44c */
    {   /* 0093378d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x933792u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93378du; recomp_jump(c, 0x933792u); return;
}
__attribute__((noinline)) void fn_00933792(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 00933792 MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 00933795 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00933796 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93379bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x933796u; recomp_jump(c, 0x93379bu); return;
}
__attribute__((noinline)) void fn_0093379b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x34u))) & 0xffu);  /* 0093379b MOV AL,byte ptr [ESI + 0x34] */
    {   /* 0093379e ADD ESP,0x8 */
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
    {   /* 009337a1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x9337a3u; recomp_jump(c, 0x9337b1u); return; }  /* 009337a3 JE 0x9337b1 */
    c->eip = 0x9337a3u; recomp_jump(c, 0x9337a5u); return;
}
__attribute__((noinline)) void fn_009337a5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 009337a5 MOV EDX,dword ptr [ESI + 0x30] */
    {   /* 009337a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009337a9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9337aeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x9337a9u; recomp_jump(c, 0x9337aeu); return;
}
__attribute__((noinline)) void fn_009337ae(X86 *RECOMP_CTX c) {
    {   /* 009337ae ADD ESP,0x4 */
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
    c->eip = 0x9337aeu; recomp_jump(c, 0x9337b1u); return;
}
__attribute__((noinline)) void fn_009337b1(X86 *RECOMP_CTX c) {
    {   /* 009337b1 PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 009337b6 MOV dword ptr [ESI],0x9fba10 */
    {   /* 009337bc CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x9337c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9337bcu; recomp_jump(c, 0x9337c2u); return;
}
__attribute__((noinline)) void fn_009337c2(X86 *RECOMP_CTX c) {
    {   /* 009337c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009337c3 RET */
}
bool unit_00930006(X86* c, uint32_t va) {
    switch (va) {
    case 0x930006: fn_00930006(c); return true;
    case 0x930010: fn_00930010(c); return true;
    case 0x930022: fn_00930022(c); return true;
    case 0x93002f: fn_0093002f(c); return true;
    case 0x930040: fn_00930040(c); return true;
    case 0x930045: fn_00930045(c); return true;
    case 0x930055: fn_00930055(c); return true;
    case 0x930064: fn_00930064(c); return true;
    case 0x93006e: fn_0093006e(c); return true;
    case 0x930080: fn_00930080(c); return true;
    case 0x93008d: fn_0093008d(c); return true;
    case 0x93009e: fn_0093009e(c); return true;
    case 0x9300a3: fn_009300a3(c); return true;
    case 0x9300b3: fn_009300b3(c); return true;
    case 0x9300c0: fn_009300c0(c); return true;
    case 0x9300ca: fn_009300ca(c); return true;
    case 0x9300dc: fn_009300dc(c); return true;
    case 0x9300e9: fn_009300e9(c); return true;
    case 0x9300fa: fn_009300fa(c); return true;
    case 0x9300ff: fn_009300ff(c); return true;
    case 0x93010f: fn_0093010f(c); return true;
    case 0x93011c: fn_0093011c(c); return true;
    case 0x930126: fn_00930126(c); return true;
    case 0x930138: fn_00930138(c); return true;
    case 0x930145: fn_00930145(c); return true;
    case 0x930156: fn_00930156(c); return true;
    case 0x93015b: fn_0093015b(c); return true;
    case 0x93016d: fn_0093016d(c); return true;
    case 0x930179: fn_00930179(c); return true;
    case 0x930186: fn_00930186(c); return true;
    case 0x930190: fn_00930190(c); return true;
    case 0x9301a2: fn_009301a2(c); return true;
    case 0x9301af: fn_009301af(c); return true;
    case 0x9301c0: fn_009301c0(c); return true;
    case 0x9301c5: fn_009301c5(c); return true;
    case 0x9301d5: fn_009301d5(c); return true;
    case 0x9301e2: fn_009301e2(c); return true;
    case 0x9301ec: fn_009301ec(c); return true;
    case 0x9301fe: fn_009301fe(c); return true;
    case 0x93020b: fn_0093020b(c); return true;
    case 0x93021c: fn_0093021c(c); return true;
    case 0x930221: fn_00930221(c); return true;
    case 0x930231: fn_00930231(c); return true;
    case 0x93023e: fn_0093023e(c); return true;
    case 0x93024c: fn_0093024c(c); return true;
    case 0x930253: fn_00930253(c); return true;
    case 0x93025e: fn_0093025e(c); return true;
    case 0x930265: fn_00930265(c); return true;
    case 0x93026a: fn_0093026a(c); return true;
    case 0x93026d: fn_0093026d(c); return true;
    case 0x93027b: fn_0093027b(c); return true;
    case 0x930282: fn_00930282(c); return true;
    case 0x930287: fn_00930287(c); return true;
    case 0x93028a: fn_0093028a(c); return true;
    case 0x930298: fn_00930298(c); return true;
    case 0x93029f: fn_0093029f(c); return true;
    case 0x9302a4: fn_009302a4(c); return true;
    case 0x9302a7: fn_009302a7(c); return true;
    case 0x9302b5: fn_009302b5(c); return true;
    case 0x9302bc: fn_009302bc(c); return true;
    case 0x9302c1: fn_009302c1(c); return true;
    case 0x9302c4: fn_009302c4(c); return true;
    case 0x9302d2: fn_009302d2(c); return true;
    case 0x9302d9: fn_009302d9(c); return true;
    case 0x9302de: fn_009302de(c); return true;
    case 0x9302e1: fn_009302e1(c); return true;
    case 0x9302ef: fn_009302ef(c); return true;
    case 0x9302f6: fn_009302f6(c); return true;
    case 0x9302fb: fn_009302fb(c); return true;
    case 0x9302fe: fn_009302fe(c); return true;
    case 0x93030c: fn_0093030c(c); return true;
    case 0x930313: fn_00930313(c); return true;
    case 0x930318: fn_00930318(c); return true;
    case 0x93031b: fn_0093031b(c); return true;
    case 0x930329: fn_00930329(c); return true;
    case 0x930330: fn_00930330(c); return true;
    case 0x930335: fn_00930335(c); return true;
    case 0x930338: fn_00930338(c); return true;
    case 0x930346: fn_00930346(c); return true;
    case 0x930382: fn_00930382(c); return true;
    case 0x93038f: fn_0093038f(c); return true;
    case 0x930399: fn_00930399(c); return true;
    case 0x9303ab: fn_009303ab(c); return true;
    case 0x9303b8: fn_009303b8(c); return true;
    case 0x9303c9: fn_009303c9(c); return true;
    case 0x9303ce: fn_009303ce(c); return true;
    case 0x9303de: fn_009303de(c); return true;
    case 0x9303ed: fn_009303ed(c); return true;
    case 0x9303f7: fn_009303f7(c); return true;
    case 0x930409: fn_00930409(c); return true;
    case 0x930416: fn_00930416(c); return true;
    case 0x930427: fn_00930427(c); return true;
    case 0x93042c: fn_0093042c(c); return true;
    case 0x93043c: fn_0093043c(c); return true;
    case 0x930449: fn_00930449(c); return true;
    case 0x930453: fn_00930453(c); return true;
    case 0x930465: fn_00930465(c); return true;
    case 0x930472: fn_00930472(c); return true;
    case 0x930483: fn_00930483(c); return true;
    case 0x930488: fn_00930488(c); return true;
    case 0x930498: fn_00930498(c); return true;
    case 0x9304a5: fn_009304a5(c); return true;
    case 0x9304af: fn_009304af(c); return true;
    case 0x9304c1: fn_009304c1(c); return true;
    case 0x9304ce: fn_009304ce(c); return true;
    case 0x9304df: fn_009304df(c); return true;
    case 0x9304e4: fn_009304e4(c); return true;
    case 0x9304f6: fn_009304f6(c); return true;
    case 0x930502: fn_00930502(c); return true;
    case 0x93050f: fn_0093050f(c); return true;
    case 0x930519: fn_00930519(c); return true;
    case 0x93052b: fn_0093052b(c); return true;
    case 0x930538: fn_00930538(c); return true;
    case 0x930549: fn_00930549(c); return true;
    case 0x93054e: fn_0093054e(c); return true;
    case 0x93055e: fn_0093055e(c); return true;
    case 0x93056b: fn_0093056b(c); return true;
    case 0x930575: fn_00930575(c); return true;
    case 0x930587: fn_00930587(c); return true;
    case 0x930594: fn_00930594(c); return true;
    case 0x9305a5: fn_009305a5(c); return true;
    case 0x9305aa: fn_009305aa(c); return true;
    case 0x9305ba: fn_009305ba(c); return true;
    case 0x9305c7: fn_009305c7(c); return true;
    case 0x9305d5: fn_009305d5(c); return true;
    case 0x9305dc: fn_009305dc(c); return true;
    case 0x9305e7: fn_009305e7(c); return true;
    case 0x9305ee: fn_009305ee(c); return true;
    case 0x9305f3: fn_009305f3(c); return true;
    case 0x9305f6: fn_009305f6(c); return true;
    case 0x930604: fn_00930604(c); return true;
    case 0x93060b: fn_0093060b(c); return true;
    case 0x930610: fn_00930610(c); return true;
    case 0x930613: fn_00930613(c); return true;
    case 0x930621: fn_00930621(c); return true;
    case 0x930628: fn_00930628(c); return true;
    case 0x93062d: fn_0093062d(c); return true;
    case 0x930630: fn_00930630(c); return true;
    case 0x93063e: fn_0093063e(c); return true;
    case 0x930645: fn_00930645(c); return true;
    case 0x93064a: fn_0093064a(c); return true;
    case 0x93064d: fn_0093064d(c); return true;
    case 0x93065b: fn_0093065b(c); return true;
    case 0x930662: fn_00930662(c); return true;
    case 0x930667: fn_00930667(c); return true;
    case 0x93066a: fn_0093066a(c); return true;
    case 0x930678: fn_00930678(c); return true;
    case 0x93067f: fn_0093067f(c); return true;
    case 0x930684: fn_00930684(c); return true;
    case 0x930687: fn_00930687(c); return true;
    case 0x930695: fn_00930695(c); return true;
    case 0x93069c: fn_0093069c(c); return true;
    case 0x9306a1: fn_009306a1(c); return true;
    case 0x9306a4: fn_009306a4(c); return true;
    case 0x9306b2: fn_009306b2(c); return true;
    case 0x9306b9: fn_009306b9(c); return true;
    case 0x9306be: fn_009306be(c); return true;
    case 0x9306c1: fn_009306c1(c); return true;
    case 0x9306cf: fn_009306cf(c); return true;
    case 0x93070b: fn_0093070b(c); return true;
    case 0x93071b: fn_0093071b(c); return true;
    case 0x930725: fn_00930725(c); return true;
    case 0x930737: fn_00930737(c); return true;
    case 0x930744: fn_00930744(c); return true;
    case 0x930755: fn_00930755(c); return true;
    case 0x93075a: fn_0093075a(c); return true;
    case 0x93076a: fn_0093076a(c); return true;
    case 0x930777: fn_00930777(c); return true;
    case 0x930781: fn_00930781(c); return true;
    case 0x930793: fn_00930793(c); return true;
    case 0x9307a0: fn_009307a0(c); return true;
    case 0x9307b1: fn_009307b1(c); return true;
    case 0x9307b6: fn_009307b6(c); return true;
    case 0x9307c6: fn_009307c6(c); return true;
    case 0x9307d3: fn_009307d3(c); return true;
    case 0x9307dd: fn_009307dd(c); return true;
    case 0x9307ef: fn_009307ef(c); return true;
    case 0x9307fc: fn_009307fc(c); return true;
    case 0x93080d: fn_0093080d(c); return true;
    case 0x930812: fn_00930812(c); return true;
    case 0x930822: fn_00930822(c); return true;
    case 0x93082f: fn_0093082f(c); return true;
    case 0x930839: fn_00930839(c); return true;
    case 0x93084b: fn_0093084b(c); return true;
    case 0x930858: fn_00930858(c); return true;
    case 0x930869: fn_00930869(c); return true;
    case 0x93086e: fn_0093086e(c); return true;
    case 0x93087e: fn_0093087e(c); return true;
    case 0x93088b: fn_0093088b(c); return true;
    case 0x930895: fn_00930895(c); return true;
    case 0x9308a7: fn_009308a7(c); return true;
    case 0x9308b4: fn_009308b4(c); return true;
    case 0x9308c5: fn_009308c5(c); return true;
    case 0x9308ca: fn_009308ca(c); return true;
    case 0x9308da: fn_009308da(c); return true;
    case 0x9308e7: fn_009308e7(c); return true;
    case 0x9308f1: fn_009308f1(c); return true;
    case 0x930903: fn_00930903(c); return true;
    case 0x930910: fn_00930910(c); return true;
    case 0x930921: fn_00930921(c); return true;
    case 0x930926: fn_00930926(c); return true;
    case 0x930936: fn_00930936(c); return true;
    case 0x930947: fn_00930947(c); return true;
    case 0x930951: fn_00930951(c); return true;
    case 0x93095b: fn_0093095b(c); return true;
    case 0x93096d: fn_0093096d(c); return true;
    case 0x93097a: fn_0093097a(c); return true;
    case 0x93098b: fn_0093098b(c); return true;
    case 0x930990: fn_00930990(c); return true;
    case 0x93099f: fn_0093099f(c); return true;
    case 0x9309ab: fn_009309ab(c); return true;
    case 0x9309b5: fn_009309b5(c); return true;
    case 0x9309c7: fn_009309c7(c); return true;
    case 0x9309d4: fn_009309d4(c); return true;
    case 0x9309e5: fn_009309e5(c); return true;
    case 0x9309ea: fn_009309ea(c); return true;
    case 0x9309fa: fn_009309fa(c); return true;
    case 0x930a07: fn_00930a07(c); return true;
    case 0x930a15: fn_00930a15(c); return true;
    case 0x930a1c: fn_00930a1c(c); return true;
    case 0x930a27: fn_00930a27(c); return true;
    case 0x930a2e: fn_00930a2e(c); return true;
    case 0x930a33: fn_00930a33(c); return true;
    case 0x930a36: fn_00930a36(c); return true;
    case 0x930a44: fn_00930a44(c); return true;
    case 0x930a4b: fn_00930a4b(c); return true;
    case 0x930a50: fn_00930a50(c); return true;
    case 0x930a53: fn_00930a53(c); return true;
    case 0x930a61: fn_00930a61(c); return true;
    case 0x930a68: fn_00930a68(c); return true;
    case 0x930a6d: fn_00930a6d(c); return true;
    case 0x930a70: fn_00930a70(c); return true;
    case 0x930a7e: fn_00930a7e(c); return true;
    case 0x930a85: fn_00930a85(c); return true;
    case 0x930a8a: fn_00930a8a(c); return true;
    case 0x930a8d: fn_00930a8d(c); return true;
    case 0x930a9b: fn_00930a9b(c); return true;
    case 0x930aa2: fn_00930aa2(c); return true;
    case 0x930aa7: fn_00930aa7(c); return true;
    case 0x930aaa: fn_00930aaa(c); return true;
    case 0x930ab8: fn_00930ab8(c); return true;
    case 0x930abf: fn_00930abf(c); return true;
    case 0x930ac4: fn_00930ac4(c); return true;
    case 0x930ac7: fn_00930ac7(c); return true;
    case 0x930ad5: fn_00930ad5(c); return true;
    case 0x930adc: fn_00930adc(c); return true;
    case 0x930ae1: fn_00930ae1(c); return true;
    case 0x930ae4: fn_00930ae4(c); return true;
    case 0x930af2: fn_00930af2(c); return true;
    case 0x930af9: fn_00930af9(c); return true;
    case 0x930afe: fn_00930afe(c); return true;
    case 0x930b01: fn_00930b01(c); return true;
    case 0x930b0f: fn_00930b0f(c); return true;
    case 0x930b46: fn_00930b46(c); return true;
    case 0x930b4b: fn_00930b4b(c); return true;
    case 0x930b52: fn_00930b52(c); return true;
    case 0x930b63: fn_00930b63(c); return true;
    case 0x930b6a: fn_00930b6a(c); return true;
    case 0x930b80: fn_00930b80(c); return true;
    case 0x930bb1: fn_00930bb1(c); return true;
    case 0x930bbd: fn_00930bbd(c); return true;
    case 0x930bc5: fn_00930bc5(c); return true;
    case 0x930bd1: fn_00930bd1(c); return true;
    case 0x930bd9: fn_00930bd9(c); return true;
    case 0x930bf8: fn_00930bf8(c); return true;
    case 0x930c10: fn_00930c10(c); return true;
    case 0x930c1c: fn_00930c1c(c); return true;
    case 0x930c30: fn_00930c30(c); return true;
    case 0x930c51: fn_00930c51(c); return true;
    case 0x930c5f: fn_00930c5f(c); return true;
    case 0x930c62: fn_00930c62(c); return true;
    case 0x930c7b: fn_00930c7b(c); return true;
    case 0x930c87: fn_00930c87(c); return true;
    case 0x930c8c: fn_00930c8c(c); return true;
    case 0x930c93: fn_00930c93(c); return true;
    case 0x930c96: fn_00930c96(c); return true;
    case 0x930cb0: fn_00930cb0(c); return true;
    case 0x930cf0: fn_00930cf0(c); return true;
    case 0x930cf9: fn_00930cf9(c); return true;
    case 0x930cfd: fn_00930cfd(c); return true;
    case 0x930d07: fn_00930d07(c); return true;
    case 0x930d0b: fn_00930d0b(c); return true;
    case 0x930d0f: fn_00930d0f(c); return true;
    case 0x930d17: fn_00930d17(c); return true;
    case 0x930d22: fn_00930d22(c); return true;
    case 0x930d2c: fn_00930d2c(c); return true;
    case 0x930d3e: fn_00930d3e(c); return true;
    case 0x930d47: fn_00930d47(c); return true;
    case 0x930d4b: fn_00930d4b(c); return true;
    case 0x930d55: fn_00930d55(c); return true;
    case 0x930d59: fn_00930d59(c); return true;
    case 0x930d5d: fn_00930d5d(c); return true;
    case 0x930d65: fn_00930d65(c); return true;
    case 0x930d6c: fn_00930d6c(c); return true;
    case 0x930d76: fn_00930d76(c); return true;
    case 0x930d7e: fn_00930d7e(c); return true;
    case 0x930da6: fn_00930da6(c); return true;
    case 0x930db7: fn_00930db7(c); return true;
    case 0x930dbe: fn_00930dbe(c); return true;
    case 0x930dc1: fn_00930dc1(c); return true;
    case 0x930de0: fn_00930de0(c); return true;
    case 0x930e0e: fn_00930e0e(c); return true;
    case 0x930e25: fn_00930e25(c); return true;
    case 0x930e2e: fn_00930e2e(c); return true;
    case 0x930e32: fn_00930e32(c); return true;
    case 0x930e3c: fn_00930e3c(c); return true;
    case 0x930e40: fn_00930e40(c); return true;
    case 0x930e44: fn_00930e44(c); return true;
    case 0x930e4c: fn_00930e4c(c); return true;
    case 0x930e57: fn_00930e57(c); return true;
    case 0x930e61: fn_00930e61(c); return true;
    case 0x930e79: fn_00930e79(c); return true;
    case 0x930e82: fn_00930e82(c); return true;
    case 0x930e86: fn_00930e86(c); return true;
    case 0x930e90: fn_00930e90(c); return true;
    case 0x930e94: fn_00930e94(c); return true;
    case 0x930e98: fn_00930e98(c); return true;
    case 0x930ea0: fn_00930ea0(c); return true;
    case 0x930eab: fn_00930eab(c); return true;
    case 0x930eb5: fn_00930eb5(c); return true;
    case 0x930ebd: fn_00930ebd(c); return true;
    case 0x930ee1: fn_00930ee1(c); return true;
    case 0x930ef2: fn_00930ef2(c); return true;
    case 0x930ef9: fn_00930ef9(c); return true;
    case 0x930efc: fn_00930efc(c); return true;
    case 0x930f20: fn_00930f20(c); return true;
    case 0x930f7c: fn_00930f7c(c); return true;
    case 0x930f93: fn_00930f93(c); return true;
    case 0x930f9c: fn_00930f9c(c); return true;
    case 0x930fa0: fn_00930fa0(c); return true;
    case 0x930faa: fn_00930faa(c); return true;
    case 0x930fae: fn_00930fae(c); return true;
    case 0x930fb2: fn_00930fb2(c); return true;
    case 0x930fba: fn_00930fba(c); return true;
    case 0x930fc5: fn_00930fc5(c); return true;
    case 0x930fcf: fn_00930fcf(c); return true;
    case 0x930fd7: fn_00930fd7(c); return true;
    case 0x930ffb: fn_00930ffb(c); return true;
    case 0x93100c: fn_0093100c(c); return true;
    case 0x931013: fn_00931013(c); return true;
    case 0x931016: fn_00931016(c); return true;
    case 0x931030: fn_00931030(c); return true;
    case 0x931069: fn_00931069(c); return true;
    case 0x931072: fn_00931072(c); return true;
    case 0x931076: fn_00931076(c); return true;
    case 0x931080: fn_00931080(c); return true;
    case 0x931084: fn_00931084(c); return true;
    case 0x931088: fn_00931088(c); return true;
    case 0x931090: fn_00931090(c); return true;
    case 0x93109b: fn_0093109b(c); return true;
    case 0x9310a5: fn_009310a5(c); return true;
    case 0x9310ad: fn_009310ad(c); return true;
    case 0x9310d1: fn_009310d1(c); return true;
    case 0x9310e2: fn_009310e2(c); return true;
    case 0x9310e9: fn_009310e9(c); return true;
    case 0x9310ec: fn_009310ec(c); return true;
    case 0x931110: fn_00931110(c); return true;
    case 0x931149: fn_00931149(c); return true;
    case 0x931152: fn_00931152(c); return true;
    case 0x931156: fn_00931156(c); return true;
    case 0x931160: fn_00931160(c); return true;
    case 0x931164: fn_00931164(c); return true;
    case 0x931168: fn_00931168(c); return true;
    case 0x931170: fn_00931170(c); return true;
    case 0x93117b: fn_0093117b(c); return true;
    case 0x931185: fn_00931185(c); return true;
    case 0x93118d: fn_0093118d(c); return true;
    case 0x9311b1: fn_009311b1(c); return true;
    case 0x9311c2: fn_009311c2(c); return true;
    case 0x9311c9: fn_009311c9(c); return true;
    case 0x9311cc: fn_009311cc(c); return true;
    case 0x9311f0: fn_009311f0(c); return true;
    case 0x931227: fn_00931227(c); return true;
    case 0x931230: fn_00931230(c); return true;
    case 0x931234: fn_00931234(c); return true;
    case 0x93123e: fn_0093123e(c); return true;
    case 0x931242: fn_00931242(c); return true;
    case 0x931246: fn_00931246(c); return true;
    case 0x93124e: fn_0093124e(c); return true;
    case 0x931255: fn_00931255(c); return true;
    case 0x93125f: fn_0093125f(c); return true;
    case 0x931267: fn_00931267(c); return true;
    case 0x93128f: fn_0093128f(c); return true;
    case 0x9312a0: fn_009312a0(c); return true;
    case 0x9312a7: fn_009312a7(c); return true;
    case 0x9312aa: fn_009312aa(c); return true;
    case 0x9312c0: fn_009312c0(c); return true;
    case 0x9312f9: fn_009312f9(c); return true;
    case 0x931302: fn_00931302(c); return true;
    case 0x931306: fn_00931306(c); return true;
    case 0x931310: fn_00931310(c); return true;
    case 0x931314: fn_00931314(c); return true;
    case 0x931318: fn_00931318(c); return true;
    case 0x931320: fn_00931320(c); return true;
    case 0x93132b: fn_0093132b(c); return true;
    case 0x931335: fn_00931335(c); return true;
    case 0x93133d: fn_0093133d(c); return true;
    case 0x931361: fn_00931361(c); return true;
    case 0x931372: fn_00931372(c); return true;
    case 0x931379: fn_00931379(c); return true;
    case 0x93137c: fn_0093137c(c); return true;
    case 0x9313a0: fn_009313a0(c); return true;
    case 0x9313d9: fn_009313d9(c); return true;
    case 0x9313e2: fn_009313e2(c); return true;
    case 0x9313e6: fn_009313e6(c); return true;
    case 0x9313f0: fn_009313f0(c); return true;
    case 0x9313f4: fn_009313f4(c); return true;
    case 0x9313f8: fn_009313f8(c); return true;
    case 0x931400: fn_00931400(c); return true;
    case 0x93140b: fn_0093140b(c); return true;
    case 0x931415: fn_00931415(c); return true;
    case 0x93141d: fn_0093141d(c); return true;
    case 0x931441: fn_00931441(c); return true;
    case 0x931452: fn_00931452(c); return true;
    case 0x931459: fn_00931459(c); return true;
    case 0x93145c: fn_0093145c(c); return true;
    case 0x931480: fn_00931480(c); return true;
    case 0x9314ac: fn_009314ac(c); return true;
    case 0x9314b4: fn_009314b4(c); return true;
    case 0x9314bc: fn_009314bc(c); return true;
    case 0x9314bf: fn_009314bf(c); return true;
    case 0x9314d8: fn_009314d8(c); return true;
    case 0x9314e4: fn_009314e4(c); return true;
    case 0x9314e9: fn_009314e9(c); return true;
    case 0x9314f0: fn_009314f0(c); return true;
    case 0x9314f3: fn_009314f3(c); return true;
    case 0x931510: fn_00931510(c); return true;
    case 0x93153e: fn_0093153e(c); return true;
    case 0x931549: fn_00931549(c); return true;
    case 0x93155b: fn_0093155b(c); return true;
    case 0x931575: fn_00931575(c); return true;
    case 0x931580: fn_00931580(c); return true;
    case 0x931584: fn_00931584(c); return true;
    case 0x93158e: fn_0093158e(c); return true;
    case 0x931592: fn_00931592(c); return true;
    case 0x931596: fn_00931596(c); return true;
    case 0x93159e: fn_0093159e(c); return true;
    case 0x9315a2: fn_009315a2(c); return true;
    case 0x9315ad: fn_009315ad(c); return true;
    case 0x9315b7: fn_009315b7(c); return true;
    case 0x9315c4: fn_009315c4(c); return true;
    case 0x9315d8: fn_009315d8(c); return true;
    case 0x9315e3: fn_009315e3(c); return true;
    case 0x9315e7: fn_009315e7(c); return true;
    case 0x9315f1: fn_009315f1(c); return true;
    case 0x9315f5: fn_009315f5(c); return true;
    case 0x9315f9: fn_009315f9(c); return true;
    case 0x931601: fn_00931601(c); return true;
    case 0x931605: fn_00931605(c); return true;
    case 0x931610: fn_00931610(c); return true;
    case 0x93161a: fn_0093161a(c); return true;
    case 0x931627: fn_00931627(c); return true;
    case 0x93162f: fn_0093162f(c); return true;
    case 0x931653: fn_00931653(c); return true;
    case 0x931664: fn_00931664(c); return true;
    case 0x93166b: fn_0093166b(c); return true;
    case 0x93166e: fn_0093166e(c); return true;
    case 0x931690: fn_00931690(c); return true;
    case 0x9316be: fn_009316be(c); return true;
    case 0x9316c9: fn_009316c9(c); return true;
    case 0x9316db: fn_009316db(c); return true;
    case 0x9316f4: fn_009316f4(c); return true;
    case 0x9316ff: fn_009316ff(c); return true;
    case 0x931703: fn_00931703(c); return true;
    case 0x93170d: fn_0093170d(c); return true;
    case 0x931711: fn_00931711(c); return true;
    case 0x931715: fn_00931715(c); return true;
    case 0x93171e: fn_0093171e(c); return true;
    case 0x931722: fn_00931722(c); return true;
    case 0x93172d: fn_0093172d(c); return true;
    case 0x931737: fn_00931737(c); return true;
    case 0x931744: fn_00931744(c); return true;
    case 0x931758: fn_00931758(c); return true;
    case 0x931763: fn_00931763(c); return true;
    case 0x931767: fn_00931767(c); return true;
    case 0x931771: fn_00931771(c); return true;
    case 0x931775: fn_00931775(c); return true;
    case 0x931779: fn_00931779(c); return true;
    case 0x931782: fn_00931782(c); return true;
    case 0x931786: fn_00931786(c); return true;
    case 0x931791: fn_00931791(c); return true;
    case 0x93179b: fn_0093179b(c); return true;
    case 0x9317a8: fn_009317a8(c); return true;
    case 0x9317c1: fn_009317c1(c); return true;
    case 0x9317c5: fn_009317c5(c); return true;
    case 0x9317cf: fn_009317cf(c); return true;
    case 0x9317d3: fn_009317d3(c); return true;
    case 0x9317d7: fn_009317d7(c); return true;
    case 0x9317e0: fn_009317e0(c); return true;
    case 0x9317e4: fn_009317e4(c); return true;
    case 0x9317ea: fn_009317ea(c); return true;
    case 0x9317f4: fn_009317f4(c); return true;
    case 0x93180c: fn_0093180c(c); return true;
    case 0x931810: fn_00931810(c); return true;
    case 0x93181a: fn_0093181a(c); return true;
    case 0x93181e: fn_0093181e(c); return true;
    case 0x931822: fn_00931822(c); return true;
    case 0x93182a: fn_0093182a(c); return true;
    case 0x93182e: fn_0093182e(c); return true;
    case 0x931835: fn_00931835(c); return true;
    case 0x93183f: fn_0093183f(c); return true;
    case 0x931847: fn_00931847(c); return true;
    case 0x93186b: fn_0093186b(c); return true;
    case 0x93187c: fn_0093187c(c); return true;
    case 0x931883: fn_00931883(c); return true;
    case 0x931886: fn_00931886(c); return true;
    case 0x9318a0: fn_009318a0(c); return true;
    case 0x9318ce: fn_009318ce(c); return true;
    case 0x9318d9: fn_009318d9(c); return true;
    case 0x9318eb: fn_009318eb(c); return true;
    case 0x931905: fn_00931905(c); return true;
    case 0x931910: fn_00931910(c); return true;
    case 0x931914: fn_00931914(c); return true;
    case 0x93191e: fn_0093191e(c); return true;
    case 0x931922: fn_00931922(c); return true;
    case 0x931926: fn_00931926(c); return true;
    case 0x93192e: fn_0093192e(c); return true;
    case 0x931932: fn_00931932(c); return true;
    case 0x93193d: fn_0093193d(c); return true;
    case 0x931947: fn_00931947(c); return true;
    case 0x931954: fn_00931954(c); return true;
    case 0x931968: fn_00931968(c); return true;
    case 0x931973: fn_00931973(c); return true;
    case 0x931977: fn_00931977(c); return true;
    case 0x931981: fn_00931981(c); return true;
    case 0x931985: fn_00931985(c); return true;
    case 0x931989: fn_00931989(c); return true;
    case 0x931991: fn_00931991(c); return true;
    case 0x931995: fn_00931995(c); return true;
    case 0x9319a0: fn_009319a0(c); return true;
    case 0x9319aa: fn_009319aa(c); return true;
    case 0x9319b7: fn_009319b7(c); return true;
    case 0x9319bf: fn_009319bf(c); return true;
    case 0x9319e3: fn_009319e3(c); return true;
    case 0x9319f4: fn_009319f4(c); return true;
    case 0x9319fb: fn_009319fb(c); return true;
    case 0x9319fe: fn_009319fe(c); return true;
    case 0x931a20: fn_00931a20(c); return true;
    case 0x931a4e: fn_00931a4e(c); return true;
    case 0x931a59: fn_00931a59(c); return true;
    case 0x931a6b: fn_00931a6b(c); return true;
    case 0x931a84: fn_00931a84(c); return true;
    case 0x931a8f: fn_00931a8f(c); return true;
    case 0x931a93: fn_00931a93(c); return true;
    case 0x931a9d: fn_00931a9d(c); return true;
    case 0x931aa1: fn_00931aa1(c); return true;
    case 0x931aa5: fn_00931aa5(c); return true;
    case 0x931aae: fn_00931aae(c); return true;
    case 0x931ab2: fn_00931ab2(c); return true;
    case 0x931abd: fn_00931abd(c); return true;
    case 0x931ac7: fn_00931ac7(c); return true;
    case 0x931ad4: fn_00931ad4(c); return true;
    case 0x931ae8: fn_00931ae8(c); return true;
    case 0x931af3: fn_00931af3(c); return true;
    case 0x931af7: fn_00931af7(c); return true;
    case 0x931b01: fn_00931b01(c); return true;
    case 0x931b05: fn_00931b05(c); return true;
    case 0x931b09: fn_00931b09(c); return true;
    case 0x931b12: fn_00931b12(c); return true;
    case 0x931b16: fn_00931b16(c); return true;
    case 0x931b21: fn_00931b21(c); return true;
    case 0x931b2b: fn_00931b2b(c); return true;
    case 0x931b38: fn_00931b38(c); return true;
    case 0x931b51: fn_00931b51(c); return true;
    case 0x931b55: fn_00931b55(c); return true;
    case 0x931b5f: fn_00931b5f(c); return true;
    case 0x931b63: fn_00931b63(c); return true;
    case 0x931b67: fn_00931b67(c); return true;
    case 0x931b70: fn_00931b70(c); return true;
    case 0x931b74: fn_00931b74(c); return true;
    case 0x931b7a: fn_00931b7a(c); return true;
    case 0x931b84: fn_00931b84(c); return true;
    case 0x931b9c: fn_00931b9c(c); return true;
    case 0x931ba0: fn_00931ba0(c); return true;
    case 0x931baa: fn_00931baa(c); return true;
    case 0x931bae: fn_00931bae(c); return true;
    case 0x931bb2: fn_00931bb2(c); return true;
    case 0x931bba: fn_00931bba(c); return true;
    case 0x931bbe: fn_00931bbe(c); return true;
    case 0x931bc5: fn_00931bc5(c); return true;
    case 0x931bcf: fn_00931bcf(c); return true;
    case 0x931bd7: fn_00931bd7(c); return true;
    case 0x931bfb: fn_00931bfb(c); return true;
    case 0x931c0c: fn_00931c0c(c); return true;
    case 0x931c13: fn_00931c13(c); return true;
    case 0x931c16: fn_00931c16(c); return true;
    case 0x931c30: fn_00931c30(c); return true;
    case 0x931c5e: fn_00931c5e(c); return true;
    case 0x931c69: fn_00931c69(c); return true;
    case 0x931c7d: fn_00931c7d(c); return true;
    case 0x931c96: fn_00931c96(c); return true;
    case 0x931ca1: fn_00931ca1(c); return true;
    case 0x931ca5: fn_00931ca5(c); return true;
    case 0x931caf: fn_00931caf(c); return true;
    case 0x931cb3: fn_00931cb3(c); return true;
    case 0x931cb7: fn_00931cb7(c); return true;
    case 0x931cbf: fn_00931cbf(c); return true;
    case 0x931cc3: fn_00931cc3(c); return true;
    case 0x931cce: fn_00931cce(c); return true;
    case 0x931cd8: fn_00931cd8(c); return true;
    case 0x931ce5: fn_00931ce5(c); return true;
    case 0x931cf9: fn_00931cf9(c); return true;
    case 0x931d04: fn_00931d04(c); return true;
    case 0x931d08: fn_00931d08(c); return true;
    case 0x931d12: fn_00931d12(c); return true;
    case 0x931d16: fn_00931d16(c); return true;
    case 0x931d1a: fn_00931d1a(c); return true;
    case 0x931d22: fn_00931d22(c); return true;
    case 0x931d26: fn_00931d26(c); return true;
    case 0x931d31: fn_00931d31(c); return true;
    case 0x931d3b: fn_00931d3b(c); return true;
    case 0x931d48: fn_00931d48(c); return true;
    case 0x931d50: fn_00931d50(c); return true;
    case 0x931d74: fn_00931d74(c); return true;
    case 0x931d85: fn_00931d85(c); return true;
    case 0x931d8c: fn_00931d8c(c); return true;
    case 0x931d8f: fn_00931d8f(c); return true;
    case 0x931db0: fn_00931db0(c); return true;
    case 0x931dde: fn_00931dde(c); return true;
    case 0x931de9: fn_00931de9(c); return true;
    case 0x931dfd: fn_00931dfd(c); return true;
    case 0x931e16: fn_00931e16(c); return true;
    case 0x931e21: fn_00931e21(c); return true;
    case 0x931e25: fn_00931e25(c); return true;
    case 0x931e2f: fn_00931e2f(c); return true;
    case 0x931e33: fn_00931e33(c); return true;
    case 0x931e37: fn_00931e37(c); return true;
    case 0x931e3f: fn_00931e3f(c); return true;
    case 0x931e43: fn_00931e43(c); return true;
    case 0x931e4e: fn_00931e4e(c); return true;
    case 0x931e58: fn_00931e58(c); return true;
    case 0x931e65: fn_00931e65(c); return true;
    case 0x931e79: fn_00931e79(c); return true;
    case 0x931e84: fn_00931e84(c); return true;
    case 0x931e88: fn_00931e88(c); return true;
    case 0x931e92: fn_00931e92(c); return true;
    case 0x931e96: fn_00931e96(c); return true;
    case 0x931e9a: fn_00931e9a(c); return true;
    case 0x931ea2: fn_00931ea2(c); return true;
    case 0x931ea6: fn_00931ea6(c); return true;
    case 0x931eb1: fn_00931eb1(c); return true;
    case 0x931ebb: fn_00931ebb(c); return true;
    case 0x931ec8: fn_00931ec8(c); return true;
    case 0x931ee1: fn_00931ee1(c); return true;
    case 0x931ee5: fn_00931ee5(c); return true;
    case 0x931eef: fn_00931eef(c); return true;
    case 0x931ef3: fn_00931ef3(c); return true;
    case 0x931ef7: fn_00931ef7(c); return true;
    case 0x931eff: fn_00931eff(c); return true;
    case 0x931f03: fn_00931f03(c); return true;
    case 0x931f09: fn_00931f09(c); return true;
    case 0x931f13: fn_00931f13(c); return true;
    case 0x931f2b: fn_00931f2b(c); return true;
    case 0x931f2f: fn_00931f2f(c); return true;
    case 0x931f39: fn_00931f39(c); return true;
    case 0x931f3d: fn_00931f3d(c); return true;
    case 0x931f41: fn_00931f41(c); return true;
    case 0x931f49: fn_00931f49(c); return true;
    case 0x931f4d: fn_00931f4d(c); return true;
    case 0x931f54: fn_00931f54(c); return true;
    case 0x931f5e: fn_00931f5e(c); return true;
    case 0x931f66: fn_00931f66(c); return true;
    case 0x931f8a: fn_00931f8a(c); return true;
    case 0x931f9b: fn_00931f9b(c); return true;
    case 0x931fa2: fn_00931fa2(c); return true;
    case 0x931fa5: fn_00931fa5(c); return true;
    case 0x931fc0: fn_00931fc0(c); return true;
    case 0x931fee: fn_00931fee(c); return true;
    case 0x932000: fn_00932000(c); return true;
    case 0x93201a: fn_0093201a(c); return true;
    case 0x932025: fn_00932025(c); return true;
    case 0x932029: fn_00932029(c); return true;
    case 0x932033: fn_00932033(c); return true;
    case 0x932037: fn_00932037(c); return true;
    case 0x93203b: fn_0093203b(c); return true;
    case 0x932043: fn_00932043(c); return true;
    case 0x932047: fn_00932047(c); return true;
    case 0x932052: fn_00932052(c); return true;
    case 0x93205c: fn_0093205c(c); return true;
    case 0x932069: fn_00932069(c); return true;
    case 0x93207d: fn_0093207d(c); return true;
    case 0x932088: fn_00932088(c); return true;
    case 0x93208c: fn_0093208c(c); return true;
    case 0x932096: fn_00932096(c); return true;
    case 0x93209a: fn_0093209a(c); return true;
    case 0x93209e: fn_0093209e(c); return true;
    case 0x9320a6: fn_009320a6(c); return true;
    case 0x9320aa: fn_009320aa(c); return true;
    case 0x9320b5: fn_009320b5(c); return true;
    case 0x9320bf: fn_009320bf(c); return true;
    case 0x9320cc: fn_009320cc(c); return true;
    case 0x9320d4: fn_009320d4(c); return true;
    case 0x9320f8: fn_009320f8(c); return true;
    case 0x932109: fn_00932109(c); return true;
    case 0x932110: fn_00932110(c); return true;
    case 0x932113: fn_00932113(c); return true;
    case 0x932130: fn_00932130(c); return true;
    case 0x93215e: fn_0093215e(c); return true;
    case 0x932170: fn_00932170(c); return true;
    case 0x932189: fn_00932189(c); return true;
    case 0x932194: fn_00932194(c); return true;
    case 0x932198: fn_00932198(c); return true;
    case 0x9321a2: fn_009321a2(c); return true;
    case 0x9321a6: fn_009321a6(c); return true;
    case 0x9321aa: fn_009321aa(c); return true;
    case 0x9321b3: fn_009321b3(c); return true;
    case 0x9321b7: fn_009321b7(c); return true;
    case 0x9321c2: fn_009321c2(c); return true;
    case 0x9321cc: fn_009321cc(c); return true;
    case 0x9321d9: fn_009321d9(c); return true;
    case 0x9321ed: fn_009321ed(c); return true;
    case 0x9321f8: fn_009321f8(c); return true;
    case 0x9321fc: fn_009321fc(c); return true;
    case 0x932206: fn_00932206(c); return true;
    case 0x93220a: fn_0093220a(c); return true;
    case 0x93220e: fn_0093220e(c); return true;
    case 0x932217: fn_00932217(c); return true;
    case 0x93221b: fn_0093221b(c); return true;
    case 0x932226: fn_00932226(c); return true;
    case 0x932230: fn_00932230(c); return true;
    case 0x93223d: fn_0093223d(c); return true;
    case 0x932256: fn_00932256(c); return true;
    case 0x93225a: fn_0093225a(c); return true;
    case 0x932264: fn_00932264(c); return true;
    case 0x932268: fn_00932268(c); return true;
    case 0x93226c: fn_0093226c(c); return true;
    case 0x932275: fn_00932275(c); return true;
    case 0x932279: fn_00932279(c); return true;
    case 0x93227f: fn_0093227f(c); return true;
    case 0x932289: fn_00932289(c); return true;
    case 0x9322a1: fn_009322a1(c); return true;
    case 0x9322a5: fn_009322a5(c); return true;
    case 0x9322af: fn_009322af(c); return true;
    case 0x9322b3: fn_009322b3(c); return true;
    case 0x9322b7: fn_009322b7(c); return true;
    case 0x9322bf: fn_009322bf(c); return true;
    case 0x9322c3: fn_009322c3(c); return true;
    case 0x9322ca: fn_009322ca(c); return true;
    case 0x9322d4: fn_009322d4(c); return true;
    case 0x9322dc: fn_009322dc(c); return true;
    case 0x932300: fn_00932300(c); return true;
    case 0x932311: fn_00932311(c); return true;
    case 0x932318: fn_00932318(c); return true;
    case 0x93231b: fn_0093231b(c); return true;
    case 0x932330: fn_00932330(c); return true;
    case 0x93235e: fn_0093235e(c); return true;
    case 0x932370: fn_00932370(c); return true;
    case 0x93238a: fn_0093238a(c); return true;
    case 0x932395: fn_00932395(c); return true;
    case 0x932399: fn_00932399(c); return true;
    case 0x9323a3: fn_009323a3(c); return true;
    case 0x9323a7: fn_009323a7(c); return true;
    case 0x9323ab: fn_009323ab(c); return true;
    case 0x9323b3: fn_009323b3(c); return true;
    case 0x9323b7: fn_009323b7(c); return true;
    case 0x9323c2: fn_009323c2(c); return true;
    case 0x9323cc: fn_009323cc(c); return true;
    case 0x9323d9: fn_009323d9(c); return true;
    case 0x9323ed: fn_009323ed(c); return true;
    case 0x9323f8: fn_009323f8(c); return true;
    case 0x9323fc: fn_009323fc(c); return true;
    case 0x932406: fn_00932406(c); return true;
    case 0x93240a: fn_0093240a(c); return true;
    case 0x93240e: fn_0093240e(c); return true;
    case 0x932416: fn_00932416(c); return true;
    case 0x93241a: fn_0093241a(c); return true;
    case 0x932425: fn_00932425(c); return true;
    case 0x93242f: fn_0093242f(c); return true;
    case 0x93243c: fn_0093243c(c); return true;
    case 0x932444: fn_00932444(c); return true;
    case 0x932468: fn_00932468(c); return true;
    case 0x932479: fn_00932479(c); return true;
    case 0x932480: fn_00932480(c); return true;
    case 0x932483: fn_00932483(c); return true;
    case 0x9324a0: fn_009324a0(c); return true;
    case 0x9324ce: fn_009324ce(c); return true;
    case 0x9324e0: fn_009324e0(c); return true;
    case 0x9324f9: fn_009324f9(c); return true;
    case 0x932504: fn_00932504(c); return true;
    case 0x932508: fn_00932508(c); return true;
    case 0x932512: fn_00932512(c); return true;
    case 0x932516: fn_00932516(c); return true;
    case 0x93251a: fn_0093251a(c); return true;
    case 0x932523: fn_00932523(c); return true;
    case 0x932527: fn_00932527(c); return true;
    case 0x932532: fn_00932532(c); return true;
    case 0x93253c: fn_0093253c(c); return true;
    case 0x932549: fn_00932549(c); return true;
    case 0x93255d: fn_0093255d(c); return true;
    case 0x932568: fn_00932568(c); return true;
    case 0x93256c: fn_0093256c(c); return true;
    case 0x932576: fn_00932576(c); return true;
    case 0x93257a: fn_0093257a(c); return true;
    case 0x93257e: fn_0093257e(c); return true;
    case 0x932587: fn_00932587(c); return true;
    case 0x93258b: fn_0093258b(c); return true;
    case 0x932596: fn_00932596(c); return true;
    case 0x9325a0: fn_009325a0(c); return true;
    case 0x9325ad: fn_009325ad(c); return true;
    case 0x9325c6: fn_009325c6(c); return true;
    case 0x9325ca: fn_009325ca(c); return true;
    case 0x9325d4: fn_009325d4(c); return true;
    case 0x9325d8: fn_009325d8(c); return true;
    case 0x9325dc: fn_009325dc(c); return true;
    case 0x9325e5: fn_009325e5(c); return true;
    case 0x9325e9: fn_009325e9(c); return true;
    case 0x9325ef: fn_009325ef(c); return true;
    case 0x9325f9: fn_009325f9(c); return true;
    case 0x932611: fn_00932611(c); return true;
    case 0x932615: fn_00932615(c); return true;
    case 0x93261f: fn_0093261f(c); return true;
    case 0x932623: fn_00932623(c); return true;
    case 0x932627: fn_00932627(c); return true;
    case 0x93262f: fn_0093262f(c); return true;
    case 0x932633: fn_00932633(c); return true;
    case 0x93263a: fn_0093263a(c); return true;
    case 0x932644: fn_00932644(c); return true;
    case 0x93264c: fn_0093264c(c); return true;
    case 0x932670: fn_00932670(c); return true;
    case 0x932681: fn_00932681(c); return true;
    case 0x932688: fn_00932688(c); return true;
    case 0x93268b: fn_0093268b(c); return true;
    case 0x9326a0: fn_009326a0(c); return true;
    case 0x9326ce: fn_009326ce(c); return true;
    case 0x9326d9: fn_009326d9(c); return true;
    case 0x9326ed: fn_009326ed(c); return true;
    case 0x932706: fn_00932706(c); return true;
    case 0x932711: fn_00932711(c); return true;
    case 0x932715: fn_00932715(c); return true;
    case 0x93271f: fn_0093271f(c); return true;
    case 0x932723: fn_00932723(c); return true;
    case 0x932727: fn_00932727(c); return true;
    case 0x93272f: fn_0093272f(c); return true;
    case 0x932733: fn_00932733(c); return true;
    case 0x93273e: fn_0093273e(c); return true;
    case 0x932748: fn_00932748(c); return true;
    case 0x932755: fn_00932755(c); return true;
    case 0x932769: fn_00932769(c); return true;
    case 0x932774: fn_00932774(c); return true;
    case 0x932778: fn_00932778(c); return true;
    case 0x932782: fn_00932782(c); return true;
    case 0x932786: fn_00932786(c); return true;
    case 0x93278a: fn_0093278a(c); return true;
    case 0x932792: fn_00932792(c); return true;
    case 0x932796: fn_00932796(c); return true;
    case 0x9327a1: fn_009327a1(c); return true;
    case 0x9327ab: fn_009327ab(c); return true;
    case 0x9327b8: fn_009327b8(c); return true;
    case 0x9327c0: fn_009327c0(c); return true;
    case 0x9327e4: fn_009327e4(c); return true;
    case 0x9327f5: fn_009327f5(c); return true;
    case 0x9327fc: fn_009327fc(c); return true;
    case 0x9327ff: fn_009327ff(c); return true;
    case 0x932820: fn_00932820(c); return true;
    case 0x93284e: fn_0093284e(c); return true;
    case 0x932859: fn_00932859(c); return true;
    case 0x93286d: fn_0093286d(c); return true;
    case 0x932886: fn_00932886(c); return true;
    case 0x932891: fn_00932891(c); return true;
    case 0x932895: fn_00932895(c); return true;
    case 0x93289f: fn_0093289f(c); return true;
    case 0x9328a3: fn_009328a3(c); return true;
    case 0x9328a7: fn_009328a7(c); return true;
    case 0x9328af: fn_009328af(c); return true;
    case 0x9328b3: fn_009328b3(c); return true;
    case 0x9328be: fn_009328be(c); return true;
    case 0x9328c8: fn_009328c8(c); return true;
    case 0x9328d5: fn_009328d5(c); return true;
    case 0x9328e9: fn_009328e9(c); return true;
    case 0x9328f4: fn_009328f4(c); return true;
    case 0x9328f8: fn_009328f8(c); return true;
    case 0x932902: fn_00932902(c); return true;
    case 0x932906: fn_00932906(c); return true;
    case 0x93290a: fn_0093290a(c); return true;
    case 0x932912: fn_00932912(c); return true;
    case 0x932916: fn_00932916(c); return true;
    case 0x932921: fn_00932921(c); return true;
    case 0x93292b: fn_0093292b(c); return true;
    case 0x932938: fn_00932938(c); return true;
    case 0x932951: fn_00932951(c); return true;
    case 0x932955: fn_00932955(c); return true;
    case 0x93295f: fn_0093295f(c); return true;
    case 0x932963: fn_00932963(c); return true;
    case 0x932967: fn_00932967(c); return true;
    case 0x93296f: fn_0093296f(c); return true;
    case 0x932973: fn_00932973(c); return true;
    case 0x932979: fn_00932979(c); return true;
    case 0x932983: fn_00932983(c); return true;
    case 0x93299b: fn_0093299b(c); return true;
    case 0x93299f: fn_0093299f(c); return true;
    case 0x9329a9: fn_009329a9(c); return true;
    case 0x9329ad: fn_009329ad(c); return true;
    case 0x9329b1: fn_009329b1(c); return true;
    case 0x9329b9: fn_009329b9(c); return true;
    case 0x9329bd: fn_009329bd(c); return true;
    case 0x9329c4: fn_009329c4(c); return true;
    case 0x9329ce: fn_009329ce(c); return true;
    case 0x9329d6: fn_009329d6(c); return true;
    case 0x9329fa: fn_009329fa(c); return true;
    case 0x932a0b: fn_00932a0b(c); return true;
    case 0x932a12: fn_00932a12(c); return true;
    case 0x932a15: fn_00932a15(c); return true;
    case 0x932a30: fn_00932a30(c); return true;
    case 0x932a69: fn_00932a69(c); return true;
    case 0x932a72: fn_00932a72(c); return true;
    case 0x932a76: fn_00932a76(c); return true;
    case 0x932a80: fn_00932a80(c); return true;
    case 0x932a84: fn_00932a84(c); return true;
    case 0x932a88: fn_00932a88(c); return true;
    case 0x932a90: fn_00932a90(c); return true;
    case 0x932a9b: fn_00932a9b(c); return true;
    case 0x932aa5: fn_00932aa5(c); return true;
    case 0x932ab6: fn_00932ab6(c); return true;
    case 0x932abe: fn_00932abe(c); return true;
    case 0x932ae2: fn_00932ae2(c); return true;
    case 0x932af3: fn_00932af3(c); return true;
    case 0x932afa: fn_00932afa(c); return true;
    case 0x932afd: fn_00932afd(c); return true;
    case 0x932b20: fn_00932b20(c); return true;
    case 0x932b59: fn_00932b59(c); return true;
    case 0x932b62: fn_00932b62(c); return true;
    case 0x932b66: fn_00932b66(c); return true;
    case 0x932b70: fn_00932b70(c); return true;
    case 0x932b74: fn_00932b74(c); return true;
    case 0x932b78: fn_00932b78(c); return true;
    case 0x932b80: fn_00932b80(c); return true;
    case 0x932b8b: fn_00932b8b(c); return true;
    case 0x932b95: fn_00932b95(c); return true;
    case 0x932ba6: fn_00932ba6(c); return true;
    case 0x932bae: fn_00932bae(c); return true;
    case 0x932bd2: fn_00932bd2(c); return true;
    case 0x932be3: fn_00932be3(c); return true;
    case 0x932bea: fn_00932bea(c); return true;
    case 0x932bed: fn_00932bed(c); return true;
    case 0x932c10: fn_00932c10(c); return true;
    case 0x932c48: fn_00932c48(c); return true;
    case 0x932c5f: fn_00932c5f(c); return true;
    case 0x932c68: fn_00932c68(c); return true;
    case 0x932c6c: fn_00932c6c(c); return true;
    case 0x932c76: fn_00932c76(c); return true;
    case 0x932c7a: fn_00932c7a(c); return true;
    case 0x932c7e: fn_00932c7e(c); return true;
    case 0x932c86: fn_00932c86(c); return true;
    case 0x932c91: fn_00932c91(c); return true;
    case 0x932c9b: fn_00932c9b(c); return true;
    case 0x932cac: fn_00932cac(c); return true;
    case 0x932cb4: fn_00932cb4(c); return true;
    case 0x932cd8: fn_00932cd8(c); return true;
    case 0x932ce9: fn_00932ce9(c); return true;
    case 0x932cf0: fn_00932cf0(c); return true;
    case 0x932cf3: fn_00932cf3(c); return true;
    case 0x932d10: fn_00932d10(c); return true;
    case 0x932d48: fn_00932d48(c); return true;
    case 0x932d5b: fn_00932d5b(c); return true;
    case 0x932d66: fn_00932d66(c); return true;
    case 0x932d6a: fn_00932d6a(c); return true;
    case 0x932d74: fn_00932d74(c); return true;
    case 0x932d78: fn_00932d78(c); return true;
    case 0x932d7c: fn_00932d7c(c); return true;
    case 0x932d84: fn_00932d84(c); return true;
    case 0x932d88: fn_00932d88(c); return true;
    case 0x932d8f: fn_00932d8f(c); return true;
    case 0x932d99: fn_00932d99(c); return true;
    case 0x932da6: fn_00932da6(c); return true;
    case 0x932dbf: fn_00932dbf(c); return true;
    case 0x932dc3: fn_00932dc3(c); return true;
    case 0x932dcd: fn_00932dcd(c); return true;
    case 0x932dd1: fn_00932dd1(c); return true;
    case 0x932dd5: fn_00932dd5(c); return true;
    case 0x932dde: fn_00932dde(c); return true;
    case 0x932de8: fn_00932de8(c); return true;
    case 0x932df2: fn_00932df2(c); return true;
    case 0x932e0a: fn_00932e0a(c); return true;
    case 0x932e0e: fn_00932e0e(c); return true;
    case 0x932e18: fn_00932e18(c); return true;
    case 0x932e1c: fn_00932e1c(c); return true;
    case 0x932e20: fn_00932e20(c); return true;
    case 0x932e28: fn_00932e28(c); return true;
    case 0x932e2c: fn_00932e2c(c); return true;
    case 0x932e33: fn_00932e33(c); return true;
    case 0x932e3d: fn_00932e3d(c); return true;
    case 0x932e45: fn_00932e45(c); return true;
    case 0x932e69: fn_00932e69(c); return true;
    case 0x932e7a: fn_00932e7a(c); return true;
    case 0x932e81: fn_00932e81(c); return true;
    case 0x932e84: fn_00932e84(c); return true;
    case 0x932ea0: fn_00932ea0(c); return true;
    case 0x932ed8: fn_00932ed8(c); return true;
    case 0x932eef: fn_00932eef(c); return true;
    case 0x932ef8: fn_00932ef8(c); return true;
    case 0x932efc: fn_00932efc(c); return true;
    case 0x932f06: fn_00932f06(c); return true;
    case 0x932f0a: fn_00932f0a(c); return true;
    case 0x932f0e: fn_00932f0e(c); return true;
    case 0x932f16: fn_00932f16(c); return true;
    case 0x932f21: fn_00932f21(c); return true;
    case 0x932f2b: fn_00932f2b(c); return true;
    case 0x932f3c: fn_00932f3c(c); return true;
    case 0x932f44: fn_00932f44(c); return true;
    case 0x932f68: fn_00932f68(c); return true;
    case 0x932f79: fn_00932f79(c); return true;
    case 0x932f80: fn_00932f80(c); return true;
    case 0x932f83: fn_00932f83(c); return true;
    case 0x932fa0: fn_00932fa0(c); return true;
    case 0x932ff5: fn_00932ff5(c); return true;
    case 0x932ffe: fn_00932ffe(c); return true;
    case 0x933002: fn_00933002(c); return true;
    case 0x93300c: fn_0093300c(c); return true;
    case 0x933010: fn_00933010(c); return true;
    case 0x933014: fn_00933014(c); return true;
    case 0x93301c: fn_0093301c(c); return true;
    case 0x933023: fn_00933023(c); return true;
    case 0x93302d: fn_0093302d(c); return true;
    case 0x933038: fn_00933038(c); return true;
    case 0x933050: fn_00933050(c); return true;
    case 0x93305d: fn_0093305d(c); return true;
    case 0x93306c: fn_0093306c(c); return true;
    case 0x933073: fn_00933073(c); return true;
    case 0x933077: fn_00933077(c); return true;
    case 0x933081: fn_00933081(c); return true;
    case 0x933085: fn_00933085(c); return true;
    case 0x93308d: fn_0093308d(c); return true;
    case 0x933094: fn_00933094(c); return true;
    case 0x933098: fn_00933098(c); return true;
    case 0x9330a2: fn_009330a2(c); return true;
    case 0x9330a6: fn_009330a6(c); return true;
    case 0x9330aa: fn_009330aa(c); return true;
    case 0x9330b2: fn_009330b2(c); return true;
    case 0x9330b9: fn_009330b9(c); return true;
    case 0x9330c3: fn_009330c3(c); return true;
    case 0x9330cc: fn_009330cc(c); return true;
    case 0x9330d4: fn_009330d4(c); return true;
    case 0x9330fc: fn_009330fc(c); return true;
    case 0x93310d: fn_0093310d(c); return true;
    case 0x933114: fn_00933114(c); return true;
    case 0x933117: fn_00933117(c); return true;
    case 0x933130: fn_00933130(c); return true;
    case 0x93314a: fn_0093314a(c); return true;
    case 0x93317a: fn_0093317a(c); return true;
    case 0x93317f: fn_0093317f(c); return true;
    case 0x933187: fn_00933187(c); return true;
    case 0x93318c: fn_0093318c(c); return true;
    case 0x9331a0: fn_009331a0(c); return true;
    case 0x9331ac: fn_009331ac(c); return true;
    case 0x9331b2: fn_009331b2(c); return true;
    case 0x9331b7: fn_009331b7(c); return true;
    case 0x9331be: fn_009331be(c); return true;
    case 0x9331cb: fn_009331cb(c); return true;
    case 0x9331d0: fn_009331d0(c); return true;
    case 0x9331d7: fn_009331d7(c); return true;
    case 0x9331dd: fn_009331dd(c); return true;
    case 0x9331e3: fn_009331e3(c); return true;
    case 0x9331ed: fn_009331ed(c); return true;
    case 0x9331f1: fn_009331f1(c); return true;
    case 0x9331f8: fn_009331f8(c); return true;
    case 0x9331fe: fn_009331fe(c); return true;
    case 0x933204: fn_00933204(c); return true;
    case 0x93320f: fn_0093320f(c); return true;
    case 0x933218: fn_00933218(c); return true;
    case 0x933221: fn_00933221(c); return true;
    case 0x933230: fn_00933230(c); return true;
    case 0x93323c: fn_0093323c(c); return true;
    case 0x933242: fn_00933242(c); return true;
    case 0x933247: fn_00933247(c); return true;
    case 0x93324e: fn_0093324e(c); return true;
    case 0x93325b: fn_0093325b(c); return true;
    case 0x933260: fn_00933260(c); return true;
    case 0x933267: fn_00933267(c); return true;
    case 0x93326d: fn_0093326d(c); return true;
    case 0x933273: fn_00933273(c); return true;
    case 0x93327d: fn_0093327d(c); return true;
    case 0x933281: fn_00933281(c); return true;
    case 0x933288: fn_00933288(c); return true;
    case 0x93328e: fn_0093328e(c); return true;
    case 0x933294: fn_00933294(c); return true;
    case 0x93329f: fn_0093329f(c); return true;
    case 0x9332a8: fn_009332a8(c); return true;
    case 0x9332b1: fn_009332b1(c); return true;
    case 0x9332c0: fn_009332c0(c); return true;
    case 0x9332d5: fn_009332d5(c); return true;
    case 0x9332d9: fn_009332d9(c); return true;
    case 0x9332e6: fn_009332e6(c); return true;
    case 0x9332fa: fn_009332fa(c); return true;
    case 0x93332b: fn_0093332b(c); return true;
    case 0x933333: fn_00933333(c); return true;
    case 0x93333b: fn_0093333b(c); return true;
    case 0x93336c: fn_0093336c(c); return true;
    case 0x933374: fn_00933374(c); return true;
    case 0x93337c: fn_0093337c(c); return true;
    case 0x933393: fn_00933393(c); return true;
    case 0x93339b: fn_0093339b(c); return true;
    case 0x9333a3: fn_009333a3(c); return true;
    case 0x9333d4: fn_009333d4(c); return true;
    case 0x9333dc: fn_009333dc(c); return true;
    case 0x9333e4: fn_009333e4(c); return true;
    case 0x933401: fn_00933401(c); return true;
    case 0x933409: fn_00933409(c); return true;
    case 0x933411: fn_00933411(c); return true;
    case 0x93341a: fn_0093341a(c); return true;
    case 0x933433: fn_00933433(c); return true;
    case 0x93343c: fn_0093343c(c); return true;
    case 0x933450: fn_00933450(c); return true;
    case 0x93345b: fn_0093345b(c); return true;
    case 0x933462: fn_00933462(c); return true;
    case 0x933469: fn_00933469(c); return true;
    case 0x93346d: fn_0093346d(c); return true;
    case 0x93346f: fn_0093346f(c); return true;
    case 0x93347b: fn_0093347b(c); return true;
    case 0x933495: fn_00933495(c); return true;
    case 0x9334a4: fn_009334a4(c); return true;
    case 0x9334ab: fn_009334ab(c); return true;
    case 0x9334b3: fn_009334b3(c); return true;
    case 0x9334bb: fn_009334bb(c); return true;
    case 0x9334c3: fn_009334c3(c); return true;
    case 0x9334d0: fn_009334d0(c); return true;
    case 0x9334db: fn_009334db(c); return true;
    case 0x9334e2: fn_009334e2(c); return true;
    case 0x9334e9: fn_009334e9(c); return true;
    case 0x9334ed: fn_009334ed(c); return true;
    case 0x9334ef: fn_009334ef(c); return true;
    case 0x9334fb: fn_009334fb(c); return true;
    case 0x93352f: fn_0093352f(c); return true;
    case 0x933537: fn_00933537(c); return true;
    case 0x93354e: fn_0093354e(c); return true;
    case 0x933556: fn_00933556(c); return true;
    case 0x93355d: fn_0093355d(c); return true;
    case 0x933565: fn_00933565(c); return true;
    case 0x933570: fn_00933570(c); return true;
    case 0x93357d: fn_0093357d(c); return true;
    case 0x933584: fn_00933584(c); return true;
    case 0x93358b: fn_0093358b(c); return true;
    case 0x93358f: fn_0093358f(c); return true;
    case 0x933591: fn_00933591(c); return true;
    case 0x93359d: fn_0093359d(c); return true;
    case 0x9335d1: fn_009335d1(c); return true;
    case 0x9335ec: fn_009335ec(c); return true;
    case 0x9335f4: fn_009335f4(c); return true;
    case 0x9335fb: fn_009335fb(c); return true;
    case 0x933603: fn_00933603(c); return true;
    case 0x93360d: fn_0093360d(c); return true;
    case 0x933616: fn_00933616(c); return true;
    case 0x93361b: fn_0093361b(c); return true;
    case 0x933639: fn_00933639(c); return true;
    case 0x933650: fn_00933650(c); return true;
    case 0x93365b: fn_0093365b(c); return true;
    case 0x933662: fn_00933662(c); return true;
    case 0x933669: fn_00933669(c); return true;
    case 0x93366d: fn_0093366d(c); return true;
    case 0x93366f: fn_0093366f(c); return true;
    case 0x93367b: fn_0093367b(c); return true;
    case 0x9336af: fn_009336af(c); return true;
    case 0x9336b7: fn_009336b7(c); return true;
    case 0x9336be: fn_009336be(c); return true;
    case 0x9336c6: fn_009336c6(c); return true;
    case 0x9336d0: fn_009336d0(c); return true;
    case 0x9336db: fn_009336db(c); return true;
    case 0x9336e2: fn_009336e2(c); return true;
    case 0x9336e9: fn_009336e9(c); return true;
    case 0x9336ed: fn_009336ed(c); return true;
    case 0x9336ef: fn_009336ef(c); return true;
    case 0x9336fb: fn_009336fb(c); return true;
    case 0x93370e: fn_0093370e(c); return true;
    case 0x933732: fn_00933732(c); return true;
    case 0x933739: fn_00933739(c); return true;
    case 0x933741: fn_00933741(c); return true;
    case 0x933749: fn_00933749(c); return true;
    case 0x933751: fn_00933751(c); return true;
    case 0x933760: fn_00933760(c); return true;
    case 0x933768: fn_00933768(c); return true;
    case 0x93376f: fn_0093376f(c); return true;
    case 0x933775: fn_00933775(c); return true;
    case 0x933778: fn_00933778(c); return true;
    case 0x933780: fn_00933780(c); return true;
    case 0x933792: fn_00933792(c); return true;
    case 0x93379b: fn_0093379b(c); return true;
    case 0x9337a5: fn_009337a5(c); return true;
    case 0x9337ae: fn_009337ae(c); return true;
    case 0x9337b1: fn_009337b1(c); return true;
    case 0x9337c2: fn_009337c2(c); return true;
    default: return false;
    }
}
