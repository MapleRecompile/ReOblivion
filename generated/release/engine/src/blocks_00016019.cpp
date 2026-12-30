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
__attribute__((noinline)) void fn_00416019(X86 *RECOMP_CTX c) {
    {   /* 00416019 INC EAX */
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
    {   /* 0041601a CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x41601cu; recomp_jump(c, 0x416013u); return; }  /* 0041601c JB 0x416013 */
    c->eip = 0x41601cu; recomp_jump(c, 0x41601eu); return;
}
__attribute__((noinline)) void fn_0041601e(X86 *RECOMP_CTX c) {
    {   /* 0041601e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41601eu; recomp_jump(c, 0x416020u); return;
}
__attribute__((noinline)) void fn_00416020(X86 *RECOMP_CTX c) {
    {   /* 00416020 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416022u; recomp_jump(c, 0x41607eu); return; }  /* 00416022 JE 0x41607e */
    c->eip = 0x416022u; recomp_jump(c, 0x416024u); return;
}
__attribute__((noinline)) void fn_00416024(X86 *RECOMP_CTX c) {
    {   /* 00416024 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x416024u; recomp_jump(c, 0x416025u); return;
}
__attribute__((noinline)) void fn_00416025(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00416025 MOV ECX,dword ptr [EAX] */
    {   /* 00416027 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 00416029 MOV EDI,dword ptr [EAX + 0x8] */
    if (c->eflags_zf) { c->eip = 0x41602cu; recomp_jump(c, 0x416037u); return; }  /* 0041602c JE 0x416037 */
    c->eip = 0x41602cu; recomp_jump(c, 0x41602eu); return;
}
__attribute__((noinline)) void fn_0041602e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0041602e MOV EAX,ECX */
    c->eip = 0x416030u; recomp_jump(c, 0x41606eu); return;  /* 00416030 JMP 0x41606e */
}
__attribute__((noinline)) void fn_00416032(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 00416032 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x416035u; recomp_jump(c, 0x416020u); return;  /* 00416035 JMP 0x416020 */
}
__attribute__((noinline)) void fn_00416037(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00416037 MOV EAX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32(0xad5728u);  /* 0041603a MOV EDX,dword ptr [0xad5728] */
    {   /* 00416040 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5728u;  /* 00416041 MOV ECX,0xad5728 */
    {   /* 00416046 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x416049u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x416046u; recomp_jump(c, 0x416049u); return;
}
__attribute__((noinline)) void fn_00416049(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad572cu);  /* 00416049 MOV ESI,dword ptr [0xad572c] */
    {   /* 0041604f INC EAX */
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
    {   /* 00416050 CMP EAX,ESI */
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
    if (!c->eflags_cf) { c->eip = 0x416052u; recomp_jump(c, 0x41606cu); return; }  /* 00416052 JAE 0x41606c */
    c->eip = 0x416052u; recomp_jump(c, 0x416054u); return;
}
__attribute__((noinline)) void fn_00416054(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad5730u);  /* 00416054 MOV EDX,dword ptr [0xad5730] */
    c->r[3] = c->r[3];  /* 0041605a LEA EBX,dword ptr [EBX] */
    c->eip = 0x41605au; recomp_jump(c, 0x416060u); return;
}
__attribute__((noinline)) void fn_00416060(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + c->r[0] * 4u));  /* 00416060 MOV ECX,dword ptr [EDX + EAX*0x4] */
    {   /* 00416063 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x416065u; recomp_jump(c, 0x41602eu); return; }  /* 00416065 JNE 0x41602e */
    c->eip = 0x416065u; recomp_jump(c, 0x416067u); return;
}
__attribute__((noinline)) void fn_00416067(X86 *RECOMP_CTX c) {
    {   /* 00416067 INC EAX */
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
    {   /* 00416068 CMP EAX,ESI */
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
    if (c->eflags_cf) { c->eip = 0x41606au; recomp_jump(c, 0x416060u); return; }  /* 0041606a JB 0x416060 */
    c->eip = 0x41606au; recomp_jump(c, 0x41606cu); return;
}
__attribute__((noinline)) void fn_0041606c(X86 *RECOMP_CTX c) {
    {   /* 0041606c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41606cu; recomp_jump(c, 0x41606eu); return;
}
__attribute__((noinline)) void fn_0041606e(X86 *RECOMP_CTX c) {
    {   /* 0041606e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416070u; recomp_jump(c, 0x416079u); return; }  /* 00416070 JE 0x416079 */
    c->eip = 0x416070u; recomp_jump(c, 0x416072u); return;
}
__attribute__((noinline)) void fn_00416072(X86 *RECOMP_CTX c) {
    {   /* 00416072 AND dword ptr [EDI + 0x58],0xffdfffff */
        uint32_t ad_ = (c->r[7] + 0x58u);
        uint32_t r_ = (rd32(ad_) & 0xffdfffffu) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x416072u; recomp_jump(c, 0x416079u); return;
}
__attribute__((noinline)) void fn_00416079(X86 *RECOMP_CTX c) {
    {   /* 00416079 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41607bu; recomp_jump(c, 0x416025u); return; }  /* 0041607b JNE 0x416025 */
    c->eip = 0x41607bu; recomp_jump(c, 0x41607du); return;
}
__attribute__((noinline)) void fn_0041607d(X86 *RECOMP_CTX c) {
    {   /* 0041607d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x41607du; recomp_jump(c, 0x41607eu); return;
}
__attribute__((noinline)) void fn_0041607e(X86 *RECOMP_CTX c) {
    {   /* 0041607e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041607f RET */
}
__attribute__((noinline)) void fn_00416080(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00416080 MOV ECX,dword ptr [0xad7800] */
    {   /* 00416086 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416087 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416088 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041608a CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x41608fu);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x41608au; recomp_jump(c, 0x41608fu); return;
}
__attribute__((noinline)) void fn_0041608f(X86 *RECOMP_CTX c) {
    {   /* 0041608f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416091u; recomp_jump(c, 0x416098u); return; }  /* 00416091 JE 0x416098 */
    c->eip = 0x416091u; recomp_jump(c, 0x416093u); return;
}
__attribute__((noinline)) void fn_00416093(X86 *RECOMP_CTX c) {
    c->r[3] = 0x6u;  /* 00416093 MOV EBX,0x6 */
    c->eip = 0x416093u; recomp_jump(c, 0x416098u); return;
}
__attribute__((noinline)) void fn_00416098(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad572cu);  /* 00416098 MOV EDX,dword ptr [0xad572c] */
    {   /* 0041609e ADD EBX,0x4 */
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
    {   /* 004160a1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004160a3 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4160a5u; recomp_jump(c, 0x4160bbu); return; }  /* 004160a5 JBE 0x4160bb */
    c->eip = 0x4160a5u; recomp_jump(c, 0x4160a7u); return;
}
__attribute__((noinline)) void fn_004160a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5730u);  /* 004160a7 MOV ECX,dword ptr [0xad5730] */
    c->r[1] = c->r[1];  /* 004160ad LEA ECX,dword ptr [ECX] */
    c->eip = 0x4160adu; recomp_jump(c, 0x4160b0u); return;
}
__attribute__((noinline)) void fn_004160b0(X86 *RECOMP_CTX c) {
    {   /* 004160b0 CMP dword ptr [ECX + EAX*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x4160b4u; recomp_jump(c, 0x4160cfu); return; }  /* 004160b4 JNE 0x4160cf */
    c->eip = 0x4160b4u; recomp_jump(c, 0x4160b6u); return;
}
__attribute__((noinline)) void fn_004160b6(X86 *RECOMP_CTX c) {
    {   /* 004160b6 INC EAX */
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
    {   /* 004160b7 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x4160b9u; recomp_jump(c, 0x4160b0u); return; }  /* 004160b9 JB 0x4160b0 */
    c->eip = 0x4160b9u; recomp_jump(c, 0x4160bbu); return;
}
__attribute__((noinline)) void fn_004160bb(X86 *RECOMP_CTX c) {
    {   /* 004160bb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4160bbu; recomp_jump(c, 0x4160bdu); return;
}
__attribute__((noinline)) void fn_004160bd(X86 *RECOMP_CTX c) {
    {   /* 004160bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4160bfu; recomp_jump(c, 0x41611au); return; }  /* 004160bf JE 0x41611a */
    c->eip = 0x4160bfu; recomp_jump(c, 0x4160c1u); return;
}
__attribute__((noinline)) void fn_004160c1(X86 *RECOMP_CTX c) {
    {   /* 004160c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4160c1u; recomp_jump(c, 0x4160c2u); return;
}
__attribute__((noinline)) void fn_004160c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 004160c2 MOV ECX,dword ptr [EAX] */
    {   /* 004160c4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 004160c6 MOV EDI,dword ptr [EAX + 0x8] */
    if (c->eflags_zf) { c->eip = 0x4160c9u; recomp_jump(c, 0x4160d4u); return; }  /* 004160c9 JE 0x4160d4 */
    c->eip = 0x4160c9u; recomp_jump(c, 0x4160cbu); return;
}
__attribute__((noinline)) void fn_004160cb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 004160cb MOV EAX,ECX */
    c->eip = 0x4160cdu; recomp_jump(c, 0x416105u); return;  /* 004160cd JMP 0x416105 */
}
__attribute__((noinline)) void fn_004160cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 004160cf MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x4160d2u; recomp_jump(c, 0x4160bdu); return;  /* 004160d2 JMP 0x4160bd */
}
__attribute__((noinline)) void fn_004160d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004160d4 MOV EAX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32(0xad5728u);  /* 004160d7 MOV EDX,dword ptr [0xad5728] */
    {   /* 004160dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5728u;  /* 004160de MOV ECX,0xad5728 */
    {   /* 004160e3 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4160e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4160e3u; recomp_jump(c, 0x4160e6u); return;
}
__attribute__((noinline)) void fn_004160e6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad572cu);  /* 004160e6 MOV ESI,dword ptr [0xad572c] */
    {   /* 004160ec INC EAX */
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
    {   /* 004160ed CMP EAX,ESI */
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
    if (!c->eflags_cf) { c->eip = 0x4160efu; recomp_jump(c, 0x416103u); return; }  /* 004160ef JAE 0x416103 */
    c->eip = 0x4160efu; recomp_jump(c, 0x4160f1u); return;
}
__attribute__((noinline)) void fn_004160f1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad5730u);  /* 004160f1 MOV EDX,dword ptr [0xad5730] */
    c->eip = 0x4160f1u; recomp_jump(c, 0x4160f7u); return;
}
__attribute__((noinline)) void fn_004160f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[2] + c->r[0] * 4u));  /* 004160f7 MOV ECX,dword ptr [EDX + EAX*0x4] */
    {   /* 004160fa TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4160fcu; recomp_jump(c, 0x4160cbu); return; }  /* 004160fc JNE 0x4160cb */
    c->eip = 0x4160fcu; recomp_jump(c, 0x4160feu); return;
}
__attribute__((noinline)) void fn_004160fe(X86 *RECOMP_CTX c) {
    {   /* 004160fe INC EAX */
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
    {   /* 004160ff CMP EAX,ESI */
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
    if (c->eflags_cf) { c->eip = 0x416101u; recomp_jump(c, 0x4160f7u); return; }  /* 00416101 JB 0x4160f7 */
    c->eip = 0x416101u; recomp_jump(c, 0x416103u); return;
}
__attribute__((noinline)) void fn_00416103(X86 *RECOMP_CTX c) {
    {   /* 00416103 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x416103u; recomp_jump(c, 0x416105u); return;
}
__attribute__((noinline)) void fn_00416105(X86 *RECOMP_CTX c) {
    {   /* 00416105 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416107u; recomp_jump(c, 0x416115u); return; }  /* 00416107 JE 0x416115 */
    c->eip = 0x416107u; recomp_jump(c, 0x416109u); return;
}
__attribute__((noinline)) void fn_00416109(X86 *RECOMP_CTX c) {
    {   /* 00416109 TEST dword ptr [EDI + 0x58],0x200000 */
        uint32_t r_ = (rd32((c->r[7] + 0x58u)) & 0x200000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416110u; recomp_jump(c, 0x416115u); return; }  /* 00416110 JE 0x416115 */
    c->eip = 0x416110u; recomp_jump(c, 0x416112u); return;
}
__attribute__((noinline)) void fn_00416112(X86 *RECOMP_CTX c) {
    {   /* 00416112 ADD EBX,0x4 */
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
    c->eip = 0x416112u; recomp_jump(c, 0x416115u); return;
}
__attribute__((noinline)) void fn_00416115(X86 *RECOMP_CTX c) {
    {   /* 00416115 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x416117u; recomp_jump(c, 0x4160c2u); return; }  /* 00416117 JNE 0x4160c2 */
    c->eip = 0x416117u; recomp_jump(c, 0x416119u); return;
}
__attribute__((noinline)) void fn_00416119(X86 *RECOMP_CTX c) {
    {   /* 00416119 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x416119u; recomp_jump(c, 0x41611au); return;
}
__attribute__((noinline)) void fn_0041611a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 0041611a MOV AL,byte ptr [0xad7838] */
    {   /* 0041611f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416121u; recomp_jump(c, 0x41617eu); return; }  /* 00416121 JE 0x41617e */
    c->eip = 0x416121u; recomp_jump(c, 0x416123u); return;
}
__attribute__((noinline)) void fn_00416123(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 00416123 MOV EAX,dword ptr [0xad7800] */
    c->r[6] = rd32((c->r[0] + 0x88u));  /* 00416128 MOV ESI,dword ptr [EAX + 0x88] */
    {   /* 0041612e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416130u; recomp_jump(c, 0x416169u); return; }  /* 00416130 JE 0x416169 */
    c->eip = 0x416130u; recomp_jump(c, 0x416132u); return;
}
__attribute__((noinline)) void fn_00416132(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00416132 MOV ECX,dword ptr [ESI] */
    {   /* 00416134 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416135 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x41613au);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x416135u; recomp_jump(c, 0x41613au); return;
}
__attribute__((noinline)) void fn_0041613a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x5u));  /* 0041613a MOV EDX,dword ptr [ESI + 0x5] */
    {   /* 0041613d ADD ESP,0x4 */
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
    {   /* 00416140 PUSH 0x9eecb4 */
        uint32_t v_ = 0x9eecb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416145 PUSH 0x6d */
        uint32_t v_ = 0x6du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416147 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 00416148 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0041614a MOV ECX,EAX */
    {   /* 0041614c CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x416152u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41614cu; recomp_jump(c, 0x416152u); return;
}
__attribute__((noinline)) void fn_00416152(X86 *RECOMP_CTX c) {
    {   /* 00416152 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 00416153 MOV EAX,dword ptr [ESI] */
    {   /* 00416155 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416156 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416157 PUSH 0x9eec60 */
        uint32_t v_ = 0x9eec60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041615c CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x416161u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x41615cu; recomp_jump(c, 0x416161u); return;
}
__attribute__((noinline)) void fn_00416161(X86 *RECOMP_CTX c) {
    {   /* 00416161 ADD ESP,0x1c */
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
    {   /* 00416164 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 00416165 MOV EAX,EBX */
    {   /* 00416167 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00416168 RET */
}
__attribute__((noinline)) void fn_00416169(X86 *RECOMP_CTX c) {
    {   /* 00416169 PUSH 0x9eecb4 */
        uint32_t v_ = 0x9eecb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041616e PUSH 0x6d */
        uint32_t v_ = 0x6du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416170 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416171 PUSH 0x9eec2c */
        uint32_t v_ = 0x9eec2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416176 CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x41617bu);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x416176u; recomp_jump(c, 0x41617bu); return;
}
__attribute__((noinline)) void fn_0041617b(X86 *RECOMP_CTX c) {
    {   /* 0041617b ADD ESP,0x10 */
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
    c->eip = 0x41617bu; recomp_jump(c, 0x41617eu); return;
}
__attribute__((noinline)) void fn_0041617e(X86 *RECOMP_CTX c) {
    {   /* 0041617e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0041617f MOV EAX,EBX */
    {   /* 00416181 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00416182 RET */
}
__attribute__((noinline)) void fn_00416190(X86 *RECOMP_CTX c) {
    {   /* 00416190 SUB ESP,0x14 */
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
    c->r[1] = rd32(0xad7800u);  /* 00416193 MOV ECX,dword ptr [0xad7800] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 00416199 MOV DL,byte ptr [0xad7838] */
    {   /* 0041619f TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 004161a1 MOV dword ptr [ESP + 0x10],0x0 */
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 004161a9 MOV EAX,dword ptr [ECX + 0x14] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 004161ac MOV dword ptr [ESP + 0xc],0x0 */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 004161b4 MOV dword ptr [ESP + 0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x4161b8u; recomp_jump(c, 0x4161beu); return; }  /* 004161b8 JE 0x4161be */
    c->eip = 0x4161b8u; recomp_jump(c, 0x4161bau); return;
}
__attribute__((noinline)) void fn_004161ba(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 004161ba MOV dword ptr [ESP + 0x4],EAX */
    c->eip = 0x4161bau; recomp_jump(c, 0x4161beu); return;
}
__attribute__((noinline)) void fn_004161be(X86 *RECOMP_CTX c) {
    {   /* 004161be CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x4161c3u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x4161beu; recomp_jump(c, 0x4161c3u); return;
}
__attribute__((noinline)) void fn_004161c3(X86 *RECOMP_CTX c) {
    {   /* 004161c3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4161c5u; recomp_jump(c, 0x4161fau); return; }  /* 004161c5 JE 0x4161fa */
    c->eip = 0x4161c5u; recomp_jump(c, 0x4161c7u); return;
}
__attribute__((noinline)) void fn_004161c7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004161c7 MOV ECX,dword ptr [0xad7800] */
    {   /* 004161cd PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 004161cf LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 004161d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x4b4f4c42u));  /* 004161d4 MOV dword ptr [ESP + 0x10],0x4b4f4c42 */
    {   /* 004161dc CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4161e1u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x4161dcu; recomp_jump(c, 0x4161e1u); return;
}
__attribute__((noinline)) void fn_004161e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004161e1 MOV ECX,dword ptr [0xad7800] */
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 004161e7 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 004161ea PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 004161ec LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 004161f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004161f1 MOV dword ptr [ESP + 0x14],EDX */
    {   /* 004161f5 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4161fau);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x4161f5u; recomp_jump(c, 0x4161fau); return;
}
__attribute__((noinline)) void fn_004161fa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5730u);  /* 004161fa MOV ECX,dword ptr [0xad5730] */
    c->r[2] = rd32(0xad572cu);  /* 00416200 MOV EDX,dword ptr [0xad572c] */
    {   /* 00416206 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416207 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416208 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416209 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041620b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0041620c MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 00416214 OR EBP,0xffffffff */
        uint32_t r_ = (c->r[5] | 0xffffffffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x416214u; recomp_jump(c, 0x416217u); return;
}
__attribute__((noinline)) void fn_00416217(X86 *RECOMP_CTX c) {
    {   /* 00416217 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00416219 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x41621bu; recomp_jump(c, 0x41622bu); return; }  /* 0041621b JBE 0x41622b */
    c->eip = 0x41621bu; recomp_jump(c, 0x41621du); return;
}
__attribute__((noinline)) void fn_0041621d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0041621d LEA ECX,dword ptr [ECX] */
    c->eip = 0x41621du; recomp_jump(c, 0x416220u); return;
}
__attribute__((noinline)) void fn_00416220(X86 *RECOMP_CTX c) {
    {   /* 00416220 CMP dword ptr [ECX + EAX*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x416224u; recomp_jump(c, 0x416258u); return; }  /* 00416224 JNE 0x416258 */
    c->eip = 0x416224u; recomp_jump(c, 0x416226u); return;
}
__attribute__((noinline)) void fn_00416226(X86 *RECOMP_CTX c) {
    {   /* 00416226 INC EAX */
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
    {   /* 00416227 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x416229u; recomp_jump(c, 0x416220u); return; }  /* 00416229 JB 0x416220 */
    c->eip = 0x416229u; recomp_jump(c, 0x41622bu); return;
}
__attribute__((noinline)) void fn_0041622b(X86 *RECOMP_CTX c) {
    {   /* 0041622b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41622bu; recomp_jump(c, 0x41622du); return;
}
__attribute__((noinline)) void fn_0041622d(X86 *RECOMP_CTX c) {
    {   /* 0041622d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0041622f MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x416231u; recomp_jump(c, 0x4162cbu); return; }  /* 00416231 JE 0x4162cb */
    c->eip = 0x416231u; recomp_jump(c, 0x416237u); return;
}
__attribute__((noinline)) void fn_00416237(X86 *RECOMP_CTX c) {
    c->eip = 0x416237u; recomp_jump(c, 0x416240u); return;  /* 00416237 JMP 0x416240 */
}
__attribute__((noinline)) void fn_00416240(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 00416240 MOV dword ptr [ESP + 0x18],EBP */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00416244 MOV EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00416247 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32(c->r[6]);  /* 0041624b MOV EAX,dword ptr [ESI] */
    {   /* 0041624d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0041624f MOV EDI,dword ptr [ESI + 0x8] */
    if (c->eflags_zf) { c->eip = 0x416252u; recomp_jump(c, 0x41625du); return; }  /* 00416252 JE 0x41625d */
    c->eip = 0x416252u; recomp_jump(c, 0x416254u); return;
}
__attribute__((noinline)) void fn_00416254(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00416254 MOV ESI,EAX */
    c->eip = 0x416256u; recomp_jump(c, 0x41628eu); return;  /* 00416256 JMP 0x41628e */
}
__attribute__((noinline)) void fn_00416258(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 00416258 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x41625bu; recomp_jump(c, 0x41622du); return;  /* 0041625b JMP 0x41622d */
}
__attribute__((noinline)) void fn_0041625d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0041625d MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(0xad5728u);  /* 00416260 MOV EDX,dword ptr [0xad5728] */
    {   /* 00416266 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5728u;  /* 00416267 MOV ECX,0xad5728 */
    {   /* 0041626c CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x41626fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41626cu; recomp_jump(c, 0x41626fu); return;
}
__attribute__((noinline)) void fn_0041626f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad572cu);  /* 0041626f MOV EDX,dword ptr [0xad572c] */
    c->r[1] = rd32(0xad5730u);  /* 00416275 MOV ECX,dword ptr [0xad5730] */
    {   /* 0041627b INC EAX */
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
    {   /* 0041627c CMP EAX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x41627eu; recomp_jump(c, 0x41628cu); return; }  /* 0041627e JAE 0x41628c */
    c->eip = 0x41627eu; recomp_jump(c, 0x416280u); return;
}
__attribute__((noinline)) void fn_00416280(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 00416280 MOV ESI,dword ptr [ECX + EAX*0x4] */
    {   /* 00416283 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x416285u; recomp_jump(c, 0x41628eu); return; }  /* 00416285 JNE 0x41628e */
    c->eip = 0x416285u; recomp_jump(c, 0x416287u); return;
}
__attribute__((noinline)) void fn_00416287(X86 *RECOMP_CTX c) {
    {   /* 00416287 INC EAX */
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
    {   /* 00416288 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x41628au; recomp_jump(c, 0x416280u); return; }  /* 0041628a JB 0x416280 */
    c->eip = 0x41628au; recomp_jump(c, 0x41628cu); return;
}
__attribute__((noinline)) void fn_0041628c(X86 *RECOMP_CTX c) {
    {   /* 0041628c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41628cu; recomp_jump(c, 0x41628eu); return;
}
__attribute__((noinline)) void fn_0041628e(X86 *RECOMP_CTX c) {
    {   /* 0041628e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416290u; recomp_jump(c, 0x4162c3u); return; }  /* 00416290 JE 0x4162c3 */
    c->eip = 0x416290u; recomp_jump(c, 0x416292u); return;
}
__attribute__((noinline)) void fn_00416292(X86 *RECOMP_CTX c) {
    {   /* 00416292 TEST dword ptr [EDI + 0x58],0x200000 */
        uint32_t r_ = (rd32((c->r[7] + 0x58u)) & 0x200000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416299u; recomp_jump(c, 0x4162c3u); return; }  /* 00416299 JE 0x4162c3 */
    c->eip = 0x416299u; recomp_jump(c, 0x41629bu); return;
}
__attribute__((noinline)) void fn_0041629b(X86 *RECOMP_CTX c) {
    {   /* 0041629b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41629du; recomp_jump(c, 0x4162a5u); return; }  /* 0041629d JNE 0x4162a5 */
    c->eip = 0x41629du; recomp_jump(c, 0x41629fu); return;
}
__attribute__((noinline)) void fn_0041629f(X86 *RECOMP_CTX c) {
    {   /* 0041629f INC dword ptr [ESP + 0x10] */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    c->eip = 0x4162a3u; recomp_jump(c, 0x4162c3u); return;  /* 004162a3 JMP 0x4162c3 */
}
__attribute__((noinline)) void fn_004162a5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004162a5 MOV ECX,dword ptr [0xad7800] */
    {   /* 004162ab PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 004162ad LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 004162b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004162b2 CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4162b7u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x4162b2u; recomp_jump(c, 0x4162b7u); return;
}
__attribute__((noinline)) void fn_004162b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5730u);  /* 004162b7 MOV ECX,dword ptr [0xad5730] */
    c->r[2] = rd32(0xad572cu);  /* 004162bd MOV EDX,dword ptr [0xad572c] */
    c->eip = 0x4162bdu; recomp_jump(c, 0x4162c3u); return;
}
__attribute__((noinline)) void fn_004162c3(X86 *RECOMP_CTX c) {
    {   /* 004162c3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4162c5u; recomp_jump(c, 0x416240u); return; }  /* 004162c5 JNE 0x416240 */
    c->eip = 0x4162c5u; recomp_jump(c, 0x4162cbu); return;
}
__attribute__((noinline)) void fn_004162cb(X86 *RECOMP_CTX c) {
    {   /* 004162cb TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4162cdu; recomp_jump(c, 0x4162f5u); return; }  /* 004162cd JNE 0x4162f5 */
    c->eip = 0x4162cdu; recomp_jump(c, 0x4162cfu); return;
}
__attribute__((noinline)) void fn_004162cf(X86 *RECOMP_CTX c) {
    {   /* 004162cf PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 004162d1 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 004162d5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 004162d6 MOV ECX,dword ptr [0xad7800] */
    {   /* 004162dc CALL 0x453ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4162e1u);
        recomp_call(c, 0x453ff0u);
    }
    c->eip = 0x4162dcu; recomp_jump(c, 0x4162e1u); return;
}
__attribute__((noinline)) void fn_004162e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004162e1 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004162e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4162e7u; recomp_jump(c, 0x4162ffu); return; }  /* 004162e7 JE 0x4162ff */
    c->eip = 0x4162e7u; recomp_jump(c, 0x4162e9u); return;
}
__attribute__((noinline)) void fn_004162e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5730u);  /* 004162e9 MOV ECX,dword ptr [0xad5730] */
    c->r[2] = rd32(0xad572cu);  /* 004162ef MOV EDX,dword ptr [0xad572c] */
    c->eip = 0x4162efu; recomp_jump(c, 0x4162f5u); return;
}
__attribute__((noinline)) void fn_004162f5(X86 *RECOMP_CTX c) {
    {   /* 004162f5 INC EBX */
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
    {   /* 004162f6 CMP EBX,0x2 */
        uint32_t a_ = c->r[3], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4162f9u; recomp_jump(c, 0x416217u); return; }  /* 004162f9 JL 0x416217 */
    c->eip = 0x4162f9u; recomp_jump(c, 0x4162ffu); return;
}
__attribute__((noinline)) void fn_004162ff(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad7838u)) & 0xffu);  /* 004162ff MOV AL,byte ptr [0xad7838] */
    {   /* 00416304 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416306u; recomp_jump(c, 0x416375u); return; }  /* 00416306 JE 0x416375 */
    c->eip = 0x416306u; recomp_jump(c, 0x416308u); return;
}
__attribute__((noinline)) void fn_00416308(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 00416308 MOV EAX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[0] + 0x88u));  /* 0041630d MOV EDI,dword ptr [EAX + 0x88] */
    {   /* 00416313 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[0] + 0x14u));  /* 00416315 MOV ESI,dword ptr [EAX + 0x14] */
    if (c->eflags_zf) { c->eip = 0x416318u; recomp_jump(c, 0x416357u); return; }  /* 00416318 JE 0x416357 */
    c->eip = 0x416318u; recomp_jump(c, 0x41631au); return;
}
__attribute__((noinline)) void fn_0041631a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0041631a MOV EDX,dword ptr [EDI] */
    {   /* 0041631c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041631d CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x416322u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x41631du; recomp_jump(c, 0x416322u); return;
}
__attribute__((noinline)) void fn_00416322(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x5u));  /* 00416322 MOV ECX,dword ptr [EDI + 0x5] */
    c->r[2] = rd32(c->r[0]);  /* 00416325 MOV EDX,dword ptr [EAX] */
    {   /* 00416327 ADD ESP,0x4 */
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
    {   /* 0041632a PUSH 0x9eecb4 */
        uint32_t v_ = 0x9eecb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041632f PUSH 0x9d */
        uint32_t v_ = 0x9du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416334 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00416335 MOV ECX,EAX */
    {   /* 00416337 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x41633du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x416337u; recomp_jump(c, 0x41633du); return;
}
__attribute__((noinline)) void fn_0041633d(X86 *RECOMP_CTX c) {
    {   /* 0041633d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[7]);  /* 0041633e MOV EAX,dword ptr [EDI] */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 00416340 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 00416344 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416345 SUB ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    {   /* 00416347 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416348 PUSH 0x9eed78 */
        uint32_t v_ = 0x9eed78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041634d CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x416352u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x41634du; recomp_jump(c, 0x416352u); return;
}
__attribute__((noinline)) void fn_00416352(X86 *RECOMP_CTX c) {
    {   /* 00416352 ADD ESP,0x1c */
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
    c->eip = 0x416355u; recomp_jump(c, 0x416375u); return;  /* 00416355 JMP 0x416375 */
}
__attribute__((noinline)) void fn_00416357(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00416357 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 0041635b PUSH 0x9eecb4 */
        uint32_t v_ = 0x9eecb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416360 PUSH 0x9d */
        uint32_t v_ = 0x9du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416365 SUB ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    {   /* 00416367 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416368 PUSH 0x9eed44 */
        uint32_t v_ = 0x9eed44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041636d CALL 0x404720 */
        c->r[4] -= 4; wr32(c->r[4], 0x416372u);
        recomp_call(c, 0x404720u);
    }
    c->eip = 0x41636du; recomp_jump(c, 0x416372u); return;
}
__attribute__((noinline)) void fn_00416372(X86 *RECOMP_CTX c) {
    {   /* 00416372 ADD ESP,0x10 */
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
    c->eip = 0x416372u; recomp_jump(c, 0x416375u); return;
}
__attribute__((noinline)) void fn_00416375(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00416375 MOV ECX,dword ptr [0xad7800] */
    {   /* 0041637b CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x416380u);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x41637bu; recomp_jump(c, 0x416380u); return;
}
__attribute__((noinline)) void fn_00416380(X86 *RECOMP_CTX c) {
    {   /* 00416380 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416382u; recomp_jump(c, 0x4163b7u); return; }  /* 00416382 JE 0x4163b7 */
    c->eip = 0x416382u; recomp_jump(c, 0x416384u); return;
}
__attribute__((noinline)) void fn_00416384(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00416384 MOV ECX,dword ptr [0xad7800] */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0041638a MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32((c->r[1] + 0x14u));  /* 0041638e MOV ESI,dword ptr [ECX + 0x14] */
    c->r[2] = (c->r[7] + 0xffffu);  /* 00416391 LEA EDX,dword ptr [EDI + 0xffff] */
    {   /* 00416397 CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x416399u; recomp_jump(c, 0x4163b2u); return; }  /* 00416399 JBE 0x4163b2 */
    c->eip = 0x416399u; recomp_jump(c, 0x41639bu); return;
}
__attribute__((noinline)) void fn_0041639b(X86 *RECOMP_CTX c) {
    {   /* 0041639b PUSH 0x9d */
        uint32_t v_ = 0x9du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004163a0 PUSH 0x9eecb4 */
        uint32_t v_ = 0x9eecb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004163a5 PUSH 0x9eecf8 */
        uint32_t v_ = 0x9eecf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004163aa CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4163afu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4163aau; recomp_jump(c, 0x4163afu); return;
}
__attribute__((noinline)) void fn_004163af(X86 *RECOMP_CTX c) {
    {   /* 004163af ADD ESP,0xc */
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
    c->eip = 0x4163afu; recomp_jump(c, 0x4163b2u); return;
}
__attribute__((noinline)) void fn_004163b2(X86 *RECOMP_CTX c) {
    {   /* 004163b2 SUB ESI,EDI */
        uint32_t a_ = c->r[6], b_ = c->r[7];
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
    wr16(c->r[7], (uint16_t)((uint16_t)c->r[6]));  /* 004163b4 MOV word ptr [EDI],SI */
    c->eip = 0x4163b4u; recomp_jump(c, 0x4163b7u); return;
}
__attribute__((noinline)) void fn_004163b7(X86 *RECOMP_CTX c) {
    {   /* 004163b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004163b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004163b9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004163ba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004163bb ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004163be RET */
}
__attribute__((noinline)) void fn_004163c0(X86 *RECOMP_CTX c) {
    {   /* 004163c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 004163c1 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[4];  /* 004163c5 LEA EAX,dword ptr [ESP] */
    {   /* 004163c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004163c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5728u;  /* 004163ca MOV ECX,0xad5728 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 004163cf MOV dword ptr [ESP + 0x8],0x0 */
    {   /* 004163d7 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4163dcu);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x4163d7u; recomp_jump(c, 0x4163dcu); return;
}
__attribute__((noinline)) void fn_004163dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[4]);  /* 004163dc MOV EAX,dword ptr [ESP] */
    {   /* 004163df POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004163e0 RET */
}
__attribute__((noinline)) void fn_004163f0(X86 *RECOMP_CTX c) {
    {   /* 004163f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 004163f1 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[2];  /* 004163f5 MOV EAX,EDX */
    {   /* 004163f7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x1u);  /* 004163f8 LEA ESI,dword ptr [EAX + 0x1] */
    c->eip = 0x4163fbu; recomp_jump(c, 0x416400u); return;  /* 004163fb JMP 0x416400 */
}
__attribute__((noinline)) void fn_00416400(X86 *RECOMP_CTX c) {
L_00416400: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00416400 MOV CL,byte ptr [EAX] */
    {   /* 00416402 INC EAX */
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
    {   /* 00416403 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00416400u); }  /* 00416405 JNE 0x416400 */
    c->eip = 0x416405u; recomp_jump(c, 0x416407u); return;
}
__attribute__((noinline)) void fn_00416407(X86 *RECOMP_CTX c) {
    {   /* 00416407 SUB EAX,ESI */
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
    {   /* 00416409 CMP EAX,0x4 */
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
    {   /* 0041640c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (!c->eflags_cf) { c->eip = 0x41640du; recomp_jump(c, 0x416413u); return; }  /* 0041640d JAE 0x416413 */
    c->eip = 0x41640du; recomp_jump(c, 0x41640fu); return;
}
__attribute__((noinline)) void fn_0041640f(X86 *RECOMP_CTX c) {
    {   /* 0041640f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00416411 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00416412 RET */
}
__attribute__((noinline)) void fn_00416413(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[2] + 0x3u)));  /* 00416413 MOVSX ECX,byte ptr [EDX + 0x3] */
    c->r[0] = c->r[4];  /* 00416417 LEA EAX,dword ptr [ESP] */
    {   /* 0041641a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[2] + 0x2u)));  /* 0041641b MOVSX EAX,byte ptr [EDX + 0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x8u);  /* 0041641f SHL ECX,0x8 */
    {   /* 00416422 OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[2] + 0x1u)));  /* 00416424 MOVSX EAX,byte ptr [EDX + 0x1] */
    c->r[2] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[2]));  /* 00416428 MOVSX EDX,byte ptr [EDX] */
    c->r[1] = shl32_f(c, c->r[1], 0x8u);  /* 0041642b SHL ECX,0x8 */
    {   /* 0041642e OR ECX,EAX */
        uint32_t r_ = (c->r[1] | c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = shl32_f(c, c->r[1], 0x8u);  /* 00416430 SHL ECX,0x8 */
    {   /* 00416433 OR ECX,EDX */
        uint32_t r_ = (c->r[1] | c->r[2]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00416435 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5728u;  /* 00416436 MOV ECX,0xad5728 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0041643b MOV dword ptr [ESP + 0x8],0x0 */
    {   /* 00416443 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x416448u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x416443u; recomp_jump(c, 0x416448u); return;
}
__attribute__((noinline)) void fn_00416448(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[4]);  /* 00416448 MOV EAX,dword ptr [ESP] */
    {   /* 0041644b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041644c RET */
}
__attribute__((noinline)) void fn_00416450(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00416450 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[0] + 0x3cu));  /* 00416454 MOV EAX,dword ptr [EAX + 0x3c] */
    {   /* 00416457 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00416459 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041645a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0041645b MOV ESI,EAX */
    if (!c->eflags_zf) { c->eip = 0x41645du; recomp_jump(c, 0x416464u); return; }  /* 0041645d JNE 0x416464 */
    c->eip = 0x41645du; recomp_jump(c, 0x41645fu); return;
}
__attribute__((noinline)) void fn_0041645f(X86 *RECOMP_CTX c) {
    c->r[6] = 0x9eb416u;  /* 0041645f MOV ESI,0x9eb416 */
    c->eip = 0x41645fu; recomp_jump(c, 0x416464u); return;
}
__attribute__((noinline)) void fn_00416464(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00416464 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[1] + 0x3cu));  /* 00416468 MOV EAX,dword ptr [ECX + 0x3c] */
    {   /* 0041646b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41646du; recomp_jump(c, 0x416474u); return; }  /* 0041646d JNE 0x416474 */
    c->eip = 0x41646du; recomp_jump(c, 0x41646fu); return;
}
__attribute__((noinline)) void fn_0041646f(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0041646f MOV EAX,0x9eb416 */
    c->eip = 0x41646fu; recomp_jump(c, 0x416474u); return;
}
__attribute__((noinline)) void fn_00416474(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00416474 MOV DL,byte ptr [EAX] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(c->r[6])) & 0xffu);  /* 00416476 MOV BL,byte ptr [ESI] */
    c->r[1] = (c->r[1] & 0xffffff00u) | (((uint8_t)c->r[2]) & 0xffu);  /* 00416478 MOV CL,DL */
    {   /* 0041647a CMP DL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x41647cu; recomp_jump(c, 0x41649du); return; }  /* 0041647c JNE 0x41649d */
    c->eip = 0x41647cu; recomp_jump(c, 0x41647eu); return;
}
__attribute__((noinline)) void fn_0041647e(X86 *RECOMP_CTX c) {
    {   /* 0041647e TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416480u; recomp_jump(c, 0x416498u); return; }  /* 00416480 JE 0x416498 */
    c->eip = 0x416480u; recomp_jump(c, 0x416482u); return;
}
__attribute__((noinline)) void fn_00416482(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[0] + 0x1u))) & 0xffu);  /* 00416482 MOV DL,byte ptr [EAX + 0x1] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[6] + 0x1u))) & 0xffu);  /* 00416485 MOV BL,byte ptr [ESI + 0x1] */
    c->r[1] = (c->r[1] & 0xffffff00u) | (((uint8_t)c->r[2]) & 0xffu);  /* 00416488 MOV CL,DL */
    {   /* 0041648a CMP DL,BL */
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
    if (!c->eflags_zf) { c->eip = 0x41648cu; recomp_jump(c, 0x41649du); return; }  /* 0041648c JNE 0x41649d */
    c->eip = 0x41648cu; recomp_jump(c, 0x41648eu); return;
}
__attribute__((noinline)) void fn_0041648e(X86 *RECOMP_CTX c) {
    {   /* 0041648e ADD EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    {   /* 00416491 ADD ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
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
    {   /* 00416494 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x416496u; recomp_jump(c, 0x416474u); return; }  /* 00416496 JNE 0x416474 */
    c->eip = 0x416496u; recomp_jump(c, 0x416498u); return;
}
__attribute__((noinline)) void fn_00416498(X86 *RECOMP_CTX c) {
    {   /* 00416498 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00416499 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0041649b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041649c RET */
}
__attribute__((noinline)) void fn_0041649d(X86 *RECOMP_CTX c) {
    {   /* 0041649d SBB EAX,EAX */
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
    {   /* 0041649f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004164a0 SBB EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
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
    {   /* 004164a3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004164a4 RET */
}
__attribute__((noinline)) void fn_004164b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad572cu);  /* 004164b0 MOV EDX,dword ptr [0xad572c] */
    {   /* 004164b6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004164b8 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004164ba PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x4164bbu; recomp_jump(c, 0x4164ceu); return; }  /* 004164bb JBE 0x4164ce */
    c->eip = 0x4164bbu; recomp_jump(c, 0x4164bdu); return;
}
__attribute__((noinline)) void fn_004164bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5730u);  /* 004164bd MOV ECX,dword ptr [0xad5730] */
    c->eip = 0x4164bdu; recomp_jump(c, 0x4164c3u); return;
}
__attribute__((noinline)) void fn_004164c3(X86 *RECOMP_CTX c) {
    {   /* 004164c3 CMP dword ptr [ECX + EAX*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x4164c7u; recomp_jump(c, 0x4164e4u); return; }  /* 004164c7 JNE 0x4164e4 */
    c->eip = 0x4164c7u; recomp_jump(c, 0x4164c9u); return;
}
__attribute__((noinline)) void fn_004164c9(X86 *RECOMP_CTX c) {
    {   /* 004164c9 INC EAX */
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
    {   /* 004164ca CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x4164ccu; recomp_jump(c, 0x4164c3u); return; }  /* 004164cc JB 0x4164c3 */
    c->eip = 0x4164ccu; recomp_jump(c, 0x4164ceu); return;
}
__attribute__((noinline)) void fn_004164ce(X86 *RECOMP_CTX c) {
    {   /* 004164ce XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4164ceu; recomp_jump(c, 0x4164d0u); return;
}
__attribute__((noinline)) void fn_004164d0(X86 *RECOMP_CTX c) {
    {   /* 004164d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 004164d2 MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x4164d4u; recomp_jump(c, 0x41652au); return; }  /* 004164d4 JE 0x41652a */
    c->eip = 0x4164d4u; recomp_jump(c, 0x4164d6u); return;
}
__attribute__((noinline)) void fn_004164d6(X86 *RECOMP_CTX c) {
    {   /* 004164d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4164d6u; recomp_jump(c, 0x4164d7u); return;
}
__attribute__((noinline)) void fn_004164d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004164d7 MOV EAX,dword ptr [ESI] */
    {   /* 004164d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 004164db MOV EDI,dword ptr [ESI + 0x8] */
    if (c->eflags_zf) { c->eip = 0x4164deu; recomp_jump(c, 0x4164e9u); return; }  /* 004164de JE 0x4164e9 */
    c->eip = 0x4164deu; recomp_jump(c, 0x4164e0u); return;
}
__attribute__((noinline)) void fn_004164e0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004164e0 MOV ESI,EAX */
    c->eip = 0x4164e2u; recomp_jump(c, 0x41651eu); return;  /* 004164e2 JMP 0x41651e */
}
__attribute__((noinline)) void fn_004164e4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 004164e4 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x4164e7u; recomp_jump(c, 0x4164d0u); return;  /* 004164e7 JMP 0x4164d0 */
}
__attribute__((noinline)) void fn_004164e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004164e9 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(0xad5728u);  /* 004164ec MOV EDX,dword ptr [0xad5728] */
    {   /* 004164f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5728u;  /* 004164f3 MOV ECX,0xad5728 */
    {   /* 004164f8 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4164fbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4164f8u; recomp_jump(c, 0x4164fbu); return;
}
__attribute__((noinline)) void fn_004164fb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad572cu);  /* 004164fb MOV EDX,dword ptr [0xad572c] */
    {   /* 00416501 INC EAX */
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
    {   /* 00416502 CMP EAX,EDX */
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
    if (!c->eflags_cf) { c->eip = 0x416504u; recomp_jump(c, 0x41651cu); return; }  /* 00416504 JAE 0x41651c */
    c->eip = 0x416504u; recomp_jump(c, 0x416506u); return;
}
__attribute__((noinline)) void fn_00416506(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5730u);  /* 00416506 MOV ECX,dword ptr [0xad5730] */
    c->r[4] = c->r[4];  /* 0041650c LEA ESP,dword ptr [ESP] */
    c->eip = 0x41650cu; recomp_jump(c, 0x416510u); return;
}
__attribute__((noinline)) void fn_00416510(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 00416510 MOV ESI,dword ptr [ECX + EAX*0x4] */
    {   /* 00416513 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x416515u; recomp_jump(c, 0x41651eu); return; }  /* 00416515 JNE 0x41651e */
    c->eip = 0x416515u; recomp_jump(c, 0x416517u); return;
}
__attribute__((noinline)) void fn_00416517(X86 *RECOMP_CTX c) {
    {   /* 00416517 INC EAX */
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
    {   /* 00416518 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x41651au; recomp_jump(c, 0x416510u); return; }  /* 0041651a JB 0x416510 */
    c->eip = 0x41651au; recomp_jump(c, 0x41651cu); return;
}
__attribute__((noinline)) void fn_0041651c(X86 *RECOMP_CTX c) {
    {   /* 0041651c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x41651cu; recomp_jump(c, 0x41651eu); return;
}
__attribute__((noinline)) void fn_0041651e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0041651e MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00416520 MOV ECX,EDI */
    {   /* 00416522 CALL dword ptr [EAX + 0x6c] */
        uint32_t t_ = rd32((c->r[0] + 0x6cu));
        c->r[4] -= 4; wr32(c->r[4], 0x416525u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x416522u; recomp_jump(c, 0x416525u); return;
}
__attribute__((noinline)) void fn_00416525(X86 *RECOMP_CTX c) {
    {   /* 00416525 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x416527u; recomp_jump(c, 0x4164d7u); return; }  /* 00416527 JNE 0x4164d7 */
    c->eip = 0x416527u; recomp_jump(c, 0x416529u); return;
}
__attribute__((noinline)) void fn_00416529(X86 *RECOMP_CTX c) {
    {   /* 00416529 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x416529u; recomp_jump(c, 0x41652au); return;
}
__attribute__((noinline)) void fn_0041652a(X86 *RECOMP_CTX c) {
    {   /* 0041652a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041652b RET */
}
__attribute__((noinline)) void fn_00416550(X86 *RECOMP_CTX c) {
    {   /* 00416550 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416552 PUSH 0x975588 */
        uint32_t v_ = 0x975588u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00416557 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041655d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041655e MOV dword ptr FS:[0x0],ESP */
    {   /* 00416565 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416566 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00416567 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00416569 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0x9eedccu));  /* 0041656d MOV dword ptr [ESI],0x9eedcc */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00416573 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0041657b CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x416580u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x41657bu; recomp_jump(c, 0x416580u); return;
}
__attribute__((noinline)) void fn_00416580(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00416580 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00416582 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[6], (uint32_t)(0x9eec10u));  /* 0041658a MOV dword ptr [ESI],0x9eec10 */
    {   /* 00416590 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x416595u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x416590u; recomp_jump(c, 0x416595u); return;
}
__attribute__((noinline)) void fn_00416595(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00416595 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00416598 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416599 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41659eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x416599u; recomp_jump(c, 0x41659eu); return;
}
__attribute__((noinline)) void fn_0041659e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0041659e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 004165a2 ADD ESP,0x4 */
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
    {   /* 004165a5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004165a6 MOV dword ptr FS:[0x0],ECX */
    {   /* 004165ad ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004165b0 RET */
}
__attribute__((noinline)) void fn_004165c0(X86 *RECOMP_CTX c) {
    {   /* 004165c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004165c1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0x9eec10u));  /* 004165c3 MOV dword ptr [ESI],0x9eec10 */
    {   /* 004165c9 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4165ceu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x4165c9u; recomp_jump(c, 0x4165ceu); return;
}
__attribute__((noinline)) void fn_004165ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004165ce MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 004165d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004165d2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4165d7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4165d2u; recomp_jump(c, 0x4165d7u); return;
}
__attribute__((noinline)) void fn_004165d7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 004165d7 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 004165db ADD ESP,0x4 */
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
    {   /* 004165de TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4165e0u; recomp_jump(c, 0x4165ebu); return; }  /* 004165e0 JE 0x4165eb */
    c->eip = 0x4165e0u; recomp_jump(c, 0x4165e2u); return;
}
__attribute__((noinline)) void fn_004165e2(X86 *RECOMP_CTX c) {
    {   /* 004165e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004165e3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4165e8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4165e3u; recomp_jump(c, 0x4165e8u); return;
}
__attribute__((noinline)) void fn_004165e8(X86 *RECOMP_CTX c) {
    {   /* 004165e8 ADD ESP,0x4 */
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
    c->eip = 0x4165e8u; recomp_jump(c, 0x4165ebu); return;
}
__attribute__((noinline)) void fn_004165eb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004165eb MOV EAX,ESI */
    {   /* 004165ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004165ee RET 0x4 */
}
__attribute__((noinline)) void fn_00416600(X86 *RECOMP_CTX c) {
    {   /* 00416600 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416602 PUSH 0x9755d8 */
        uint32_t v_ = 0x9755d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00416607 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0041660d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0041660e MOV dword ptr FS:[0x0],ESP */
    {   /* 00416615 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416616 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00416617 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00416619 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0x9eedecu));  /* 0041661d MOV dword ptr [ESI],0x9eedec */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00416623 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0041662b CALL 0x415f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x416630u);
        recomp_call(c, 0x415f80u);
    }
    c->eip = 0x41662bu; recomp_jump(c, 0x416630u); return;
}
__attribute__((noinline)) void fn_00416630(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00416630 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00416632 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 0041663a CALL 0x416550 */
        c->r[4] -= 4; wr32(c->r[4], 0x41663fu);
        recomp_call(c, 0x416550u);
    }
    c->eip = 0x41663au; recomp_jump(c, 0x41663fu); return;
}
__attribute__((noinline)) void fn_0041663f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0041663f MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 00416643 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00416644 MOV dword ptr FS:[0x0],ECX */
    {   /* 0041664b ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0041664e RET */
}
__attribute__((noinline)) void fn_00416650(X86 *RECOMP_CTX c) {
    {   /* 00416650 SUB ESP,0x10 */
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
    c->r[1] = rd32(0xad7800u);  /* 00416653 MOV ECX,dword ptr [0xad7800] */
    {   /* 00416659 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041665a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041665b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0041665c MOV dword ptr [ESP + 0xc],0x0 */
    {   /* 00416664 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00416666 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x41666bu);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x416666u; recomp_jump(c, 0x41666bu); return;
}
__attribute__((noinline)) void fn_0041666b(X86 *RECOMP_CTX c) {
    {   /* 0041666b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41666du; recomp_jump(c, 0x41670du); return; }  /* 0041666d JE 0x41670d */
    c->eip = 0x41666du; recomp_jump(c, 0x416673u); return;
}
__attribute__((noinline)) void fn_00416673(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00416673 MOV ECX,dword ptr [0xad7800] */
    {   /* 00416679 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0041667b LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0041667f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416680 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x416685u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x416680u; recomp_jump(c, 0x416685u); return;
}
__attribute__((noinline)) void fn_00416685(X86 *RECOMP_CTX c) {
    {   /* 00416685 CMP dword ptr [ESP + 0x18],0x4b4f4c42 */
        uint32_t ad_ = (c->r[4] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x4b4f4c42u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41668du; recomp_jump(c, 0x4166f8u); return; }  /* 0041668d JE 0x4166f8 */
    c->eip = 0x41668du; recomp_jump(c, 0x41668fu); return;
}
__attribute__((noinline)) void fn_0041668f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 0041668f MOV EAX,dword ptr [0xad7800] */
    c->r[6] = rd32((c->r[0] + 0x84u));  /* 00416694 MOV ESI,dword ptr [EAX + 0x84] */
    {   /* 0041669a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x41669cu; recomp_jump(c, 0x4166d9u); return; }  /* 0041669c JE 0x4166d9 */
    c->eip = 0x41669cu; recomp_jump(c, 0x41669eu); return;
}
__attribute__((noinline)) void fn_0041669e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0041669e MOV ECX,dword ptr [ESI] */
    {   /* 004166a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004166a1 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4166a6u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4166a1u; recomp_jump(c, 0x4166a6u); return;
}
__attribute__((noinline)) void fn_004166a6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x5u));  /* 004166a6 MOV EDX,dword ptr [ESI + 0x5] */
    c->r[1] = (uint32_t)(rd8((c->r[6] + 0x9u)));  /* 004166a9 MOVZX ECX,byte ptr [ESI + 0x9] */
    {   /* 004166ad ADD ESP,0x4 */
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
    {   /* 004166b0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[0]);  /* 004166b1 MOV EDX,dword ptr [EAX] */
    {   /* 004166b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004166b4 MOV ECX,EAX */
    {   /* 004166b6 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4166bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4166b6u; recomp_jump(c, 0x4166bcu); return;
}
__attribute__((noinline)) void fn_004166bc(X86 *RECOMP_CTX c) {
    {   /* 004166bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 004166bd MOV EAX,dword ptr [ESI] */
    {   /* 004166bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004166c0 PUSH 0xa4 */
        uint32_t v_ = 0xa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004166c5 PUSH 0x9eecb4 */
        uint32_t v_ = 0x9eecb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004166ca PUSH 0x9ef058 */
        uint32_t v_ = 0x9ef058u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004166cf CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4166d4u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4166cfu; recomp_jump(c, 0x4166d4u); return;
}
__attribute__((noinline)) void fn_004166d4(X86 *RECOMP_CTX c) {
    {   /* 004166d4 ADD ESP,0x1c */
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
    c->eip = 0x4166d7u; recomp_jump(c, 0x4166f8u); return;  /* 004166d7 JMP 0x4166f8 */
}
__attribute__((noinline)) void fn_004166d9(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x80u)));  /* 004166d9 MOVZX ECX,byte ptr [EAX + 0x80] */
    {   /* 004166e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004166e1 PUSH 0xa4 */
        uint32_t v_ = 0xa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004166e6 PUSH 0x9eecb4 */
        uint32_t v_ = 0x9eecb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004166eb PUSH 0x9eeff8 */
        uint32_t v_ = 0x9eeff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004166f0 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4166f5u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4166f0u; recomp_jump(c, 0x4166f5u); return;
}
__attribute__((noinline)) void fn_004166f5(X86 *RECOMP_CTX c) {
    {   /* 004166f5 ADD ESP,0x10 */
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
    c->eip = 0x4166f5u; recomp_jump(c, 0x4166f8u); return;
}
__attribute__((noinline)) void fn_004166f8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004166f8 MOV ECX,dword ptr [0xad7800] */
    c->r[3] = rd32((c->r[1] + 0x14u));  /* 004166fe MOV EBX,dword ptr [ECX + 0x14] */
    {   /* 00416701 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 00416703 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00416707 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416708 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x41670du);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x416708u; recomp_jump(c, 0x41670du); return;
}
__attribute__((noinline)) void fn_0041670d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 0041670d MOV ECX,dword ptr [0xad7800] */
    {   /* 00416713 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 00416715 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 00416719 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0041671a MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 00416722 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x416727u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x416722u; recomp_jump(c, 0x416727u); return;
}
__attribute__((noinline)) void fn_00416727(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00416727 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0041672b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0041672d MOV dword ptr [ESP + 0x18],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x416735u; recomp_jump(c, 0x4167b3u); return; }  /* 00416735 JLE 0x4167b3 */
    c->eip = 0x416735u; recomp_jump(c, 0x416737u); return;
}
__attribute__((noinline)) void fn_00416737(X86 *RECOMP_CTX c) {
    {   /* 00416737 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00416739 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0041673d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad7800u);  /* 0041673e MOV ECX,dword ptr [0xad7800] */
    {   /* 00416744 CALL 0x454060 */
        c->r[4] -= 4; wr32(c->r[4], 0x416749u);
        recomp_call(c, 0x454060u);
    }
    c->eip = 0x416744u; recomp_jump(c, 0x416749u); return;
}
__attribute__((noinline)) void fn_00416749(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00416749 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32(0xad5728u);  /* 0041674d MOV EDX,dword ptr [0xad5728] */
    {   /* 00416753 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5728u;  /* 00416754 MOV ECX,0xad5728 */
    c->r[7] = c->r[0];  /* 00416759 MOV EDI,EAX */
    {   /* 0041675b CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x41675eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41675bu; recomp_jump(c, 0x41675eu); return;
}
__attribute__((noinline)) void fn_0041675e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad5730u);  /* 0041675e MOV ECX,dword ptr [0xad5730] */
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 00416764 MOV ESI,dword ptr [ECX + EAX*0x4] */
    {   /* 00416767 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x416769u; recomp_jump(c, 0x416790u); return; }  /* 00416769 JE 0x416790 */
    c->eip = 0x416769u; recomp_jump(c, 0x41676bu); return;
}
__attribute__((noinline)) void fn_0041676b(X86 *RECOMP_CTX c) {
    c->eip = 0x41676bu; recomp_jump(c, 0x416770u); return;  /* 0041676b JMP 0x416770 */
}
__attribute__((noinline)) void fn_00416770(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 00416770 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(0xad5728u);  /* 00416773 MOV EAX,dword ptr [0xad5728] */
    {   /* 00416778 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416779 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad5728u;  /* 0041677a MOV ECX,0xad5728 */
    {   /* 0041677f CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x416782u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x41677fu; recomp_jump(c, 0x416782u); return;
}
__attribute__((noinline)) void fn_00416782(X86 *RECOMP_CTX c) {
    {   /* 00416782 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x416784u; recomp_jump(c, 0x416832u); return; }  /* 00416784 JNE 0x416832 */
    c->eip = 0x416784u; recomp_jump(c, 0x41678au); return;
}
__attribute__((noinline)) void fn_0041678a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 0041678a MOV ESI,dword ptr [ESI] */
    {   /* 0041678c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x41678eu; recomp_jump(c, 0x416770u); return; }  /* 0041678e JNE 0x416770 */
    c->eip = 0x41678eu; recomp_jump(c, 0x416790u); return;
}
__attribute__((noinline)) void fn_00416790(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00416790 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00416794 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00416795 PUSH 0x9eefb8 */
        uint32_t v_ = 0x9eefb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0041679a CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x41679fu);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x41679au; recomp_jump(c, 0x41679fu); return;
}
__attribute__((noinline)) void fn_0041679f(X86 *RECOMP_CTX c) {
    {   /* 0041679f ADD ESP,0x8 */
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
    c->eip = 0x41679fu; recomp_jump(c, 0x4167a2u); return;
}
__attribute__((noinline)) void fn_004167a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004167a2 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004167a6 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004167aa INC EAX */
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
    {   /* 004167ab CMP EAX,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004167ad MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4167b1u; recomp_jump(c, 0x416737u); return; }  /* 004167b1 JL 0x416737 */
    c->eip = 0x4167b1u; recomp_jump(c, 0x4167b3u); return;
}
__attribute__((noinline)) void fn_004167b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 004167b3 MOV ECX,dword ptr [0xad7800] */
    {   /* 004167b9 CALL 0x452660 */
        c->r[4] -= 4; wr32(c->r[4], 0x4167beu);
        recomp_call(c, 0x452660u);
    }
    c->eip = 0x4167b9u; recomp_jump(c, 0x4167beu); return;
}
__attribute__((noinline)) void fn_004167be(X86 *RECOMP_CTX c) {
    {   /* 004167be TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4167c0u; recomp_jump(c, 0x4168e9u); return; }  /* 004167c0 JE 0x4168e9 */
    c->eip = 0x4167c0u; recomp_jump(c, 0x4167c6u); return;
}
bool unit_00416019(X86* c, uint32_t va) {
    switch (va) {
    case 0x416019: fn_00416019(c); return true;
    case 0x41601e: fn_0041601e(c); return true;
    case 0x416020: fn_00416020(c); return true;
    case 0x416024: fn_00416024(c); return true;
    case 0x416025: fn_00416025(c); return true;
    case 0x41602e: fn_0041602e(c); return true;
    case 0x416032: fn_00416032(c); return true;
    case 0x416037: fn_00416037(c); return true;
    case 0x416049: fn_00416049(c); return true;
    case 0x416054: fn_00416054(c); return true;
    case 0x416060: fn_00416060(c); return true;
    case 0x416067: fn_00416067(c); return true;
    case 0x41606c: fn_0041606c(c); return true;
    case 0x41606e: fn_0041606e(c); return true;
    case 0x416072: fn_00416072(c); return true;
    case 0x416079: fn_00416079(c); return true;
    case 0x41607d: fn_0041607d(c); return true;
    case 0x41607e: fn_0041607e(c); return true;
    case 0x416080: fn_00416080(c); return true;
    case 0x41608f: fn_0041608f(c); return true;
    case 0x416093: fn_00416093(c); return true;
    case 0x416098: fn_00416098(c); return true;
    case 0x4160a7: fn_004160a7(c); return true;
    case 0x4160b0: fn_004160b0(c); return true;
    case 0x4160b6: fn_004160b6(c); return true;
    case 0x4160bb: fn_004160bb(c); return true;
    case 0x4160bd: fn_004160bd(c); return true;
    case 0x4160c1: fn_004160c1(c); return true;
    case 0x4160c2: fn_004160c2(c); return true;
    case 0x4160cb: fn_004160cb(c); return true;
    case 0x4160cf: fn_004160cf(c); return true;
    case 0x4160d4: fn_004160d4(c); return true;
    case 0x4160e6: fn_004160e6(c); return true;
    case 0x4160f1: fn_004160f1(c); return true;
    case 0x4160f7: fn_004160f7(c); return true;
    case 0x4160fe: fn_004160fe(c); return true;
    case 0x416103: fn_00416103(c); return true;
    case 0x416105: fn_00416105(c); return true;
    case 0x416109: fn_00416109(c); return true;
    case 0x416112: fn_00416112(c); return true;
    case 0x416115: fn_00416115(c); return true;
    case 0x416119: fn_00416119(c); return true;
    case 0x41611a: fn_0041611a(c); return true;
    case 0x416123: fn_00416123(c); return true;
    case 0x416132: fn_00416132(c); return true;
    case 0x41613a: fn_0041613a(c); return true;
    case 0x416152: fn_00416152(c); return true;
    case 0x416161: fn_00416161(c); return true;
    case 0x416169: fn_00416169(c); return true;
    case 0x41617b: fn_0041617b(c); return true;
    case 0x41617e: fn_0041617e(c); return true;
    case 0x416190: fn_00416190(c); return true;
    case 0x4161ba: fn_004161ba(c); return true;
    case 0x4161be: fn_004161be(c); return true;
    case 0x4161c3: fn_004161c3(c); return true;
    case 0x4161c7: fn_004161c7(c); return true;
    case 0x4161e1: fn_004161e1(c); return true;
    case 0x4161fa: fn_004161fa(c); return true;
    case 0x416217: fn_00416217(c); return true;
    case 0x41621d: fn_0041621d(c); return true;
    case 0x416220: fn_00416220(c); return true;
    case 0x416226: fn_00416226(c); return true;
    case 0x41622b: fn_0041622b(c); return true;
    case 0x41622d: fn_0041622d(c); return true;
    case 0x416237: fn_00416237(c); return true;
    case 0x416240: fn_00416240(c); return true;
    case 0x416254: fn_00416254(c); return true;
    case 0x416258: fn_00416258(c); return true;
    case 0x41625d: fn_0041625d(c); return true;
    case 0x41626f: fn_0041626f(c); return true;
    case 0x416280: fn_00416280(c); return true;
    case 0x416287: fn_00416287(c); return true;
    case 0x41628c: fn_0041628c(c); return true;
    case 0x41628e: fn_0041628e(c); return true;
    case 0x416292: fn_00416292(c); return true;
    case 0x41629b: fn_0041629b(c); return true;
    case 0x41629f: fn_0041629f(c); return true;
    case 0x4162a5: fn_004162a5(c); return true;
    case 0x4162b7: fn_004162b7(c); return true;
    case 0x4162c3: fn_004162c3(c); return true;
    case 0x4162cb: fn_004162cb(c); return true;
    case 0x4162cf: fn_004162cf(c); return true;
    case 0x4162e1: fn_004162e1(c); return true;
    case 0x4162e9: fn_004162e9(c); return true;
    case 0x4162f5: fn_004162f5(c); return true;
    case 0x4162ff: fn_004162ff(c); return true;
    case 0x416308: fn_00416308(c); return true;
    case 0x41631a: fn_0041631a(c); return true;
    case 0x416322: fn_00416322(c); return true;
    case 0x41633d: fn_0041633d(c); return true;
    case 0x416352: fn_00416352(c); return true;
    case 0x416357: fn_00416357(c); return true;
    case 0x416372: fn_00416372(c); return true;
    case 0x416375: fn_00416375(c); return true;
    case 0x416380: fn_00416380(c); return true;
    case 0x416384: fn_00416384(c); return true;
    case 0x41639b: fn_0041639b(c); return true;
    case 0x4163af: fn_004163af(c); return true;
    case 0x4163b2: fn_004163b2(c); return true;
    case 0x4163b7: fn_004163b7(c); return true;
    case 0x4163c0: fn_004163c0(c); return true;
    case 0x4163dc: fn_004163dc(c); return true;
    case 0x4163f0: fn_004163f0(c); return true;
    case 0x416400: fn_00416400(c); return true;
    case 0x416407: fn_00416407(c); return true;
    case 0x41640f: fn_0041640f(c); return true;
    case 0x416413: fn_00416413(c); return true;
    case 0x416448: fn_00416448(c); return true;
    case 0x416450: fn_00416450(c); return true;
    case 0x41645f: fn_0041645f(c); return true;
    case 0x416464: fn_00416464(c); return true;
    case 0x41646f: fn_0041646f(c); return true;
    case 0x416474: fn_00416474(c); return true;
    case 0x41647e: fn_0041647e(c); return true;
    case 0x416482: fn_00416482(c); return true;
    case 0x41648e: fn_0041648e(c); return true;
    case 0x416498: fn_00416498(c); return true;
    case 0x41649d: fn_0041649d(c); return true;
    case 0x4164b0: fn_004164b0(c); return true;
    case 0x4164bd: fn_004164bd(c); return true;
    case 0x4164c3: fn_004164c3(c); return true;
    case 0x4164c9: fn_004164c9(c); return true;
    case 0x4164ce: fn_004164ce(c); return true;
    case 0x4164d0: fn_004164d0(c); return true;
    case 0x4164d6: fn_004164d6(c); return true;
    case 0x4164d7: fn_004164d7(c); return true;
    case 0x4164e0: fn_004164e0(c); return true;
    case 0x4164e4: fn_004164e4(c); return true;
    case 0x4164e9: fn_004164e9(c); return true;
    case 0x4164fb: fn_004164fb(c); return true;
    case 0x416506: fn_00416506(c); return true;
    case 0x416510: fn_00416510(c); return true;
    case 0x416517: fn_00416517(c); return true;
    case 0x41651c: fn_0041651c(c); return true;
    case 0x41651e: fn_0041651e(c); return true;
    case 0x416525: fn_00416525(c); return true;
    case 0x416529: fn_00416529(c); return true;
    case 0x41652a: fn_0041652a(c); return true;
    case 0x416550: fn_00416550(c); return true;
    case 0x416580: fn_00416580(c); return true;
    case 0x416595: fn_00416595(c); return true;
    case 0x41659e: fn_0041659e(c); return true;
    case 0x4165c0: fn_004165c0(c); return true;
    case 0x4165ce: fn_004165ce(c); return true;
    case 0x4165d7: fn_004165d7(c); return true;
    case 0x4165e2: fn_004165e2(c); return true;
    case 0x4165e8: fn_004165e8(c); return true;
    case 0x4165eb: fn_004165eb(c); return true;
    case 0x416600: fn_00416600(c); return true;
    case 0x416630: fn_00416630(c); return true;
    case 0x41663f: fn_0041663f(c); return true;
    case 0x416650: fn_00416650(c); return true;
    case 0x41666b: fn_0041666b(c); return true;
    case 0x416673: fn_00416673(c); return true;
    case 0x416685: fn_00416685(c); return true;
    case 0x41668f: fn_0041668f(c); return true;
    case 0x41669e: fn_0041669e(c); return true;
    case 0x4166a6: fn_004166a6(c); return true;
    case 0x4166bc: fn_004166bc(c); return true;
    case 0x4166d4: fn_004166d4(c); return true;
    case 0x4166d9: fn_004166d9(c); return true;
    case 0x4166f5: fn_004166f5(c); return true;
    case 0x4166f8: fn_004166f8(c); return true;
    case 0x41670d: fn_0041670d(c); return true;
    case 0x416727: fn_00416727(c); return true;
    case 0x416737: fn_00416737(c); return true;
    case 0x416749: fn_00416749(c); return true;
    case 0x41675e: fn_0041675e(c); return true;
    case 0x41676b: fn_0041676b(c); return true;
    case 0x416770: fn_00416770(c); return true;
    case 0x416782: fn_00416782(c); return true;
    case 0x41678a: fn_0041678a(c); return true;
    case 0x416790: fn_00416790(c); return true;
    case 0x41679f: fn_0041679f(c); return true;
    case 0x4167a2: fn_004167a2(c); return true;
    case 0x4167b3: fn_004167b3(c); return true;
    case 0x4167be: fn_004167be(c); return true;
    default: return false;
    }
}
