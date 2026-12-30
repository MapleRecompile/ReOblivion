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
__attribute__((noinline)) void fn_0089e9e0(X86 *RECOMP_CTX c) {
    {   /* 0089e9e0 ADD ECX,0x108 */
        uint32_t a_ = c->r[1], b_ = 0x108u;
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
    wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));  /* 0089e9e6 FST float ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[1]);  /* 0089e9ea MOV EAX,dword ptr [ECX] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0089e9ec FSUB ST1 */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0089e9ee MOV EDX,dword ptr [ECX + 0x4] */
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 0089e9f1 MOV dword ptr [ESP],EAX */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0089e9f4 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0089e9f7 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0089e9fb MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 0089e9ff MOV dword ptr [ESP + 0x4],EDX */
    fdrop(c);  /* 0089ea03 FSTP ST0 */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0089ea05 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0089ea09 MOV dword ptr [ESP + 0x8],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 0089ea0d MOV dword ptr [ESP + 0x18],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0089ea15 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0089ea19 MOV dword ptr [ESP + 0x1c],0x0 */
    wr32(0xb52ea4u, (uint32_t)(c->r[1]));  /* 0089ea21 MOV dword ptr [0xb52ea4],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0089ea27 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32(0xb52ea8u, (uint32_t)(c->r[2]));  /* 0089ea2b MOV dword ptr [0xb52ea8],EDX */
    c->r[2] = rd32(c->r[4]);  /* 0089ea31 MOV EDX,dword ptr [ESP] */
    wr32(0xb52eacu, (uint32_t)(c->r[0]));  /* 0089ea34 MOV dword ptr [0xb52eac],EAX */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0089ea39 MOV EAX,dword ptr [ESP + 0x4] */
    wr32(0xb52eb0u, (uint32_t)(c->r[1]));  /* 0089ea3d MOV dword ptr [0xb52eb0],ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0089ea43 MOV ECX,dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0089ea47 MOV dword ptr [ESP + 0x10],EDX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0089ea4b MOV dword ptr [ESP + 0x1c],0x0 */
    wr32(0xb52e94u, (uint32_t)(c->r[2]));  /* 0089ea53 MOV dword ptr [0xb52e94],EDX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0089ea59 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0089ea5d MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0089ea61 MOV dword ptr [ESP + 0x18],ECX */
    wr32(0xb52e98u, (uint32_t)(c->r[0]));  /* 0089ea65 MOV dword ptr [0xb52e98],EAX */
    wr32(0xb52e9cu, (uint32_t)(c->r[1]));  /* 0089ea6a MOV dword ptr [0xb52e9c],ECX */
    wr32(0xb52ea0u, (uint32_t)(c->r[2]));  /* 0089ea70 MOV dword ptr [0xb52ea0],EDX */
    {   /* 0089ea76 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0089ea79 RET 0xc */
}
__attribute__((noinline)) void fn_0089ea7c(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0089ea7c FSTP ST0 */
    fdrop(c);  /* 0089ea7e FSTP ST0 */
    c->eip = 0x89ea7eu; recomp_jump(c, 0x89ea80u); return;
}
__attribute__((noinline)) void fn_0089ea80(X86 *RECOMP_CTX c) {
    {   /* 0089ea80 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0089ea83 RET 0xc */
}
__attribute__((noinline)) void fn_0089ea90(X86 *RECOMP_CTX c) {
    {   /* 0089ea90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0089ea91 MOV ESI,ECX */
    {   /* 0089ea93 CALL 0x89a660 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ea98u);
        recomp_call(c, 0x89a660u);
    }
    c->eip = 0x89ea93u; recomp_jump(c, 0x89ea98u); return;
}
__attribute__((noinline)) void fn_0089ea98(X86 *RECOMP_CTX c) {
    {   /* 0089ea98 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ea9du; recomp_jump(c, 0x89eaa8u); return; }  /* 0089ea9d JE 0x89eaa8 */
    c->eip = 0x89ea9du; recomp_jump(c, 0x89ea9fu); return;
}
__attribute__((noinline)) void fn_0089ea9f(X86 *RECOMP_CTX c) {
    {   /* 0089ea9f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089eaa0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89eaa5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x89eaa0u; recomp_jump(c, 0x89eaa5u); return;
}
__attribute__((noinline)) void fn_0089eaa5(X86 *RECOMP_CTX c) {
    {   /* 0089eaa5 ADD ESP,0x4 */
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
    c->eip = 0x89eaa5u; recomp_jump(c, 0x89eaa8u); return;
}
__attribute__((noinline)) void fn_0089eaa8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0089eaa8 MOV EAX,ESI */
    {   /* 0089eaaa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0089eaab RET 0x4 */
}
__attribute__((noinline)) void fn_0089eab0(X86 *RECOMP_CTX c) {
    {   /* 0089eab0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0089eab2 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0089eab8 PUSH 0x990938 */
        uint32_t v_ = 0x990938u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089eabd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0089eabe MOV EAX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0089eac2 MOV dword ptr FS:[0x0],ESP */
    {   /* 0089eac9 SUB ESP,0x20 */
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
    {   /* 0089eacc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089eacd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089eace PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089eacf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x40u));  /* 0089ead0 MOV EDI,dword ptr [ESP + 0x40] */
    {   /* 0089ead4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ead6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ead7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0089ead8 MOV ESI,ECX */
    {   /* 0089eada CALL 0x909dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89eadfu);
        recomp_call(c, 0x909dc0u);
    }
    c->eip = 0x89eadau; recomp_jump(c, 0x89eadfu); return;
}
__attribute__((noinline)) void fn_0089eadf(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0089eadf MOV EBX,EAX */
    {   /* 0089eae1 TEST byte ptr [EDI + 0x180],0x2 */
        uint32_t r_ = (rd8((c->r[7] + 0x180u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[6] + 0x24u));  /* 0089eae8 MOV EDI,dword ptr [ESI + 0x24] */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x89eaebu; recomp_jump(c, 0x89eb01u); return; }  /* 0089eaeb JBE 0x89eb01 */
    c->eip = 0x89eaebu; recomp_jump(c, 0x89eaedu); return;
}
__attribute__((noinline)) void fn_0089eaed(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x90u));  /* 0089eaed MOV EBP,dword ptr [ESI + 0x90] */
    {   /* 0089eaf3 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x89eaf5u; recomp_jump(c, 0x89eb3au); return; }  /* 0089eaf5 JE 0x89eb3a */
    c->eip = 0x89eaf5u; recomp_jump(c, 0x89eaf7u); return;
}
__attribute__((noinline)) void fn_0089eaf7(X86 *RECOMP_CTX c) {
    {   /* 0089eaf7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89eaf9u; recomp_jump(c, 0x89eb29u); return; }  /* 0089eaf9 JE 0x89eb29 */
    c->eip = 0x89eaf9u; recomp_jump(c, 0x89eafbu); return;
}
__attribute__((noinline)) void fn_0089eafb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0089eafb LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0089eafe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x89eaffu; recomp_jump(c, 0x89eb13u); return;  /* 0089eaff JMP 0x89eb13 */
}
__attribute__((noinline)) void fn_0089eb01(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x8cu));  /* 0089eb01 MOV EBP,dword ptr [ESI + 0x8c] */
    {   /* 0089eb07 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x89eb09u; recomp_jump(c, 0x89eb3au); return; }  /* 0089eb09 JE 0x89eb3a */
    c->eip = 0x89eb09u; recomp_jump(c, 0x89eb0bu); return;
}
__attribute__((noinline)) void fn_0089eb0b(X86 *RECOMP_CTX c) {
    {   /* 0089eb0b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89eb0du; recomp_jump(c, 0x89eb29u); return; }  /* 0089eb0d JE 0x89eb29 */
    c->eip = 0x89eb0du; recomp_jump(c, 0x89eb0fu); return;
}
__attribute__((noinline)) void fn_0089eb0f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0089eb0f LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0089eb12 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x89eb12u; recomp_jump(c, 0x89eb13u); return;
}
__attribute__((noinline)) void fn_0089eb13(X86 *RECOMP_CTX c) {
    {   /* 0089eb13 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x89eb19u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89eb13u; recomp_jump(c, 0x89eb19u); return;
}
__attribute__((noinline)) void fn_0089eb19(X86 *RECOMP_CTX c) {
    {   /* 0089eb19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89eb1bu; recomp_jump(c, 0x89eb29u); return; }  /* 0089eb1b JNE 0x89eb29 */
    c->eip = 0x89eb1bu; recomp_jump(c, 0x89eb1du); return;
}
__attribute__((noinline)) void fn_0089eb1d(X86 *RECOMP_CTX c) {
    {   /* 0089eb1d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89eb1fu; recomp_jump(c, 0x89eb29u); return; }  /* 0089eb1f JE 0x89eb29 */
    c->eip = 0x89eb1fu; recomp_jump(c, 0x89eb21u); return;
}
__attribute__((noinline)) void fn_0089eb21(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0089eb21 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0089eb23 MOV ECX,EDI */
    {   /* 0089eb25 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089eb27 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x89eb29u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89eb27u; recomp_jump(c, 0x89eb29u); return;
}
__attribute__((noinline)) void fn_0089eb29(X86 *RECOMP_CTX c) {
    {   /* 0089eb29 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[5]));  /* 0089eb2b MOV dword ptr [ESI + 0x24],EBP */
    if (c->eflags_zf) { c->eip = 0x89eb2eu; recomp_jump(c, 0x89eb3au); return; }  /* 0089eb2e JE 0x89eb3a */
    c->eip = 0x89eb2eu; recomp_jump(c, 0x89eb30u); return;
}
__attribute__((noinline)) void fn_0089eb30(X86 *RECOMP_CTX c) {
    {   /* 0089eb30 ADD EBP,0x4 */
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
    {   /* 0089eb33 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089eb34 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x89eb3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89eb34u; recomp_jump(c, 0x89eb3au); return;
}
__attribute__((noinline)) void fn_0089eb3a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0089eb3a FLD float ptr [0xa60f94] */
    wrf32(0xb52fb8u, fto_float(c, ST(c, 0)));  /* 0089eb40 FST float ptr [0xb52fb8] */
    wrf32(0xb52fbcu, fto_float(c, ST(c, 0)));  /* 0089eb46 FST float ptr [0xb52fbc] */
    c->r[0] = rd32((c->r[6] + 0x9cu));  /* 0089eb4c MOV EAX,dword ptr [ESI + 0x9c] */
    wr32((c->r[0] + 0x20u), (uint32_t)(0xbu));  /* 0089eb52 MOV dword ptr [EAX + 0x20],0xb */
    c->r[0] = rd32(0xb53458u);  /* 0089eb59 MOV EAX,dword ptr [0xb53458] */
    wr8((c->r[0] + 0x8u), (uint8_t)(0x0u));  /* 0089eb5e MOV byte ptr [EAX + 0x8],0x0 */
    c->r[1] = rd32(0xb53454u);  /* 0089eb62 MOV ECX,dword ptr [0xb53454] */
    wr8((c->r[1] + 0x8u), (uint8_t)(0x0u));  /* 0089eb68 MOV byte ptr [ECX + 0x8],0x0 */
    c->r[1] = rd32(0xad25acu);  /* 0089eb6c MOV ECX,dword ptr [0xad25ac] */
    {   /* 0089eb72 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089eb74 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x89eb76u; recomp_jump(c, 0x89eb95u); return; }  /* 0089eb76 JLE 0x89eb95 */
    c->eip = 0x89eb76u; recomp_jump(c, 0x89eb78u); return;
}
__attribute__((noinline)) void fn_0089eb78(X86 *RECOMP_CTX c) {
    c->eip = 0x89eb78u; recomp_jump(c, 0x89eb80u); return;  /* 0089eb78 JMP 0x89eb80 */
}
__attribute__((noinline)) void fn_0089eb80(X86 *RECOMP_CTX c) {
L_0089eb80: ;
    wr8((c->r[0] * 2u + 0xb52c5au), (uint8_t)(0x0u));  /* 0089eb80 MOV byte ptr [EAX*0x2 + 0xb52c5a],0x0 */
    wr8((c->r[0] * 2u + 0xb52c59u), (uint8_t)(0x0u));  /* 0089eb88 MOV byte ptr [EAX*0x2 + 0xb52c59],0x0 */
    {   /* 0089eb90 INC EAX */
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
    {   /* 0089eb91 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0089eb80u); }  /* 0089eb93 JL 0x89eb80 */
    c->eip = 0x89eb93u; recomp_jump(c, 0x89eb95u); return;
}
__attribute__((noinline)) void fn_0089eb95(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 0089eb95 MOV EDX,dword ptr [ESP + 0x48] */
    wr8(0xb52c5au, (uint8_t)(0x1u));  /* 0089eb99 MOV byte ptr [0xb52c5a],0x1 */
    c->r[1] = rd32((c->r[2] + 0xcu));  /* 0089eba0 MOV ECX,dword ptr [EDX + 0xc] */
    {   /* 0089eba3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89eba5u; recomp_jump(c, 0x89ecaau); return; }  /* 0089eba5 JE 0x89ecaa */
    c->eip = 0x89eba5u; recomp_jump(c, 0x89ebabu); return;
}
__attribute__((noinline)) void fn_0089ebab(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x184u)));  /* 0089ebab FLD float ptr [ECX + 0x184] */
    c->r[0] = rd32((c->r[1] + 0x180u));  /* 0089ebb1 MOV EAX,dword ptr [ECX + 0x180] */
    fpush_st(c, 1);  /* 0089ebb7 FLD ST1 */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 0089ebb9 MOV dword ptr [ESP + 0x40],EAX */
    fpush_st(c, 1);  /* 0089ebbd FLD ST1 */
    {   /* 0089ebbf FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089ebc1 FNSTSW AX */
    {   /* 0089ebc3 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x89ebc6u; recomp_jump(c, 0x89ec11u); return; }  /* 0089ebc6 JP 0x89ec11 */
    c->eip = 0x89ebc6u; recomp_jump(c, 0x89ebc8u); return;
}
__attribute__((noinline)) void fn_0089ebc8(X86 *RECOMP_CTX c) {
    fpush_st(c, 1);  /* 0089ebc8 FLD ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0089ebca FLD float ptr [ESP + 0x40] */
    {   /* 0089ebce FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089ebd0 FNSTSW AX */
    {   /* 0089ebd2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x89ebd5u; recomp_jump(c, 0x89ec11u); return; }  /* 0089ebd5 JP 0x89ec11 */
    c->eip = 0x89ebd5u; recomp_jump(c, 0x89ebd7u); return;
}
__attribute__((noinline)) void fn_0089ebd7(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0089ebd7 FSTP ST0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x48f42400u));  /* 0089ebd9 MOV dword ptr [ESP + 0x10],0x48f42400 */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0089ebe1 MOV ECX,dword ptr [ESP + 0x10] */
    wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));  /* 0089ebe5 FST float ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0089ebe9 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0089ebed FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 0089ebf1 MOV dword ptr [ESP + 0x18],0x3f800000 */
    wr32(0xb53550u, (uint32_t)(c->r[1]));  /* 0089ebf9 MOV dword ptr [0xb53550],ECX */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0089ebff MOV ECX,dword ptr [ESP + 0x18] */
    wr32(0xb53554u, (uint32_t)(c->r[0]));  /* 0089ec03 MOV dword ptr [0xb53554],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0089ec08 MOV EAX,dword ptr [ESP + 0x1c] */
    c->eip = 0x89ec0cu; recomp_jump(c, 0x89ecddu); return;  /* 0089ec0c JMP 0x89ecdd */
}
__attribute__((noinline)) void fn_0089ec11(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 0089ec11 FLD float ptr [ESP + 0x40] */
    {   /* 0089ec15 ADD ECX,0x108 */
        uint32_t a_ = c->r[1], b_ = 0x108u;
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
    c->r[0] = rd32(c->r[1]);  /* 0089ec1b MOV EAX,dword ptr [ECX] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0089ec1d FSUBR ST1 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0089ec1f MOV dword ptr [ESP + 0x10],EAX */
    fxch(c, 1);  /* 0089ec23 FXCH ST0,ST1 */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0089ec25 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0089ec28 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0089ec2c MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0089ec2f MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0089ec33 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0089ec37 MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0089ec3b MOV dword ptr [ESP + 0x18],ECX */
    {   /* 0089ec3f FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0089ec43 MOV ECX,dword ptr [ESP + 0x24] */
    wr32(0xb53550u, (uint32_t)(c->r[0]));  /* 0089ec47 MOV dword ptr [0xb53550],EAX */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 0089ec4c MOV dword ptr [ESP + 0x28],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0089ec54 MOV EAX,dword ptr [ESP + 0x28] */
    wr32(0xb53554u, (uint32_t)(c->r[1]));  /* 0089ec58 MOV dword ptr [0xb53554],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0089ec5e MOV ECX,dword ptr [ESP + 0x2c] */
    wr32(0xb53558u, (uint32_t)(c->r[0]));  /* 0089ec62 MOV dword ptr [0xb53558],EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0089ec67 MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0089ec6b MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0089ec6f MOV EAX,dword ptr [ESP + 0x18] */
    wr32(0xb5355cu, (uint32_t)(c->r[1]));  /* 0089ec73 MOV dword ptr [0xb5355c],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0089ec79 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 0089ec7d MOV dword ptr [ESP + 0x24],ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0089ec81 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0089ec85 MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0089ec89 MOV EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 0089ec8d MOV dword ptr [ESP + 0x2c],0x3f800000 */
    wr32(0xb53560u, (uint32_t)(c->r[1]));  /* 0089ec95 MOV dword ptr [0xb53560],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0089ec9b MOV ECX,dword ptr [ESP + 0x28] */
    wr32(0xb53564u, (uint32_t)(c->r[0]));  /* 0089ec9f MOV dword ptr [0xb53564],EAX */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0089eca4 MOV EAX,dword ptr [ESP + 0x2c] */
    c->eip = 0x89eca8u; recomp_jump(c, 0x89ed09u); return;  /* 0089eca8 JMP 0x89ed09 */
}
__attribute__((noinline)) void fn_0089ecaa(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));  /* 0089ecaa FST float ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0089ecae MOV EAX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x48f42400u));  /* 0089ecb2 MOV dword ptr [ESP + 0x20],0x48f42400 */
    {   /* 0089ecba FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0089ecbe MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 0089ecc2 MOV dword ptr [ESP + 0x28],0x3f800000 */
    wr32(0xb53550u, (uint32_t)(c->r[1]));  /* 0089ecca MOV dword ptr [0xb53550],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0089ecd0 MOV ECX,dword ptr [ESP + 0x28] */
    wr32(0xb53554u, (uint32_t)(c->r[0]));  /* 0089ecd4 MOV dword ptr [0xb53554],EAX */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0089ecd9 MOV EAX,dword ptr [ESP + 0x2c] */
    c->eip = 0x89ecd9u; recomp_jump(c, 0x89ecddu); return;
}
__attribute__((noinline)) void fn_0089ecdd(X86 *RECOMP_CTX c) {
    wr32(0xb53558u, (uint32_t)(c->r[1]));  /* 0089ecdd MOV dword ptr [0xb53558],ECX */
    c->r[1] = rd32(0xacf820u);  /* 0089ece3 MOV ECX,dword ptr [0xacf820] */
    wr32(0xb5355cu, (uint32_t)(c->r[0]));  /* 0089ece9 MOV dword ptr [0xb5355c],EAX */
    c->r[0] = rd32(0xacf824u);  /* 0089ecee MOV EAX,dword ptr [0xacf824] */
    wr32(0xb53560u, (uint32_t)(c->r[1]));  /* 0089ecf3 MOV dword ptr [0xb53560],ECX */
    c->r[1] = rd32(0xacf828u);  /* 0089ecf9 MOV ECX,dword ptr [0xacf828] */
    wr32(0xb53564u, (uint32_t)(c->r[0]));  /* 0089ecff MOV dword ptr [0xb53564],EAX */
    c->r[0] = rd32(0xacf82cu);  /* 0089ed04 MOV EAX,dword ptr [0xacf82c] */
    c->eip = 0x89ed04u; recomp_jump(c, 0x89ed09u); return;
}
__attribute__((noinline)) void fn_0089ed09(X86 *RECOMP_CTX c) {
    wr32(0xb53568u, (uint32_t)(c->r[1]));  /* 0089ed09 MOV dword ptr [0xb53568],ECX */
    wr32(0xb5356cu, (uint32_t)(c->r[0]));  /* 0089ed0f MOV dword ptr [0xb5356c],EAX */
    c->r[1] = rd32((c->r[2] + 0x10u));  /* 0089ed14 MOV ECX,dword ptr [EDX + 0x10] */
    {   /* 0089ed17 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ed19u; recomp_jump(c, 0x89ed3cu); return; }  /* 0089ed19 JE 0x89ed3c */
    c->eip = 0x89ed19u; recomp_jump(c, 0x89ed1bu); return;
}
__attribute__((noinline)) void fn_0089ed1b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x138u)));  /* 0089ed1b FLD float ptr [ECX + 0x138] */
    {   /* 0089ed21 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089ed27 FNSTSW AX */
    {   /* 0089ed29 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x89ed2cu; recomp_jump(c, 0x89ed3cu); return; }  /* 0089ed2c JP 0x89ed3c */
    c->eip = 0x89ed2cu; recomp_jump(c, 0x89ed2eu); return;
}
__attribute__((noinline)) void fn_0089ed2e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x138u));  /* 0089ed2e MOV ECX,dword ptr [ECX + 0x138] */
    wr32(0xb52f88u, (uint32_t)(c->r[1]));  /* 0089ed34 MOV dword ptr [0xb52f88],ECX */
    c->eip = 0x89ed3au; recomp_jump(c, 0x89ed46u); return;  /* 0089ed3a JMP 0x89ed46 */
}
__attribute__((noinline)) void fn_0089ed3c(X86 *RECOMP_CTX c) {
    wr32(0xb52f88u, (uint32_t)(0x3f800000u));  /* 0089ed3c MOV dword ptr [0xb52f88],0x3f800000 */
    c->eip = 0x89ed3cu; recomp_jump(c, 0x89ed46u); return;
}
__attribute__((noinline)) void fn_0089ed46(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0089ed46 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 0089ed49 MOV EDX,dword ptr [ECX] */
    {   /* 0089ed4b CALL dword ptr [EDX + 0x48] */
        uint32_t t_ = rd32((c->r[2] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x89ed4eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ed4bu; recomp_jump(c, 0x89ed4eu); return;
}
__attribute__((noinline)) void fn_0089ed4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0089ed4e MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[0] = rd32(c->r[1]);  /* 0089ed51 MOV EAX,dword ptr [ECX] */
    {   /* 0089ed53 CALL dword ptr [EAX + 0x48] */
        uint32_t t_ = rd32((c->r[0] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x89ed56u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ed53u; recomp_jump(c, 0x89ed56u); return;
}
__attribute__((noinline)) void fn_0089ed56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x30u));  /* 0089ed56 MOV EAX,dword ptr [EBX + 0x30] */
    {   /* 0089ed59 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89ed5bu; recomp_jump(c, 0x89ed65u); return; }  /* 0089ed5b JNE 0x89ed65 */
    c->eip = 0x89ed5bu; recomp_jump(c, 0x89ed5du); return;
}
__attribute__((noinline)) void fn_0089ed5d(X86 *RECOMP_CTX c) {
    {   /* 0089ed5d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ed62u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x89ed5du; recomp_jump(c, 0x89ed62u); return;
}
__attribute__((noinline)) void fn_0089ed62(X86 *RECOMP_CTX c) {
    wr32((c->r[3] + 0x30u), (uint32_t)(c->r[0]));  /* 0089ed62 MOV dword ptr [EBX + 0x30],EAX */
    c->eip = 0x89ed62u; recomp_jump(c, 0x89ed65u); return;
}
__attribute__((noinline)) void fn_0089ed65(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x30u));  /* 0089ed65 MOV ECX,dword ptr [EBX + 0x30] */
    {   /* 0089ed68 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ed6a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ed6c PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ed6e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ed73u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x89ed6eu; recomp_jump(c, 0x89ed73u); return;
}
__attribute__((noinline)) void fn_0089ed73(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x60u));  /* 0089ed73 MOV EDI,dword ptr [EBX + 0x60] */
    {   /* 0089ed76 INC EDI */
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
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 0089ed77 MOV dword ptr [ESP + 0x40],EBX */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[7]));  /* 0089ed7b MOV dword ptr [EBX + 0x60],EDI */
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 0089ed7e MOV EDX,dword ptr [ESI + 0x38] */
    c->r[1] = (c->r[4] + 0x40u);  /* 0089ed81 LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 0089ed85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ed86 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0089ed87 LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0089ed8a MOV dword ptr [ESP + 0x40],0x0 */
    {   /* 0089ed92 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ed97u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x89ed92u; recomp_jump(c, 0x89ed97u); return;
}
__attribute__((noinline)) void fn_0089ed97(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x60u));  /* 0089ed97 MOV EAX,dword ptr [EBX + 0x60] */
    {   /* 0089ed9a DEC EAX */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(0xffffffffu));  /* 0089ed9b MOV dword ptr [ESP + 0x38],0xffffffff */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 0089eda3 MOV dword ptr [EBX + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x89eda6u; recomp_jump(c, 0x89edafu); return; }  /* 0089eda6 JNE 0x89edaf */
    c->eip = 0x89eda6u; recomp_jump(c, 0x89eda8u); return;
}
__attribute__((noinline)) void fn_0089eda8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0089eda8 MOV ECX,EBX */
    {   /* 0089edaa CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x89edafu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x89edaau; recomp_jump(c, 0x89edafu); return;
}
__attribute__((noinline)) void fn_0089edaf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 0089edaf MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0089edb2 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0089edb6 INC EAX */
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
    {   /* 0089edb7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0089edb8 MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0089edbb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0089edbc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0089edbd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089edbf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0089edc0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0089edc7 ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0089edca RET 0xc */
}
__attribute__((noinline)) void fn_0089edd0(X86 *RECOMP_CTX c) {
    {   /* 0089edd0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089edd2 PUSH 0x99091b */
        uint32_t v_ = 0x99091bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0089edd7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0089eddd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0089edde MOV dword ptr FS:[0x0],ESP */
    {   /* 0089ede5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ede6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ede7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ede8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 0089ede9 MOV EDI,dword ptr [ESP + 0x20] */
    {   /* 0089eded PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0089edef MOV ECX,EDI */
    {   /* 0089edf1 CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x89edf6u);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x89edf1u; recomp_jump(c, 0x89edf6u); return;
}
__attribute__((noinline)) void fn_0089edf6(X86 *RECOMP_CTX c) {
    {   /* 0089edf6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32(0x9eb07cu);  /* 0089edf8 MOV EBP,dword ptr [0x9eb07c] */
    if (c->eflags_zf) { c->eip = 0x89edfeu; recomp_jump(c, 0x89ee47u); return; }  /* 0089edfe JE 0x89ee47 */
    c->eip = 0x89edfeu; recomp_jump(c, 0x89ee00u); return;
}
__attribute__((noinline)) void fn_0089ee00(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0089ee00 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 0089ee02 MOV ECX,EAX */
    {   /* 0089ee04 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x89ee07u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ee04u; recomp_jump(c, 0x89ee07u); return;
}
__attribute__((noinline)) void fn_0089ee07(X86 *RECOMP_CTX c) {
    {   /* 0089ee07 SUB EAX,0xa */
        uint32_t a_ = c->r[0], b_ = 0xau;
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
    {   /* 0089ee0a NEG EAX */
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
    {   /* 0089ee0c SBB EAX,EAX */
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
    {   /* 0089ee0e INC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0089ee0f MOV dword ptr [ESP + 0x20],EAX */
    if (!c->eflags_zf) { c->eip = 0x89ee13u; recomp_jump(c, 0x89eee5u); return; }  /* 0089ee13 JNE 0x89eee5 */
    c->eip = 0x89ee13u; recomp_jump(c, 0x89ee19u); return;
}
__attribute__((noinline)) void fn_0089ee19(X86 *RECOMP_CTX c) {
    {   /* 0089ee19 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0089ee1b LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0089ee1f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0089ee20 MOV ECX,EDI */
    {   /* 0089ee22 CALL 0x6fe270 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ee27u);
        recomp_call(c, 0x6fe270u);
    }
    c->eip = 0x89ee22u; recomp_jump(c, 0x89ee27u); return;
}
__attribute__((noinline)) void fn_0089ee27(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0089ee27 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0089ee2b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ee2du; recomp_jump(c, 0x89ee47u); return; }  /* 0089ee2d JE 0x89ee47 */
    c->eip = 0x89ee2du; recomp_jump(c, 0x89ee2fu); return;
}
__attribute__((noinline)) void fn_0089ee2f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0089ee2f MOV ESI,EAX */
    {   /* 0089ee31 ADD EAX,0x4 */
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
    {   /* 0089ee34 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ee35 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x89ee37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ee35u; recomp_jump(c, 0x89ee37u); return;
}
__attribute__((noinline)) void fn_0089ee37(X86 *RECOMP_CTX c) {
    {   /* 0089ee37 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89ee39u; recomp_jump(c, 0x89ee47u); return; }  /* 0089ee39 JNE 0x89ee47 */
    c->eip = 0x89ee39u; recomp_jump(c, 0x89ee3bu); return;
}
__attribute__((noinline)) void fn_0089ee3b(X86 *RECOMP_CTX c) {
    {   /* 0089ee3b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ee3du; recomp_jump(c, 0x89ee47u); return; }  /* 0089ee3d JE 0x89ee47 */
    c->eip = 0x89ee3du; recomp_jump(c, 0x89ee3fu); return;
}
__attribute__((noinline)) void fn_0089ee3f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0089ee3f MOV EDX,dword ptr [ESI] */
    {   /* 0089ee41 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089ee43 MOV ECX,ESI */
    {   /* 0089ee45 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x89ee47u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ee45u; recomp_jump(c, 0x89ee47u); return;
}
__attribute__((noinline)) void fn_0089ee47(X86 *RECOMP_CTX c) {
    {   /* 0089ee47 PUSH 0x380 */
        uint32_t v_ = 0x380u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ee4c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ee51u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x89ee4cu; recomp_jump(c, 0x89ee51u); return;
}
__attribute__((noinline)) void fn_0089ee51(X86 *RECOMP_CTX c) {
    {   /* 0089ee51 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0089ee54 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0089ee58 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0089ee5a MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x89ee62u; recomp_jump(c, 0x89ee6fu); return; }  /* 0089ee62 JE 0x89ee6f */
    c->eip = 0x89ee62u; recomp_jump(c, 0x89ee64u); return;
}
__attribute__((noinline)) void fn_0089ee64(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0089ee64 MOV ECX,EAX */
    {   /* 0089ee66 CALL 0x90a720 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ee6bu);
        recomp_call(c, 0x90a720u);
    }
    c->eip = 0x89ee66u; recomp_jump(c, 0x89ee6bu); return;
}
__attribute__((noinline)) void fn_0089ee6b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0089ee6b MOV ESI,EAX */
    c->eip = 0x89ee6du; recomp_jump(c, 0x89ee71u); return;  /* 0089ee6d JMP 0x89ee71 */
}
__attribute__((noinline)) void fn_0089ee6f(X86 *RECOMP_CTX c) {
    {   /* 0089ee6f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x89ee6fu; recomp_jump(c, 0x89ee71u); return;
}
__attribute__((noinline)) void fn_0089ee71(X86 *RECOMP_CTX c) {
    {   /* 0089ee71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0089ee72 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0089ee74 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0089ee7c CALL 0x406c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ee81u);
        recomp_call(c, 0x406c20u);
    }
    c->eip = 0x89ee7cu; recomp_jump(c, 0x89ee81u); return;
}
__attribute__((noinline)) void fn_0089ee81(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0089ee81 MOV EAX,dword ptr [ESI] */
    {   /* 0089ee83 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089ee84 MOV ECX,ESI */
    {   /* 0089ee86 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x89ee89u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ee86u; recomp_jump(c, 0x89ee89u); return;
}
__attribute__((noinline)) void fn_0089ee89(X86 *RECOMP_CTX c) {
    {   /* 0089ee89 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89ee8bu; recomp_jump(c, 0x89eed5u); return; }  /* 0089ee8b JNE 0x89eed5 */
    c->eip = 0x89ee8bu; recomp_jump(c, 0x89ee8du); return;
}
__attribute__((noinline)) void fn_0089ee8d(X86 *RECOMP_CTX c) {
    {   /* 0089ee8d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0089ee8e MOV ECX,EDI */
    {   /* 0089ee90 CALL 0x4994e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ee95u);
        recomp_call(c, 0x4994e0u);
    }
    c->eip = 0x89ee90u; recomp_jump(c, 0x89ee95u); return;
}
__attribute__((noinline)) void fn_0089ee95(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x210u));  /* 0089ee95 MOV ESI,dword ptr [EDI + 0x210] */
    {   /* 0089ee9b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ee9du; recomp_jump(c, 0x89eebfu); return; }  /* 0089ee9d JE 0x89eebf */
    c->eip = 0x89ee9du; recomp_jump(c, 0x89ee9fu); return;
}
__attribute__((noinline)) void fn_0089ee9f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0089ee9f LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0089eea2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089eea3 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x89eea5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89eea3u; recomp_jump(c, 0x89eea5u); return;
}
__attribute__((noinline)) void fn_0089eea5(X86 *RECOMP_CTX c) {
    {   /* 0089eea5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89eea7u; recomp_jump(c, 0x89eeb5u); return; }  /* 0089eea7 JNE 0x89eeb5 */
    c->eip = 0x89eea7u; recomp_jump(c, 0x89eea9u); return;
}
__attribute__((noinline)) void fn_0089eea9(X86 *RECOMP_CTX c) {
    {   /* 0089eea9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89eeabu; recomp_jump(c, 0x89eeb5u); return; }  /* 0089eeab JE 0x89eeb5 */
    c->eip = 0x89eeabu; recomp_jump(c, 0x89eeadu); return;
}
__attribute__((noinline)) void fn_0089eead(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0089eead MOV EDX,dword ptr [ESI] */
    {   /* 0089eeaf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089eeb1 MOV ECX,ESI */
    {   /* 0089eeb3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x89eeb5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89eeb3u; recomp_jump(c, 0x89eeb5u); return;
}
__attribute__((noinline)) void fn_0089eeb5(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x210u), (uint32_t)(0x0u));  /* 0089eeb5 MOV dword ptr [EDI + 0x210],0x0 */
    c->eip = 0x89eeb5u; recomp_jump(c, 0x89eebfu); return;
}
__attribute__((noinline)) void fn_0089eebf(X86 *RECOMP_CTX c) {
    {   /* 0089eebf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0089eec0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0089eec1 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089eec3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0089eec4 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0089eec8 MOV dword ptr FS:[0x0],ECX */
    {   /* 0089eecf ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0089eed2 RET 0x4 */
}
__attribute__((noinline)) void fn_0089eed5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0089eed5 MOV EAX,dword ptr [ESI] */
    {   /* 0089eed7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089eed9 MOV ECX,ESI */
    {   /* 0089eedb CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x89eee1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89eedbu; recomp_jump(c, 0x89eee1u); return;
}
__attribute__((noinline)) void fn_0089eee1(X86 *RECOMP_CTX c) {
    {   /* 0089eee1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89eee3u; recomp_jump(c, 0x89eebfu); return; }  /* 0089eee3 JE 0x89eebf */
    c->eip = 0x89eee3u; recomp_jump(c, 0x89eee5u); return;
}
__attribute__((noinline)) void fn_0089eee5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0089eee5 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0089eee9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0089eeea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0089eeeb MOV AL,0x1 */
    {   /* 0089eeed POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0089eeee MOV dword ptr FS:[0x0],ECX */
    {   /* 0089eef5 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0089eef8 RET 0x4 */
}
__attribute__((noinline)) void fn_0089ef00(X86 *RECOMP_CTX c) {
    {   /* 0089ef00 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ef02 PUSH 0x990938 */
        uint32_t v_ = 0x990938u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0089ef07 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0089ef0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0089ef0e MOV dword ptr FS:[0x0],ESP */
    {   /* 0089ef15 SUB ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    {   /* 0089ef18 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ef19 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0089ef1a MOV EBX,ECX */
    c->r[0] = rd32(c->r[3]);  /* 0089ef1c MOV EAX,dword ptr [EBX] */
    {   /* 0089ef1e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ef1f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0089ef20 MOV dword ptr [ESP + 0x24],EBX */
    {   /* 0089ef24 CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x89ef2au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ef24u; recomp_jump(c, 0x89ef2au); return;
}
__attribute__((noinline)) void fn_0089ef2a(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x60u));  /* 0089ef2a MOV EBP,dword ptr [ESP + 0x60] */
    c->r[6] = rd32((c->r[5] + 0x18u));  /* 0089ef2e MOV ESI,dword ptr [EBP + 0x18] */
    {   /* 0089ef31 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89ef33u; recomp_jump(c, 0x89ef39u); return; }  /* 0089ef33 JNE 0x89ef39 */
    c->eip = 0x89ef33u; recomp_jump(c, 0x89ef35u); return;
}
__attribute__((noinline)) void fn_0089ef35(X86 *RECOMP_CTX c) {
    {   /* 0089ef35 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x89ef37u; recomp_jump(c, 0x89ef48u); return;  /* 0089ef37 JMP 0x89ef48 */
}
__attribute__((noinline)) void fn_0089ef39(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0089ef39 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0089ef3b MOV ECX,ESI */
    {   /* 0089ef3d CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x89ef40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ef3du; recomp_jump(c, 0x89ef40u); return;
}
__attribute__((noinline)) void fn_0089ef40(X86 *RECOMP_CTX c) {
    {   /* 0089ef40 SUB EAX,0xa */
        uint32_t a_ = c->r[0], b_ = 0xau;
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
    {   /* 0089ef43 NEG EAX */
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
    {   /* 0089ef45 SBB EAX,EAX */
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
    {   /* 0089ef47 INC EAX */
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
    c->eip = 0x89ef47u; recomp_jump(c, 0x89ef48u); return;
}
__attribute__((noinline)) void fn_0089ef48(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xb4f174u);  /* 0089ef48 MOV EDI,dword ptr [0xb4f174] */
    {   /* 0089ef4e NEG EAX */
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
    {   /* 0089ef50 SBB EAX,EAX */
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
    {   /* 0089ef52 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089ef54 CMP word ptr [0xb4f194],0x5 */
        uint32_t ad_ = 0xb4f194u;
        uint32_t a_ = rd16(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0089ef5c MOV ESI,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0089ef5e MOV dword ptr [ESP + 0x10],ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0089ef62 MOV dword ptr [ESP + 0x14],EDI */
    if (!c->eflags_zf) { c->eip = 0x89ef66u; recomp_jump(c, 0x89ef87u); return; }  /* 0089ef66 JNE 0x89ef87 */
    c->eip = 0x89ef66u; recomp_jump(c, 0x89ef68u); return;
}
__attribute__((noinline)) void fn_0089ef68(X86 *RECOMP_CTX c) {
    {   /* 0089ef68 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ef69 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ef6a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0089ef6b MOV ECX,EBX */
    {   /* 0089ef6d CALL 0x89eab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89ef72u);
        recomp_call(c, 0x89eab0u);
    }
    c->eip = 0x89ef6du; recomp_jump(c, 0x89ef72u); return;
}
__attribute__((noinline)) void fn_0089ef72(X86 *RECOMP_CTX c) {
    {   /* 0089ef72 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0089ef73 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0089ef74 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0089ef75 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0089ef76 MOV ECX,dword ptr [ESP + 0x34] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0089ef7a MOV dword ptr FS:[0x0],ECX */
    {   /* 0089ef81 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0089ef84 RET 0x1c */
}
__attribute__((noinline)) void fn_0089ef87(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x10u));  /* 0089ef87 MOV EBP,dword ptr [EBP + 0x10] */
    c->r[0] = (c->r[5] + 0x128u);  /* 0089ef8a LEA EAX,dword ptr [EBP + 0x128] */
    c->r[1] = rd32(c->r[0]);  /* 0089ef90 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0089ef92 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0089ef95 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0089ef98 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089ef99 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0089ef9a MOV dword ptr [ESP + 0x30],ECX */
    {   /* 0089ef9e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0089ef9f MOV ECX,EBX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[5]));  /* 0089efa1 MOV dword ptr [ESP + 0x28],EBP */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 0089efa5 MOV dword ptr [ESP + 0x38],EDX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0089efa9 MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 0089efad CALL 0x89a2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89efb2u);
        recomp_call(c, 0x89a2a0u);
    }
    c->eip = 0x89efadu; recomp_jump(c, 0x89efb2u); return;
}
__attribute__((noinline)) void fn_0089efb2(X86 *RECOMP_CTX c) {
    {   /* 0089efb2 PUSH 0xb483f0 */
        uint32_t v_ = 0xb483f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0089efb7 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0089efbb CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89efc0u);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x89efbbu; recomp_jump(c, 0x89efc0u); return;
}
__attribute__((noinline)) void fn_0089efc0(X86 *RECOMP_CTX c) {
    {   /* 0089efc0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89efc2u; recomp_jump(c, 0x89f169u); return; }  /* 0089efc2 JE 0x89f169 */
    c->eip = 0x89efc2u; recomp_jump(c, 0x89efc8u); return;
}
__attribute__((noinline)) void fn_0089efc8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 0089efc8 MOV AL,byte ptr [0xb4f365] */
    {   /* 0089efcd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89efcfu; recomp_jump(c, 0x89f004u); return; }  /* 0089efcf JE 0x89f004 */
    c->eip = 0x89efcfu; recomp_jump(c, 0x89efd1u); return;
}
__attribute__((noinline)) void fn_0089efd1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f369u)) & 0xffu);  /* 0089efd1 MOV AL,byte ptr [0xb4f369] */
    {   /* 0089efd6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89efd8u; recomp_jump(c, 0x89efe2u); return; }  /* 0089efd8 JE 0x89efe2 */
    c->eip = 0x89efd8u; recomp_jump(c, 0x89efdau); return;
}
__attribute__((noinline)) void fn_0089efda(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb4f868u));  /* 0089efda FLD float ptr [0xb4f868] */
    c->eip = 0x89efe0u; recomp_jump(c, 0x89efe8u); return;  /* 0089efe0 JMP 0x89efe8 */
}
__attribute__((noinline)) void fn_0089efe2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb4f864u));  /* 0089efe2 FLD float ptr [0xb4f864] */
    c->eip = 0x89efe2u; recomp_jump(c, 0x89efe8u); return;
}
__attribute__((noinline)) void fn_0089efe8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0089efe8 FLD float ptr [ESP + 0x28] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0089efec FMUL ST1 */
    {   /* 0089efee FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0089eff2 FLD float ptr [ESP + 0x2c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0089eff6 FMUL ST1 */
    {   /* 0089eff8 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0089effc FMUL float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0089f000 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x89f000u; recomp_jump(c, 0x89f004u); return;
}
__attribute__((noinline)) void fn_0089f004(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0089f004 MOV EDX,dword ptr [ESI] */
    {   /* 0089f006 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089f008 MOV ECX,ESI */
    {   /* 0089f00a CALL dword ptr [EDX + 0x90] */
        uint32_t t_ = rd32((c->r[2] + 0x90u));
        c->r[4] -= 4; wr32(c->r[4], 0x89f010u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f00au; recomp_jump(c, 0x89f010u); return;
}
__attribute__((noinline)) void fn_0089f010(X86 *RECOMP_CTX c) {
    {   /* 0089f010 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f012u; recomp_jump(c, 0x89f0dau); return; }  /* 0089f012 JNE 0x89f0da */
    c->eip = 0x89f012u; recomp_jump(c, 0x89f018u); return;
}
__attribute__((noinline)) void fn_0089f018(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb52f58u);  /* 0089f018 MOV EAX,dword ptr [0xb52f58] */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0089f01d FLD float ptr [ESP + 0x28] */
    c->r[1] = rd32(0xb52f5cu);  /* 0089f021 MOV ECX,dword ptr [0xb52f5c] */
    c->r[2] = rd32(0xb52f60u);  /* 0089f027 MOV EDX,dword ptr [0xb52f60] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0089f02d MOV dword ptr [ESP + 0x34],EAX */
    {   /* 0089f031 FADD float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 0089f035 MOV AL,byte ptr [0xb4f365] */
    {   /* 0089f03a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089f03c FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0089f040 FLD float ptr [ESP + 0x2c] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0089f044 MOV dword ptr [ESP + 0x38],ECX */
    {   /* 0089f048 FADD float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = rd32(0xb52f64u);  /* 0089f04c MOV ECX,dword ptr [0xb52f64] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 0089f052 MOV dword ptr [ESP + 0x3c],EDX */
    {   /* 0089f056 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x3cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0089f062 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { c->eip = 0x89f066u; recomp_jump(c, 0x89f0b3u); return; }  /* 0089f066 JNE 0x89f0b3 */
    c->eip = 0x89f066u; recomp_jump(c, 0x89f068u); return;
}
__attribute__((noinline)) void fn_0089f068(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 0089f068 FLD float ptr [ESP + 0x34] */
    {   /* 0089f06c FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f072 FNSTSW AX */
    {   /* 0089f074 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x89f077u; recomp_jump(c, 0x89f081u); return; }  /* 0089f077 JNP 0x89f081 */
    c->eip = 0x89f077u; recomp_jump(c, 0x89f079u); return;
}
__attribute__((noinline)) void fn_0089f079(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0089f079 MOV dword ptr [ESP + 0x34],0x3f800000 */
    c->eip = 0x89f079u; recomp_jump(c, 0x89f081u); return;
}
__attribute__((noinline)) void fn_0089f081(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0089f081 FLD float ptr [ESP + 0x38] */
    {   /* 0089f085 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f08b FNSTSW AX */
    {   /* 0089f08d TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x89f090u; recomp_jump(c, 0x89f09au); return; }  /* 0089f090 JNP 0x89f09a */
    c->eip = 0x89f090u; recomp_jump(c, 0x89f092u); return;
}
__attribute__((noinline)) void fn_0089f092(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f800000u));  /* 0089f092 MOV dword ptr [ESP + 0x38],0x3f800000 */
    c->eip = 0x89f092u; recomp_jump(c, 0x89f09au); return;
}
__attribute__((noinline)) void fn_0089f09a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0089f09a FLD float ptr [ESP + 0x3c] */
    {   /* 0089f09e FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f0a4 FNSTSW AX */
    {   /* 0089f0a6 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x89f0a9u; recomp_jump(c, 0x89f0b3u); return; }  /* 0089f0a9 JNP 0x89f0b3 */
    c->eip = 0x89f0a9u; recomp_jump(c, 0x89f0abu); return;
}
__attribute__((noinline)) void fn_0089f0ab(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f800000u));  /* 0089f0ab MOV dword ptr [ESP + 0x3c],0x3f800000 */
    c->eip = 0x89f0abu; recomp_jump(c, 0x89f0b3u); return;
}
__attribute__((noinline)) void fn_0089f0b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0089f0b3 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0089f0b7 MOV EDX,dword ptr [ESP + 0x38] */
    wr32(0xb52f58u, (uint32_t)(c->r[0]));  /* 0089f0bb MOV dword ptr [0xb52f58],EAX */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0089f0c0 MOV EAX,dword ptr [ESP + 0x3c] */
    wr32(0xb52f5cu, (uint32_t)(c->r[2]));  /* 0089f0c4 MOV dword ptr [0xb52f5c],EDX */
    wr32(0xb52f60u, (uint32_t)(c->r[0]));  /* 0089f0ca MOV dword ptr [0xb52f60],EAX */
    wr32(0xb52f64u, (uint32_t)(c->r[1]));  /* 0089f0cf MOV dword ptr [0xb52f64],ECX */
    c->eip = 0x89f0d5u; recomp_jump(c, 0x89f169u); return;  /* 0089f0d5 JMP 0x89f169 */
}
__attribute__((noinline)) void fn_0089f0da(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 0089f0da MOV AL,byte ptr [0xb4f365] */
    {   /* 0089f0df TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f0e1u; recomp_jump(c, 0x89f12eu); return; }  /* 0089f0e1 JNE 0x89f12e */
    c->eip = 0x89f0e1u; recomp_jump(c, 0x89f0e3u); return;
}
__attribute__((noinline)) void fn_0089f0e3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0089f0e3 FLD float ptr [ESP + 0x28] */
    {   /* 0089f0e7 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f0ed FNSTSW AX */
    {   /* 0089f0ef TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x89f0f2u; recomp_jump(c, 0x89f0fcu); return; }  /* 0089f0f2 JNP 0x89f0fc */
    c->eip = 0x89f0f2u; recomp_jump(c, 0x89f0f4u); return;
}
__attribute__((noinline)) void fn_0089f0f4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3f800000u));  /* 0089f0f4 MOV dword ptr [ESP + 0x28],0x3f800000 */
    c->eip = 0x89f0f4u; recomp_jump(c, 0x89f0fcu); return;
}
__attribute__((noinline)) void fn_0089f0fc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0089f0fc FLD float ptr [ESP + 0x2c] */
    {   /* 0089f100 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f106 FNSTSW AX */
    {   /* 0089f108 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x89f10bu; recomp_jump(c, 0x89f115u); return; }  /* 0089f10b JNP 0x89f115 */
    c->eip = 0x89f10bu; recomp_jump(c, 0x89f10du); return;
}
__attribute__((noinline)) void fn_0089f10d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x3f800000u));  /* 0089f10d MOV dword ptr [ESP + 0x2c],0x3f800000 */
    c->eip = 0x89f10du; recomp_jump(c, 0x89f115u); return;
}
__attribute__((noinline)) void fn_0089f115(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0089f115 FLD float ptr [ESP + 0x30] */
    {   /* 0089f119 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f11f FNSTSW AX */
    {   /* 0089f121 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x89f124u; recomp_jump(c, 0x89f12eu); return; }  /* 0089f124 JNP 0x89f12e */
    c->eip = 0x89f124u; recomp_jump(c, 0x89f126u); return;
}
__attribute__((noinline)) void fn_0089f126(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0089f126 MOV dword ptr [ESP + 0x30],0x3f800000 */
    c->eip = 0x89f126u; recomp_jump(c, 0x89f12eu); return;
}
__attribute__((noinline)) void fn_0089f12e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0089f12e MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0089f132 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0089f136 MOV EAX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[1]));  /* 0089f13a MOV dword ptr [ESP + 0x34],ECX */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0089f13e MOV dword ptr [ESP + 0x40],0x0 */
    wr32(0xb52f98u, (uint32_t)(c->r[1]));  /* 0089f146 MOV dword ptr [0xb52f98],ECX */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0089f14c MOV ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 0089f150 MOV dword ptr [ESP + 0x38],EDX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 0089f154 MOV dword ptr [ESP + 0x3c],EAX */
    wr32(0xb52f9cu, (uint32_t)(c->r[2]));  /* 0089f158 MOV dword ptr [0xb52f9c],EDX */
    wr32(0xb52fa0u, (uint32_t)(c->r[0]));  /* 0089f15e MOV dword ptr [0xb52fa0],EAX */
    wr32(0xb52fa4u, (uint32_t)(c->r[1]));  /* 0089f163 MOV dword ptr [0xb52fa4],ECX */
    c->eip = 0x89f163u; recomp_jump(c, 0x89f169u); return;
}
__attribute__((noinline)) void fn_0089f169(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f234u);  /* 0089f169 MOV EAX,dword ptr [0xb4f234] */
    {   /* 0089f16e TEST AL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x89f170u; recomp_jump(c, 0x89f17fu); return; }  /* 0089f170 JLE 0x89f17f */
    c->eip = 0x89f170u; recomp_jump(c, 0x89f172u); return;
}
__attribute__((noinline)) void fn_0089f172(X86 *RECOMP_CTX c) {
    {   /* 0089f172 TEST byte ptr [ESI + 0x180],0x1 */
        uint32_t r_ = (rd8((c->r[6] + 0x180u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x89f179u; recomp_jump(c, 0x89f17fu); return; }  /* 0089f179 JBE 0x89f17f */
    c->eip = 0x89f179u; recomp_jump(c, 0x89f17bu); return;
}
__attribute__((noinline)) void fn_0089f17b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0089f17b MOV CL,0x1 */
    c->eip = 0x89f17du; recomp_jump(c, 0x89f181u); return;  /* 0089f17d JMP 0x89f181 */
}
__attribute__((noinline)) void fn_0089f17f(X86 *RECOMP_CTX c) {
    {   /* 0089f17f XOR CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] ^ (uint8_t)c->r[1]) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x89f17fu; recomp_jump(c, 0x89f181u); return;
}
__attribute__((noinline)) void fn_0089f181(X86 *RECOMP_CTX c) {
    {   /* 0089f181 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[1]));  /* 0089f183 MOV byte ptr [ESP + 0x18],CL */
    wr32(0xb52fa8u, (uint32_t)(0x3f800000u));  /* 0089f187 MOV dword ptr [0xb52fa8],0x3f800000 */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f191u; recomp_jump(c, 0x89f19du); return; }  /* 0089f191 JG 0x89f19d */
    c->eip = 0x89f191u; recomp_jump(c, 0x89f193u); return;
}
__attribute__((noinline)) void fn_0089f193(X86 *RECOMP_CTX c) {
    wr32(0xb52fa8u, (uint32_t)(0x0u));  /* 0089f193 MOV dword ptr [0xb52fa8],0x0 */
    c->eip = 0x89f193u; recomp_jump(c, 0x89f19du); return;
}
__attribute__((noinline)) void fn_0089f19d(X86 *RECOMP_CTX c) {
    {   /* 0089f19d TEST AL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb52facu, (uint32_t)(0x3f800000u));  /* 0089f19f MOV dword ptr [0xb52fac],0x3f800000 */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f1a9u; recomp_jump(c, 0x89f1b5u); return; }  /* 0089f1a9 JG 0x89f1b5 */
    c->eip = 0x89f1a9u; recomp_jump(c, 0x89f1abu); return;
}
__attribute__((noinline)) void fn_0089f1ab(X86 *RECOMP_CTX c) {
    wr32(0xb52facu, (uint32_t)(0x0u));  /* 0089f1ab MOV dword ptr [0xb52fac],0x0 */
    c->eip = 0x89f1abu; recomp_jump(c, 0x89f1b5u); return;
}
__attribute__((noinline)) void fn_0089f1b5(X86 *RECOMP_CTX c) {
    {   /* 0089f1b5 TEST AL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb52fb0u, (uint32_t)(0x3f800000u));  /* 0089f1b7 MOV dword ptr [0xb52fb0],0x3f800000 */
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f1c1u; recomp_jump(c, 0x89f1cdu); return; }  /* 0089f1c1 JG 0x89f1cd */
    c->eip = 0x89f1c1u; recomp_jump(c, 0x89f1c3u); return;
}
__attribute__((noinline)) void fn_0089f1c3(X86 *RECOMP_CTX c) {
    wr32(0xb52fb0u, (uint32_t)(0x0u));  /* 0089f1c3 MOV dword ptr [0xb52fb0],0x0 */
    c->eip = 0x89f1c3u; recomp_jump(c, 0x89f1cdu); return;
}
__attribute__((noinline)) void fn_0089f1cd(X86 *RECOMP_CTX c) {
    {   /* 0089f1cd TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb52fb4u, (uint32_t)(0x3f800000u));  /* 0089f1cf MOV dword ptr [0xb52fb4],0x3f800000 */
    if (!c->eflags_zf) { c->eip = 0x89f1d9u; recomp_jump(c, 0x89f1e5u); return; }  /* 0089f1d9 JNE 0x89f1e5 */
    c->eip = 0x89f1d9u; recomp_jump(c, 0x89f1dbu); return;
}
__attribute__((noinline)) void fn_0089f1db(X86 *RECOMP_CTX c) {
    wr32(0xb52fb4u, (uint32_t)(0x0u));  /* 0089f1db MOV dword ptr [0xb52fb4],0x0 */
    c->eip = 0x89f1dbu; recomp_jump(c, 0x89f1e5u); return;
}
__attribute__((noinline)) void fn_0089f1e5(X86 *RECOMP_CTX c) {
    {   /* 0089f1e5 CMP EDI,0x14e */
        uint32_t a_ = c->r[7], b_ = 0x14eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f1ebu; recomp_jump(c, 0x89f1f5u); return; }  /* 0089f1eb JE 0x89f1f5 */
    c->eip = 0x89f1ebu; recomp_jump(c, 0x89f1edu); return;
}
__attribute__((noinline)) void fn_0089f1ed(X86 *RECOMP_CTX c) {
    {   /* 0089f1ed CMP EDI,0x14f */
        uint32_t a_ = c->r[7], b_ = 0x14fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f1f3u; recomp_jump(c, 0x89f215u); return; }  /* 0089f1f3 JNE 0x89f215 */
    c->eip = 0x89f1f3u; recomp_jump(c, 0x89f1f5u); return;
}
__attribute__((noinline)) void fn_0089f1f5(X86 *RECOMP_CTX c) {
    {   /* 0089f1f5 TEST dword ptr [ESI + 0x180],0x800 */
        uint32_t r_ = (rd32((c->r[6] + 0x180u)) & 0x800u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb52fb4u, (uint32_t)(0x0u));  /* 0089f1ff MOV dword ptr [0xb52fb4],0x0 */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x89f209u; recomp_jump(c, 0x89f215u); return; }  /* 0089f209 JA 0x89f215 */
    c->eip = 0x89f209u; recomp_jump(c, 0x89f20bu); return;
}
__attribute__((noinline)) void fn_0089f20b(X86 *RECOMP_CTX c) {
    wr32(0xb52fb4u, (uint32_t)(0x3f800000u));  /* 0089f20b MOV dword ptr [0xb52fb4],0x3f800000 */
    c->eip = 0x89f20bu; recomp_jump(c, 0x89f215u); return;
}
__attribute__((noinline)) void fn_0089f215(X86 *RECOMP_CTX c) {
    {   /* 0089f215 CMP EDI,0x147 */
        uint32_t a_ = c->r[7], b_ = 0x147u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(0xacf820u);  /* 0089f21b MOV EDX,dword ptr [0xacf820] */
    c->r[0] = rd32(0xacf824u);  /* 0089f221 MOV EAX,dword ptr [0xacf824] */
    c->r[1] = rd32(0xacf828u);  /* 0089f226 MOV ECX,dword ptr [0xacf828] */
    wr32(0xb53580u, (uint32_t)(c->r[2]));  /* 0089f22c MOV dword ptr [0xb53580],EDX */
    c->r[2] = rd32(0xacf82cu);  /* 0089f232 MOV EDX,dword ptr [0xacf82c] */
    wr32(0xb53584u, (uint32_t)(c->r[0]));  /* 0089f238 MOV dword ptr [0xb53584],EAX */
    wr32(0xb53588u, (uint32_t)(c->r[1]));  /* 0089f23d MOV dword ptr [0xb53588],ECX */
    wr32(0xb5358cu, (uint32_t)(c->r[2]));  /* 0089f243 MOV dword ptr [0xb5358c],EDX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x89f249u; recomp_jump(c, 0x89f32eu); return; }  /* 0089f249 JGE 0x89f32e */
    c->eip = 0x89f249u; recomp_jump(c, 0x89f24fu); return;
}
__attribute__((noinline)) void fn_0089f24f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f1a8u);  /* 0089f24f MOV EAX,dword ptr [0xb4f1a8] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x8u))) & 0xffu);  /* 0089f254 MOV AL,byte ptr [EAX + 0x8] */
    {   /* 0089f257 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x89f259u; recomp_jump(c, 0x89f26du); return; }  /* 0089f259 JBE 0x89f26d */
    c->eip = 0x89f259u; recomp_jump(c, 0x89f25bu); return;
}
__attribute__((noinline)) void fn_0089f25b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad25acu);  /* 0089f25b MOV ECX,dword ptr [0xad25ac] */
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 0089f261 MOVZX EAX,AL */
    {   /* 0089f264 CMP ECX,EAX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x89f266u; recomp_jump(c, 0x89f26au); return; }  /* 0089f266 JGE 0x89f26a */
    c->eip = 0x89f266u; recomp_jump(c, 0x89f268u); return;
}
__attribute__((noinline)) void fn_0089f268(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0089f268 MOV EAX,ECX */
    c->eip = 0x89f268u; recomp_jump(c, 0x89f26au); return;
}
__attribute__((noinline)) void fn_0089f26a(X86 *RECOMP_CTX c) {
    {   /* 0089f26a DEC EAX */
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
    c->eip = 0x89f26bu; recomp_jump(c, 0x89f26fu); return;  /* 0089f26b JMP 0x89f26f */
}
__attribute__((noinline)) void fn_0089f26d(X86 *RECOMP_CTX c) {
    {   /* 0089f26d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x89f26du; recomp_jump(c, 0x89f26fu); return;
}
__attribute__((noinline)) void fn_0089f26f(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 0089f26f MOVZX ECX,AX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0089f272 MOV dword ptr [ESP + 0x20],ECX */
    wr32(0xb52fb8u, (uint32_t)(0x3f800000u));  /* 0089f276 MOV dword ptr [0xb52fb8],0x3f800000 */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0089f280 FILD dword ptr [ESP + 0x20] */
    {   /* 0089f284 FSTP float ptr [0xb52fbc] */
        wrf32(0xb52fbcu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[5] + 0x134u));  /* 0089f28a MOV EDX,dword ptr [EBP + 0x134] */
    wr32(0xb52fc0u, (uint32_t)(c->r[2]));  /* 0089f290 MOV dword ptr [0xb52fc0],EDX */
    c->r[0] = rd32((c->r[3] + 0x9cu));  /* 0089f296 MOV EAX,dword ptr [EBX + 0x9c] */
    c->r[2] = (c->r[1] + c->r[1] + 0xbu);  /* 0089f29c LEA EDX,dword ptr [ECX + ECX*0x1 + 0xb] */
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[2]));  /* 0089f2a0 MOV dword ptr [EAX + 0x20],EDX */
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 0089f2a3 MOV EAX,dword ptr [ESP + 0x54] */
    c->r[0] = rd32((c->r[0] + 0x208u));  /* 0089f2a7 MOV EAX,dword ptr [EAX + 0x208] */
    c->r[6] = rd32((c->r[0] + 0x24u));  /* 0089f2ad MOV ESI,dword ptr [EAX + 0x24] */
    {   /* 0089f2b0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0089f2b2 SETNE AL */
    {   /* 0089f2b5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb52fc4u, (uint32_t)(0x3f800000u));  /* 0089f2b7 MOV dword ptr [0xb52fc4],0x3f800000 */
    if (!c->eflags_zf) { c->eip = 0x89f2c1u; recomp_jump(c, 0x89f2cdu); return; }  /* 0089f2c1 JNE 0x89f2cd */
    c->eip = 0x89f2c1u; recomp_jump(c, 0x89f2c3u); return;
}
__attribute__((noinline)) void fn_0089f2c3(X86 *RECOMP_CTX c) {
    wr32(0xb52fc4u, (uint32_t)(0x0u));  /* 0089f2c3 MOV dword ptr [0xb52fc4],0x0 */
    c->eip = 0x89f2c3u; recomp_jump(c, 0x89f2cdu); return;
}
__attribute__((noinline)) void fn_0089f2cd(X86 *RECOMP_CTX c) {
    {   /* 0089f2cd XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089f2cf INC ECX */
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
    {   /* 0089f2d0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x89f2d2u; recomp_jump(c, 0x89f2f5u); return; }  /* 0089f2d2 JLE 0x89f2f5 */
    c->eip = 0x89f2d2u; recomp_jump(c, 0x89f2d4u); return;
}
__attribute__((noinline)) void fn_0089f2d4(X86 *RECOMP_CTX c) {
    c->eip = 0x89f2d4u; recomp_jump(c, 0x89f2e0u); return;  /* 0089f2d4 JMP 0x89f2e0 */
}
__attribute__((noinline)) void fn_0089f2e0(X86 *RECOMP_CTX c) {
L_0089f2e0: ;
    wr8((c->r[0] * 2u + 0xb52c5au), (uint8_t)(0x1u));  /* 0089f2e0 MOV byte ptr [EAX*0x2 + 0xb52c5a],0x1 */
    wr8((c->r[0] * 2u + 0xb52c59u), (uint8_t)(0x1u));  /* 0089f2e8 MOV byte ptr [EAX*0x2 + 0xb52c59],0x1 */
    {   /* 0089f2f0 INC EAX */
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
    {   /* 0089f2f1 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0089f2e0u); }  /* 0089f2f3 JL 0x89f2e0 */
    c->eip = 0x89f2f3u; recomp_jump(c, 0x89f2f5u); return;
}
__attribute__((noinline)) void fn_0089f2f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad25acu);  /* 0089f2f5 MOV ECX,dword ptr [0xad25ac] */
    {   /* 0089f2fb CMP EAX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x89f2fdu; recomp_jump(c, 0x89f315u); return; }  /* 0089f2fd JGE 0x89f315 */
    c->eip = 0x89f2fdu; recomp_jump(c, 0x89f2ffu); return;
}
__attribute__((noinline)) void fn_0089f2ff(X86 *RECOMP_CTX c) {
    ;  /* 0089f2ff NOP */
    c->eip = 0x89f2ffu; recomp_jump(c, 0x89f300u); return;
}
__attribute__((noinline)) void fn_0089f300(X86 *RECOMP_CTX c) {
L_0089f300: ;
    wr8((c->r[0] * 2u + 0xb52c5au), (uint8_t)(0x0u));  /* 0089f300 MOV byte ptr [EAX*0x2 + 0xb52c5a],0x0 */
    wr8((c->r[0] * 2u + 0xb52c59u), (uint8_t)(0x0u));  /* 0089f308 MOV byte ptr [EAX*0x2 + 0xb52c59],0x0 */
    {   /* 0089f310 INC EAX */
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
    {   /* 0089f311 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0089f300u); }  /* 0089f313 JL 0x89f300 */
    c->eip = 0x89f313u; recomp_jump(c, 0x89f315u); return;
}
__attribute__((noinline)) void fn_0089f315(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb53458u);  /* 0089f315 MOV ECX,dword ptr [0xb53458] */
    wr8((c->r[1] + 0x8u), (uint8_t)(0x0u));  /* 0089f31b MOV byte ptr [ECX + 0x8],0x0 */
    c->r[2] = rd32(0xb53454u);  /* 0089f31f MOV EDX,dword ptr [0xb53454] */
    wr8((c->r[2] + 0x8u), (uint8_t)(0x0u));  /* 0089f325 MOV byte ptr [EDX + 0x8],0x0 */
    c->eip = 0x89f329u; recomp_jump(c, 0x89f4d1u); return;  /* 0089f329 JMP 0x89f4d1 */
}
__attribute__((noinline)) void fn_0089f32e(X86 *RECOMP_CTX c) {
    {   /* 0089f32e CMP EDI,0x152 */
        uint32_t a_ = c->r[7], b_ = 0x152u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x89f334u; recomp_jump(c, 0x89f374u); return; }  /* 0089f334 JL 0x89f374 */
    c->eip = 0x89f334u; recomp_jump(c, 0x89f336u); return;
}
__attribute__((noinline)) void fn_0089f336(X86 *RECOMP_CTX c) {
    {   /* 0089f336 CMP EDI,0x153 */
        uint32_t a_ = c->r[7], b_ = 0x153u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f33cu; recomp_jump(c, 0x89f374u); return; }  /* 0089f33c JG 0x89f374 */
    c->eip = 0x89f33cu; recomp_jump(c, 0x89f33eu); return;
}
__attribute__((noinline)) void fn_0089f33e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb53458u);  /* 0089f33e MOV EAX,dword ptr [0xb53458] */
    wr8((c->r[0] + 0x8u), (uint8_t)(0x1u));  /* 0089f343 MOV byte ptr [EAX + 0x8],0x1 */
    c->r[1] = rd32(0xb53454u);  /* 0089f347 MOV ECX,dword ptr [0xb53454] */
    wr8((c->r[1] + 0x8u), (uint8_t)(0x1u));  /* 0089f34d MOV byte ptr [ECX + 0x8],0x1 */
    c->r[2] = 0x1010101u;  /* 0089f351 MOV EDX,0x1010101 */
    wr32(0xb52c59u, (uint32_t)(c->r[2]));  /* 0089f356 MOV dword ptr [0xb52c59],EDX */
    wr32(0xb52c5du, (uint32_t)(c->r[2]));  /* 0089f35c MOV dword ptr [0xb52c5d],EDX */
    c->r[0] = rd32((c->r[3] + 0x9cu));  /* 0089f362 MOV EAX,dword ptr [EBX + 0x9c] */
    wr32((c->r[0] + 0x20u), (uint32_t)(0x11u));  /* 0089f368 MOV dword ptr [EAX + 0x20],0x11 */
    c->eip = 0x89f36fu; recomp_jump(c, 0x89f4d1u); return;  /* 0089f36f JMP 0x89f4d1 */
}
__attribute__((noinline)) void fn_0089f374(X86 *RECOMP_CTX c) {
    {   /* 0089f374 CMP EDI,0x14d */
        uint32_t a_ = c->r[7], b_ = 0x14du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f37au; recomp_jump(c, 0x89f461u); return; }  /* 0089f37a JNE 0x89f461 */
    c->eip = 0x89f37au; recomp_jump(c, 0x89f380u); return;
}
__attribute__((noinline)) void fn_0089f380(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0089f380 MOV ECX,ESI */
    {   /* 0089f382 CALL 0x87f800 */
        c->r[4] -= 4; wr32(c->r[4], 0x89f387u);
        recomp_call(c, 0x87f800u);
    }
    c->eip = 0x89f382u; recomp_jump(c, 0x89f387u); return;
}
__attribute__((noinline)) void fn_0089f387(X86 *RECOMP_CTX c) {
    {   /* 0089f387 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f38au; recomp_jump(c, 0x89f40bu); return; }  /* 0089f38a JNE 0x89f40b */
    c->eip = 0x89f38au; recomp_jump(c, 0x89f38cu); return;
}
__attribute__((noinline)) void fn_0089f38c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f534u)) & 0xffu);  /* 0089f38c MOV AL,byte ptr [0xb4f534] */
    {   /* 0089f391 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f393u; recomp_jump(c, 0x89f3ddu); return; }  /* 0089f393 JE 0x89f3dd */
    c->eip = 0x89f393u; recomp_jump(c, 0x89f395u); return;
}
__attribute__((noinline)) void fn_0089f395(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f000000u));  /* 0089f395 MOV dword ptr [ESP + 0x34],0x3f000000 */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0089f39d MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f000000u));  /* 0089f3a1 MOV dword ptr [ESP + 0x38],0x3f000000 */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0089f3a9 MOV ECX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f000000u));  /* 0089f3ad MOV dword ptr [ESP + 0x3c],0x3f000000 */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0089f3b5 MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0089f3b9 MOV dword ptr [ESP + 0x40],0x3f800000 */
    wr32(0xb52fe8u, (uint32_t)(c->r[0]));  /* 0089f3c1 MOV dword ptr [0xb52fe8],EAX */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0089f3c6 MOV EAX,dword ptr [ESP + 0x40] */
    wr32(0xb52fecu, (uint32_t)(c->r[1]));  /* 0089f3ca MOV dword ptr [0xb52fec],ECX */
    wr32(0xb52ff0u, (uint32_t)(c->r[2]));  /* 0089f3d0 MOV dword ptr [0xb52ff0],EDX */
    wr32(0xb52ff4u, (uint32_t)(c->r[0]));  /* 0089f3d6 MOV dword ptr [0xb52ff4],EAX */
    c->eip = 0x89f3dbu; recomp_jump(c, 0x89f40bu); return;  /* 0089f3db JMP 0x89f40b */
}
__attribute__((noinline)) void fn_0089f3dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb52f58u);  /* 0089f3dd MOV ECX,dword ptr [0xb52f58] */
    c->r[2] = rd32(0xb52f5cu);  /* 0089f3e3 MOV EDX,dword ptr [0xb52f5c] */
    c->r[0] = rd32(0xb52f60u);  /* 0089f3e9 MOV EAX,dword ptr [0xb52f60] */
    wr32(0xb52fe8u, (uint32_t)(c->r[1]));  /* 0089f3ee MOV dword ptr [0xb52fe8],ECX */
    c->r[1] = rd32(0xb52f64u);  /* 0089f3f4 MOV ECX,dword ptr [0xb52f64] */
    wr32(0xb52fecu, (uint32_t)(c->r[2]));  /* 0089f3fa MOV dword ptr [0xb52fec],EDX */
    wr32(0xb52ff0u, (uint32_t)(c->r[0]));  /* 0089f400 MOV dword ptr [0xb52ff0],EAX */
    wr32(0xb52ff4u, (uint32_t)(c->r[1]));  /* 0089f405 MOV dword ptr [0xb52ff4],ECX */
    c->eip = 0x89f405u; recomp_jump(c, 0x89f40bu); return;
}
__attribute__((noinline)) void fn_0089f40b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x9cu));  /* 0089f40b MOV EAX,dword ptr [EBX + 0x9c] */
    wr32((c->r[0] + 0x20u), (uint32_t)(0xau));  /* 0089f411 MOV dword ptr [EAX + 0x20],0xa */
    c->r[1] = rd32(0xad25acu);  /* 0089f418 MOV ECX,dword ptr [0xad25ac] */
    c->r[0] = 0x1u;  /* 0089f41e MOV EAX,0x1 */
    {   /* 0089f423 CMP ECX,EAX */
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
    wr8(0xb52c59u, (uint8_t)(0x1u));  /* 0089f425 MOV byte ptr [0xb52c59],0x1 */
    wr8(0xb52c5au, (uint8_t)(0x0u));  /* 0089f42c MOV byte ptr [0xb52c5a],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x89f433u; recomp_jump(c, 0x89f455u); return; }  /* 0089f433 JLE 0x89f455 */
    c->eip = 0x89f433u; recomp_jump(c, 0x89f435u); return;
}
__attribute__((noinline)) void fn_0089f435(X86 *RECOMP_CTX c) {
    c->eip = 0x89f435u; recomp_jump(c, 0x89f440u); return;  /* 0089f435 JMP 0x89f440 */
}
__attribute__((noinline)) void fn_0089f440(X86 *RECOMP_CTX c) {
L_0089f440: ;
    wr8((c->r[0] * 2u + 0xb52c5au), (uint8_t)(0x0u));  /* 0089f440 MOV byte ptr [EAX*0x2 + 0xb52c5a],0x0 */
    wr8((c->r[0] * 2u + 0xb52c59u), (uint8_t)(0x0u));  /* 0089f448 MOV byte ptr [EAX*0x2 + 0xb52c59],0x0 */
    {   /* 0089f450 INC EAX */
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
    {   /* 0089f451 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0089f440u); }  /* 0089f453 JL 0x89f440 */
    c->eip = 0x89f453u; recomp_jump(c, 0x89f455u); return;
}
__attribute__((noinline)) void fn_0089f455(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb53458u);  /* 0089f455 MOV EDX,dword ptr [0xb53458] */
    wr8((c->r[2] + 0x8u), (uint8_t)(0x0u));  /* 0089f45b MOV byte ptr [EDX + 0x8],0x0 */
    c->eip = 0x89f45fu; recomp_jump(c, 0x89f4d1u); return;  /* 0089f45f JMP 0x89f4d1 */
}
__attribute__((noinline)) void fn_0089f461(X86 *RECOMP_CTX c) {
    {   /* 0089f461 CMP EDI,0x14e */
        uint32_t a_ = c->r[7], b_ = 0x14eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x89f467u; recomp_jump(c, 0x89f48au); return; }  /* 0089f467 JL 0x89f48a */
    c->eip = 0x89f467u; recomp_jump(c, 0x89f469u); return;
}
__attribute__((noinline)) void fn_0089f469(X86 *RECOMP_CTX c) {
    {   /* 0089f469 CMP EDI,0x151 */
        uint32_t a_ = c->r[7], b_ = 0x151u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f46fu; recomp_jump(c, 0x89f48au); return; }  /* 0089f46f JG 0x89f48a */
    c->eip = 0x89f46fu; recomp_jump(c, 0x89f471u); return;
}
__attribute__((noinline)) void fn_0089f471(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x9cu));  /* 0089f471 MOV EAX,dword ptr [EBX + 0x9c] */
    wr32((c->r[0] + 0x20u), (uint32_t)(0xbu));  /* 0089f477 MOV dword ptr [EAX + 0x20],0xb */
    wr32(0xb52fbcu, (uint32_t)(0x3f800000u));  /* 0089f47e MOV dword ptr [0xb52fbc],0x3f800000 */
    c->eip = 0x89f488u; recomp_jump(c, 0x89f4beu); return;  /* 0089f488 JMP 0x89f4be */
}
__attribute__((noinline)) void fn_0089f48a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x9cu));  /* 0089f48a MOV EAX,dword ptr [EBX + 0x9c] */
    wr32((c->r[0] + 0x20u), (uint32_t)(0x9u));  /* 0089f490 MOV dword ptr [EAX + 0x20],0x9 */
    c->r[1] = rd32(0xad25acu);  /* 0089f497 MOV ECX,dword ptr [0xad25ac] */
    {   /* 0089f49d ADD ECX,ECX */
        uint32_t a_ = c->r[1], b_ = c->r[1];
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
    c->r[2] = c->r[1];  /* 0089f49f MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0089f4a1 SHR ECX,0x2 */
    {   /* 0089f4a4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = 0xb52c59u;  /* 0089f4a6 MOV EDI,0xb52c59 */
    rep_stosd(c);  /* 0089f4ab STOSD.REP */
    c->r[1] = c->r[2];  /* 0089f4ad MOV ECX,EDX */
    {   /* 0089f4af AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0089f4b2 STOSB.REP */
    wr32(0xb52fbcu, (uint32_t)(0x0u));  /* 0089f4b4 MOV dword ptr [0xb52fbc],0x0 */
    c->eip = 0x89f4b4u; recomp_jump(c, 0x89f4beu); return;
}
__attribute__((noinline)) void fn_0089f4be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb53458u);  /* 0089f4be MOV EAX,dword ptr [0xb53458] */
    wr32(0xb52fb8u, (uint32_t)(0x0u));  /* 0089f4c3 MOV dword ptr [0xb52fb8],0x0 */
    wr8((c->r[0] + 0x8u), (uint8_t)(0x0u));  /* 0089f4cd MOV byte ptr [EAX + 0x8],0x0 */
    c->eip = 0x89f4cdu; recomp_jump(c, 0x89f4d1u); return;
}
__attribute__((noinline)) void fn_0089f4d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x30u));  /* 0089f4d1 MOV ECX,dword ptr [EBX + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 0089f4d4 MOV EDX,dword ptr [ECX] */
    {   /* 0089f4d6 CALL dword ptr [EDX + 0x48] */
        uint32_t t_ = rd32((c->r[2] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x89f4d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f4d6u; recomp_jump(c, 0x89f4d9u); return;
}
__attribute__((noinline)) void fn_0089f4d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x2cu));  /* 0089f4d9 MOV ECX,dword ptr [EBX + 0x2c] */
    c->r[0] = rd32(c->r[1]);  /* 0089f4dc MOV EAX,dword ptr [ECX] */
    {   /* 0089f4de CALL dword ptr [EAX + 0x48] */
        uint32_t t_ = rd32((c->r[0] + 0x48u));
        c->r[4] -= 4; wr32(c->r[4], 0x89f4e1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f4deu; recomp_jump(c, 0x89f4e1u); return;
}
__attribute__((noinline)) void fn_0089f4e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0089f4e1 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0089f4e5 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0089f4e9 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0089f4ed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f4ee PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f4ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0089f4f0 MOV ECX,EBX */
    {   /* 0089f4f2 CALL 0x909dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89f4f7u);
        recomp_call(c, 0x909dc0u);
    }
    c->eip = 0x89f4f2u; recomp_jump(c, 0x89f4f7u); return;
}
__attribute__((noinline)) void fn_0089f4f7(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0089f4f7 MOV EBP,EAX */
    {   /* 0089f4f9 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f4fbu; recomp_jump(c, 0x89fb95u); return; }  /* 0089f4fb JE 0x89fb95 */
    c->eip = 0x89f4fbu; recomp_jump(c, 0x89f501u); return;
}
__attribute__((noinline)) void fn_0089f501(X86 *RECOMP_CTX c) {
    {   /* 0089f501 CMP ESI,0x15e */
        uint32_t a_ = c->r[6], b_ = 0x15eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x89f507u; recomp_jump(c, 0x89f51fu); return; }  /* 0089f507 JL 0x89f51f */
    c->eip = 0x89f507u; recomp_jump(c, 0x89f509u); return;
}
__attribute__((noinline)) void fn_0089f509(X86 *RECOMP_CTX c) {
    {   /* 0089f509 CMP ESI,0x15f */
        uint32_t a_ = c->r[6], b_ = 0x15fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f50fu; recomp_jump(c, 0x89f51fu); return; }  /* 0089f50f JG 0x89f51f */
    c->eip = 0x89f50fu; recomp_jump(c, 0x89f511u); return;
}
__attribute__((noinline)) void fn_0089f511(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x54u));  /* 0089f511 MOV EDX,dword ptr [ESP + 0x54] */
    {   /* 0089f515 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f516 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f517 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0089f518 MOV ECX,EBX */
    {   /* 0089f51a CALL 0x89e850 */
        c->r[4] -= 4; wr32(c->r[4], 0x89f51fu);
        recomp_call(c, 0x89e850u);
    }
    c->eip = 0x89f51au; recomp_jump(c, 0x89f51fu); return;
}
__attribute__((noinline)) void fn_0089f51f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x180u))) & 0xffu);  /* 0089f51f MOV AL,byte ptr [EDI + 0x180] */
    c->r[6] = rd32((c->r[3] + 0x24u));  /* 0089f525 MOV ESI,dword ptr [EBX + 0x24] */
    {   /* 0089f528 TEST AL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0x9eb07cu);  /* 0089f52a MOV EAX,dword ptr [0x9eb07c] */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x89f52fu; recomp_jump(c, 0x89f539u); return; }  /* 0089f52f JBE 0x89f539 */
    c->eip = 0x89f52fu; recomp_jump(c, 0x89f531u); return;
}
__attribute__((noinline)) void fn_0089f531(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x90u));  /* 0089f531 MOV EDI,dword ptr [EBX + 0x90] */
    c->eip = 0x89f537u; recomp_jump(c, 0x89f53fu); return;  /* 0089f537 JMP 0x89f53f */
}
__attribute__((noinline)) void fn_0089f539(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x8cu));  /* 0089f539 MOV EDI,dword ptr [EBX + 0x8c] */
    c->eip = 0x89f539u; recomp_jump(c, 0x89f53fu); return;
}
__attribute__((noinline)) void fn_0089f53f(X86 *RECOMP_CTX c) {
    {   /* 0089f53f CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x89f541u; recomp_jump(c, 0x89f56eu); return; }  /* 0089f541 JE 0x89f56e */
    c->eip = 0x89f541u; recomp_jump(c, 0x89f543u); return;
}
__attribute__((noinline)) void fn_0089f543(X86 *RECOMP_CTX c) {
    {   /* 0089f543 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f545u; recomp_jump(c, 0x89f55du); return; }  /* 0089f545 JE 0x89f55d */
    c->eip = 0x89f545u; recomp_jump(c, 0x89f547u); return;
}
__attribute__((noinline)) void fn_0089f547(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 0089f547 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 0089f54a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f54b CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x89f54du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f54bu; recomp_jump(c, 0x89f54du); return;
}
__attribute__((noinline)) void fn_0089f54d(X86 *RECOMP_CTX c) {
    {   /* 0089f54d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f54fu; recomp_jump(c, 0x89f55du); return; }  /* 0089f54f JNE 0x89f55d */
    c->eip = 0x89f54fu; recomp_jump(c, 0x89f551u); return;
}
__attribute__((noinline)) void fn_0089f551(X86 *RECOMP_CTX c) {
    {   /* 0089f551 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f553u; recomp_jump(c, 0x89f55du); return; }  /* 0089f553 JE 0x89f55d */
    c->eip = 0x89f553u; recomp_jump(c, 0x89f555u); return;
}
__attribute__((noinline)) void fn_0089f555(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0089f555 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0089f557 MOV ECX,ESI */
    {   /* 0089f559 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f55b CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x89f55du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f55bu; recomp_jump(c, 0x89f55du); return;
}
__attribute__((noinline)) void fn_0089f55d(X86 *RECOMP_CTX c) {
    {   /* 0089f55d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x24u), (uint32_t)(c->r[7]));  /* 0089f55f MOV dword ptr [EBX + 0x24],EDI */
    if (c->eflags_zf) { c->eip = 0x89f562u; recomp_jump(c, 0x89f56eu); return; }  /* 0089f562 JE 0x89f56e */
    c->eip = 0x89f562u; recomp_jump(c, 0x89f564u); return;
}
__attribute__((noinline)) void fn_0089f564(X86 *RECOMP_CTX c) {
    {   /* 0089f564 ADD EDI,0x4 */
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
    {   /* 0089f567 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f568 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x89f56eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f568u; recomp_jump(c, 0x89f56eu); return;
}
__attribute__((noinline)) void fn_0089f56e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb52c93u)) & 0xffu);  /* 0089f56e MOV AL,byte ptr [0xb52c93] */
    {   /* 0089f573 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f575u; recomp_jump(c, 0x89f74fu); return; }  /* 0089f575 JE 0x89f74f */
    c->eip = 0x89f575u; recomp_jump(c, 0x89f57bu); return;
}
__attribute__((noinline)) void fn_0089f57b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 0089f57b MOV EAX,dword ptr [ESP + 0x60] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0089f57f MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 0089f582 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f584u; recomp_jump(c, 0x89f6dau); return; }  /* 0089f584 JE 0x89f6da */
    c->eip = 0x89f584u; recomp_jump(c, 0x89f58au); return;
}
__attribute__((noinline)) void fn_0089f58a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x184u)));  /* 0089f58a FLD float ptr [ECX + 0x184] */
    c->r[2] = rd32((c->r[1] + 0x180u));  /* 0089f590 MOV EDX,dword ptr [ECX + 0x180] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0089f596 FLD float ptr [0xa60f94] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 0089f59c MOV dword ptr [ESP + 0x60],EDX */
    fpush_st(c, 1);  /* 0089f5a0 FLD ST1 */
    {   /* 0089f5a2 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f5a4 FNSTSW AX */
    {   /* 0089f5a6 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x89f5a9u; recomp_jump(c, 0x89f63du); return; }  /* 0089f5a9 JP 0x89f63d */
    c->eip = 0x89f5a9u; recomp_jump(c, 0x89f5afu); return;
}
__attribute__((noinline)) void fn_0089f5af(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0089f5af FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x60u)));  /* 0089f5b5 FLD float ptr [ESP + 0x60] */
    {   /* 0089f5b9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f5bb FNSTSW AX */
    {   /* 0089f5bd TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x89f5c0u; recomp_jump(c, 0x89f63du); return; }  /* 0089f5c0 JP 0x89f63d */
    c->eip = 0x89f5c0u; recomp_jump(c, 0x89f5c2u); return;
}
__attribute__((noinline)) void fn_0089f5c2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x48f42400u));  /* 0089f5c2 MOV dword ptr [ESP + 0x34],0x48f42400 */
    fdrop(c);  /* 0089f5ca FSTP ST0 */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0089f5cc MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0089f5d0 MOV dword ptr [ESP + 0x38],0x0 */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0089f5d8 MOV ECX,dword ptr [ESP + 0x38] */
    wr32(0xb53550u, (uint32_t)(c->r[0]));  /* 0089f5dc MOV dword ptr [0xb53550],EAX */
    wr32(0xb53554u, (uint32_t)(c->r[1]));  /* 0089f5e1 MOV dword ptr [0xb53554],ECX */
    c->r[1] = rd32(0xacf820u);  /* 0089f5e7 MOV ECX,dword ptr [0xacf820] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f800000u));  /* 0089f5ed MOV dword ptr [ESP + 0x3c],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0089f5f5 MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0089f5f9 MOV dword ptr [ESP + 0x40],0x0 */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0089f601 MOV EAX,dword ptr [ESP + 0x40] */
    wr32(0xb53558u, (uint32_t)(c->r[2]));  /* 0089f605 MOV dword ptr [0xb53558],EDX */
    c->r[2] = rd32(0xacf824u);  /* 0089f60b MOV EDX,dword ptr [0xacf824] */
    wr32(0xb5355cu, (uint32_t)(c->r[0]));  /* 0089f611 MOV dword ptr [0xb5355c],EAX */
    c->r[0] = rd32(0xacf828u);  /* 0089f616 MOV EAX,dword ptr [0xacf828] */
    wr32(0xb53560u, (uint32_t)(c->r[1]));  /* 0089f61b MOV dword ptr [0xb53560],ECX */
    c->r[1] = rd32(0xacf82cu);  /* 0089f621 MOV ECX,dword ptr [0xacf82c] */
    wr32(0xb53564u, (uint32_t)(c->r[2]));  /* 0089f627 MOV dword ptr [0xb53564],EDX */
    wr32(0xb53568u, (uint32_t)(c->r[0]));  /* 0089f62d MOV dword ptr [0xb53568],EAX */
    wr32(0xb5356cu, (uint32_t)(c->r[1]));  /* 0089f632 MOV dword ptr [0xb5356c],ECX */
    c->eip = 0x89f638u; recomp_jump(c, 0x89f74fu); return;  /* 0089f638 JMP 0x89f74f */
}
__attribute__((noinline)) void fn_0089f63d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x60u)));  /* 0089f63d FLD float ptr [ESP + 0x60] */
    {   /* 0089f641 ADD ECX,0x108 */
        uint32_t a_ = c->r[1], b_ = 0x108u;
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
    c->r[2] = rd32(c->r[1]);  /* 0089f647 MOV EDX,dword ptr [ECX] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0089f649 FSUBR ST1 */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0089f64b MOV EAX,dword ptr [ECX + 0x4] */
    fxch(c, 1);  /* 0089f64e FXCH ST0,ST1 */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0089f650 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0089f653 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0089f657 MOV dword ptr [ESP + 0x28],EDX */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0089f65b MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 0089f65f FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0089f663 MOV dword ptr [ESP + 0x2c],EAX */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0089f667 MOV EAX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0089f66b MOV dword ptr [ESP + 0x30],ECX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f800000u));  /* 0089f66f MOV dword ptr [ESP + 0x3c],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0089f677 MOV ECX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0089f67b MOV dword ptr [ESP + 0x40],0x0 */
    wr32(0xb53550u, (uint32_t)(c->r[2]));  /* 0089f683 MOV dword ptr [0xb53550],EDX */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 0089f689 MOV EDX,dword ptr [ESP + 0x40] */
    wr32(0xb53554u, (uint32_t)(c->r[0]));  /* 0089f68d MOV dword ptr [0xb53554],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0089f692 MOV EAX,dword ptr [ESP + 0x28] */
    wr32(0xb53558u, (uint32_t)(c->r[1]));  /* 0089f696 MOV dword ptr [0xb53558],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0089f69c MOV ECX,dword ptr [ESP + 0x2c] */
    wr32(0xb5355cu, (uint32_t)(c->r[2]));  /* 0089f6a0 MOV dword ptr [0xb5355c],EDX */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0089f6a6 MOV EDX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0089f6aa MOV dword ptr [ESP + 0x34],EAX */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x3f800000u));  /* 0089f6ae MOV dword ptr [ESP + 0x40],0x3f800000 */
    wr32(0xb53560u, (uint32_t)(c->r[0]));  /* 0089f6b6 MOV dword ptr [0xb53560],EAX */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 0089f6bb MOV EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0089f6bf MOV dword ptr [ESP + 0x38],ECX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[2]));  /* 0089f6c3 MOV dword ptr [ESP + 0x3c],EDX */
    wr32(0xb53564u, (uint32_t)(c->r[1]));  /* 0089f6c7 MOV dword ptr [0xb53564],ECX */
    wr32(0xb53568u, (uint32_t)(c->r[2]));  /* 0089f6cd MOV dword ptr [0xb53568],EDX */
    wr32(0xb5356cu, (uint32_t)(c->r[0]));  /* 0089f6d3 MOV dword ptr [0xb5356c],EAX */
    c->eip = 0x89f6d8u; recomp_jump(c, 0x89f74fu); return;  /* 0089f6d8 JMP 0x89f74f */
}
__attribute__((noinline)) void fn_0089f6da(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x48f42400u));  /* 0089f6da MOV dword ptr [ESP + 0x34],0x48f42400 */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0089f6e2 MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0089f6e6 MOV dword ptr [ESP + 0x38],0x0 */
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0089f6ee MOV EDX,dword ptr [ESP + 0x38] */
    wr32(0xb53550u, (uint32_t)(c->r[1]));  /* 0089f6f2 MOV dword ptr [0xb53550],ECX */
    wr32(0xb53554u, (uint32_t)(c->r[2]));  /* 0089f6f8 MOV dword ptr [0xb53554],EDX */
    c->r[2] = rd32(0xacf820u);  /* 0089f6fe MOV EDX,dword ptr [0xacf820] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f800000u));  /* 0089f704 MOV dword ptr [ESP + 0x3c],0x3f800000 */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0089f70c MOV EAX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0089f710 MOV dword ptr [ESP + 0x40],0x0 */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0089f718 MOV ECX,dword ptr [ESP + 0x40] */
    wr32(0xb53558u, (uint32_t)(c->r[0]));  /* 0089f71c MOV dword ptr [0xb53558],EAX */
    c->r[0] = rd32(0xacf824u);  /* 0089f721 MOV EAX,dword ptr [0xacf824] */
    wr32(0xb5355cu, (uint32_t)(c->r[1]));  /* 0089f726 MOV dword ptr [0xb5355c],ECX */
    c->r[1] = rd32(0xacf828u);  /* 0089f72c MOV ECX,dword ptr [0xacf828] */
    wr32(0xb53560u, (uint32_t)(c->r[2]));  /* 0089f732 MOV dword ptr [0xb53560],EDX */
    c->r[2] = rd32(0xacf82cu);  /* 0089f738 MOV EDX,dword ptr [0xacf82c] */
    wr32(0xb53564u, (uint32_t)(c->r[0]));  /* 0089f73e MOV dword ptr [0xb53564],EAX */
    wr32(0xb53568u, (uint32_t)(c->r[1]));  /* 0089f743 MOV dword ptr [0xb53568],ECX */
    wr32(0xb5356cu, (uint32_t)(c->r[2]));  /* 0089f749 MOV dword ptr [0xb5356c],EDX */
    c->eip = 0x89f749u; recomp_jump(c, 0x89f74fu); return;
}
__attribute__((noinline)) void fn_0089f74f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacf830u);  /* 0089f74f MOV EAX,dword ptr [0xacf830] */
    c->r[1] = rd32(0xacf834u);  /* 0089f754 MOV ECX,dword ptr [0xacf834] */
    c->r[2] = rd32(0xacf838u);  /* 0089f75a MOV EDX,dword ptr [0xacf838] */
    wr32(0xb52f88u, (uint32_t)(c->r[0]));  /* 0089f760 MOV dword ptr [0xb52f88],EAX */
    c->r[0] = rd32(0xacf83cu);  /* 0089f765 MOV EAX,dword ptr [0xacf83c] */
    wr32(0xb52f94u, (uint32_t)(c->r[0]));  /* 0089f76a MOV dword ptr [0xb52f94],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f534u)) & 0xffu);  /* 0089f76f MOV AL,byte ptr [0xb4f534] */
    {   /* 0089f774 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb52f8cu, (uint32_t)(c->r[1]));  /* 0089f776 MOV dword ptr [0xb52f8c],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0089f77c MOV ECX,dword ptr [ESP + 0x14] */
    wr32(0xb52f90u, (uint32_t)(c->r[2]));  /* 0089f780 MOV dword ptr [0xb52f90],EDX */
    if (!c->eflags_zf) { c->eip = 0x89f786u; recomp_jump(c, 0x89f7d9u); return; }  /* 0089f786 JNE 0x89f7d9 */
    c->eip = 0x89f786u; recomp_jump(c, 0x89f788u); return;
}
__attribute__((noinline)) void fn_0089f788(X86 *RECOMP_CTX c) {
    {   /* 0089f788 CMP ECX,0x147 */
        uint32_t a_ = c->r[1], b_ = 0x147u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x89f78eu; recomp_jump(c, 0x89f7d9u); return; }  /* 0089f78e JL 0x89f7d9 */
    c->eip = 0x89f78eu; recomp_jump(c, 0x89f790u); return;
}
__attribute__((noinline)) void fn_0089f790(X86 *RECOMP_CTX c) {
    {   /* 0089f790 CMP ECX,0x14d */
        uint32_t a_ = c->r[1], b_ = 0x14du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f796u; recomp_jump(c, 0x89f7d9u); return; }  /* 0089f796 JG 0x89f7d9 */
    c->eip = 0x89f796u; recomp_jump(c, 0x89f798u); return;
}
__attribute__((noinline)) void fn_0089f798(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0089f798 MOV EDX,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[2] + 0x138u)));  /* 0089f79c FLD float ptr [EDX + 0x138] */
    {   /* 0089f7a2 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f7a8 FNSTSW AX */
    {   /* 0089f7aa TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x89f7adu; recomp_jump(c, 0x89f7c7u); return; }  /* 0089f7ad JP 0x89f7c7 */
    c->eip = 0x89f7adu; recomp_jump(c, 0x89f7afu); return;
}
__attribute__((noinline)) void fn_0089f7af(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[2] + 0x138u)));  /* 0089f7af FLD float ptr [EDX + 0x138] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0089f7b5 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0089f7b9 FMUL float ptr [EDX + 0x288] */
        double v_ = (double)rdf32((c->r[2] + 0x288u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0089f7bf FSTP float ptr [0xb52f88] */
        wrf32(0xb52f88u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x89f7c5u; recomp_jump(c, 0x89f807u); return;  /* 0089f7c5 JMP 0x89f807 */
}
__attribute__((noinline)) void fn_0089f7c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0089f7c7 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[0] + 0x288u));  /* 0089f7cb MOV EDX,dword ptr [EAX + 0x288] */
    wr32(0xb52f88u, (uint32_t)(c->r[2]));  /* 0089f7d1 MOV dword ptr [0xb52f88],EDX */
    c->eip = 0x89f7d7u; recomp_jump(c, 0x89f807u); return;  /* 0089f7d7 JMP 0x89f807 */
}
__attribute__((noinline)) void fn_0089f7d9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0089f7d9 MOV EDX,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[2] + 0x138u)));  /* 0089f7dd FLD float ptr [EDX + 0x138] */
    {   /* 0089f7e3 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0089f7e9 FNSTSW AX */
    {   /* 0089f7eb TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x89f7eeu; recomp_jump(c, 0x89f7fdu); return; }  /* 0089f7ee JP 0x89f7fd */
    c->eip = 0x89f7eeu; recomp_jump(c, 0x89f7f0u); return;
}
__attribute__((noinline)) void fn_0089f7f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x138u));  /* 0089f7f0 MOV EAX,dword ptr [EDX + 0x138] */
    wr32(0xb52f88u, (uint32_t)(c->r[0]));  /* 0089f7f6 MOV dword ptr [0xb52f88],EAX */
    c->eip = 0x89f7fbu; recomp_jump(c, 0x89f807u); return;  /* 0089f7fb JMP 0x89f807 */
}
__attribute__((noinline)) void fn_0089f7fd(X86 *RECOMP_CTX c) {
    wr32(0xb52f88u, (uint32_t)(0x3f800000u));  /* 0089f7fd MOV dword ptr [0xb52f88],0x3f800000 */
    c->eip = 0x89f7fdu; recomp_jump(c, 0x89f807u); return;
}
__attribute__((noinline)) void fn_0089f807(X86 *RECOMP_CTX c) {
    {   /* 0089f807 CMP ECX,0x147 */
        uint32_t a_ = c->r[1], b_ = 0x147u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x89f80du; recomp_jump(c, 0x89f831u); return; }  /* 0089f80d JL 0x89f831 */
    c->eip = 0x89f80du; recomp_jump(c, 0x89f80fu); return;
}
__attribute__((noinline)) void fn_0089f80f(X86 *RECOMP_CTX c) {
    {   /* 0089f80f CMP ECX,0x15f */
        uint32_t a_ = c->r[1], b_ = 0x15fu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f815u; recomp_jump(c, 0x89f831u); return; }  /* 0089f815 JG 0x89f831 */
    c->eip = 0x89f815u; recomp_jump(c, 0x89f817u); return;
}
__attribute__((noinline)) void fn_0089f817(X86 *RECOMP_CTX c) {
    {   /* 0089f817 CMP ECX,0x14e */
        uint32_t a_ = c->r[1], b_ = 0x14eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x89f81du; recomp_jump(c, 0x89f9eeu); return; }  /* 0089f81d JL 0x89f9ee */
    c->eip = 0x89f81du; recomp_jump(c, 0x89f823u); return;
}
__attribute__((noinline)) void fn_0089f823(X86 *RECOMP_CTX c) {
    {   /* 0089f823 CMP dword ptr [ESP + 0x14],0x151 */
        uint32_t ad_ = (c->r[4] + 0x14u);
        uint32_t a_ = rd32(ad_), b_ = 0x151u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f82bu; recomp_jump(c, 0x89f9eeu); return; }  /* 0089f82b JG 0x89f9ee */
    c->eip = 0x89f82bu; recomp_jump(c, 0x89f831u); return;
}
__attribute__((noinline)) void fn_0089f831(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0089f831 MOV ECX,dword ptr [EBP + 0x24] */
    c->r[3] = rd32(c->r[1]);  /* 0089f834 MOV EBX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0089f836 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[1]);  /* 0089f83a MOV EDX,dword ptr [ECX] */
    {   /* 0089f83c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f83e CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x89f844u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f83eu; recomp_jump(c, 0x89f844u); return;
}
__attribute__((noinline)) void fn_0089f844(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 0089f844 MOV ESI,dword ptr [EBX + 0x4] */
    c->r[7] = c->r[0];  /* 0089f847 MOV EDI,EAX */
    {   /* 0089f849 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x89f84bu; recomp_jump(c, 0x89f87cu); return; }  /* 0089f84b JE 0x89f87c */
    c->eip = 0x89f84bu; recomp_jump(c, 0x89f84du); return;
}
__attribute__((noinline)) void fn_0089f84d(X86 *RECOMP_CTX c) {
    {   /* 0089f84d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f84fu; recomp_jump(c, 0x89f86bu); return; }  /* 0089f84f JE 0x89f86b */
    c->eip = 0x89f84fu; recomp_jump(c, 0x89f851u); return;
}
__attribute__((noinline)) void fn_0089f851(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0089f851 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0089f854 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f855 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x89f85bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f855u; recomp_jump(c, 0x89f85bu); return;
}
__attribute__((noinline)) void fn_0089f85b(X86 *RECOMP_CTX c) {
    {   /* 0089f85b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f85du; recomp_jump(c, 0x89f86bu); return; }  /* 0089f85d JNE 0x89f86b */
    c->eip = 0x89f85du; recomp_jump(c, 0x89f85fu); return;
}
__attribute__((noinline)) void fn_0089f85f(X86 *RECOMP_CTX c) {
    {   /* 0089f85f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f861u; recomp_jump(c, 0x89f86bu); return; }  /* 0089f861 JE 0x89f86b */
    c->eip = 0x89f861u; recomp_jump(c, 0x89f863u); return;
}
__attribute__((noinline)) void fn_0089f863(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0089f863 MOV EDX,dword ptr [ESI] */
    {   /* 0089f865 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089f867 MOV ECX,ESI */
    {   /* 0089f869 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x89f86bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f869u; recomp_jump(c, 0x89f86bu); return;
}
__attribute__((noinline)) void fn_0089f86b(X86 *RECOMP_CTX c) {
    {   /* 0089f86b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[7]));  /* 0089f86d MOV dword ptr [EBX + 0x4],EDI */
    if (c->eflags_zf) { c->eip = 0x89f870u; recomp_jump(c, 0x89f87cu); return; }  /* 0089f870 JE 0x89f87c */
    c->eip = 0x89f870u; recomp_jump(c, 0x89f872u); return;
}
__attribute__((noinline)) void fn_0089f872(X86 *RECOMP_CTX c) {
    {   /* 0089f872 ADD EDI,0x4 */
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
    {   /* 0089f875 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f876 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x89f87cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f876u; recomp_jump(c, 0x89f87cu); return;
}
__attribute__((noinline)) void fn_0089f87c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x24u));  /* 0089f87c MOV EAX,dword ptr [EBP + 0x24] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0089f87f MOV ECX,dword ptr [EAX + 0x4] */
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0089f882 MOV EBX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(c->r[3]);  /* 0089f886 MOV EDX,dword ptr [EBX] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 0089f888 MOV dword ptr [ESP + 0x60],ECX */
    {   /* 0089f88c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0089f88e MOV ECX,EBX */
    {   /* 0089f890 CALL dword ptr [EDX + 0x8c] */
        uint32_t t_ = rd32((c->r[2] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x89f896u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f890u; recomp_jump(c, 0x89f896u); return;
}
__attribute__((noinline)) void fn_0089f896(X86 *RECOMP_CTX c) {
    {   /* 0089f896 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f898u; recomp_jump(c, 0x89f8aau); return; }  /* 0089f898 JE 0x89f8aa */
    c->eip = 0x89f898u; recomp_jump(c, 0x89f89au); return;
}
__attribute__((noinline)) void fn_0089f89a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0089f89a MOV EAX,dword ptr [EBX] */
    {   /* 0089f89c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0089f89e MOV ECX,EBX */
    {   /* 0089f8a0 CALL dword ptr [EAX + 0x8c] */
        uint32_t t_ = rd32((c->r[0] + 0x8cu));
        c->r[4] -= 4; wr32(c->r[4], 0x89f8a6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f8a0u; recomp_jump(c, 0x89f8a6u); return;
}
__attribute__((noinline)) void fn_0089f8a6(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0089f8a6 MOV EDI,EAX */
    c->eip = 0x89f8a8u; recomp_jump(c, 0x89f8b0u); return;  /* 0089f8a8 JMP 0x89f8b0 */
}
__attribute__((noinline)) void fn_0089f8aa(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xb4f3d8u);  /* 0089f8aa MOV EDI,dword ptr [0xb4f3d8] */
    c->eip = 0x89f8aau; recomp_jump(c, 0x89f8b0u); return;
}
__attribute__((noinline)) void fn_0089f8b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 0089f8b0 MOV ECX,dword ptr [ESP + 0x60] */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0089f8b4 MOV ESI,dword ptr [ECX + 0x4] */
    {   /* 0089f8b7 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x89f8b9u; recomp_jump(c, 0x89f8eeu); return; }  /* 0089f8b9 JE 0x89f8ee */
    c->eip = 0x89f8b9u; recomp_jump(c, 0x89f8bbu); return;
}
__attribute__((noinline)) void fn_0089f8bb(X86 *RECOMP_CTX c) {
    {   /* 0089f8bb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f8bdu; recomp_jump(c, 0x89f8d9u); return; }  /* 0089f8bd JE 0x89f8d9 */
    c->eip = 0x89f8bdu; recomp_jump(c, 0x89f8bfu); return;
}
__attribute__((noinline)) void fn_0089f8bf(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0089f8bf LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0089f8c2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f8c3 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x89f8c9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f8c3u; recomp_jump(c, 0x89f8c9u); return;
}
__attribute__((noinline)) void fn_0089f8c9(X86 *RECOMP_CTX c) {
    {   /* 0089f8c9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f8cbu; recomp_jump(c, 0x89f8d9u); return; }  /* 0089f8cb JNE 0x89f8d9 */
    c->eip = 0x89f8cbu; recomp_jump(c, 0x89f8cdu); return;
}
__attribute__((noinline)) void fn_0089f8cd(X86 *RECOMP_CTX c) {
    {   /* 0089f8cd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f8cfu; recomp_jump(c, 0x89f8d9u); return; }  /* 0089f8cf JE 0x89f8d9 */
    c->eip = 0x89f8cfu; recomp_jump(c, 0x89f8d1u); return;
}
__attribute__((noinline)) void fn_0089f8d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0089f8d1 MOV EAX,dword ptr [ESI] */
    {   /* 0089f8d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089f8d5 MOV ECX,ESI */
    {   /* 0089f8d7 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x89f8d9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f8d7u; recomp_jump(c, 0x89f8d9u); return;
}
__attribute__((noinline)) void fn_0089f8d9(X86 *RECOMP_CTX c) {
    {   /* 0089f8d9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 0089f8db MOV ECX,dword ptr [ESP + 0x60] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[7]));  /* 0089f8df MOV dword ptr [ECX + 0x4],EDI */
    if (c->eflags_zf) { c->eip = 0x89f8e2u; recomp_jump(c, 0x89f8eeu); return; }  /* 0089f8e2 JE 0x89f8ee */
    c->eip = 0x89f8e2u; recomp_jump(c, 0x89f8e4u); return;
}
__attribute__((noinline)) void fn_0089f8e4(X86 *RECOMP_CTX c) {
    {   /* 0089f8e4 ADD EDI,0x4 */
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
    {   /* 0089f8e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089f8e8 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x89f8eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89f8e8u; recomp_jump(c, 0x89f8eeu); return;
}
__attribute__((noinline)) void fn_0089f8ee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xacf820u);  /* 0089f8ee MOV EDX,dword ptr [0xacf820] */
    c->r[1] = rd32(0xacf828u);  /* 0089f8f4 MOV ECX,dword ptr [0xacf828] */
    c->r[0] = rd32(0xacf824u);  /* 0089f8fa MOV EAX,dword ptr [0xacf824] */
    wr32(0xb52fc8u, (uint32_t)(c->r[2]));  /* 0089f8ff MOV dword ptr [0xb52fc8],EDX */
    c->r[2] = rd32(0xacf82cu);  /* 0089f905 MOV EDX,dword ptr [0xacf82c] */
    wr32(0xb52fd0u, (uint32_t)(c->r[1]));  /* 0089f90b MOV dword ptr [0xb52fd0],ECX */
    c->r[1] = c->r[3];  /* 0089f911 MOV ECX,EBX */
    wr32(0xb52fccu, (uint32_t)(c->r[0]));  /* 0089f913 MOV dword ptr [0xb52fcc],EAX */
    wr32(0xb52fd4u, (uint32_t)(c->r[2]));  /* 0089f918 MOV dword ptr [0xb52fd4],EDX */
    {   /* 0089f91e CALL 0x87f7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89f923u);
        recomp_call(c, 0x87f7f0u);
    }
    c->eip = 0x89f91eu; recomp_jump(c, 0x89f923u); return;
}
__attribute__((noinline)) void fn_0089f923(X86 *RECOMP_CTX c) {
    {   /* 0089f923 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x89f926u; recomp_jump(c, 0x89f9eeu); return; }  /* 0089f926 JBE 0x89f9ee */
    c->eip = 0x89f926u; recomp_jump(c, 0x89f92cu); return;
}
__attribute__((noinline)) void fn_0089f92c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f174u);  /* 0089f92c MOV EAX,dword ptr [0xb4f174] */
    {   /* 0089f931 CMP EAX,0x14e */
        uint32_t a_ = c->r[0], b_ = 0x14eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x89f936u; recomp_jump(c, 0x89f9eeu); return; }  /* 0089f936 JL 0x89f9ee */
    c->eip = 0x89f936u; recomp_jump(c, 0x89f93cu); return;
}
__attribute__((noinline)) void fn_0089f93c(X86 *RECOMP_CTX c) {
    {   /* 0089f93c CMP EAX,0x151 */
        uint32_t a_ = c->r[0], b_ = 0x151u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89f941u; recomp_jump(c, 0x89f9eeu); return; }  /* 0089f941 JG 0x89f9ee */
    c->eip = 0x89f941u; recomp_jump(c, 0x89f947u); return;
}
__attribute__((noinline)) void fn_0089f947(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f1a8u);  /* 0089f947 MOV ESI,dword ptr [0xb4f1a8] */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0089f94d MOV EAX,dword ptr [ESI + 0xc] */
    c->r[7] = rd32(c->r[0]);  /* 0089f950 MOV EDI,dword ptr [EAX] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0xf4u))) & 0xffu);  /* 0089f952 MOV AL,byte ptr [EDI + 0xf4] */
    {   /* 0089f958 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f95au; recomp_jump(c, 0x89f966u); return; }  /* 0089f95a JE 0x89f966 */
    c->eip = 0x89f95au; recomp_jump(c, 0x89f95cu); return;
}
__attribute__((noinline)) void fn_0089f95c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x114u));  /* 0089f95c MOV ECX,dword ptr [EDI + 0x114] */
    {   /* 0089f962 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f964u; recomp_jump(c, 0x89f970u); return; }  /* 0089f964 JNE 0x89f970 */
    c->eip = 0x89f964u; recomp_jump(c, 0x89f966u); return;
}
__attribute__((noinline)) void fn_0089f966(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x120u))) & 0xffu);  /* 0089f966 MOV CL,byte ptr [EDI + 0x120] */
    {   /* 0089f96c TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f96eu; recomp_jump(c, 0x89f9eeu); return; }  /* 0089f96e JE 0x89f9ee */
    c->eip = 0x89f96eu; recomp_jump(c, 0x89f970u); return;
}
__attribute__((noinline)) void fn_0089f970(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x8u))) & 0xffu);  /* 0089f970 MOV CL,byte ptr [ESI + 0x8] */
    {   /* 0089f973 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x89f975u; recomp_jump(c, 0x89f9eeu); return; }  /* 0089f975 JBE 0x89f9ee */
    c->eip = 0x89f975u; recomp_jump(c, 0x89f977u); return;
}
__attribute__((noinline)) void fn_0089f977(X86 *RECOMP_CTX c) {
    {   /* 0089f977 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f979u; recomp_jump(c, 0x89f9bfu); return; }  /* 0089f979 JE 0x89f9bf */
    c->eip = 0x89f979u; recomp_jump(c, 0x89f97bu); return;
}
__attribute__((noinline)) void fn_0089f97b(X86 *RECOMP_CTX c) {
    {   /* 0089f97b CALL 0x4053f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89f980u);
        recomp_call(c, 0x4053f0u);
    }
    c->eip = 0x89f97bu; recomp_jump(c, 0x89f980u); return;
}
__attribute__((noinline)) void fn_0089f980(X86 *RECOMP_CTX c) {
    {   /* 0089f980 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89f982u; recomp_jump(c, 0x89f9bfu); return; }  /* 0089f982 JE 0x89f9bf */
    c->eip = 0x89f982u; recomp_jump(c, 0x89f984u); return;
}
__attribute__((noinline)) void fn_0089f984(X86 *RECOMP_CTX c) {
    wr32(0xb52fccu, (uint32_t)(0x3f800000u));  /* 0089f984 MOV dword ptr [0xb52fcc],0x3f800000 */
    c->r[1] = rd32((c->r[5] + 0x24u));  /* 0089f98e MOV ECX,dword ptr [EBP + 0x24] */
    c->r[6] = rd32((c->r[1] + 0x8u));  /* 0089f991 MOV ESI,dword ptr [ECX + 0x8] */
    c->r[1] = rd32((c->r[7] + 0x114u));  /* 0089f994 MOV ECX,dword ptr [EDI + 0x114] */
    {   /* 0089f99a CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89f99fu);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x89f99au; recomp_jump(c, 0x89f99fu); return;
}
__attribute__((noinline)) void fn_0089f99f(X86 *RECOMP_CTX c) {
    {   /* 0089f99f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089f9a0 MOV ECX,ESI */
    {   /* 0089f9a2 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89f9a7u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x89f9a2u; recomp_jump(c, 0x89f9a7u); return;
}
__attribute__((noinline)) void fn_0089f9a7(X86 *RECOMP_CTX c) {
    {   /* 0089f9a7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089f9a9 MOV ECX,ESI */
    {   /* 0089f9ab CALL 0x6d63d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89f9b0u);
        recomp_call(c, 0x6d63d0u);
    }
    c->eip = 0x89f9abu; recomp_jump(c, 0x89f9b0u); return;
}
__attribute__((noinline)) void fn_0089f9b0(X86 *RECOMP_CTX c) {
    {   /* 0089f9b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089f9b2 MOV ECX,ESI */
    {   /* 0089f9b4 CALL 0x6d6370 */
        c->r[4] -= 4; wr32(c->r[4], 0x89f9b9u);
        recomp_call(c, 0x6d6370u);
    }
    c->eip = 0x89f9b4u; recomp_jump(c, 0x89f9b9u); return;
}
__attribute__((noinline)) void fn_0089f9b9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xb4f1a8u);  /* 0089f9b9 MOV ESI,dword ptr [0xb4f1a8] */
    c->eip = 0x89f9b9u; recomp_jump(c, 0x89f9bfu); return;
}
__attribute__((noinline)) void fn_0089f9bf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0089f9bf MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x120u))) & 0xffu);  /* 0089f9c2 MOV AL,byte ptr [EDI + 0x120] */
    {   /* 0089f9c8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[2]);  /* 0089f9ca MOV ECX,dword ptr [EDX] */
    fpush(c, (double)rdf32((c->r[1] + 0x128u)));  /* 0089f9cc FLD float ptr [ECX + 0x128] */
    wr32(0xb52fd4u, (uint32_t)(0x0u));  /* 0089f9d2 MOV dword ptr [0xb52fd4],0x0 */
    if (!c->eflags_zf) { c->eip = 0x89f9dcu; recomp_jump(c, 0x89f9e8u); return; }  /* 0089f9dc JNE 0x89f9e8 */
    c->eip = 0x89f9dcu; recomp_jump(c, 0x89f9deu); return;
}
__attribute__((noinline)) void fn_0089f9de(X86 *RECOMP_CTX c) {
    wr32(0xb52fd4u, (uint32_t)(0x3f800000u));  /* 0089f9de MOV dword ptr [0xb52fd4],0x3f800000 */
    c->eip = 0x89f9deu; recomp_jump(c, 0x89f9e8u); return;
}
__attribute__((noinline)) void fn_0089f9e8(X86 *RECOMP_CTX c) {
    {   /* 0089f9e8 FSTP float ptr [0xb52fd0] */
        wrf32(0xb52fd0u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x89f9e8u; recomp_jump(c, 0x89f9eeu); return;
}
__attribute__((noinline)) void fn_0089f9ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0089f9ee MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0089f9f2 CMP ECX,0x14d */
        uint32_t a_ = c->r[1], b_ = 0x14du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89f9f8u; recomp_jump(c, 0x89fa34u); return; }  /* 0089f9f8 JNE 0x89fa34 */
    c->eip = 0x89f9f8u; recomp_jump(c, 0x89f9fau); return;
}
__attribute__((noinline)) void fn_0089f9fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 0089f9fa MOV EAX,dword ptr [ESP + 0x54] */
    fpush(c, (double)rdf32((c->r[0] + 0x110u)));  /* 0089f9fe FLD float ptr [EAX + 0x110] */
    {   /* 0089fa04 FSUB float ptr [0xae800c] */
        double v_ = (double)rdf32(0xae800cu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x10cu)));  /* 0089fa0a FLD float ptr [EAX + 0x10c] */
    {   /* 0089fa10 FSUB float ptr [0xae8008] */
        double v_ = (double)rdf32(0xae8008u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x108u)));  /* 0089fa16 FLD float ptr [EAX + 0x108] */
    {   /* 0089fa1c FSUB float ptr [0xae8004] */
        double v_ = (double)rdf32(0xae8004u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0089fa22 FSTP float ptr [0xb535a0] */
        wrf32(0xb535a0u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0089fa28 FSTP float ptr [0xb535a4] */
        wrf32(0xb535a4u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0089fa2e FSTP float ptr [0xb535a8] */
        wrf32(0xb535a8u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x89fa2eu; recomp_jump(c, 0x89fa34u); return;
}
__attribute__((noinline)) void fn_0089fa34(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0089fa34 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0089fa38 TEST dword ptr [EDX + 0x180],0x80000 */
        uint32_t r_ = (rd32((c->r[2] + 0x180u)) & 0x80000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x89fa42u; recomp_jump(c, 0x89fa92u); return; }  /* 0089fa42 JBE 0x89fa92 */
    c->eip = 0x89fa42u; recomp_jump(c, 0x89fa44u); return;
}
__attribute__((noinline)) void fn_0089fa44(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x30u));  /* 0089fa44 MOV EAX,dword ptr [EBP + 0x30] */
    {   /* 0089fa47 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x3f800000u));  /* 0089fa49 MOV dword ptr [ESP + 0x54],0x3f800000 */
    if (!c->eflags_zf) { c->eip = 0x89fa51u; recomp_jump(c, 0x89fa5bu); return; }  /* 0089fa51 JNE 0x89fa5b */
    c->eip = 0x89fa51u; recomp_jump(c, 0x89fa53u); return;
}
__attribute__((noinline)) void fn_0089fa53(X86 *RECOMP_CTX c) {
    {   /* 0089fa53 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fa58u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x89fa53u; recomp_jump(c, 0x89fa58u); return;
}
__attribute__((noinline)) void fn_0089fa58(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0089fa58 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x89fa58u; recomp_jump(c, 0x89fa5bu); return;
}
__attribute__((noinline)) void fn_0089fa5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 0089fa5b MOV EAX,dword ptr [ESP + 0x54] */
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 0089fa5f MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 0089fa62 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fa64 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fa65 PUSH 0xaf */
        uint32_t v_ = 0xafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fa6a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fa6fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x89fa6au; recomp_jump(c, 0x89fa6fu); return;
}
__attribute__((noinline)) void fn_0089fa6f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x30u));  /* 0089fa6f MOV EAX,dword ptr [EBP + 0x30] */
    {   /* 0089fa72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x3a03126fu));  /* 0089fa74 MOV dword ptr [ESP + 0x54],0x3a03126f */
    if (!c->eflags_zf) { c->eip = 0x89fa7cu; recomp_jump(c, 0x89fa86u); return; }  /* 0089fa7c JNE 0x89fa86 */
    c->eip = 0x89fa7cu; recomp_jump(c, 0x89fa7eu); return;
}
__attribute__((noinline)) void fn_0089fa7e(X86 *RECOMP_CTX c) {
    {   /* 0089fa7e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fa83u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x89fa7eu; recomp_jump(c, 0x89fa83u); return;
}
__attribute__((noinline)) void fn_0089fa83(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0089fa83 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x89fa83u; recomp_jump(c, 0x89fa86u); return;
}
__attribute__((noinline)) void fn_0089fa86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 0089fa86 MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 0089fa8a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fa8c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x89fa8du; recomp_jump(c, 0x89fb45u); return;  /* 0089fa8d JMP 0x89fb45 */
}
__attribute__((noinline)) void fn_0089fa92(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f240u);  /* 0089fa92 MOV EAX,dword ptr [0xb4f240] */
    {   /* 0089fa97 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x89fa9au; recomp_jump(c, 0x89faa1u); return; }  /* 0089fa9a JE 0x89faa1 */
    c->eip = 0x89fa9au; recomp_jump(c, 0x89fa9cu); return;
}
__attribute__((noinline)) void fn_0089fa9c(X86 *RECOMP_CTX c) {
    {   /* 0089fa9c CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89fa9fu; recomp_jump(c, 0x89fafcu); return; }  /* 0089fa9f JNE 0x89fafc */
    c->eip = 0x89fa9fu; recomp_jump(c, 0x89faa1u); return;
}
__attribute__((noinline)) void fn_0089faa1(X86 *RECOMP_CTX c) {
    {   /* 0089faa1 CMP ECX,0x14e */
        uint32_t a_ = c->r[1], b_ = 0x14eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x89faa7u; recomp_jump(c, 0x89fafcu); return; }  /* 0089faa7 JL 0x89fafc */
    c->eip = 0x89faa7u; recomp_jump(c, 0x89faa9u); return;
}
__attribute__((noinline)) void fn_0089faa9(X86 *RECOMP_CTX c) {
    {   /* 0089faa9 CMP ECX,0x151 */
        uint32_t a_ = c->r[1], b_ = 0x151u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x89faafu; recomp_jump(c, 0x89fafcu); return; }  /* 0089faaf JG 0x89fafc */
    c->eip = 0x89faafu; recomp_jump(c, 0x89fab1u); return;
}
__attribute__((noinline)) void fn_0089fab1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x30u));  /* 0089fab1 MOV EAX,dword ptr [EBP + 0x30] */
    {   /* 0089fab4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 0089fab6 MOV dword ptr [ESP + 0x54],0x0 */
    if (!c->eflags_zf) { c->eip = 0x89fabeu; recomp_jump(c, 0x89fac8u); return; }  /* 0089fabe JNE 0x89fac8 */
    c->eip = 0x89fabeu; recomp_jump(c, 0x89fac0u); return;
}
__attribute__((noinline)) void fn_0089fac0(X86 *RECOMP_CTX c) {
    {   /* 0089fac0 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fac5u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x89fac0u; recomp_jump(c, 0x89fac5u); return;
}
__attribute__((noinline)) void fn_0089fac5(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0089fac5 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x89fac5u; recomp_jump(c, 0x89fac8u); return;
}
__attribute__((noinline)) void fn_0089fac8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x54u));  /* 0089fac8 MOV EDX,dword ptr [ESP + 0x54] */
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 0089facc MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 0089facf PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fad1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fad2 PUSH 0xaf */
        uint32_t v_ = 0xafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fad7 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fadcu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x89fad7u; recomp_jump(c, 0x89fadcu); return;
}
__attribute__((noinline)) void fn_0089fadc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x30u));  /* 0089fadc MOV EAX,dword ptr [EBP + 0x30] */
    {   /* 0089fadf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0xb8d1b717u));  /* 0089fae1 MOV dword ptr [ESP + 0x54],0xb8d1b717 */
    if (!c->eflags_zf) { c->eip = 0x89fae9u; recomp_jump(c, 0x89faf3u); return; }  /* 0089fae9 JNE 0x89faf3 */
    c->eip = 0x89fae9u; recomp_jump(c, 0x89faebu); return;
}
__attribute__((noinline)) void fn_0089faeb(X86 *RECOMP_CTX c) {
    {   /* 0089faeb CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x89faf0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x89faebu; recomp_jump(c, 0x89faf0u); return;
}
__attribute__((noinline)) void fn_0089faf0(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0089faf0 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x89faf0u; recomp_jump(c, 0x89faf3u); return;
}
__attribute__((noinline)) void fn_0089faf3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 0089faf3 MOV EAX,dword ptr [ESP + 0x54] */
    {   /* 0089faf7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089faf9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x89fafau; recomp_jump(c, 0x89fb45u); return;  /* 0089fafa JMP 0x89fb45 */
}
__attribute__((noinline)) void fn_0089fafc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x30u));  /* 0089fafc MOV EAX,dword ptr [EBP + 0x30] */
    {   /* 0089faff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 0089fb01 MOV dword ptr [ESP + 0x54],0x0 */
    if (!c->eflags_zf) { c->eip = 0x89fb09u; recomp_jump(c, 0x89fb13u); return; }  /* 0089fb09 JNE 0x89fb13 */
    c->eip = 0x89fb09u; recomp_jump(c, 0x89fb0bu); return;
}
__attribute__((noinline)) void fn_0089fb0b(X86 *RECOMP_CTX c) {
    {   /* 0089fb0b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fb10u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x89fb0bu; recomp_jump(c, 0x89fb10u); return;
}
__attribute__((noinline)) void fn_0089fb10(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0089fb10 MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x89fb10u; recomp_jump(c, 0x89fb13u); return;
}
__attribute__((noinline)) void fn_0089fb13(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 0089fb13 MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 0089fb17 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fb19 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 0089fb1a MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 0089fb1d PUSH 0xaf */
        uint32_t v_ = 0xafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fb22 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fb27u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x89fb22u; recomp_jump(c, 0x89fb27u); return;
}
__attribute__((noinline)) void fn_0089fb27(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x30u));  /* 0089fb27 MOV EAX,dword ptr [EBP + 0x30] */
    {   /* 0089fb2a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 0089fb2c MOV dword ptr [ESP + 0x54],0x0 */
    if (!c->eflags_zf) { c->eip = 0x89fb34u; recomp_jump(c, 0x89fb3eu); return; }  /* 0089fb34 JNE 0x89fb3e */
    c->eip = 0x89fb34u; recomp_jump(c, 0x89fb36u); return;
}
__attribute__((noinline)) void fn_0089fb36(X86 *RECOMP_CTX c) {
    {   /* 0089fb36 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fb3bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x89fb36u; recomp_jump(c, 0x89fb3bu); return;
}
__attribute__((noinline)) void fn_0089fb3b(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x30u), (uint32_t)(c->r[0]));  /* 0089fb3b MOV dword ptr [EBP + 0x30],EAX */
    c->eip = 0x89fb3bu; recomp_jump(c, 0x89fb3eu); return;
}
__attribute__((noinline)) void fn_0089fb3e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x54u));  /* 0089fb3e MOV EDX,dword ptr [ESP + 0x54] */
    {   /* 0089fb42 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fb44 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x89fb44u; recomp_jump(c, 0x89fb45u); return;
}
__attribute__((noinline)) void fn_0089fb45(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x30u));  /* 0089fb45 MOV ECX,dword ptr [EBP + 0x30] */
    {   /* 0089fb48 PUSH 0xc3 */
        uint32_t v_ = 0xc3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fb4d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fb52u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x89fb4du; recomp_jump(c, 0x89fb52u); return;
}
__attribute__((noinline)) void fn_0089fb52(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x60u));  /* 0089fb52 MOV EDI,dword ptr [EBP + 0x60] */
    {   /* 0089fb55 INC EDI */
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
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[5]));  /* 0089fb56 MOV dword ptr [ESP + 0x54],EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[7]));  /* 0089fb5a MOV dword ptr [EBP + 0x60],EDI */
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0089fb5d MOV ESI,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0089fb61 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[0] = (c->r[4] + 0x54u);  /* 0089fb64 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 0089fb68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fb69 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x40u);  /* 0089fb6a LEA ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[4] + 0x54u), (uint32_t)(0x0u));  /* 0089fb6d MOV dword ptr [ESP + 0x54],0x0 */
    {   /* 0089fb75 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fb7au);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x89fb75u; recomp_jump(c, 0x89fb7au); return;
}
__attribute__((noinline)) void fn_0089fb7a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x60u));  /* 0089fb7a MOV EAX,dword ptr [EBP + 0x60] */
    {   /* 0089fb7d DEC EAX */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 0089fb7e MOV dword ptr [ESP + 0x4c],0xffffffff */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[0]));  /* 0089fb86 MOV dword ptr [EBP + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x89fb89u; recomp_jump(c, 0x89fb92u); return; }  /* 0089fb89 JNE 0x89fb92 */
    c->eip = 0x89fb89u; recomp_jump(c, 0x89fb8bu); return;
}
__attribute__((noinline)) void fn_0089fb8b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0089fb8b MOV ECX,EBP */
    {   /* 0089fb8d CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fb92u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x89fb8du; recomp_jump(c, 0x89fb92u); return;
}
__attribute__((noinline)) void fn_0089fb92(X86 *RECOMP_CTX c) {
    {   /* 0089fb92 INC dword ptr [ESI + 0x38] */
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
    c->eip = 0x89fb92u; recomp_jump(c, 0x89fb95u); return;
}
__attribute__((noinline)) void fn_0089fb95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0089fb95 MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 0089fb99 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0089fb9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0089fb9b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0089fb9c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089fb9e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0089fb9f MOV dword ptr FS:[0x0],ECX */
    {   /* 0089fba6 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0089fba9 RET 0x1c */
}
__attribute__((noinline)) void fn_0089fbb0(X86 *RECOMP_CTX c) {
    {   /* 0089fbb0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fbb2 PUSH 0x9909c8 */
        uint32_t v_ = 0x9909c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0089fbb7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0089fbbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0089fbbe MOV dword ptr FS:[0x0],ESP */
    {   /* 0089fbc5 SUB ESP,0x8 */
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
    {   /* 0089fbc8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fbc9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0089fbca MOV EBP,ECX */
    {   /* 0089fbcc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fbcd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0089fbce MOV dword ptr [ESP + 0x14],EBP */
    wr32(c->r[5], (uint32_t)(0xa5c8c8u));  /* 0089fbd2 MOV dword ptr [EBP],0xa5c8c8 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x2u));  /* 0089fbd9 MOV dword ptr [ESP + 0x20],0x2 */
    c->r[7] = (c->r[5] + 0x90u);  /* 0089fbe1 LEA EDI,dword ptr [EBP + 0x90] */
    c->r[3] = 0x3u;  /* 0089fbe7 MOV EBX,0x3 */
    c->r[4] = c->r[4];  /* 0089fbec LEA ESP,dword ptr [ESP] */
    c->eip = 0x89fbecu; recomp_jump(c, 0x89fbf0u); return;
}
__attribute__((noinline)) void fn_0089fbf0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0089fbf0 MOV ESI,dword ptr [EDI] */
    {   /* 0089fbf2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89fbf4u; recomp_jump(c, 0x89fc16u); return; }  /* 0089fbf4 JE 0x89fc16 */
    c->eip = 0x89fbf4u; recomp_jump(c, 0x89fbf6u); return;
}
__attribute__((noinline)) void fn_0089fbf6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0089fbf6 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0089fbf9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fbfa CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x89fc00u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fbfau; recomp_jump(c, 0x89fc00u); return;
}
__attribute__((noinline)) void fn_0089fc00(X86 *RECOMP_CTX c) {
    {   /* 0089fc00 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89fc02u; recomp_jump(c, 0x89fc10u); return; }  /* 0089fc02 JNE 0x89fc10 */
    c->eip = 0x89fc02u; recomp_jump(c, 0x89fc04u); return;
}
__attribute__((noinline)) void fn_0089fc04(X86 *RECOMP_CTX c) {
    {   /* 0089fc04 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89fc06u; recomp_jump(c, 0x89fc10u); return; }  /* 0089fc06 JE 0x89fc10 */
    c->eip = 0x89fc06u; recomp_jump(c, 0x89fc08u); return;
}
__attribute__((noinline)) void fn_0089fc08(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0089fc08 MOV EDX,dword ptr [ESI] */
    {   /* 0089fc0a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089fc0c MOV ECX,ESI */
    {   /* 0089fc0e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x89fc10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fc0eu; recomp_jump(c, 0x89fc10u); return;
}
__attribute__((noinline)) void fn_0089fc10(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0089fc10 MOV dword ptr [EDI],0x0 */
    c->eip = 0x89fc10u; recomp_jump(c, 0x89fc16u); return;
}
__attribute__((noinline)) void fn_0089fc16(X86 *RECOMP_CTX c) {
    {   /* 0089fc16 ADD EDI,0x4 */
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
    {   /* 0089fc19 DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x89fc1au; recomp_jump(c, 0x89fbf0u); return; }  /* 0089fc1a JNE 0x89fbf0 */
    c->eip = 0x89fc1au; recomp_jump(c, 0x89fc1cu); return;
}
__attribute__((noinline)) void fn_0089fc1c(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[5] + 0x98u);  /* 0089fc1c LEA EBX,dword ptr [EBP + 0x98] */
    c->r[7] = c->r[3];  /* 0089fc22 MOV EDI,EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3u));  /* 0089fc24 MOV dword ptr [ESP + 0x10],0x3 */
    c->r[4] = c->r[4];  /* 0089fc2c LEA ESP,dword ptr [ESP] */
    c->eip = 0x89fc2cu; recomp_jump(c, 0x89fc30u); return;
}
__attribute__((noinline)) void fn_0089fc30(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0089fc30 MOV ESI,dword ptr [EDI] */
    {   /* 0089fc32 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89fc34u; recomp_jump(c, 0x89fc56u); return; }  /* 0089fc34 JE 0x89fc56 */
    c->eip = 0x89fc34u; recomp_jump(c, 0x89fc36u); return;
}
__attribute__((noinline)) void fn_0089fc36(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0089fc36 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0089fc39 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fc3a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x89fc40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fc3au; recomp_jump(c, 0x89fc40u); return;
}
__attribute__((noinline)) void fn_0089fc40(X86 *RECOMP_CTX c) {
    {   /* 0089fc40 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89fc42u; recomp_jump(c, 0x89fc50u); return; }  /* 0089fc42 JNE 0x89fc50 */
    c->eip = 0x89fc42u; recomp_jump(c, 0x89fc44u); return;
}
__attribute__((noinline)) void fn_0089fc44(X86 *RECOMP_CTX c) {
    {   /* 0089fc44 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89fc46u; recomp_jump(c, 0x89fc50u); return; }  /* 0089fc46 JE 0x89fc50 */
    c->eip = 0x89fc46u; recomp_jump(c, 0x89fc48u); return;
}
__attribute__((noinline)) void fn_0089fc48(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0089fc48 MOV EDX,dword ptr [ESI] */
    {   /* 0089fc4a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089fc4c MOV ECX,ESI */
    {   /* 0089fc4e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x89fc50u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fc4eu; recomp_jump(c, 0x89fc50u); return;
}
__attribute__((noinline)) void fn_0089fc50(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0089fc50 MOV dword ptr [EDI],0x0 */
    c->eip = 0x89fc50u; recomp_jump(c, 0x89fc56u); return;
}
__attribute__((noinline)) void fn_0089fc56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0089fc56 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0089fc5a ADD EDI,0x4 */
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
    {   /* 0089fc5d DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0089fc5e MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x89fc62u; recomp_jump(c, 0x89fc30u); return; }  /* 0089fc62 JNE 0x89fc30 */
    c->eip = 0x89fc62u; recomp_jump(c, 0x89fc64u); return;
}
__attribute__((noinline)) void fn_0089fc64(X86 *RECOMP_CTX c) {
    {   /* 0089fc64 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fc69 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fc6b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fc6d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)(0x1u));  /* 0089fc6e MOV byte ptr [ESP + 0x30],0x1 */
    {   /* 0089fc73 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x89fc78u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x89fc73u; recomp_jump(c, 0x89fc78u); return;
}
__attribute__((noinline)) void fn_0089fc78(X86 *RECOMP_CTX c) {
    {   /* 0089fc78 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fc7d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fc7f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0x90u);  /* 0089fc81 LEA EAX,dword ptr [EBP + 0x90] */
    {   /* 0089fc87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x30u), (uint8_t)(0x0u));  /* 0089fc88 MOV byte ptr [ESP + 0x30],0x0 */
    {   /* 0089fc8d CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x89fc92u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x89fc8du; recomp_jump(c, 0x89fc92u); return;
}
__attribute__((noinline)) void fn_0089fc92(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0089fc92 MOV ECX,EBP */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0089fc94 MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 0089fc9c CALL 0x8bc510 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fca1u);
        recomp_call(c, 0x8bc510u);
    }
    c->eip = 0x89fc9cu; recomp_jump(c, 0x89fca1u); return;
}
__attribute__((noinline)) void fn_0089fca1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0089fca1 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0089fca5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0089fca6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0089fca7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0089fca8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0089fca9 MOV dword ptr FS:[0x0],ECX */
    {   /* 0089fcb0 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0089fcb3 RET */
}
__attribute__((noinline)) void fn_0089fcc0(X86 *RECOMP_CTX c) {
    {   /* 0089fcc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fcc2 PUSH 0x990966 */
        uint32_t v_ = 0x990966u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0089fcc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0089fccd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0089fcce MOV dword ptr FS:[0x0],ESP */
    {   /* 0089fcd5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fcd6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fcd7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0089fcd8 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0089fcda MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0089fcdd XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089fcdf CMP EAX,EBX */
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
    {   /* 0089fce1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x89fce2u; recomp_jump(c, 0x89fdc3u); return; }  /* 0089fce2 JNE 0x89fdc3 */
    c->eip = 0x89fce2u; recomp_jump(c, 0x89fce8u); return;
}
__attribute__((noinline)) void fn_0089fce8(X86 *RECOMP_CTX c) {
    {   /* 0089fce8 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fcea CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fcefu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x89fceau; recomp_jump(c, 0x89fcefu); return;
}
__attribute__((noinline)) void fn_0089fcef(X86 *RECOMP_CTX c) {
    {   /* 0089fcef ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0089fcf2 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0089fcf6 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0089fcf8 MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x89fcfcu; recomp_jump(c, 0x89fd0bu); return; }  /* 0089fcfc JE 0x89fd0b */
    c->eip = 0x89fcfcu; recomp_jump(c, 0x89fcfeu); return;
}
__attribute__((noinline)) void fn_0089fcfe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0089fcfe MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0089fd01 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0089fd02 MOV ECX,EAX */
    {   /* 0089fd04 CALL 0x8b5ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fd09u);
        recomp_call(c, 0x8b5ec0u);
    }
    c->eip = 0x89fd04u; recomp_jump(c, 0x89fd09u); return;
}
__attribute__((noinline)) void fn_0089fd09(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0089fd09 MOV EBX,EAX */
    c->eip = 0x89fd09u; recomp_jump(c, 0x89fd0bu); return;
}
__attribute__((noinline)) void fn_0089fd0b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x30u));  /* 0089fd0b MOV EDI,dword ptr [ESI + 0x30] */
    {   /* 0089fd0e CMP EDI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0089fd10 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x89fd18u; recomp_jump(c, 0x89fd49u); return; }  /* 0089fd18 JE 0x89fd49 */
    c->eip = 0x89fd18u; recomp_jump(c, 0x89fd1au); return;
}
__attribute__((noinline)) void fn_0089fd1a(X86 *RECOMP_CTX c) {
    {   /* 0089fd1a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89fd1cu; recomp_jump(c, 0x89fd38u); return; }  /* 0089fd1c JE 0x89fd38 */
    c->eip = 0x89fd1cu; recomp_jump(c, 0x89fd1eu); return;
}
__attribute__((noinline)) void fn_0089fd1e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0089fd1e LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0089fd21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd22 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x89fd28u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fd22u; recomp_jump(c, 0x89fd28u); return;
}
__attribute__((noinline)) void fn_0089fd28(X86 *RECOMP_CTX c) {
    {   /* 0089fd28 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89fd2au; recomp_jump(c, 0x89fd38u); return; }  /* 0089fd2a JNE 0x89fd38 */
    c->eip = 0x89fd2au; recomp_jump(c, 0x89fd2cu); return;
}
__attribute__((noinline)) void fn_0089fd2c(X86 *RECOMP_CTX c) {
    {   /* 0089fd2c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89fd2eu; recomp_jump(c, 0x89fd38u); return; }  /* 0089fd2e JE 0x89fd38 */
    c->eip = 0x89fd2eu; recomp_jump(c, 0x89fd30u); return;
}
__attribute__((noinline)) void fn_0089fd30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0089fd30 MOV EAX,dword ptr [EDI] */
    {   /* 0089fd32 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0089fd34 MOV ECX,EDI */
    {   /* 0089fd36 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x89fd38u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fd36u; recomp_jump(c, 0x89fd38u); return;
}
__attribute__((noinline)) void fn_0089fd38(X86 *RECOMP_CTX c) {
    {   /* 0089fd38 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[3]));  /* 0089fd3a MOV dword ptr [ESI + 0x30],EBX */
    if (c->eflags_zf) { c->eip = 0x89fd3du; recomp_jump(c, 0x89fd49u); return; }  /* 0089fd3d JE 0x89fd49 */
    c->eip = 0x89fd3du; recomp_jump(c, 0x89fd3fu); return;
}
__attribute__((noinline)) void fn_0089fd3f(X86 *RECOMP_CTX c) {
    {   /* 0089fd3f ADD EBX,0x4 */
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
    {   /* 0089fd42 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd43 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x89fd49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fd43u; recomp_jump(c, 0x89fd49u); return;
}
__attribute__((noinline)) void fn_0089fd49(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0089fd49 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 0089fd4c MOV EDX,dword ptr [ECX] */
    {   /* 0089fd4e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0xa8u);  /* 0089fd50 LEA EAX,dword ptr [ESI + 0xa8] */
    {   /* 0089fd56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd57 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd59 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd5b PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd60 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd62 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd64 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd66 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd6b PUSH 0xa58720 */
        uint32_t v_ = 0xa58720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd70 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x89fd73u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fd70u; recomp_jump(c, 0x89fd73u); return;
}
__attribute__((noinline)) void fn_0089fd73(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0089fd73 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 0089fd76 MOV EDX,dword ptr [ECX] */
    {   /* 0089fd78 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd7a PUSH 0xb537d0 */
        uint32_t v_ = 0xb537d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd7f PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd81 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd83 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd88 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd8a PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd8c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd8e PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd93 PUSH 0xa5c98c */
        uint32_t v_ = 0xa5c98cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fd98 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x89fd9bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fd98u; recomp_jump(c, 0x89fd9bu); return;
}
__attribute__((noinline)) void fn_0089fd9b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0089fd9b MOV ECX,dword ptr [ESI + 0x30] */
    c->r[0] = rd32(c->r[1]);  /* 0089fd9e MOV EAX,dword ptr [ECX] */
    {   /* 0089fda0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fda2 PUSH 0xb537e0 */
        uint32_t v_ = 0xb537e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fda7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fda9 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fdab PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fdb0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fdb2 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fdb4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fdb6 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fdbb PUSH 0xa5c984 */
        uint32_t v_ = 0xa5c984u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fdc0 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x89fdc3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fdc0u; recomp_jump(c, 0x89fdc3u); return;
}
__attribute__((noinline)) void fn_0089fdc3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0089fdc3 MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0089fdc6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89fdc8u; recomp_jump(c, 0x89fe8au); return; }  /* 0089fdc8 JNE 0x89fe8a */
    c->eip = 0x89fdc8u; recomp_jump(c, 0x89fdceu); return;
}
__attribute__((noinline)) void fn_0089fdce(X86 *RECOMP_CTX c) {
    {   /* 0089fdce PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fdd0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fdd5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x89fdd0u; recomp_jump(c, 0x89fdd5u); return;
}
__attribute__((noinline)) void fn_0089fdd5(X86 *RECOMP_CTX c) {
    {   /* 0089fdd5 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0089fdd8 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0089fddc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0089fdde MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x89fde6u; recomp_jump(c, 0x89fdf7u); return; }  /* 0089fde6 JE 0x89fdf7 */
    c->eip = 0x89fde6u; recomp_jump(c, 0x89fde8u); return;
}
__attribute__((noinline)) void fn_0089fde8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0089fde8 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0089fdeb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0089fdec MOV ECX,EAX */
    {   /* 0089fdee CALL 0x8b7b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fdf3u);
        recomp_call(c, 0x8b7b30u);
    }
    c->eip = 0x89fdeeu; recomp_jump(c, 0x89fdf3u); return;
}
__attribute__((noinline)) void fn_0089fdf3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0089fdf3 MOV EBX,EAX */
    c->eip = 0x89fdf5u; recomp_jump(c, 0x89fdf9u); return;  /* 0089fdf5 JMP 0x89fdf9 */
}
__attribute__((noinline)) void fn_0089fdf7(X86 *RECOMP_CTX c) {
    {   /* 0089fdf7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x89fdf7u; recomp_jump(c, 0x89fdf9u); return;
}
__attribute__((noinline)) void fn_0089fdf9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x2cu));  /* 0089fdf9 MOV EDI,dword ptr [ESI + 0x2c] */
    {   /* 0089fdfc CMP EDI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0089fdfe MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x89fe06u; recomp_jump(c, 0x89fe37u); return; }  /* 0089fe06 JE 0x89fe37 */
    c->eip = 0x89fe06u; recomp_jump(c, 0x89fe08u); return;
}
__attribute__((noinline)) void fn_0089fe08(X86 *RECOMP_CTX c) {
    {   /* 0089fe08 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89fe0au; recomp_jump(c, 0x89fe26u); return; }  /* 0089fe0a JE 0x89fe26 */
    c->eip = 0x89fe0au; recomp_jump(c, 0x89fe0cu); return;
}
__attribute__((noinline)) void fn_0089fe0c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0089fe0c LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0089fe0f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe10 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x89fe16u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fe10u; recomp_jump(c, 0x89fe16u); return;
}
__attribute__((noinline)) void fn_0089fe16(X86 *RECOMP_CTX c) {
    {   /* 0089fe16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x89fe18u; recomp_jump(c, 0x89fe26u); return; }  /* 0089fe18 JNE 0x89fe26 */
    c->eip = 0x89fe18u; recomp_jump(c, 0x89fe1au); return;
}
__attribute__((noinline)) void fn_0089fe1a(X86 *RECOMP_CTX c) {
    {   /* 0089fe1a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89fe1cu; recomp_jump(c, 0x89fe26u); return; }  /* 0089fe1c JE 0x89fe26 */
    c->eip = 0x89fe1cu; recomp_jump(c, 0x89fe1eu); return;
}
__attribute__((noinline)) void fn_0089fe1e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0089fe1e MOV EAX,dword ptr [EDI] */
    {   /* 0089fe20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0089fe22 MOV ECX,EDI */
    {   /* 0089fe24 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x89fe26u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fe24u; recomp_jump(c, 0x89fe26u); return;
}
__attribute__((noinline)) void fn_0089fe26(X86 *RECOMP_CTX c) {
    {   /* 0089fe26 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[3]));  /* 0089fe28 MOV dword ptr [ESI + 0x2c],EBX */
    if (c->eflags_zf) { c->eip = 0x89fe2bu; recomp_jump(c, 0x89fe37u); return; }  /* 0089fe2b JE 0x89fe37 */
    c->eip = 0x89fe2bu; recomp_jump(c, 0x89fe2du); return;
}
__attribute__((noinline)) void fn_0089fe2d(X86 *RECOMP_CTX c) {
    {   /* 0089fe2d ADD EBX,0x4 */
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
    {   /* 0089fe30 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe31 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x89fe37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fe31u; recomp_jump(c, 0x89fe37u); return;
}
__attribute__((noinline)) void fn_0089fe37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0089fe37 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 0089fe3a MOV EDX,dword ptr [ECX] */
    {   /* 0089fe3c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe3e PUSH 0xad25b4 */
        uint32_t v_ = 0xad25b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe43 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe45 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe47 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe4c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe4e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe52 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe57 PUSH 0xa595c0 */
        uint32_t v_ = 0xa595c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe5c CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x89fe5fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fe5cu; recomp_jump(c, 0x89fe5fu); return;
}
__attribute__((noinline)) void fn_0089fe5f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0089fe5f MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[0] = rd32(c->r[1]);  /* 0089fe62 MOV EAX,dword ptr [ECX] */
    {   /* 0089fe64 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe66 PUSH 0xb537f8 */
        uint32_t v_ = 0xb537f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe6b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe6d PUSH 0x100 */
        uint32_t v_ = 0x100u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe72 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe77 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe79 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe7d PUSH 0x10000009 */
        uint32_t v_ = 0x10000009u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe82 PUSH 0xa595b4 */
        uint32_t v_ = 0xa595b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089fe87 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x89fe8au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fe87u; recomp_jump(c, 0x89fe8au); return;
}
__attribute__((noinline)) void fn_0089fe8a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0089fe8a MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0089fe8e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0089fe8f MOV ECX,ESI */
    {   /* 0089fe91 CALL 0x6df8a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x89fe96u);
        recomp_call(c, 0x6df8a0u);
    }
    c->eip = 0x89fe91u; recomp_jump(c, 0x89fe96u); return;
}
__attribute__((noinline)) void fn_0089fe96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0089fe96 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0089fe9a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0089fe9b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0089fe9c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0089fe9d MOV dword ptr FS:[0x0],ECX */
    {   /* 0089fea4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0089fea7 RET 0x4 */
}
__attribute__((noinline)) void fn_0089feb0(X86 *RECOMP_CTX c) {
    {   /* 0089feb0 SUB ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    {   /* 0089feb3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0089feb4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 0089feb5 MOV EBP,dword ptr [ESP + 0x28] */
    {   /* 0089feb9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0089feba MOV ESI,ECX */
    c->r[1] = rd32(0xb537f4u);  /* 0089febc MOV ECX,dword ptr [0xb537f4] */
    {   /* 0089fec2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0089fec4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x89fec5u; recomp_jump(c, 0x89ff08u); return; }  /* 0089fec5 JE 0x89ff08 */
    c->eip = 0x89fec5u; recomp_jump(c, 0x89fec7u); return;
}
__attribute__((noinline)) void fn_0089fec7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0089fec7 MOV EAX,dword ptr [ECX] */
    {   /* 0089fec9 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x89feccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89fec9u; recomp_jump(c, 0x89feccu); return;
}
__attribute__((noinline)) void fn_0089fecc(X86 *RECOMP_CTX c) {
    {   /* 0089fecc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0089fece MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0089fed2 FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x89fed6u; recomp_jump(c, 0x89fedeu); return; }  /* 0089fed6 JGE 0x89fede */
    c->eip = 0x89fed6u; recomp_jump(c, 0x89fed8u); return;
}
__attribute__((noinline)) void fn_0089fed8(X86 *RECOMP_CTX c) {
    {   /* 0089fed8 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x89fed8u; recomp_jump(c, 0x89fedeu); return;
}
__attribute__((noinline)) void fn_0089fede(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb537f4u);  /* 0089fede MOV ECX,dword ptr [0xb537f4] */
    {   /* 0089fee4 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[1]);  /* 0089fee8 MOV EDX,dword ptr [ECX] */
    {   /* 0089feea CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x89feedu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89feeau; recomp_jump(c, 0x89feedu); return;
}
__attribute__((noinline)) void fn_0089feed(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0089feed MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0089fef1 FILD dword ptr [ESP + 0x14] */
    c->eip = 0x89fef1u; recomp_jump(c, 0x89fef5u); return;
}
__attribute__((noinline)) void fn_0089fef5(X86 *RECOMP_CTX c) {
    {   /* 0089fef5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x89fef7u; recomp_jump(c, 0x89feffu); return; }  /* 0089fef7 JGE 0x89feff */
    c->eip = 0x89fef7u; recomp_jump(c, 0x89fef9u); return;
}
__attribute__((noinline)) void fn_0089fef9(X86 *RECOMP_CTX c) {
    {   /* 0089fef9 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x89fef9u; recomp_jump(c, 0x89feffu); return;
}
__attribute__((noinline)) void fn_0089feff(X86 *RECOMP_CTX c) {
    {   /* 0089feff FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x89ff03u; recomp_jump(c, 0x89ffaau); return;  /* 0089ff03 JMP 0x89ffaa */
}
__attribute__((noinline)) void fn_0089ff08(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb537f0u);  /* 0089ff08 MOV ECX,dword ptr [0xb537f0] */
    {   /* 0089ff0e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ff10u; recomp_jump(c, 0x89ff42u); return; }  /* 0089ff10 JE 0x89ff42 */
    c->eip = 0x89ff10u; recomp_jump(c, 0x89ff12u); return;
}
__attribute__((noinline)) void fn_0089ff12(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0089ff12 MOV EAX,dword ptr [ECX] */
    {   /* 0089ff14 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x89ff17u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ff14u; recomp_jump(c, 0x89ff17u); return;
}
__attribute__((noinline)) void fn_0089ff17(X86 *RECOMP_CTX c) {
    {   /* 0089ff17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0089ff19 MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0089ff1d FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x89ff21u; recomp_jump(c, 0x89ff29u); return; }  /* 0089ff21 JGE 0x89ff29 */
    c->eip = 0x89ff21u; recomp_jump(c, 0x89ff23u); return;
}
__attribute__((noinline)) void fn_0089ff23(X86 *RECOMP_CTX c) {
    {   /* 0089ff23 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x89ff23u; recomp_jump(c, 0x89ff29u); return;
}
__attribute__((noinline)) void fn_0089ff29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb537f0u);  /* 0089ff29 MOV ECX,dword ptr [0xb537f0] */
    {   /* 0089ff2f FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[1]);  /* 0089ff33 MOV EDX,dword ptr [ECX] */
    {   /* 0089ff35 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x89ff38u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ff35u; recomp_jump(c, 0x89ff38u); return;
}
__attribute__((noinline)) void fn_0089ff38(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0089ff38 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0089ff3c FILD dword ptr [ESP + 0x14] */
    c->eip = 0x89ff40u; recomp_jump(c, 0x89fef5u); return;  /* 0089ff40 JMP 0x89fef5 */
}
__attribute__((noinline)) void fn_0089ff42(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0089ff42 MOV EAX,dword ptr [EBP] */
    {   /* 0089ff45 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ff47u; recomp_jump(c, 0x89ff9au); return; }  /* 0089ff47 JE 0x89ff9a */
    c->eip = 0x89ff47u; recomp_jump(c, 0x89ff49u); return;
}
__attribute__((noinline)) void fn_0089ff49(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0089ff49 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0089ff4c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ff4eu; recomp_jump(c, 0x89ff57u); return; }  /* 0089ff4e JE 0x89ff57 */
    c->eip = 0x89ff4eu; recomp_jump(c, 0x89ff50u); return;
}
__attribute__((noinline)) void fn_0089ff50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0089ff50 MOV EAX,dword ptr [ECX] */
    {   /* 0089ff52 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x89ff55u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ff52u; recomp_jump(c, 0x89ff55u); return;
}
__attribute__((noinline)) void fn_0089ff55(X86 *RECOMP_CTX c) {
    c->eip = 0x89ff55u; recomp_jump(c, 0x89ff59u); return;  /* 0089ff55 JMP 0x89ff59 */
}
__attribute__((noinline)) void fn_0089ff57(X86 *RECOMP_CTX c) {
    {   /* 0089ff57 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x89ff57u; recomp_jump(c, 0x89ff59u); return;
}
__attribute__((noinline)) void fn_0089ff59(X86 *RECOMP_CTX c) {
    {   /* 0089ff59 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0089ff5b MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0089ff5f FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x89ff63u; recomp_jump(c, 0x89ff6bu); return; }  /* 0089ff63 JGE 0x89ff6b */
    c->eip = 0x89ff63u; recomp_jump(c, 0x89ff65u); return;
}
__attribute__((noinline)) void fn_0089ff65(X86 *RECOMP_CTX c) {
    {   /* 0089ff65 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x89ff65u; recomp_jump(c, 0x89ff6bu); return;
}
__attribute__((noinline)) void fn_0089ff6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0089ff6b MOV EAX,dword ptr [EBP] */
    {   /* 0089ff6e FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0089ff72 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0089ff75 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ff77u; recomp_jump(c, 0x89ff8bu); return; }  /* 0089ff77 JE 0x89ff8b */
    c->eip = 0x89ff77u; recomp_jump(c, 0x89ff79u); return;
}
__attribute__((noinline)) void fn_0089ff79(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0089ff79 MOV EDX,dword ptr [ECX] */
    {   /* 0089ff7b CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x89ff7eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ff7bu; recomp_jump(c, 0x89ff7eu); return;
}
__attribute__((noinline)) void fn_0089ff7e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0089ff7e MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0089ff82 FILD dword ptr [ESP + 0x14] */
    c->eip = 0x89ff86u; recomp_jump(c, 0x89fef5u); return;  /* 0089ff86 JMP 0x89fef5 */
}
__attribute__((noinline)) void fn_0089ff8b(X86 *RECOMP_CTX c) {
    {   /* 0089ff8b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0089ff8d MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0089ff91 FILD dword ptr [ESP + 0x14] */
    c->eip = 0x89ff95u; recomp_jump(c, 0x89fef5u); return;  /* 0089ff95 JMP 0x89fef5 */
}
__attribute__((noinline)) void fn_0089ff9a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(0x42800000u));  /* 0089ff9a MOV dword ptr [ESP + 0x30],0x42800000 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x42800000u));  /* 0089ffa2 MOV dword ptr [ESP + 0x10],0x42800000 */
    c->eip = 0x89ffa2u; recomp_jump(c, 0x89ffaau); return;
}
__attribute__((noinline)) void fn_0089ffaa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f19cu)) & 0xffu);  /* 0089ffaa MOV AL,byte ptr [0xb4f19c] */
    {   /* 0089ffaf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 0089ffb1 MOV EDI,dword ptr [ESP + 0x34] */
    if (c->eflags_zf) { c->eip = 0x89ffb5u; recomp_jump(c, 0x89ffc8u); return; }  /* 0089ffb5 JE 0x89ffc8 */
    c->eip = 0x89ffb5u; recomp_jump(c, 0x89ffb7u); return;
}
__attribute__((noinline)) void fn_0089ffb7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0089ffb7 FLD float ptr [0x9eb4e0] */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0089ffbd FLD float ptr [0x9eb4e0] */
    c->eip = 0x89ffc3u; recomp_jump(c, 0x8a007cu); return;  /* 0089ffc3 JMP 0x8a007c */
}
__attribute__((noinline)) void fn_0089ffc8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0089ffc8 MOV EAX,dword ptr [EDI] */
    {   /* 0089ffca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ffccu; recomp_jump(c, 0x8a0018u); return; }  /* 0089ffcc JE 0x8a0018 */
    c->eip = 0x89ffccu; recomp_jump(c, 0x89ffceu); return;
}
__attribute__((noinline)) void fn_0089ffce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0089ffce MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0089ffd1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89ffd3u; recomp_jump(c, 0x89ffdcu); return; }  /* 0089ffd3 JE 0x89ffdc */
    c->eip = 0x89ffd3u; recomp_jump(c, 0x89ffd5u); return;
}
__attribute__((noinline)) void fn_0089ffd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0089ffd5 MOV EAX,dword ptr [ECX] */
    {   /* 0089ffd7 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x89ffdau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ffd7u; recomp_jump(c, 0x89ffdau); return;
}
__attribute__((noinline)) void fn_0089ffda(X86 *RECOMP_CTX c) {
    c->eip = 0x89ffdau; recomp_jump(c, 0x89ffdeu); return;  /* 0089ffda JMP 0x89ffde */
}
__attribute__((noinline)) void fn_0089ffdc(X86 *RECOMP_CTX c) {
    {   /* 0089ffdc XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x89ffdcu; recomp_jump(c, 0x89ffdeu); return;
}
__attribute__((noinline)) void fn_0089ffde(X86 *RECOMP_CTX c) {
    {   /* 0089ffde TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0089ffe0 MOV dword ptr [ESP + 0x34],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 0089ffe4 FILD dword ptr [ESP + 0x34] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x89ffe8u; recomp_jump(c, 0x89fff0u); return; }  /* 0089ffe8 JGE 0x89fff0 */
    c->eip = 0x89ffe8u; recomp_jump(c, 0x89ffeau); return;
}
__attribute__((noinline)) void fn_0089ffea(X86 *RECOMP_CTX c) {
    {   /* 0089ffea FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x89ffeau; recomp_jump(c, 0x89fff0u); return;
}
__attribute__((noinline)) void fn_0089fff0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0089fff0 MOV EAX,dword ptr [EDI] */
    {   /* 0089fff2 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0089fff6 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0089fff9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x89fffbu; recomp_jump(c, 0x8a000cu); return; }  /* 0089fffb JE 0x8a000c */
    c->eip = 0x89fffbu; recomp_jump(c, 0x89fffdu); return;
}
__attribute__((noinline)) void fn_0089fffd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0089fffd MOV EDX,dword ptr [ECX] */
    {   /* 0089ffff CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x8a0002u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x89ffffu; recomp_jump(c, 0x8a0002u); return;
}
bool unit_0089e9e0(X86* c, uint32_t va) {
    switch (va) {
    case 0x89e9e0: fn_0089e9e0(c); return true;
    case 0x89ea7c: fn_0089ea7c(c); return true;
    case 0x89ea80: fn_0089ea80(c); return true;
    case 0x89ea90: fn_0089ea90(c); return true;
    case 0x89ea98: fn_0089ea98(c); return true;
    case 0x89ea9f: fn_0089ea9f(c); return true;
    case 0x89eaa5: fn_0089eaa5(c); return true;
    case 0x89eaa8: fn_0089eaa8(c); return true;
    case 0x89eab0: fn_0089eab0(c); return true;
    case 0x89eadf: fn_0089eadf(c); return true;
    case 0x89eaed: fn_0089eaed(c); return true;
    case 0x89eaf7: fn_0089eaf7(c); return true;
    case 0x89eafb: fn_0089eafb(c); return true;
    case 0x89eb01: fn_0089eb01(c); return true;
    case 0x89eb0b: fn_0089eb0b(c); return true;
    case 0x89eb0f: fn_0089eb0f(c); return true;
    case 0x89eb13: fn_0089eb13(c); return true;
    case 0x89eb19: fn_0089eb19(c); return true;
    case 0x89eb1d: fn_0089eb1d(c); return true;
    case 0x89eb21: fn_0089eb21(c); return true;
    case 0x89eb29: fn_0089eb29(c); return true;
    case 0x89eb30: fn_0089eb30(c); return true;
    case 0x89eb3a: fn_0089eb3a(c); return true;
    case 0x89eb78: fn_0089eb78(c); return true;
    case 0x89eb80: fn_0089eb80(c); return true;
    case 0x89eb95: fn_0089eb95(c); return true;
    case 0x89ebab: fn_0089ebab(c); return true;
    case 0x89ebc8: fn_0089ebc8(c); return true;
    case 0x89ebd7: fn_0089ebd7(c); return true;
    case 0x89ec11: fn_0089ec11(c); return true;
    case 0x89ecaa: fn_0089ecaa(c); return true;
    case 0x89ecdd: fn_0089ecdd(c); return true;
    case 0x89ed09: fn_0089ed09(c); return true;
    case 0x89ed1b: fn_0089ed1b(c); return true;
    case 0x89ed2e: fn_0089ed2e(c); return true;
    case 0x89ed3c: fn_0089ed3c(c); return true;
    case 0x89ed46: fn_0089ed46(c); return true;
    case 0x89ed4e: fn_0089ed4e(c); return true;
    case 0x89ed56: fn_0089ed56(c); return true;
    case 0x89ed5d: fn_0089ed5d(c); return true;
    case 0x89ed62: fn_0089ed62(c); return true;
    case 0x89ed65: fn_0089ed65(c); return true;
    case 0x89ed73: fn_0089ed73(c); return true;
    case 0x89ed97: fn_0089ed97(c); return true;
    case 0x89eda8: fn_0089eda8(c); return true;
    case 0x89edaf: fn_0089edaf(c); return true;
    case 0x89edd0: fn_0089edd0(c); return true;
    case 0x89edf6: fn_0089edf6(c); return true;
    case 0x89ee00: fn_0089ee00(c); return true;
    case 0x89ee07: fn_0089ee07(c); return true;
    case 0x89ee19: fn_0089ee19(c); return true;
    case 0x89ee27: fn_0089ee27(c); return true;
    case 0x89ee2f: fn_0089ee2f(c); return true;
    case 0x89ee37: fn_0089ee37(c); return true;
    case 0x89ee3b: fn_0089ee3b(c); return true;
    case 0x89ee3f: fn_0089ee3f(c); return true;
    case 0x89ee47: fn_0089ee47(c); return true;
    case 0x89ee51: fn_0089ee51(c); return true;
    case 0x89ee64: fn_0089ee64(c); return true;
    case 0x89ee6b: fn_0089ee6b(c); return true;
    case 0x89ee6f: fn_0089ee6f(c); return true;
    case 0x89ee71: fn_0089ee71(c); return true;
    case 0x89ee81: fn_0089ee81(c); return true;
    case 0x89ee89: fn_0089ee89(c); return true;
    case 0x89ee8d: fn_0089ee8d(c); return true;
    case 0x89ee95: fn_0089ee95(c); return true;
    case 0x89ee9f: fn_0089ee9f(c); return true;
    case 0x89eea5: fn_0089eea5(c); return true;
    case 0x89eea9: fn_0089eea9(c); return true;
    case 0x89eead: fn_0089eead(c); return true;
    case 0x89eeb5: fn_0089eeb5(c); return true;
    case 0x89eebf: fn_0089eebf(c); return true;
    case 0x89eed5: fn_0089eed5(c); return true;
    case 0x89eee1: fn_0089eee1(c); return true;
    case 0x89eee5: fn_0089eee5(c); return true;
    case 0x89ef00: fn_0089ef00(c); return true;
    case 0x89ef2a: fn_0089ef2a(c); return true;
    case 0x89ef35: fn_0089ef35(c); return true;
    case 0x89ef39: fn_0089ef39(c); return true;
    case 0x89ef40: fn_0089ef40(c); return true;
    case 0x89ef48: fn_0089ef48(c); return true;
    case 0x89ef68: fn_0089ef68(c); return true;
    case 0x89ef72: fn_0089ef72(c); return true;
    case 0x89ef87: fn_0089ef87(c); return true;
    case 0x89efb2: fn_0089efb2(c); return true;
    case 0x89efc0: fn_0089efc0(c); return true;
    case 0x89efc8: fn_0089efc8(c); return true;
    case 0x89efd1: fn_0089efd1(c); return true;
    case 0x89efda: fn_0089efda(c); return true;
    case 0x89efe2: fn_0089efe2(c); return true;
    case 0x89efe8: fn_0089efe8(c); return true;
    case 0x89f004: fn_0089f004(c); return true;
    case 0x89f010: fn_0089f010(c); return true;
    case 0x89f018: fn_0089f018(c); return true;
    case 0x89f068: fn_0089f068(c); return true;
    case 0x89f079: fn_0089f079(c); return true;
    case 0x89f081: fn_0089f081(c); return true;
    case 0x89f092: fn_0089f092(c); return true;
    case 0x89f09a: fn_0089f09a(c); return true;
    case 0x89f0ab: fn_0089f0ab(c); return true;
    case 0x89f0b3: fn_0089f0b3(c); return true;
    case 0x89f0da: fn_0089f0da(c); return true;
    case 0x89f0e3: fn_0089f0e3(c); return true;
    case 0x89f0f4: fn_0089f0f4(c); return true;
    case 0x89f0fc: fn_0089f0fc(c); return true;
    case 0x89f10d: fn_0089f10d(c); return true;
    case 0x89f115: fn_0089f115(c); return true;
    case 0x89f126: fn_0089f126(c); return true;
    case 0x89f12e: fn_0089f12e(c); return true;
    case 0x89f169: fn_0089f169(c); return true;
    case 0x89f172: fn_0089f172(c); return true;
    case 0x89f17b: fn_0089f17b(c); return true;
    case 0x89f17f: fn_0089f17f(c); return true;
    case 0x89f181: fn_0089f181(c); return true;
    case 0x89f193: fn_0089f193(c); return true;
    case 0x89f19d: fn_0089f19d(c); return true;
    case 0x89f1ab: fn_0089f1ab(c); return true;
    case 0x89f1b5: fn_0089f1b5(c); return true;
    case 0x89f1c3: fn_0089f1c3(c); return true;
    case 0x89f1cd: fn_0089f1cd(c); return true;
    case 0x89f1db: fn_0089f1db(c); return true;
    case 0x89f1e5: fn_0089f1e5(c); return true;
    case 0x89f1ed: fn_0089f1ed(c); return true;
    case 0x89f1f5: fn_0089f1f5(c); return true;
    case 0x89f20b: fn_0089f20b(c); return true;
    case 0x89f215: fn_0089f215(c); return true;
    case 0x89f24f: fn_0089f24f(c); return true;
    case 0x89f25b: fn_0089f25b(c); return true;
    case 0x89f268: fn_0089f268(c); return true;
    case 0x89f26a: fn_0089f26a(c); return true;
    case 0x89f26d: fn_0089f26d(c); return true;
    case 0x89f26f: fn_0089f26f(c); return true;
    case 0x89f2c3: fn_0089f2c3(c); return true;
    case 0x89f2cd: fn_0089f2cd(c); return true;
    case 0x89f2d4: fn_0089f2d4(c); return true;
    case 0x89f2e0: fn_0089f2e0(c); return true;
    case 0x89f2f5: fn_0089f2f5(c); return true;
    case 0x89f2ff: fn_0089f2ff(c); return true;
    case 0x89f300: fn_0089f300(c); return true;
    case 0x89f315: fn_0089f315(c); return true;
    case 0x89f32e: fn_0089f32e(c); return true;
    case 0x89f336: fn_0089f336(c); return true;
    case 0x89f33e: fn_0089f33e(c); return true;
    case 0x89f374: fn_0089f374(c); return true;
    case 0x89f380: fn_0089f380(c); return true;
    case 0x89f387: fn_0089f387(c); return true;
    case 0x89f38c: fn_0089f38c(c); return true;
    case 0x89f395: fn_0089f395(c); return true;
    case 0x89f3dd: fn_0089f3dd(c); return true;
    case 0x89f40b: fn_0089f40b(c); return true;
    case 0x89f435: fn_0089f435(c); return true;
    case 0x89f440: fn_0089f440(c); return true;
    case 0x89f455: fn_0089f455(c); return true;
    case 0x89f461: fn_0089f461(c); return true;
    case 0x89f469: fn_0089f469(c); return true;
    case 0x89f471: fn_0089f471(c); return true;
    case 0x89f48a: fn_0089f48a(c); return true;
    case 0x89f4be: fn_0089f4be(c); return true;
    case 0x89f4d1: fn_0089f4d1(c); return true;
    case 0x89f4d9: fn_0089f4d9(c); return true;
    case 0x89f4e1: fn_0089f4e1(c); return true;
    case 0x89f4f7: fn_0089f4f7(c); return true;
    case 0x89f501: fn_0089f501(c); return true;
    case 0x89f509: fn_0089f509(c); return true;
    case 0x89f511: fn_0089f511(c); return true;
    case 0x89f51f: fn_0089f51f(c); return true;
    case 0x89f531: fn_0089f531(c); return true;
    case 0x89f539: fn_0089f539(c); return true;
    case 0x89f53f: fn_0089f53f(c); return true;
    case 0x89f543: fn_0089f543(c); return true;
    case 0x89f547: fn_0089f547(c); return true;
    case 0x89f54d: fn_0089f54d(c); return true;
    case 0x89f551: fn_0089f551(c); return true;
    case 0x89f555: fn_0089f555(c); return true;
    case 0x89f55d: fn_0089f55d(c); return true;
    case 0x89f564: fn_0089f564(c); return true;
    case 0x89f56e: fn_0089f56e(c); return true;
    case 0x89f57b: fn_0089f57b(c); return true;
    case 0x89f58a: fn_0089f58a(c); return true;
    case 0x89f5af: fn_0089f5af(c); return true;
    case 0x89f5c2: fn_0089f5c2(c); return true;
    case 0x89f63d: fn_0089f63d(c); return true;
    case 0x89f6da: fn_0089f6da(c); return true;
    case 0x89f74f: fn_0089f74f(c); return true;
    case 0x89f788: fn_0089f788(c); return true;
    case 0x89f790: fn_0089f790(c); return true;
    case 0x89f798: fn_0089f798(c); return true;
    case 0x89f7af: fn_0089f7af(c); return true;
    case 0x89f7c7: fn_0089f7c7(c); return true;
    case 0x89f7d9: fn_0089f7d9(c); return true;
    case 0x89f7f0: fn_0089f7f0(c); return true;
    case 0x89f7fd: fn_0089f7fd(c); return true;
    case 0x89f807: fn_0089f807(c); return true;
    case 0x89f80f: fn_0089f80f(c); return true;
    case 0x89f817: fn_0089f817(c); return true;
    case 0x89f823: fn_0089f823(c); return true;
    case 0x89f831: fn_0089f831(c); return true;
    case 0x89f844: fn_0089f844(c); return true;
    case 0x89f84d: fn_0089f84d(c); return true;
    case 0x89f851: fn_0089f851(c); return true;
    case 0x89f85b: fn_0089f85b(c); return true;
    case 0x89f85f: fn_0089f85f(c); return true;
    case 0x89f863: fn_0089f863(c); return true;
    case 0x89f86b: fn_0089f86b(c); return true;
    case 0x89f872: fn_0089f872(c); return true;
    case 0x89f87c: fn_0089f87c(c); return true;
    case 0x89f896: fn_0089f896(c); return true;
    case 0x89f89a: fn_0089f89a(c); return true;
    case 0x89f8a6: fn_0089f8a6(c); return true;
    case 0x89f8aa: fn_0089f8aa(c); return true;
    case 0x89f8b0: fn_0089f8b0(c); return true;
    case 0x89f8bb: fn_0089f8bb(c); return true;
    case 0x89f8bf: fn_0089f8bf(c); return true;
    case 0x89f8c9: fn_0089f8c9(c); return true;
    case 0x89f8cd: fn_0089f8cd(c); return true;
    case 0x89f8d1: fn_0089f8d1(c); return true;
    case 0x89f8d9: fn_0089f8d9(c); return true;
    case 0x89f8e4: fn_0089f8e4(c); return true;
    case 0x89f8ee: fn_0089f8ee(c); return true;
    case 0x89f923: fn_0089f923(c); return true;
    case 0x89f92c: fn_0089f92c(c); return true;
    case 0x89f93c: fn_0089f93c(c); return true;
    case 0x89f947: fn_0089f947(c); return true;
    case 0x89f95c: fn_0089f95c(c); return true;
    case 0x89f966: fn_0089f966(c); return true;
    case 0x89f970: fn_0089f970(c); return true;
    case 0x89f977: fn_0089f977(c); return true;
    case 0x89f97b: fn_0089f97b(c); return true;
    case 0x89f980: fn_0089f980(c); return true;
    case 0x89f984: fn_0089f984(c); return true;
    case 0x89f99f: fn_0089f99f(c); return true;
    case 0x89f9a7: fn_0089f9a7(c); return true;
    case 0x89f9b0: fn_0089f9b0(c); return true;
    case 0x89f9b9: fn_0089f9b9(c); return true;
    case 0x89f9bf: fn_0089f9bf(c); return true;
    case 0x89f9de: fn_0089f9de(c); return true;
    case 0x89f9e8: fn_0089f9e8(c); return true;
    case 0x89f9ee: fn_0089f9ee(c); return true;
    case 0x89f9fa: fn_0089f9fa(c); return true;
    case 0x89fa34: fn_0089fa34(c); return true;
    case 0x89fa44: fn_0089fa44(c); return true;
    case 0x89fa53: fn_0089fa53(c); return true;
    case 0x89fa58: fn_0089fa58(c); return true;
    case 0x89fa5b: fn_0089fa5b(c); return true;
    case 0x89fa6f: fn_0089fa6f(c); return true;
    case 0x89fa7e: fn_0089fa7e(c); return true;
    case 0x89fa83: fn_0089fa83(c); return true;
    case 0x89fa86: fn_0089fa86(c); return true;
    case 0x89fa92: fn_0089fa92(c); return true;
    case 0x89fa9c: fn_0089fa9c(c); return true;
    case 0x89faa1: fn_0089faa1(c); return true;
    case 0x89faa9: fn_0089faa9(c); return true;
    case 0x89fab1: fn_0089fab1(c); return true;
    case 0x89fac0: fn_0089fac0(c); return true;
    case 0x89fac5: fn_0089fac5(c); return true;
    case 0x89fac8: fn_0089fac8(c); return true;
    case 0x89fadc: fn_0089fadc(c); return true;
    case 0x89faeb: fn_0089faeb(c); return true;
    case 0x89faf0: fn_0089faf0(c); return true;
    case 0x89faf3: fn_0089faf3(c); return true;
    case 0x89fafc: fn_0089fafc(c); return true;
    case 0x89fb0b: fn_0089fb0b(c); return true;
    case 0x89fb10: fn_0089fb10(c); return true;
    case 0x89fb13: fn_0089fb13(c); return true;
    case 0x89fb27: fn_0089fb27(c); return true;
    case 0x89fb36: fn_0089fb36(c); return true;
    case 0x89fb3b: fn_0089fb3b(c); return true;
    case 0x89fb3e: fn_0089fb3e(c); return true;
    case 0x89fb45: fn_0089fb45(c); return true;
    case 0x89fb52: fn_0089fb52(c); return true;
    case 0x89fb7a: fn_0089fb7a(c); return true;
    case 0x89fb8b: fn_0089fb8b(c); return true;
    case 0x89fb92: fn_0089fb92(c); return true;
    case 0x89fb95: fn_0089fb95(c); return true;
    case 0x89fbb0: fn_0089fbb0(c); return true;
    case 0x89fbf0: fn_0089fbf0(c); return true;
    case 0x89fbf6: fn_0089fbf6(c); return true;
    case 0x89fc00: fn_0089fc00(c); return true;
    case 0x89fc04: fn_0089fc04(c); return true;
    case 0x89fc08: fn_0089fc08(c); return true;
    case 0x89fc10: fn_0089fc10(c); return true;
    case 0x89fc16: fn_0089fc16(c); return true;
    case 0x89fc1c: fn_0089fc1c(c); return true;
    case 0x89fc30: fn_0089fc30(c); return true;
    case 0x89fc36: fn_0089fc36(c); return true;
    case 0x89fc40: fn_0089fc40(c); return true;
    case 0x89fc44: fn_0089fc44(c); return true;
    case 0x89fc48: fn_0089fc48(c); return true;
    case 0x89fc50: fn_0089fc50(c); return true;
    case 0x89fc56: fn_0089fc56(c); return true;
    case 0x89fc64: fn_0089fc64(c); return true;
    case 0x89fc78: fn_0089fc78(c); return true;
    case 0x89fc92: fn_0089fc92(c); return true;
    case 0x89fca1: fn_0089fca1(c); return true;
    case 0x89fcc0: fn_0089fcc0(c); return true;
    case 0x89fce8: fn_0089fce8(c); return true;
    case 0x89fcef: fn_0089fcef(c); return true;
    case 0x89fcfe: fn_0089fcfe(c); return true;
    case 0x89fd09: fn_0089fd09(c); return true;
    case 0x89fd0b: fn_0089fd0b(c); return true;
    case 0x89fd1a: fn_0089fd1a(c); return true;
    case 0x89fd1e: fn_0089fd1e(c); return true;
    case 0x89fd28: fn_0089fd28(c); return true;
    case 0x89fd2c: fn_0089fd2c(c); return true;
    case 0x89fd30: fn_0089fd30(c); return true;
    case 0x89fd38: fn_0089fd38(c); return true;
    case 0x89fd3f: fn_0089fd3f(c); return true;
    case 0x89fd49: fn_0089fd49(c); return true;
    case 0x89fd73: fn_0089fd73(c); return true;
    case 0x89fd9b: fn_0089fd9b(c); return true;
    case 0x89fdc3: fn_0089fdc3(c); return true;
    case 0x89fdce: fn_0089fdce(c); return true;
    case 0x89fdd5: fn_0089fdd5(c); return true;
    case 0x89fde8: fn_0089fde8(c); return true;
    case 0x89fdf3: fn_0089fdf3(c); return true;
    case 0x89fdf7: fn_0089fdf7(c); return true;
    case 0x89fdf9: fn_0089fdf9(c); return true;
    case 0x89fe08: fn_0089fe08(c); return true;
    case 0x89fe0c: fn_0089fe0c(c); return true;
    case 0x89fe16: fn_0089fe16(c); return true;
    case 0x89fe1a: fn_0089fe1a(c); return true;
    case 0x89fe1e: fn_0089fe1e(c); return true;
    case 0x89fe26: fn_0089fe26(c); return true;
    case 0x89fe2d: fn_0089fe2d(c); return true;
    case 0x89fe37: fn_0089fe37(c); return true;
    case 0x89fe5f: fn_0089fe5f(c); return true;
    case 0x89fe8a: fn_0089fe8a(c); return true;
    case 0x89fe96: fn_0089fe96(c); return true;
    case 0x89feb0: fn_0089feb0(c); return true;
    case 0x89fec7: fn_0089fec7(c); return true;
    case 0x89fecc: fn_0089fecc(c); return true;
    case 0x89fed8: fn_0089fed8(c); return true;
    case 0x89fede: fn_0089fede(c); return true;
    case 0x89feed: fn_0089feed(c); return true;
    case 0x89fef5: fn_0089fef5(c); return true;
    case 0x89fef9: fn_0089fef9(c); return true;
    case 0x89feff: fn_0089feff(c); return true;
    case 0x89ff08: fn_0089ff08(c); return true;
    case 0x89ff12: fn_0089ff12(c); return true;
    case 0x89ff17: fn_0089ff17(c); return true;
    case 0x89ff23: fn_0089ff23(c); return true;
    case 0x89ff29: fn_0089ff29(c); return true;
    case 0x89ff38: fn_0089ff38(c); return true;
    case 0x89ff42: fn_0089ff42(c); return true;
    case 0x89ff49: fn_0089ff49(c); return true;
    case 0x89ff50: fn_0089ff50(c); return true;
    case 0x89ff55: fn_0089ff55(c); return true;
    case 0x89ff57: fn_0089ff57(c); return true;
    case 0x89ff59: fn_0089ff59(c); return true;
    case 0x89ff65: fn_0089ff65(c); return true;
    case 0x89ff6b: fn_0089ff6b(c); return true;
    case 0x89ff79: fn_0089ff79(c); return true;
    case 0x89ff7e: fn_0089ff7e(c); return true;
    case 0x89ff8b: fn_0089ff8b(c); return true;
    case 0x89ff9a: fn_0089ff9a(c); return true;
    case 0x89ffaa: fn_0089ffaa(c); return true;
    case 0x89ffb7: fn_0089ffb7(c); return true;
    case 0x89ffc8: fn_0089ffc8(c); return true;
    case 0x89ffce: fn_0089ffce(c); return true;
    case 0x89ffd5: fn_0089ffd5(c); return true;
    case 0x89ffda: fn_0089ffda(c); return true;
    case 0x89ffdc: fn_0089ffdc(c); return true;
    case 0x89ffde: fn_0089ffde(c); return true;
    case 0x89ffea: fn_0089ffea(c); return true;
    case 0x89fff0: fn_0089fff0(c); return true;
    case 0x89fffd: fn_0089fffd(c); return true;
    default: return false;
    }
}
