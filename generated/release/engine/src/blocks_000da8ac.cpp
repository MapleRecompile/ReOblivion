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
__attribute__((noinline)) void fn_004da8ac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004da8ac MOV ECX,EAX */
    {   /* 004da8ae CALL 0x429d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da8b3u);
        recomp_call(c, 0x429d60u);
    }
    c->eip = 0x4da8aeu; recomp_jump(c, 0x4da8b3u); return;
}
__attribute__((noinline)) void fn_004da8b3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004da8b3 MOV ECX,EAX */
    {   /* 004da8b5 CALL 0x4c52d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da8bau);
        recomp_call(c, 0x4c52d0u);
    }
    c->eip = 0x4da8b5u; recomp_jump(c, 0x4da8bau); return;
}
__attribute__((noinline)) void fn_004da8ba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004da8ba MOV ECX,EBP */
    {   /* 004da8bc CALL 0x4d9bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da8c1u);
        recomp_call(c, 0x4d9bc0u);
    }
    c->eip = 0x4da8bcu; recomp_jump(c, 0x4da8c1u); return;
}
__attribute__((noinline)) void fn_004da8c1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004da8c1 MOV ECX,EBP */
    {   /* 004da8c3 CALL 0x4cda30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da8c8u);
        recomp_call(c, 0x4cda30u);
    }
    c->eip = 0x4da8c3u; recomp_jump(c, 0x4da8c8u); return;
}
__attribute__((noinline)) void fn_004da8c8(X86 *RECOMP_CTX c) {
    fset(c, 0, fabs(ST(c, 0)));  /* 004da8c8 FABS */
    {   /* 004da8ca FSTP float ptr [EBX + 0x148] */
        wrf32((c->r[3] + 0x148u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[3]);  /* 004da8d0 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 004da8d2 MOV ECX,EBX */
    {   /* 004da8d4 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x4da8d7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da8d4u; recomp_jump(c, 0x4da8d7u); return;
}
__attribute__((noinline)) void fn_004da8d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 004da8d7 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 004da8da MOV ECX,EBP */
    {   /* 004da8dc CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4da8e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da8dcu; recomp_jump(c, 0x4da8e2u); return;
}
__attribute__((noinline)) void fn_004da8e2(X86 *RECOMP_CTX c) {
    {   /* 004da8e2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4da8e4u; recomp_jump(c, 0x4da930u); return; }  /* 004da8e4 JE 0x4da930 */
    c->eip = 0x4da8e4u; recomp_jump(c, 0x4da8e6u); return;
}
__attribute__((noinline)) void fn_004da8e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 004da8e6 MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 004da8e9 CMP byte ptr [ECX + 0x4],0x23 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4da8edu; recomp_jump(c, 0x4da930u); return; }  /* 004da8ed JNE 0x4da930 */
    c->eip = 0x4da8edu; recomp_jump(c, 0x4da8efu); return;
}
__attribute__((noinline)) void fn_004da8ef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 004da8ef MOV EDX,dword ptr [EBP] */
    {   /* 004da8f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004da8f4 MOV ECX,EBP */
    {   /* 004da8f6 CALL dword ptr [EDX + 0x13c] */
        uint32_t t_ = rd32((c->r[2] + 0x13cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4da8fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da8f6u; recomp_jump(c, 0x4da8fcu); return;
}
__attribute__((noinline)) void fn_004da8fc(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004da8fc MOV ESI,EAX */
    {   /* 004da8fe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4da900u; recomp_jump(c, 0x4da923u); return; }  /* 004da900 JE 0x4da923 */
    c->eip = 0x4da900u; recomp_jump(c, 0x4da902u); return;
}
__attribute__((noinline)) void fn_004da902(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004da902 MOV EAX,dword ptr [ESI] */
    c->r[2] = rd32(c->r[5]);  /* 004da904 MOV EDX,dword ptr [EBP] */
    {   /* 004da907 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004da908 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004da90a MOV ECX,EBP */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004da90c MOV dword ptr [ESP + 0x24],EAX */
    {   /* 004da910 CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x4da916u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da910u; recomp_jump(c, 0x4da916u); return;
}
__attribute__((noinline)) void fn_004da916(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004da916 MOV ECX,ESI */
    {   /* 004da918 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 004da919 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 004da91d CALL dword ptr [EAX + 0x9c] */
        uint32_t t_ = rd32((c->r[0] + 0x9cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4da923u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da91du; recomp_jump(c, 0x4da923u); return;
}
__attribute__((noinline)) void fn_004da923(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x1cu));  /* 004da923 MOV ECX,dword ptr [EBP + 0x1c] */
    {   /* 004da926 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004da927 CALL 0x51cba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da92cu);
        recomp_call(c, 0x51cba0u);
    }
    c->eip = 0x4da927u; recomp_jump(c, 0x4da92cu); return;
}
__attribute__((noinline)) void fn_004da92c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004da92c MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x4da92cu; recomp_jump(c, 0x4da930u); return;
}
__attribute__((noinline)) void fn_004da930(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 004da930 MOV ECX,EBX */
    {   /* 004da932 CALL 0x6fd410 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da937u);
        recomp_call(c, 0x6fd410u);
    }
    c->eip = 0x4da932u; recomp_jump(c, 0x4da937u); return;
}
__attribute__((noinline)) void fn_004da937(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 004da937 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 004da93a MOV ECX,EBP */
    {   /* 004da93c CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4da942u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da93cu; recomp_jump(c, 0x4da942u); return;
}
__attribute__((noinline)) void fn_004da942(X86 *RECOMP_CTX c) {
    {   /* 004da942 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4da944u; recomp_jump(c, 0x4daaecu); return; }  /* 004da944 JE 0x4daaec */
    c->eip = 0x4da944u; recomp_jump(c, 0x4da94au); return;
}
__attribute__((noinline)) void fn_004da94a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x3cu));  /* 004da94a MOV EAX,dword ptr [EBP + 0x3c] */
    {   /* 004da94d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004da94e MOV ECX,EBP */
    {   /* 004da950 CALL 0x5de420 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da955u);
        recomp_call(c, 0x5de420u);
    }
    c->eip = 0x4da950u; recomp_jump(c, 0x4da955u); return;
}
__attribute__((noinline)) void fn_004da955(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 004da955 MOV ECX,dword ptr [EBP + 0x58] */
    {   /* 004da958 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4da95au; recomp_jump(c, 0x4da97bu); return; }  /* 004da95a JE 0x4da97b */
    c->eip = 0x4da95au; recomp_jump(c, 0x4da95cu); return;
}
__attribute__((noinline)) void fn_004da95c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004da95c MOV EDX,dword ptr [ECX] */
    {   /* 004da95e CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4da961u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da95eu; recomp_jump(c, 0x4da961u); return;
}
__attribute__((noinline)) void fn_004da961(X86 *RECOMP_CTX c) {
    {   /* 004da961 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4da963u; recomp_jump(c, 0x4da97bu); return; }  /* 004da963 JNE 0x4da97b */
    c->eip = 0x4da963u; recomp_jump(c, 0x4da965u); return;
}
__attribute__((noinline)) void fn_004da965(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x58u));  /* 004da965 MOV ESI,dword ptr [EBP + 0x58] */
    {   /* 004da968 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4da96au; recomp_jump(c, 0x4da97bu); return; }  /* 004da96a JE 0x4da97b */
    c->eip = 0x4da96au; recomp_jump(c, 0x4da96cu); return;
}
__attribute__((noinline)) void fn_004da96c(X86 *RECOMP_CTX c) {
    {   /* 004da96c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004da96d MOV ECX,ESI */
    {   /* 004da96f CALL 0x61c500 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da974u);
        recomp_call(c, 0x61c500u);
    }
    c->eip = 0x4da96fu; recomp_jump(c, 0x4da974u); return;
}
__attribute__((noinline)) void fn_004da974(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004da974 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004da976 MOV ECX,ESI */
    {   /* 004da978 CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4da97bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da978u; recomp_jump(c, 0x4da97bu); return;
}
__attribute__((noinline)) void fn_004da97b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 004da97b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 004da97f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4da981u; recomp_jump(c, 0x4da988u); return; }  /* 004da981 JE 0x4da988 */
    c->eip = 0x4da981u; recomp_jump(c, 0x4da983u); return;
}
__attribute__((noinline)) void fn_004da983(X86 *RECOMP_CTX c) {
    {   /* 004da983 CALL 0x614580 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da988u);
        recomp_call(c, 0x614580u);
    }
    c->eip = 0x4da983u; recomp_jump(c, 0x4da988u); return;
}
__attribute__((noinline)) void fn_004da988(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 004da988 MOV EDX,dword ptr [EBP] */
    {   /* 004da98b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004da98d MOV ECX,EBP */
    {   /* 004da98f CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x4da995u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da98fu; recomp_jump(c, 0x4da995u); return;
}
__attribute__((noinline)) void fn_004da995(X86 *RECOMP_CTX c) {
    {   /* 004da995 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4da997u; recomp_jump(c, 0x4daabfu); return; }  /* 004da997 JE 0x4daabf */
    c->eip = 0x4da997u; recomp_jump(c, 0x4da99du); return;
}
__attribute__((noinline)) void fn_004da99d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 004da99d MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 004da9a0 MOV ECX,EBP */
    {   /* 004da9a2 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x4da9a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da9a2u; recomp_jump(c, 0x4da9a8u); return;
}
__attribute__((noinline)) void fn_004da9a8(X86 *RECOMP_CTX c) {
    {   /* 004da9a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4da9aau; recomp_jump(c, 0x4daabfu); return; }  /* 004da9aa JE 0x4daabf */
    c->eip = 0x4da9aau; recomp_jump(c, 0x4da9b0u); return;
}
__attribute__((noinline)) void fn_004da9b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 004da9b0 MOV EDX,dword ptr [EBP] */
    {   /* 004da9b3 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004da9b5 MOV ECX,EBP */
    {   /* 004da9b7 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x4da9bdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da9b7u; recomp_jump(c, 0x4da9bdu); return;
}
__attribute__((noinline)) void fn_004da9bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004da9bd MOV ECX,EAX */
    {   /* 004da9bf CALL 0x46b1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da9c4u);
        recomp_call(c, 0x46b1c0u);
    }
    c->eip = 0x4da9bfu; recomp_jump(c, 0x4da9c4u); return;
}
__attribute__((noinline)) void fn_004da9c4(X86 *RECOMP_CTX c) {
    {   /* 004da9c4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4da9c6u; recomp_jump(c, 0x4daabfu); return; }  /* 004da9c6 JE 0x4daabf */
    c->eip = 0x4da9c6u; recomp_jump(c, 0x4da9ccu); return;
}
__attribute__((noinline)) void fn_004da9cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 004da9cc MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 004da9cf MOV ECX,EBP */
    {   /* 004da9d1 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x4da9d7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4da9d1u; recomp_jump(c, 0x4da9d7u); return;
}
__attribute__((noinline)) void fn_004da9d7(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004da9d7 MOV ESI,EAX */
    {   /* 004da9d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004da9db PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004da9dd MOV ECX,ESI */
    {   /* 004da9df CALL 0x46b600 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da9e4u);
        recomp_call(c, 0x46b600u);
    }
    c->eip = 0x4da9dfu; recomp_jump(c, 0x4da9e4u); return;
}
__attribute__((noinline)) void fn_004da9e4(X86 *RECOMP_CTX c) {
    {   /* 004da9e4 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004da9e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004da9e8 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004da9ea PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004da9ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004da9ee MOV ECX,ESI */
    {   /* 004da9f0 CALL 0x46d360 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da9f5u);
        recomp_call(c, 0x46d360u);
    }
    c->eip = 0x4da9f0u; recomp_jump(c, 0x4da9f5u); return;
}
__attribute__((noinline)) void fn_004da9f5(X86 *RECOMP_CTX c) {
    {   /* 004da9f5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004da9f7 MOV ECX,ESI */
    {   /* 004da9f9 CALL 0x469e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4da9feu);
        recomp_call(c, 0x469e70u);
    }
    c->eip = 0x4da9f9u; recomp_jump(c, 0x4da9feu); return;
}
__attribute__((noinline)) void fn_004da9fe(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004da9fe MOV EDI,EAX */
    {   /* 004daa00 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4daa02u; recomp_jump(c, 0x4daabfu); return; }  /* 004daa02 JE 0x4daabf */
    c->eip = 0x4daa02u; recomp_jump(c, 0x4daa08u); return;
}
__attribute__((noinline)) void fn_004daa08(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 004daa08 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 004daa0b MOV ECX,EBP */
    {   /* 004daa0d CALL dword ptr [EDX + 0x278] */
        uint32_t t_ = rd32((c->r[2] + 0x278u));
        c->r[4] -= 4; wr32(c->r[4], 0x4daa13u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4daa0du; recomp_jump(c, 0x4daa13u); return;
}
__attribute__((noinline)) void fn_004daa13(X86 *RECOMP_CTX c) {
    {   /* 004daa13 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4daa15u; recomp_jump(c, 0x4daa3du); return; }  /* 004daa15 JNE 0x4daa3d */
    c->eip = 0x4daa15u; recomp_jump(c, 0x4daa17u); return;
}
__attribute__((noinline)) void fn_004daa17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 004daa17 MOV EAX,dword ptr [EDI + 0x30] */
    c->r[2] = c->r[0];  /* 004daa1a MOV EDX,EAX */
    {   /* 004daa1c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004daa1d MOV ECX,EAX */
    {   /* 004daa1f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 004daa21 MOV dword ptr [ESP + 0x24],ECX */
    {   /* 004daa25 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004daa26 MOV ECX,ESI */
    wr32((c->r[7] + 0x48u), (uint32_t)(c->r[0]));  /* 004daa28 MOV dword ptr [EDI + 0x48],EAX */
    {   /* 004daa2b CALL 0x470190 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daa30u);
        recomp_call(c, 0x470190u);
    }
    c->eip = 0x4daa2bu; recomp_jump(c, 0x4daa30u); return;
}
__attribute__((noinline)) void fn_004daa30(X86 *RECOMP_CTX c) {
    {   /* 004daa30 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004daa31 MOV ECX,ESI */
    {   /* 004daa33 CALL 0x46ce00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daa38u);
        recomp_call(c, 0x46ce00u);
    }
    c->eip = 0x4daa33u; recomp_jump(c, 0x4daa38u); return;
}
__attribute__((noinline)) void fn_004daa38(X86 *RECOMP_CTX c) {
    c->eip = 0x4daa38u; recomp_jump(c, 0x4daabfu); return;  /* 004daa38 JMP 0x4daabf */
}
__attribute__((noinline)) void fn_004daa3d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x68u));  /* 004daa3d MOV EDI,dword ptr [EDI + 0x68] */
    {   /* 004daa40 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004daa42 MOV ECX,EDI */
    {   /* 004daa44 CALL 0x510400 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daa49u);
        recomp_call(c, 0x510400u);
    }
    c->eip = 0x4daa44u; recomp_jump(c, 0x4daa49u); return;
}
__attribute__((noinline)) void fn_004daa49(X86 *RECOMP_CTX c) {
    {   /* 004daa49 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004daa4a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004daa4d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004daa4f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004daa50 MOV ECX,ESI */
    {   /* 004daa52 CALL 0x470190 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daa57u);
        recomp_call(c, 0x470190u);
    }
    c->eip = 0x4daa52u; recomp_jump(c, 0x4daa57u); return;
}
__attribute__((noinline)) void fn_004daa57(X86 *RECOMP_CTX c) {
    {   /* 004daa57 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004daa58 MOV ECX,ESI */
    {   /* 004daa5a CALL 0x46ce00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daa5fu);
        recomp_call(c, 0x46ce00u);
    }
    c->eip = 0x4daa5au; recomp_jump(c, 0x4daa5fu); return;
}
__attribute__((noinline)) void fn_004daa5f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x28u));  /* 004daa5f MOV EAX,dword ptr [EBP + 0x28] */
    {   /* 004daa62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 004daa63 LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 004daa67 CALL 0x716c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daa6cu);
        recomp_call(c, 0x716c30u);
    }
    c->eip = 0x4daa67u; recomp_jump(c, 0x4daa6cu); return;
}
__attribute__((noinline)) void fn_004daa6c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 004daa6c LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 004daa70 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x2cu);  /* 004daa71 LEA EDX,dword ptr [ESP + 0x2c] */
    {   /* 004daa75 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x3cu);  /* 004daa76 LEA ECX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 004daa7a MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 004daa82 MOV dword ptr [ESP + 0x28],0x3f800000 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 004daa8a MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 004daa92 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daa97u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x4daa92u; recomp_jump(c, 0x4daa97u); return;
}
__attribute__((noinline)) void fn_004daa97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 004daa97 MOV ECX,dword ptr [EAX] */
    {   /* 004daa99 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 004daa9b MOV dword ptr [ESP + 0x20],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004daa9f MOV EDX,dword ptr [EAX + 0x4] */
    {   /* 004daaa2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004daaa4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 004daaa6 LEA ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 004daaaa MOV dword ptr [ESP + 0x2c],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004daaae MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 004daab1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004daab2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 004daab3 MOV dword ptr [ESP + 0x38],EAX */
    {   /* 004daab7 CALL 0x752e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daabcu);
        recomp_call(c, 0x752e90u);
    }
    c->eip = 0x4daab7u; recomp_jump(c, 0x4daabcu); return;
}
__attribute__((noinline)) void fn_004daabc(X86 *RECOMP_CTX c) {
    {   /* 004daabc ADD ESP,0x14 */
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
    c->eip = 0x4daabcu; recomp_jump(c, 0x4daabfu); return;
}
__attribute__((noinline)) void fn_004daabf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 004daabf MOV EDX,dword ptr [EBP] */
    {   /* 004daac2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004daac4 MOV ECX,EBP */
    {   /* 004daac6 CALL dword ptr [EDX + 0x198] */
        uint32_t t_ = rd32((c->r[2] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x4daaccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4daac6u; recomp_jump(c, 0x4daaccu); return;
}
__attribute__((noinline)) void fn_004daacc(X86 *RECOMP_CTX c) {
    {   /* 004daacc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4daaceu; recomp_jump(c, 0x4daadfu); return; }  /* 004daace JNE 0x4daadf */
    c->eip = 0x4daaceu; recomp_jump(c, 0x4daad0u); return;
}
__attribute__((noinline)) void fn_004daad0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 004daad0 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 004daad3 MOV ECX,EBP */
    {   /* 004daad5 CALL dword ptr [EAX + 0x19c] */
        uint32_t t_ = rd32((c->r[0] + 0x19cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4daadbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4daad5u; recomp_jump(c, 0x4daadbu); return;
}
__attribute__((noinline)) void fn_004daadb(X86 *RECOMP_CTX c) {
    {   /* 004daadb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4daaddu; recomp_jump(c, 0x4daae8u); return; }  /* 004daadd JE 0x4daae8 */
    c->eip = 0x4daaddu; recomp_jump(c, 0x4daadfu); return;
}
__attribute__((noinline)) void fn_004daadf(X86 *RECOMP_CTX c) {
    {   /* 004daadf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004daae1 MOV ECX,EBP */
    {   /* 004daae3 CALL 0x4d31d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daae8u);
        recomp_call(c, 0x4d31d0u);
    }
    c->eip = 0x4daae3u; recomp_jump(c, 0x4daae8u); return;
}
__attribute__((noinline)) void fn_004daae8(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004daae8 MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x4daae8u; recomp_jump(c, 0x4daaecu); return;
}
__attribute__((noinline)) void fn_004daaec(X86 *RECOMP_CTX c) {
    {   /* 004daaec PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004daaed MOV ECX,ESI */
    {   /* 004daaef CALL 0x421ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4daaf4u);
        recomp_call(c, 0x421ac0u);
    }
    c->eip = 0x4daaefu; recomp_jump(c, 0x4daaf4u); return;
}
__attribute__((noinline)) void fn_004daaf4(X86 *RECOMP_CTX c) {
    {   /* 004daaf4 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4daaf4u; recomp_jump(c, 0x4daaf6u); return;
}
__attribute__((noinline)) void fn_004daaf6(X86 *RECOMP_CTX c) {
    {   /* 004daaf6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4daaf6u; recomp_jump(c, 0x4daaf7u); return;
}
__attribute__((noinline)) void fn_004daaf7(X86 *RECOMP_CTX c) {
    {   /* 004daaf7 CMP EBX,EDI */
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
    wr32((c->r[4] + 0x5cu), (uint32_t)(0xffffffffu));  /* 004daaf9 MOV dword ptr [ESP + 0x5c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x4dab01u; recomp_jump(c, 0x4dab19u); return; }  /* 004dab01 JE 0x4dab19 */
    c->eip = 0x4dab01u; recomp_jump(c, 0x4dab03u); return;
}
__attribute__((noinline)) void fn_004dab03(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 004dab03 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 004dab06 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab07 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x4dab0du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4dab07u; recomp_jump(c, 0x4dab0du); return;
}
__attribute__((noinline)) void fn_004dab0d(X86 *RECOMP_CTX c) {
    {   /* 004dab0d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4dab0fu; recomp_jump(c, 0x4dab19u); return; }  /* 004dab0f JNE 0x4dab19 */
    c->eip = 0x4dab0fu; recomp_jump(c, 0x4dab11u); return;
}
__attribute__((noinline)) void fn_004dab11(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 004dab11 MOV EDX,dword ptr [EBX] */
    {   /* 004dab13 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004dab15 MOV ECX,EBX */
    {   /* 004dab17 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4dab19u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4dab17u; recomp_jump(c, 0x4dab19u); return;
}
__attribute__((noinline)) void fn_004dab19(X86 *RECOMP_CTX c) {
    {   /* 004dab19 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 004dab1a MOV EAX,EBX */
    {   /* 004dab1c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004dab1d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 004dab1e MOV ECX,dword ptr [ESP + 0x48] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004dab22 MOV dword ptr FS:[0x0],ECX */
    {   /* 004dab29 ADD ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004dab2c RET */
}
__attribute__((noinline)) void fn_004dab2d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 004dab2d MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 004dab31 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004dab33 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004dab34 MOV dword ptr FS:[0x0],ECX */
    {   /* 004dab3b ADD ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004dab3e RET */
}
__attribute__((noinline)) void fn_004dab40(X86 *RECOMP_CTX c) {
    {   /* 004dab40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab41 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 004dab43 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 004dab47 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x4u))) & 0xffu);  /* 004dab49 MOV AL,byte ptr [EDI + 0x4] */
    c->r[6] = c->r[1];  /* 004dab4c MOV ESI,ECX */
    {   /* 004dab4e XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004dab50 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab51 CALL 0x4c1720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4dab56u);
        recomp_call(c, 0x4c1720u);
    }
    c->eip = 0x4dab51u; recomp_jump(c, 0x4dab56u); return;
}
__attribute__((noinline)) void fn_004dab56(X86 *RECOMP_CTX c) {
    {   /* 004dab56 ADD ESP,0x4 */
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
    {   /* 004dab59 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4dab5bu; recomp_jump(c, 0x4dabeeu); return; }  /* 004dab5b JE 0x4dabee */
    c->eip = 0x4dab5bu; recomp_jump(c, 0x4dab61u); return;
}
__attribute__((noinline)) void fn_004dab61(X86 *RECOMP_CTX c) {
    {   /* 004dab61 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab62 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab64 PUSH 0xab4624 */
        uint32_t v_ = 0xab4624u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab69 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab6e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab70 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dab71 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4dab76u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4dab71u; recomp_jump(c, 0x4dab76u); return;
}
__attribute__((noinline)) void fn_004dab76(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004dab76 MOV EDX,dword ptr [EAX] */
    {   /* 004dab78 ADD ESP,0x14 */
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
    c->r[1] = c->r[0];  /* 004dab7b MOV ECX,EAX */
    {   /* 004dab7d CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4dab7fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4dab7du; recomp_jump(c, 0x4dab7fu); return;
}
__attribute__((noinline)) void fn_004dab7f(X86 *RECOMP_CTX c) {
    {   /* 004dab7f ADD ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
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
    c->r[5] = c->r[0];  /* 004dab82 MOV EBP,EAX */
    c->r[0] = rd32(c->r[6]);  /* 004dab84 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004dab86 MOV ECX,ESI */
    {   /* 004dab88 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x4dab8au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4dab88u; recomp_jump(c, 0x4dab8au); return;
}
__attribute__((noinline)) void fn_004dab8a(X86 *RECOMP_CTX c) {
    {   /* 004dab8a CMP EBP,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x4dab8cu; recomp_jump(c, 0x4dabd9u); return; }  /* 004dab8c JNE 0x4dabd9 */
    c->eip = 0x4dab8cu; recomp_jump(c, 0x4dab8eu); return;
}
__attribute__((noinline)) void fn_004dab8e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[7] + 0x4u)));  /* 004dab8e MOVZX EAX,byte ptr [EDI + 0x4] */
    {   /* 004dab92 CMP EAX,0x31 */
        uint32_t a_ = c->r[0], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4dab95u; recomp_jump(c, 0x4dac04u); return; }  /* 004dab95 JL 0x4dac04 */
    c->eip = 0x4dab95u; recomp_jump(c, 0x4dab97u); return;
}
__attribute__((noinline)) void fn_004dab97(X86 *RECOMP_CTX c) {
    {   /* 004dab97 CMP EAX,0x33 */
        uint32_t a_ = c->r[0], b_ = 0x33u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x4dab9au; recomp_jump(c, 0x4dabaau); return; }  /* 004dab9a JLE 0x4dabaa */
    c->eip = 0x4dab9au; recomp_jump(c, 0x4dab9cu); return;
}
__attribute__((noinline)) void fn_004dab9c(X86 *RECOMP_CTX c) {
    {   /* 004dab9c CMP EAX,0x36 */
        uint32_t a_ = c->r[0], b_ = 0x36u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4dab9fu; recomp_jump(c, 0x4dac04u); return; }  /* 004dab9f JNE 0x4dac04 */
    c->eip = 0x4dab9fu; recomp_jump(c, 0x4daba1u); return;
}
__attribute__((noinline)) void fn_004daba1(X86 *RECOMP_CTX c) {
    {   /* 004daba1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004daba2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004daba3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004daba4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004daba6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004daba7 RET 0x4 */
}
__attribute__((noinline)) void fn_004dabaa(X86 *RECOMP_CTX c) {
    {   /* 004dabaa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dabac PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dabb1 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dabb6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dabb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dabb9 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4dabbeu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4dabb9u; recomp_jump(c, 0x4dabbeu); return;
}
__attribute__((noinline)) void fn_004dabbe(X86 *RECOMP_CTX c) {
    {   /* 004dabbe ADD ESP,0x14 */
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
    {   /* 004dabc1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4dabc3u; recomp_jump(c, 0x4daba1u); return; }  /* 004dabc3 JE 0x4daba1 */
    c->eip = 0x4dabc3u; recomp_jump(c, 0x4dabc5u); return;
}
__attribute__((noinline)) void fn_004dabc5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004dabc5 MOV ECX,EAX */
    {   /* 004dabc7 CALL 0x4d0fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4dabccu);
        recomp_call(c, 0x4d0fd0u);
    }
    c->eip = 0x4dabc7u; recomp_jump(c, 0x4dabccu); return;
}
__attribute__((noinline)) void fn_004dabcc(X86 *RECOMP_CTX c) {
    {   /* 004dabcc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4dabceu; recomp_jump(c, 0x4daba1u); return; }  /* 004dabce JNE 0x4daba1 */
    c->eip = 0x4dabceu; recomp_jump(c, 0x4dabd0u); return;
}
__attribute__((noinline)) void fn_004dabd0(X86 *RECOMP_CTX c) {
    {   /* 004dabd0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004dabd1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004dabd2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004dabd3 MOV AL,0x1 */
    {   /* 004dabd5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004dabd6 RET 0x4 */
}
__attribute__((noinline)) void fn_004dabd9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004dabd9 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004dabdb MOV ECX,ESI */
    {   /* 004dabdd CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x4dabdfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4dabddu; recomp_jump(c, 0x4dabdfu); return;
}
__attribute__((noinline)) void fn_004dabdf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004dabdf MOV EDX,dword ptr [EAX] */
    {   /* 004dabe1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004dabe2 MOV ECX,EAX */
    {   /* 004dabe4 CALL dword ptr [EDX + 0x34] */
        uint32_t t_ = rd32((c->r[2] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x4dabe7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4dabe4u; recomp_jump(c, 0x4dabe7u); return;
}
__attribute__((noinline)) void fn_004dabe7(X86 *RECOMP_CTX c) {
    {   /* 004dabe7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004dabe8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004dabe9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004dabea POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004dabeb RET 0x4 */
}
__attribute__((noinline)) void fn_004dabee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 004dabee MOV EAX,dword ptr [ESI + 0x18] */
    c->r[1] = (c->r[6] + 0x18u);  /* 004dabf1 LEA ECX,dword ptr [ESI + 0x18] */
    {   /* 004dabf4 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x4dabf6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4dabf4u; recomp_jump(c, 0x4dabf6u); return;
}
__attribute__((noinline)) void fn_004dabf6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004dabf6 MOV EDX,dword ptr [EAX] */
    {   /* 004dabf8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004dabf9 MOV ECX,EAX */
    {   /* 004dabfb CALL dword ptr [EDX + 0x34] */
        uint32_t t_ = rd32((c->r[2] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x4dabfeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4dabfbu; recomp_jump(c, 0x4dabfeu); return;
}
__attribute__((noinline)) void fn_004dabfe(X86 *RECOMP_CTX c) {
    {   /* 004dabfe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004dabff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004dac00 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004dac01 RET 0x4 */
}
__attribute__((noinline)) void fn_004dac04(X86 *RECOMP_CTX c) {
    {   /* 004dac04 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004dac05 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004dac06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004dac07 MOV AL,BL */
    {   /* 004dac09 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004dac0a RET 0x4 */
}
__attribute__((noinline)) void fn_004dac10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004dac10 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 004dac14 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dac16 PUSH 0xab533c */
        uint32_t v_ = 0xab533cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dac1b PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dac20 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dac22 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dac23 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dac25 CALL 0x466030 */
        c->r[4] -= 4; wr32(c->r[4], 0x4dac2au);
        recomp_call(c, 0x466030u);
    }
    c->eip = 0x4dac25u; recomp_jump(c, 0x4dac2au); return;
}
__attribute__((noinline)) void fn_004dac2a(X86 *RECOMP_CTX c) {
    {   /* 004dac2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dac2b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4dac30u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4dac2bu; recomp_jump(c, 0x4dac30u); return;
}
__attribute__((noinline)) void fn_004dac30(X86 *RECOMP_CTX c) {
    {   /* 004dac30 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004dac33 RET 0x8 */
}
__attribute__((noinline)) void fn_004dac40(X86 *RECOMP_CTX c) {
    {   /* 004dac40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 004dac41 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 004dac45 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dac46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004dac47 MOV ESI,ECX */
    {   /* 004dac49 CALL 0x465f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4dac4eu);
        recomp_call(c, 0x465f00u);
    }
    c->eip = 0x4dac49u; recomp_jump(c, 0x4dac4eu); return;
}
__attribute__((noinline)) void fn_004dac4e(X86 *RECOMP_CTX c) {
    {   /* 004dac4e TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4dac50u; recomp_jump(c, 0x4dac6du); return; }  /* 004dac50 JE 0x4dac6d */
    c->eip = 0x4dac50u; recomp_jump(c, 0x4dac52u); return;
}
__attribute__((noinline)) void fn_004dac52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 004dac52 MOV EAX,dword ptr [ESI + 0x20] */
    {   /* 004dac55 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4dac57u; recomp_jump(c, 0x4dac6du); return; }  /* 004dac57 JE 0x4dac6d */
    c->eip = 0x4dac57u; recomp_jump(c, 0x4dac59u); return;
}
__attribute__((noinline)) void fn_004dac59(X86 *RECOMP_CTX c) {
L_004dac59: ;
    c->r[1] = c->r[0];  /* 004dac59 MOV ECX,EAX */
L_004dac5b: ;
    c->r[0] = rd32(c->r[1]);  /* 004dac5b MOV EAX,dword ptr [ECX] */
L_004dac5d: ;
    {   /* 004dac5d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
L_004dac5e: ;
    {   /* 004dac5e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
L_004dac5f: ;
    wr32((c->r[4] + 0x4u), (uint32_t)(0x1u));  /* 004dac5f MOV dword ptr [ESP + 0x4],0x1 */
L_004dac67: ;
    {   /* 004dac67 JMP dword ptr [EAX + 0x90] */
        uint32_t t_ = rd32((c->r[0] + 0x90u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004dac6d(X86 *RECOMP_CTX c) {
    {   /* 004dac6d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004dac6e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004dac6f RET 0x4 */
}
__attribute__((noinline)) void fn_004dac80(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[1] + 0x30u))) & 0xffffu);  /* 004dac80 MOV AX,word ptr [ECX + 0x30] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004dac84 RET */
}
__attribute__((noinline)) void fn_004dac90(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb544u)) & 0xffu);  /* 004dac90 MOV AL,byte ptr [0xadb544] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004dac95 RET */
}
__attribute__((noinline)) void fn_004daca0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 004daca0 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 004daca2 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x7f7fffffu));  /* 004daca8 MOV dword ptr [EAX + 0x4],0x7f7fffff */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004dacaf RET */
}
__attribute__((noinline)) void fn_004dacb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004dacb0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004dacb4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4dacb6u; recomp_jump(c, 0x4dacf5u); return; }  /* 004dacb6 JE 0x4dacf5 */
    c->eip = 0x4dacb6u; recomp_jump(c, 0x4dacb8u); return;
}
__attribute__((noinline)) void fn_004dacb8(X86 *RECOMP_CTX c) {
    {   /* 004dacb8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004dacb9 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004dacbd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4dacbfu; recomp_jump(c, 0x4dacf4u); return; }  /* 004dacbf JE 0x4dacf4 */
    c->eip = 0x4dacbfu; recomp_jump(c, 0x4dacc1u); return;
}
__attribute__((noinline)) void fn_004dacc1(X86 *RECOMP_CTX c) {
    {   /* 004dacc1 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[0] + 0x4u);  /* 004dacc3 LEA ECX,dword ptr [EAX + 0x4] */
    c->eip = 0x4dacc3u; recomp_jump(c, 0x4dacc6u); return;
}
__attribute__((noinline)) void fn_004dacc6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 004dacc6 FLD float ptr [ESP + 0x10] */
    {   /* 004dacca FCOMP float ptr [ECX] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[1]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004daccc FNSTSW AX */
    {   /* 004dacce TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4dacd1u; recomp_jump(c, 0x4dace7u); return; }  /* 004dacd1 JP 0x4dace7 */
    c->eip = 0x4dacd1u; recomp_jump(c, 0x4dacd3u); return;
}
__attribute__((noinline)) void fn_004dacd3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xfffffffcu));  /* 004dacd3 MOV EAX,dword ptr [ECX + -0x4] */
    fpush(c, (double)rdf32(c->r[1]));  /* 004dacd6 FLD float ptr [ECX] */
    wr32((c->r[1] + 0xfffffffcu), (uint32_t)(c->r[6]));  /* 004dacd8 MOV dword ptr [ECX + -0x4],ESI */
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004dacdb MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004dacdf FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 004dace3 MOV dword ptr [ECX],ESI */
    c->r[6] = c->r[0];  /* 004dace5 MOV ESI,EAX */
    c->eip = 0x4dace5u; recomp_jump(c, 0x4dace7u); return;
}
__attribute__((noinline)) void fn_004dace7(X86 *RECOMP_CTX c) {
    {   /* 004dace7 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4dace9u; recomp_jump(c, 0x4dacf4u); return; }  /* 004dace9 JE 0x4dacf4 */
    c->eip = 0x4dace9u; recomp_jump(c, 0x4dacebu); return;
}
__attribute__((noinline)) void fn_004daceb(X86 *RECOMP_CTX c) {
    {   /* 004daceb INC EDX */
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
    {   /* 004dacec ADD ECX,0x8 */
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
    {   /* 004dacef CMP EDX,0x5 */
        uint32_t a_ = c->r[2], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4dacf2u; recomp_jump(c, 0x4dacc6u); return; }  /* 004dacf2 JL 0x4dacc6 */
    c->eip = 0x4dacf2u; recomp_jump(c, 0x4dacf4u); return;
}
__attribute__((noinline)) void fn_004dacf4(X86 *RECOMP_CTX c) {
    {   /* 004dacf4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4dacf4u; recomp_jump(c, 0x4dacf5u); return;
}
__attribute__((noinline)) void fn_004dacf5(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004dacf5 RET */
}
__attribute__((noinline)) void fn_004dad00(X86 *RECOMP_CTX c) {
    {   /* 004dad00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004dad01 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004dad03 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004dad06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa0347cu));  /* 004dad07 MOV dword ptr [ESI],0xa0347c */
    {   /* 004dad0d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4dad12u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4dad0du; recomp_jump(c, 0x4dad12u); return;
}
__attribute__((noinline)) void fn_004dad12(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 004dad12 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 004dad16 ADD ESP,0x4 */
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
    {   /* 004dad19 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4dad1bu; recomp_jump(c, 0x4dad26u); return; }  /* 004dad1b JE 0x4dad26 */
    c->eip = 0x4dad1bu; recomp_jump(c, 0x4dad1du); return;
}
__attribute__((noinline)) void fn_004dad1d(X86 *RECOMP_CTX c) {
    {   /* 004dad1d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dad1e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4dad23u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4dad1eu; recomp_jump(c, 0x4dad23u); return;
}
__attribute__((noinline)) void fn_004dad23(X86 *RECOMP_CTX c) {
    {   /* 004dad23 ADD ESP,0x4 */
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
    c->eip = 0x4dad23u; recomp_jump(c, 0x4dad26u); return;
}
__attribute__((noinline)) void fn_004dad26(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004dad26 MOV EAX,ESI */
    {   /* 004dad28 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004dad29 RET 0x4 */
}
__attribute__((noinline)) void fn_004dad30(X86 *RECOMP_CTX c) {
    {   /* 004dad30 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004dad31 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004dad32 MOV ESI,ECX */
    {   /* 004dad34 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x1cu));  /* 004dad35 MOV EDI,dword ptr [ESI + 0x1c] */
    {   /* 004dad38 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004dad3a CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4dad3cu; recomp_jump(c, 0x4dad5bu); return; }  /* 004dad3c JE 0x4dad5b */
    c->eip = 0x4dad3cu; recomp_jump(c, 0x4dad3eu); return;
}
bool unit_004da8ac(X86* c, uint32_t va) {
    switch (va) {
    case 0x4da8ac: fn_004da8ac(c); return true;
    case 0x4da8b3: fn_004da8b3(c); return true;
    case 0x4da8ba: fn_004da8ba(c); return true;
    case 0x4da8c1: fn_004da8c1(c); return true;
    case 0x4da8c8: fn_004da8c8(c); return true;
    case 0x4da8d7: fn_004da8d7(c); return true;
    case 0x4da8e2: fn_004da8e2(c); return true;
    case 0x4da8e6: fn_004da8e6(c); return true;
    case 0x4da8ef: fn_004da8ef(c); return true;
    case 0x4da8fc: fn_004da8fc(c); return true;
    case 0x4da902: fn_004da902(c); return true;
    case 0x4da916: fn_004da916(c); return true;
    case 0x4da923: fn_004da923(c); return true;
    case 0x4da92c: fn_004da92c(c); return true;
    case 0x4da930: fn_004da930(c); return true;
    case 0x4da937: fn_004da937(c); return true;
    case 0x4da942: fn_004da942(c); return true;
    case 0x4da94a: fn_004da94a(c); return true;
    case 0x4da955: fn_004da955(c); return true;
    case 0x4da95c: fn_004da95c(c); return true;
    case 0x4da961: fn_004da961(c); return true;
    case 0x4da965: fn_004da965(c); return true;
    case 0x4da96c: fn_004da96c(c); return true;
    case 0x4da974: fn_004da974(c); return true;
    case 0x4da97b: fn_004da97b(c); return true;
    case 0x4da983: fn_004da983(c); return true;
    case 0x4da988: fn_004da988(c); return true;
    case 0x4da995: fn_004da995(c); return true;
    case 0x4da99d: fn_004da99d(c); return true;
    case 0x4da9a8: fn_004da9a8(c); return true;
    case 0x4da9b0: fn_004da9b0(c); return true;
    case 0x4da9bd: fn_004da9bd(c); return true;
    case 0x4da9c4: fn_004da9c4(c); return true;
    case 0x4da9cc: fn_004da9cc(c); return true;
    case 0x4da9d7: fn_004da9d7(c); return true;
    case 0x4da9e4: fn_004da9e4(c); return true;
    case 0x4da9f5: fn_004da9f5(c); return true;
    case 0x4da9fe: fn_004da9fe(c); return true;
    case 0x4daa08: fn_004daa08(c); return true;
    case 0x4daa13: fn_004daa13(c); return true;
    case 0x4daa17: fn_004daa17(c); return true;
    case 0x4daa30: fn_004daa30(c); return true;
    case 0x4daa38: fn_004daa38(c); return true;
    case 0x4daa3d: fn_004daa3d(c); return true;
    case 0x4daa49: fn_004daa49(c); return true;
    case 0x4daa57: fn_004daa57(c); return true;
    case 0x4daa5f: fn_004daa5f(c); return true;
    case 0x4daa6c: fn_004daa6c(c); return true;
    case 0x4daa97: fn_004daa97(c); return true;
    case 0x4daabc: fn_004daabc(c); return true;
    case 0x4daabf: fn_004daabf(c); return true;
    case 0x4daacc: fn_004daacc(c); return true;
    case 0x4daad0: fn_004daad0(c); return true;
    case 0x4daadb: fn_004daadb(c); return true;
    case 0x4daadf: fn_004daadf(c); return true;
    case 0x4daae8: fn_004daae8(c); return true;
    case 0x4daaec: fn_004daaec(c); return true;
    case 0x4daaf4: fn_004daaf4(c); return true;
    case 0x4daaf6: fn_004daaf6(c); return true;
    case 0x4daaf7: fn_004daaf7(c); return true;
    case 0x4dab03: fn_004dab03(c); return true;
    case 0x4dab0d: fn_004dab0d(c); return true;
    case 0x4dab11: fn_004dab11(c); return true;
    case 0x4dab19: fn_004dab19(c); return true;
    case 0x4dab2d: fn_004dab2d(c); return true;
    case 0x4dab40: fn_004dab40(c); return true;
    case 0x4dab56: fn_004dab56(c); return true;
    case 0x4dab61: fn_004dab61(c); return true;
    case 0x4dab76: fn_004dab76(c); return true;
    case 0x4dab7f: fn_004dab7f(c); return true;
    case 0x4dab8a: fn_004dab8a(c); return true;
    case 0x4dab8e: fn_004dab8e(c); return true;
    case 0x4dab97: fn_004dab97(c); return true;
    case 0x4dab9c: fn_004dab9c(c); return true;
    case 0x4daba1: fn_004daba1(c); return true;
    case 0x4dabaa: fn_004dabaa(c); return true;
    case 0x4dabbe: fn_004dabbe(c); return true;
    case 0x4dabc5: fn_004dabc5(c); return true;
    case 0x4dabcc: fn_004dabcc(c); return true;
    case 0x4dabd0: fn_004dabd0(c); return true;
    case 0x4dabd9: fn_004dabd9(c); return true;
    case 0x4dabdf: fn_004dabdf(c); return true;
    case 0x4dabe7: fn_004dabe7(c); return true;
    case 0x4dabee: fn_004dabee(c); return true;
    case 0x4dabf6: fn_004dabf6(c); return true;
    case 0x4dabfe: fn_004dabfe(c); return true;
    case 0x4dac04: fn_004dac04(c); return true;
    case 0x4dac10: fn_004dac10(c); return true;
    case 0x4dac2a: fn_004dac2a(c); return true;
    case 0x4dac30: fn_004dac30(c); return true;
    case 0x4dac40: fn_004dac40(c); return true;
    case 0x4dac4e: fn_004dac4e(c); return true;
    case 0x4dac52: fn_004dac52(c); return true;
    case 0x4dac59: fn_004dac59(c); return true;
    case 0x4dac6d: fn_004dac6d(c); return true;
    case 0x4dac80: fn_004dac80(c); return true;
    case 0x4dac90: fn_004dac90(c); return true;
    case 0x4daca0: fn_004daca0(c); return true;
    case 0x4dacb0: fn_004dacb0(c); return true;
    case 0x4dacb8: fn_004dacb8(c); return true;
    case 0x4dacc1: fn_004dacc1(c); return true;
    case 0x4dacc6: fn_004dacc6(c); return true;
    case 0x4dacd3: fn_004dacd3(c); return true;
    case 0x4dace7: fn_004dace7(c); return true;
    case 0x4daceb: fn_004daceb(c); return true;
    case 0x4dacf4: fn_004dacf4(c); return true;
    case 0x4dacf5: fn_004dacf5(c); return true;
    case 0x4dad00: fn_004dad00(c); return true;
    case 0x4dad12: fn_004dad12(c); return true;
    case 0x4dad1d: fn_004dad1d(c); return true;
    case 0x4dad23: fn_004dad23(c); return true;
    case 0x4dad26: fn_004dad26(c); return true;
    case 0x4dad30: fn_004dad30(c); return true;
    default: return false;
    }
}
