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
__attribute__((noinline)) void fn_0087fe36(X86 *RECOMP_CTX c) {
    {   /* 0087fe36 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0087fe37 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0087fe38 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0087fe39 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0087fe3a ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0087fe3d RET */
}
__attribute__((noinline)) void fn_0087fe40(X86 *RECOMP_CTX c) {
    {   /* 0087fe40 SUB ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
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
    {   /* 0087fe43 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x44u));  /* 0087fe44 MOV EBX,dword ptr [ESP + 0x44] */
    {   /* 0087fe48 CMP EBX,0x14 */
        uint32_t a_ = c->r[3], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0087fe4b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0087fe4c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0087fe4d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x87fe4eu; recomp_jump(c, 0x880280u); return; }  /* 0087fe4e JGE 0x880280 */
    c->eip = 0x87fe4eu; recomp_jump(c, 0x87fe54u); return;
}
__attribute__((noinline)) void fn_0087fe54(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x54u));  /* 0087fe54 MOV EBP,dword ptr [ESP + 0x54] */
    {   /* 0087fe58 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x87fe5au; recomp_jump(c, 0x87fe95u); return; }  /* 0087fe5a JNE 0x87fe95 */
    c->eip = 0x87fe5au; recomp_jump(c, 0x87fe5cu); return;
}
__attribute__((noinline)) void fn_0087fe5c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xacf820u);  /* 0087fe5c MOV ECX,dword ptr [0xacf820] */
    c->r[2] = rd32(0xacf824u);  /* 0087fe62 MOV EDX,dword ptr [0xacf824] */
    {   /* 0087fe68 SUB ESP,0x10 */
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
    c->r[0] = c->r[4];  /* 0087fe6b MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0087fe6d MOV dword ptr [EAX],ECX */
    c->r[1] = rd32(0xacf828u);  /* 0087fe6f MOV ECX,dword ptr [0xacf828] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0087fe75 MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32(0xacf82cu);  /* 0087fe78 MOV EDX,dword ptr [0xacf82c] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0087fe7e MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0087fe81 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0087fe82 MOV dword ptr [EAX + 0xc],EDX */
    {   /* 0087fe85 CALL 0x89a230 */
        c->r[4] -= 4; wr32(c->r[4], 0x87fe8au);
        recomp_call(c, 0x89a230u);
    }
    c->eip = 0x87fe85u; recomp_jump(c, 0x87fe8au); return;
}
__attribute__((noinline)) void fn_0087fe8a(X86 *RECOMP_CTX c) {
    {   /* 0087fe8a ADD ESP,0x14 */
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
    {   /* 0087fe8d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0087fe8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0087fe8f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0087fe90 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0087fe91 ADD ESP,0x3c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0087fe94 RET */
}
__attribute__((noinline)) void fn_0087fe95(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 0087fe95 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0087fe99 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0087fe9a MOV ECX,EBP */
    {   /* 0087fe9c CALL 0x405670 */
        c->r[4] -= 4; wr32(c->r[4], 0x87fea1u);
        recomp_call(c, 0x405670u);
    }
    c->eip = 0x87fe9cu; recomp_jump(c, 0x87fea1u); return;
}
__attribute__((noinline)) void fn_0087fea1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0087fea1 MOV ESI,dword ptr [EAX] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0087fea3 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0087fea7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x87fea9u; recomp_jump(c, 0x87fec7u); return; }  /* 0087fea9 JE 0x87fec7 */
    c->eip = 0x87fea9u; recomp_jump(c, 0x87feabu); return;
}
__attribute__((noinline)) void fn_0087feab(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0087feab MOV EDI,EAX */
    {   /* 0087fead ADD EAX,0x4 */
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
    {   /* 0087feb0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0087feb1 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x87feb7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x87feb1u; recomp_jump(c, 0x87feb7u); return;
}
__attribute__((noinline)) void fn_0087feb7(X86 *RECOMP_CTX c) {
    {   /* 0087feb7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x87feb9u; recomp_jump(c, 0x87fec7u); return; }  /* 0087feb9 JNE 0x87fec7 */
    c->eip = 0x87feb9u; recomp_jump(c, 0x87febbu); return;
}
__attribute__((noinline)) void fn_0087febb(X86 *RECOMP_CTX c) {
    {   /* 0087febb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x87febdu; recomp_jump(c, 0x87fec7u); return; }  /* 0087febd JE 0x87fec7 */
    c->eip = 0x87febdu; recomp_jump(c, 0x87febfu); return;
}
__attribute__((noinline)) void fn_0087febf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0087febf MOV EDX,dword ptr [EDI] */
    {   /* 0087fec1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0087fec3 MOV ECX,EDI */
    {   /* 0087fec5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x87fec7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x87fec5u; recomp_jump(c, 0x87fec7u); return;
}
__attribute__((noinline)) void fn_0087fec7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0xfcu))) & 0xffu);  /* 0087fec7 MOV AL,byte ptr [EBP + 0xfc] */
    {   /* 0087fecd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)((uint8_t)c->r[0]));  /* 0087fecf MOV byte ptr [ESP + 0x13],AL */
    if (!c->eflags_zf) { c->eip = 0x87fed3u; recomp_jump(c, 0x88001au); return; }  /* 0087fed3 JNE 0x88001a */
    c->eip = 0x87fed3u; recomp_jump(c, 0x87fed9u); return;
}
__attribute__((noinline)) void fn_0087fed9(X86 *RECOMP_CTX c) {
    {   /* 0087fed9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x87fedbu; recomp_jump(c, 0x87ff4bu); return; }  /* 0087fedb JE 0x87ff4b */
    c->eip = 0x87fedbu; recomp_jump(c, 0x87feddu); return;
}
__attribute__((noinline)) void fn_0087fedd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x300u);  /* 0087fedd LEA EAX,dword ptr [ESI + 0x300] */
    c->r[1] = rd32(c->r[0]);  /* 0087fee3 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0087fee5 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0087fee8 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0087feeb MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = (c->r[4] + 0x20u);  /* 0087feef LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0087fef3 MOV dword ptr [ESP + 0x24],EDX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0087fef7 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 0087fefb CALL 0x43a350 */
        c->r[4] -= 4; wr32(c->r[4], 0x87ff00u);
        recomp_call(c, 0x43a350u);
    }
    c->eip = 0x87fefbu; recomp_jump(c, 0x87ff00u); return;
}
__attribute__((noinline)) void fn_0087ff00(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0087ff00 FSTP ST0 */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0087ff02 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0087ff06 MOV EDX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0087ff0a MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0087ff0e MOV dword ptr [ESP + 0x2c],ECX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0087ff12 MOV dword ptr [ESP + 0x30],EDX */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0087ff16 MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 0087ff1a SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 0087ff1d MOV dword ptr [ESP + 0x44],EAX */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0087ff21 MOV EAX,dword ptr [ESP + 0x40] */
    c->r[1] = c->r[4];  /* 0087ff25 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0087ff27 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 0087ff29 MOV EDX,dword ptr [ESP + 0x44] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0087ff2d MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[4] + 0x48u), (uint32_t)(0x3f800000u));  /* 0087ff30 MOV dword ptr [ESP + 0x48],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 0087ff38 MOV EAX,dword ptr [ESP + 0x48] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0087ff3c MOV dword ptr [ECX + 0x8],EDX */
    {   /* 0087ff3f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[0]));  /* 0087ff40 MOV dword ptr [ECX + 0xc],EAX */
    {   /* 0087ff43 CALL 0x89a1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x87ff48u);
        recomp_call(c, 0x89a1f0u);
    }
    c->eip = 0x87ff43u; recomp_jump(c, 0x87ff48u); return;
}
__attribute__((noinline)) void fn_0087ff48(X86 *RECOMP_CTX c) {
    {   /* 0087ff48 ADD ESP,0x14 */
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
    c->eip = 0x87ff48u; recomp_jump(c, 0x87ff4bu); return;
}
__attribute__((noinline)) void fn_0087ff4b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f1aeu)) & 0xffu);  /* 0087ff4b MOV AL,byte ptr [0xb4f1ae] */
    {   /* 0087ff50 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x87ff52u; recomp_jump(c, 0x87ff6au); return; }  /* 0087ff52 JE 0x87ff6a */
    c->eip = 0x87ff52u; recomp_jump(c, 0x87ff54u); return;
}
__attribute__((noinline)) void fn_0087ff54(X86 *RECOMP_CTX c) {
    {   /* 0087ff54 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0087ff55 PUSH 0xb4d56c */
        uint32_t v_ = 0xb4d56cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0087ff5a CALL 0x405030 */
        c->r[4] -= 4; wr32(c->r[4], 0x87ff5fu);
        recomp_call(c, 0x405030u);
    }
    c->eip = 0x87ff5au; recomp_jump(c, 0x87ff5fu); return;
}
__attribute__((noinline)) void fn_0087ff5f(X86 *RECOMP_CTX c) {
    {   /* 0087ff5f ADD ESP,0x8 */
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
    {   /* 0087ff62 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x87ff64u; recomp_jump(c, 0x880167u); return; }  /* 0087ff64 JE 0x880167 */
    c->eip = 0x87ff64u; recomp_jump(c, 0x87ff6au); return;
}
__attribute__((noinline)) void fn_0087ff6a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 0087ff6a MOV AL,byte ptr [0xb4f365] */
    {   /* 0087ff6f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(0xb52c4cu);  /* 0087ff71 MOV ECX,dword ptr [0xb52c4c] */
    c->r[2] = rd32((c->r[6] + 0x280u));  /* 0087ff77 MOV EDX,dword ptr [ESI + 0x280] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0087ff7d MOV dword ptr [ESP + 0x1c],ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0087ff81 MOV dword ptr [ESP + 0x14],EDX */
    if (!c->eflags_zf) { c->eip = 0x87ff85u; recomp_jump(c, 0x87ffa0u); return; }  /* 0087ff85 JNE 0x87ffa0 */
    c->eip = 0x87ff85u; recomp_jump(c, 0x87ff87u); return;
}
__attribute__((noinline)) void fn_0087ff87(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0087ff87 FLD float ptr [0x9eb4e0] */
    {   /* 0087ff8d FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0087ff91 FNSTSW AX */
    {   /* 0087ff93 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x87ff96u; recomp_jump(c, 0x87ffa0u); return; }  /* 0087ff96 JP 0x87ffa0 */
    c->eip = 0x87ff96u; recomp_jump(c, 0x87ff98u); return;
}
__attribute__((noinline)) void fn_0087ff98(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0087ff98 MOV dword ptr [ESP + 0x14],0x3f800000 */
    c->eip = 0x87ff98u; recomp_jump(c, 0x87ffa0u); return;
}
__attribute__((noinline)) void fn_0087ffa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0087ffa0 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0087ffa4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0087ffa5 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0087ffa9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x284u);  /* 0087ffaa LEA ECX,dword ptr [ESI + 0x284] */
    {   /* 0087ffb0 CALL 0x6dae00 */
        c->r[4] -= 4; wr32(c->r[4], 0x87ffb5u);
        recomp_call(c, 0x6dae00u);
    }
    c->eip = 0x87ffb0u; recomp_jump(c, 0x87ffb5u); return;
}
__attribute__((noinline)) void fn_0087ffb5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0087ffb5 FLD float ptr [ESP + 0x1c] */
    {   /* 0087ffb9 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0087ffbf FNSTSW AX */
    {   /* 0087ffc1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x87ffc4u; recomp_jump(c, 0x880111u); return; }  /* 0087ffc4 JNE 0x880111 */
    c->eip = 0x87ffc4u; recomp_jump(c, 0x87ffcau); return;
}
__attribute__((noinline)) void fn_0087ffca(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb4e0u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0087ffd4 FMUL float ptr [0x9fd990] */
        double v_ = (double)rdf32(0x9fd990u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xa5a6c0u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0087ffe4 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0087ffe6 FADD float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 0087ffea FST float ptr [ESP + 0x14] */
    {   /* 0087ffee FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0087fff4 FNSTSW AX */
    {   /* 0087fff6 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x87fff9u; recomp_jump(c, 0x8800a4u); return; }  /* 0087fff9 JP 0x8800a4 */
    c->eip = 0x87fff9u; recomp_jump(c, 0x87ffffu); return;
}
__attribute__((noinline)) void fn_0087ffff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb52c4cu);  /* 0087ffff MOV EDX,dword ptr [0xb52c4c] */
    c->r[0] = c->r[2];  /* 00880005 MOV EAX,EDX */
    c->r[1] = c->r[2];  /* 00880007 MOV ECX,EDX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 00880009 MOV dword ptr [ESP + 0x2c],EDX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0088000d MOV dword ptr [ESP + 0x30],EAX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 00880011 MOV dword ptr [ESP + 0x34],ECX */
    c->eip = 0x880015u; recomp_jump(c, 0x8800f9u); return;  /* 00880015 JMP 0x8800f9 */
}
bool unit_0087fe36(X86* c, uint32_t va) {
    switch (va) {
    case 0x87fe36: fn_0087fe36(c); return true;
    case 0x87fe40: fn_0087fe40(c); return true;
    case 0x87fe54: fn_0087fe54(c); return true;
    case 0x87fe5c: fn_0087fe5c(c); return true;
    case 0x87fe8a: fn_0087fe8a(c); return true;
    case 0x87fe95: fn_0087fe95(c); return true;
    case 0x87fea1: fn_0087fea1(c); return true;
    case 0x87feab: fn_0087feab(c); return true;
    case 0x87feb7: fn_0087feb7(c); return true;
    case 0x87febb: fn_0087febb(c); return true;
    case 0x87febf: fn_0087febf(c); return true;
    case 0x87fec7: fn_0087fec7(c); return true;
    case 0x87fed9: fn_0087fed9(c); return true;
    case 0x87fedd: fn_0087fedd(c); return true;
    case 0x87ff00: fn_0087ff00(c); return true;
    case 0x87ff48: fn_0087ff48(c); return true;
    case 0x87ff4b: fn_0087ff4b(c); return true;
    case 0x87ff54: fn_0087ff54(c); return true;
    case 0x87ff5f: fn_0087ff5f(c); return true;
    case 0x87ff6a: fn_0087ff6a(c); return true;
    case 0x87ff87: fn_0087ff87(c); return true;
    case 0x87ff98: fn_0087ff98(c); return true;
    case 0x87ffa0: fn_0087ffa0(c); return true;
    case 0x87ffb5: fn_0087ffb5(c); return true;
    case 0x87ffca: fn_0087ffca(c); return true;
    case 0x87ffff: fn_0087ffff(c); return true;
    default: return false;
    }
}
